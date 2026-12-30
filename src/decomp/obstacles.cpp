// Things on the track that are not cars: posts, barrels, balls, horses, and what they do when hit.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00109D58(void), f_00119290(void), f_001236A0(void), f_00125558(void), f_00125590(void), f_0012DC30(void), f_0012E7D0(void);
void f_0012E870(void), f_00134D60(void), f_00134DD0(void), f_00137568(void), f_00137620(void), f_00177328(void), f_00179948(void);
void f_00179AE8(void), f_0017AEB8(void), f_0017AF58(void), f_0017AF80(void), f_0017AFF8(void), f_0017B020(void), f_0017B050(void);
void f_0017B470(void), f_0017B530(void), f_0017B918(void), f_0017BBC0(void), f_0017D338(void), f_0017D770(void), f_0017D898(void);
void f_0017DA48(void), f_0019B958(void), f_0019D738(void), f_0019E200(void), f_001A0418(void), f_001A0568(void), f_001A05B0(void);
void f_001A0630(void), f_001A0720(void), f_001A0D78(void), f_001A1498(void), f_001A1668(void), f_001A8900(void), f_001A8C30(void);
void f_001A98A0(void), f_001A9EA8(void), f_001AA490(void), f_001AA4F0(void), f_001AA860(void), f_001ABF80(void), f_001AE5E0(void);
void f_001AE650(void), f_001AE668(void), f_001AE800(void), f_001AE908(void), f_001AE938(void), f_001AEE98(void), f_001AF098(void);
void f_001AF290(void), f_001B0CD8(void), f_001B1468(void), f_001B1590(void), f_001B18B8(void), f_001B18C0(void), f_001BC2B0(void);
void f_001BC310(void), f_001BC348(void), f_001DA328(void), f_001DA358(void), f_001E3150(void), f_001E3168(void), f_001E6AC0(void);
void f_001E6C10(void), f_002123F8(void), f_00213260(void), f_00331E48(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void);
void f_003A7648(void), f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_001AA038(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    int32_t v3 = 0;
    if (v1 == 1 || v1 == 3 || v1 == 4 || v1 == 6) v3 = 1;
    return ret(v3);
}
DECOMP_PORT(001AA038, 0)

static void decomp_001AA070(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self);
    int32_t v9 = 0;
    if (v6 < 7 && v6 > 0) {
        if (0.2f < call_f(f_001A8C30, 0x1AA0A0, self)) {
            v9 = 0;
            if (i32(self + 0xC) == 0) {
                v9 = 1;
                i32(self + 0xC) = 1;
            }
        } else {
            i32(self + 0xC) = 0;
            v9 = 0;
        }
    }
    return ret(v9);
}
DECOMP_PORT(001AA070, 0)

static void decomp_001AA100(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v11 = 1;
    if (!(0.2f < call_f(f_001A8C30, 0x1AA110, self))) v11 = 0;
    return ret(v11);
}
DECOMP_PORT(001AA100, 0)

static void decomp_001AA140(void) {
    i32(0x483DDC) = 1;
    return ret(1);
}
DECOMP_PORT(001AA140, 0)

static void decomp_001AA150(void) {
    i32(0x483DDC) = 0;
    return ret(0x480000);
}
DECOMP_PORT(001AA150, kDiffNoResult)

static void decomp_001AA160(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v22;
    int32_t v11 = call(f_001A98A0, 0x1AA180, c);
    if (v11 == 0) {
        call(f_003A7C70, 0x1AA1B4, self, 0x3FBC88 /* "Unknown" */, b);
        v22 = b + self;
    } else {
        int32_t v15 = i32(v11 + 4);
        call(f_003A7C70, 0x1AA19C, self, v15 == 0 ? v11 + 0x10 : v15, b);
        v22 = b + self;
    }
    i8(v22 - 1) = 0;
    return ret(v22);
}
DECOMP_PORT(001AA160, kDiffNoResult)

static void decomp_001AA1D0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 0xC) = 0;
    call(f_001A9EA8, 0x1AA1F8, frame.sp, b);
    call(f_001AA490, 0x1AA208, frame.sp + 0x10, 0x20, frame.sp);
    return ret(call(f_00137568, 0x1AA218, c, self, frame.sp + 0x10));
}
DECOMP_PORT(001AA1D0, kDiffNoResult)

static void decomp_001AA230(void) {
    Frame frame(0x20);
    i32(0x483DE0) = 0;
    i32(0x483DE8) = 0;
    i32(0x483DE4) = 0;
    i32(0x483DF0) = 0;
    i32(0x483DEC) = 0;
    call(f_001A8900, 0x1AA260, 1);
    call(f_001A8900, 0x1AA268, 1);
    int32_t v19 = 0;
    int32_t v22 = 0;
    for (;;) {
        int32_t v23 = v22 + 0x4836D0;
        int32_t v24 = v22 + 0x483A58;
        int32_t v28 = v19 + 1;
        if (((v23 | v24) & 7) == 0) {
            int32_t v34 = v23 + 0xA0;
            for (;;) {
                uint64_t v36 = u64(v23 + 8);
                uint64_t v37 = u64(v23 + 0x10);
                uint64_t v38 = u64(v23 + 0x18);
                u64(v24) = u64(v23);
                u64(v24 + 8) = v36;
                u64(v24 + 0x10) = v37;
                u64(v24 + 0x18) = v38;
                v23 += 0x20;
                v24 += 0x20;
                if (v23 == v34) {
                    v19 = v28;
                    break;
                }
            }
        } else {
            int32_t v29 = v23 + 0xA0;
            for (;;) {
                uint64_t v31 = u64(v23 + 8);
                uint64_t v32 = u64(v23 + 0x10);
                uint64_t v33 = u64(v23 + 0x18);
                u64(v24) = u64(v23);
                u64(v24 + 8) = v31;
                u64(v24 + 0x10) = v32;
                u64(v24 + 0x18) = v33;
                v23 += 0x20;
                v24 += 0x20;
                if (v23 == v29) {
                    v19 = v28;
                    break;
                }
            }
        }
        uint64_t v40 = u64(v23 + 8);
        int32_t v41 = i32(v23 + 0x10);
        u64(v24) = u64(v23);
        u64(v24 + 8) = v40;
        i32(v24 + 0x10) = v41;
        v22 = v19 * 0xB4;
        if (v19 >= 5) {
            u64(0x483DF8) = u64(0x483DE0);
            u64(0x483E00) = u64(0x483DE8);
            i32(0x483E08) = i32(0x483DF0);
            return ret(0x480000);
        }
    }
}
DECOMP_PORT(001AA230, kDiffNoResult)

static void decomp_001AA3B8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_001AA490, 0x1AA3E4, frame.sp, 0x20, self);
    return ret(call(f_00137568, 0x1AA3F4, c, b, frame.sp));
}
DECOMP_PORT(001AA3B8, 0)

static void decomp_001AA408(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i8(frame.sp) = u8(0x3FBC80);
    call(f_003A5FD0, 0x1AA444, frame.sp + 1, 0, 0x1F);
    call(f_001AA490, 0x1AA454, frame.sp, 0x20, self);
    call(f_00137620, 0x1AA468, c, b, frame.sp, 0x20);
    return ret(call(f_001A9EA8, 0x1AA474, self, frame.sp));
}
DECOMP_PORT(001AA408, kDiffNoResult)

static void decomp_001AA490(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v20;
    int32_t v11 = call(f_001A98A0, 0x1AA4B0, c);
    if (v11 == 0) {
        i8(self) = 0;
        v20 = b + self;
    } else {
        call(f_003A7C70, 0x1AA4C4, self, i32(v11), b);
        v20 = b + self;
    }
    i8(v20 - 1) = 0;
    return ret(v20);
}
DECOMP_PORT(001AA490, kDiffNoResult)

static void decomp_001AA4F0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r10 = -x0;
    Num r11 = -x2;
    f32(frame.sp + 4) = x1;
    f32(frame.sp) = r10;
    f32(frame.sp + 8) = r11;
    Num r26 = -x1;
    int32_t v27 = call(f_001AEE98, 0x1AA554);
    int32_t v33 = i32(frame.sp + 8);
    u64(v27) = u64(frame.sp);
    i32(v27 + 8) = v33;
    f32(v27 + 0xC) = x3;
    f32(v27 + 0x10) = 0.5f;
    i32(v27 + 0x18) = 0;
    i32(v27 + 0x20) = 0;
    i32(v27 + 0x1C) = 0;
    i32(v27 + 0x14) = 0;
    f32(frame.sp) = x0;
    int32_t v35 = i32(self + 0xBC);
    f32(frame.sp + 4) = x1;
    f32(frame.sp + 8) = r11;
    i32(self + v35 * 4 + 0x9C) = v27;
    i32(self + 0xBC) = v35 + 1;
    int32_t v39 = call(f_001AEE98, 0x1AA5B8);
    int32_t v43 = i32(frame.sp + 8);
    u64(v39) = u64(frame.sp);
    i32(v39 + 8) = v43;
    f32(v39 + 0xC) = x3;
    f32(v39 + 0x10) = 0.5f;
    i32(v39 + 0x18) = 0;
    i32(v39 + 0x20) = 0;
    i32(v39 + 0x1C) = 0;
    i32(v39 + 0x14) = 0;
    f32(frame.sp) = r10;
    int32_t v45 = i32(self + 0xBC);
    f32(frame.sp + 4) = x1;
    f32(frame.sp + 8) = x2;
    i32(self + v45 * 4 + 0x9C) = v39;
    i32(self + 0xBC) = v45 + 1;
    int32_t v49 = call(f_001AEE98, 0x1AA614);
    int32_t v53 = i32(frame.sp + 8);
    u64(v49) = u64(frame.sp);
    i32(v49 + 8) = v53;
    f32(v49 + 0xC) = x3;
    f32(v49 + 0x10) = 0.5f;
    i32(v49 + 0x18) = 0;
    i32(v49 + 0x20) = 0;
    i32(v49 + 0x1C) = 0;
    i32(v49 + 0x14) = 0;
    f32(frame.sp) = x0;
    int32_t v55 = i32(self + 0xBC);
    f32(frame.sp + 4) = x1;
    f32(frame.sp + 8) = x2;
    i32(self + v55 * 4 + 0x9C) = v49;
    i32(self + 0xBC) = v55 + 1;
    int32_t v59 = call(f_001AEE98, 0x1AA670);
    int32_t v63 = i32(frame.sp + 8);
    u64(v59) = u64(frame.sp);
    i32(v59 + 8) = v63;
    f32(v59 + 0xC) = x3;
    f32(v59 + 0x10) = 0.5f;
    i32(v59 + 0x18) = 0;
    i32(v59 + 0x20) = 0;
    i32(v59 + 0x1C) = 0;
    i32(v59 + 0x14) = 0;
    f32(frame.sp) = r10;
    int32_t v65 = i32(self + 0xBC);
    f32(frame.sp + 4) = r26;
    f32(frame.sp + 8) = r11;
    i32(self + v65 * 4 + 0x9C) = v59;
    i32(self + 0xBC) = v65 + 1;
    int32_t v69 = call(f_001AEE98, 0x1AA6CC);
    int32_t v73 = i32(frame.sp + 8);
    u64(v69) = u64(frame.sp);
    i32(v69 + 8) = v73;
    f32(v69 + 0xC) = x3;
    f32(v69 + 0x10) = 0.5f;
    i32(v69 + 0x18) = 0;
    i32(v69 + 0x20) = 0;
    i32(v69 + 0x1C) = 0;
    i32(v69 + 0x14) = 0;
    f32(frame.sp + 8) = r11;
    int32_t v75 = i32(self + 0xBC);
    f32(frame.sp) = x0;
    f32(frame.sp + 4) = r26;
    i32(self + v75 * 4 + 0x9C) = v69;
    i32(self + 0xBC) = v75 + 1;
    int32_t v79 = call(f_001AEE98, 0x1AA728);
    int32_t v83 = i32(frame.sp + 8);
    u64(v79) = u64(frame.sp);
    i32(v79 + 8) = v83;
    f32(v79 + 0xC) = x3;
    f32(v79 + 0x10) = 0.5f;
    i32(v79 + 0x18) = 0;
    i32(v79 + 0x20) = 0;
    i32(v79 + 0x1C) = 0;
    i32(v79 + 0x14) = 0;
    f32(frame.sp) = r10;
    int32_t v85 = i32(self + 0xBC);
    f32(frame.sp + 4) = r26;
    f32(frame.sp + 8) = x2;
    i32(self + v85 * 4 + 0x9C) = v79;
    i32(self + 0xBC) = v85 + 1;
    int32_t v89 = call(f_001AEE98, 0x1AA784);
    int32_t v93 = i32(frame.sp + 8);
    u64(v89) = u64(frame.sp);
    i32(v89 + 8) = v93;
    f32(v89 + 0xC) = x3;
    f32(v89 + 0x10) = 0.5f;
    i32(v89 + 0x18) = 0;
    i32(v89 + 0x20) = 0;
    i32(v89 + 0x1C) = 0;
    i32(v89 + 0x14) = 0;
    f32(frame.sp) = x0;
    int32_t v95 = i32(self + 0xBC);
    f32(frame.sp + 4) = r26;
    f32(frame.sp + 8) = x2;
    i32(self + v95 * 4 + 0x9C) = v89;
    i32(self + 0xBC) = v95 + 1;
    int32_t v99 = call(f_001AEE98, 0x1AA7E0);
    int32_t v103 = i32(frame.sp + 8);
    u64(v99) = u64(frame.sp);
    i32(v99 + 8) = v103;
    f32(v99 + 0xC) = x3;
    f32(v99 + 0x10) = 0.5f;
    i32(v99 + 0x18) = 0;
    i32(v99 + 0x20) = 0;
    i32(v99 + 0x1C) = 0;
    i32(v99 + 0x14) = 0;
    int32_t v106 = i32(self + 0xBC);
    i32(self + v106 * 4 + 0x9C) = v99;
    i32(self + 0xBC) = v106 + 1;
    return ret(v99);
}
DECOMP_PORT(001AA4F0, kDiffNoResult)

static void decomp_001AA860(void) {
    Frame frame(0x1F0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v46;
    Num r47;
    Num r48;
    Num r53;
    Num r58;
    Num r68;
    Num r70;
    Num r71;
    Num r72;
    Num r73;
    Num r74;
    int32_t v86;
    int32_t v87;
    int32_t v101;
    int32_t v114;
    Num r115;
    Num r116;
    Num r117;
    int32_t v121;
    Num r129;
    int32_t v152;
    Num r160;
    Num r162;
    Num r175;
    Num r177;
    Num r179;
    Num r181;
    Num r188;
    Num r194;
    Num r198;
    int32_t v199;
    int32_t v210;
    int32_t v213;
    int32_t v220;
    Num r225;
    Num r227;
    int32_t v240;
    Num r243;
    Num r246;
    int32_t v247;
    int32_t v251;
    int32_t v253;
    Num r257;
    Num r260;
    int32_t v261;
    int32_t v265;
    int32_t v267;
    Num r271;
    Num r274;
    int32_t v275;
    int32_t v279;
    int32_t v281;
    Num r285;
    Num r288;
    int32_t v289;
    int32_t v293;
    int32_t v295;
    Num r299;
    Num r300;
    Num r301;
    int32_t v305;
    int32_t v309;
    int32_t v311;
    Num r315;
    Num r316;
    Num r317;
    int32_t v321;
    int32_t v325;
    int32_t v327;
    int32_t v333;
    int32_t i;
    int32_t v343;
    int32_t v346;
    int32_t v351;
    int32_t v378;
    int32_t v384;
    int32_t v395;
    int32_t v406;
    int32_t v414;
    Num r442;
    int32_t v444;
    int32_t v448;
    Num r460;
    Num r466;
    Num r467;
    int32_t v476;
    int32_t v480;
    int32_t v482;
    Num r483;
    int32_t v488;
    int32_t v492;
    int32_t v494;
    Num r495;
    int32_t v500;
    int32_t v504;
    int32_t v506;
    Num r507;
    int32_t v512;
    int32_t v516;
    int32_t v521;
    Num r526;
    int32_t v531;
    int32_t v535;
    int32_t v537;
    Num r538;
    int32_t v543;
    int32_t v547;
    int32_t v549;
    Num r550;
    int32_t v555;
    int32_t v559;
    int32_t v561;
    Num r562;
    int32_t v567;
    int32_t v571;
    int32_t v576;
    int32_t v580;
    int32_t v586;
    Num r591;
    Num r593;
    Num r595;
    Num r608;
    int32_t v626;
    int32_t v646;
    int32_t v666;
    Num r699;
    int32_t v708;
    Num r723;
    int32_t v724;
    Num r728;
    Num r729;
    Num r730;
    Num r731;
    Num r738;
    int32_t v739;
    int32_t v743;
    int32_t v747;
    Num r753;
    Num r758;
    Num r762;
    Num r763;
    Num r764;
    Num r767;
    int32_t v780;
    int32_t v784;
    Num r786;
    Num r787;
    Num r788;
    Num r789;
    Num r790;
    Num r791;
    int32_t v792;
    Num r796;
    Num r797;
    Num r799;
    Num r804;
    Num r805;
    Num r807;
    int32_t v811;
    int32_t v815;
    Num r817;
    Num r818;
    Num r819;
    Num r820;
    Num r821;
    Num r822;
    int32_t v823;
    Num r827;
    Num r828;
    Num r830;
    Num r835;
    Num r836;
    Num r838;
    int32_t v842;
    int32_t v846;
    int32_t v848;
    int32_t v852;
    int32_t v856;
    int32_t v858;
    int32_t v862;
    int32_t v866;
    int32_t v868;
    int32_t v872;
    int32_t v876;
    int32_t v878;
    int32_t v882;
    int32_t v886;
    int32_t v889;
    Num r891;
    Num r892;
    Num r893;
    Num r899;
    Num r900;
    Num r901;
    Num r902;
    Num r903;
    int32_t v904;
    int32_t v908;
    int32_t v910;
    int32_t v914;
    int32_t v918;
    int32_t v920;
    int32_t v924;
    int32_t v928;
    int32_t v930;
    int32_t v934;
    int32_t v938;
    int32_t v940;
    int32_t v944;
    int32_t v948;
    int32_t v950;
    int32_t v957;
    int32_t v960;
    int32_t v970;
    int32_t v979;
    int32_t v993;
    int32_t j;
    int32_t v996;
    int32_t v1008;
    int32_t v1009;
    int32_t v1011;
    int32_t v1012;
    int32_t v1014;
    int32_t v1015;
    call(f_0017B470, 0x1AA8C8, self, b);
    i32(self + 0x214) = 0;
    i32(self + 0x20C) = 0;
    i32(self + 0x21C) = 0;
    i32(self + 0x220) = 0;
    i32(self + 0x218) = 1;
    i32(self + 0x210) = 1;
    call(f_001AE668, 0x1AA8EC, self);
    call(f_0017AF80, 0x1AA8F8, self, b + 0x18);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    call(f_0017AFF8, 0x1AA910, self, frame.sp);
    v46 = i32(b + 0x50);
    r47 = f32(b + 8);
    r48 = f32(b + 0x4C);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    r53 = r47 * 490.50006f;
    i32(frame.sp + 8) = 0;
    r58 = r53 * 0.4f;
    i32(frame.sp + 0xE0) = i32(b + 0x48);
    if ((uint32_t)v46 < (uint32_t)0xE) {
        if (v46 == 0) {
            v86 = 1;
            v970 = call(f_0012E870, 0x1AA988, 0x50, 0x3FC440 /* "ball:ball-volume" */);
            r117 = f32(b + 0x58);
            v114 = v970;
            r115 = r53;
            r116 = r48;
        } else {
            if (v46 == 3) {
                r891 = f32(b + 0x58);
                v724 = self + 0x9C;
                r892 = f32(b + 0x5C);
                v86 = 0;
                r893 = f32(b + 0x60);
                r899 = -r891 * 0.5f;
                r900 = -r892 * 0.5f;
                r901 = -r893 * 0.5f;
                r731 = r892 * 0.5f;
                f32(frame.sp + 0x10) = r899;
                f32(frame.sp + 0x14) = r900;
                r902 = r891 * 0.5f;
                f32(frame.sp + 0x18) = r901;
                r903 = r893 * 0.5f;
                v904 = call(f_001AEE98, 0x1AB550);
                v908 = i32(frame.sp + 0x18);
                u64(v904) = u64(frame.sp + 0x10);
                i32(v904 + 8) = v908;
                f32(v904 + 0xC) = r58;
                f32(v904 + 0x10) = 0.5f;
                i32(v904 + 0x18) = 0;
                i32(v904 + 0x20) = 0;
                i32(v904 + 0x1C) = 0;
                i32(v904 + 0x14) = 0;
                f32(frame.sp + 0x10) = r902;
                v910 = i32(self + 0xBC);
                f32(frame.sp + 0x14) = r900;
                f32(frame.sp + 0x18) = r901;
                i32(v724 + v910 * 4) = v904;
                i32(self + 0xBC) = v910 + 1;
                v914 = call(f_001AEE98, 0x1AB5AC);
                v918 = i32(frame.sp + 0x18);
                u64(v914) = u64(frame.sp + 0x10);
                i32(v914 + 8) = v918;
                f32(v914 + 0xC) = r58;
                f32(v914 + 0x10) = 0.5f;
                i32(v914 + 0x18) = 0;
                i32(v914 + 0x20) = 0;
                i32(v914 + 0x1C) = 0;
                i32(v914 + 0x14) = 0;
                f32(frame.sp + 0x10) = r899;
                v920 = i32(self + 0xBC);
                f32(frame.sp + 0x14) = r900;
                f32(frame.sp + 0x18) = r903;
                i32(v724 + v920 * 4) = v914;
                i32(self + 0xBC) = v920 + 1;
                v924 = call(f_001AEE98, 0x1AB608);
                v928 = i32(frame.sp + 0x18);
                u64(v924) = u64(frame.sp + 0x10);
                i32(v924 + 8) = v928;
                f32(v924 + 0xC) = r58;
                f32(v924 + 0x10) = 0.5f;
                i32(v924 + 0x18) = 0;
                i32(v924 + 0x20) = 0;
                i32(v924 + 0x1C) = 0;
                i32(v924 + 0x14) = 0;
                f32(frame.sp + 0x10) = r902;
                v930 = i32(self + 0xBC);
                f32(frame.sp + 0x14) = r900;
                f32(frame.sp + 0x18) = r903;
                i32(v724 + v930 * 4) = v924;
                i32(self + 0xBC) = v930 + 1;
                v934 = call(f_001AEE98, 0x1AB664);
                v938 = i32(frame.sp + 0x18);
                u64(v934) = u64(frame.sp + 0x10);
                i32(v934 + 8) = v938;
                f32(v934 + 0xC) = r58;
                f32(v934 + 0x10) = 0.5f;
                i32(v934 + 0x18) = 0;
                i32(v934 + 0x20) = 0;
                i32(v934 + 0x1C) = 0;
                i32(v934 + 0x14) = 0;
                f32(frame.sp + 0x18) = r901;
                v940 = i32(self + 0xBC);
                i32(frame.sp + 0x10) = 0;
                f32(frame.sp + 0x14) = r731;
                i32(v724 + v940 * 4) = v934;
                i32(self + 0xBC) = v940 + 1;
                v944 = call(f_001AEE98, 0x1AB6C0);
                v948 = i32(frame.sp + 0x18);
                u64(v944) = u64(frame.sp + 0x10);
                i32(v944 + 8) = v948;
                f32(v944 + 0xC) = r58;
                f32(v944 + 0x10) = 0.5f;
                i32(v944 + 0x18) = 0;
                i32(v944 + 0x20) = 0;
                i32(v944 + 0x1C) = 0;
                i32(v944 + 0x14) = 0;
                f32(frame.sp + 0x18) = r903;
                v950 = i32(self + 0xBC);
                i32(frame.sp + 0x10) = 0;
                f32(frame.sp + 0x14) = r731;
                i32(v724 + v950 * 4) = v944;
                i32(self + 0xBC) = v950 + 1;
                v882 = call(f_001AEE98, 0x1AB71C);
                v957 = i32(frame.sp + 0x18);
                u64(v882) = u64(frame.sp + 0x10);
                i32(v882 + 8) = v957;
                f32(v882 + 0xC) = r58;
                f32(v882 + 0x10) = 0.5f;
                v889 = 0x3FC528 /* "wedge:ball-volume" */;
                i32(v882 + 0x18) = 0;
                i32(v882 + 0x20) = 0;
                i32(v882 + 0x1C) = 0;
                i32(v882 + 0x14) = 0;
            } else {
                if (v46 != 4) {
                    if (v46 == 5) {
                        r699 = f32(b + 0x58);
                        v86 = 0;
                        call(f_001AA4F0, 0x1AB4C0, self, r699, Num(f32(b + 0x5C) * 0.5f), r699, r58);
                        v708 = call(f_0012E870, 0x1AB4D0, 0x58, 0x3FC510 /* "barrel:flat-volume" */);
                        v101 = call(f_001A1498, 0x1AB4F8, v708, self + 0x64, frame.sp, self, r53, r48, Num(f32(b + 0x58)), Num(f32(b + 0x5C) * 0.5f));
                        goto L1ABDE0;
                    }
                    if (v46 == 6) {
                        i32(frame.sp + 0xE0) = 0x6E;
                        v86 = 0;
                        v666 = call(f_0012E870, 0x1AAA7C, 0x34, 0x3FC498 /* "obstacle-wall:box" */);
                        v406 = call(f_001A0720, 0x1AAAE0, v666, self + 0x64, 0, Num(50000.0f), Num(0.2f), Num(f32(b + 0x58) * 0.5f), Num(max(f32(b + 0x5C) * 0.5f - 0.2f, 0.0762f)), Num(f32(b + 0x60) * 0.5f));
                    } else {
                        if (v46 == 7) {
                            v86 = 0;
                            v646 = call(f_0012E870, 0x1AAAFC, 0xC8, 0x3FC4B0 /* "obstacle-post:tube" */);
                            v406 = call(f_0019E200, 0x1AAB2C, v646, self + 0x64, self, Num(437992.1f), Num(0.8f), Num(f32(b + 0x58)), Num(f32(b + 0x5C)));
                        } else {
                            if (v46 == 8) {
                                r460 = f32(b + 0x58);
                                r466 = f32(b + 0x5C);
                                r467 = f32(b + 0x60);
                                i32(frame.sp + 0xE4) = self + 0x64;
                                f32(frame.sp + 0x20) = r466 * 0.5f;
                                f32(frame.sp + 0x24) = -r460 * 0.5f;
                                f32(frame.sp + 0x28) = r467 * 0.5f;
                                u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
                                i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
                                v86 = 0;
                                v476 = call(f_001AEE98, 0x1AAC18);
                                v480 = i32(frame.sp + 0x18);
                                u64(v476) = u64(frame.sp + 0x10);
                                i32(v476 + 8) = v480;
                                f32(v476 + 0xC) = r58;
                                f32(v476 + 0x10) = 0.5f;
                                i32(v476 + 0x18) = 0;
                                i32(v476 + 0x20) = 0;
                                i32(v476 + 0x1C) = 0;
                                i32(v476 + 0x14) = 0;
                                v482 = i32(self + 0xBC);
                                r483 = f32(frame.sp + 0x18);
                                i32(self + v482 * 4 + 0x9C) = v476;
                                i32(self + 0xBC) = v482 + 1;
                                f32(frame.sp + 0x18) = -r483;
                                v488 = call(f_001AEE98, 0x1AAC74);
                                v492 = i32(frame.sp + 0x18);
                                u64(v488) = u64(frame.sp + 0x10);
                                i32(v488 + 8) = v492;
                                f32(v488 + 0xC) = r58;
                                f32(v488 + 0x10) = 0.5f;
                                i32(v488 + 0x18) = 0;
                                i32(v488 + 0x20) = 0;
                                i32(v488 + 0x1C) = 0;
                                i32(v488 + 0x14) = 0;
                                v494 = i32(self + 0xBC);
                                r495 = f32(frame.sp + 0x10);
                                i32(self + v494 * 4 + 0x9C) = v488;
                                i32(self + 0xBC) = v494 + 1;
                                f32(frame.sp + 0x10) = -r495;
                                v500 = call(f_001AEE98, 0x1AACD0);
                                v504 = i32(frame.sp + 0x18);
                                u64(v500) = u64(frame.sp + 0x10);
                                i32(v500 + 8) = v504;
                                f32(v500 + 0xC) = r58;
                                f32(v500 + 0x10) = 0.5f;
                                i32(v500 + 0x18) = 0;
                                i32(v500 + 0x20) = 0;
                                i32(v500 + 0x1C) = 0;
                                i32(v500 + 0x14) = 0;
                                v506 = i32(self + 0xBC);
                                r507 = f32(frame.sp + 0x18);
                                i32(self + v506 * 4 + 0x9C) = v500;
                                i32(self + 0xBC) = v506 + 1;
                                f32(frame.sp + 0x18) = -r507;
                                v512 = call(f_001AEE98, 0x1AAD2C);
                                v516 = i32(frame.sp + 0x18);
                                u64(v512) = u64(frame.sp + 0x10);
                                i32(v512 + 8) = v516;
                                f32(v512 + 0xC) = r58;
                                f32(v512 + 0x10) = 0.5f;
                                i32(v512 + 0x18) = 0;
                                i32(v512 + 0x20) = 0;
                                i32(v512 + 0x1C) = 0;
                                i32(v512 + 0x14) = 0;
                                f32(frame.sp + 0x20) = 0.0762f;
                                v521 = i32(self + 0xBC);
                                i32(self + v521 * 4 + 0x9C) = v512;
                                i32(self + 0xBC) = v521 + 1;
                                r526 = f32(b + 0x60);
                                f32(frame.sp + 0x24) = f32(b + 0x58) * 0.5f;
                                f32(frame.sp + 0x28) = r526 * 0.5f;
                                u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
                                i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
                                v531 = call(f_001AEE98, 0x1AADC0);
                                v535 = i32(frame.sp + 0x18);
                                u64(v531) = u64(frame.sp + 0x10);
                                i32(v531 + 8) = v535;
                                f32(v531 + 0xC) = r58;
                                f32(v531 + 0x10) = 0.5f;
                                i32(v531 + 0x18) = 0;
                                i32(v531 + 0x20) = 0;
                                i32(v531 + 0x1C) = 0;
                                i32(v531 + 0x14) = 0;
                                v537 = i32(self + 0xBC);
                                r538 = f32(frame.sp + 0x18);
                                i32(self + v537 * 4 + 0x9C) = v531;
                                i32(self + 0xBC) = v537 + 1;
                                f32(frame.sp + 0x18) = -r538;
                                v543 = call(f_001AEE98, 0x1AAE1C);
                                v547 = i32(frame.sp + 0x18);
                                u64(v543) = u64(frame.sp + 0x10);
                                i32(v543 + 8) = v547;
                                f32(v543 + 0xC) = r58;
                                f32(v543 + 0x10) = 0.5f;
                                i32(v543 + 0x18) = 0;
                                i32(v543 + 0x20) = 0;
                                i32(v543 + 0x1C) = 0;
                                i32(v543 + 0x14) = 0;
                                v549 = i32(self + 0xBC);
                                r550 = f32(frame.sp + 0x10);
                                i32(self + v549 * 4 + 0x9C) = v543;
                                i32(self + 0xBC) = v549 + 1;
                                f32(frame.sp + 0x10) = -r550;
                                v555 = call(f_001AEE98, 0x1AAE78);
                                v559 = i32(frame.sp + 0x18);
                                u64(v555) = u64(frame.sp + 0x10);
                                i32(v555 + 8) = v559;
                                f32(v555 + 0xC) = r58;
                                f32(v555 + 0x10) = 0.5f;
                                i32(v555 + 0x18) = 0;
                                i32(v555 + 0x20) = 0;
                                i32(v555 + 0x1C) = 0;
                                i32(v555 + 0x14) = 0;
                                v561 = i32(self + 0xBC);
                                r562 = f32(frame.sp + 0x18);
                                i32(self + v561 * 4 + 0x9C) = v555;
                                i32(self + 0xBC) = v561 + 1;
                                f32(frame.sp + 0x18) = -r562;
                                v567 = call(f_001AEE98, 0x1AAED4);
                                v571 = i32(frame.sp + 0x18);
                                u64(v567) = u64(frame.sp + 0x10);
                                i32(v567 + 8) = v571;
                                f32(v567 + 0xC) = r58;
                                f32(v567 + 0x10) = 0.5f;
                                i32(v567 + 0x18) = 0;
                                i32(v567 + 0x20) = 0;
                                i32(v567 + 0x1C) = 0;
                                i32(v567 + 0x14) = 0;
                                v576 = i32(self + 0xBC);
                                i32(self + v576 * 4 + 0x9C) = v567;
                                i32(self + 0xBC) = v576 + 1;
                                v580 = call(f_0012E870, 0x1AAF30, 0x70, 0x3FC4D8 /* "horse-volume" */);
                                v586 = call(f_001A0D78, 0x1AAF40, v580, i32(frame.sp + 0xE4), self);
                                r591 = f32(b + 0x60);
                                r593 = f32(b + 0x58) * 0.5f;
                                i32(frame.sp + 0x20) = 0;
                                i32(frame.sp + 0x24) = 0;
                                r595 = f32(frame.sp + 0x20);
                                f32(frame.sp + 0x30) = 1.0f;
                                f32(frame.sp + 0x28) = r593 - r591 * 0.5f;
                                f32(frame.sp + 0x34) = 1.0f;
                                v101 = v586;
                                f32(frame.sp + 0x38) = 1.0f;
                                call(f_0019D738, 0x1AAFA0, v586, frame.sp + 0x20, r593, r53, r48);
                                r608 = f32(b + 0x60);
                                f32(frame.sp + 0x20) = r595;
                                f32(frame.sp + 0x24) = r595;
                                f32(frame.sp + 0x40) = 1.0f;
                                f32(frame.sp + 0x28) = r608 * 0.5f - r593;
                                f32(frame.sp + 0x44) = 1.0f;
                                f32(frame.sp + 0x48) = 1.0f;
                                call(f_0019D738, 0x1AAFEC, v586, frame.sp + 0x20, r593, r53, r48);
                                v626 = call(f_0012E870, 0x1AAFFC, 0x40, 0x3FC4E8 /* "horse-box" */);
                                i32(v586 + 0x68) = call(f_001A0630, 0x1AB02C, v626, i32(frame.sp + 0xE4), frame.sp, self, r53, r48, Num(0.3f), Num(0.3f), Num(0.3f));
                                goto L1ABDE0;
                            }
                            if (v46 == 9) {
                                v86 = 0;
                                v448 = call(f_0012E870, 0x1AB7B4, 0x28, 0x3FC540 /* "ring volume" */);
                                v406 = call(f_001A0568, 0x1AB7D4, v448, self + 0x64, self, r53, r48, Num(f32(b + 0x58)), Num(f32(b + 0x5C)));
                            } else {
                                if (v46 != 0xA) {
                                    if (v46 != 0xB) {
                                        if (v46 == 0xC) {
                                            i32(frame.sp + 0xE0) = 0x6E;
                                            v86 = 0;
                                            v152 = call(f_0012E870, 0x1AAB50, 0x40, 0x3FC498 /* "obstacle-wall:box" */);
                                            r160 = f32(b + 0x58);
                                            r162 = f32(b + 0x5C) * 0.5f;
                                            i32(frame.sp + 0x10) = 0;
                                            f32(frame.sp + 0x14) = r162;
                                            i32(frame.sp + 0x18) = 0;
                                            v101 = call(f_001A0630, 0x1AABA4, v152, self + 0x64, frame.sp + 0x10, self, Num(50000.0f), Num(0.2f), r160, r162, r160);
                                            goto L1ABDE0;
                                        }
                                        if (v46 == 0xD) {
                                            v86 = 1;
                                            v121 = call(f_0012E870, 0x1ABD80, 0xC8, 0x3FC5A8 /* "obs-tubevolume" */);
                                            r129 = f32(b + 0x58);
                                            v101 = call(f_0019E200, 0x1ABDBC, v121, self + 0x64, self, Num(r53 * 0.4f), r48, r129, Num(f32(b + 0x5C) * 0.5f - r129));
                                            f32(self + 0x220) = f32(b + 0x60) * 0.016683351f / f32(b + 0x58);
                                            goto L1ABDE0;
                                        }
                                        r68 = f32(b + 0x58);
                                        r70 = f32(b + 0x5C);
                                        r71 = f32(b + 0x60);
                                        r72 = r68 * 0.5f;
                                        r73 = r70 * 0.5f;
                                        r74 = r71 * 0.5f;
                                        call(f_001AA4F0, 0x1AA9D4, self, r72, r73, r74, r58);
                                        if (i32(b + 0x50) == 1) {
                                            v86 = 0;
                                            v87 = call(f_0012E870, 0x1AA9F8, 0x34, 0x3FC458 /* "box1:box-volume" */);
                                            v101 = call(f_001A0720, 0x1AAA1C, v87, self + 0x64, self, r53, r48, r72, r73, r74);
                                            goto L1ABDE0;
                                        }
                                        v86 = 0;
                                        v114 = call(f_0012E870, 0x1AAA4C, 0x50, 0x3FC468 /* "box2:ball-volume" */);
                                        r115 = r53;
                                        r116 = r48;
                                        r117 = (r70 + r68 + r71) * 0.16666667f;
                                        goto L1AB788;
                                    }
                                    r175 = f32(b + 0x60);
                                    r177 = f32(b + 0x5C);
                                    r179 = f32(b + 0x58);
                                    r181 = f32(b + 0x64);
                                    i32(frame.sp + 0xE8) = self + 0x64;
                                    r188 = f32(b + 0x6C);
                                    i32(frame.sp + 0x10) = 0;
                                    r194 = (r177 - r179) * 0.5f;
                                    r198 = (r181 - r175) * 0.5f;
                                    f32(frame.sp + 0x14) = r175 + 0.305f;
                                    f32(frame.sp + 0x18) = r188 - 0.305f;
                                    v86 = 0;
                                    v199 = call(f_0012E870, 0x1ABA28, 0x50, 0x3FC588 /* "barrier-sphere" */);
                                    v210 = call(f_001A1668, 0x1ABA4C, v199, i32(frame.sp + 0xE8), frame.sp + 0x10, self, r53, r48, Num(0.305f));
                                    v213 = i32(self + 0x20);
                                    i32(self + v213 * 4 + 0x10) = v210;
                                    i32(self + 0x24) = v213 + 1;
                                    i32(self + 0x20) = v213 + 1;
                                    v220 = call(f_0012E870, 0x1ABA78, 0x40, 0x3FC598 /* "barrier-wall" */);
                                    r225 = f32(b + 0x60);
                                    r227 = f32(b + 0x6C);
                                    f32(frame.sp + 0x10) = r194 - f32(b + 0x58);
                                    f32(frame.sp + 0x14) = r198 - r225;
                                    f32(frame.sp + 0x18) = r227 - 0.305f;
                                    v240 = call(f_001A0630, 0x1ABACC, v220, i32(frame.sp + 0xE8), frame.sp + 0x10, self, r53, r48, r194, r198, Num(0.61f));
                                    r243 = f32(b + 0x60);
                                    v101 = v240;
                                    r246 = f32(b + 0x68);
                                    f32(frame.sp + 0x10) = f32(b + 0x58);
                                    f32(frame.sp + 0x18) = r246;
                                    f32(frame.sp + 0x14) = r243 - 0.0254f;
                                    v247 = call(f_001AEE98, 0x1ABAF0);
                                    v251 = i32(frame.sp + 0x18);
                                    u64(v247) = u64(frame.sp + 0x10);
                                    i32(v247 + 8) = v251;
                                    f32(v247 + 0xC) = r58;
                                    f32(v247 + 0x10) = 0.5f;
                                    i32(v247 + 0x18) = 0;
                                    i32(v247 + 0x20) = 0;
                                    i32(v247 + 0x1C) = 0;
                                    i32(v247 + 0x14) = 0;
                                    v253 = i32(self + 0xBC);
                                    i32(self + v253 * 4 + 0x9C) = v247;
                                    i32(self + 0xBC) = v253 + 1;
                                    r257 = f32(b + 0x60);
                                    r260 = f32(b + 0x68);
                                    f32(frame.sp + 0x10) = f32(b + 0x5C);
                                    f32(frame.sp + 0x18) = r260;
                                    f32(frame.sp + 0x14) = r257 - 0.0254f;
                                    v261 = call(f_001AEE98, 0x1ABB5C);
                                    v265 = i32(frame.sp + 0x18);
                                    u64(v261) = u64(frame.sp + 0x10);
                                    i32(v261 + 8) = v265;
                                    f32(v261 + 0xC) = r58;
                                    f32(v261 + 0x10) = 0.5f;
                                    i32(v261 + 0x18) = 0;
                                    i32(v261 + 0x20) = 0;
                                    i32(v261 + 0x1C) = 0;
                                    i32(v261 + 0x14) = 0;
                                    v267 = i32(self + 0xBC);
                                    i32(self + v267 * 4 + 0x9C) = v261;
                                    i32(self + 0xBC) = v267 + 1;
                                    r271 = f32(b + 0x60);
                                    r274 = f32(b + 0x6C);
                                    f32(frame.sp + 0x10) = f32(b + 0x58);
                                    f32(frame.sp + 0x18) = r274;
                                    f32(frame.sp + 0x14) = r271 - 0.0254f;
                                    v275 = call(f_001AEE98, 0x1ABBC8);
                                    v279 = i32(frame.sp + 0x18);
                                    u64(v275) = u64(frame.sp + 0x10);
                                    i32(v275 + 8) = v279;
                                    f32(v275 + 0xC) = r58;
                                    f32(v275 + 0x10) = 0.5f;
                                    i32(v275 + 0x18) = 0;
                                    i32(v275 + 0x20) = 0;
                                    i32(v275 + 0x1C) = 0;
                                    i32(v275 + 0x14) = 0;
                                    v281 = i32(self + 0xBC);
                                    i32(self + v281 * 4 + 0x9C) = v275;
                                    i32(self + 0xBC) = v281 + 1;
                                    r285 = f32(b + 0x60);
                                    r288 = f32(b + 0x6C);
                                    f32(frame.sp + 0x10) = f32(b + 0x5C);
                                    f32(frame.sp + 0x18) = r288;
                                    f32(frame.sp + 0x14) = r285 - 0.0254f;
                                    v289 = call(f_001AEE98, 0x1ABC34);
                                    v293 = i32(frame.sp + 0x18);
                                    u64(v289) = u64(frame.sp + 0x10);
                                    i32(v289 + 8) = v293;
                                    f32(v289 + 0xC) = r58;
                                    f32(v289 + 0x10) = 0.5f;
                                    i32(v289 + 0x18) = 0;
                                    i32(v289 + 0x20) = 0;
                                    i32(v289 + 0x1C) = 0;
                                    i32(v289 + 0x14) = 0;
                                    v295 = i32(self + 0xBC);
                                    i32(self + v295 * 4 + 0x9C) = v289;
                                    i32(self + 0xBC) = v295 + 1;
                                    r299 = f32(b + 0x64);
                                    r300 = f32(b + 0x6C);
                                    r301 = f32(b + 0x70);
                                    f32(frame.sp + 0x10) = f32(b + 0x58);
                                    f32(frame.sp + 0x14) = r299 - 0.0254f;
                                    f32(frame.sp + 0x18) = r300 + r301;
                                    v305 = call(f_001AEE98, 0x1ABCA8);
                                    v309 = i32(frame.sp + 0x18);
                                    u64(v305) = u64(frame.sp + 0x10);
                                    i32(v305 + 8) = v309;
                                    f32(v305 + 0xC) = r58;
                                    f32(v305 + 0x10) = 0.5f;
                                    i32(v305 + 0x18) = 0;
                                    i32(v305 + 0x20) = 0;
                                    i32(v305 + 0x1C) = 0;
                                    i32(v305 + 0x14) = 0;
                                    v311 = i32(self + 0xBC);
                                    i32(self + v311 * 4 + 0x9C) = v305;
                                    i32(self + 0xBC) = v311 + 1;
                                    r315 = f32(b + 0x64);
                                    r316 = f32(b + 0x6C);
                                    r317 = f32(b + 0x70);
                                    f32(frame.sp + 0x10) = f32(b + 0x5C);
                                    f32(frame.sp + 0x14) = r315 - 0.0254f;
                                    f32(frame.sp + 0x18) = r316 + r317;
                                    v321 = call(f_001AEE98, 0x1ABD1C);
                                    v325 = i32(frame.sp + 0x18);
                                    u64(v321) = u64(frame.sp + 0x10);
                                    i32(v321 + 8) = v325;
                                    f32(v321 + 0xC) = r58;
                                    f32(v321 + 0x10) = 0.5f;
                                    i32(v321 + 0x18) = 0;
                                    i32(v321 + 0x20) = 0;
                                    i32(v321 + 0x1C) = 0;
                                    i32(v321 + 0x14) = 0;
                                    v327 = i32(self + 0xBC);
                                    i32(self + v327 * 4 + 0x9C) = v321;
                                    i32(self + 0xBC) = v327 + 1;
                                    goto L1ABDE0;
                                }
                                v333 = call(f_00134DD0, 0x1AB7E8, b + 0x58);
                                i = 0;
                                i32(frame.sp + 0xF4) = frame.sp + 0x80;
                                i32(frame.sp + 0xEC) = frame.sp + 0x10;
                                v343 = i32(v333);
                                i32(frame.sp + 0xF0) = frame.sp + 0x30;
                                i32(frame.sp + 0xF8) = self + 0x64;
                                v346 = 0;
                                v351 = call_at(i32(v343 + 8), 0x1AB834, v333, 0x3FC550 /* "extents" */, frame.sp + 0x30, self + 0x64);
                                call_at(i32(i32(v351) + 0x34), 0x1AB850, frame.sp + 0x20, v351, 0x3FC558 /* "min" */);
                                u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
                                i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
                                call_at(i32(i32(v351) + 0x34), 0x1AB884, i32(frame.sp + 0xF0), v351, 0x3FC560 /* "max" */, 0x400000 /* "rdtrdmg.sfx" */);
                                u64(frame.sp + 0x20) = u64(frame.sp + 0x30);
                                i32(frame.sp + 0x28) = i32(frame.sp + 0x38);
                                v378 = frame.sp + 0x8C;
                                for (;;) {
                                    v384 = call_at(i32(i32(v333) + 0xC), 0x1AB950, v333, v346);
                                    if (v384 == 0) {
                                        v86 = 0;
                                        call(f_00134D60, 0x1AB968, v333);
                                        v395 = call(f_0012E870, 0x1AB978, 0xBC, 0x3FC580 /* "polyvol" */);
                                        v406 = call(f_001A0418, 0x1AB99C, v395, i32(frame.sp + 0xF8), i32(frame.sp + 0xF4), i, i32(frame.sp + 0xEC), frame.sp + 0x20, r53, r48);
                                        break;
                                    }
                                    v414 = call_at(i32(i32(v384) + 8), 0x1AB8B4, v384);
                                    if (call(f_003A7648, 0x1AB8C4, v414, 0x3FC568 /* "plane" */) != 0) {
                                        ++v346;
                                    } else {
                                        ++i;
                                        call_at(i32(i32(v384) + 0x34), 0x1AB8EC, frame.sp + 0x40, v384, 0x3FC570, 0x400000 /* "rdtrdmg.sfx" */);
                                        u64(frame.sp + 0x30) = u64(frame.sp + 0x40);
                                        i32(frame.sp + 0x38) = i32(frame.sp + 0x48);
                                        r442 = call_f_at(i32(i32(v384) + 0x24), 0x1AB918, v384, 0x3FC578);
                                        v444 = i32(frame.sp + 0x38);
                                        u64(v378 - 0xC) = u64(frame.sp + 0x30);
                                        i32(v378 - 4) = v444;
                                        f32(v378) = r442;
                                        v378 += 0x10;
                                        ++v346;
                                    }
                                }
                            }
                        }
                    }
                    v101 = v406;
                    i32(self + 0x214) = 1;
                    goto L1ABDE0;
                }
                r723 = f32(b + 0x60);
                v724 = self + 0x9C;
                v86 = 0;
                r728 = f32(b + 0x58);
                r729 = f32(b + 0x5C);
                r730 = r723 * 0.5f;
                f32(frame.sp + 0x18) = r728;
                r731 = r728 * 0.5f;
                f32(frame.sp + 0x10) = r728;
                f32(frame.sp + 0x14) = -r723 * 0.5f;
                u64(frame.sp + 0x20) = u64(frame.sp + 0x10);
                i32(frame.sp + 0x28) = i32(frame.sp + 0x18);
                r738 = -r729;
                v739 = call(f_001AEE98, 0x1AB098);
                v743 = i32(frame.sp + 0x28);
                u64(v739) = u64(frame.sp + 0x20);
                i32(v739 + 8) = v743;
                f32(v739 + 0xC) = r58;
                f32(v739 + 0x10) = 0.5f;
                i32(v739 + 0x18) = 0;
                i32(v739 + 0x20) = 0;
                i32(v739 + 0x1C) = 0;
                i32(v739 + 0x14) = 0;
                v747 = i32(self + 0xBC);
                i32(v724 + v747 * 4) = v739;
                i32(self + 0xBC) = v747 + 1;
                r753 = call_f(f_0039BB28, 0x1AB0F0, Num(1.5707965f));
                r758 = call_f(f_0039BD68, 0x1AB0FC, Num(1.5707965f));
                f32(frame.sp + 0x50) = r753;
                i32(frame.sp + 0x54) = 0;
                f32(frame.sp + 0x58) = -r758;
                i32(frame.sp + 0x5C) = 0;
                f32(frame.sp + 0x60) = 1.0f;
                i32(frame.sp + 0x64) = 0;
                r762 = f32(frame.sp + 0x20);
                r763 = f32(frame.sp + 0x24);
                r764 = f32(frame.sp + 0x28);
                r767 = f32(frame.sp + 0x64);
                f32(frame.sp + 0x20) = r762 * f32(frame.sp + 0x50) + r763 * f32(frame.sp + 0x5C) + r764 * r758;
                f32(frame.sp + 0x24) = r762 * f32(frame.sp + 0x54) + r763 * f32(frame.sp + 0x60) + r764 * r767;
                f32(frame.sp + 0x28) = r762 * f32(frame.sp + 0x58) + r763 * r767 + r764 * r753;
                f32(frame.sp + 0x68) = r758;
                i32(frame.sp + 0x6C) = 0;
                f32(frame.sp + 0x70) = r753;
                v780 = call(f_001AEE98, 0x1AB184);
                v784 = i32(frame.sp + 0x28);
                u64(v780) = u64(frame.sp + 0x20);
                i32(v780 + 8) = v784;
                f32(v780 + 0xC) = r58;
                f32(v780 + 0x10) = 0.5f;
                f32(v780 + 0x18) = r767;
                f32(v780 + 0x20) = r767;
                f32(v780 + 0x1C) = r767;
                f32(v780 + 0x14) = r767;
                r786 = f32(frame.sp + 0x20);
                r787 = f32(frame.sp + 0x24);
                r788 = f32(frame.sp + 0x28);
                r789 = f32(frame.sp + 0x5C);
                r790 = f32(frame.sp + 0x68);
                r791 = f32(frame.sp + 0x50);
                v792 = i32(self + 0xBC);
                r796 = f32(frame.sp + 0x6C);
                r797 = f32(frame.sp + 0x54);
                r799 = f32(frame.sp + 0x60);
                r804 = f32(frame.sp + 0x58);
                r805 = f32(frame.sp + 0x64);
                r807 = f32(frame.sp + 0x70);
                i32(v724 + v792 * 4) = v780;
                i32(self + 0xBC) = v792 + 1;
                f32(frame.sp + 0x20) = r786 * r791 + r787 * r789 + r788 * r790;
                f32(frame.sp + 0x24) = r786 * r797 + r787 * r799 + r788 * r796;
                f32(frame.sp + 0x28) = r786 * r804 + r787 * r805 + r788 * r807;
                v811 = call(f_001AEE98, 0x1AB234);
                v815 = i32(frame.sp + 0x28);
                u64(v811) = u64(frame.sp + 0x20);
                i32(v811 + 8) = v815;
                f32(v811 + 0xC) = r58;
                f32(v811 + 0x10) = 0.5f;
                f32(v811 + 0x18) = r767;
                f32(v811 + 0x20) = r767;
                f32(v811 + 0x1C) = r767;
                f32(v811 + 0x14) = r767;
                r817 = f32(frame.sp + 0x20);
                r818 = f32(frame.sp + 0x24);
                r819 = f32(frame.sp + 0x28);
                r820 = f32(frame.sp + 0x5C);
                r821 = f32(frame.sp + 0x68);
                r822 = f32(frame.sp + 0x50);
                v823 = i32(self + 0xBC);
                r827 = f32(frame.sp + 0x6C);
                r828 = f32(frame.sp + 0x54);
                r830 = f32(frame.sp + 0x60);
                r835 = f32(frame.sp + 0x58);
                r836 = f32(frame.sp + 0x64);
                r838 = f32(frame.sp + 0x70);
                i32(v724 + v823 * 4) = v811;
                i32(self + 0xBC) = v823 + 1;
                f32(frame.sp + 0x20) = r817 * r822 + r818 * r820 + r819 * r821;
                f32(frame.sp + 0x24) = r817 * r828 + r818 * r830 + r819 * r827;
                f32(frame.sp + 0x28) = r817 * r835 + r818 * r836 + r819 * r838;
                v842 = call(f_001AEE98, 0x1AB2E4);
                v846 = i32(frame.sp + 0x28);
                u64(v842) = u64(frame.sp + 0x20);
                i32(v842 + 8) = v846;
                f32(v842 + 0xC) = r58;
                f32(v842 + 0x10) = 0.5f;
                f32(v842 + 0x18) = r767;
                f32(v842 + 0x20) = r767;
                f32(v842 + 0x1C) = r767;
                f32(v842 + 0x14) = r767;
                f32(frame.sp + 0x30) = r738;
                v848 = i32(self + 0xBC);
                f32(frame.sp + 0x34) = r730;
                f32(frame.sp + 0x38) = r738;
                i32(v724 + v848 * 4) = v842;
                i32(self + 0xBC) = v848 + 1;
                v852 = call(f_001AEE98, 0x1AB340);
                v856 = i32(frame.sp + 0x38);
                u64(v852) = u64(frame.sp + 0x30);
                i32(v852 + 8) = v856;
                f32(v852 + 0xC) = r58;
                f32(v852 + 0x10) = 0.5f;
                f32(v852 + 0x18) = r767;
                f32(v852 + 0x20) = r767;
                f32(v852 + 0x1C) = r767;
                f32(v852 + 0x14) = r767;
                f32(frame.sp + 0x30) = r729;
                v858 = i32(self + 0xBC);
                f32(frame.sp + 0x34) = r730;
                f32(frame.sp + 0x38) = r738;
                i32(v724 + v858 * 4) = v852;
                i32(self + 0xBC) = v858 + 1;
                v862 = call(f_001AEE98, 0x1AB39C);
                v866 = i32(frame.sp + 0x38);
                u64(v862) = u64(frame.sp + 0x30);
                i32(v862 + 8) = v866;
                f32(v862 + 0xC) = r58;
                f32(v862 + 0x10) = 0.5f;
                f32(v862 + 0x18) = r767;
                f32(v862 + 0x20) = r767;
                f32(v862 + 0x1C) = r767;
                f32(v862 + 0x14) = r767;
                f32(frame.sp + 0x30) = r738;
                v868 = i32(self + 0xBC);
                f32(frame.sp + 0x34) = r730;
                f32(frame.sp + 0x38) = r729;
                i32(v724 + v868 * 4) = v862;
                i32(self + 0xBC) = v868 + 1;
                v872 = call(f_001AEE98, 0x1AB3F8);
                v876 = i32(frame.sp + 0x38);
                u64(v872) = u64(frame.sp + 0x30);
                i32(v872 + 8) = v876;
                f32(v872 + 0xC) = r58;
                f32(v872 + 0x10) = 0.5f;
                f32(v872 + 0x18) = r767;
                f32(v872 + 0x20) = r767;
                f32(v872 + 0x1C) = r767;
                f32(v872 + 0x14) = r767;
                f32(frame.sp + 0x34) = r730;
                v878 = i32(self + 0xBC);
                f32(frame.sp + 0x38) = r729;
                f32(frame.sp + 0x30) = r729;
                i32(v724 + v878 * 4) = v872;
                i32(self + 0xBC) = v878 + 1;
                v882 = call(f_001AEE98, 0x1AB454);
                v886 = i32(frame.sp + 0x38);
                u64(v882) = u64(frame.sp + 0x30);
                i32(v882 + 8) = v886;
                f32(v882 + 0xC) = r58;
                f32(v882 + 0x10) = 0.5f;
                v889 = 0x3FC4F8 /* "cone:ball-volume" */;
                f32(v882 + 0x18) = r767;
                f32(v882 + 0x20) = r767;
                f32(v882 + 0x1C) = r767;
                f32(v882 + 0x14) = r767;
            }
            v960 = i32(self + 0xBC);
            i32(v724 + v960 * 4) = v882;
            i32(self + 0xBC) = v960 + 1;
            v114 = call(f_0012E870, 0x1AB778, 0x50, v889);
            r115 = r53;
            r116 = r48;
            r117 = r731;
        }
L1AB788:
        v101 = call(f_001A1668, 0x1AB798, v114, self + 0x64, frame.sp, self, r115, r116, r117);
L1ABDE0:
        v979 = v101;
        if (v101 != 0) {
            call_at(i32(i32(v101 + 0x1C) + 0x2C), 0x1ABDF8, v979, i32(frame.sp + 0xE0));
            call(f_0017B050, 0x1ABE04, self, v101);
            i32(self + 0x1D4) = v86;
        }
    }
    v993 = i32(self + 0xBC);
    j = 0;
    if (v993 > 0) {
        for (;;) {
            v996 = j * 4;
            ++j;
            f32(i32(self + v996 + 0x9C) + 0x10) = 2.0f;
            if (j >= v993) break;
        }
    }
    u64(self + 0x1DC) = u64(self + 0x64);
    u64(self + 0x1E4) = u64(self + 0x6C);
    u64(self + 0x1EC) = u64(self + 0x74);
    u64(self + 0x1F4) = u64(self + 0x7C);
    u64(self + 0x1FC) = u64(self + 0x84);
    u64(self + 0x204) = u64(self + 0x8C);
    i32(self + 0x21C) = 0;
    v1008 = i32(b + 0x54);
    v1009 = v1008 & 1;
    if (v1009 == 0) {
        i32(0x3CE8E4) = 0;
    } else {
        v1011 = i32(0x3CE8E4);
        v1012 = v1008 & 2;
        if (v1011 == 0) {
            i32(self + 0x21C) = self;
        } else {
            v1009 = i32(0x3CE8E8);
            if (v1012 != v1009) {
                i32(self + 0x21C) = self;
            } else {
                i32(self + 0x21C) = v1011;
                v1014 = i32(v1011 + 0x21C);
                v1015 = v1011;
                if (v1014 != v1011) {
                    for (;;) {
                        v1011 = v1014;
                        v1009 = i32(v1011 + 0x21C);
                        v1014 = v1009;
                        if (v1009 == v1015) break;
                    }
                }
                i32(v1011 + 0x21C) = self;
            }
        }
        i32(0x3CE8E8) = v1012;
        i32(0x3CE8E4) = self;
    }
    return ret(v1009);
}
DECOMP_PORT(001AA860, 0)

static void decomp_001ABF80(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r12;
    Num r13;
    Num r14;
    Num r20;
    Num r21;
    Num r22;
    Num r27;
    int32_t v28;
    int32_t v37;
    Num r56;
    Num r66;
    Num r67;
    Num r68;
    Num r71;
    Num r72;
    Num r77;
    Num r78;
    Num r82;
    Num r83;
    Num r84;
    Num r90;
    r12 = f32(self + 0x104);
    r13 = f32(self + 0x108);
    r14 = f32(self + 0x10C);
    if (0.010000001f < r12 * r12 + r13 * r13 + r14 * r14) {
        r27 = f32(self + 0x8C);
    } else {
        r20 = f32(self + 0x110);
        r21 = f32(self + 0x118);
        r22 = f32(self + 0x114);
        if (!(0.010000001f < r20 * r20 + r22 * r22 + r21 * r21)) {
            v28 = i32(self + 0x210);
            goto L1AC028;
        }
        r27 = f32(self + 0x8C);
    }
    if (!(-500.0f < r27)) {
        v28 = i32(self + 0x210);
    } else {
        call(f_001AE668, 0x1AC024, self);
        v28 = i32(self + 0x210);
    }
L1AC028:
    v37 = 0x3D0000;
    if (v28 != 0) {
        if (i32(v37 - 0x2574) != 1 && !(f32(self + 0x20C) + 1.0f < f32(kRaceClock))) {
            if (i32(self + 0x214) != 0) {
                call(f_0017BBC0, 0x1AC1D4, self);
                i32(self + 0x110) = 0;
                i32(self + 0x118) = 0;
                i32(self + 0x114) = 0;
                i32(self + 0x104) = 0;
                i32(self + 0x10C) = 0;
                i32(self + 0x108) = 0;
                v37 = call(f_0017AF80, 0x1AC1FC, self, self + 0x1DC);
            } else {
                call(f_0017BBC0, 0x1AC0A0, self);
                v37 = self + 0x110;
                r56 = 0.0f;
                f32(self + 0x104) = f32(self + 0x104) * 0.99983317f;
                f32(self + 0x108) = f32(self + 0x108) * 0.99983317f;
                f32(self + 0x10C) = f32(self + 0x10C) * 0.99983317f;
                f32(self + 0x110) = f32(self + 0x110) * 0.99983317f;
                r66 = f32(v37 + 4) * 0.99983317f;
                r67 = f32(v37 + 8) * 0.99983317f;
                f32(v37 + 4) = r66;
                f32(v37 + 8) = r67;
                r68 = f32(self + 0x220);
                if (0.0f < r68) {
                    r71 = f32(self + 0x110);
                    r72 = f32(self + 0x7C);
                    r77 = r71 * r72 + r66 * f32(self + 0x80) + r67 * f32(self + 0x84);
                    r78 = abs(r77);
                    if (!(r68 < r78)) {
                        if (!(0.01f < r78)) {
                            r90 = r72 * r56;
                            goto L1AC198;
                        }
                        r83 = -r77;
                        r84 = 0.5f;
                    } else {
                        r82 = -1.0f;
                        if (r56 < r77) r82 = 1.0f;
                        r83 = -r82;
                        r84 = min(r78, r68);
                    }
                    r56 = r83 * r84;
                    r90 = r72 * r56;
L1AC198:
                    f32(self + 0x110) = r71 + r90;
                    f32(v37 + 4) = f32(v37 + 4) + f32(self + 0x80) * r56;
                    f32(v37 + 8) = f32(v37 + 8) + f32(self + 0x84) * r56;
                }
            }
        } else {
            call(f_001AE650, 0x1AC070, self);
            i32(self + 0x110) = 0;
            v37 = self + 0x110;
            i32(v37 + 8) = 0;
            i32(v37 + 4) = 0;
            i32(self + 0x104) = 0;
            i32(self + 0x10C) = 0;
            i32(self + 0x108) = 0;
        }
        if (f32(self + 0x8C) < -500.0f) v37 = call_at(i32(i32(self + 0x98) + 0x10), 0x1AC22C, self);
    }
    return ret(v37);
}
DECOMP_PORT(001ABF80, 0)

static void decomp_001AC248(void) {
    return tail(f_0017AEB8);
}
DECOMP_PORT(001AC248, 0)

static void decomp_001AC250(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v68;
    int32_t v82;
    int32_t v22;
    Num r27;
    Num r28;
    Num r29;
    Num r30;
    int32_t v36;
    int32_t v41;
    Num r46;
    Num r49;
    Num r51;
    Num r61;
    Num r62;
    if (d >= 0x64) {
        v22 = self;
        if (i32(self + 0x210) != 0) goto L1AC3D8;
        r27 = f32(b);
        r28 = f32(self + 0xC0) * 1.7777778f;
        r29 = f32(b + 4);
        r30 = f32(b + 8);
        if (!(r28 * r28 < r27 * r27 + r29 * r29 + r30 * r30)) {
            v82 = b;
            return ret(call(f_0017D338, 0x1AC3EC, v22, v82, c));
        }
        v36 = i32(self + 0x21C);
        if (v36 != 0 && i32(self + 0x218) != 0) {
            v41 = v36;
            if (i32(kRaceTick) >= 2) {
                if (v41 != self) {
                    for (;;) {
                        r46 = f32(c);
                        r49 = f32(c + 4);
                        r51 = f32(c + 8);
                        f32(frame.sp + 8) = r30 * 5.0f;
                        f32(frame.sp) = r27 * 5.0f;
                        f32(frame.sp + 4) = r29 * 5.0f;
                        i32(v41 + 0x218) = 0;
                        r61 = f32(v41 + 0x88);
                        r62 = f32(v41 + 0x8C);
                        v68 = i32(i32(v41 + 0x98) + 0x44);
                        f32(frame.sp + 0x18) = r51 + (f32(v41 + 0x90) - r51) * 0.8f;
                        f32(frame.sp + 0x10) = r46 + (r61 - r46) * 0.8f;
                        f32(frame.sp + 0x14) = r49 + (r62 - r49) * 0.8f;
                        call_at(v68, 0x1AC3BC, v41, frame.sp, frame.sp + 0x10, d, e);
                        v41 = i32(v41 + 0x21C);
                        if (v41 == self) break;
                        r27 = f32(b);
                        r29 = f32(b + 4);
                        r30 = f32(b + 8);
                    }
                }
                i32(self + 0x218) = 0;
            }
        }
        call(f_001AE668, 0x1AC3D4, self);
    }
    v22 = self;
L1AC3D8:
    v82 = b;
    return ret(call(f_0017D338, 0x1AC3EC, v22, v82, c));
}
DECOMP_PORT(001AC250, 0)

static void decomp_001AC418(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v20;
    int32_t v3 = i32(0x3CE8E0);
    i32(self + 0x98) = 0x3FC678;
    i32(0x3CE8E0) = v3 - 1;
    if (v3 == 1) {
        int32_t v16 = i32(0x3CE7D8);
        if (v16 == 0) {
            v20 = self;
            return tail(frame, f_001AE908, v20, b);
        }
        call(f_001E3150, 0x1AC46C, v16);
        i32(0x3CE7D8) = 0;
    }
    v20 = self;
    return tail(frame, f_001AE908, v20, b);
}
DECOMP_PORT(001AC418, 0)

static void decomp_001AC490(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t v5;
    int32_t v6;
    int32_t v8;
    int32_t v13;
    int32_t v14;
    v5 = i32(0x3CE8E0);
    v6 = v5;
    if (v5 > 0) {
        v8 = v5 * 5;
        v5 = call(f_001E6C10, 0x1AC4BC, v8, v8 - 1, v6);
        v13 = i32(0x3CE8E0);
        i32(0x3CE7D8) = v5;
        if (v13 > 0) {
            v5 = 0 - v13;
            v14 = v5 & 3;
            if (v14 == 0) {
                v19 = v13 - 4;
L1AC50C:
                for (;;) {
                    if (v19 != 0) break;
                    return ret(v5);
                }
            } else {
                v5 = 1;
                if (v14 < 3) {
                    v5 = v5 < v14;
                    v13 = (v5 == 0 ? v13 - 1 : v13) - 1;
                }
                v19 = v13 - 1;
                if (v19 == 0) return ret(v5);
            }
            v19 -= 4;
            goto L1AC50C;
        }
    }
    return ret(v5);
}
DECOMP_PORT(001AC490, kDiffNoResult)

static void decomp_001AC538(void) {
    Frame frame(0x30C0);
    const int32_t self = arg(0);
    int32_t v256;
    int32_t v262;
    Num r263;
    int32_t i;
    int32_t v264;
    Num r265;
    Num r266;
    Num r268;
    Num r270;
    Num r277;
    int32_t v27;
    int32_t v28;
    int32_t v30;
    int32_t v286;
    int32_t v32;
    int32_t v289;
    int32_t v39;
    int32_t v292;
    int32_t v293;
    int32_t v295;
    int32_t v298;
    int32_t v299;
    int32_t v45;
    int32_t v301;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v302;
    int32_t v303;
    int32_t v54;
    int32_t v312;
    int32_t v57;
    int32_t v317;
    int32_t v63;
    Num r66;
    Num r67;
    Num r68;
    int32_t v326;
    Num r75;
    Num r76;
    Num r77;
    int32_t v331;
    int32_t v336;
    Num r81;
    Num r82;
    Num r83;
    int32_t v350;
    int32_t v355;
    int32_t v367;
    int32_t v117;
    int32_t v374;
    int32_t v375;
    int32_t v376;
    int32_t v379;
    int32_t v380;
    int32_t v129;
    Num r130;
    Num r138;
    int32_t v394;
    int32_t v395;
    Num r141;
    int32_t v396;
    int32_t v397;
    int32_t v154;
    int32_t v155;
    Num r156;
    Num r157;
    Num r158;
    int32_t v413;
    int32_t v414;
    Num r165;
    Num r166;
    Num r167;
    int32_t v424;
    int32_t v425;
    Num r171;
    Num r172;
    Num r173;
    int32_t v429;
    int32_t v434;
    Num r208;
    Num r211;
    int32_t v212;
    int32_t v216;
    int32_t v217;
    int32_t v218;
    Num r219;
    int32_t v220;
    int32_t v228;
    Num r231;
    int32_t v236;
    Num r237;
    int32_t v238;
    Num r239;
    Num r240;
    Num r242;
    Num r244;
    Num r251;
    i = 0;
    call(f_001AE668, 0x1AC570, self);
    call(f_0017AF80, 0x1AC57C, self, self + 0x1DC);
    call(f_0017B530, 0x1AC584, self);
    v27 = i32(self + 0x20);
    if (v27 > 0) {
        v28 = i < v27;
        for (;;) {
            v30 = i * 4;
            if (v28 == 0) {
L1AC5AC:
                for (;;) {
                    v32 = 0;
                    break;
                }
            } else {
                v32 = i32(self + v30 + 0x10);
            }
            ++i;
            call_at(i32(i32(v32 + 0x1C) + 0x24), 0x1AC5C0, v32);
            v39 = i32(self + 0x20);
            if (i >= v39) break;
            v28 = i < v39;
            if (i < 0) goto L1AC5AC;
        }
    }
    v45 = i32(0x3CE8E0) - 1;
    i32(self + 0x218) = 1;
    if (i32(self + 0x238) == v45) {
        v45 = i32(0x3CE7D8);
        v47 = 0;
        if (v45 != 0) {
            v48 = 0;
            v49 = 0;
            v54 = 0x117;
            for (;;) {
                v54 -= 0x28;
                if (v54 == -1) {
                    v57 = 0;
                    if (i32(0x3CE8E0) > 0) {
                        for (;;) {
                            v63 = i32(v57 * 4 + 0x3CE7E0);
                            if (frame.sp + 0x3000 != v63 + 0x22C) {
                                f32(frame.sp + 0x3000) = f32(v63 + 0x22C) * f32(v63 + 0x1DC) + f32(v63 + 0x230) * f32(v63 + 0x1E8) + f32(v63 + 0x234) * f32(v63 + 0x1F4);
                                f32(frame.sp + 0x3004) = f32(v63 + 0x22C) * f32(v63 + 0x1E0) + f32(v63 + 0x230) * f32(v63 + 0x1EC) + f32(v63 + 0x234) * f32(v63 + 0x1F8);
                                f32(frame.sp + 0x3008) = f32(v63 + 0x22C) * f32(v63 + 0x1E4) + f32(v63 + 0x230) * f32(v63 + 0x1F0) + f32(v63 + 0x234) * f32(v63 + 0x1FC);
                            } else {
                                r66 = f32(v63 + 0x234);
                                r67 = f32(v63 + 0x22C);
                                r68 = f32(v63 + 0x230);
                                r75 = f32(v63 + 0x1E0);
                                r76 = f32(v63 + 0x1F8);
                                r77 = f32(v63 + 0x1EC);
                                r81 = f32(v63 + 0x1E4);
                                r82 = f32(v63 + 0x1F0);
                                r83 = f32(v63 + 0x1FC);
                                f32(frame.sp + 0x3000) = r67 * f32(v63 + 0x1DC) + r68 * f32(v63 + 0x1E8) + r66 * f32(v63 + 0x1F4);
                                f32(frame.sp + 0x3004) = r67 * r75 + r68 * r77 + r66 * r76;
                                f32(frame.sp + 0x3008) = r67 * r81 + r68 * r82 + r66 * r83;
                            }
                            v117 = i32(v63 + 0x224);
                            f32(frame.sp + 0x3000) = f32(frame.sp + 0x3000) + f32(v63 + 0x200);
                            f32(frame.sp + 0x3004) = f32(frame.sp + 0x3004) + f32(v63 + 0x204);
                            f32(frame.sp + 0x3008) = f32(frame.sp + 0x3008) + f32(v63 + 0x208);
                            if (v117 == 0) {
                                v216 = v57 + 1;
                                v217 = v47 + 1;
                                v218 = v49 + 1;
                                v220 = v63 + 0x64;
                            } else {
                                v129 = i32(v63 + 0x228);
                                r130 = f32(v63 + 0x200) - f32(v117 + 0x200);
                                f32(frame.sp + 0x3010) = r130;
                                r138 = f32(v63 + 0x204) - f32(v117 + 0x204);
                                f32(frame.sp + 0x3014) = r138;
                                r141 = f32(v63 + 0x208) - f32(v117 + 0x208);
                                f32(frame.sp + 0x3018) = r141;
                                if (v129 != 0) {
                                    call(f_001A05B0, 0x1AC7FC, v129, v47, v47 + 5, Num(sqrt(r130 * r130 + r138 * r138 + r141 * r141) * 1.1f + 0.5f));
                                    v117 = i32(v63 + 0x224);
                                }
                                v154 = v117 + 0x22C;
                                v155 = v117 + 0x1DC;
                                if (frame.sp + 0x3010 != v154) {
                                    f32(frame.sp + 0x3010) = f32(v117 + 0x22C) * f32(v117 + 0x1DC) + f32(v154 + 4) * f32(v155 + 0xC) + f32(v154 + 8) * f32(v155 + 0x18);
                                    f32(frame.sp + 0x3014) = f32(v117 + 0x22C) * f32(v155 + 4) + f32(v154 + 4) * f32(v155 + 0x10) + f32(v154 + 8) * f32(v155 + 0x1C);
                                    f32(frame.sp + 0x3018) = f32(v117 + 0x22C) * f32(v155 + 8) + f32(v154 + 4) * f32(v155 + 0x14) + f32(v154 + 8) * f32(v155 + 0x20);
                                } else {
                                    r156 = f32(v154 + 8);
                                    r157 = f32(v117 + 0x22C);
                                    r158 = f32(v154 + 4);
                                    r165 = f32(v155 + 4);
                                    r166 = f32(v155 + 0x1C);
                                    r167 = f32(v155 + 0x10);
                                    r171 = f32(v155 + 8);
                                    r172 = f32(v155 + 0x14);
                                    r173 = f32(v155 + 0x20);
                                    f32(frame.sp + 0x3010) = r157 * f32(v117 + 0x1DC) + r158 * f32(v155 + 0xC) + r156 * f32(v155 + 0x18);
                                    f32(frame.sp + 0x3014) = r157 * r165 + r158 * r167 + r156 * r166;
                                    f32(frame.sp + 0x3018) = r157 * r171 + r158 * r172 + r156 * r173;
                                }
                                r208 = f32(frame.sp + 0x3014);
                                r211 = f32(frame.sp + 0x3018);
                                v212 = v48 * 0x10 + frame.sp + 0x1910;
                                v216 = v57 + 1;
                                f32(frame.sp + 0x3010) = f32(frame.sp + 0x3010) + f32(v155 + 0x24);
                                v217 = v47 + 1;
                                i32(v212 - 0xC) = v47 - 1;
                                v218 = v49 + 1;
                                r219 = f32(v155 + 0x28);
                                v220 = v63 + 0x64;
                                i32(v212 - 0x10) = v47;
                                ++v48;
                                v228 = 1;
                                f32(frame.sp + 0x3014) = r208 + r219;
                                f32(frame.sp + 0x3018) = r211 + f32(v155 + 0x2C);
                                i32(v212 - 8) = 0;
                                f32(v212 - 4) = -0.5f;
                                r231 = f32(frame.sp + 0x3010);
                                for (;;) {
                                    v236 = v47 * 0x14;
                                    v47 = v217;
                                    r237 = to_float(v228) * 0.2f;
                                    v217 = v47 + 1;
                                    v238 = v236 + frame.sp;
                                    r239 = 1.0f - r237;
                                    r240 = r231 * r239;
                                    f32(v238) = r240;
                                    r242 = f32(frame.sp + 0x3014) * r239;
                                    f32(v238 + 4) = r242;
                                    r244 = f32(frame.sp + 0x3018) * r239;
                                    f32(v238 + 8) = r244;
                                    f32(v238) = r240 + f32(frame.sp + 0x3000) * r237;
                                    f32(v238 + 4) = r242 + f32(frame.sp + 0x3004) * r237;
                                    r251 = f32(frame.sp + 0x3008);
                                    f32(v238 + 0x10) = 1.0f;
                                    f32(v238 + 0xC) = 1.0f;
                                    f32(v238 + 8) = r244 + r251 * r237;
                                    for (;;) {
                                        i32(v212 + 4) = v47 - 1;
                                        v256 = v228 + 1;
                                        f32(v212 + 0xC) = -0.5f;
                                        i32(v212) = v47;
                                        i32(v212 + 8) = 0;
                                        if (v256 > 0) {
                                            v262 = v47 * 0x14;
                                            v47 = v217;
                                            r263 = to_float(v256) * 0.2f;
                                            v217 = v47 + 1;
                                            v264 = v262 + frame.sp;
                                            r265 = 1.0f - r263;
                                            r266 = f32(frame.sp + 0x3010) * r265;
                                            f32(v264) = r266;
                                            r268 = f32(frame.sp + 0x3014) * r265;
                                            f32(v264 + 4) = r268;
                                            r270 = f32(frame.sp + 0x3018) * r265;
                                            f32(v264 + 8) = r270;
                                            f32(v264) = r266 + f32(frame.sp + 0x3000) * r263;
                                            f32(v264 + 4) = r268 + f32(frame.sp + 0x3004) * r263;
                                            r277 = f32(frame.sp + 0x3008);
                                            f32(v264 + 0x10) = 1.0f;
                                            f32(v264 + 0xC) = 1.0f;
                                            f32(v264 + 8) = r270 + r277 * r263;
                                        }
                                        v212 += 0x20;
                                        v228 += 2;
                                        i32(v212 - 0xC) = v47 - 1;
                                        v48 += 2;
                                        i32(v212 - 0x10) = v47;
                                        i32(v212 - 8) = 0;
                                        f32(v212 - 4) = -0.5f;
                                        if (v228 >= 5) goto L1ACAE0;
                                        r231 = f32(frame.sp + 0x3010);
                                        if (v228 > 0) break;
                                    }
                                }
                            }
L1ACAE0:
                            v286 = v49 * 0xC;
                            v49 = v218;
                            v57 = v216;
                            v289 = v286 + frame.sp + 0x2D00;
                            v292 = v47 * 0x14;
                            i32(v289) = v47;
                            i32(v63 + 0x23C) = v47;
                            i32(v289 + 4) = v220;
                            v47 = v217;
                            i32(v289 + 8) = 0;
                            v293 = v292 + frame.sp;
                            v295 = i32(frame.sp + 0x3008);
                            u64(v293) = u64(frame.sp + 0x3000);
                            i32(v293 + 8) = v295;
                            f32(v293 + 0x10) = 1.0f;
                            v298 = v57 < i32(0x3CE8E0);
                            f32(v293 + 0xC) = 1.0f;
                            if (v298 == 0) break;
                        }
                    }
                    v299 = 0 - v48;
                    if (v48 > 0) {
                        v301 = v299 & 3;
                        v302 = frame.sp + 0x1900;
                        v303 = v48;
                        if (v301 != 0) {
                            if (v301 < 3) {
                                if (v301 >= 2) {
                                    v326 = i32(v302);
                                } else {
                                    v302 = frame.sp + 0x1910;
                                    v303 = v48 - 1;
                                    v312 = i32(frame.sp + 0x1900) * 0x14 + frame.sp;
                                    v317 = i32(frame.sp + 0x1904) * 0x14 + frame.sp;
                                    f32(frame.sp + 0x3000) = f32(v312) - f32(v317);
                                    f32(frame.sp + 0x3004) = f32(v312 + 4) - f32(v317 + 4);
                                    f32(frame.sp + 0x3008) = f32(v312 + 8) - f32(v317 + 8);
                                    i32(frame.sp + 0x1908) = 0;
                                    v326 = i32(v302);
                                }
                                --v303;
                                v331 = v326 * 0x14 + frame.sp;
                                v336 = i32(v302 + 4) * 0x14 + frame.sp;
                                f32(frame.sp + 0x3000) = f32(v331) - f32(v336);
                                f32(frame.sp + 0x3004) = f32(v331 + 4) - f32(v336 + 4);
                                f32(frame.sp + 0x3008) = f32(v331 + 8) - f32(v336 + 8);
                                i32(v302 + 8) = 0;
                                v302 += 0x10;
                            }
                            --v303;
                            v350 = i32(v302) * 0x14 + frame.sp;
                            v355 = i32(v302 + 4) * 0x14 + frame.sp;
                            f32(frame.sp + 0x3000) = f32(v350) - f32(v355);
                            f32(frame.sp + 0x3004) = f32(v350 + 4) - f32(v355 + 4);
                            f32(frame.sp + 0x3008) = f32(v350 + 8) - f32(v355 + 8);
                            i32(v302 + 8) = 0;
                            v302 += 0x10;
                            if (v303 == 0) goto L1ACDC0;
                        }
                        for (;;) {
                            v367 = v302 + 0x20;
                            v303 -= 4;
                            v374 = i32(v302 + 0x14);
                            v375 = i32(v302) * 0x14 + frame.sp;
                            v376 = i32(v302 + 4) * 0x14 + frame.sp;
                            v379 = v302 + 0x30;
                            v380 = i32(v302 + 0x10);
                            f32(frame.sp + 0x3000) = f32(v375) - f32(v376);
                            f32(frame.sp + 0x3004) = f32(v375 + 4) - f32(v376 + 4);
                            v394 = i32(v367 + 4);
                            v395 = v380 * 0x14 + frame.sp;
                            v396 = v374 * 0x14 + frame.sp;
                            v397 = i32(v302 + 0x20);
                            f32(frame.sp + 0x3008) = f32(v375 + 8) - f32(v376 + 8);
                            i32(v302 + 8) = 0;
                            f32(frame.sp + 0x3000) = f32(v395) - f32(v396);
                            f32(frame.sp + 0x3004) = f32(v395 + 4) - f32(v396 + 4);
                            f32(frame.sp + 0x3008) = f32(v395 + 8) - f32(v396 + 8);
                            v413 = v397 * 0x14 + frame.sp;
                            i32(v302 + 0x18) = 0;
                            v414 = v394 * 0x14 + frame.sp;
                            f32(frame.sp + 0x3000) = f32(v413) - f32(v414);
                            f32(frame.sp + 0x3004) = f32(v413 + 4) - f32(v414 + 4);
                            f32(frame.sp + 0x3008) = f32(v413 + 8) - f32(v414 + 8);
                            v424 = i32(v302 + 0x30);
                            v425 = i32(v379 + 4);
                            v302 += 0x40;
                            i32(v367 + 8) = 0;
                            v429 = v424 * 0x14 + frame.sp;
                            v434 = v425 * 0x14 + frame.sp;
                            f32(frame.sp + 0x3000) = f32(v429) - f32(v434);
                            f32(frame.sp + 0x3004) = f32(v429 + 4) - f32(v434 + 4);
                            f32(frame.sp + 0x3008) = f32(v429 + 8) - f32(v434 + 8);
                            i32(v379 + 8) = 0;
                            if (v303 == 0) break;
                        }
                    }
L1ACDC0:
                    v45 = call(f_001E3168, 0x1ACDE4, i32(0x3CE7D8), v47, frame.sp, v48, frame.sp + 0x1900, v49, frame.sp + 0x2D00);
                    break;
                }
            }
        }
    }
    return ret(v45);
}
DECOMP_PORT(001AC538, 0)

static void decomp_001ACE18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r39;
    call(f_001ABF80, 0x1ACE2C, self);
    uint64_t v11 = self + 0x104;
    if (i32(self + 0x210) != 0) {
        i32(self + 0x104) = 0;
        i32(v11 + 8) = 0;
        i32(v11 + 4) = 0;
        f32(self + 0x110) = f32(self + 0x110) * 0.9f;
        f32(self + 0x114) = f32(self + 0x114) * 0.9f;
        f32(self + 0x118) = f32(self + 0x118) * 0.9f;
        if (frame.sp != self + 0x70 && frame.sp != self + 0x1E8) {
            Num r28 = f32(self + 0x1E8);
            f32(frame.sp) = f32(self + 0x74) * f32(self + 0x1F0) - f32(self + 0x78) * f32(self + 0x1EC);
            Num r31 = f32(self + 0x70);
            f32(frame.sp + 4) = f32(self + 0x78) * r28 - r31 * f32(self + 0x1F0);
            r39 = r31 * f32(self + 0x1EC) - f32(self + 0x74) * r28;
        } else {
            Num r40 = f32(self + 0x78);
            Num r41 = f32(self + 0x1EC);
            Num r42 = f32(self + 0x74);
            Num r43 = f32(self + 0x1F0);
            Num r44 = f32(self + 0x1E8);
            Num r47 = f32(self + 0x70);
            r39 = r47 * r41 - r42 * r44;
            f32(frame.sp) = r42 * r43 - r40 * r41;
            f32(frame.sp + 4) = r40 * r44 - r47 * r43;
        }
        f32(frame.sp + 8) = r39;
        Num r56 = f32(frame.sp);
        if (f32(self + 0x74) < 0.92f) {
            Num r62 = f32(frame.sp + 4);
            f32(self + 0x110) = f32(self + 0x110) + r56 * 0.1f;
            f32(self + 0x114) = f32(self + 0x114) + r62 * 0.1f;
            f32(self + 0x118) = f32(self + 0x118) + f32(frame.sp + 8) * 0.1f;
        }
        v11 = u64(self + 0x200);
        u64(self + 0x88) = v11;
        i32(self + 0x90) = i32(self + 0x208);
    }
    return ret(v11);
}
DECOMP_PORT(001ACE18, 0)

static void decomp_001ACFA0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = call(f_0017B020, 0x1ACFB4, self, b);
    uint64_t v11 = u64(self + 0x3C);
    uint64_t v12 = u64(self + 0x44);
    uint64_t v13 = u64(self + 0x4C);
    u64(v7) = u64(self + 0x34);
    u64(v7 + 8) = v11;
    u64(v7 + 0x10) = v12;
    u64(v7 + 0x18) = v13;
    uint64_t v15 = u64(self + 0x5C);
    u64(v7 + 0x20) = u64(self + 0x54);
    u64(v7 + 0x28) = v15;
    int32_t v16 = i32(self + 0x224);
    i16(v7 + 0x30) = u16(self + 0x94);
    if (v16 != 0) {
        if (frame.sp != self + 0x22C) {
            Num r43 = f32(self + 0x22C);
            Num r52 = f32(self + 0x68);
            f32(frame.sp) = r43 * f32(self + 0x64) + f32(self + 0x230) * f32(self + 0x70) + f32(self + 0x234) * f32(self + 0x7C);
            Num r60 = f32(self + 0x6C);
            f32(frame.sp + 4) = r43 * r52 + f32(self + 0x230) * f32(self + 0x74) + f32(self + 0x234) * f32(self + 0x80);
            f32(frame.sp + 8) = r43 * r60 + f32(self + 0x230) * f32(self + 0x78) + f32(self + 0x234) * f32(self + 0x84);
        } else {
            Num r25 = f32(frame.sp);
            Num r26 = f32(frame.sp + 4);
            Num r27 = f32(frame.sp + 8);
            Num r31 = f32(self + 0x68);
            Num r32 = f32(self + 0x80);
            Num r33 = f32(self + 0x74);
            Num r37 = f32(self + 0x6C);
            Num r38 = f32(self + 0x78);
            Num r39 = f32(self + 0x84);
            f32(frame.sp) = r25 * f32(self + 0x64) + r26 * f32(self + 0x70) + r27 * f32(self + 0x7C);
            f32(frame.sp + 4) = r25 * r31 + r26 * r33 + r27 * r32;
            f32(frame.sp + 8) = r25 * r37 + r26 * r38 + r27 * r39;
        }
        f32(frame.sp) = f32(frame.sp) + f32(self + 0x88);
        f32(frame.sp + 4) = f32(frame.sp + 4) + f32(self + 0x8C);
        f32(frame.sp + 8) = f32(frame.sp + 8) + f32(self + 0x90);
        if (frame.sp + 0x10 != v16 + 0x22C) {
            f32(frame.sp + 0x10) = f32(v16 + 0x22C) * f32(v16 + 0x64) + f32(v16 + 0x230) * f32(v16 + 0x70) + f32(v16 + 0x234) * f32(v16 + 0x7C);
            f32(frame.sp + 0x14) = f32(v16 + 0x22C) * f32(v16 + 0x68) + f32(v16 + 0x230) * f32(v16 + 0x74) + f32(v16 + 0x234) * f32(v16 + 0x80);
            f32(frame.sp + 0x18) = f32(v16 + 0x22C) * f32(v16 + 0x6C) + f32(v16 + 0x230) * f32(v16 + 0x78) + f32(v16 + 0x234) * f32(v16 + 0x84);
        } else {
            Num r81 = f32(v16 + 0x234);
            Num r82 = f32(v16 + 0x22C);
            Num r83 = f32(v16 + 0x230);
            Num r90 = f32(v16 + 0x68);
            Num r91 = f32(v16 + 0x80);
            Num r92 = f32(v16 + 0x74);
            Num r96 = f32(v16 + 0x6C);
            Num r97 = f32(v16 + 0x78);
            Num r98 = f32(v16 + 0x84);
            f32(frame.sp + 0x10) = r82 * f32(v16 + 0x64) + r83 * f32(v16 + 0x70) + r81 * f32(v16 + 0x7C);
            f32(frame.sp + 0x14) = r82 * r90 + r83 * r92 + r81 * r91;
            f32(frame.sp + 0x18) = r82 * r96 + r83 * r97 + r81 * r98;
        }
        v7 = v16 + 0x88;
        f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + f32(v16 + 0x88);
        f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + f32(v7 + 4);
        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + f32(v7 + 8);
    }
    return ret(v7);
}
DECOMP_PORT(001ACFA0, 0)

static void decomp_001AD270(void) {
    Frame frame(0xFC0);
    int32_t v39;
    int32_t v63;
    int32_t v3 = i32(0x3CE7D8);
    if (v3 != 0) {
        int32_t v16 = 0x137;
        for (;;) {
            v16 -= 4;
            if (v16 == -1) {
                i32(frame.sp + 0xED0) = 0;
                f32(frame.sp + 0xED4) = -10000.0f;
                i32(frame.sp + 0xED8) = 0;
                i32(frame.sp + 0xEE0) = 0;
                f32(frame.sp + 0xEE4) = 1.0f;
                int32_t v25 = i32(0x3CE7D8);
                i32(frame.sp + 0xF70) = 0x13C;
                i32(frame.sp + 0xEE8) = 0;
                i32(frame.sp + 0xEF0) = 0;
                i32(frame.sp + 0xEF4) = 0;
                i32(frame.sp + 0xEF8) = 0;
                i32(frame.sp + 0xF00) = 0;
                i32(frame.sp + 0xF04) = 0;
                i32(frame.sp + 0xF08) = 0;
                call(f_001E6AC0, 0x1AD328, v25, frame.sp, frame.sp + 0xF70, frame.sp + 0xED0, frame.sp + 0xEE0, frame.sp + 0xEF0);
                v3 = i32(0x3CE8E0);
                int32_t v29 = 0;
                if (v3 <= 0) break;
                for (;;) {
                    int32_t v34 = i32(v29 * 4 + 0x3CE7E0);
                    int32_t v35 = i32(v34 + 0x224);
                    if (v35 == 0) {
                        v39 = v29 + 1;
                        v63 = i32(0x3CE8E0);
                    } else {
                        int32_t v37 = i32(v35 + 0x23C);
                        int32_t v38 = i32(v34 + 0x23C);
                        v39 = v29 + 1;
                        i32(frame.sp + 0xF10) = 0;
                        int32_t i = 0;
                        i32(frame.sp + 0xF14) = v29;
                        i32(frame.sp + 0xF18) = v38 - v37 + 1;
                        if (v38 - v37 + 1 > 0) {
                            for (;;) {
                                int32_t v49 = (v37 + i) * 0xC + frame.sp;
                                int32_t v52 = i * 0xC;
                                ++i;
                                int32_t v53 = v52 + frame.sp + 0xF1C;
                                int32_t v55 = i32(v49 + 8);
                                u64(v53) = u64(v49);
                                i32(v53 + 8) = v55;
                                if (i >= i32(frame.sp + 0xF18)) break;
                            }
                        }
                        call(f_00177328, 0x1AD3D4, 8, frame.sp + 0xF10, 0x54);
                        v63 = i32(0x3CE8E0);
                    }
                    v29 = v39;
                    v3 = v29 < v63;
                    if (v3 == 0) return ret(v3);
                }
            }
        }
    }
    return ret(v3);
}
DECOMP_PORT(001AD270, kDiffNoResult)

static void decomp_001AD410(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0017B470, 0x1AD42C, self, b);
    int32_t v13 = i32(b + 0x18);
    i32(self + 0x210) = i32(b + 0x1C);
    int32_t v14 = call(f_00179948, 0x1AD43C, v13);
    uint64_t v18 = u64(v14 + 8);
    uint64_t v19 = u64(v14 + 0x10);
    uint64_t v20 = u64(v14 + 0x18);
    u64(self + 0x1E0) = u64(v14);
    u64(self + 0x1E8) = v18;
    u64(self + 0x1F0) = v19;
    u64(self + 0x1F8) = v20;
    uint64_t v22 = u64(v14 + 0x28);
    u64(self + 0x200) = u64(v14 + 0x20);
    u64(self + 0x208) = v22;
    f32(self + 0x208) = f32(self + 0x208) - 0.1016f;
    int32_t v31 = i32(v14 + 0x3C);
    i32(self + 0x214) = 0;
    i32(v31) = self;
    i32(v31 + 4) = self + 0x64;
    call(f_0017AF80, 0x1AD4D4, self, self + 0x1E0);
    return tail(frame, f_0017AFF8, self, b + 0x20);
}
DECOMP_PORT(001AD410, kDiffNoResult)

static void decomp_001AD4F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r128;
    Num r134;
    Num r135;
    Num r136;
    int32_t v9;
    int32_t v15;
    Num r140;
    int32_t v17;
    int32_t v43;
    Num r66;
    Num r67;
    Num r68;
    Num r69;
    Num r70;
    Num r73;
    Num r78;
    Num r97;
    Num r98;
    Num r99;
    Num r100;
    Num r103;
    Num r108;
    Num r109;
    Num r110;
    Num r116;
    Num r122;
    Num r123;
    Num r124;
    if (i32(self + 0x1D0) > 0) i32(self + 0x214) = 0x14;
    v9 = i32(self + 0x214);
    if (v9 > 0) {
        call(f_0017BBC0, 0x1AD524, self);
        v15 = i32(self + 0x214);
        i32(self + 0x214) = v15 - 1;
        if (v15 != 1) {
            v17 = self + 0x110;
        } else {
            v17 = self + 0x110;
            i32(self + 0x110) = 0;
            i32(v17 + 4) = 0;
            i32(v17 + 8) = 0;
        }
        f32(self + 0x110) = f32(self + 0x110) * 0.95f;
        f32(v17 + 4) = f32(v17 + 4) * 0.95f;
        f32(v17 + 8) = f32(v17 + 8) * 0.95f;
        i32(self + 0x104) = 0;
        f32(self + 0x114) = f32(self + 0x114) * 0.9f;
        i32(self + 0x10C) = 0;
        i32(self + 0x108) = 0;
        call(f_0017AF58, 0x1AD5B0, self, self + 0x204);
        v9 = self + 0x64;
        v43 = v9;
        if (-0.0872f < f32(v9 + 0x1C)) {
            f32(v9 + 0x1C) = -0.0872f;
            if (v9 != self + 0x70 && v9 != self + 0x7C) {
                f32(self + 0x64) = f32(self + 0x74) * f32(self + 0x84) - f32(self + 0x78) * f32(self + 0x80);
                f32(v9 + 4) = f32(self + 0x78) * f32(self + 0x7C) - f32(self + 0x70) * f32(self + 0x84);
                f32(v9 + 8) = f32(self + 0x70) * f32(self + 0x80) - f32(self + 0x74) * f32(self + 0x7C);
            } else {
                r66 = f32(self + 0x74);
                r67 = f32(self + 0x84);
                r68 = f32(self + 0x78);
                r69 = f32(self + 0x80);
                r70 = f32(self + 0x7C);
                r73 = f32(self + 0x70);
                f32(self + 0x64) = r66 * r67 - r68 * r69;
                f32(v9 + 8) = r73 * r69 - r66 * r70;
                f32(v9 + 4) = r68 * r70 - r73 * r67;
            }
            if (self + 0x70 == self + 0x7C) {
                r78 = f32(self + 0x84);
            } else {
                if (self + 0x70 != v43) {
                    f32(self + 0x70) = f32(self + 0x80) * f32(v43 + 8) - f32(self + 0x84) * f32(v43 + 4);
                    f32(self + 0x74) = f32(self + 0x84) * f32(self + 0x64) - f32(self + 0x7C) * f32(v43 + 8);
                    f32(self + 0x78) = f32(self + 0x7C) * f32(v43 + 4) - f32(self + 0x80) * f32(self + 0x64);
                    goto L1AD724;
                }
                r78 = f32(self + 0x84);
            }
            r97 = f32(v43 + 4);
            r98 = f32(self + 0x80);
            r99 = f32(v43 + 8);
            r100 = f32(self + 0x64);
            r103 = f32(self + 0x7C);
            f32(self + 0x70) = r98 * r99 - r78 * r97;
            f32(self + 0x78) = r103 * r97 - r98 * r100;
            f32(self + 0x74) = r78 * r100 - r103 * r99;
L1AD724:
            r108 = f32(v9 + 8);
            r109 = f32(self + 0x64);
            r110 = f32(v9 + 4);
            r116 = rsqrt(1.0f, r109 * r109 + r110 * r110 + r108 * r108);
            f32(self + 0x64) = r109 * r116;
            f32(v9 + 4) = f32(v9 + 4) * r116;
            f32(v9 + 8) = f32(v9 + 8) * r116;
            r122 = f32(self + 0x70);
            r123 = f32(self + 0x78);
            r124 = f32(self + 0x74);
            r128 = rsqrt(1.0f, r122 * r122 + r124 * r124 + r123 * r123);
            f32(self + 0x70) = r122 * r128;
            f32(self + 0x74) = f32(self + 0x74) * r128;
            f32(self + 0x78) = f32(self + 0x78) * r128;
            r134 = f32(self + 0x7C);
            r135 = f32(self + 0x84);
            r136 = f32(self + 0x80);
            r140 = rsqrt(1.0f, r134 * r134 + r136 * r136 + r135 * r135);
            f32(self + 0x7C) = r134 * r140;
            f32(self + 0x80) = f32(self + 0x80) * r140;
            f32(self + 0x84) = f32(self + 0x84) * r140;
        }
    }
    return ret(v9);
}
DECOMP_PORT(001AD4F0, 0)

static void decomp_001AE088(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017B530, 0x1AE09C, self);
    i32(self + 0x1DC) = -1;
    return ret(-1);
}
DECOMP_PORT(001AE088, 0)

static void decomp_001AE0B8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0017B470, 0x1AE0D0, self, b);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    int32_t v15 = call(f_0012E870, 0x1AE0F0, 0x50, 0x3FC628 /* "chunk-volume" */);
    int32_t v28 = call(f_001A1668, 0x1AE11C, v15, self + 0x64, frame.sp, self, Num(8759.842f), Num(0.5f), Num(0.5f));
    int32_t v33 = call(f_0017B050, 0x1AE128, self, v28);
    i32(self + 0x1D4) = 1;
    return ret(v33);
}
DECOMP_PORT(001AE0B8, 0)

static void decomp_001AE140(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017D898, 0x1AE154, self);
    i32(self + 0x1DC) = -1;
    i32(self + 0x98) = 0x3FC768;
    i32(self + 0x1E0) = -1;
    return ret(self);
}
DECOMP_PORT(001AE140, 0)

static void decomp_001AE430(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    i32(self + 0xC) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    int32_t v6 = i32(b + 8);
    u64(self) = u64(b);
    i32(self + 8) = v6;
    Num r8 = x0 * 0.002f;
    i32(self + 0xC) = c;
    uint64_t v11 = u64(d);
    int32_t v12 = i32(d + 8);
    u64(self + 0x10) = v11;
    i32(self + 0x18) = v12;
    f32(self + 0x20) = r8;
    f32(self + 0x24) = x1;
    f32(self + 0x1C) = x0;
    return ret_f(r8, v11);
}
DECOMP_PORT(001AE430, kDiffFloatRet)

static void decomp_001AE490(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001AE490, 0)

static void decomp_001AE498(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017AF80, 0x1AE4B0, self, self + 0x1E0);
    call(f_0017B530, 0x1AE4B8, self);
    i32(self + 0x214) = 1;
    return ret(1);
}
DECOMP_PORT(001AE498, 0)

static void decomp_001AE4D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017D898, 0x1AE4E4, self);
    i32(self + 0x98) = 0x3FC6C8;
    return ret(self);
}
DECOMP_PORT(001AE4D0, 0)

static void decomp_001AE508(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x224) = 0;
    i32(self + 0x228) = 0;
    call(f_001AA860, 0x1AE52C, self, b);
    Num r12 = f32(b + 0x5C);
    int32_t v13 = self + 0x22C;
    i32(self + 0x22C) = 0;
    int32_t v14 = i32(self + 0x238);
    f32(v13 + 4) = r12;
    i32(v13 + 8) = 0;
    i32(self + 0x224) = 0;
    if (v14 > 0) {
        int32_t v21 = i32(v14 * 4 + 0x3CE7DC);
        v13 = self + 0x88;
        Num r22 = f32(v13 + 4);
        Num r25 = f32(v13 + 8);
        Num r26 = f32(v21 + 0x88) - f32(self + 0x88);
        f32(frame.sp) = r26;
        Num r30 = f32(v21 + 0x8C) - r22;
        f32(frame.sp + 4) = r30;
        Num r32 = f32(v21 + 0x90) - r25;
        f32(frame.sp + 8) = r32;
        if (r26 * r26 + r30 * r30 + r32 * r32 < 16.0f) {
            i32(self + 0x224) = v21;
            v13 = call(f_00331E48, 0x1AE5CC, 0x3FC5F8 /* "fencepole: binding to %p" */, v21);
        }
    }
    return ret(v13);
}
DECOMP_PORT(001AE508, 0)

static void decomp_001AE5E0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017D898, 0x1AE5F4, self);
    int32_t v11 = i32(0x3CE8E0);
    i32(self + 0x98) = 0x3FC678;
    if (v11 == 0) i32(0x3CE7D8) = 0;
    i32(self + 0x238) = v11;
    i32(0x3CE8E0) = v11 + 1;
    i32(v11 * 4 + 0x3CE7E0) = self;
    i32(self + 0x23C) = -1;
    return ret(self);
}
DECOMP_PORT(001AE5E0, 0)

static void decomp_001AE650(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x210);
    if (v1 != 0) i32(self + 0x210) = 0;
    return ret(v1);
}
DECOMP_PORT(001AE650, kDiffNoResult)

static void decomp_001AE668(void) {
    const int32_t self = arg(0);
    Num r2 = f32(kRaceClock);
    i32(self + 0x210) = 1;
    f32(self + 0x20C) = r2;
    return ret(1);
}
DECOMP_PORT(001AE668, kDiffNoResult)

static void decomp_001AE680(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    i = 0;
    call(f_001AE668, 0x1AE6A0, self);
    call(f_0017AF80, 0x1AE6AC, self, self + 0x1DC);
    call(f_0017B530, 0x1AE6B4, self);
    v21 = i32(self + 0x20);
    v22 = self + 0x10;
    if (v21 > 0) {
        v23 = 0;
        for (;;) {
            if (i < v21) v23 = i32(v22);
            for (;;) {
                ++i;
                v22 += 4;
                call_at(i32(i32(v23 + 0x1C) + 0x24), 0x1AE6E8, v23);
                v21 = i32(self + 0x20);
                if (i >= v21) goto L1AE6F8;
                v23 = 0;
                if (i >= 0) break;
            }
        }
    }
L1AE6F8:
    i32(self + 0x218) = 1;
    return ret(1);
}
DECOMP_PORT(001AE680, 0)

static void decomp_001AE718(void) {
    const int32_t self = arg(0);
    Num r4;
    Num r5;
    Num r36;
    Num r11;
    Num r12;
    Num r13;
    Num r14;
    Num r21;
    Num r22;
    Num r28;
    r4 = f32(self + 0x110);
    r5 = f32(self + 0x7C);
    r11 = r4 * r5 + f32(self + 0x114) * f32(self + 0x80) + f32(self + 0x118) * f32(self + 0x84);
    r12 = f32(self + 0x220);
    r13 = abs(r11);
    r14 = 0.0f;
    if (!(r12 < r13)) {
        if (!(0.01f < r13)) {
            r28 = r5 * r14;
            goto L1AE7C8;
        }
        r21 = -r11;
        r22 = 0.5f;
    } else {
        if (!(r14 < r11)) {
            r21 = 1.0f;
        } else {
            r21 = -1.0f;
        }
        r22 = min(r13, r12);
    }
    r14 = r21 * r22;
    r28 = r5 * r14;
L1AE7C8:
    f32(self + 0x110) = r4 + r28;
    f32(self + 0x114) = f32(self + 0x114) + f32(self + 0x80) * r14;
    r36 = f32(self + 0x84) * r14;
    f32(self + 0x118) = f32(self + 0x118) + r36;
    return ret_f(r36, self + 0x110);
}
DECOMP_PORT(001AE718, kDiffFloatRet)

static void decomp_001AE800(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017D898, 0x1AE814, self);
    i32(self + 0x98) = 0x3FC7B8;
    return ret(self);
}
DECOMP_PORT(001AE800, 0)

static void decomp_001AE838(void) {
    Frame frame(0x10);
    int32_t v16;
    int32_t v3 = call(f_00179AE8, 0x1AE848);
    if (i32(v3 + 0x50) != 0xC) {
        int32_t v22 = call(f_0012E870, 0x1AE884, 0x224, 0x3FC438 /* "obst" */);
        v16 = call(f_001AE800, 0x1AE88C, v22);
    } else {
        int32_t v12 = call(f_0012E870, 0x1AE868, 0x240, 0x3FC428 /* "fencepst" */);
        v16 = call(f_001AE5E0, 0x1AE870, v12);
    }
    return ret(v16);
}
DECOMP_PORT(001AE838, 0)

static void decomp_001AE898(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(001AE898, 0)

static void decomp_001AE8A8(void) {
    return ret(0);
}
DECOMP_PORT(001AE8A8, 0)

static void decomp_001AE8B0(void) {
    return ret(0);
}
DECOMP_PORT(001AE8B0, 0)

static void decomp_001AE8B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0017DA48, self, b);
}
DECOMP_PORT(001AE8B8, 0)

static void decomp_001AE8C0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1FC));
}
DECOMP_PORT(001AE8C0, 0)

static void decomp_001AE8C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001AE938, self, b);
}
DECOMP_PORT(001AE8C8, 0)

static void decomp_001AE8D0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1E4));
}
DECOMP_PORT(001AE8D0, kDiffFloatRet)

static void decomp_001AE8D8(void) {
    const int32_t self = arg(0);
    return ret(~i32(self + 0x1DC) != 0);
}
DECOMP_PORT(001AE8D8, 0)

static void decomp_001AE8E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001AE938, self, b);
}
DECOMP_PORT(001AE8E8, 0)

static void decomp_001AE8F0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x1DC);
}
DECOMP_PORT(001AE8F0, 0)

static void decomp_001AE8F8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x210));
}
DECOMP_PORT(001AE8F8, 0)

static void decomp_001AE900(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x210));
}
DECOMP_PORT(001AE900, 0)

static void decomp_001AE908(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3CE8E4) = 0;
    i32(self + 0x98) = 0x3FC7B8;
    return tail(f_001AE938, self, b);
}
DECOMP_PORT(001AE908, 0)

static void decomp_001AE920(void) {
    return ret(0);
}
DECOMP_PORT(001AE920, 0)

static void decomp_001AE928(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001AE928, 0)

static void decomp_001AE930(void) {
    return ret(0);
}
DECOMP_PORT(001AE930, 0)

static void decomp_001AE938(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0017DA48, self, b);
}
DECOMP_PORT(001AE938, 0)

static void decomp_001AE940(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r16;
    Num r17;
    Num r18;
    Num r19;
    Num r20;
    Num r30;
    Num r36;
    Num r37;
    Num r42;
    Num r51;
    int32_t v53;
    Num r56;
    Num r57;
    Num r59;
    Num r60;
    Num r62;
    Num r63;
    Num r65;
    Num r73;
    int32_t v75;
    Num r79;
    Num r80;
    Num r83;
    Num r89;
    Num r105;
    Num r107;
    Num r108;
    Num r109;
    Num r110;
    Num r111;
    Num r114;
    Num r118;
    Num r119;
    Num r126;
    Num r128;
    Num r134;
    Num r137;
    Num r138;
    Num r142;
    Num r144;
    Num r150;
    Num r159;
    Num r163;
    Num r168;
    Num r173;
    Num r175;
    Num r184;
    Num r185;
    Num r186;
    Num r190;
    Num r194;
    Num r197;
    Num r200;
    Num r204;
    Num r206;
    int32_t v225;
    int32_t v238;
    Num r240;
    Num r243;
    int32_t v244;
    int32_t v249;
    if (frame.sp + 0x20 != self) {
        r20 = f32(self);
        r16 = f32(self + 4);
        r17 = f32(self + 8);
        r18 = f32(b + 0x70);
        r19 = f32(b + 0x7C);
    } else {
        r16 = f32(self + 4);
        r17 = f32(self + 8);
        r18 = f32(b + 0x70);
        r19 = f32(b + 0x7C);
        r20 = f32(frame.sp + 0x20);
    }
    r30 = r20 * f32(b + 0x68) + r16 * f32(b + 0x74) + r17 * f32(b + 0x80);
    r36 = r20 * f32(b + 0x6C) + r16 * f32(b + 0x78) + r17 * f32(b + 0x84);
    f32(frame.sp + 0x20) = r20 * f32(b + 0x64) + r16 * r18 + r17 * r19;
    f32(frame.sp + 0x24) = r30;
    f32(frame.sp + 0x28) = r36;
    r37 = f32(b + 0x88);
    i32(frame.sp + 0x80) = 0;
    r42 = f32(frame.sp + 0x20) + r37;
    f32(frame.sp + 0x20) = r42;
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(b + 0x8C);
    r51 = f32(frame.sp + 0x28) + f32(b + 0x90);
    f32(frame.sp + 0x28) = r51;
    v53 = call(f_002123F8, 0x1AEA44, b + 0x94, frame.sp, frame.sp + 0x10, frame.sp + 0x80, r42, r51);
    r56 = f32(frame.sp);
    if (v53 == 0) {
        r57 = f32(frame.sp + 0x20);
        r59 = f32(frame.sp + 0x24);
        r62 = f32(frame.sp + 0x28);
        v75 = b + 0x88;
    } else {
        r57 = f32(frame.sp + 0x20);
        r59 = f32(frame.sp + 0x24);
        r60 = r56 - r57;
        r62 = f32(frame.sp + 0x28);
        r63 = f32(frame.sp + 4) - r59;
        r65 = f32(frame.sp + 8) - r62;
        r73 = r60 * f32(frame.sp + 0x10) + r63 * f32(frame.sp + 0x14) + r65 * f32(frame.sp + 0x18);
        f32(frame.sp + 0x30) = r60;
        f32(frame.sp + 0x34) = r63;
        f32(frame.sp + 0x38) = r65;
        if (!(0.15f < r73)) goto L1AEB1C;
        v75 = b + 0x88;
    }
    r79 = r57 - f32(b + 0x88);
    r80 = r62 - f32(v75 + 8);
    r83 = r59 - f32(v75 + 4);
    r73 = 0.2f;
    r89 = rsqrt(1.0f, r79 * r79 + r83 * r83 + r80 * r80);
    f32(frame.sp + 0x18) = -(r80 * r89);
    f32(frame.sp + 0x10) = -(r79 * r89);
    f32(frame.sp + 0x14) = -(r83 * r89);
L1AEB1C:
    if (!(0.0f < r73)) {
        f32(self + 0x18) = 0.0f;
        v238 = self + 0x18;
        f32(v238 + 8) = 0.0f;
        f32(v238 + 4) = 0.0f;
    } else {
        call(f_0017D770, 0x1AEB44, b, frame.sp + 0x30, frame.sp + 0x20);
        r105 = f32(frame.sp + 0x30);
        r107 = f32(frame.sp + 0x10);
        r108 = f32(frame.sp + 0x34);
        r109 = f32(frame.sp + 0x14);
        r110 = f32(frame.sp + 0x38);
        r111 = f32(frame.sp + 0x18);
        r114 = r105 * r107 + r108 * r109 + r110 * r111;
        r118 = -r114;
        r119 = f32(self + 0x18);
        r126 = r105 + r107 * r118;
        r128 = r108 + r109 * r118;
        f32(frame.sp + 0x40) = r126;
        f32(frame.sp + 0x48) = r110 + r111 * r118;
        f32(frame.sp + 0x44) = r128;
        f32(self + 0x18) = r119 + r126 * 0.016683351f;
        r134 = f32(self + 0x1C) + r128 * 0.016683351f;
        f32(self + 0x1C) = r134;
        r137 = f32(self + 0x20) + f32(frame.sp + 0x48) * 0.016683351f;
        f32(self + 0x20) = r137;
        r138 = f32(self + 0x18);
        r142 = sqrt(r138 * r138 + r134 * r134 + r137 * r137);
        if (!(0.02f < r142)) {
            r150 = f32(self + 0x14);
        } else {
            r144 = 0.02f / r142;
            f32(self + 0x18) = r138 * r144;
            f32(self + 0x1C) = f32(self + 0x1C) * r144;
            f32(self + 0x20) = f32(self + 0x20) * r144;
            r138 = f32(self + 0x18);
            r150 = f32(self + 0x14);
        }
        if (!(abs(r150) <= 1.1920929e-07f)) {
            r163 = max(r73 * f32(self + 0xC) - r114 * r150, 0.0f);
        } else {
            r159 = r73 * f32(self + 0xC);
            if (0.0f <= r114) r159 *= 0.2f;
            r163 = r159;
        }
        r168 = f32(b + 0xC0);
        r173 = r168 * -3.0f;
        r175 = r168 * -30.0f;
        r184 = f32(frame.sp + 0x44) * r173;
        r185 = f32(self + 0x10);
        r186 = f32(frame.sp + 0x48) * r173;
        r190 = f32(frame.sp + 0x40) * r173 + r138 * r175;
        f32(frame.sp + 0x50) = f32(frame.sp + 0x10) * r163;
        f32(frame.sp + 0x64) = r184;
        f32(frame.sp + 0x68) = r186;
        f32(frame.sp + 0x60) = r190;
        f32(frame.sp + 0x54) = f32(frame.sp + 0x14) * r163;
        f32(frame.sp + 0x58) = f32(frame.sp + 0x18) * r163;
        r194 = max(4.45f, r163 * r185);
        r197 = r184 + f32(self + 0x1C) * r175;
        f32(frame.sp + 0x64) = r197;
        r200 = r186 + f32(self + 0x20) * r175;
        r204 = sqrt(r190 * r190 + r197 * r197 + r200 * r200);
        f32(frame.sp + 0x68) = r200;
        if (r194 < r204) {
            r206 = r194 / r204;
            f32(frame.sp + 0x68) = r200 * r206;
            f32(frame.sp + 0x60) = r190 * r206;
            f32(frame.sp + 0x64) = r197 * r206;
        }
        v225 = i32(i32(b + 0x98) + 0x44);
        f32(frame.sp + 0x50) = f32(frame.sp + 0x50) + f32(frame.sp + 0x60);
        f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + f32(frame.sp + 0x64);
        f32(frame.sp + 0x58) = f32(frame.sp + 0x58) + f32(frame.sp + 0x68);
        call_at(v225, 0x1AEDC4, b, frame.sp + 0x50, frame.sp + 0x20, i32(frame.sp + 0x80), 0);
        call(f_0019B958, 0x1AEDE8, b + 0x88, frame.sp + 0x30, b + 0x134, frame.sp + 0x20, frame.sp + 0x10, Num(f32(b + 0xC0)), Num(0.0f));
        v238 = result();
        r240 = result_f();
        r243 = f32(frame.sp + 0x10);
        if (0.0f < r240) {
            v244 = 0;
            v249 = i32(b + 0x20);
            f32(frame.sp + 0x70) = r243 * r240;
            f32(frame.sp + 0x74) = f32(frame.sp + 0x14) * r240;
            f32(frame.sp + 0x78) = f32(frame.sp + 0x18) * r240;
            if (v249 > 0) v244 = i32(b + 0x10);
            v238 = call(f_0017B918, 0x1AEE58, b, v244, frame.sp + 0x70, frame.sp + 0x20, i32(frame.sp + 0x80), 0, 0, Num(max(r73, 0.001f)));
        }
    }
    return ret(v238);
}
DECOMP_PORT(001AE940, kDiffNoResult)

static void decomp_001AEE98(void) {
    Frame frame(0x20);
    int32_t v5;
    int32_t v6;
    int32_t v7;
    int32_t v9;
    int32_t v12;
    int32_t v18;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    v5 = i32(0x3CE8EC);
    v6 = i32(v5);
    if (v6 == 0) {
        v9 = i32(v5 + 4);
    } else {
        v7 = i32(v6 + 4);
        if (v7 != 0x40) goto L1AEFF4;
        v9 = i32(v5 + 4);
    }
    v12 = call(f_0012E870, 0x1AEED4, 0x908, v9);
    v18 = v12 + 0x20;
    v22 = 0x3F;
    v23 = v18;
    v24 = v18;
    v25 = v18;
    v26 = v18;
    v27 = v18;
    v28 = v18;
    v29 = v18;
    v30 = v18;
    for (;;) {
        i32(v30 - 0x18) = 0;
        v22 -= 4;
        i32(v29 - 0x14) = 0;
        i32(v28 - 0x10) = 0;
        f32(v27 - 0xC) = 1000.0f;
        f32(v26 - 8) = -1000.0f;
        i32(v25 - 4) = 0;
        i32(v24) = 0;
        i32(v23 + 4) = 0;
        i32(v18 + 8) = 0;
        i32(v30 + 0xC) = 0;
        i32(v29 + 0x10) = 0;
        i32(v28 + 0x14) = 0;
        f32(v27 + 0x18) = 1000.0f;
        f32(v26 + 0x1C) = -1000.0f;
        i32(v25 + 0x20) = 0;
        i32(v24 + 0x24) = 0;
        i32(v23 + 0x28) = 0;
        i32(v18 + 0x2C) = 0;
        i32(v30 + 0x30) = 0;
        i32(v29 + 0x34) = 0;
        i32(v28 + 0x38) = 0;
        f32(v27 + 0x3C) = 1000.0f;
        f32(v26 + 0x40) = -1000.0f;
        i32(v25 + 0x44) = 0;
        i32(v24 + 0x48) = 0;
        i32(v23 + 0x4C) = 0;
        i32(v18 + 0x50) = 0;
        i32(v30 + 0x54) = 0;
        i32(v29 + 0x58) = 0;
        v30 += 0x90;
        i32(v28 + 0x5C) = 0;
        v29 += 0x90;
        f32(v27 + 0x60) = 1000.0f;
        v28 += 0x90;
        f32(v26 + 0x64) = -1000.0f;
        v27 += 0x90;
        i32(v25 + 0x68) = 0;
        v26 += 0x90;
        i32(v24 + 0x6C) = 0;
        v25 += 0x90;
        i32(v23 + 0x70) = 0;
        v24 += 0x90;
        i32(v18 + 0x74) = 0;
        v23 += 0x90;
        v18 += 0x90;
        if (v22 == -1) {
            i32(v12) = 0;
            v6 = v12;
            i32(v12 + 4) = 0;
            i32(v12) = i32(v5);
            i32(v5) = v12;
            v7 = i32(v6 + 4);
            break;
        }
    }
L1AEFF4:
    i32(v6 + 4) = v7 + 1;
    return ret(v6 + v7 * 0x24 + 8);
}
DECOMP_PORT(001AEE98, 0)

static void decomp_001AF018(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1AF02C, 0x483E40);
    Num r10 = f32(0x3F0FF4);
    i32(0x483E38) = (int32_t)0xFFFF0000u;
    f32(0x483E30) = r10;
    f32(0x483E34) = r10;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001AF018, kDiffFloatRet)

static void decomp_001AF060(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    int32_t v5 = i32(0x3CE8EC);
    if (v5 == 0) {
        i32(0x3CE8EC) = 0;
    } else {
        v7 = call(f_001AF098, 0x1AF084, v5, 3);
        i32(0x3CE8EC) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(001AF060, kDiffNoResult)

static void decomp_001AF098(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self);
    if (v8 != 0) {
        int32_t v11 = i32(v8);
        for (;;) {
            v8 = call(f_0012DC30, 0x1AF0D8, v8);
            i32(self) = v11;
            if (v11 == 0) break;
            v8 = v11;
            v11 = i32(v8);
        }
    }
    if ((b & 1) == 0) return ret(v8);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001AF098, kDiffNoResult)

static void decomp_001AF118(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x1AF134, 8, 0x3FC848 /* "corner-alloc" */);
    i32(0x3CE8EC) = v7;
    i32(v7 + 4) = 0x3FC858 /* "corners" */;
    i32(v7) = 0;
    return ret(v7);
}
DECOMP_PORT(001AF118, kDiffNoResult)

static void decomp_001AF160(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    uint64_t v2 = u64(frame.sp);
    int32_t v3 = i32(frame.sp + 8);
    u64(self + 0x18) = v2;
    i32(self + 0x20) = v3;
    return ret(v2);
}
DECOMP_PORT(001AF160, kDiffNoResult)

static void decomp_001AF190(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x1AF1B8, frame.sp, 0, 0xC);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = 0x24;
    i32(frame.sp + 8) = 0x3FC840 /* "corner" */;
    call(f_003A5FD0, 0x1AF1E0, frame.sp + 0xC, 0, 0xC);
    return ret(call_at(i32(i32(b) + 8), 0x1AF1F4, b, frame.sp));
}
DECOMP_PORT(001AF190, 0)

static void decomp_001AF208(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1AF21C, 0x483E68);
    Num r10 = f32(0x3F0FF4);
    f32(0x483E60) = r10;
    i32(0x483E5C) = 0x7F000000;
    f32(0x483E64) = r10;
    i32(0x483E4C) = 0x7B;
    i32(0x483E48) = 0;
    i32(0x483E58) = 0;
    i32(0x483E50) = 0;
    i32(0x483E54) = 0;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(001AF208, kDiffFloatRet)

static void decomp_001AF270(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001AF270, kDiffNoResult)

static void decomp_001AF278(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001AF278, kDiffNoResult)

static void decomp_001AF280(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001AF280, 0)

static void decomp_001AF288(void) {
    return ret(0);
}
DECOMP_PORT(001AF288, 0)

static void decomp_001AF290(void) {
    Frame frame(0xA0);
    int32_t v33;
    int32_t v34;
    int32_t v37;
    int32_t v7;
    int32_t v43;
    int32_t v47;
    int32_t v19;
    int32_t v54;
    int32_t i;
    int32_t v56;
    int32_t v58;
    int32_t v59;
    int32_t v61;
    v7 = 0;
    i32(0x484994) = 0;
    for (;;) {
        v19 = v7;
        if (v7 >= call(f_00125590, 0x1AF3A0)) {
            i32(0x484990) = 1;
            return ret(i32(0x484994));
        }
        v33 = v7 + 1;
        v34 = call(f_00125558, 0x1AF2D8, v19);
        v37 = 0;
        v43 = 1;
        for (;;) {
            v47 = call(f_00109D58, 0x1AF308, v34 + 8);
            v54 = i32(0x484994);
            i = 0;
            v56 = i32(v34 + 4) + v47 * 0xA;
            v58 = v43 == 0 ? v56 + 0x3E8 : v56;
            if (v54 <= 0) {
                ++v37;
            } else {
                v59 = v37 + 1;
                v61 = i * 4;
                for (;;) {
                    ++i;
                    if (i32(v61 + 0x484998) == v58) {
                        v37 = v59;
                        goto L1AF388;
                    }
                    v61 = i * 4;
                    if (i >= v54) {
                        v37 = v59;
                        break;
                    }
                }
            }
            i32(v54 * 4 + 0x484998) = v58;
            i32(0x484994) = v54 + 1;
L1AF388:
            v43 = v37 ^ 1;
            if (v37 >= 2) {
                v7 = v33;
                break;
            }
        }
    }
}
DECOMP_PORT(001AF290, 0)

static void decomp_001AF3E8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v68;
    int32_t i;
    int32_t v76;
    int32_t v14;
    int32_t j;
    int32_t v79;
    int32_t v22;
    int32_t v25;
    int32_t v26;
    int32_t v29;
    int32_t v37;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v43;
    int32_t v45;
    int32_t v52;
    int32_t v53;
    int32_t v56;
    int32_t v57;
    i = 0;
    v14 = i32(0xA6C44);
    i32(frame.sp + 0x54) = -1;
    i32(frame.sp) = 0;
    if (v14 > 0) {
        for (;;) {
            v22 = i32(i32(0x483E8C)) + i * 0x1C;
            if ((u16(v22 + 0xE) & 1) != 0) {
                v25 = i16(v22 + 0x14);
                v26 = i32(frame.sp + 0x54);
                if (v25 >= v26) {
                    if (v26 < v25) i32(frame.sp) = 0;
                    v29 = i32(frame.sp);
                    i32(frame.sp + v29 * 4 + 4) = i;
                    i32(frame.sp) = v29 + 1;
                    i32(frame.sp + 0x54) = v25;
                }
            }
            ++i;
            if (i >= i32(0xA6C44)) break;
        }
    }
    v37 = i32(frame.sp);
    v39 = v37;
    if (v37 > 0) {
        v40 = v37;
        v41 = 1;
        for (;;) {
            if (v41 < v37) {
                v43 = v40 - v41;
                v45 = (0 - v43) & 3;
                if (v45 == 0) {
                    v52 = v43 - 4;
L1AF50C:
                    for (;;) {
                        if (v52 != 0) break;
                        v53 = v41;
                        goto L1AF528;
                    }
                } else {
                    if (v45 < 3) v43 = (1 >= v45 ? v43 - 1 : v43) - 1;
                    v52 = v43 - 1;
                    v53 = v41;
                    if (v52 == 0) goto L1AF528;
                }
                v52 -= 4;
                goto L1AF50C;
            }
            v53 = v41;
L1AF528:
            v37 = v39;
            v41 = v53 + 1;
            if (v53 >= v37) break;
        }
    }
    v56 = i32(0xA6C44);
    v57 = 0;
    if (v56 > 0) {
        for (;;) {
            v65 = i32(i32(0x483E8C)) + v57 * 0x1C;
            v68 = v57 + 1;
            if ((u16(v65 + 0xE) & 1) != 0) {
                i16(v65 + 0x10) = call(f_001236A0, 0x1AF57C, self, i16(v65 + 0xC));
                i16(v65 + 0x12) = 0;
                if (i16(v65 + 0x14) != 0) i16(v65 + 0x12) = 5;
                v76 = i32(frame.sp);
                j = 0;
                if (v76 <= 0) {
                    v68 = v57 + 1;
                } else {
                    v68 = v57 + 1;
                    v79 = j * 4;
                    for (;;) {
                        ++j;
                        if (i32(frame.sp + v79 + 4) == v57) i16(v65 + 0x12) = u16(v65 + 0x12) + 5;
                        v79 = j * 4;
                        if (j >= v76) break;
                    }
                }
            }
            v57 = v68;
            v56 = v57 < i32(0xA6C44);
            if (v56 == 0) break;
        }
    }
    return ret(v56);
}
DECOMP_PORT(001AF3E8, kDiffNoResult)

static void decomp_001AF620(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v4 = 2;
    if (self == 2) {
        v4 = i32(0xA6C44) < 0xB;
        if (v4 != 1) {
            int32_t i = 0;
            v4 = i32(0xA6C44);
            int32_t v16 = 0;
            if (v4 > 0) {
                for (;;) {
                    int32_t v22 = i * 0x78;
                    if (i32(v22 + 0xA3044) == 0x50 && (u8(v22 + 0xA30B4) & 3) == 0) {
                        int32_t v30 = call(f_001B1590, 0x1AF6AC, i);
                        if (v30 != 0) v16 = i16(v30 + 0xC);
                    }
                    ++i;
                    v4 = i < i32(0xA6C44);
                    if (v4 == 0) {
                        if (v16 <= 0) break;
                        return tail(frame, f_001B0CD8, i32(0x4848D8), v16);
                    }
                }
            }
        }
    }
    return ret(v4);
}
DECOMP_PORT(001AF620, kDiffNoResult)

static void decomp_001AF718(void) {
    Frame frame(0x10);
    int32_t v18;
    int32_t v3;
    int32_t v19;
    int32_t v6;
    int32_t v7;
    int32_t v9;
    v3 = call(f_00213260, 0x1AF728);
    v6 = v3;
    v7 = 0;
    if (v6 > 0) {
        v9 = i32(0x483E8C);
        for (;;) {
            if (v7 < i32(v9 + 4)) {
                v18 = i32(v9) + v7 * 0x1C;
                v19 = u16(v18 + 0xE);
                if ((v19 & 1) != 0) {
                    ++v7;
                    goto L1AF788;
                }
                i16(v18 + 0xE) = v19 | 0xD;
                f32(v18) = -1.0f;
                f32(v18 + 4) = -1.0f;
            }
            ++v7;
L1AF788:
            v3 = v7 < v6;
            v9 = i32(0x483E8C);
            if (v3 == 0) break;
        }
    }
    return ret(v3);
}
DECOMP_PORT(001AF718, kDiffNoResult)

static void decomp_001AF7A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v26;
    int32_t v6 = i32(b);
    int32_t v9 = call(f_001B1590, 0x1AF7BC, i32(self));
    int32_t v14 = call(f_001B1590, 0x1AF7C8, v6);
    if (v9 != 0 && v14 != 0) {
        int32_t v19 = u16(v9 + 0xE);
        if (((v19 | u16(v14 + 0xE)) & 8) != 0) {
            v26 = (v19 & 8) == 0 ? -1 : 1;
        } else {
            int32_t v23 = i16(v9 + 0x16);
            int32_t v24 = i16(v14 + 0x16);
            v26 = v23 - v24;
            if (v23 == v24) {
                Num r27 = f32(v9);
                Num r28 = f32(v14);
                if (!(abs(r27 - r28) <= 1.1920929e-07f)) {
                    v26 = -1;
                    if (r28 < r27) v26 = 1;
                } else {
                    v26 = 0;
                }
            }
        }
    } else {
        v26 = v9 != 0 ? -1 : 1;
    }
    return ret(v26);
}
DECOMP_PORT(001AF7A0, 0)

static void decomp_001AF878(void) {
    int32_t v3 = i32(0x484930);
    int32_t i = 0;
    if (i32(0xA6C44) > 0) {
        for (;;) {
            int32_t v11 = i * 0x1C;
            ++i;
            v3 -= i16(v11 + i32(i32(0x483E8C)) + 0x14);
            if (i >= i32(0xA6C44)) break;
        }
    }
    int32_t v18 = i32(0xA6C44);
    int32_t j = 0;
    if (v18 > 0) {
        for (;;) {
            int32_t v27 = j * 0x1C + i32(i32(0x483E8C));
            int32_t v28 = i16(v27 + 0xC);
            if (v28 < 4) {
                int32_t v34 = modulo(v3, 3);
                int32_t v38 = u16(v27 + 0x14) + quotient(v3, 3);
                i16(v27 + 0x14) = v38;
                if (v28 == 1) i16(v27 + 0x14) = v38 + v34;
            }
            ++j;
            v18 = j < i32(0xA6C44);
            if (v18 == 0) break;
        }
    }
    return ret(v18);
}
DECOMP_PORT(001AF878, kDiffNoResult)

static void decomp_001AF948(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v64;
    int32_t v66;
    int32_t v3;
    Num r130;
    int32_t v131;
    int32_t v134;
    int32_t v71;
    int32_t v139;
    Num r83;
    int32_t v84;
    int32_t v148;
    int32_t v23;
    Num r28;
    int32_t v29;
    Num r30;
    Num r32;
    int32_t v99;
    int32_t v36;
    int32_t v38;
    int32_t v39;
    int32_t v102;
    int32_t v105;
    int32_t v106;
    int32_t v114;
    int32_t v51;
    int32_t v122;
    Num r63;
    v3 = i32(0x3C4190);
    i32(frame.sp) = c;
    i32(frame.sp + 4) = d;
    if ((v3 & 1) != 0) {
        v23 = v3 & 8;
        if (v23 != 0) return ret(v23);
    }
    r28 = -1.0f;
    v29 = 0;
    r30 = -1.0f;
    if (b > 0) {
        r32 = r28;
        v36 = self;
        v38 = b;
        if ((b & 1) != 0) {
            v39 = u16(self + 0xE);
            if ((v39 & 1) == 0) {
                --v38;
            } else {
                if ((uint32_t)(u16(self + 0xC) - 1) < (uint32_t)5) {
                    if ((v39 & 2) != 0) {
                        --v38;
                        goto L1AFA30;
                    }
                    r30 = f32(self);
                    r28 = r30 + to_float(i16(v36 + 0x16)) * f32(v36 + 8);
                }
                --v38;
            }
L1AFA30:
            v36 += 0x1C;
            if (v38 == 0) goto L1AFB58;
        }
        for (;;) {
            v51 = u16(v36 + 0xE);
            if ((v51 & 1) == 0) {
                v66 = v36 + 0x1C;
            } else {
                if ((uint32_t)(u16(v36 + 0xC) - 1) < (uint32_t)5) {
                    if ((v51 & 2) != 0) {
                        v66 = v36 + 0x1C;
                        goto L1AFAC4;
                    }
                    if (!(abs(r28 - r32) <= 1.1920929e-07f)) {
                        r63 = f32(v36);
                        v66 = v36 + 0x1C;
                        if (!(r63 < r28)) goto L1AFAC4;
                        v64 = i16(v36 + 0x16);
                    } else {
                        r63 = f32(v36);
                        v64 = i16(v36 + 0x16);
                    }
                    r30 = r63;
                    r28 = r30 + to_float(v64) * f32(v36 + 8);
                }
                v66 = v36 + 0x1C;
            }
L1AFAC4:
            v71 = u16(v66 + 0xE);
            if ((v71 & 1) == 0) {
                v38 -= 2;
            } else {
                if ((uint32_t)(u16(v66 + 0xC) - 1) < (uint32_t)5) {
                    if ((v71 & 2) != 0) {
                        v38 -= 2;
                        goto L1AFB50;
                    }
                    if (!(abs(r28 - r32) <= 1.1920929e-07f)) {
                        r83 = f32(v36 + 0x1C);
                        if (!(r83 < r28)) {
                            v38 -= 2;
                            goto L1AFB50;
                        }
                        v84 = i16(v66 + 0x16);
                    } else {
                        r83 = f32(v36 + 0x1C);
                        v84 = i16(v66 + 0x16);
                    }
                    r30 = r83;
                    r28 = r30 + to_float(v84) * f32(v66 + 8);
                }
                v38 -= 2;
            }
L1AFB50:
            v36 += 0x38;
            if (v38 == 0) break;
        }
    }
L1AFB58:
    v23 = 0;
    if (!(abs(r28 - -1.0f) <= 1.1920929e-07f)) {
        v99 = self;
        if (b > 0) {
            v102 = b;
            v105 = 0;
            for (;;) {
                v106 = u16(v99 + 0xE);
                v23 = v106 & 1;
                if (v23 == 0) {
                    v105 += 4;
                } else {
                    v23 = v106 & 0xA;
                    if (v23 != 2) {
                        v105 += 4;
                    } else {
                        if (v29 == 0) v29 = call(f_001B1468, 0x1AFBE0, 0);
                        v114 = v105 >> 2;
                        v122 = i32(frame.sp) + i32(e) * 0x20;
                        call(f_003A7C70, 0x1AFC18, v122, v114 * 0x78 + 0xA3048, 0x12);
                        i8(v122 + 0x11) = 0;
                        r130 = f32(v99);
                        v131 = u16(v114 * 0x78 + 0xA30AC);
                        i16(v122 + 0x12) = v29;
                        i16(v122 + 0x14) = v131;
                        v134 = i16(v99 + 0xC);
                        i32(v122 + 0x18) = v134;
                        if (!(abs(r130) <= 1.1920929e-07f)) {
                            if (!(r130 < r30)) {
                                v139 = i16(v99 + 0x16);
                            } else {
                                if (v134 != 1) goto L1AFC68;
                                v139 = i16(v99 + 0x16);
                            }
                            f32(v122 + 0x1C) = r28 / (r130 + to_float(v139) * f32(v99 + 8));
                            goto L1AFC98;
                        }
L1AFC68:
                        f32(v122 + 0x1C) = -1.0f;
L1AFC98:
                        v23 = i32(e) + 1;
                        v148 = v23 < i32(frame.sp + 4);
                        i32(e) = v23;
                        if (v148 == 0) i32(e) = 0;
                        v105 += 4;
                    }
                }
                --v102;
                v99 += 0x1C;
                if (v102 == 0) break;
            }
        }
    } else {
        v23 = 1;
    }
    return ret(v23);
}
DECOMP_PORT(001AF948, kDiffNoResult)

static void decomp_001AFD00(void) {
    Frame frame(0xB0);
    int32_t v13 = call(f_001AF290, 0x1AFD34);
    i32(0x484944) = v13;
    i32(frame.sp) = call(f_0012E7D0, 0x1AFD50, v13 * 0x340, 0x3FC9B8 /* "record_file_list" */);
    int32_t v25 = i32(0x484944);
    int32_t v26 = i32(frame.sp);
    int32_t v27 = v25 - 1;
    if (v25 != 0) {
        for (;;) {
            int32_t v29 = v27 - 1;
            int32_t v33 = v26 + 0x340;
            call(f_001B18B8, 0x1AFDD0, v26 + 0x2C);
            call(f_001B18C0, 0x1AFDD8, v26 + 0x24);
            i8(v26) = 0;
            v27 = v29;
            v26 = v33;
            if (v27 == -1) break;
        }
    }
    i32(0x484940) = i32(frame.sp);
    return ret(0x484940);
}
DECOMP_PORT(001AFD00, kDiffNoResult)

static void decomp_001AFE90(void) {
    i32(0x48493C) = 1;
    return tail(f_001DA358);
}
DECOMP_PORT(001AFE90, kDiffNoResult)

static void decomp_001AFEA0(void) {
    i32(0x48493C) = 0;
    return tail(f_001DA328);
}
DECOMP_PORT(001AFEA0, kDiffNoResult)

static void decomp_001AFEB0(void) {
    Frame frame(0x60);
    int32_t v11;
    int32_t i;
    int32_t v23;
    int32_t v36;
    int32_t v42;
    int32_t v43;
    int32_t v45;
    int32_t v46;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t j;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v59;
    if (i32(0x48493C) == 0) {
        v11 = i32(0x483E8C);
        i = 0;
        if (i32(v11 + 4) <= 0) {
            v43 = i32(0x483E88);
        } else {
            for (;;) {
                v23 = i32(v11) + i * 0x1C;
                call(f_003A5FD0, 0x1AFF18, v23, 0, 0x1C);
                i16(v23 + 0xC) = -100;
                f32(v23 + 8) = 86400.0f;
                v36 = -1;
                if (i < call(f_001BC348, 0x1AFF34)) v36 = call(f_001BC310, 0x1AFF48, i);
                ++i;
                v42 = i < i32(v11 + 4);
                i16(v23 + 0x1A) = v36;
                if (v42 == 0) {
                    v43 = i32(0x483E88);
                    break;
                }
            }
        }
        v45 = 0;
        v46 = 0;
        for (;;) {
            v48 = i32(v43 + v46);
            v49 = v45 + 1;
            if (v48 != 0) {
                v50 = i32(v48 + 4);
                j = 0;
                if (v50 > 0) {
                    v52 = i32(v48);
                    v53 = v45 + 1;
                    for (;;) {
                        v54 = j * 8;
                        ++j;
                        i16(v54 + v52 + 6) = 0;
                        if (j >= v50) {
                            v45 = v53;
                            goto L1AFFD0;
                        }
                    }
                }
            }
            v45 = v49;
L1AFFD0:
            v46 = v45 * 4;
            if ((uint32_t)v45 >= (uint32_t)0x82) break;
        }
    }
    v59 = call(f_001BC2B0, 0x1AFFF0);
    i32(0x484930) = v59;
    return ret(v59);
}
DECOMP_PORT(001AFEB0, kDiffNoResult)
