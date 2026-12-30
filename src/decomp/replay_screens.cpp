// Replays: buttons, the analysis page, loading, saving, and the map of a track (track.val).
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00106998(void), f_00108D28(void), f_0010B830(void), f_0010B858(void), f_0010B8A8(void), f_0010BBA0(void), f_0010BC20(void);
void f_0010C098(void), f_0010C7D0(void), f_0010C8D8(void), f_0010D288(void), f_0010DF40(void), f_0010F578(void), f_0010F7E0(void);
void f_0010FA00(void), f_0010FAC0(void), f_0010FB40(void), f_0010FCD8(void), f_0010FCF0(void), f_0010FE90(void), f_0010FF68(void);
void f_0010FF88(void), f_0010FFB8(void), f_0010FFD0(void), f_0010FFE8(void), f_00110018(void), f_001100D0(void), f_00110218(void);
void f_00110228(void), f_001106C8(void), f_00110B70(void), f_00110C88(void), f_00110D80(void), f_00110DA0(void), f_00110E48(void);
void f_00110E88(void), f_001111E8(void), f_00111238(void), f_00112260(void), f_00112A08(void), f_00112A70(void), f_00112B48(void);
void f_00115AA8(void), f_00115D28(void), f_00119290(void), f_0011B8C8(void), f_0011C278(void), f_0011C730(void), f_0011D298(void);
void f_0011D2B8(void), f_0011D6B0(void), f_0011E668(void), f_0011F448(void), f_0012D670(void), f_0012D730(void), f_001326F8(void);
void f_00134708(void), f_00134D60(void), f_00134DD0(void), f_0013D3C8(void), f_0013D3E0(void), f_0013D460(void), f_00175600(void);
void f_00175890(void), f_00175AF0(void), f_001766E8(void), f_001766F8(void), f_00176710(void), f_00177248(void), f_00177268(void);
void f_001918D0(void), f_001BEAC8(void), f_001BEAF8(void), f_001BEB70(void), f_001BEBC0(void), f_001BEC18(void), f_001BECA0(void);
void f_001BEDC8(void), f_001BEEE8(void), f_001BFA40(void), f_001BFAA0(void), f_001BFB88(void), f_001BFBE0(void), f_001D41B0(void);
void f_0020E7A0(void), f_0020EB20(void), f_0020EBE8(void), f_0020EEC0(void), f_0020F168(void), f_0020F768(void), f_0020F780(void);
void f_0020F798(void), f_00210E50(void), f_00210FB8(void), f_002110A8(void), f_002110C8(void), f_00211230(void), f_002112E8(void);
void f_00211420(void), f_002114D0(void), f_002114E0(void), f_00211590(void), f_002115C0(void), f_00211740(void), f_00213238(void);
void f_002393A8(void), f_002393B8(void), f_0023CE80(void), f_0023CF80(void), f_0026A9D0(void), f_0026D148(void), f_00270C10(void);
void f_00271500(void), f_00271570(void), f_002718F8(void), f_00271D08(void), f_002726E0(void), f_002730C0(void), f_0028D640(void);
void f_0028D6E8(void), f_00297A88(void), f_0029C778(void), f_0029C968(void), f_002CE1F0(void), f_0032EF80(void), f_0032F118(void);
void f_00330160(void), f_00330790(void), f_00331A28(void), f_00331B20(void), f_00331BF0(void), f_00331DF0(void), f_00331E48(void);
void f_00335198(void), f_00335278(void), f_00335288(void), f_003353E8(void), f_00335988(void), f_00337718(void), f_0033C2B0(void);
void f_0033C2C8(void), f_0033C4E8(void), f_0033C4F8(void), f_0033EC78(void), f_0033ECF0(void), f_0033ED00(void), f_0033FED0(void);
void f_00347828(void), f_00347930(void), f_00347948(void), f_003486B8(void), f_00348C40(void), f_00349078(void), f_00349288(void);
void f_0034A080(void), f_0034A098(void), f_0034B818(void), f_0034B968(void), f_0034BF78(void), f_0034CE78(void), f_0034D5C0(void);
void f_0034D7D0(void), f_0034D8A0(void), f_0034D988(void), f_0034DEC0(void), f_0034DFE0(void), f_0034E120(void), f_0034E198(void);
void f_0034E530(void), f_0034E8D0(void), f_0034F670(void), f_0034F9D8(void), f_0034FC78(void), f_003742C8(void), f_0039BB28(void);
void f_0039BD68(void), f_0039C750(void), f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void), f_003A7C70(void);
void f_003A7E30(void);
}

using namespace decomp_lang;

static void decomp_0010B858(void) {
    Frame frame(0x30);
    int32_t v9 = call(f_00331BF0, 0x10B87C);
    call(f_003A7068, 0x10B88C, 0x437948, 0x3ECC08 /* "%sreplay\\" */, v9);
    return tail(frame, f_00330160, 0x437948);
}
DECOMP_PORT(0010B858, kDiffNoResult)

static void decomp_0010B8A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v94;
    if (i32(0x3C3C6C) == 0) {
        call(f_00134708, 0x10B8E4, 0x436CF8, 0x3ECC18 /* "ReplayLoadDialog:Title" */);
        i32(0x3C3C6C) = 1;
    }
    if (i32(0x3C3C70) == 0) {
        call(f_00134708, 0x10B910, 0x436D08, 0x3ECC30 /* "ReplayLoadDialog:ReplayFile" */);
        i32(0x3C3C70) = 1;
    }
    if (i32(0x3C3C74) == 0) {
        call(f_00134708, 0x10B93C, 0x436D18, 0x3ECC50 /* "ReplayLoadErrorDialog:ErrTitle" */);
        i32(0x3C3C74) = 1;
    }
    if (i32(0x3C3C78) == 0) {
        call(f_00134708, 0x10B968, 0x436D28, 0x3ECC70 /* "ReplayLoadErrorDialog:BadReplayFile_CorruptOrObsolete" */);
        i32(0x3C3C78) = 1;
    }
    if (i32(0x3C3C7C) == 0) {
        call(f_00134708, 0x10B990, 0x436D38, 0x3ECCA8 /* "ReplayLoadErrorDialog:CouldntLoadReplayFile" */);
        i32(0x3C3C7C) = 1;
    }
    int32_t v61 = call(f_0032F118, 0x10B9A0, self);
    i32(frame.sp) = v61;
    if (v61 == -1) {
        call(f_0010B830, 0x10BA24, 0x436D18);
        int32_t v108 = i32(0x436D1C);
        call(f_0010B830, 0x10BA38, 0x436D38);
        call(f_00271D08, 0x10BA44, v108, i32(0x436D3C));
        v94 = 0;
    } else if (call(f_001100D0, 0x10B9BC, v61, b) != 0) {
        call(f_00330790, 0x10BA08, frame.sp);
        call(f_0034B818, 0x10BA10);
        v94 = 1;
    } else {
        call(f_0010B830, 0x10B9D0, 0x436D18);
        int32_t v79 = i32(0x436D1C);
        call(f_0010B830, 0x10B9E4, 0x436D28);
        call(f_00271D08, 0x10B9F0, v79, i32(0x436D2C));
        call(f_00330790, 0x10B9F8, frame.sp);
        v94 = 0;
    }
    return ret(v94);
}
DECOMP_PORT(0010B8A8, 0)

static void decomp_0010BA60(void) {
    Frame frame(0xB30);
    if (i32(0x3C3C80) == 0) {
        call(f_00134708, 0x10BA94, 0x436D48, 0x3ECC18 /* "ReplayLoadDialog:Title" */);
        i32(0x3C3C80) = 1;
    }
    if (i32(0x3C3C84) == 0) {
        call(f_00134708, 0x10BAC4, 0x436D58, 0x3ECC30 /* "ReplayLoadDialog:ReplayFile" */);
        i32(0x3C3C84) = 1;
    }
    call(f_0010B858, 0x10BAD4);
    i8(frame.sp) = u8(0x3ECCD8);
    call(f_003A5FD0, 0x10BAF4, frame.sp + 1, 0, 0x103);
    call(f_0010B830, 0x10BAFC, 0x436D48);
    int32_t v43 = i32(0x436D4C);
    call(f_0010B830, 0x10BB08, 0x436D58);
    int32_t v56 = call(f_002726E0, 0x10BB2C, v43, i32(0x436D5C), 0x3ECCE0 /* "*.rpl" */, frame.sp, 0x104, 0x437948);
    if (v56 != 0) {
        call(f_0023CF80, 0x10BB3C);
        call(f_00210E50, 0x10BB48, frame.sp + 0x110);
        call(f_0020EB20, 0x10BB50);
        if (call(f_0010B8A8, 0x10BB5C, frame.sp, frame.sp + 0x110) != 0) {
            call(f_0010BBA0, 0x10BB6C);
            call(f_0010DF40, 0x10BB74, frame.sp + 0x110);
        }
        call(f_00211590, 0x10BB7C);
        v56 = call(f_0023CE80, 0x10BB84);
    }
    return ret(v56);
}
DECOMP_PORT(0010BA60, kDiffNoResult)

// PostRaceScreen
static void decomp_0010BBA0(void) {
    return tail(f_0010C8D8);
}
DECOMP_PORT_INSIDE(0010BBA0, kDiffNoResult)

static void decomp_0010BBA8(void) {
    Frame frame(0x20);
    if (i32(0x3C3C5C) == 0) return tail(frame, f_003742C8);
    call(f_00331E48, 0x10BBCC, 0x3ECCE8 /* "REPLAY HAS DIVERGED" */);
    call(f_00331E48, 0x10BBD4, 0x3ECCE8 /* "REPLAY HAS DIVERGED" */);
    call(f_00331E48, 0x10BBDC, 0x3ECCE8 /* "REPLAY HAS DIVERGED" */);
    call(f_00331E48, 0x10BBE4, 0x3ECCE8 /* "REPLAY HAS DIVERGED" */);
    call(f_00331E48, 0x10BBEC, 0x3ECCE8 /* "REPLAY HAS DIVERGED" */);
    i32(0x3C3C58) = 1;
    return ret(0x3C0000);
}
DECOMP_PORT(0010BBA8, 0)

static void decomp_0010BC20(void) {
    Frame frame(0x40);
    int32_t v42;
    if (i32(0x3C3C60) == 0) {
        f32(0x437AF0) = 1.0f;
        v42 = i32(0x3C3C60);
    } else {
        call(f_002110A8, 0x10BC48);
        call(f_001BEB70, 0x10BC50);
        if (i32(0x3C3C64) != i32(0x3C3C60)) {
            f32(0x437AF0) = 1.0f;
        } else {
            Num r20 = call_f(f_002718F8, 0x10BC68);
            f32(0x437AF0) = min(f32(0x437AF0) + r20 * 4.0f, 10.0f);
        }
        Num r33 = call_f(f_002718F8, 0x10BCA8);
        call(f_001BECA0, 0x10BCC0, Num(r33 * f32(0x437AF0) * to_float(i32(0x3C3C60))));
        v42 = i32(0x3C3C60);
    }
    i32(0x3C3C60) = 0;
    i32(0x3C3C64) = v42;
    return ret(v42);
}
DECOMP_PORT(0010BC20, kDiffNoResult)

static void decomp_0010BD00(void) {
    Frame frame(0x120);
    int32_t v188;
    int32_t v230;
    int32_t v8 = call(f_00335278, 0x10BD20);
    int32_t v13 = call(f_003353E8, 0x10BD2C, frame.sp, v8);
    if (v13 != 0 && 0.25f < abs(f32(frame.sp))) {
        call(f_001BEB70, 0x10BD5C);
        Num r26 = call_f(f_002718F8, 0x10BD64);
        Num r28 = f32(frame.sp);
        Num r31 = -1.0f;
        if (0.0f < r28) r31 = 1.0f;
        call(f_001BECA0, 0x10BDB0, Num(r26 * r31 * (r28 * r28 * 10.0f)));
    }
    call(f_00115D28, 0x10BDB8);
    if (call(f_001BFAA0, 0x10BDC0) != 0) {
        call(f_00271570, 0x10BE24, 0);
        call(f_00271500, 0x10BE30, 1);
        call(f_002393B8, 0x10BE38);
    } else {
        call(f_002393A8, 0x10BDD0);
        int32_t v53 = i32(0x3C3C88);
        i32(0x3C3C88) = v53 + 1;
        if ((((v53 + 1) ^ 1) & 1) != 0) i32(0x437AA4) = i32(0x437AA4) + 1;
        call(f_00271570, 0x10BE0C, 1);
        call(f_00271500, 0x10BE14, 0);
    }
    if (i32(0x3C3C8C) == 0) {
        call(f_00134708, 0x10BE54, 0x436D68, 0x3ECD00 /* "Replay:Car" */);
        i32(0x3C3C8C) = 1;
    }
    int32_t v90 = call(f_002112E8, 0x10BE64, -1);
    int32_t v94 = call(f_00213238, 0x10BE6C, v90);
    int32_t v100 = i32(v94 + 8);
    Num r105 = f32(v100 + 0x70);
    Num r106 = f32(v100 + 0x74);
    Num r108 = f32(v100 + 0x78);
    Num r113 = f32(v100 + 0x34);
    f32(0x437884) = r113;
    f32(0x3C3C54) = r113;
    i32(0x437888) = i32(v100 + 0x48);
    Num r121 = sqrt(r105 * r105 + r106 * r106 + r108 * r108) * 2.25f;
    int32_t v123 = i32(v100 + 0x48);
    f32(0x437890) = r121;
    f32(0x3C3C50) = r121;
    Num r125 = f32(v100 + 0x38);
    i32(0x43788C) = v123 + 1;
    f32(0x437878) = r125;
    f32(0x43787C) = f32(v100 + 0x40);
    f32(0x437880) = 1.0f - f32(v100 + 0x44);
    call(f_003A7C70, 0x10BF14, 0x437AD0, v94 + 0xB8, 0x1F);
    i8(0x437AEF) = 0;
    int32_t v136 = call(f_00108D28, 0x10BF2C, i32(0x437AA0));
    call(f_003A778C, 0x10BF38, 0x437AB0, v136);
    if (i32(0x437AA4) >= 8) i32(0x437AA4) = 0;
    f32(0x3C3C68) = call_f(f_002114D0, 0x10BF50);
    Num r155 = call_f(f_002114D0, 0x10BF64);
    int32_t v159 = call(f_00175AF0, 0x10BF74, 2, r155);
    call(f_003A7068, 0x10BF84, 0x437A50, 0x3ECD10, v159);
    call(f_003A778C, 0x10BF90, 0x4378DC, 0x437A50);
    Num r173 = f32(v94 + 0x1C);
    if (!(0.1f < r173)) {
        i8(0x4378BC) = 0;
        v188 = i32(v94 + 0xC);
    } else {
        int32_t v179 = call(f_00175AF0, 0x10BFBC, 3, r173);
        call(f_003A7068, 0x10BFCC, 0x4378BC, 0x3ECD10, v179);
        v188 = i32(v94 + 0xC);
    }
    if (v188 == 0) {
        i8(0x4378FC) = 0;
    } else {
        call(f_003A7068, 0x10BFF0, 0x4378FC, 0x3ECD18, v188);
    }
    uint64_t v202 = call_wide(f_003A3CC8, 0x10C01C, Num(f32(0x437890)));
    call(f_003A7068, 0x10C02C, 0x43789C, 0x3ECD20 /* "%1.0f" */, v202);
    call(f_003A7068, 0x10C03C, 0x43791C, 0x3ECD18, i32(v94 + 0x10));
    int32_t v219 = call(f_003A7E30, 0x10C048, 0x437A50, 0x2E);
    if (v219 != 0) i8(v219) = 0;
    if (call(f_002CE1F0, 0x10C058) == 0) {
        v230 = 0;
        if (call(f_001BFB88, 0x10C068) == 0) return ret(v230);
    }
    v230 = 1;
    return ret(v230);
}
DECOMP_PORT(0010BD00, 0)

static void decomp_0010C098(void) {
    Frame frame(0x240);
    const int32_t self = arg(0);
    Num r6 = to_float(i32(0x3DC978));
    Num r15 = to_float(i32(0x3DC97C));
    Num r17 = -r6;
    Num r32 = -r15;
    Num r34 = r6 * 0.5f;
    Num r36 = r17 * 0.5f;
    call(f_003A5FD0, 0x10C134, frame.sp + 0x60, 0, 0xC);
    i32(frame.sp + 0x60) = 0xE;
    Num r50 = r15 * 0.5f - 35.0f;
    f32(frame.sp + 0x68) = r50;
    f32(frame.sp + 0x64) = r36 + 48.0f;
    call(f_003A5FD0, 0x10C170, frame.sp + 0x6C, 0, 0xC);
    i32(frame.sp + 0x6C) = 4;
    f32(frame.sp + 0x74) = r50;
    f32(frame.sp + 0x70) = r36 + 77.0f;
    call(f_003A5FD0, 0x10C19C, frame.sp + 0x78, 0, 0xC);
    i32(frame.sp + 0x78) = 5;
    f32(frame.sp + 0x80) = r50;
    f32(frame.sp + 0x7C) = r34 - 200.0f;
    call(f_003A5FD0, 0x10C1C8, frame.sp + 0x84, 0, 0xC);
    i32(frame.sp + 0x84) = 6;
    f32(frame.sp + 0x8C) = r50;
    f32(frame.sp + 0x88) = r34 - 172.0f;
    call(f_003A5FD0, 0x10C1F4, frame.sp + 0x90, 0, 0xC);
    i32(frame.sp + 0x90) = 8;
    Num r94 = r32 * 0.5f + 61.0f;
    f32(frame.sp + 0x94) = r36 + 51.0f;
    f32(frame.sp + 0x98) = r94;
    call(f_003A5FD0, 0x10C230, frame.sp + 0x9C, 0, 0xC);
    i32(frame.sp + 0x9C) = 0xD;
    f32(frame.sp + 0xA0) = -31.0f;
    f32(frame.sp + 0xA4) = r94;
    call(f_003A5FD0, 0x10C258, frame.sp + 0xA8, 0, 0xC);
    i32(frame.sp + 0xA8) = 9;
    int32_t v115 = frame.sp + 0x60;
    f32(frame.sp + 0xB0) = r94;
    int32_t v116 = frame.sp;
    i32(frame.sp + 0x140) = frame.sp + 0x130;
    f32(frame.sp + 0xAC) = r34 - 134.0f;
    for (;;) {
        uint64_t v128 = u64(v115 + 8);
        uint64_t v129 = u64(v115 + 0x10);
        uint64_t v130 = u64(v115 + 0x18);
        u64(v116) = u64(v115);
        u64(v116 + 8) = v128;
        u64(v116 + 0x10) = v129;
        u64(v116 + 0x18) = v130;
        v115 += 0x20;
        v116 += 0x20;
        if (v115 == frame.sp + 0xA0) {
            uint64_t v132 = u64(v115 + 8);
            int32_t v133 = i32(v115 + 0x10);
            u64(v116) = u64(v115);
            u64(v116 + 8) = v132;
            i32(v116 + 0x10) = v133;
            call(f_003A5FD0, 0x10C31C, frame.sp + 0x100, 0, 0xC);
            Num r141 = r15 * 0.5f;
            Num r142 = r17 * 0.5f;
            Num r150 = r141 - 40.0f;
            i32(frame.sp + 0x100) = 0x3ECD28 /* "Cameras" */;
            Num r154 = r6 * 0.5f;
            f32(frame.sp + 0x108) = r150;
            f32(frame.sp + 0x104) = r142 + 111.0f;
            call(f_003A5FD0, 0x10C364, frame.sp + 0x10C, 0, 0xC);
            f32(frame.sp + 0x114) = r150;
            i32(frame.sp + 0x10C) = 0x3ECD30 /* "Focus Car" */;
            f32(frame.sp + 0x110) = r154 - 140.0f;
            call(f_003A5FD0, 0x10C3A4, frame.sp + 0x118, 0, 0xC);
            Num r181 = r32 * 0.5f + 56.0f;
            i32(frame.sp + 0x118) = 0x3ECD40 /* "Restart" */;
            f32(frame.sp + 0x11C) = r142 + 84.0f;
            f32(frame.sp + 0x120) = r181;
            call(f_003A5FD0, 0x10C3E4, frame.sp + 0x124, 0, 0xC);
            i32(frame.sp + 0x124) = 0x3ECD48 /* "Exit" */;
            f32(frame.sp + 0x128) = 2.0f;
            f32(frame.sp + 0x12C) = r181;
            call(f_003A5FD0, 0x10C410, i32(frame.sp + 0x140), 0, 0xC);
            Num r204 = r6 + 214.0f;
            i32(frame.sp + 0x130) = 0x3ECD50 /* "Pause" */;
            f32(frame.sp + 0x138) = r181;
            f32(frame.sp + 0x134) = r154 - 103.0f;
            u64(frame.sp + 0xC0) = u64(frame.sp + 0x100);
            u64(frame.sp + 0xC8) = u64(frame.sp + 0x108);
            u64(frame.sp + 0xD0) = u64(frame.sp + 0x110);
            u64(frame.sp + 0xD8) = u64(frame.sp + 0x118);
            u64(frame.sp + 0xE0) = u64(frame.sp + 0x120);
            u64(frame.sp + 0xE8) = u64(frame.sp + 0x128);
            u64(frame.sp + 0xF0) = u64(frame.sp + 0x130);
            i32(frame.sp + 0xF8) = i32(frame.sp + 0x138);
            Num r221 = -(r204 * 0.5f);
            call(f_0011C278, 0x10C4DC, (int32_t)0x80000000u, r221, Num(r141 - 30.0f), r204, Num(38.0f));
            call(f_0011C278, 0x10C4FC, (int32_t)0x80000000u, r221, Num(66.0f - r141), r204, Num(38.0f));
            call(f_0011C730, 0x10C518, self, i32(frame.sp), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(28.0f), Num(28.0f));
            call(f_0011C730, 0x10C534, self, i32(frame.sp + 0xC), Num(f32(frame.sp + 0x10)), Num(f32(frame.sp + 0x14)), Num(28.0f), Num(28.0f));
            call(f_0011C730, 0x10C550, self, i32(frame.sp + 0x18), Num(f32(frame.sp + 0x1C)), Num(f32(frame.sp + 0x20)), Num(28.0f), Num(28.0f));
            call(f_0011C730, 0x10C56C, self, i32(frame.sp + 0x24), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x2C)), Num(28.0f), Num(28.0f));
            call(f_0011C730, 0x10C588, self, i32(frame.sp + 0x30), Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(28.0f), Num(28.0f));
            call(f_0011C730, 0x10C5A4, self, i32(frame.sp + 0x3C), Num(f32(frame.sp + 0x40)), Num(f32(frame.sp + 0x44)), Num(28.0f), Num(28.0f));
            call(f_0011C730, 0x10C5C0, self, i32(frame.sp + 0x48), Num(f32(frame.sp + 0x4C)), Num(f32(frame.sp + 0x50)), Num(28.0f), Num(28.0f));
            call(f_0011B8C8, 0x10C5E4, -1, 9, i32(frame.sp + 0xC0), Num(1.0f), Num(f32(frame.sp + 0xC4)), Num(f32(frame.sp + 0xC8)));
            call(f_0011B8C8, 0x10C608, -1, 9, i32(frame.sp + 0xCC), Num(1.0f), Num(f32(frame.sp + 0xD0)), Num(f32(frame.sp + 0xD4)));
            call(f_0011B8C8, 0x10C62C, -1, 9, i32(frame.sp + 0xD8), Num(1.0f), Num(f32(frame.sp + 0xDC)), Num(f32(frame.sp + 0xE0)));
            call(f_0011B8C8, 0x10C650, -1, 9, i32(frame.sp + 0xE4), Num(1.0f), Num(f32(frame.sp + 0xE8)), Num(f32(frame.sp + 0xEC)));
            call(f_0011B8C8, 0x10C674, -1, 9, i32(frame.sp + 0xF0), Num(1.0f), Num(f32(frame.sp + 0xF4)), Num(f32(frame.sp + 0xF8)));
            return ret(call(f_0011D298, 0x10C67C));
        }
    }
}
DECOMP_PORT(0010C098, kDiffNoResult)

static void decomp_0010C6D8(void) {
    const int32_t self = arg(0);
    int32_t v1 = self & 0xFFFF;
    if (v1 == 0x121) return ret(0xA);
    if (v1 >= 0x122) {
        if (v1 == 0x126) return ret(3);
        if (v1 >= 0x127) {
            if (v1 == 0x127) return ret(2);
            if (v1 == 0x128) return ret(4);
        } else {
            if (v1 == 0x122) return ret(9);
            if (v1 == 0x125) return ret(1);
        }
    } else {
        if (v1 == 0x1B) return ret(8);
        if (v1 >= 0x1C) {
            if (v1 == 0x20) return ret(6);
            if (v1 == 0x6F) return ret(7);
        } else if (v1 == 0xD) return ret(5);
    }
    return ret(0);
}
DECOMP_PORT(0010C6D8, 0)

static void decomp_0010C7D0(void) {
    const int32_t self = arg(0);
    int32_t v1 = self & 0xFFFF;
    if (v1 != 0x122) {
        if (v1 >= 0x123) {
            if (v1 == 0x125) return ret(1);
            if (v1 >= 0x126) {
                if (v1 == 0x127) return ret(2);
                if (v1 < 0x127) return ret(3);
                if (v1 == 0x128) return ret(4);
            } else if (v1 == 0x123 || v1 == 0x124) return ret(9);
        } else {
            if (v1 == 0x6F) return ret(7);
            if (v1 >= 0x70) {
                if (v1 == 0x113) return ret(8);
                if (v1 == 0x121) return ret(0xA);
            } else {
                if (v1 == 0xD) return ret(5);
                if (v1 == 0x20) return ret(6);
            }
        }
        return ret(0);
    }
    return ret(0xA);
}
DECOMP_PORT(0010C7D0, 0)

static void decomp_0010C8D8(void) {
    Frame frame(0xE0);
    int32_t v17;
    int32_t v33;
    int32_t i;
    int32_t v38;
    int32_t v41;
    int32_t v59;
    int32_t v88;
    int32_t v101;
    int32_t v104;
    int32_t v105;
    int32_t v109;
    int32_t v113;
    int32_t v117;
    int32_t v124;
    int32_t v128;
    int32_t v171;
    int32_t v195;
    int32_t v275;
    int32_t v306;
    if (call(f_0013D460, 0x10C908) != 1) {
        call(f_00335288, 0x10C934, -1);
    } else {
        v17 = call(f_0013D3C8, 0x10C91C, 0);
        call(f_00335288, 0x10C924, v17);
    }
    v33 = 0;
    i32(frame.sp + 0x30) = call(f_00211230, 0x10C940, 0);
    i32(0x437AA0) = 9;
    i = 0;
    v38 = call(f_0029C778, 0x10C960, 0x3ECD78 /* "replayps.art" */);
    v41 = 0;
    i32(frame.sp + 0x34) = 1;
    i32(0x3C3C5C) = 1;
    i32(0x3C3C58) = 0;
    call(f_00177248, 0x10C990);
    call(f_00175600, 0x10C998);
    v59 = call(f_00337718, 0x10C9A0) - 0x7D0;
    i32(frame.sp + 0x38) = 1;
    call(f_00106998, 0x10C9B0);
    call(f_002114E0, 0x10C9BC, 0, 0);
    call(f_00337718, 0x10C9C4);
    for (;;) {
        if (call(f_001918D0, 0x10C9E4) != 0 && v59 + 0x7D0 < call(f_00337718, 0x10C9F4)) {
            call(f_00176710, 0x10CA0C);
            call(f_00175600, 0x10CA14);
            v59 = call(f_00337718, 0x10CA1C);
        }
        for (;;) {
            v88 = call(f_001766E8, 0x10CA28);
            if (v88 != i32(frame.sp + 0x34)) {
                i32(frame.sp + 0x34) = v88;
                if (v88 != 0) {
                    call(f_002393B8, 0x10CA54);
                } else {
                    call(f_002393A8, 0x10CA44);
                }
            }
            v33 = i32(0x3C3C58) != 0 ? 1 : v33;
            v101 = call(f_0033C4E8, 0x10CA68);
            v104 = i32(0x3DC978);
            if (v101 != 0) {
                v105 = call(f_0033C4F8, 0x10CA78);
                v109 = call(f_00210FB8, 0x10CA80);
                v113 = call(f_0033C2C8, 0x10CA88);
                v117 = call(f_0013D3E0, 0x10CA90, v113);
                v124 = call(f_0010C7D0, 0x10CAA4, -1 < v117 ? (v109 != 0 ? 0 : v105) : 0);
                v128 = (uint32_t)v124 < (uint32_t)0xB;
                if (v124 != 0) {
                    call(f_0011D6B0, 0x10CAB8);
                    v128 = (uint32_t)v124 < (uint32_t)0xB;
                }
                if (v128 == 0) {
                    call(f_00331DF0, 0x10CBA4, 0x3ECD88 /* "control-stream replay - action %d undefined!" */, v124);
                } else {
                    if (v124 == 1) {
                        v171 = 0xA;
                    } else if (v124 == 2) {
                        v171 = 0xB;
                    } else if (v124 == 3) {
                        v171 = 0xC;
                    } else if (v124 == 4) {
                        v171 = 0xD;
                    } else {
                        if (v124 != 5) {
                            if (v124 == 6) {
                                call(f_0020F780, 0x10CB14, 0);
                                v104 = i32(0x3DC978);
                                goto L10CBA8;
                            }
                            if (v124 == 7) {
                                call(f_0020F768, 0x10CB24, 0);
                                v104 = i32(0x3DC978);
                                goto L10CBA8;
                            }
                            if (v124 == 8) {
                                v33 = 1;
                                call(f_00175890, 0x10CB34);
                                v104 = i32(0x3DC978);
                                goto L10CBA8;
                            }
                            if (v124 == 9) {
                                v59 = call(f_00337718, 0x10CB44);
                                call(f_00176710, 0x10CB4C);
                                call(f_00175600, 0x10CB54);
                                v104 = i32(0x3DC978);
                                goto L10CBA8;
                            }
                            if (v124 != 0xA) goto L10CBA4;
                            if (call(f_001766E8, 0x10CB64) == 0) {
                                call(f_00176710, 0x10CB8C);
                                v104 = i32(0x3DC978);
                                goto L10CBA8;
                            }
                            call(f_002110C8, 0x10CB74);
                            call(f_001766F8, 0x10CB7C);
                            v104 = i32(0x3DC978);
                            goto L10CBA8;
                        }
                        v171 = 9;
                    }
                    v41 = 1;
                    i32(0x437AA0) = v171;
                }
L10CBA4:
                v104 = i32(0x3DC978);
            }
L10CBA8:
            call(f_0034D8A0, 0x10CBB8, 0, 0, v104, i32(0x3DC97C));
            call(f_0034D988, 0x10CBC0, 2);
            call(f_0034D5C0, 0x10CBC8);
            call(f_0020EEC0, 0x10CBD0);
            v195 = v41;
            v41 = 0;
            call(f_001D41B0, 0x10CBE4, i32(0x437AA0), 0, v195);
            call(f_0020F168, 0x10CBF0, kKeep, 0);
            call(f_00337718, 0x10CBF8);
            call(f_0034D8A0, 0x10CC0C, 0, 0, i32(0x3DC978), i32(0x3DC97C));
            call(f_0034D988, 0x10CC14, 2);
            call(f_00297A88, 0x10CC1C, frame.sp);
            call(f_0034D7D0, 0x10CC24, frame.sp);
            call(f_0034E530, 0x10CC48, Num(1.0f), Num(1000.0f), Num(1.4398968f));
            call(f_0034DFE0, 0x10CC50, 8);
            call(f_0034DFE0, 0x10CC58, 4);
            if (v33 != 0) {
                call(f_0011F448, 0x10CC80, Num(to_float(i) * 0.016949153f));
                call(f_002393B8, 0x10CC88);
            }
            call(f_0034DEC0, 0x10CC90, 4);
            call(f_0034DEC0, 0x10CC98, 8);
            call(f_0034E8D0, 0x10CCA0, 0);
            if (call(f_00210FB8, 0x10CCA8) == 0) {
                call(f_0010C098, 0x10CCF0, v38);
            } else {
                call(f_0034E120, 0x10CCB8);
                v275 = call(f_00210FB8, 0x10CCC0);
                call(f_0034E198, 0x10CCD8, 0, 0, i32(0x3DC978), i32(0x3DC97C), v275 << 0x18);
                call(f_0034F670, 0x10CCE0);
            }
            call(f_0034FC78, 0x10CCF8);
            call(f_0026A9D0, 0x10CD00);
            call(f_00335198, 0x10CD08);
            call(f_0033EC78, 0x10CD10);
            v306 = i32(frame.sp + 0x38);
            if (v33 == 0) break;
            ++i;
            if (v306 == 0) {
                call(f_002393B8, 0x10CD28);
                call(f_0029C968, 0x10CD30, v38);
                call(f_00177268, 0x10CD38);
                call(f_0020F798, 0x10CD44, i32(frame.sp + 0x30));
                i32(0x3C3C5C) = 0;
                return ret(0x3C0000);
            }
            i32(frame.sp + 0x38) = i < 0x3C;
        }
    }
}
DECOMP_PORT(0010C8D8, kDiffNoResult)

static void decomp_0010CD80(void) {
    Frame frame(0x310);
    int32_t v12 = call(f_0013D3C8, 0x10CDB0, 0);
    call(f_00335288, 0x10CDB8, v12);
    i32(0x437AA0) = 9;
    i32(frame.sp + 0x14) = 0x3ED200;
    i32(0x3C3CD4) = frame.sp;
    i32(frame.sp + 0x10) = 0;
    call(f_00110218, 0x10CDE0);
    i32(frame.sp + 0x2C) = -1;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x44) = 0x1B;
    i32(frame.sp + 0x40) = -1;
    i32(frame.sp + 0x38) = 6;
    i32(frame.sp + 0x3C) = 0;
    i32(frame.sp + 0x50) = 0x110018;
    i32(frame.sp + 0x58) = 0xD;
    i32(frame.sp + 0x4C) = 6;
    i32(frame.sp + 0x54) = 0;
    i32(frame.sp + 0x64) = 0x110018;
    i32(frame.sp + 0x6C) = 0x70;
    i32(frame.sp + 0x60) = 6;
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x78) = 0x110070;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x7C) = 0;
    i32(frame.sp + 0x20) = 0x3ECDF0 /* "exit" */;
    i32(frame.sp + 0x8C) = 0x10FF68;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x94) = 0;
    i32(frame.sp + 0x90) = 0;
    i32(frame.sp + 0x70) = 0x3ECDF8 /* "play" */;
    i32(frame.sp + 0x84) = 0x3ECE00 /* "stop" */;
    i32(frame.sp + 0x98) = 0x3ECE08;
    i32(frame.sp + 0xA0) = 0x10FFD0;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x34) = 0x3ECB50;
    i32(frame.sp + 0x48) = 0x3ECB50;
    i32(frame.sp + 0x5C) = 0x3ECB50;
    i32(frame.sp + 0xA4) = 0;
    i32(frame.sp + 0xA8) = 0;
    i32(frame.sp + 0xB0) = 0;
    i32(frame.sp + 0xB4) = 0x10FFB8;
    i32(frame.sp + 0xBC) = 0;
    i32(frame.sp + 0xB8) = 0;
    i32(frame.sp + 0xAC) = 0x3ECE10;
    i32(frame.sp + 0xC4) = 0;
    i32(frame.sp + 0xC8) = 0x10FFE8;
    i32(frame.sp + 0xD0) = 0;
    i32(frame.sp + 0xCC) = 0;
    i32(frame.sp + 0xC0) = 0x3ECE18 /* "rw_end" */;
    i32(frame.sp + 0xD8) = 0;
    i32(frame.sp + 0xDC) = 0x10FF88;
    i32(frame.sp + 0xE4) = 0;
    i32(frame.sp + 0xE0) = 0;
    i32(frame.sp + 0xD4) = 0x3ECE20 /* "ff_end" */;
    i32(frame.sp + 0xF8) = 0x125;
    i32(frame.sp + 0xF0) = 0x10FFD0;
    i32(frame.sp + 0xEC) = 6;
    i32(frame.sp + 0xF4) = 0;
    i32(frame.sp + 0xE8) = 0x3ECB50;
    i32(frame.sp + 0x10C) = 0x127;
    i32(frame.sp + 0x104) = 0x10FFB8;
    i32(frame.sp + 0x100) = 6;
    i32(frame.sp + 0x108) = 0;
    i32(frame.sp + 0xFC) = 0x3ECB50;
    i32(frame.sp + 0x120) = 0x325;
    i32(frame.sp + 0x118) = 0x10FFE8;
    i32(frame.sp + 0x114) = 6;
    i32(frame.sp + 0x11C) = 0;
    i32(frame.sp + 0x110) = 0x3ECB50;
    i32(frame.sp + 0x128) = 6;
    i32(frame.sp + 0x124) = 0x3ECB50;
    i32(frame.sp + 0x12C) = 0x10FF88;
    i32(frame.sp + 0x134) = 0x327;
    i32(frame.sp + 0x130) = 0;
    i32(frame.sp + 0x138) = 0x3ECE28 /* "driver" */;
    i32(frame.sp + 0x13C) = 3;
    i32(frame.sp + 0x140) = 0x437AD0;
    i32(frame.sp + 0x144) = 0x20;
    i32(frame.sp + 0x148) = 0;
    i32(frame.sp + 0x14C) = 0x3ECE30 /* "next_driver" */;
    i32(frame.sp + 0x150) = 0;
    i32(frame.sp + 0x15C) = 0;
    i32(frame.sp + 0x154) = 0x10FE18;
    i32(frame.sp + 0x158) = 0;
    i32(frame.sp + 0x174) = 0x3ECE40 /* "prev_driver" */;
    i32(frame.sp + 0x170) = 0x121;
    i32(frame.sp + 0x164) = 6;
    i32(frame.sp + 0x168) = 0x10FE18;
    i32(frame.sp + 0x16C) = 0;
    i32(frame.sp + 0x160) = 0x3ECB50;
    i32(frame.sp + 0x178) = 0;
    i32(frame.sp + 0x184) = 0;
    i32(frame.sp + 0x17C) = 0x10FDF8;
    i32(frame.sp + 0x180) = 0;
    i32(frame.sp + 0x188) = 0x3ECB50;
    i32(frame.sp + 0x18C) = 6;
    i32(frame.sp + 0x198) = 0x122;
    i32(frame.sp + 0x190) = 0x10FDF8;
    i32(frame.sp + 0x194) = 0;
    i32(frame.sp + 0x19C) = 0x3ECB50;
    i32(frame.sp + 0x1AC) = 0x124;
    i32(frame.sp + 0x1A4) = 0x10FE38;
    i32(frame.sp + 0x1A0) = 6;
    i32(frame.sp + 0x1A8) = 0;
    i32(frame.sp + 0x1B4) = 3;
    i32(frame.sp + 0x1B0) = 0x3ECE50 /* "camera" */;
    i32(frame.sp + 0x1BC) = 0x20;
    i32(frame.sp + 0x1B8) = 0x437AB0;
    i32(frame.sp + 0x1C0) = 0;
    i32(frame.sp + 0x1C4) = 0x3ECE58 /* "next_camera" */;
    i32(frame.sp + 0x1D4) = 0;
    i32(frame.sp + 0x1C8) = 0;
    i32(frame.sp + 0x1CC) = 0x10FE90;
    i32(frame.sp + 0x1D0) = 0;
    i32(frame.sp + 0x1D8) = 0x3ECE68 /* "prev_camera" */;
    i32(frame.sp + 0x1E8) = 0;
    i32(frame.sp + 0x1DC) = 0;
    i32(frame.sp + 0x1E0) = 0x10FE68;
    i32(frame.sp + 0x1E4) = 0;
    i32(frame.sp + 0x200) = 0x3ECB50;
    i32(frame.sp + 0x1FC) = 0x6F;
    i32(frame.sp + 0x1F4) = 0x10FE90;
    i32(frame.sp + 0x1F0) = 6;
    i32(frame.sp + 0x1F8) = 0;
    i32(frame.sp + 0x214) = 0x3ECE78 /* "__first" */;
    i32(frame.sp + 0x210) = 0x20;
    i32(frame.sp + 0x204) = 6;
    i32(frame.sp + 0x208) = 0x10FE68;
    i32(frame.sp + 0x20C) = 0;
    i32(frame.sp + 0x1EC) = 0x3ECB50;
    i32(frame.sp + 0x218) = 5;
    i32(frame.sp + 0x224) = 0;
    i32(frame.sp + 0x21C) = frame.sp;
    i32(frame.sp + 0x220) = 0;
    uint64_t v130 = u64(0x437860);
    int32_t v131 = i32(0x437868);
    u64(frame.sp + 0x228) = u64(0x437858);
    u64(frame.sp + 0x230) = v130;
    i32(frame.sp + 0x238) = v131;
    call(f_002110C8, 0x10D1B0);
    call(f_001BEBC0, 0x10D1B8);
    call(f_003A5FD0, 0x10D1C8, frame.sp + 0x260, 0, 0x14);
    int32_t v150 = i32(0x3DC978);
    int32_t v152 = i32(0x3DC97C);
    i32(frame.sp + 0x264) = frame.sp + 0x20;
    i32(frame.sp + 0x260) = 0x3ECE80 /* "Replay2.lyt" */;
    i32(frame.sp + 0x268) = 0x10BD00;
    u64(frame.sp + 0x240) = u64(frame.sp + 0x260);
    u64(frame.sp + 0x248) = u64(frame.sp + 0x268);
    i32(frame.sp + 0x250) = i32(frame.sp + 0x270);
    call(f_00270C10, 0x10D230, frame.sp + 0x240, v150 - 0x136, v152 - 0xA0, 2);
    call(f_002393B8, 0x10D238);
    call(f_001BEB70, 0x10D240);
    call(f_00335288, 0x10D248, -1);
    call(f_00110228, 0x10D254, frame.sp, 2);
    return ret(0);
}
DECOMP_PORT(0010CD80, 0)

static void decomp_0010D288(void) {
    Frame frame(0xD0);
    int32_t v3 = call(f_00335278, 0x10D298);
    int32_t v8 = call(f_003353E8, 0x10D2A4, frame.sp, v3);
    if (v8 != 0 && 0.25f < abs(f32(frame.sp))) {
        call(f_001BEB70, 0x10D2D4);
        Num r22 = call_f(f_002718F8, 0x10D2DC);
        Num r24 = f32(frame.sp);
        Num r27 = -1.0f;
        if (0.0f < r24) r27 = 1.0f;
        v8 = call(f_001BECA0, 0x10D328, Num(r22 * r27 * (r24 * r24 * 10.0f)));
    }
    return ret(v8);
}
DECOMP_PORT(0010D288, kDiffNoResult)

static void decomp_0010D338(void) {
    Frame frame(0x360);
    int32_t v5;
    int32_t v25;
    int32_t v56;
    int32_t v68;
    int32_t v71;
    int32_t v73;
    int32_t v78;
    int32_t v88;
    int32_t v95;
    int32_t v105;
    int32_t v146;
    int32_t v148;
    int32_t v152;
    int32_t v154;
    int32_t v155;
    int32_t v240;
    int32_t v274;
    int32_t v280;
    Num r307;
    Num r308;
    int32_t v323;
    int32_t v327;
    int32_t v367;
    uint64_t v373;
    uint64_t v374;
    int32_t v376;
    Num r377;
    int32_t v379;
    int32_t v381;
    int32_t v382;
    Num r385;
    int32_t v397;
    uint64_t v400;
    uint64_t v401;
    int32_t v403;
    Num r404;
    int32_t v406;
    int32_t v408;
    int32_t v409;
    Num r412;
    int32_t v420;
    uint64_t v427;
    uint64_t v428;
    int32_t v430;
    Num r431;
    int32_t v433;
    int32_t v435;
    int32_t v436;
    Num r439;
    int32_t v483;
    int32_t v485;
    v5 = 8;
    v25 = call(f_0013D3C8, 0x10D39C, 0);
    i32(frame.sp + 0x244) = v25;
    i32(frame.sp + 0x24C) = 0;
    call(f_00335288, 0x10D3AC, v25);
    i32(frame.sp + 0x254) = 0;
    i32(frame.sp + 0x14) = 0x3ED200;
    i32(0x3C3CD4) = frame.sp;
    i32(frame.sp + 0x258) = 0;
    i32(0x437AA0) = 9;
    i32(frame.sp + 0x25C) = 0;
    i32(frame.sp + 0x10) = 0;
    call(f_00110218, 0x10D3DC);
    i32(frame.sp + 0x248) = call(f_00211230, 0x10D3E4, 0);
    i32(0x437AA0) = 9;
    i32(frame.sp + 0x250) = call(f_0029C778, 0x10D3FC, 0x3ECD78 /* "replayps.art" */);
    f32(frame.sp + 0x240) = 1.0f;
    call(f_002114E0, 0x10D418, 0, 0);
    v56 = 1;
    i32(frame.sp + 0x260) = call(f_00337718, 0x10D420);
    call(f_002110C8, 0x10D428);
    call(f_001BEBC0, 0x10D430);
    i32(frame.sp + 0x268) = frame.sp + 0x20;
    i32(frame.sp + 0x264) = frame.sp + 0x240;
    for (;;) {
        v68 = call(f_0033C4E8, 0x10D464);
        v71 = i32(frame.sp + 0x268);
        if (v68 != 0) {
            v73 = call(f_0033C4F8, 0x10D474);
            v78 = i32(frame.sp + 0x24C) == 0 ? v73 : 0;
            if (i32(frame.sp + 0x25C) == 0) {
                if (v78 == 0x20) {
                    v56 = -1;
                    i32(frame.sp + 0x254) = 1;
                } else if (v78 >= 0x21) {
                    if (v78 == 0x125) {
                        if (v5 <= 0) {
                            v88 = i32(frame.sp + 0x254);
                            goto L10D518;
                        }
                        --v5;
                    } else {
                        v88 = i32(frame.sp + 0x254);
                        if (v78 != 0x127) goto L10D518;
                        if (v5 >= 8) {
                            v88 = i32(frame.sp + 0x254);
                            goto L10D518;
                        }
                        ++v5;
                    }
                } else {
                    v88 = i32(frame.sp + 0x254);
                    if (v78 != 0xD) goto L10D518;
                    v56 = 1;
                    i32(frame.sp + 0x254) = 1;
                }
            } else {
                i32(frame.sp + 0x25C) = call(f_0010FCF0, 0x10D48C, v78);
            }
            v88 = i32(frame.sp + 0x254);
L10D518:
            v95 = i32(frame.sp + 0x25C);
            if (v88 != 0) {
                if (v95 != 0) {
                    i32(frame.sp + 0x254) = 0;
                } else {
                    if ((uint32_t)v5 >= (uint32_t)9) {
                        call(f_00331DF0, 0x10D600, 0x3ECE90 /* "invalid replay button pushed %d" */, v5);
                    } else {
                        v105 = v5;
                        if (v105 == 0) {
                            if (v56 <= 0) {
                                call(f_0020F780, 0x10D5C4, 0);
                                i32(frame.sp + 0x254) = 0;
                                goto L10D604;
                            }
                            call(f_0020F768, 0x10D5B4, 0);
                            i32(frame.sp + 0x254) = 0;
                            goto L10D604;
                        }
                        if (v105 == 1) {
                            call(f_0010FE90, 0x10D58C);
                            i32(frame.sp + 0x254) = 0;
                            goto L10D604;
                        }
                        if (v105 == 2) {
                            call(f_0010FFE8, 0x10D56C);
                            i32(frame.sp + 0x254) = 0;
                            goto L10D604;
                        }
                        if (v105 == 4) {
                            call(f_00110018, 0x10D59C);
                            i32(frame.sp + 0x254) = 0;
                            goto L10D604;
                        }
                        if (v105 == 6) {
                            call(f_0010FF88, 0x10D57C);
                            i32(frame.sp + 0x254) = 0;
                            goto L10D604;
                        }
                        if (v105 == 7) {
                            i32(frame.sp + 0x25C) = 1;
                        } else if (v105 == 8) {
                            i32(frame.sp + 0x24C) = 1;
                            call(f_0010FF68, 0x10D5DC);
                            i32(frame.sp + 0x254) = 0;
                            goto L10D604;
                        }
                    }
                    i32(frame.sp + 0x254) = 0;
                }
L10D604:
                v71 = i32(frame.sp + 0x268);
            } else {
                call(f_00115AA8, 0x10D530, v78, 0x437AA0);
                v71 = i32(frame.sp + 0x268);
            }
        }
        v146 = 0;
        v148 = call(f_003353E8, 0x10D614, v71, i32(frame.sp + 0x244));
        v152 = i32(frame.sp + 0x40);
        if (v148 != 0) {
            if (v152 != 0) {
                v146 = 1;
            } else {
                v154 = i32(frame.sp + 0x25C);
                if (i32(frame.sp + 0x44) == 0) goto L10D638;
                v146 = 1;
            }
        }
        v154 = i32(frame.sp + 0x25C);
L10D638:
        v155 = i32(frame.sp + 0x260);
        if (v154 == 0) {
            call(f_0010FAC0, 0x10D664, i32(frame.sp + 0x264), v155, kKeep, v154);
        } else {
            v146 = 1;
            call(f_0010D288, 0x10D648);
            call(f_0010FB40, 0x10D654, i32(frame.sp + 0x264), i32(frame.sp + 0x260));
        }
        i32(frame.sp + 0x260) = call(f_00337718, 0x10D66C);
        if (call(f_001BFAA0, 0x10D674) == 0) {
            call(f_002393A8, 0x10D694);
        } else {
            call(f_002393B8, 0x10D684);
        }
        if (call(f_002CE1F0, 0x10D69C) == 0) {
            if (v146 != 0) {
                if (v5 != 5) {
                    if (v5 == 3) call(f_0010FFD0, 0x10D6D4);
                } else {
                    call(f_0010FFB8, 0x10D6BC);
                }
            }
            call(f_0010BC20, 0x10D6DC);
            call(f_0034D8A0, 0x10D6F4, 0, 0, i32(0x3DC978), i32(0x3DC97C));
            call(f_0034D988, 0x10D6FC, 2);
            call(f_0034D5C0, 0x10D704);
            call(f_0020EEC0, 0x10D70C);
            call(f_001D41B0, 0x10D720, i32(0x437AA0), 0, 0);
            call(f_0020F168, 0x10D72C, kKeep, 0);
            if (i32(frame.sp + 0x25C) == 0 || f32(frame.sp + 0x240) < 1.0f) {
                v240 = 0;
                call(f_0034D8A0, 0x10D774, 0, 0, i32(0x3DC978), i32(0x3DC97C));
                call(f_0034D988, 0x10D790, 2);
                call(f_00297A88, 0x10D7B4, frame.sp + 0xE0);
                call(f_0034D7D0, 0x10D7C8, frame.sp + 0xE0);
                v274 = 0;
                v280 = v146 * 2;
                call(f_0034E530, 0x10D7F4, Num(1.0f), Num(1000.0f), Num(1.4398968f));
                call(f_0034DFE0, 0x10D7FC, 8);
                call(f_0034DFE0, 0x10D804, 4);
                r307 = call_f(f_0010FA00, 0x10D80C, Num(f32(frame.sp + 0x240))) * 120.0f + 260.0f;
                r308 = r307 - 49.0f;
                call(f_0011E668, 0x10D848, (int32_t)0x82000000u, Num(-430.0f), r307, Num(865.0f), Num(115.0f));
                call(f_0011E668, 0x10D864, (int32_t)0x82000000u, Num(-430.0f), Num(r307 - 115.0f - 2.0f), Num(865.0f), Num(2.0f));
                v323 = call(f_002112E8, 0x10D86C, 0);
                v327 = call(f_00213238, 0x10D874, v323);
                call(f_0011B8C8, 0x10D89C, (int32_t)0xFF000000u, 0xC, v327 + 0xB8, Num(1.2f), Num(2.0f), Num(r308 - 43.0f));
                call(f_0011B8C8, 0x10D8C4, -12225, 0xC, v327 + 0xB8, Num(1.2f), Num(0.0f), Num(r308 - 41.0f));
                call(f_0011D298, 0x10D8CC);
                v367 = frame.sp + 0x110;
                for (;;) {
                    v373 = u64(0x3ECEB8);
                    v374 = u64(0x3ECEC0);
                    u64(frame.sp + 0x110) = u64(0x3ECEB0);
                    u64(frame.sp + 0x118) = v373;
                    u64(frame.sp + 0x120) = v374;
                    v376 = i32(0x3ECED0);
                    u64(frame.sp + 0x128) = u64(0x3ECEC8);
                    i32(frame.sp + 0x130) = v376;
                    r377 = to_float(v274) + -248.0f;
                    if (v5 != v240) {
                        v379 = i32(v367) + 1;
                    } else {
                        v379 = i32(v367) + v280;
                    }
                    v381 = i32(frame.sp + 0x250);
                    if (v240 == 4) {
                        v382 = call(f_001BFAA0, 0x10D958);
                        v381 = i32(frame.sp + 0x250);
                        if (v382 != 0) {
                            if (v146 == 0) {
                                v379 = 9;
                            } else {
                                r385 = r377;
                                if (v5 == v240) goto L10D97C;
                                v379 = 9;
                                v381 = i32(frame.sp + 0x250);
                            }
                        }
                    }
                    r385 = r377;
L10D97C:
                    call(f_0011C730, 0x10D990, v381, v379, r385, r308, Num(0.0f), Num(0.0f));
                    v397 = v240 + 1;
                    v400 = u64(0x3ECEB8);
                    v401 = u64(0x3ECEC0);
                    u64(frame.sp + 0x110) = u64(0x3ECEB0);
                    u64(frame.sp + 0x118) = v400;
                    u64(frame.sp + 0x120) = v401;
                    v403 = i32(0x3ECED0);
                    u64(frame.sp + 0x128) = u64(0x3ECEC8);
                    i32(frame.sp + 0x130) = v403;
                    r404 = to_float(v274 + 0x37) + -248.0f;
                    if (v5 != v397) {
                        v406 = i32(v367 + 4) + 1;
                    } else {
                        v406 = i32(v367 + 4) + v280;
                    }
                    v408 = i32(frame.sp + 0x250);
                    if (v397 == 4) {
                        v409 = call(f_001BFAA0, 0x10DA20);
                        v408 = i32(frame.sp + 0x250);
                        if (v409 != 0) {
                            if (v146 == 0) {
                                v406 = 9;
                            } else {
                                r412 = r404;
                                if (v5 == 4) goto L10DA44;
                                v406 = 9;
                                v408 = i32(frame.sp + 0x250);
                            }
                        }
                    }
                    r412 = r404;
L10DA44:
                    call(f_0011C730, 0x10DA58, v408, v406, r412, r308, Num(0.0f), Num(0.0f));
                    v420 = v240 + 2;
                    v427 = u64(0x3ECEB8);
                    v428 = u64(0x3ECEC0);
                    u64(frame.sp + 0x110) = u64(0x3ECEB0);
                    u64(frame.sp + 0x118) = v427;
                    u64(frame.sp + 0x120) = v428;
                    v430 = i32(0x3ECED0);
                    u64(frame.sp + 0x128) = u64(0x3ECEC8);
                    i32(frame.sp + 0x130) = v430;
                    r431 = to_float(v274 + 0x6E) + -248.0f;
                    if (v5 != v420) {
                        v433 = i32(v367 + 8) + 1;
                    } else {
                        v433 = i32(v367 + 8) + v280;
                    }
                    v435 = i32(frame.sp + 0x250);
                    if (v420 == 4) {
                        v436 = call(f_001BFAA0, 0x10DAE8);
                        v435 = i32(frame.sp + 0x250);
                        if (v436 != 0) {
                            if (v146 == 0) {
                                v433 = 9;
                            } else {
                                r439 = r431;
                                if (v5 == v420) goto L10DB0C;
                                v433 = 9;
                                v435 = i32(frame.sp + 0x250);
                            }
                        }
                    }
                    r439 = r431;
L10DB0C:
                    call(f_0011C730, 0x10DB20, v435, v433, r439, r308, Num(0.0f), Num(0.0f));
                    v240 += 3;
                    v367 += 0xC;
                    v274 += 0xA5;
                    if (v240 >= 9) {
                        if (i32(frame.sp + 0x24C) != 0) {
                            call(f_0011F448, 0x10DB5C, Num(to_float(i32(frame.sp + 0x258)) * 0.05263158f));
                            call(f_002393B8, 0x10DB64);
                        }
                        call(f_0034DEC0, 0x10DB6C, 4);
                        call(f_0034DEC0, 0x10DB74, 8);
                        break;
                    }
                }
            }
            call(f_0034FC78, 0x10DB7C);
            call(f_0026A9D0, 0x10DB84);
            call(f_00335198, 0x10DB8C);
            call(f_0033EC78, 0x10DB94);
            v483 = i32(frame.sp + 0x258);
            if (i32(frame.sp + 0x24C) != 0) {
                v485 = i32(frame.sp + 0x258);
                if (v483 >= 0x14) goto L10DBAC;
                i32(frame.sp + 0x25C) = 1;
                i32(frame.sp + 0x258) = v485 + 1;
            }
            v56 = 1;
            continue;
        }
L10DBAC:
        call(f_0011D2B8, 0x10DBB4);
        call(f_002393B8, 0x10DBBC);
        call(f_0029C968, 0x10DBC4, i32(frame.sp + 0x250));
        call(f_001BEB70, 0x10DBCC);
        call(f_00335288, 0x10DBD4, -1);
        call(f_0020F798, 0x10DBE0, i32(frame.sp + 0x248));
        return ret(call(f_00110228, 0x10DBEC, frame.sp, 2));
    }
}
DECOMP_PORT(0010D338, 0)

static void decomp_0010DC48(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v25;
    int32_t v28;
    int32_t v38;
    int32_t v78;
    int32_t v138;
    if (self == 0) call(f_0020EB20, 0x10DC78);
    for (;;) {
        call(f_00115D28, 0x10DC90);
        if (call(f_00331A28, 0x10DC98) != 0) {
            v25 = call(f_00331B20, 0x10DCA8, frame.sp);
            v28 = i32(frame.sp);
            if (v25 != 0) {
                if (v28 == 2) break;
                if (v28 >= 3) {
                    if (v28 == 4) break;
                } else if (v28 == 0) break;
            }
        }
        if (call(f_0033C4E8, 0x10DCE4) != 0) {
            v38 = call(f_0033C4F8, 0x10DCF4);
            if (v38 == 0x121) {
                call(f_0020F768, 0x10DD9C, -1);
            } else {
                if (v38 >= 0x122) {
                    if (v38 == 0x128) goto L10DE00;
                    if (v38 >= 0x129) {
                        if (v38 == 0x325) {
                            call(f_0010FFE8, 0x10DDE4);
                            goto L10DE48;
                        }
                        if (v38 == 0x327) {
                            call(f_0010FF88, 0x10DDF8);
                            goto L10DE48;
                        }
                    } else {
                        if (v38 == 0x122) {
                            call(f_0020F780, 0x10DDB0, -1);
                            goto L10DE48;
                        }
                        if (v38 == 0x124) {
                            v78 = call(f_00211230, 0x10DDC4, -1);
                            call(f_0020F798, 0x10DDD0, v78);
                            goto L10DE48;
                        }
                    }
                } else {
                    if (v38 == 0x70) goto L10DE00;
                    if (v38 >= 0x71) {
                        if (v38 == 0xCB || v38 == 0xCD) goto L10DE48;
                    } else if (v38 == 0x1B) break;
                }
                call(f_00115AA8, 0x10DE3C, v38, 0x437AA0);
                goto L10DE48;
L10DE00:
                call(f_00110018, 0x10DE0C);
            }
        }
L10DE48:
        if (call(f_0033C2B0, 0x10DE50) == 0) {
            if (call(f_0033C2B0, 0x10DE70) != 0) call(f_0010FFB8, 0x10DE80);
        } else {
            call(f_0010FFD0, 0x10DE60);
        }
        call(f_0010BC20, 0x10DE88);
        if (call(f_001BFAA0, 0x10DE90) != 0) {
            call(f_002393B8, 0x10DEB0);
            v138 = i32(0x3DC978);
        } else {
            call(f_002393A8, 0x10DEA0);
            v138 = i32(0x3DC978);
        }
        call(f_0034D8A0, 0x10DEC4, 0, 0, v138, i32(0x3DC97C));
        call(f_0034D988, 0x10DECC, 3);
        call(f_0034D5C0, 0x10DED4);
        call(f_0020EEC0, 0x10DEDC);
        call(f_001D41B0, 0x10DEEC, i32(0x437AA0), 0, 0);
        call(f_0020F168, 0x10DEF8, kKeep, 0);
        call(f_0034FC78, 0x10DF00);
        call(f_0026A9D0, 0x10DF08);
        call(f_0033EC78, 0x10DF10);
    }
    if (self == 0) {
        call(f_00211590, 0x10DE24);
        call(f_00110DA0, 0x10DE2C, i32(0x437AA8));
    }
    return ret(0);
}
DECOMP_PORT(0010DC48, 0)

static void decomp_0010DF40(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00211740, 0x10DF54);
    call(f_00112B48, 0x10DF5C, self);
    return tail(frame, f_00112A08, self);
}
DECOMP_PORT(0010DF40, kDiffNoResult)

static void decomp_0010DF70(void) {
    Frame frame(0x160);
    call(f_001BEB70, 0x10DF8C);
    if (i32(0x3C3C90) == 0) {
        call(f_00134708, 0x10DFA8, 0x436D78, 0x3ECF20 /* "ReplaySaveDialog:Title" */);
        i32(0x3C3C90) = 1;
    }
    if (i32(0x3C3C94) == 0) {
        call(f_00134708, 0x10DFD0, 0x436D88, 0x3ECF38 /* "ReplaySaveDialog:ReplayFile" */);
        i32(0x3C3C94) = 1;
    }
    if (i32(0x3C3C98) == 0) {
        call(f_00134708, 0x10DFFC, 0x436D98, 0x3ECF58 /* "ReplaySaveErrorDialog:ErrTitle" */);
        i32(0x3C3C98) = 1;
    }
    if (i32(0x3C3C9C) == 0) {
        call(f_00134708, 0x10E028, 0x436DA8, 0x3ECF78 /* "ReplaySaveErrorDialog:CouldntSaveReplay" */);
        i32(0x3C3C9C) = 1;
    }
    int32_t v56 = i8(0x3ECFA8);
    int32_t v57 = i8(0x3ECFA9);
    u64(frame.sp) = u64(0x3ECFA0 /* "replay.rpl" */);
    i8(frame.sp + 8) = v56;
    i8(frame.sp + 9) = v57;
    i8(frame.sp + 0xA) = i8(0x3ECFAA);
    call(f_003A5FD0, 0x10E074, frame.sp + 0xB, 0, 0xF9);
    call(f_0010B830, 0x10E080, 0x436D78);
    int32_t v68 = i32(0x436D7C);
    call(f_0010B830, 0x10E08C, 0x436D88);
    if (call(f_002730C0, 0x10E0B0, v68, i32(0x436D8C), 0x3ECCE0 /* "*.rpl" */, frame.sp, 0x104, 0x437948) != 0) {
        int32_t v87 = call(f_0032EF80, 0x10E0C0, frame.sp);
        i32(frame.sp + 0x110) = v87;
        if (v87 == -1) {
            call(f_0010B830, 0x10E104, 0x436D98);
            int32_t v113 = i32(0x436D9C);
            call(f_0010B830, 0x10E118, 0x436DA8);
            call(f_00271D08, 0x10E124, v113, i32(0x436DAC));
        } else {
            call(f_0020EBE8, 0x10E0DC, 0x436E78, v87);
            call(f_001BEEE8, 0x10E0E4, i32(frame.sp + 0x110));
            call(f_00330790, 0x10E0EC, frame.sp + 0x110);
        }
    }
    return ret(0);
}
DECOMP_PORT(0010DF70, 0)

static void decomp_0010E140(void) {
    Frame frame(0x690);
    i32(i32(0x3C3CD4) + 0x18) = 1;
    call(f_002393B8, 0x10E180);
    call(f_00176710, 0x10E188);
    call(f_00211590, 0x10E190);
    i8(0x437A50) = 0;
    i32(0x437AA0) = 0;
    call(f_001D41B0, 0x10E1B0, 0, 0, 0);
    i32(frame.sp + 0x14) = 0x3ED3E0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x30) = 0x3ED440;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x38) = call(f_00347828, 0x10E1E0, 0x3ECB58 /* "jwheel.stp" */);
    int32_t v46 = call(f_00347828, 0x10E1F0, 0x3ECB68 /* "jdetent.stp" */);
    i32(frame.sp + 0x5C4) = frame.sp + 0x180;
    i32(frame.sp + 0x5C0) = frame.sp + 0x150;
    i32(frame.sp + 0x168) = 0x437878;
    uint64_t v52 = u64(0x3DD610);
    i32(i32(frame.sp + 0x5C4) + 0x18) = 0x43787C;
    i32(frame.sp + 0x5C8) = frame.sp + 0x1B0;
    i32(frame.sp + 0x5CC) = frame.sp + 0x1E0;
    i32(frame.sp + 0x34) = v46;
    i32(frame.sp + 0x3C) = 0;
    i32(frame.sp + 0x1C4) = 0x3ED380;
    int32_t v64 = i32(frame.sp + 0x5C8);
    i32(0x437AA4) = 0;
    i32(v64 + 0x18) = 0x437880;
    u64(frame.sp + 0x1D0) = v52;
    i32(frame.sp + 0x1F4) = 0x3ED320;
    i32(frame.sp + 0x40) = 0;
    i32(frame.sp + 0x1F8) = 0x437888;
    i32(0x437AA8) = frame.sp;
    i32(frame.sp + 0x160) = 0;
    i32(frame.sp + 0x164) = 0x3ED380;
    u64(frame.sp + 0x170) = v52;
    i32(frame.sp + 0x190) = 0;
    i32(frame.sp + 0x194) = 0x3ED380;
    u64(frame.sp + 0x1A0) = v52;
    i32(frame.sp + 0x1C0) = 0;
    i32(frame.sp + 0x1F0) = 0;
    int32_t v68 = call(f_00349078, 0x10E2A0, 0x3ECB78 /* "shift.img" */);
    i32(frame.sp + 0x5D0) = frame.sp + 0x200;
    i32(frame.sp + 0x1FC) = v68;
    i32(frame.sp + 0x214) = 0x3ED2C0;
    i32(i32(frame.sp + 0x5D0) + 0x18) = 0x437884;
    i32(frame.sp + 0x210) = 0;
    i32(frame.sp + 0x21C) = call(f_0034CE78, 0x10E2D4, 0x3ECBB8 /* "needle.mod" */);
    i32(frame.sp + 0x274) = 0;
    i32(frame.sp + 0x27C) = -1;
    i32(frame.sp + 0x280) = 0;
    i32(frame.sp + 0x278) = 0;
    i32(frame.sp + 0x294) = 0x1B;
    i32(frame.sp + 0x288) = 6;
    i32(frame.sp + 0x290) = -1;
    i32(frame.sp + 0x28C) = 0;
    i32(frame.sp + 0x2A0) = 0x10DF70;
    i32(frame.sp + 0x2A8) = 0;
    i32(frame.sp + 0x29C) = 0;
    i32(frame.sp + 0x2A4) = 0;
    i32(frame.sp + 0x2BC) = 0x73;
    i32(frame.sp + 0x2B4) = 0x10DF70;
    i32(frame.sp + 0x2B0) = 6;
    i32(frame.sp + 0x2B8) = 0;
    i32(frame.sp + 0x2CC) = -1;
    i32(frame.sp + 0x2D0) = 0;
    i32(frame.sp + 0x2C4) = 0;
    i32(frame.sp + 0x2C8) = 0;
    i32(frame.sp + 0x234) = 0x3ED260;
    i32(frame.sp + 0x2E4) = 0x66;
    i32(frame.sp + 0x2DC) = 0x10DC48;
    i32(frame.sp + 0x2D8) = 6;
    i32(frame.sp + 0x2E0) = 0;
    i32(frame.sp + 0x270) = 0x3ECDF0 /* "exit" */;
    i32(frame.sp + 0x298) = 0x3ECFB0 /* "save" */;
    i32(frame.sp + 0x2C0) = 0x3ECFB8 /* "full_screen" */;
    i32(frame.sp + 0x284) = 0x3ECB50;
    i32(frame.sp + 0x2AC) = 0x3ECB50;
    i32(frame.sp + 0x2D4) = 0x3ECB50;
    i32(frame.sp + 0x230) = 0;
    i32(frame.sp + 0x2EC) = 0;
    i32(frame.sp + 0x2F0) = 0x110070;
    i32(frame.sp + 0x2F4) = 0;
    i32(frame.sp + 0x2F8) = 0;
    i32(frame.sp + 0x304) = 0x10FF68;
    i32(frame.sp + 0x300) = 0;
    i32(frame.sp + 0x308) = 0;
    i32(frame.sp + 0x30C) = 0;
    i32(frame.sp + 0x318) = 0x10FFD0;
    i32(frame.sp + 0x314) = 0;
    i32(frame.sp + 0x31C) = 0;
    i32(frame.sp + 0x320) = 0;
    i32(frame.sp + 0x2E8) = 0x3ECDF8 /* "play" */;
    i32(frame.sp + 0x32C) = 0x10FFB8;
    i32(frame.sp + 0x328) = 0;
    i32(frame.sp + 0x330) = 0;
    i32(frame.sp + 0x334) = 0;
    i32(frame.sp + 0x2FC) = 0x3ECE00 /* "stop" */;
    i32(frame.sp + 0x340) = 0x10FFE8;
    i32(frame.sp + 0x33C) = 0;
    i32(frame.sp + 0x344) = 0;
    i32(frame.sp + 0x348) = 0;
    i32(frame.sp + 0x310) = 0x3ECE08;
    i32(frame.sp + 0x354) = 0x10FF88;
    i32(frame.sp + 0x350) = 0;
    i32(frame.sp + 0x358) = 0;
    i32(frame.sp + 0x35C) = 0;
    i32(frame.sp + 0x324) = 0x3ECE10;
    i32(frame.sp + 0x338) = 0x3ECE18 /* "rw_end" */;
    i32(frame.sp + 0x34C) = 0x3ECE20 /* "ff_end" */;
    i32(frame.sp + 0x364) = 6;
    i32(frame.sp + 0x368) = 0x110018;
    i32(frame.sp + 0x36C) = 0;
    i32(frame.sp + 0x360) = 0x3ECB50;
    i32(frame.sp + 0x370) = 0x128;
    i32(frame.sp + 0x3B0) = 0x3ECE28 /* "driver" */;
    i32(frame.sp + 0x378) = 6;
    i32(frame.sp + 0x384) = 0x70;
    i32(frame.sp + 0x37C) = 0x110018;
    i32(frame.sp + 0x380) = 0;
    i32(frame.sp + 0x3C4) = 0x3ECE30 /* "next_driver" */;
    i32(frame.sp + 0x38C) = 6;
    i32(frame.sp + 0x398) = 0x325;
    i32(frame.sp + 0x390) = 0x10FFE8;
    i32(frame.sp + 0x394) = 0;
    i32(frame.sp + 0x3EC) = 0x3ECE40 /* "prev_driver" */;
    i32(frame.sp + 0x3A0) = 6;
    i32(frame.sp + 0x3AC) = 0x327;
    i32(frame.sp + 0x3A4) = 0x10FF88;
    i32(frame.sp + 0x3A8) = 0;
    i32(frame.sp + 0x374) = 0x3ECB50;
    i32(frame.sp + 0x3B4) = 3;
    i32(frame.sp + 0x3B8) = 0x437AD0;
    i32(frame.sp + 0x3BC) = 0x20;
    i32(frame.sp + 0x3C0) = 0;
    i32(frame.sp + 0x388) = 0x3ECB50;
    i32(frame.sp + 0x3C8) = 0;
    i32(frame.sp + 0x3CC) = 0x10FE18;
    i32(frame.sp + 0x3D4) = 0;
    i32(frame.sp + 0x3D0) = 0;
    i32(frame.sp + 0x39C) = 0x3ECB50;
    i32(frame.sp + 0x3E8) = 0x121;
    i32(frame.sp + 0x5D4) = frame.sp + 0x220;
    i32(frame.sp + 0x3DC) = 6;
    i32(frame.sp + 0x3E0) = 0x10FE18;
    i32(frame.sp + 0x3E4) = 0;
    i32(frame.sp + 0x3D8) = 0x3ECB50;
    i32(frame.sp + 0x3F0) = 0;
    i32(frame.sp + 0x3F4) = 0x10FDF8;
    i32(frame.sp + 0x3F8) = 0;
    i32(frame.sp + 0x3FC) = 0;
    i32(frame.sp + 0x414) = 0x3ECB50;
    i32(frame.sp + 0x404) = 6;
    i32(frame.sp + 0x410) = 0x122;
    i32(frame.sp + 0x408) = 0x10FDF8;
    i32(frame.sp + 0x40C) = 0;
    i32(frame.sp + 0x428) = 0x3ECE50 /* "camera" */;
    i32(frame.sp + 0x418) = 6;
    i32(frame.sp + 0x424) = 0x124;
    i32(frame.sp + 0x41C) = 0x10FE38;
    i32(frame.sp + 0x420) = 0;
    i32(frame.sp + 0x43C) = 0x3ECE58 /* "next_camera" */;
    i32(frame.sp + 0x42C) = 3;
    i32(frame.sp + 0x430) = 0x437AB0;
    i32(frame.sp + 0x434) = 0x20;
    i32(frame.sp + 0x438) = 0;
    i32(frame.sp + 0x450) = 0x3ECE68 /* "prev_camera" */;
    i32(frame.sp + 0x444) = 0x10FE90;
    i32(frame.sp + 0x440) = 0;
    i32(frame.sp + 0x44C) = 0;
    i32(frame.sp + 0x448) = 0;
    i32(frame.sp + 0x478) = 0x3ECFD0 /* "tachometer" */;
    i32(frame.sp + 0x458) = 0x10FE68;
    i32(frame.sp + 0x454) = 0;
    i32(frame.sp + 0x460) = 0;
    i32(frame.sp + 0x45C) = 0;
    i32(frame.sp + 0x400) = 0x3ECB50;
    i32(frame.sp + 0x468) = 5;
    i32(frame.sp + 0x474) = 0;
    i32(frame.sp + 0x470) = 0;
    i32(frame.sp + 0x46C) = i32(frame.sp + 0x5CC);
    i32(frame.sp + 0x464) = 0x3ECFC8 /* "gear" */;
    i32(frame.sp + 0x47C) = 5;
    i32(frame.sp + 0x480) = i32(frame.sp + 0x5D0);
    i32(frame.sp + 0x488) = 0;
    i32(frame.sp + 0x484) = 0;
    i32(frame.sp + 0x48C) = 0x3ECFE0 /* "map" */;
    i32(frame.sp + 0x490) = 5;
    i32(frame.sp + 0x49C) = 0;
    i32(frame.sp + 0x498) = 0;
    i32(frame.sp + 0x494) = i32(frame.sp + 0x5D4);
    i32(frame.sp + 0x4A0) = 0x3ECFE8 /* "speed" */;
    i32(frame.sp + 0x4A4) = 3;
    i32(frame.sp + 0x4AC) = 0x20;
    i32(frame.sp + 0x4A8) = 0x43789C;
    i32(frame.sp + 0x4B0) = 0;
    i32(frame.sp + 0x4B4) = 0x3ECFF0 /* "lap_time" */;
    i32(frame.sp + 0x4B8) = 3;
    i32(frame.sp + 0x4C0) = 0x20;
    i32(frame.sp + 0x4BC) = 0x4378BC;
    i32(frame.sp + 0x4C4) = 0;
    i32(frame.sp + 0x4C8) = 0x3ED000 /* "race_time" */;
    i32(frame.sp + 0x4CC) = 3;
    i32(frame.sp + 0x4D4) = 0x20;
    i32(frame.sp + 0x4D0) = 0x4378DC;
    i32(frame.sp + 0x4D8) = 0;
    i32(frame.sp + 0x4DC) = 0x3ED010 /* "position" */;
    i32(frame.sp + 0x4E0) = 3;
    i32(frame.sp + 0x4E8) = 0x20;
    i32(frame.sp + 0x4E4) = 0x43791C;
    i32(frame.sp + 0x4EC) = 0;
    i32(frame.sp + 0x4F0) = 0x3ED020 /* "lap" */;
    i32(frame.sp + 0x4F4) = 3;
    i32(frame.sp + 0x4F8) = 0x4378FC;
    i32(frame.sp + 0x4FC) = 0x20;
    i32(frame.sp + 0x500) = 0;
    i32(frame.sp + 0x508) = 2;
    i32(frame.sp + 0x504) = 0x3ECFC8 /* "gear" */;
    i32(frame.sp + 0x50C) = 0x43788C;
    i32(frame.sp + 0x514) = 0;
    i32(frame.sp + 0x510) = 0;
    i32(frame.sp + 0x518) = 0x3ED028 /* "throttle" */;
    i32(frame.sp + 0x528) = 0;
    i32(frame.sp + 0x51C) = 5;
    i32(frame.sp + 0x524) = 0;
    i32(frame.sp + 0x520) = i32(frame.sp + 0x5C0);
    i32(frame.sp + 0x52C) = 0x3ED038 /* "brake" */;
    i32(frame.sp + 0x53C) = 0;
    i32(frame.sp + 0x530) = 5;
    i32(frame.sp + 0x538) = 0;
    i32(frame.sp + 0x534) = i32(frame.sp + 0x5C4);
    i32(frame.sp + 0x540) = 0x3ED040 /* "clutch" */;
    i32(frame.sp + 0x550) = 0;
    i32(frame.sp + 0x544) = 5;
    i32(frame.sp + 0x54C) = 0;
    i32(frame.sp + 0x548) = i32(frame.sp + 0x5C8);
    i32(frame.sp + 0x554) = 0x3ED048 /* "view" */;
    i32(frame.sp + 0x558) = 5;
    i32(frame.sp + 0x564) = 0;
    i32(frame.sp + 0x55C) = frame.sp;
    i32(frame.sp + 0x560) = 0;
    uint64_t v249 = u64(0x437860);
    int32_t v250 = i32(0x437868);
    u64(frame.sp + 0x568) = u64(0x437858);
    u64(frame.sp + 0x570) = v249;
    i32(frame.sp + 0x578) = v250;
    i32(frame.sp + 0x5E0) = frame.sp + 0x270;
    call(f_003A5FD0, 0x10E8A8, frame.sp + 0x5A0, 0, 0x14);
    i32(frame.sp + 0x5A0) = 0x3ED050 /* "Replay.lyt" */;
    i32(frame.sp + 0x5A4) = i32(frame.sp + 0x5E0);
    i32(frame.sp + 0x5A8) = 0x10BD00;
    u64(frame.sp + 0x580) = u64(frame.sp + 0x5A0);
    u64(frame.sp + 0x588) = u64(frame.sp + 0x5A8);
    i32(frame.sp + 0x590) = i32(frame.sp + 0x5B0);
    call(f_00270C10, 0x10E904, frame.sp + 0x580, -999, -999, 1);
    call(f_002393B8, 0x10E90C);
    call(f_001106C8, 0x10E918, i32(frame.sp + 0x5D4), 2);
    call(f_00110B70, 0x10E924, i32(frame.sp + 0x5D0), 2);
    call(f_00110C88, 0x10E930, i32(frame.sp + 0x5CC), 2);
    call(f_00110D80, 0x10E93C, i32(frame.sp + 0x5C8), 2);
    call(f_00110D80, 0x10E948, i32(frame.sp + 0x5C4), 2);
    call(f_00110D80, 0x10E954, i32(frame.sp + 0x5C0), 2);
    call(f_00110E48, 0x10E960, frame.sp, 2);
    i32(0x437AA8) = 0;
    call(f_0020EB20, 0x10E96C);
    i32(i32(0x3C3CD4) + 0x18) = 0;
    return ret(0);
}
DECOMP_PORT(0010E140, 0)

static void decomp_0010E9B0(void) {
    Frame frame(0x8A0);
    i32(frame.sp + 0x14) = 0x3ED3E0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x30) = 0x3ED440;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x38) = call(f_00347828, 0x10EA18, 0x3ECB58 /* "jwheel.stp" */);
    int32_t v29 = call(f_00347828, 0x10EA30, 0x3ECB68 /* "jdetent.stp" */);
    int32_t v32 = i32(0x3C3CA0);
    i32(frame.sp + 0x34) = v29;
    i32(frame.sp + 0x3C) = 0;
    f32(0x437AF4) = 5.0f;
    i32(frame.sp + 0x164) = 0x3ED1A0;
    f32(0x437AF8) = 1.0f;
    i32(frame.sp + 0x40) = 0;
    i32(0x437AFC) = 2;
    i32(frame.sp + 0x160) = 0;
    if (v32 == 0) {
        call(f_00134708, 0x10EA88, 0x436DB8, 0x3ED060 /* "ReplayAnalysis:__int32_t" */);
        i32(0x3C3CA0) = 1;
    }
    if (i32(0x3C3CA4) == 0) {
        call(f_00134708, 0x10EAB4, 0x436DC8, 0x3ED080 /* "ReplayAnalysis:Lat" */);
        i32(0x3C3CA4) = 1;
    }
    if (i32(0x3C3CA8) == 0) {
        call(f_00134708, 0x10EAE0, 0x436DD8, 0x3ED098 /* "ReplayAnalysis:Speed" */);
        i32(0x3C3CA8) = 1;
    }
    if (i32(0x3C3CAC) == 0) {
        call(f_00134708, 0x10EB0C, 0x436DE8, 0x3ED0B0 /* "Replay:ExitButton" */);
        i32(0x3C3CAC) = 1;
    }
    if (i32(0x3C3CB0) == 0) {
        call(f_00134708, 0x10EB38, 0x436DF8, 0x3ED0C8 /* "Replay:LoadButton" */);
        i32(0x3C3CB0) = 1;
    }
    if (i32(0x3C3CB4) == 0) {
        call(f_00134708, 0x10EB60, 0x436E08, 0x3ED0E0 /* "Replay:SaveButton" */);
        i32(0x3C3CB4) = 1;
    }
    if (i32(0x3C3CB8) == 0) {
        call(f_00134708, 0x10EB8C, 0x436E18, 0x3ED0F8 /* "Replay:FullScreenButton" */);
        i32(0x3C3CB8) = 1;
    }
    if (i32(0x3C3CBC) == 0) {
        call(f_00134708, 0x10EBB8, 0x436E28, 0x3ED110 /* "Replay:AnalysisButton" */);
        i32(0x3C3CBC) = 1;
    }
    i32(frame.sp + 0x170) = 0x1A;
    i32(frame.sp + 0x180) = 0x114;
    i32(frame.sp + 0x178) = 0x7A;
    i32(frame.sp + 0x17C) = 0x88;
    i32(frame.sp + 0x184) = 0x66;
    i32(frame.sp + 0x174) = 0;
    i32(frame.sp + 0x188) = 0;
    i32(frame.sp + 0x190) = 0;
    i32(frame.sp + 0x198) = 0;
    i32(frame.sp + 0x1AC) = 0;
    i32(frame.sp + 0x1B0) = 1;
    i32(frame.sp + 0x18C) = 0x3ECB50;
    i32(frame.sp + 0x194) = frame.sp;
    i32(frame.sp + 0x19C) = 0;
    i32(frame.sp + 0x1A0) = 0;
    i32(frame.sp + 0x1A8) = 0;
    i32(frame.sp + 0x1A4) = 0;
    i32(frame.sp + 0x1D0) = 2;
    i32(frame.sp + 0x1EC) = 0;
    i32(frame.sp + 0x1B4) = 0;
    i32(frame.sp + 0x1B8) = 0;
    i32(frame.sp + 0x1BC) = 0;
    i32(frame.sp + 0x1C8) = 0;
    i32(frame.sp + 0x1C0) = 0;
    i32(frame.sp + 0x1C4) = 0;
    i32(frame.sp + 0x1D8) = 0;
    i32(frame.sp + 0x1CC) = 0;
    i32(frame.sp + 0x1D4) = 0;
    i32(frame.sp + 0x1DC) = 0;
    i32(frame.sp + 0x1E0) = 0;
    i32(frame.sp + 0x1E4) = 0;
    i32(frame.sp + 0x1E8) = 0;
    i32(frame.sp + 0x1F0) = 1;
    i32(frame.sp + 0x1F4) = 1;
    i32(frame.sp + 0x1F8) = 0;
    i32(frame.sp + 0x210) = 2;
    i32(frame.sp + 0x22C) = 0;
    i32(frame.sp + 0x1FC) = 0;
    i32(frame.sp + 0x208) = 0;
    i32(frame.sp + 0x200) = 0;
    i32(frame.sp + 0x204) = 0;
    i32(frame.sp + 0x218) = 0;
    i32(frame.sp + 0x20C) = 0;
    i32(frame.sp + 0x214) = 0;
    i32(frame.sp + 0x21C) = 0;
    i32(frame.sp + 0x220) = 0;
    i32(frame.sp + 0x224) = 0;
    i32(frame.sp + 0x228) = 0;
    i32(frame.sp + 0x230) = 1;
    i32(frame.sp + 0x234) = 0;
    i32(frame.sp + 0x238) = 0;
    i32(frame.sp + 0x250) = 2;
    i32(frame.sp + 0x26C) = 0;
    i32(frame.sp + 0x23C) = 0;
    i32(frame.sp + 0x248) = 0;
    i32(frame.sp + 0x240) = 0;
    i32(frame.sp + 0x244) = 0;
    i32(frame.sp + 0x258) = 0;
    i32(frame.sp + 0x24C) = 0;
    i32(frame.sp + 0x254) = 0;
    i32(frame.sp + 0x25C) = 0;
    i32(frame.sp + 0x260) = 0;
    i32(frame.sp + 0x264) = 0;
    i32(frame.sp + 0x268) = 0;
    i32(frame.sp + 0x270) = 1;
    i32(frame.sp + 0x274) = 1;
    i32(frame.sp + 0x278) = 0;
    i32(frame.sp + 0x27C) = 0;
    i32(frame.sp + 0x290) = 2;
    i32(frame.sp + 0x2AC) = 0;
    i32(frame.sp + 0x288) = 0;
    i32(frame.sp + 0x280) = 0;
    i32(frame.sp + 0x284) = 0;
    i32(frame.sp + 0x298) = 0;
    i32(frame.sp + 0x28C) = 0;
    i32(frame.sp + 0x294) = 0;
    i32(frame.sp + 0x29C) = 0;
    i32(frame.sp + 0x2A0) = 0;
    i32(frame.sp + 0x2A4) = 0;
    i32(frame.sp + 0x2A8) = 0;
    i32(frame.sp + 0x2B0) = 1;
    i32(frame.sp + 0x2EC) = 0;
    i32(frame.sp + 0x2B4) = 0;
    i32(frame.sp + 0x2B8) = 0;
    i32(frame.sp + 0x2BC) = 0;
    i32(frame.sp + 0x2C8) = 0;
    i32(frame.sp + 0x2C0) = 0;
    i32(frame.sp + 0x2C4) = 0;
    i32(frame.sp + 0x2CC) = 0;
    i32(frame.sp + 0x2D0) = 3;
    i32(frame.sp + 0x2D4) = 0;
    i32(frame.sp + 0x2D8) = 0;
    i32(frame.sp + 0x2DC) = 0;
    i32(frame.sp + 0x2E0) = 0;
    i32(frame.sp + 0x2E4) = 0;
    i32(frame.sp + 0x2E8) = 0;
    call(f_0010B830, 0x10ED98, 0x436E08);
    int32_t v142 = i32(0x436E0C);
    i32(frame.sp + 0x2F0) = 2;
    i32(frame.sp + 0x2F8) = 0x20;
    i32(frame.sp + 0x32C) = 0;
    i32(frame.sp + 0x2FC) = 0x19;
    i32(frame.sp + 0x30C) = v142;
    i32(frame.sp + 0x314) = 0x10DF70;
    i32(frame.sp + 0x2F4) = 0;
    i32(frame.sp + 0x308) = 0;
    i32(frame.sp + 0x300) = 0;
    i32(frame.sp + 0x304) = 0;
    i32(frame.sp + 0x310) = 0;
    i32(frame.sp + 0x318) = 0;
    i32(frame.sp + 0x31C) = 0;
    i32(frame.sp + 0x320) = 0;
    i32(frame.sp + 0x324) = 0;
    i32(frame.sp + 0x328) = 0;
    i32(frame.sp + 0x330) = 1;
    i32(frame.sp + 0x334) = 1;
    i32(frame.sp + 0x36C) = 0;
    i32(frame.sp + 0x338) = 0;
    i32(frame.sp + 0x33C) = 0;
    i32(frame.sp + 0x348) = 0;
    i32(frame.sp + 0x340) = 0;
    i32(frame.sp + 0x344) = 0;
    i32(frame.sp + 0x34C) = 0;
    i32(frame.sp + 0x350) = 3;
    i32(frame.sp + 0x354) = 0;
    i32(frame.sp + 0x358) = 0;
    i32(frame.sp + 0x35C) = 0;
    i32(frame.sp + 0x360) = 0;
    i32(frame.sp + 0x364) = 0;
    i32(frame.sp + 0x368) = 0;
    call(f_0010B830, 0x10EE48, 0x436E18);
    int32_t v156 = i32(0x436E1C);
    i32(frame.sp + 0x370) = 2;
    i32(frame.sp + 0x38C) = v156;
    i32(frame.sp + 0x378) = 0x20;
    i32(frame.sp + 0x37C) = 0x3D;
    i32(frame.sp + 0x394) = 0x10DC48;
    i32(frame.sp + 0x3AC) = 0;
    i32(frame.sp + 0x374) = 0;
    i32(frame.sp + 0x388) = 0;
    i32(frame.sp + 0x380) = 0;
    i32(frame.sp + 0x384) = 0;
    i32(frame.sp + 0x390) = 0;
    i32(frame.sp + 0x398) = 0;
    i32(frame.sp + 0x39C) = 0;
    i32(frame.sp + 0x3A0) = 0;
    i32(frame.sp + 0x3A4) = 0;
    i32(frame.sp + 0x3A8) = 0;
    call(f_0010B830, 0x10EEB0, 0x436E28);
    int32_t v173 = i32(0x436E2C);
    i32(frame.sp + 0x3B0) = 2;
    i32(frame.sp + 0x3B8) = 0x20;
    i32(frame.sp + 0x3B4) = 0xD;
    i32(frame.sp + 0x3BC) = 0x61;
    i32(frame.sp + 0x3CC) = v173;
    i32(frame.sp + 0x3EC) = 0;
    i32(frame.sp + 0x3C8) = 0;
    i32(frame.sp + 0x3C0) = 0;
    i32(frame.sp + 0x3C4) = 0;
    i32(frame.sp + 0x3D0) = 0;
    i32(frame.sp + 0x3D4) = 0;
    i32(frame.sp + 0x3D8) = 0;
    i32(frame.sp + 0x3DC) = 0;
    i32(frame.sp + 0x3E0) = 0;
    i32(frame.sp + 0x3E4) = 0;
    i32(frame.sp + 0x3E8) = 0;
    call(f_0010B830, 0x10EF14, 0x436DE8);
    int32_t v183 = i32(0x436DEC);
    i32(frame.sp + 0x3F0) = 2;
    i32(frame.sp + 0x3F4) = 0x42;
    i32(frame.sp + 0x3F8) = 0x20;
    i32(frame.sp + 0x40C) = v183;
    i32(frame.sp + 0x3FC) = 0x85;
    i32(frame.sp + 0x42C) = 0;
    i32(frame.sp + 0x408) = 0;
    i32(frame.sp + 0x400) = 0;
    i32(frame.sp + 0x404) = 0;
    i32(frame.sp + 0x410) = 0;
    i32(frame.sp + 0x418) = 0;
    i32(frame.sp + 0x414) = 0;
    i32(frame.sp + 0x41C) = 0;
    i32(frame.sp + 0x420) = 0;
    i32(frame.sp + 0x424) = 0;
    i32(frame.sp + 0x428) = 0;
    i32(frame.sp + 0x430) = 4;
    i32(frame.sp + 0x438) = 0x1B;
    i32(frame.sp + 0x46C) = 0;
    i32(frame.sp + 0x434) = -2;
    i32(frame.sp + 0x43C) = 0;
    i32(frame.sp + 0x448) = 0;
    i32(frame.sp + 0x440) = 0;
    i32(frame.sp + 0x444) = 0;
    i32(frame.sp + 0x44C) = 0;
    i32(frame.sp + 0x450) = 0;
    i32(frame.sp + 0x454) = 0;
    i32(frame.sp + 0x458) = 0;
    i32(frame.sp + 0x45C) = 0;
    i32(frame.sp + 0x460) = 0;
    i32(frame.sp + 0x464) = 0;
    i32(frame.sp + 0x468) = 0;
    call(f_0010B830, 0x10EFC8, 0x436DC8);
    int32_t v198 = i32(0x436DCC);
    i32(frame.sp + 0x470) = 0xE;
    i32(frame.sp + 0x47C) = 0x73;
    i32(frame.sp + 0x490) = 2;
    i32(frame.sp + 0x498) = 2;
    i32(frame.sp + 0x48C) = v198;
    i32(frame.sp + 0x4AC) = 0;
    i32(frame.sp + 0x474) = 0;
    i32(frame.sp + 0x478) = 0x12C;
    i32(frame.sp + 0x488) = 0;
    i32(frame.sp + 0x480) = 0;
    i32(frame.sp + 0x484) = 0;
    i32(frame.sp + 0x494) = 0x437AFC;
    i32(frame.sp + 0x49C) = 0;
    i32(frame.sp + 0x4A0) = 0;
    i32(frame.sp + 0x4A4) = 0;
    i32(frame.sp + 0x4A8) = 0;
    call(f_0010B830, 0x10F030, 0x436DB8);
    int32_t v210 = i32(0x436DBC);
    i32(frame.sp + 0x4B0) = 0xE;
    i32(frame.sp + 0x4D0) = 1;
    i32(frame.sp + 0x4D4) = 0x437AFC;
    i32(frame.sp + 0x4D8) = 2;
    i32(frame.sp + 0x4BC) = 0x82;
    i32(frame.sp + 0x4CC) = v210;
    i32(frame.sp + 0x4EC) = 0;
    i32(frame.sp + 0x4B4) = 0;
    i32(frame.sp + 0x4B8) = 0x12C;
    i32(frame.sp + 0x4C8) = 0;
    i32(frame.sp + 0x4C0) = 0;
    i32(frame.sp + 0x4C4) = 0;
    i32(frame.sp + 0x4DC) = 0;
    i32(frame.sp + 0x4E0) = 0;
    i32(frame.sp + 0x4E4) = 0;
    i32(frame.sp + 0x4E8) = 0;
    call(f_0010B830, 0x10F094, 0x436DD8);
    int32_t v221 = i32(0x436DDC);
    i32(frame.sp + 0x4F0) = 0xE;
    i32(frame.sp + 0x50C) = v221;
    i32(frame.sp + 0x4FC) = 0x91;
    i32(frame.sp + 0x510) = 3;
    i32(frame.sp + 0x518) = 2;
    i32(frame.sp + 0x514) = 0x437AFC;
    i32(frame.sp + 0x4F8) = 0x12C;
    i32(frame.sp + 0x52C) = 0;
    i32(frame.sp + 0x4F4) = 0;
    i32(frame.sp + 0x508) = 0;
    i32(frame.sp + 0x500) = 0;
    i32(frame.sp + 0x504) = 0;
    i32(frame.sp + 0x51C) = 0;
    i32(frame.sp + 0x520) = 0;
    i32(frame.sp + 0x524) = 0;
    i32(frame.sp + 0x528) = 0;
    i32(frame.sp + 0x530) = 6;
    i32(frame.sp + 0x54C) = 0x3ED128 /* "%1.1f" */;
    i32(frame.sp + 0x558) = 5;
    i32(frame.sp + 0x538) = 0x1A8;
    i32(frame.sp + 0x53C) = 0x73;
    i32(frame.sp + 0x554) = 0x437AF4;
    f32(frame.sp + 0x55C) = 1.0f;
    i32(frame.sp + 0x56C) = 0;
    i32(frame.sp + 0x534) = 0;
    i32(frame.sp + 0x548) = 0;
    i32(frame.sp + 0x540) = 0;
    i32(frame.sp + 0x544) = 0;
    i32(frame.sp + 0x550) = 0;
    i32(frame.sp + 0x560) = 0;
    i32(frame.sp + 0x564) = 0;
    i32(frame.sp + 0x568) = 0;
    i32(frame.sp + 0x570) = 0x13;
    i32(frame.sp + 0x58C) = 0x3ECB50;
    i32(frame.sp + 0x590) = 0x14;
    f32(frame.sp + 0x5A0) = 10.0f;
    i32(frame.sp + 0x574) = 0;
    i32(frame.sp + 0x578) = 0x196;
    i32(frame.sp + 0x57C) = 0x73;
    f32(frame.sp + 0x59C) = 0.5f;
    i32(frame.sp + 0x594) = 0x437AF4;
    i32(frame.sp + 0x5AC) = 0;
    i32(frame.sp + 0x588) = 0;
    i32(frame.sp + 0x580) = 0;
    i32(frame.sp + 0x584) = 0;
    i32(frame.sp + 0x598) = 0;
    i32(frame.sp + 0x5A4) = 0;
    i32(frame.sp + 0x5A8) = 0;
    i32(frame.sp + 0x5B0) = 0x13;
    i32(frame.sp + 0x5D0) = 0x14;
    f32(frame.sp + 0x5E0) = 10.0f;
    i32(frame.sp + 0x5BC) = 0x73;
    f32(frame.sp + 0x5DC) = 0.5f;
    i32(frame.sp + 0x5D4) = 0x437AF4;
    i32(frame.sp + 0x5B4) = 0;
    i32(frame.sp + 0x5B8) = 0x1D5;
    i32(frame.sp + 0x5D8) = 1;
    i32(frame.sp + 0x5CC) = 0x3ECB50;
    i32(frame.sp + 0x5EC) = 0;
    i32(frame.sp + 0x5C8) = 0;
    i32(frame.sp + 0x5C0) = 0;
    i32(frame.sp + 0x5C4) = 0;
    i32(frame.sp + 0x5E4) = 0;
    i32(frame.sp + 0x5E8) = 0;
    i32(frame.sp + 0x5F0) = 6;
    i32(frame.sp + 0x5F4) = 0;
    i32(frame.sp + 0x5F8) = 0x1A8;
    f32(frame.sp + 0x61C) = 100.0f;
    i32(frame.sp + 0x5FC) = 0x8C;
    i32(frame.sp + 0x618) = 5;
    i32(frame.sp + 0x60C) = 0x3ECD20 /* "%1.0f" */;
    i32(frame.sp + 0x614) = 0x437AF8;
    i32(frame.sp + 0x62C) = 0;
    i32(frame.sp + 0x608) = 0;
    i32(frame.sp + 0x600) = 0;
    i32(frame.sp + 0x604) = 0;
    i32(frame.sp + 0x610) = 0;
    i32(frame.sp + 0x620) = 0;
    i32(frame.sp + 0x624) = 0;
    i32(frame.sp + 0x628) = 0;
    i32(frame.sp + 0x630) = 0x13;
    i32(frame.sp + 0x63C) = 0x8C;
    i32(frame.sp + 0x638) = 0x196;
    i32(frame.sp + 0x650) = 5;
    i32(frame.sp + 0x634) = 0;
    f32(frame.sp + 0x660) = 3.0f;
    i32(frame.sp + 0x64C) = 0x3ECB50;
    i32(frame.sp + 0x654) = 0x437AF8;
    f32(frame.sp + 0x65C) = 1.0f;
    i32(frame.sp + 0x66C) = 0;
    i32(frame.sp + 0x648) = 0;
    i32(frame.sp + 0x640) = 0;
    i32(frame.sp + 0x644) = 0;
    i32(frame.sp + 0x658) = 0;
    i32(frame.sp + 0x664) = 0;
    i32(frame.sp + 0x668) = 0;
    i32(frame.sp + 0x670) = 0x13;
    i32(frame.sp + 0x67C) = 0x8C;
    i32(frame.sp + 0x678) = 0x1D5;
    i32(frame.sp + 0x674) = 0;
    i32(frame.sp + 0x688) = 0;
    i32(frame.sp + 0x690) = 5;
    i32(frame.sp + 0x698) = 1;
    f32(frame.sp + 0x6A0) = 3.0f;
    i32(frame.sp + 0x694) = 0x437AF8;
    i32(frame.sp + 0x680) = 0;
    i32(frame.sp + 0x68C) = 0x3ECB50;
    f32(frame.sp + 0x69C) = 1.0f;
    i32(frame.sp + 0x6AC) = 0;
    i32(frame.sp + 0x684) = 0;
    i32(frame.sp + 0x6A4) = 0;
    i32(frame.sp + 0x6A8) = 0;
    i32(frame.sp + 0x6B0) = 5;
    i32(frame.sp + 0x6B8) = 0x12C;
    i32(frame.sp + 0x6BC) = 0xAA;
    i32(frame.sp + 0x6CC) = 0x437A50;
    i32(frame.sp + 0x6D8) = 5;
    i32(frame.sp + 0x6B4) = 0;
    i32(frame.sp + 0x6C8) = 0;
    i32(frame.sp + 0x6C0) = 0;
    i32(frame.sp + 0x6EC) = 0;
    i32(frame.sp + 0x6C4) = 0;
    i32(frame.sp + 0x6D0) = 0;
    i32(frame.sp + 0x6D4) = 0;
    i32(frame.sp + 0x6DC) = 0;
    i32(frame.sp + 0x6E0) = 0;
    i32(frame.sp + 0x6E4) = 0;
    i32(frame.sp + 0x6E8) = 0;
    i32(frame.sp + 0x6F0) = 6;
    i32(frame.sp + 0x6FC) = 0xAA;
    i32(frame.sp + 0x6F8) = 0x17C;
    i32(frame.sp + 0x6F4) = 0;
    i32(frame.sp + 0x708) = 0;
    i32(frame.sp + 0x700) = 0;
    i32(frame.sp + 0x704) = 0;
    i32(frame.sp + 0x718) = 5;
    i32(frame.sp + 0x70C) = 0x3ECD20 /* "%1.0f" */;
    f32(frame.sp + 0x71C) = 1.0f;
    i32(frame.sp + 0x72C) = 0;
    i32(frame.sp + 0x714) = 0x3C3C50;
    i32(frame.sp + 0x710) = 0;
    i32(frame.sp + 0x720) = 0;
    i32(frame.sp + 0x724) = 0;
    i32(frame.sp + 0x728) = 0;
    i32(frame.sp + 0x730) = 0x1A;
    i32(frame.sp + 0x74C) = 0x3ECB50;
    i32(frame.sp + 0x754) = frame.sp + 0x150;
    i32(frame.sp + 0x738) = 0x10;
    i32(frame.sp + 0x73C) = 0x6E;
    i32(frame.sp + 0x740) = 0x104;
    i32(frame.sp + 0x744) = 0x52;
    i32(frame.sp + 0x76C) = 0;
    i32(frame.sp + 0x734) = 0;
    i32(frame.sp + 0x748) = 0;
    i32(frame.sp + 0x750) = 0;
    i32(frame.sp + 0x758) = 0;
    i32(frame.sp + 0x75C) = 0;
    i32(frame.sp + 0x760) = 0;
    i32(frame.sp + 0x764) = 0;
    i32(frame.sp + 0x768) = 0;
    uint64_t v283 = u64(0x3D7348);
    uint64_t v284 = u64(0x3D7350);
    u64(frame.sp + 0x770) = u64(0x3D7340);
    u64(frame.sp + 0x778) = v283;
    u64(frame.sp + 0x780) = v284;
    uint64_t v286 = u64(0x3D7360);
    uint64_t v287 = u64(0x3D7368);
    u64(frame.sp + 0x788) = u64(0x3D7358);
    u64(frame.sp + 0x790) = v286;
    u64(frame.sp + 0x798) = v287;
    uint64_t v289 = u64(0x3D7378);
    u64(frame.sp + 0x7A0) = u64(0x3D7370);
    u64(frame.sp + 0x7A8) = v289;
    call(f_003A5FD0, 0x10F4A0, frame.sp + 0x7D0, 0, 0x14);
    i32(frame.sp + 0x7D0) = 0x3ECB50;
    i32(frame.sp + 0x7DC) = frame.sp + 0x170;
    i32(frame.sp + 0x7D4) = 0x3ED130 /* "replback.stp" */;
    i32(frame.sp + 0x7D8) = -2;
    i32(frame.sp + 0x7E0) = 0x10BD00;
    u64(frame.sp + 0x7B0) = u64(frame.sp + 0x7D0);
    u64(frame.sp + 0x7B8) = u64(frame.sp + 0x7D8);
    i32(frame.sp + 0x7C0) = i32(frame.sp + 0x7E0);
    call(f_002393A8, 0x10F4F8);
    int32_t v311 = call(f_0026D148, 0x10F514, frame.sp + 0x7B0, 0x1F4, 0xC8, -999, 0x14, 2);
    call(f_002393B8, 0x10F51C);
    call(f_0010FCD8, 0x10F530, frame.sp + 0x150, 2);
    call(f_00110E48, 0x10F53C, frame.sp, 2);
    return ret(v311 != 0x42);
}
DECOMP_PORT(0010E9B0, 0)

static void decomp_0010F578(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v76;
    call(f_0023CF80, 0x10F5B4);
    if (i32(0x3C3CC4) == 0) {
        call(f_00134708, 0x10F5D4, 0x436E38, 0x3ECC50 /* "ReplayLoadErrorDialog:ErrTitle" */);
        i32(0x3C3CC4) = 1;
    }
    if (i32(0x3C3CC8) == 0) {
        call(f_00134708, 0x10F600, 0x436E48, 0x3ED140 /* "ReplayLoadErrorDialog:ErrorLoading_CorruptOrOldVersion" */);
        i32(0x3C3CC8) = 1;
    }
    if (i32(0x3C3CCC) == 0) {
        call(f_00134708, 0x10F62C, 0x436E58, 0x3ECC70 /* "ReplayLoadErrorDialog:BadReplayFile_CorruptOrObsolete" */);
        i32(0x3C3CCC) = 1;
    }
    if (i32(0x3C3CD0) == 0) {
        call(f_00134708, 0x10F658, 0x436E68, 0x3ECCA8 /* "ReplayLoadErrorDialog:CouldntLoadReplayFile" */);
        i32(0x3C3CD0) = 1;
    }
    i32(0x437AA0) = b;
    call(f_0020EB20, 0x10F670);
    if (call(f_0010B8A8, 0x10F67C, self, 0x436E78) != 0) {
        call(f_001BFBE0, 0x10F6AC);
        call(f_001D41B0, 0x10F6BC, i32(0x437AA0), 0, 0);
        if (c < 0) {
            int32_t v96 = call(f_00211230, 0x10F6E0, -1);
            call(f_0020F798, 0x10F6EC, v96);
        } else {
            call(f_0020F798, 0x10F6D0, c);
        }
        call(f_002110A8, 0x10F6F4);
        call(f_002393B8, 0x10F6FC);
        call(f_00335988, 0x10F704, 0x32);
        call(f_0012D670, 0x10F70C);
        if (call(f_001BFAA0, 0x10F714) != 0) {
            call(f_002110C8, 0x10F724);
            call(f_001BEBC0, 0x10F72C);
        }
        call(f_00337718, 0x10F734);
        i32(0x3C3CC0) = 0;
        call(f_0010F7E0, 0x10F744, d);
        call(f_00337718, 0x10F750);
        call(f_0012D730, 0x10F758);
        call(f_002393B8, 0x10F760);
        call(f_0010DF40, 0x10F768, 0x436E78);
        call(f_001BEAC8, 0x10F770);
        call(f_00211590, 0x10F778);
        v76 = call(f_0023CE80, 0x10F7B0);
    } else {
        call(f_00211590, 0x10F68C);
        v76 = call(f_00331E48, 0x10F698, 0x3ED178 /* "Can't load benchmark!" */);
    }
    return ret(v76);
}
DECOMP_PORT(0010F578, 0)

static void decomp_0010F7E0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v26;
    int32_t v36;
    int32_t v18 = call(f_00347828, 0x10F824, 0x3ED190 /* "show.stp" */);
    for (;;) {
        if (call(f_0033C4E8, 0x10F838) != 0) {
            v26 = call(f_0033C4F8, 0x10F848);
            if (v26 == 0x1B) break;
        }
        if (call(f_001BFAA0, 0x10F858) != 0) {
            call(f_002393B8, 0x10F878);
            v36 = i32(0x3C3CC0);
        } else {
            call(f_002393A8, 0x10F868);
            v36 = i32(0x3C3CC0);
        }
        i32(0x3C3CC0) = v36 + 1;
        call(f_0034D8A0, 0x10F898, 0, 0, i32(0x3DC978), i32(0x3DC97C));
        call(f_0034D988, 0x10F8A0, 3);
        call(f_0034D5C0, 0x10F8A8);
        call(f_0020EEC0, 0x10F8B0);
        call(f_0020F168, 0x10F8BC, kKeep, 0);
        if (self != 0) {
            call(f_0034E120, 0x10F8CC);
            call(f_0034E198, 0x10F8E4, 0, 0, 0x27F, 0x37, (int32_t)0xC4000000u);
            call(f_0034F670, 0x10F8EC);
        }
        call(f_0034FC78, 0x10F8F4);
        if (self != 0 && call(f_0033ED00, 0x10F904, frame.sp) != 0) {
            call(f_00348C40, 0x10F914, frame.sp);
            if (v18 != 0) {
                int32_t v92 = 0x280 - call(f_003486B8, 0x10F924, v18);
                call(f_00347948, 0x10F948, v18, (v92 + (int32_t)((uint32_t)v92 >> 0x1F)) >> 1, 0, 0, 0);
            }
            call(f_0033ECF0, 0x10F950);
        }
        call(f_0026A9D0, 0x10F958);
        call(f_0033EC78, 0x10F960);
        if (call(f_001BFAA0, 0x10F968) != 0) {
            call(f_002393B8, 0x10F978);
            v26 = call(f_00335988, 0x10F980, 0x2EE);
            break;
        }
    }
    return ret(v26);
}
DECOMP_PORT(0010F7E0, kDiffNoResult)

static void decomp_0010F9A8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x10F9BC, 0x437870);
    i32(0x437850) = 0x7F000000;
    i32(0x43785C) = 0x7B;
    i32(0x437858) = 0;
    i32(0x437868) = 0;
    i32(0x437860) = 0;
    i32(0x437864) = 0;
    return tail(frame, f_00210E50, 0x436E78, kKeep, 0x430000);
}
DECOMP_PORT(0010F9A8, 0)

static void decomp_0010FA00(void) {
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v19
    Num r3 = 0.0f;
    if (!(x0 == 0.0f)) {
        r3 = -1.0f;
        if (!(x0 < -1.0f)) {
            r3 = 1.0f;
            if (!(1.0f < x0)) {
                Num r9 = x0 * x0;
                if (0.0f < x0) return ret_f(r9 * (x0 * -2.0f) + x0 * (x0 * 3.0f));
                r3 = r9 * (x0 * -2.0f) - x0 * (x0 * 3.0f);
            }
        }
    }
    return ret_f(r3);
}
DECOMP_PORT(0010FA00, kDiffFloatRet | kDiffNoResult)

static void decomp_0010FAC0(void) {
    Frame frame(0x40);
    int32_t v16 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (!(f32(self) == 0.0f)) {
        v16 = call(f_00337718, 0x10FAF8) - b;
        f32(self) = max(0.0f, f32(self) - to_float(v16) * 0.001f);
    }
    return ret(v16);
}
DECOMP_PORT(0010FAC0, kDiffNoResult)

static void decomp_0010FB40(void) {
    Frame frame(0x40);
    int32_t v17 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (!(f32(self) == 1.0f)) {
        v17 = call(f_00337718, 0x10FB7C) - b;
        f32(self) = min(1.0f, f32(self) + to_float(v17) * 0.001f);
    }
    return ret(v17);
}
DECOMP_PORT(0010FB40, kDiffNoResult)

static void decomp_0010FBC8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0010F578, 0x10FBE0, self, 5, -1, 0));
}
DECOMP_PORT(0010FBC8, 0)

static void decomp_0010FBF0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00111238, kKeep, b, i32(self), i32(self + 4), i32(self + 8), i32(self + 0xC));
}
DECOMP_PORT(0010FBF0, 0)

static void decomp_0010FC08(void) {
    const int32_t b = arg(1);
    int32_t v4 = ((b << 0x18) + (int32_t)0xE0000000u) >> 0x18;
    if ((uint32_t)v4 < (uint32_t)0x16) {
        if (v4 == 0) {
            Num r27 = f32(0x437AF4) * 0.5f;
            f32(0x437AF4) = r27;
            if (r27 < 0.5f) f32(0x437AF4) = 4.0f;
        } else if (v4 == 0x11) {
            i32(0x437AFC) = 1;
        } else if (v4 == 0x12) {
            i32(0x437AFC) = 2;
        } else if (v4 == 0x13) {
            i32(0x437AFC) = 3;
        } else if (v4 == 0x14) {
            i32(0x437AFC) = 4;
        } else if (v4 == 0x15) i32(0x437AFC) = 5;
    }
    return ret(0);
}
DECOMP_PORT(0010FC08, 0)

static void decomp_0010FCC8(void) {
    return ret(1);
}
DECOMP_PORT(0010FCC8, 0)

static void decomp_0010FCD0(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(0010FCD0, 0)

static void decomp_0010FCD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x14) = 0x3ED1A0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(0010FCD8, 0)

static void decomp_0010FCF0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v3 = self & 0xFFFF;
    if (v3 == 0x20) {
        if (call(f_001BFAA0, 0x10FD90) == 0) {
            call(f_001BEB70, 0x10FDC8);
            v12 = 1;
        } else {
            v12 = 1;
            if (call(f_001BFA40, 0x10FDA0) == 0) {
                call(f_002110C8, 0x10FDB0);
                call(f_001BEBC0, 0x10FDB8);
                v12 = 1;
            }
        }
    } else {
        if (v3 >= 0x21) {
            if (v3 == 0x121) {
                call(f_0020F768, 0x10FDD8, -1);
                v12 = 1;
            } else {
                if (v3 >= 0x122) {
                    v12 = 1;
                    if (v3 != 0x122) return ret(v12);
                    call(f_0020F780, 0x10FDE8, -1);
                } else {
                    v12 = 1;
                    if (v3 != 0x6F) return ret(v12);
                    int32_t v22 = i32(0x437AA0);
                    i32(0x437AA0) = v22 + 1;
                    if (v22 + 1 >= 0xA) i32(0x437AA0) = 0;
                }
                v12 = 1;
            }
        } else {
            if (v3 != 0xD) {
                v12 = 1;
                if (v3 != 0x1B) return ret(v12);
            }
            v12 = 0;
        }
    }
    return ret(v12);
}
DECOMP_PORT(0010FCF0, 0)

static void decomp_0010FDF8(void) {
    Frame frame(0x10);
    call(f_0020F780, 0x10FE08, -1);
    return ret(0);
}
DECOMP_PORT(0010FDF8, 0)

static void decomp_0010FE18(void) {
    Frame frame(0x10);
    call(f_0020F768, 0x10FE28, -1);
    return ret(0);
}
DECOMP_PORT(0010FE18, 0)

static void decomp_0010FE38(void) {
    Frame frame(0x10);
    int32_t v4 = call(f_00211230, 0x10FE48, -1);
    call(f_0020F798, 0x10FE54, v4);
    return ret(0);
}
DECOMP_PORT(0010FE38, 0)

static void decomp_0010FE68(void) {
    int32_t v1 = i32(0x437AA0);
    i32(0x437AA0) = v1 - 1;
    if (v1 - 1 < 0) i32(0x437AA0) = 9;
    return ret(0);
}
DECOMP_PORT(0010FE68, 0)

static void decomp_0010FE90(void) {
    int32_t v1 = i32(0x437AA0);
    i32(0x437AA0) = v1 + 1;
    if (v1 + 1 >= 0xA) i32(0x437AA0) = 0;
    return ret(0);
}
DECOMP_PORT(0010FE90, 0)

static void decomp_0010FEB8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v22;
    call(f_00110DA0, 0x10FED0, self);
    call(f_0020EEC0, 0x10FED8);
    int32_t v14 = call(f_00211420, 0x10FEE0);
    int32_t v18 = 7;
    for (;;) {
        v22 = v18 * 0x104;
        if (i8(v14 + v22 + 0x1144) != 0) {
            call(f_003A778C, 0x10FF1C, self + 0x44, v14 + v22 + 0x1144);
            break;
        }
        --v18;
        if (v18 < 0) break;
    }
    call(f_001D41B0, 0x10FF2C, i32(0x437AA0), 0, 0);
    call(f_0020F168, 0x10FF38, kKeep, 0);
    if (i32(self + 0x18) == 0) call(f_001BEBC0, 0x10FF4C);
    i32(self + 0x18) = 1;
    return ret(1);
}
DECOMP_PORT(0010FEB8, 0)

static void decomp_0010FF68(void) {
    Frame frame(0x10);
    call(f_001BEB70, 0x10FF78);
    return ret(0);
}
DECOMP_PORT(0010FF68, 0)

static void decomp_0010FF88(void) {
    Frame frame(0x10);
    call(f_002110A8, 0x10FF98);
    call(f_001BEC18, 0x10FFA0);
    call(f_001BEB70, 0x10FFA8);
    return ret(0);
}
DECOMP_PORT(0010FF88, 0)

static void decomp_0010FFB8(void) {
    i32(0x3C3C60) = 1;
    return ret(0);
}
DECOMP_PORT(0010FFB8, 0)

static void decomp_0010FFD0(void) {
    i32(0x3C3C60) = -1;
    return ret(0);
}
DECOMP_PORT(0010FFD0, 0)

static void decomp_0010FFE8(void) {
    Frame frame(0x10);
    call(f_002110A8, 0x10FFF8);
    call(f_001BEAF8, 0x110000);
    call(f_001BEB70, 0x110008);
    return ret(0);
}
DECOMP_PORT(0010FFE8, 0)

static void decomp_00110018(void) {
    Frame frame(0x10);
    if (call(f_001BFAA0, 0x110028) == 0) {
        call(f_001BEB70, 0x110060);
    } else if (call(f_001BFA40, 0x110038) == 0) {
        call(f_002110C8, 0x110048);
        call(f_001BEBC0, 0x110050);
    }
    return ret(0);
}
DECOMP_PORT(00110018, 0)

static void decomp_00110070(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    if (call(f_001BFAA0, 0x110084) != 0 && call(f_001BFA40, 0x110094) == 0) {
        call(f_002110C8, 0x1100A4);
        call(f_001BEBC0, 0x1100AC);
    }
    if (self >= 0) call(f_00271500, 0x1100BC, 0);
    return ret(0);
}
DECOMP_PORT(00110070, 0)

static void decomp_001100D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16 = 0;
    if (call(f_002115C0, 0x1100F4, b, self, c) != 0) {
        call(f_00112A70, 0x110104, b);
        call(f_00112260, 0x11010C, b);
        call(f_0020E7A0, 0x110114, b);
        v16 = 1;
        if (call(f_001BEDC8, 0x11011C, self) == 0) {
            call(f_00331E48, 0x110130, 0x3ECF08 /* "Couldn't load replay" */);
            call(f_00112B48, 0x110138, b);
            call(f_00112A08, 0x110140, b);
            call(f_00211740, 0x110148);
            v16 = 0;
        }
    }
    return ret(v16);
}
DECOMP_PORT(001100D0, 0)

static void decomp_00110160(void) {
    return ret(1);
}
DECOMP_PORT(00110160, 0)

static void decomp_00110168(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    call(f_0034F9D8, 0x110180, frame.sp);
    if (i32(self + 0x18) == 0) {
        call(f_0034D8A0, 0x1101A4, 0, 0, i32(0x3DC978), i32(0x3DC97C));
        call(f_0034D988, 0x1101AC, 3);
        call(f_0020EEC0, 0x1101B4);
        call(f_001D41B0, 0x1101C8, i32(0x437AA0), 0, 0);
        call(f_0020F168, 0x1101D4, kKeep, 0);
    }
    call(f_0034D7D0, 0x1101DC, frame.sp);
    return ret(call(f_0034E530, 0x110200, Num(1.0f), Num(1000.0f), Num(1.4398968f)));
}
DECOMP_PORT(00110168, 0)

static void decomp_00110210(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00110210, 0)

static void decomp_00110218(void) {
    i32(i32(0x3C3CD4) + 0x18) = 0;
    return ret(0x3C0000);
}
DECOMP_PORT(00110218, kDiffNoResult)

static void decomp_00110228(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3C3CD4) = 0;
    i32(self + 0x14) = 0x3ED200;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(00110228, 0)

static void decomp_00110240(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v8 = call(f_002112E8, 0x11025C, -1);
    int32_t v12 = call(f_00213238, 0x110264, v8);
    int32_t v15 = i32(v12 + 8);
    Num r17 = f32(self + 0x3C);
    int32_t v20 = i32(v15 + 0x2C);
    u64(frame.sp) = u64(v15 + 0x24);
    i32(frame.sp + 8) = v20;
    int32_t v21 = i32(self + 8);
    Num r23 = f32(self + 0x48);
    Num r25 = f32(frame.sp) + r17;
    Num r26 = f32(self + 0x18);
    f32(frame.sp + 0x10) = r25;
    int32_t v32 = i32(self + 0xC);
    Num r33 = f32(frame.sp + 4) + f32(self + 0x40);
    int32_t v34 = i32(self + 4);
    int32_t v35 = i32(self);
    f32(frame.sp + 0x14) = r33;
    Num r42 = f32(frame.sp + 8) + f32(self + 0x44);
    f32(frame.sp + 0x18) = r42;
    Num r55 = f32(self + 0x1C);
    Num r56 = (r25 * r26 + r33 * f32(self + 0x24) + r42 * f32(self + 0x30)) * r23;
    Num r57 = f32(self + 0x28);
    Num r58 = -((r25 * f32(self + 0x20) + r33 * f32(self + 0x2C) + r42 * f32(self + 0x38)) * r23);
    Num r59 = f32(self + 0x34);
    f32(frame.sp + 0x10) = r56;
    f32(frame.sp + 0x18) = r58;
    int32_t v70 = to_int(r56) + ((v21 + (int32_t)((uint32_t)v21 >> 0x1F)) >> 1) + v35;
    int32_t v71 = to_int(r58) + ((v32 + (int32_t)((uint32_t)v32 >> 0x1F)) >> 1) + v34;
    f32(frame.sp + 0x14) = (r25 * r55 + r33 * r57 + r42 * r59) * r23;
    call(f_0034D8A0, 0x110374, v35, v34, v21, v32);
    call(f_0034E120, 0x11037C);
    call(f_0034E198, 0x110398, v70 - 5, v71 - 5, v70 + 5, v71 + 5, (int32_t)0xA00000FFu);
    return ret(call(f_0034F670, 0x1103A0));
}
DECOMP_PORT(00110240, 0)

static void decomp_001103B8(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    call(f_00348C40, 0x1103CC, b);
    int32_t v12 = call(f_001326F8, 0x1103DC, 0x3ECC00 /* "map.img" */);
    if (v12 == 0) return ret(v12);
    int32_t v17 = call(f_00349078, 0x1103EC, 0x3ECC00 /* "map.img" */);
    return tail(frame, f_00349288, v17);
}
DECOMP_PORT(001103B8, 0)

static void decomp_00110410(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    call(f_0028D6E8, 0x110454, self);
    f32(self + 0x18) = 1.0f;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    f32(self + 0x28) = 1.0f;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x34) = 0;
    f32(self + 0x38) = 1.0f;
    i32(self + 0x3C) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x44) = 0;
    f32(self + 0x48) = 1.0f;
    int32_t v24 = call(f_001326F8, 0x110498, 0x3ECBC8 /* "track.val" */);
    if (v24 != 0) {
        int32_t v29 = call(f_00134DD0, 0x1104A8, 0x3ECBC8 /* "track.val" */);
        if (call_at(i32(i32(v29) + 0x10), 0x1104C8, v29, 0x3ECBD8 /* "Map" */) != 0) {
            int32_t v57 = call_at(i32(i32(v29) + 8), 0x1104FC, v29, 0x3ECBD8 /* "Map" */);
            Num r78 = call_f_at(i32(i32(v57) + 0x24), 0x110518, v57, 0x3ECBE8 /* "yaw" */) * 0.017453294f;
            int32_t v80 = i32(self + 8);
            Num r83 = call_f_at(i32(i32(v57) + 0x24), 0x110544, v57, 0x3ECBF0 /* "scale" */);
            int32_t v89 = i32(i32(v57) + 0x34);
            f32(self + 0x48) = to_float(v80) / r83;
            call_at(v89, 0x110574, frame.sp + 0x10, v57, 0x3ECBF8 /* "origin" */);
            u64(frame.sp) = u64(frame.sp + 0x10);
            i32(frame.sp + 8) = i32(frame.sp + 0x18);
            Num r102 = f32(frame.sp + 4);
            f32(self + 0x3C) = f32(self + 0x3C) - f32(frame.sp);
            f32(self + 0x40) = f32(self + 0x40) - r102;
            f32(self + 0x44) = f32(self + 0x44) - f32(frame.sp + 8);
            Num r111 = call_f(f_0039BB28, 0x1105C4, r78);
            Num r116 = call_f(f_0039BD68, 0x1105D0, r78);
            f32(self + 0x18) = r111;
            f32(self + 0x38) = r111;
            f32(self + 0x28) = 1.0f;
            i32(self + 0x1C) = 0;
            i32(self + 0x24) = 0;
            i32(self + 0x2C) = 0;
            i32(self + 0x34) = 0;
            f32(self + 0x20) = -r116;
            f32(self + 0x30) = r116;
            v24 = call(f_00134D60, 0x110600, v29);
        } else {
            call(f_00331E48, 0x1104DC, 0x3ECBE0 /* "no map" */);
            v24 = call(f_00134D60, 0x1104E4, v29);
        }
    }
    return ret(v24);
}
DECOMP_PORT(00110410, 0)

static void decomp_00110630(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    f32(self + 0x18) = 1.0f;
    f32(self + 0x38) = 1.0f;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    f32(self + 0x28) = 1.0f;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    call(f_0028D640, 0x11069C, self, 0, 0x436E84, 0x20);
    return ret(call_at(i32(i32(self + 0x14) + 0x18), 0x1106B4, self, 0, 0x436E84));
}
DECOMP_PORT(00110630, 0)

static void decomp_001106C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(001106C8, 0)

static void decomp_001106D0(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    call(f_0034D8A0, 0x110718, i32(self), i32(self + 4), i32(self + 8), i32(self + 0xC));
    call(f_0034D988, 0x110720, 3);
    call(f_0034E530, 0x110748, Num(0.02f), Num(2.0f), Num(1.4398968f));
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x20) = 1.0f;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x28) = 0;
    call(f_0034D7D0, 0x110784, frame.sp);
    f32(frame.sp + 0x30) = 1.0f;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x3C) = 0;
    f32(frame.sp + 0x40) = 1.0f;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x48) = 0;
    i32(frame.sp + 0x4C) = 0;
    f32(frame.sp + 0x50) = 1.0f;
    f32(frame.sp + 0x5C) = 0.12f;
    i32(frame.sp + 0x54) = 0;
    i32(frame.sp + 0x58) = 0;
    Num r52 = f32(frame.sp + 0x54);
    Num r53 = f32(i32(self + 0x18));
    f32(frame.sp + 0x60) = r52;
    f32(frame.sp + 0x64) = r52;
    Num r65 = max(r52, min(r53 / 10000.0f, 1.0f)) * -4.886923f + 4.014258f;
    f32(frame.sp + 0x68) = r65;
    Num r68 = call_f(f_0039BB28, 0x110824, r52);
    Num r73 = call_f(f_0039BD68, 0x110830, r52);
    f32(frame.sp + 0x70) = r68;
    f32(frame.sp + 0x74) = r52;
    f32(frame.sp + 0x7C) = r52;
    f32(frame.sp + 0x78) = -r73;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x90) = r68;
    f32(frame.sp + 0x84) = r52;
    f32(frame.sp + 0x8C) = r52;
    f32(frame.sp + 0x88) = r73;
    Num r78 = call_f(f_0039BB28, 0x110860, r52);
    Num r83 = call_f(f_0039BD68, 0x11086C, r52);
    f32(frame.sp + 0xC0) = r78;
    f32(frame.sp + 0xA0) = 1.0f;
    f32(frame.sp + 0xA4) = r52;
    f32(frame.sp + 0xA8) = r52;
    f32(frame.sp + 0xAC) = r52;
    f32(frame.sp + 0xB0) = r78;
    f32(frame.sp + 0xB8) = r52;
    f32(frame.sp + 0xBC) = -r83;
    f32(frame.sp + 0xB4) = r83;
    Num r86 = f32(frame.sp + 0x70);
    Num r87 = f32(frame.sp + 0xA8);
    Num r88 = f32(frame.sp + 0xB0);
    Num r89 = f32(frame.sp + 0xB4);
    Num r90 = f32(frame.sp + 0xA4);
    Num r91 = f32(frame.sp + 0xAC);
    Num r92 = f32(frame.sp + 0x7C);
    Num r93 = f32(frame.sp + 0x88);
    Num r94 = f32(frame.sp + 0xB8);
    Num r98 = f32(frame.sp + 0xBC);
    Num r102 = f32(frame.sp + 0xC0);
    Num r106 = f32(frame.sp + 0x80);
    Num r107 = f32(frame.sp + 0x8C);
    Num r108 = f32(frame.sp + 0x74);
    Num r109 = f32(frame.sp + 0x78);
    Num r113 = f32(frame.sp + 0x84);
    Num r117 = f32(frame.sp + 0x90);
    f32(frame.sp + 0x70) = r86 * 1.0f + r92 * r90 + r93 * r87;
    f32(frame.sp + 0x7C) = r86 * r91 + r92 * r88 + r93 * r89;
    f32(frame.sp + 0x88) = r86 * r94 + r92 * r98 + r93 * r102;
    f32(frame.sp + 0x74) = r108 * 1.0f + r106 * r90 + r107 * r87;
    f32(frame.sp + 0x80) = r108 * r91 + r106 * r88 + r107 * r89;
    f32(frame.sp + 0x8C) = r108 * r94 + r106 * r98 + r107 * r102;
    f32(frame.sp + 0x78) = r109 * 1.0f + r113 * r90 + r117 * r87;
    f32(frame.sp + 0x84) = r109 * r91 + r113 * r88 + r117 * r89;
    f32(frame.sp + 0x90) = r109 * r94 + r113 * r98 + r117 * r102;
    Num r132 = call_f(f_0039BB28, 0x110970, r65);
    Num r137 = call_f(f_0039BD68, 0x11097C, r65);
    f32(frame.sp + 0xA0) = r132;
    f32(frame.sp + 0xB0) = r132;
    f32(frame.sp + 0xBC) = r52;
    f32(frame.sp + 0xA8) = r52;
    f32(frame.sp + 0xB4) = r52;
    f32(frame.sp + 0xB8) = r52;
    f32(frame.sp + 0xA4) = r137;
    f32(frame.sp + 0xAC) = -r137;
    f32(frame.sp + 0xC0) = 1.0f;
    Num r140 = f32(frame.sp + 0xA4);
    Num r141 = f32(frame.sp + 0xA8);
    Num r142 = f32(frame.sp + 0xB0);
    Num r143 = f32(frame.sp + 0xB4);
    Num r144 = f32(frame.sp + 0xAC);
    Num r145 = f32(frame.sp + 0x70);
    Num r146 = f32(frame.sp + 0xA0);
    Num r147 = f32(frame.sp + 0x7C);
    Num r148 = f32(frame.sp + 0x88);
    Num r149 = f32(frame.sp + 0xBC);
    Num r152 = r145 * r144 + r147 * r142 + r148 * r143;
    Num r153 = f32(frame.sp + 0xB8);
    Num r159 = r145 * r153 + r147 * r149 + r148 * 1.0f;
    Num r160 = f32(frame.sp + 0x80);
    Num r161 = f32(frame.sp + 0x8C);
    Num r162 = f32(frame.sp + 0x74);
    Num r165 = r162 * r153 + r160 * r149 + r161 * 1.0f;
    Num r168 = r162 * r146 + r160 * r140 + r161 * r141;
    Num r169 = f32(frame.sp + 0x78);
    Num r172 = r162 * r144 + r160 * r142 + r161 * r143;
    Num r173 = f32(frame.sp + 0x84);
    Num r174 = f32(frame.sp + 0x90);
    Num r177 = r169 * r146 + r173 * r140 + r174 * r141;
    f32(frame.sp + 0x70) = r145 * r146 + r147 * r140 + r148 * r141;
    Num r180 = r169 * r144 + r173 * r142 + r174 * r143;
    f32(frame.sp + 0x88) = r159;
    f32(frame.sp + 0x7C) = r152;
    Num r183 = r169 * r153 + r173 * r149 + r174 * 1.0f;
    f32(frame.sp + 0x74) = r168;
    f32(frame.sp + 0x80) = r172;
    f32(frame.sp + 0x8C) = r165;
    f32(frame.sp + 0x78) = r177;
    f32(frame.sp + 0x84) = r180;
    f32(frame.sp + 0x90) = r183;
    int32_t v184 = i32(self + 0x1C);
    Num r185 = f32(frame.sp + 0x30);
    Num r186 = f32(frame.sp + 0x70);
    Num r187 = f32(frame.sp + 0x3C);
    Num r188 = f32(frame.sp + 0x48);
    Num r195 = f32(frame.sp + 0x34);
    Num r199 = f32(frame.sp + 0x40);
    Num r200 = f32(frame.sp + 0x4C);
    Num r201 = f32(frame.sp + 0x38);
    Num r205 = f32(frame.sp + 0x44);
    Num r209 = f32(frame.sp + 0x50);
    f32(frame.sp + 0x30) = r185 * r186 + r187 * r168 + r188 * r177;
    f32(frame.sp + 0x3C) = r185 * r152 + r187 * r172 + r188 * r180;
    f32(frame.sp + 0x48) = r185 * r159 + r187 * r165 + r188 * r183;
    f32(frame.sp + 0x34) = r195 * r186 + r199 * r168 + r200 * r177;
    f32(frame.sp + 0x40) = r195 * r152 + r199 * r172 + r200 * r180;
    f32(frame.sp + 0x4C) = r195 * r159 + r199 * r165 + r200 * r183;
    f32(frame.sp + 0x38) = r201 * r186 + r205 * r168 + r209 * r177;
    f32(frame.sp + 0x44) = r201 * r152 + r205 * r172 + r209 * r180;
    f32(frame.sp + 0x50) = r201 * r159 + r205 * r165 + r209 * r183;
    return ret(call(f_0034BF78, 0x110B3C, v184, frame.sp + 0x30));
}
DECOMP_PORT(001106D0, 0)

static void decomp_00110B68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00110B68, 0)

static void decomp_00110B70(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x14) = 0x3ED2C0;
    call(f_0034B968, 0x110B9C, i32(self + 0x1C));
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(00110B70, 0)

static void decomp_00110BB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x110BD0, b);
    int32_t v13 = i32(i32(self + 0x18));
    uint64_t v16 = u64(0x3ECB90);
    uint64_t v17 = u64(0x3ECB98);
    u64(frame.sp) = u64(0x3ECB88);
    u64(frame.sp + 8) = v16;
    u64(frame.sp + 0x10) = v17;
    uint64_t v19 = u64(0x3ECBA8);
    uint64_t v20 = u64(0x3ECBB0);
    u64(frame.sp + 0x18) = u64(0x3ECBA0);
    u64(frame.sp + 0x20) = v19;
    u64(frame.sp + 0x28) = v20;
    int32_t v22 = (uint32_t)(v13 + 1) < (uint32_t)6;
    if (v22 != 0) {
        call(f_0034A098, 0x110C58, i32(self + 0x1C));
        v22 = call(f_0034A080, 0x110C60, i32(self + 0x1C));
    }
    return ret(v22);
}
DECOMP_PORT(00110BB8, 0)

static void decomp_00110C70(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00110C70, 0)

static void decomp_00110C78(void) {
    const int32_t self = arg(0);
    return tail(f_0028D640, self, 0, i32(self + 0x18), 4);
}
DECOMP_PORT(00110C78, 0)

static void decomp_00110C88(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x14) = 0x3ED320;
    call(f_00349288, 0x110CB4, i32(self + 0x1C));
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(00110C88, 0)

static void decomp_00110CD0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x110CE8, b);
    int32_t v25 = to_int(to_float(i32(self + 8)) * max(0.0f, min(f32(i32(self + 0x18)), 1.0f)) + 0.5f);
    if (v25 <= 0) return ret(v25);
    int32_t v27 = i32(self);
    int32_t v28 = i32(self + 4);
    return tail(frame, f_0033FED0, v27, v28, v27 + v25, v28 + i32(self + 0xC), u64(self + 0x20));
}
DECOMP_PORT(00110CD0, 0)

static void decomp_00110D68(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00110D68, 0)

static void decomp_00110D70(void) {
    const int32_t self = arg(0);
    return tail(f_0028D640, self, 0, i32(self + 0x18), 4);
}
DECOMP_PORT(00110D70, 0)

static void decomp_00110D80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(00110D80, 0)

static void decomp_00110D88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00110D88, 0)

static void decomp_00110D90(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00110D90, 0)

static void decomp_00110D98(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00110D98, 0)

static void decomp_00110DA0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call(f_0034D8A0, 0x110DBC, i32(self), i32(self + 4), i32(self + 8), i32(self + 0xC));
    return tail(frame, f_0034D988, 3);
}
DECOMP_PORT(00110DA0, kDiffNoResult)

static void decomp_00110DD0(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    return ret(call(f_00115AA8, 0x110DE8, b & 0xFFFF, 0x437AA0));
}
DECOMP_PORT(00110DD0, 0)

static void decomp_00110DF8(void) {
    return ret(1);
}
DECOMP_PORT(00110DF8, 0)

static void decomp_00110E00(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00110E00, 0)

static void decomp_00110E08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x18) = 0;
    i8(self + 0x44) = 0;
    call(f_00110DA0, 0x110E24, self);
    return tail(frame, f_0028D640, self, 0, self + 0x44, 0x100);
}
DECOMP_PORT(00110E08, 0)

static void decomp_00110E48(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00110E88, 0x110E6C, self + 0x1C, 2);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(00110E48, 0)

static void decomp_00110E88(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x14) = 0x3ED440;
    call(f_00347930, 0x110EB4, i32(self + 0x18));
    call(f_00347930, 0x110EBC, i32(self + 0x1C));
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(00110E88, 0)

static void decomp_00110ED8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x110EFC, b);
    Num r28 = call_f(f_0039C750, 0x110F20, Num(f32(kRaceClock) * 0.2f), Num(1.0f)) * 6.2831855f;
    Num r32 = call_f(f_0039BB28, 0x110F3C, r28);
    Num r37 = call_f(f_0039BD68, 0x110F48, r28);
    Num r48 = to_float(i32(self + 8)) * 0.3f;
    call(f_00347948, 0x110F7C, i32(self + 0x1C), i32(self), i32(self + 4), 0, 0);
    int32_t v53 = i32(self + 8);
    int32_t v55 = i32(self + 0xC);
    return tail(frame, f_00347948, i32(self + 0x18), i32(self) + ((v53 + (int32_t)((uint32_t)v53 >> 0x1F)) >> 1) + to_int(r32 * r48), i32(self + 4) + ((v55 + (int32_t)((uint32_t)v55 >> 0x1F)) >> 1) + to_int(r37 * r48), 0, 0);
}
DECOMP_PORT(00110ED8, 0)

static void decomp_00110FF8(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00110FF8, 0)
