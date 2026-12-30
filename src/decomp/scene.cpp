// The scene of a race: views of the players, options, and what the ground is made of.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/view.h"

extern "C" {
void f_00101468(void), f_001120D8(void), f_00115B10(void), f_001185D8(void), f_00119290(void), f_0012E870(void), f_00137750(void);
void f_001766E8(void), f_001766F8(void), f_00176710(void), f_00179B30(void), f_0020E7C0(void), f_0020FA08(void), f_0020FA98(void);
void f_0020FD48(void), f_00210E50(void), f_00210E90(void), f_002111D0(void), f_00211378(void), f_00211768(void), f_002117F8(void);
void f_00212788(void), f_00212B58(void), f_00212C68(void), f_00212C88(void), f_00212D98(void), f_00212E50(void), f_00212E60(void);
void f_00212F18(void), f_00213750(void), f_00214AE0(void), f_00214B30(void), f_00214C98(void), f_00214D20(void), f_00215790(void);
void f_00217220(void), f_00217240(void), f_002173B0(void), f_0021C290(void), f_00220EC0(void), f_002277A8(void), f_002277C0(void);
void f_00227830(void), f_00227878(void), f_00227950(void), f_00227A18(void), f_0022DBF0(void), f_00230D88(void), f_002DD780(void);
void f_002DD868(void), f_002DD8A0(void), f_002E2E80(void), f_002E7208(void), f_002E89B8(void), f_0030AA68(void), f_0032EF80(void);
void f_0032F118(void), f_00330268(void), f_00330390(void), f_00330790(void), f_00331DF0(void), f_00331E48(void), f_00337718(void);
void f_0033ECB8(void), f_0034B818(void), f_0034D7D0(void), f_0034D8A0(void), f_0034D988(void), f_0034DB70(void), f_0034DFE0(void);
void f_0034E0F0(void), f_0034E530(void), f_0034E820(void), f_0034E848(void), f_0034F710(void), f_0034F760(void), f_0034F888(void);
void f_0034F8D0(void), f_0034FB58(void), f_0039BB28(void), f_0039BD68(void), f_003A2900(void), f_003A2BA8(void), f_003A2E78(void);
void f_003A3BC8(void), f_003A5FD0(void), f_003A7068(void);
}

using namespace decomp_lang;

static void decomp_002100C0(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t v25;
    int32_t v251;
    if (i32(self + 8) == 0) {
        v25 = i32(self);
    } else {
        call(f_00101468, 0x210120);
        v25 = i32(self);
    }
    if (v25 != 4) {
        i32(frame.sp) = 0x57484C50;
        i32(frame.sp + 4) = 0x28;
        f32(frame.sp + 8) = 60.0f;
        f32(frame.sp + 0xC) = 90.0f;
        int32_t v53 = 3;
        f32(frame.sp + 0x10) = 15.0f;
        f32(frame.sp + 0x14) = 15.0f;
        f32(frame.sp + 0x18) = 18.0f;
        f32(frame.sp + 0x1C) = 500.0f;
        f32(frame.sp + 0x20) = 0.6f;
        f32(frame.sp + 0x24) = 0.8f;
        int32_t v54 = call(f_0012E870, 0x2101C4, 0x84, 0x4062B8 /* "wheel" */);
        int32_t v59 = call(f_00220EC0, 0x2101D0, v54, frame.sp);
        int32_t v62 = i32(0x495CAC);
        int32_t v64 = i32(0x495CB0);
        int32_t v66 = i32(0x495CB8);
        i32(v62 * 4 + i32(0x495CB4)) = v59;
        i32(0x495CAC) = v62 + 1;
        i32(v64 * 4 + v66) = v59;
        i32(0x495CB0) = v64 + 1;
        for (;;) {
            i32(frame.sp) = 0x57484C50;
            i32(frame.sp + 4) = 0x28;
            f32(frame.sp + 8) = 60.0f;
            v53 -= 2;
            f32(frame.sp + 0xC) = 90.0f;
            f32(frame.sp + 0x10) = 15.0f;
            f32(frame.sp + 0x14) = 15.0f;
            f32(frame.sp + 0x18) = 18.0f;
            f32(frame.sp + 0x1C) = 500.0f;
            f32(frame.sp + 0x20) = 0.6f;
            f32(frame.sp + 0x24) = 0.8f;
            int32_t v74 = call(f_0012E870, 0x210240, 0x84, 0x4062B8 /* "wheel" */);
            int32_t v79 = call(f_00220EC0, 0x21024C, v74, frame.sp);
            int32_t v82 = i32(0x495CAC);
            int32_t v85 = i32(0x495CB0);
            int32_t v87 = i32(0x495CB8);
            i32(v82 * 4 + i32(0x495CB4)) = v79;
            i32(0x495CAC) = v82 + 1;
            i32(v85 * 4 + v87) = v79;
            i32(0x495CB0) = v85 + 1;
            i32(frame.sp) = 0x57484C50;
            i32(frame.sp + 4) = 0x28;
            f32(frame.sp + 8) = 60.0f;
            f32(frame.sp + 0xC) = 90.0f;
            f32(frame.sp + 0x10) = 15.0f;
            f32(frame.sp + 0x14) = 15.0f;
            f32(frame.sp + 0x18) = 18.0f;
            f32(frame.sp + 0x1C) = 500.0f;
            f32(frame.sp + 0x20) = 0.6f;
            f32(frame.sp + 0x24) = 0.8f;
            int32_t v94 = call(f_0012E870, 0x2102B8, 0x84, 0x4062B8 /* "wheel" */);
            int32_t v99 = call(f_00220EC0, 0x2102C4, v94, frame.sp);
            int32_t v102 = i32(0x495CAC);
            int32_t v104 = i32(0x495CB0);
            int32_t v106 = i32(0x495CB8);
            i32(v102 * 4 + i32(0x495CB4)) = v99;
            i32(0x495CAC) = v102 + 1;
            i32(v104 * 4 + v106) = v99;
            i32(0x495CB0) = v104 + 1;
            if (v53 < 0) break;
        }
    }
    int32_t v113 = i32(setup_fix(self + 0x9A4));
    if (v113 == 0x402112) {
        call(f_0020FA08, 0x21032C);
        v113 = i32(setup_fix(self + 0x9A4));
    }
    if ((v113 & 0x20000) != 0) {
        call(f_0020FA98, 0x210348);
        v113 = i32(setup_fix(self + 0x9A4));
    }
    int32_t v127 = self;
    if (v113 == 0x18000215) {
        i32(frame.sp) = 0x53434352;
        i32(frame.sp + 4) = 0x28;
        f32(frame.sp + 0x14) = 6000.0f;
        f32(frame.sp + 0x18) = 48.0f;
        f32(frame.sp + 0x1C) = 1500.0f;
        f32(frame.sp + 0x20) = 0.9f;
        f32(frame.sp + 0x24) = 0.2f;
        f32(frame.sp + 8) = 1500.0f;
        f32(frame.sp + 0xC) = 6000.0f;
        f32(frame.sp + 0x10) = 6000.0f;
        int32_t v148 = call(f_0012E870, 0x2103D8, 0x48, 0x4062C0 /* "soccer_ball" */);
        int32_t v157 = call(f_00213750, 0x2103F4, v148, frame.sp, 0x4062D0 /* "socball.mod" */, 0x4062E0 /* "socshad.mod" */);
        int32_t v162 = i32(0x495CAC);
        int32_t v163 = i32(0x495CB0);
        int32_t v166 = i32(0x495CB8);
        i32(v162 * 4 + i32(0x495CB4)) = v157;
        i32(0x495CAC) = v162 + 1;
        i32(v163 * 4 + v166) = v157;
        i32(0x495CB0) = v163 + 1;
        v127 = self;
    }
    call(f_0020FD48, 0x210448, v127);
    int32_t v182 = 0xB;
    for (;;) {
        v182 -= 3;
        call(f_003A5FD0, 0x210474, frame.sp, 0, 8);
        i32(frame.sp) = 0x50616E6C;
        i32(frame.sp + 4) = 8;
        int32_t v192 = call(f_0012E870, 0x21048C, 0x78, 0x406330 /* "wchunk" */);
        int32_t v197 = call(f_0021C290, 0x210498, v192, frame.sp);
        int32_t v200 = i32(0x495CAC);
        int32_t v203 = i32(0x495CB0);
        int32_t v205 = i32(0x495CB8);
        i32(v200 * 4 + i32(0x495CB4)) = v197;
        i32(0x495CAC) = v200 + 1;
        i32(v203 * 4 + v205) = v197;
        i32(0x495CB0) = v203 + 1;
        call(f_003A5FD0, 0x2104E0, frame.sp, 0, 8);
        i32(frame.sp) = 0x50616E6C;
        i32(frame.sp + 4) = 8;
        int32_t v219 = call(f_0012E870, 0x2104F8, 0x78, 0x406330 /* "wchunk" */);
        int32_t v224 = call(f_0021C290, 0x210504, v219, frame.sp);
        int32_t v227 = i32(0x495CAC);
        int32_t v230 = i32(0x495CB0);
        int32_t v232 = i32(0x495CB8);
        i32(v227 * 4 + i32(0x495CB4)) = v224;
        i32(0x495CAC) = v227 + 1;
        i32(v230 * 4 + v232) = v224;
        i32(0x495CB0) = v230 + 1;
        call(f_003A5FD0, 0x21054C, frame.sp, 0, 8);
        i32(frame.sp) = 0x50616E6C;
        i32(frame.sp + 4) = 8;
        int32_t v246 = call(f_0012E870, 0x210564, 0x78, 0x406330 /* "wchunk" */);
        v251 = call(f_0021C290, 0x210570, v246, frame.sp);
        int32_t v254 = i32(0x495CAC);
        int32_t v256 = i32(0x495CB0);
        int32_t v258 = i32(0x495CB8);
        i32(v254 * 4 + i32(0x495CB4)) = v251;
        i32(0x495CAC) = v254 + 1;
        i32(v256 * 4 + v258) = v251;
        i32(0x495CB0) = v256 + 1;
        if (v182 < 0) return ret(v251);
    }
}
DECOMP_PORT(002100C0, kDiffNoResult)

static void decomp_002105F8(void) {
    Frame frame(0x110);
    int32_t v6 = i32(0x3D1A84);
    if (v6 != -2) {
        call(f_0034F760, 0x21063C);
        call(f_0034DFE0, 0x21064C, 2);
        i32(0x3D1A88) = 1;
        call(f_0034E0F0, 0x210660, i32(0x3D1A84));
        call(f_0034D8A0, 0x210674, 0, 0, 0x100, 0x100);
        call(f_0034D988, 0x21067C, 3);
        call(f_0034E530, 0x2106A4, Num(0.1f), Num(1000.0f), Num(1.9198624f));
        i32(0x3D1A78) = 0;
        int32_t v55 = i32(0x495C48);
        uint64_t v61 = u64(v55 + 0xC);
        uint64_t v62 = u64(v55 + 0x14);
        uint64_t v63 = u64(v55 + 0x1C);
        u64(frame.sp) = u64(v55 + 4);
        u64(frame.sp + 8) = v61;
        u64(frame.sp + 0x10) = v62;
        u64(frame.sp + 0x18) = v63;
        uint64_t v65 = u64(v55 + 0x2C);
        u64(frame.sp + 0x20) = u64(v55 + 0x24);
        u64(frame.sp + 0x28) = v65;
        f32(frame.sp + 0x34) = 3.1415927f;
        i32(frame.sp + 0x30) = 0;
        i32(frame.sp + 0x38) = 0;
        Num r67 = f32(frame.sp + 0x30);
        Num r69 = f32(frame.sp + 0x38);
        Num r72 = call_f(f_0039BB28, 0x210748, Num(3.1415927f));
        Num r77 = call_f(f_0039BD68, 0x210754, Num(3.1415927f));
        f32(frame.sp + 0x40) = r72;
        f32(frame.sp + 0x44) = r69;
        f32(frame.sp + 0x4C) = r69;
        f32(frame.sp + 0x48) = -r77;
        f32(frame.sp + 0x50) = 1.0f;
        f32(frame.sp + 0x60) = r72;
        f32(frame.sp + 0x54) = r69;
        f32(frame.sp + 0x5C) = r69;
        f32(frame.sp + 0x58) = r77;
        Num r82 = call_f(f_0039BB28, 0x210784, r67);
        Num r87 = call_f(f_0039BD68, 0x210790, r67);
        f32(frame.sp + 0x90) = r82;
        f32(frame.sp + 0x70) = 1.0f;
        f32(frame.sp + 0x74) = r69;
        f32(frame.sp + 0x78) = r69;
        f32(frame.sp + 0x7C) = r69;
        f32(frame.sp + 0x80) = r82;
        f32(frame.sp + 0x88) = r69;
        f32(frame.sp + 0x8C) = -r87;
        f32(frame.sp + 0x84) = r87;
        Num r90 = f32(frame.sp + 0x40);
        Num r91 = f32(frame.sp + 0x78);
        Num r92 = f32(frame.sp + 0x80);
        Num r93 = f32(frame.sp + 0x84);
        Num r94 = f32(frame.sp + 0x74);
        Num r95 = f32(frame.sp + 0x7C);
        Num r96 = f32(frame.sp + 0x4C);
        Num r97 = f32(frame.sp + 0x58);
        Num r98 = f32(frame.sp + 0x88);
        Num r102 = f32(frame.sp + 0x8C);
        Num r106 = f32(frame.sp + 0x90);
        Num r110 = f32(frame.sp + 0x50);
        Num r111 = f32(frame.sp + 0x5C);
        Num r112 = f32(frame.sp + 0x44);
        Num r113 = f32(frame.sp + 0x48);
        Num r117 = f32(frame.sp + 0x54);
        Num r121 = f32(frame.sp + 0x60);
        f32(frame.sp + 0x40) = r90 * 1.0f + r96 * r94 + r97 * r91;
        f32(frame.sp + 0x4C) = r90 * r95 + r96 * r92 + r97 * r93;
        f32(frame.sp + 0x58) = r90 * r98 + r96 * r102 + r97 * r106;
        f32(frame.sp + 0x44) = r112 * 1.0f + r110 * r94 + r111 * r91;
        f32(frame.sp + 0x50) = r112 * r95 + r110 * r92 + r111 * r93;
        f32(frame.sp + 0x5C) = r112 * r98 + r110 * r102 + r111 * r106;
        f32(frame.sp + 0x48) = r113 * 1.0f + r117 * r94 + r121 * r91;
        f32(frame.sp + 0x54) = r113 * r95 + r117 * r92 + r121 * r93;
        f32(frame.sp + 0x60) = r113 * r98 + r117 * r102 + r121 * r106;
        Num r136 = call_f(f_0039BB28, 0x210894, r69);
        Num r141 = call_f(f_0039BD68, 0x2108A0, r69);
        f32(frame.sp + 0x70) = r136;
        f32(frame.sp + 0x80) = r136;
        f32(frame.sp + 0x8C) = r69;
        f32(frame.sp + 0x78) = r69;
        f32(frame.sp + 0x84) = r69;
        f32(frame.sp + 0x88) = r69;
        f32(frame.sp + 0x74) = r141;
        f32(frame.sp + 0x7C) = -r141;
        f32(frame.sp + 0x90) = 1.0f;
        Num r144 = f32(frame.sp + 0x74);
        Num r145 = f32(frame.sp + 0x40);
        Num r146 = f32(frame.sp + 0x78);
        Num r147 = f32(frame.sp + 0x80);
        Num r148 = f32(frame.sp + 0x84);
        Num r149 = f32(frame.sp + 0x70);
        Num r150 = f32(frame.sp + 0x7C);
        Num r151 = f32(frame.sp + 0x4C);
        Num r152 = f32(frame.sp + 0x58);
        Num r153 = f32(frame.sp + 0x8C);
        Num r156 = r145 * r150 + r151 * r147 + r152 * r148;
        Num r157 = f32(frame.sp + 0x88);
        Num r163 = r145 * r157 + r151 * r153 + r152 * 1.0f;
        Num r164 = f32(frame.sp + 0x50);
        Num r165 = f32(frame.sp + 0x5C);
        Num r166 = f32(frame.sp + 0x44);
        Num r169 = r166 * r157 + r164 * r153 + r165 * 1.0f;
        Num r172 = r166 * r149 + r164 * r144 + r165 * r146;
        Num r173 = f32(frame.sp + 0x48);
        Num r176 = r166 * r150 + r164 * r147 + r165 * r148;
        Num r177 = f32(frame.sp + 0x54);
        Num r178 = f32(frame.sp + 0x60);
        Num r181 = r173 * r149 + r177 * r144 + r178 * r146;
        f32(frame.sp + 0x40) = r145 * r149 + r151 * r144 + r152 * r146;
        Num r184 = r173 * r150 + r177 * r147 + r178 * r148;
        f32(frame.sp + 0x58) = r163;
        f32(frame.sp + 0x5C) = r169;
        Num r187 = r173 * r157 + r177 * r153 + r178 * 1.0f;
        f32(frame.sp + 0x4C) = r156;
        f32(frame.sp + 0x44) = r172;
        f32(frame.sp + 0x50) = r176;
        f32(frame.sp + 0x48) = r181;
        f32(frame.sp + 0x54) = r184;
        f32(frame.sp + 0x60) = r187;
        Num r190 = f32(frame.sp);
        Num r191 = f32(frame.sp + 0xC);
        Num r192 = f32(frame.sp + 0x18);
        Num r193 = f32(frame.sp + 4);
        Num r196 = r190 * r163 + r191 * r169 + r192 * r187;
        Num r197 = f32(frame.sp + 0x10);
        Num r199 = f32(frame.sp + 0x1C);
        Num r205 = r193 * r163 + r197 * r169 + r199 * r187;
        Num r206 = f32(frame.sp + 8);
        Num r207 = f32(frame.sp + 0x14);
        Num r209 = f32(frame.sp + 0x20);
        Num r215 = r206 * r163 + r207 * r169 + r209 * r187;
        Num r216 = f32(frame.sp + 0x40);
        f32(frame.sp + 0xC) = r190 * r156 + r191 * r176 + r192 * r184;
        f32(frame.sp + 0x10) = r193 * r156 + r197 * r176 + r199 * r184;
        f32(frame.sp + 0x14) = r206 * r156 + r207 * r176 + r209 * r184;
        f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + r196 * -2.0f;
        f32(frame.sp) = -(r190 * r216 + r191 * r172 + r192 * r181);
        f32(frame.sp + 4) = -(r193 * r216 + r197 * r172 + r199 * r181);
        f32(frame.sp + 8) = -(r206 * r216 + r207 * r172 + r209 * r181);
        f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + r205 * -2.0f;
        f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + r215 * -2.0f;
        f32(frame.sp + 0x18) = r196;
        f32(frame.sp + 0x1C) = r205;
        f32(frame.sp + 0x20) = r215;
        call(f_0034D7D0, 0x210AA0, frame.sp);
        call(f_00212C88, 0x210AA8);
        call(f_0034E0F0, 0x210AB0, -2);
        v6 = call(f_0034F710, 0x210AB8);
    }
    return ret(v6);
}
DECOMP_PORT(002105F8, 0)

static void decomp_00210AE8(void) {
    Frame frame(0x100);
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x20) = 1.0f;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x28) = 0;
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) - 4.0f;
    call(f_0034D8A0, 0x210B58, 0, 0, 0x100, 0x100);
    call(f_0034D988, 0x210B60, 3);
    call(f_0034D7D0, 0x210B68, frame.sp);
    call(f_0034F8D0, 0x210B74, i32(0x3D1A84));
    int32_t v39 = i32(0x4063E8);
    u64(frame.sp + 0xD0) = u64(0x4063E0);
    i32(frame.sp + 0xD8) = v39;
    f32(frame.sp + 0x30) = -3.0f;
    f32(frame.sp + 0x34) = 2.0f;
    i32(frame.sp + 0x40) = -1;
    i32(frame.sp + 0x44) = (int32_t)0xFF000000u;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x48) = 0;
    i32(frame.sp + 0x4C) = 0;
    u64(frame.sp + 0x50) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x58) = u64(frame.sp + 0x38);
    u64(frame.sp + 0x60) = u64(frame.sp + 0x40);
    u64(frame.sp + 0x68) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x78) = u64(frame.sp + 0x38);
    u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
    u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x70) = 3.0f;
    u64(frame.sp + 0x90) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x98) = u64(frame.sp + 0x38);
    u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
    u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
    f32(frame.sp + 0xAC) = 1.0f;
    f32(frame.sp + 0x94) = -2.0f;
    u64(frame.sp + 0xB0) = u64(frame.sp + 0x90);
    u64(frame.sp + 0xB8) = u64(frame.sp + 0x98);
    u64(frame.sp + 0xC0) = u64(frame.sp + 0xA0);
    u64(frame.sp + 0xC8) = u64(frame.sp + 0xA8);
    f32(frame.sp + 0xC8) = 1.0f;
    f32(frame.sp + 0xB0) = 3.0f;
    call(f_0034DB70, 0x210D10, frame.sp + 0x50, kKeep, frame.sp + 0xD0, 6);
    return ret(call(f_0034F888, 0x210D18));
}
DECOMP_PORT(00210AE8, 0)

static void decomp_00210D28(void) {
    Frame frame(0x30);
    call(f_00119290, 0x210D4C, 0x495C40);
    Num r16 = f32(0x3F0FF4);
    i32(0x495C38) = (int32_t)0xFFFF0000u;
    f32(0x495C2C) = 0.78539824f;
    f32(0x495C30) = r16;
    i32(0x495C28) = 0x7F000000;
    f32(0x495C34) = r16;
    call(f_003A5FD0, 0x210DA0, 0x9B000, 0, 0x3C78);
    i32(0x9B000) = 6;
    i32(0x9B004) = 0x9D8;
    return ret(0x9D8);
}
DECOMP_PORT(00210D28, 0)

static void decomp_00210DC8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v3 = i32(0x495C90);
    if (v3 == 0) {
        int32_t v11 = i32(setup_fix(self + 0x98C));
        int32_t v12 = 0;
        if (v11 > 0) {
            int32_t v14 = self + 0x2C;
            for (;;) {
                if (i32(v14) != 0x53) {
                    ++v12;
                } else {
                    call(f_001185D8, 0x210E20, self + 0x2C, v12);
                    v11 = i32(setup_fix(self + 0x98C));
                    ++v12;
                }
                v3 = v12 < v11;
                v14 += 0x78;
                if (v3 == 0) break;
            }
        }
    }
    return ret(v3);
}
DECOMP_PORT(00210DC8, kDiffNoResult)

static void decomp_00210E50(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v5 = setup_bytes((uint32_t)self, 0x9D8);
    call(f_003A5FD0, 0x210E6C, self, 0, v5);
    i32(self) = 6;
    i32(self + 4) = 0x9D8;
    return ret(self);
}
DECOMP_PORT(00210E50, 0)

static void decomp_00210E90(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    int32_t v3 = 0;
    if (v1 == 6 || v1 == 4) v3 = i32(self + 4) == 0x9D8;
    return ret(v3);
}
DECOMP_PORT(00210E90, 0)

static void decomp_00210EC0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v11;
    int32_t v6 = i32(0x3D1A98);
    int32_t v7 = 0x3D1A98;
    for (;;) {
        if (v6 == 0) break;
        if (i32(v7 + 4) == self) {
            v11 = v7;
            if (v6 != 0) return ret(v11);
            break;
        }
        v7 += 0xC;
        v6 = i32(v7);
    }
    call(f_00331DF0, 0x210F0C, 0x406338 /* "world: Can't map CarType %d" */, self);
    v11 = v7;
    return ret(v11);
}
DECOMP_PORT(00210EC0, 0)

static void decomp_00210F20(void) {
    Frame frame(0x10);
    call(f_0030AA68, 0x210F30);
    call(f_002E89B8, 0x210F38);
    call(f_00115B10, 0x210F40);
    call(f_002E7208, 0x210F48);
    call(f_0022DBF0, 0x210F50);
    call(f_003A5FD0, 0x210F64, 0x495C50, 0, 0x10);
    f32(0x495C94) = 0.0f;
    f32(0x495C98) = 0.0f;
    return ret(0x490000);
}
DECOMP_PORT(00210F20, kDiffNoResult)

static void decomp_00210F88(void) {
    const int32_t self = arg(0);
    i32(0x3D1A70) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(00210F88, kDiffNoResult)

static void decomp_00210F98(void) {
    return ret(i32(0x3D1A70));
}
DECOMP_PORT(00210F98, 0)

static void decomp_00210FA8(void) {
    return ret_f(f32(i32(0x495C48) + 0x1968), 0x490000);
}
DECOMP_PORT(00210FA8, kDiffFloatRet | kDiffNoResult)

static void decomp_00210FB8(void) {
    int32_t v1 = i32(0x495C48);
    if (v1 == 0) return ret(0xFF);
    return ret(i32(v1 + 0x1964));
}
DECOMP_PORT(00210FB8, 0)

static void decomp_00210FD8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v4 = 0;
    if (call(f_00211768, 0x210FEC, self) != 0) v4 = i32(0x495C78) != 0;
    return ret(v4);
}
DECOMP_PORT(00210FD8, 0)

static void decomp_00211010(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v2 = i32(0x3DC978);
    Num r18 = to_float(quotient(v2 * 0xEE, 0x280)) * 1.07f;
    i32(self) = v2 - to_int(r18);
    i32(b) = 0x40;
    i32(c) = quotient(i32(0x3DC978) * 0xEE, 0x280);
    int32_t v32 = i32(0x3DC97C);
    i32(d) = quotient(v32, 0xA);
    return ret_f(r18, quotient(v32, 0xA));
}
DECOMP_PORT(00211010, kDiffFloatRet)

static void decomp_00211098(void) {
    return ret(i32(0x9B008));
}
DECOMP_PORT(00211098, 0)

static void decomp_002110A8(void) {
    i32(0x495C60) = 0;
    return ret(0x490000);
}
DECOMP_PORT(002110A8, kDiffNoResult)

static void decomp_002110B8(void) {
    return ret(i32(0x495C60));
}
DECOMP_PORT(002110B8, 0)

static void decomp_002110C8(void) {
    i32(0x495C60) = 1;
    return ret(1);
}
DECOMP_PORT(002110C8, kDiffNoResult)

static void decomp_002110D8(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(0x495CAC);
    int32_t v6 = i32(0x495CB0);
    int32_t v8 = i32(0x495CB8);
    int32_t v9 = v2 * 4 + i32(0x495CB4);
    i32(v9) = self;
    i32(0x495CAC) = v2 + 1;
    i32(v6 * 4 + v8) = self;
    i32(0x495CB0) = v6 + 1;
    return ret(v9);
}
DECOMP_PORT(002110D8, 0)

static void decomp_00211128(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(0x495CAC);
    int32_t v5 = v2 * 4 + i32(0x495CB4);
    i32(v5) = self;
    i32(0x495CAC) = v2 + 1;
    return ret(v5);
}
DECOMP_PORT(00211128, 0)

static void decomp_00211150(void) {
    return ret(0x9EC30);
}
DECOMP_PORT(00211150, 0)

static void decomp_00211160(void) {
    return ret(0x9B00C);
}
DECOMP_PORT(00211160, 0)

static void decomp_00211170(void) {
    const int32_t self = arg(0);
    int32_t v1 = self;
    if (v1 < 0) v1 = i32(0x3D1A78);
    return ret(i32(i32(0x495C48) + v1 * 0xE4 + 0x4C));
}
DECOMP_PORT(00211170, 0)

static void decomp_002111A0(void) {
    const int32_t self = arg(0);
    int32_t v1 = self;
    if (v1 < 0) v1 = i32(0x3D1A78);
    return ret(i32(i32(0x495C48) + v1 * 0xE4 + 0x48));
}
DECOMP_PORT(002111A0, 0)

static void decomp_002111D0(void) {
    const int32_t self = arg(0);
    int32_t v1 = self;
    if (v1 < 0) v1 = i32(0x3D1A78);
    int32_t v9 = i32(0x495C48) + v1 * 0xE4;
    return ret_f(f32(v9 + 0x34), v9);
}
DECOMP_PORT(002111D0, kDiffFloatRet | kDiffNoResult)

static void decomp_00211200(void) {
    int32_t self = arg(0);
    if (self < 0) self = i32(0x3D1A78);
    return ret(i32(0x495C48) + self * 0xE4 + 4);
}
DECOMP_PORT(00211200, 0)

static void decomp_00211230(void) {
    int32_t self = arg(0);
    if (self < 0) self = i32(0x3D1A78);
    return ret(i32(i32(0x495C48) + self * 4 + 0x394));
}
DECOMP_PORT(00211230, 0)

static void decomp_00211258(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = self * 4 + 0x495C50;
    int32_t v13 = i32(0x495C48) + self * 0xE4 + 4;
    int32_t v14 = i32(v13 + 0x4C);
    if (i32(v10) == v14) return ret(0);
    i32(v10) = v14;
    i32(b) = u16(v13 + 0x52);
    if (c != 0) i32(c) = u16(v13 + 0x50);
    return ret(1);
}
DECOMP_PORT(00211258, 0)

static void decomp_002112B8(void) {
    const int32_t self = arg(0);
    int32_t v1 = self;
    if (v1 < 0) v1 = i32(0x3D1A78);
    return ret(i32(i32(0x495C48) + v1 * 0xE4 + 0x38));
}
DECOMP_PORT(002112B8, 0)

static void decomp_002112E8(void) {
    const int32_t self = arg(0);
    int32_t v1 = self;
    if (v1 < 0) v1 = i32(0x3D1A78);
    return ret(i32(i32(0x495C48) + v1 * 0xE4 + 0x40));
}
DECOMP_PORT(002112E8, 0)

// ViewGetLodDistanceFactor
static void decomp_00211318(void) {
    Frame frame(0x10);
    int32_t v3 = i32(0x3D1A74);
    uint64_t v7 = u64(0x4062B0);
    u64(frame.sp) = u64(0x4062A8);
    u64(frame.sp + 8) = v7;
    int32_t v9 = v3 * 4 - 4;
    return ret_f(f32(frame.sp + v9), v9);
}
DECOMP_PORT(00211318, kDiffFloatRet)

static void decomp_00211368(void) {
    return ret(i32(0x3D1A78));
}
DECOMP_PORT(00211368, 0)

// ViewGetActiveViewportCount
static void decomp_00211378(void) {
    return ret(i32(0x3D1A74));
}
DECOMP_PORT(00211378, 0)

static void decomp_00211388(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00211388, 0)

static void decomp_00211390(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00211390, 0)

static void decomp_00211398(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v5 = b >= 2 ? 2 : 1;
    int32_t v7 = view::screen_width();
    int32_t v12 = view::screen_height();
    int32_t v27 = quotient(v7, quotient(b + v5 - 1, v5)) * modulo(self, quotient(b + v5 - 1, v5));
    i32(c) = v27;
    i32(d) = quotient(v12, v5) * quotient(self, quotient(b + v5 - 1, v5));
    i32(e) = quotient(v7, quotient(b + v5 - 1, v5));
    i32(f) = quotient(v12, v5);
    return ret(v27);
}
DECOMP_PORT(00211398, kDiffNoResult)

static void decomp_00211400(void) {
    return ret(i32(0x495C90));
}
DECOMP_PORT(00211400, 0)

static void decomp_00211410(void) {
    return ret(i32(0x495C48) + 0x10D0);
}
DECOMP_PORT(00211410, 0)

static void decomp_00211420(void) {
    return ret(i32(0x495C48));
}
DECOMP_PORT(00211420, 0)

static void decomp_00211430(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = i32(0x495248);
    u64(self) = u64(0x495240);
    i32(self + 8) = v3;
    f32(b) = f32(0x49524C);
    return ret(0x495240);
}
DECOMP_PORT(00211430, kDiffNoResult)

static void decomp_00211460(void) {
    const int32_t self = arg(0);
    Num r3 = f32(0x49524C);
    f32(self) = f32(0x495240) * r3;
    f32(self + 4) = f32(0x495244) * r3;
    f32(self + 8) = f32(0x495248) * r3;
    return ret(0x490000);
}
DECOMP_PORT(00211460, kDiffNoResult)

static void decomp_00211498(void) {
    return ret(i32(0x495C70));
}
DECOMP_PORT(00211498, 0)

static void decomp_002114A8(void) {
    return ret(-1);
}
DECOMP_PORT(002114A8, 0)

static void decomp_002114B0(void) {
    return ret_f(f32(0x495C94), 0x490000);
}
DECOMP_PORT(002114B0, kDiffFloatRet)

static void decomp_002114C0(void) {
    return ret(i32(0x495C9C));
}
DECOMP_PORT(002114C0, 0)

static void decomp_002114D0(void) {
    return ret_f(f32(i32(0x495C48)), 0x490000);
}
DECOMP_PORT(002114D0, kDiffFloatRet | kDiffNoResult)

static void decomp_002114E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self * 4 + 0x495C78) = b;
    return ret(0x495C78);
}
DECOMP_PORT(002114E0, kDiffNoResult)

static void decomp_002114F8(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0x495C78));
}
DECOMP_PORT(002114F8, 0)

static void decomp_00211510(void) {
    return ret(1);
}
DECOMP_PORT(00211510, 0)

static void decomp_00211518(void) {
    Frame frame(0x40);
    int32_t v5 = i32(0x495CAC);
    int32_t i = 0;
    if (v5 > 0) {
        int32_t v10 = i32(0x495CB4);
        for (;;) {
            int32_t v13 = i32(i * 4 + v10);
            int32_t v14 = i32(v13);
            ++i;
            call_at(i32(v14 + 0xC), 0x211564, v13, v14);
            v5 = i < i32(0x495CAC);
            v10 = i32(0x495CB4);
            if (v5 == 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00211518, kDiffNoResult)

static void decomp_00211590(void) {
    Frame frame(0x20);
    call(f_00212E50, 0x2115A0, frame.sp);
    int32_t v7 = i32(frame.sp);
    if (v7 != 0) v7 = call(f_0034B818, 0x2115B4);
    return ret(v7);
}
DECOMP_PORT(00211590, kDiffNoResult)

static void decomp_002115C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14 = 0;
    if (call(f_00330390, 0x2115E0, b, self, 0x3C78) != 0) {
        v14 = 1;
        if (call(f_00210E90, 0x2115F0, self) == 0) {
            v14 = 0;
        } else {
            i32(setup_fix(self + 0x9D4)) = 0;
        }
    }
    return ret(v14);
}
DECOMP_PORT(002115C0, 0)

static void decomp_00211618(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00210E50, 0x211638, self, kKeep, c);
    int32_t v16 = call(f_0032F118, 0x211644, b);
    i32(setup_fix(self + 0x9D8)) = v16;
    if (v16 != -1 && (call(f_00330390, 0x21165C, v16, self, 0x3C78) == 0 || call(f_00210E90, 0x21166C, self) == 0)) {
        call(f_00330790, 0x21167C, setup_fix(self + 0x9D8));
        i32(setup_fix(self + 0x9D8)) = -1;
    }
    i32(setup_fix(self + 0x9D4)) = 1;
    return ret(self);
}
DECOMP_PORT(00211618, kDiffNoResult)

static void decomp_002116A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v4 = 0;
    int32_t v6 = call(f_0032EF80, 0x2116BC, self);
    i32(frame.sp) = v6;
    if (v6 != -1) {
        int32_t v10 = call(f_001766E8, 0x2116D0);
        if (v10 == 0) call(f_00176710, 0x2116E4);
        call(f_00330268, 0x2116F8, i32(frame.sp), 0x9B000, 0x3C78);
        call(f_00179B30, 0x211700, i32(frame.sp));
        int32_t v29 = frame.sp;
        if (v10 == 0) {
            call(f_001766F8, 0x211710);
            v29 = frame.sp;
        }
        v4 = 1;
        call(f_00330790, 0x21171C, v29);
    }
    return ret(v4);
}
DECOMP_PORT(002116A8, kDiffNoResult)

static void decomp_00211730(void) {
    return ret(i32(0x495C90));
}
DECOMP_PORT(00211730, 0)

static void decomp_00211740(void) {
    Frame frame(0x10);
    call(f_0020E7C0, 0x211750, 0);
    i32(0x495C90) = 0;
    return ret(0x490000);
}
DECOMP_PORT(00211740, kDiffNoResult)

static void decomp_00211768(void) {
    const int32_t self = arg(0);
    int32_t v2 = self;
    if (self < 0) v2 = i32(0x3D1A78);
    int32_t v13 = 0;
    int32_t v17 = i32(i32(0x495C48) + v2 * 0xE4 + 0x38);
    if (i32(self * 4 + 0x495C78) > 0 && (v17 == 0 || v17 == 2 || v17 == 1 || v17 == 4 || v17 == 5)) v13 = 1;
    return ret(v13);
}
DECOMP_PORT(00211768, 0)

static void decomp_002117E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002277C0, self, b);
}
DECOMP_PORT(002117E8, kDiffNoResult)

static void decomp_002117F0(void) {
    return tail(f_002277A8);
}
DECOMP_PORT(002117F0, 0)

static void decomp_002117F8(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const Num x0 = arg_f(0);
    int32_t v82;
    Num r59;
    Num r29 = f32(self + 8);
    int32_t v30 = i16(f);
    f32(frame.sp) = f32(self);
    f32(frame.sp + 8) = r29;
    i32(frame.sp + 0x40) = 0;
    i16(frame.sp + 0x20) = v30;
    if (call(f_00227950, 0x211874, frame.sp, frame.sp + 0x10, frame.sp + 0x40, frame.sp + 0x20) == 0) {
        i16(frame.sp + 0x20) = v30;
    } else {
        int32_t v38 = call(f_00227830, 0x211884, frame.sp + 0x20);
        int32_t v42 = call(f_00217220, 0x21188C);
        Num r46 = f32(frame.sp + 4);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x10);
        i32(frame.sp + 0x38) = i32(frame.sp + 0x18);
        int32_t v52 = i32(frame.sp + 0x40);
        int32_t v53 = call(f_00217240, 0x2118C0, v38 & v42, frame.sp, frame.sp + 0x10, frame.sp + 0x40);
        if (v53 != 0 && r46 < f32(frame.sp + 4)) {
            r59 = f32(frame.sp + 4);
        } else {
            f32(frame.sp + 4) = r46;
            u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
            i32(frame.sp + 0x18) = i32(frame.sp + 0x38);
            i32(frame.sp + 0x40) = v52;
            r59 = f32(frame.sp + 4);
        }
        Num r63 = f32(b);
        Num r68 = f32(b + 4) - r59;
        Num r69 = f32(b + 8) - f32(frame.sp + 8);
        Num r70 = f32(frame.sp + 0x10);
        Num r71 = r63 - f32(frame.sp);
        Num r72 = f32(frame.sp + 0x14);
        Num r73 = f32(frame.sp + 0x18);
        Num r76 = r70 * r71 + r72 * r68 + r73 * r69;
        f32(frame.sp + 0x30) = r71;
        i16(f) = u16(frame.sp + 0x20);
        f32(frame.sp + 0x34) = r68;
        f32(frame.sp + 0x38) = r69;
        if (abs(r76) < x0) {
            Num r80 = -r76;
            int32_t v81 = i32(frame.sp + 0x40);
            v82 = 1;
            f32(c) = r63 + r70 * r80;
            f32(c + 4) = f32(b + 4) + r72 * r80;
            f32(c + 8) = f32(b + 8) + r73 * r80;
            int32_t v92 = i32(frame.sp + 0x18);
            u64(d) = u64(frame.sp + 0x10);
            i32(d + 8) = v92;
            i32(e) = v81;
            return ret(v82);
        }
    }
    v82 = 0;
    return ret(v82);
}
DECOMP_PORT(002117F8, 0)

static void decomp_002119F8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x211A0C, 0x495D40));
}
DECOMP_PORT(002119F8, 0)

static void decomp_00211A18(void) {
    Frame frame(0x40);
    call(f_003A7068, 0x211A54, 0x495CC0, 0x406428 /* "%d slow, %d scratch" */, i32(0x3D1AFC), i32(0x3D1B00));
    int32_t v19 = i32(0x3D1B00);
    i32(0x3D1AFC) = 0;
    i32(0x3D1B00) = 0;
    i32(0x3D1B04) = i32(0x3D1B04) + v19;
    return ret(0x495CC0);
}
DECOMP_PORT(00211A18, 0)

static void decomp_00211A90(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v47;
    int32_t v3 = i32(0x3D1AFC);
    f32(self) = x0;
    f32(self + 8) = x1;
    i32(0x3D1AFC) = v3 + 1;
    i16(frame.sp) = -1;
    i16(frame.sp + 0x10) = -1;
    if (call(f_00227950, 0x211AEC, self, b, c, frame.sp + 0x10) == 0) {
        i16(frame.sp + 0x10) = -1;
        v47 = 0;
    } else {
        int32_t v27 = call(f_00227830, 0x211AFC, frame.sp + 0x10);
        int32_t v31 = call(f_00217220, 0x211B04);
        Num r35 = f32(self + 4);
        int32_t v36 = i32(c);
        int32_t v40 = i32(b + 8);
        u64(frame.sp + 0x20) = u64(b);
        i32(frame.sp + 0x28) = v40;
        if (call(f_00217240, 0x211B38, v27 & v31, self, b, c) == 0) {
            f32(self + 4) = r35;
        } else {
            v47 = 1;
            if (r35 < f32(self + 4)) return ret(v47);
            f32(self + 4) = r35;
        }
        int32_t v49 = i32(frame.sp + 0x28);
        u64(b) = u64(frame.sp + 0x20);
        i32(b + 8) = v49;
        i32(c) = v36;
        v47 = 1;
    }
    return ret(v47);
}
DECOMP_PORT(00211A90, 0)

static void decomp_00211BA8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v45;
    i32(0x3D1AFC) = i32(0x3D1AFC) + 1;
    i16(frame.sp) = -1;
    i16(frame.sp + 0x10) = -1;
    if (call(f_00227950, 0x211BFC, self, b, c, frame.sp + 0x10) == 0) {
        i16(frame.sp + 0x10) = -1;
        v45 = 0;
    } else {
        int32_t v25 = call(f_00227830, 0x211C0C, frame.sp + 0x10);
        int32_t v29 = call(f_00217220, 0x211C14);
        Num r33 = f32(self + 4);
        int32_t v34 = i32(c);
        int32_t v38 = i32(b + 8);
        u64(frame.sp + 0x20) = u64(b);
        i32(frame.sp + 0x28) = v38;
        if (call(f_00217240, 0x211C48, v25 & v29, self, b, c) == 0) {
            f32(self + 4) = r33;
        } else {
            v45 = 1;
            if (r33 < f32(self + 4)) return ret(v45);
            f32(self + 4) = r33;
        }
        int32_t v47 = i32(frame.sp + 0x28);
        u64(b) = u64(frame.sp + 0x20);
        i32(b + 8) = v47;
        i32(c) = v34;
        v45 = 1;
    }
    return ret(v45);
}
DECOMP_PORT(00211BA8, kDiffNoResult)

static void decomp_00211CB8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v38;
    Num r15 = f32(self);
    Num r16 = f32(self + 8);
    i32(0x3D1AFC) = i32(0x3D1AFC) + 1;
    f32(frame.sp + 0x20) = r15;
    f32(frame.sp + 0x24) = r16;
    i16(frame.sp) = -1;
    i16(frame.sp + 0x10) = -1;
    Num r20 = call_f(f_00227A18, 0x211D10, frame.sp + 0x20, frame.sp + 0x10);
    int32_t v21 = i16(frame.sp + 0x10);
    if (v21 == -1) {
        i16(frame.sp + 0x10) = v21;
        v38 = 0;
    } else {
        f32(self + 4) = r20;
        int32_t v23 = call(f_00227830, 0x211D28, frame.sp + 0x10);
        int32_t v27 = call(f_00217220, 0x211D30);
        Num r30 = f32(self + 4);
        if (call(f_002173B0, 0x211D40, v23 & v27, self) == 0) {
            f32(self + 4) = r30;
        } else {
            v38 = 1;
            if (r30 < f32(self + 4)) return ret(v38);
            f32(self + 4) = r30;
        }
        v38 = 1;
    }
    return ret(v38);
}
DECOMP_PORT(00211CB8, 0)

static void decomp_00211D88(void) {
    Frame frame(0x80);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v3 = i32(0x3D1AFC);
    i16(frame.sp) = -1;
    i32(0x3D1AFC) = v3 + 1;
    i16(frame.sp + 0x10) = -1;
    f32(frame.sp + 0x20) = x0;
    f32(frame.sp + 0x24) = x1;
    Num r20 = call_f(f_00227A18, 0x211DDC, frame.sp + 0x20, frame.sp + 0x10);
    int32_t v21 = i16(frame.sp + 0x10);
    if (v21 == -1) {
        i16(frame.sp + 0x10) = v21;
    } else {
        f32(frame.sp + 0x30) = x0;
        f32(frame.sp + 0x34) = r20;
        f32(frame.sp + 0x38) = x1;
        int32_t v23 = call(f_00227830, 0x211DF8, frame.sp + 0x10);
        int32_t v27 = call(f_00217220, 0x211E00);
        Num r30 = f32(frame.sp + 0x34);
        v21 = call(f_002173B0, 0x211E10, v23 & v27, frame.sp + 0x30);
        r20 = f32(frame.sp + 0x34);
        if (v21 == 0 || !(r30 < r20)) {
            f32(frame.sp + 0x34) = r30;
            r20 = r30;
        }
    }
    return ret_f(r20, v21);
}
DECOMP_PORT(00211D88, kDiffFloatRet | kDiffNoResult)

static void decomp_00211E58(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v47;
    int32_t v18 = i16(self);
    f32(b) = x0;
    f32(b + 8) = x1;
    i16(frame.sp) = v18;
    if (call(f_00227950, 0x211EA8, b, c, d, frame.sp) == 0) {
        i16(frame.sp) = v18;
        v47 = 0;
    } else {
        int32_t v27 = call(f_00227830, 0x211EB8, frame.sp);
        int32_t v31 = call(f_00217220, 0x211EC0);
        Num r35 = f32(b + 4);
        int32_t v36 = i32(d);
        int32_t v40 = i32(c + 8);
        u64(frame.sp + 0x10) = u64(c);
        i32(frame.sp + 0x18) = v40;
        if (call(f_00217240, 0x211EF4, v27 & v31, b, c, d) == 0) {
            f32(b + 4) = r35;
        } else {
            v47 = 1;
            if (r35 < f32(b + 4)) return ret(v47);
            f32(b + 4) = r35;
        }
        int32_t v49 = i32(frame.sp + 0x18);
        u64(c) = u64(frame.sp + 0x10);
        i32(c + 8) = v49;
        i32(d) = v36;
        v47 = 1;
    }
    return ret(v47);
}
DECOMP_PORT(00211E58, 0)

static void decomp_00211F60(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v45;
    int32_t v18 = i16(self);
    i16(frame.sp) = v18;
    if (call(f_00227950, 0x211FA8, b, c, d, frame.sp) == 0) {
        i16(frame.sp) = v18;
        v45 = 0;
    } else {
        int32_t v25 = call(f_00227830, 0x211FB8, frame.sp);
        int32_t v29 = call(f_00217220, 0x211FC0);
        Num r33 = f32(b + 4);
        int32_t v34 = i32(d);
        int32_t v38 = i32(c + 8);
        u64(frame.sp + 0x10) = u64(c);
        i32(frame.sp + 0x18) = v38;
        if (call(f_00217240, 0x211FF4, v25 & v29, b, c, d) == 0) {
            f32(b + 4) = r33;
        } else {
            v45 = 1;
            if (r33 < f32(b + 4)) return ret(v45);
            f32(b + 4) = r33;
        }
        int32_t v47 = i32(frame.sp + 0x18);
        u64(c) = u64(frame.sp + 0x10);
        i32(c + 8) = v47;
        i32(d) = v34;
        v45 = 1;
    }
    return ret(v45);
}
DECOMP_PORT(00211F60, 0)

static void decomp_00212060(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v36;
    int32_t v10 = i16(self);
    Num r13 = f32(b + 8);
    f32(frame.sp + 0x10) = f32(b);
    f32(frame.sp + 0x14) = r13;
    i16(frame.sp) = v10;
    Num r17 = call_f(f_00227A18, 0x2120A0, frame.sp + 0x10, frame.sp);
    if (i16(frame.sp) == -1) {
        i16(frame.sp) = v10;
        v36 = 0;
    } else {
        f32(b + 4) = r17;
        int32_t v21 = call(f_00227830, 0x2120BC, frame.sp);
        int32_t v25 = call(f_00217220, 0x2120C4);
        Num r28 = f32(b + 4);
        if (call(f_002173B0, 0x2120D4, v21 & v25, b) == 0) {
            f32(b + 4) = r28;
        } else {
            v36 = 1;
            if (r28 < f32(b + 4)) return ret(v36);
            f32(b + 4) = r28;
        }
        v36 = 1;
    }
    return ret(v36);
}
DECOMP_PORT(00212060, 0)

static void decomp_00212118(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const int32_t part = i16(self);
    f32(frame.sp + 0x10) = x0;
    i16(frame.sp) = part;
    f32(frame.sp + 0x14) = x1;
    int32_t top = -1;
    // The ground under a point, or the top of something that stands on it there.
    Num ground = call_f(f_00227A18, 0x212154, frame.sp + 0x10, frame.sp);
    if (i16(frame.sp) == -1) {
        i16(frame.sp) = part;
    } else {
        f32(frame.sp + 0x20) = x0;
        f32(frame.sp + 0x24) = ground;
        f32(frame.sp + 0x28) = x1;
        const int32_t here = call(f_00227830, 0x212174, frame.sp);
        const int32_t mask = here & call(f_00217220, 0x21217C);
        ground = f32(frame.sp + 0x24);
        top = call(f_002173B0, 0x21218C, mask, frame.sp + 0x20);
        if (top != 0 && ground < f32(frame.sp + 0x24)) return ret_f(f32(frame.sp + 0x24), top);
        f32(frame.sp + 0x24) = ground;
    }
    return ret_f(ground, top);
}
DECOMP_PORT(00212118, kDiffFloatRet | kDiffNoResult)

static void decomp_002121D0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v46;
    int32_t v19 = i16(self);
    if (call(f_00227878, 0x212218, b, c, d, self) == 0) {
        i16(self) = v19;
        v46 = 0;
    } else {
        int32_t v26 = call(f_00227830, 0x212228, self);
        int32_t v30 = call(f_00217220, 0x212230);
        Num r34 = f32(b + 4);
        int32_t v35 = i32(d);
        int32_t v38 = i32(c + 8);
        u64(frame.sp) = u64(c);
        i32(frame.sp + 8) = v38;
        if (call(f_00217240, 0x212264, v26 & v30, b, c, d) == 0) {
            f32(b + 4) = r34;
        } else {
            v46 = 1;
            if (r34 < f32(b + 4)) return ret(v46);
            f32(b + 4) = r34;
        }
        int32_t v48 = i32(frame.sp + 8);
        u64(c) = u64(frame.sp);
        i32(c + 8) = v48;
        i32(d) = v35;
        v46 = 1;
    }
    return ret(v46);
}
DECOMP_PORT(002121D0, 0)

static void decomp_002122D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    f32(frame.sp) = x0;
    f32(frame.sp + 4) = x1;
    return ret(call(f_00227A18, 0x2122EC, frame.sp, self));
}
DECOMP_PORT(002122D0, kDiffFloatRet | kDiffNoResult)

static void decomp_002122F8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    int32_t v49;
    int32_t v26 = i32(b + 8);
    u64(frame.sp) = u64(b);
    i32(frame.sp + 8) = v26;
    int32_t v30 = i16(self);
    f32(frame.sp + 4) = f32(frame.sp + 4) - (x0 + 0.5f);
    if (call(f_002117F8, 0x212378, frame.sp, b, c, d, e, self, x0) != 0) {
        int32_t v38 = i32(c + 8);
        u64(frame.sp) = u64(c);
        i32(frame.sp + 8) = v38;
        v49 = 1;
        if (call(f_002117F8, 0x2123B4, frame.sp, b, c, d, e, self, x0) != 0) return ret(v49);
    }
    if (i16(self) == -1) i16(self) = v30;
    v49 = 0;
    return ret(v49);
}
DECOMP_PORT(002122F8, 0)

static void decomp_002123F8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v48;
    f32(b) = x0;
    f32(b + 8) = x1;
    int32_t v23 = i16(self);
    if (call(f_00227950, 0x212448, b, c, d, self) == 0) {
        i16(self) = v23;
        v48 = 0;
    } else {
        int32_t v28 = call(f_00227830, 0x212458, self);
        int32_t v32 = call(f_00217220, 0x212460);
        Num r36 = f32(b + 4);
        int32_t v37 = i32(d);
        int32_t v40 = i32(c + 8);
        u64(frame.sp) = u64(c);
        i32(frame.sp + 8) = v40;
        if (call(f_00217240, 0x212494, v28 & v32, b, c, d) == 0) {
            f32(b + 4) = r36;
        } else {
            v48 = 1;
            if (r36 < f32(b + 4)) return ret(v48);
            f32(b + 4) = r36;
        }
        int32_t v50 = i32(frame.sp + 8);
        u64(c) = u64(frame.sp);
        i32(c + 8) = v50;
        i32(d) = v37;
        v48 = 1;
    }
    return ret(v48);
}
DECOMP_PORT(002123F8, 0)

static void decomp_00212600(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v37;
    Num r14 = f32(b + 8);
    int32_t v15 = i16(self);
    f32(frame.sp) = f32(b);
    f32(frame.sp + 4) = r14;
    Num r18 = call_f(f_00227A18, 0x212640, frame.sp, self);
    if (i16(self) == -1) {
        i16(self) = v15;
        v37 = 0;
    } else {
        f32(b + 4) = r18;
        int32_t v22 = call(f_00227830, 0x212658, self);
        int32_t v26 = call(f_00217220, 0x212660);
        Num r29 = f32(b + 4);
        if (call(f_002173B0, 0x212670, v22 & v26, b) == 0) {
            f32(b + 4) = r29;
        } else {
            v37 = 1;
            if (r29 < f32(b + 4)) return ret(v37);
            f32(b + 4) = r29;
        }
        v37 = 1;
    }
    return ret(v37);
}
DECOMP_PORT(00212600, 0)

static void decomp_002126C0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v14 = i16(self);
    f32(frame.sp) = x0;
    f32(frame.sp + 4) = x1;
    Num r18 = call_f(f_00227A18, 0x2126FC, frame.sp, self);
    int32_t v20 = -1;
    if (i16(self) == -1) {
        i16(self) = v14;
    } else {
        f32(frame.sp + 0x10) = x0;
        f32(frame.sp + 0x14) = r18;
        f32(frame.sp + 0x18) = x1;
        int32_t v22 = call(f_00227830, 0x21271C, self);
        int32_t v26 = call(f_00217220, 0x212724);
        Num r29 = f32(frame.sp + 0x14);
        v20 = call(f_002173B0, 0x212734, v22 & v26, frame.sp + 0x10);
        r18 = f32(frame.sp + 0x14);
        if (v20 == 0 || !(r29 < r18)) {
            f32(frame.sp + 0x14) = r29;
            r18 = r29;
        }
    }
    return ret_f(r18, v20);
}
DECOMP_PORT(002126C0, kDiffFloatRet | kDiffNoResult)

static void decomp_00212778(void) {
    const int32_t self = arg(0);
    i16(self) = -1;
    return ret(-1);
}
DECOMP_PORT(00212778, 0)

static void decomp_00212788(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00212788, kDiffNoResult)

static void decomp_00212790(void) {
    i32(0x3D1B00) = 0;
    i32(0x3D1B04) = 0;
    i32(0x3D1AFC) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00212790, kDiffNoResult)

static void decomp_002127B0(void) {
    Frame frame(0x10);
    call(f_00212D98, 0x2127C0);
    call(f_0034E530, 0x2127E4, Num(1.0f), Num(1000.0f), Num(1.1780974f));
    return tail(frame, f_00137750, 1, 0x4064C8 /* "high_detail_car" */, 0x495D6C);
}
DECOMP_PORT(002127B0, kDiffNoResult)

static void decomp_00212978(void) {
    return tail(f_00214AE0);
}
DECOMP_PORT(00212978, kDiffNoResult)

static void decomp_00212980(void) {
    return tail(f_00214B30);
}
DECOMP_PORT(00212980, kDiffNoResult)

static void decomp_00212988(void) {
    if (i32(0x495D68) == 0) return tail(f_00212E60, Num(0.79f), Num(0.79f), Num(0.92f));
    return tail(f_00212E60, Num(0.0f), Num(0.0f), Num(0.0f));
}
DECOMP_PORT(00212988, kDiffNoResult)

static void decomp_002129D0(void) {
    Frame frame(0x50);
    const int32_t c = arg(2);
    int32_t v8 = i32(0x495D54) - i32(0x495D50);
    if (0xEA60 < v8) {
        uint64_t v19 = call_wide(f_003A2E78, 0x212A1C, i32(0x3D1B08), kKeep, c);
        uint64_t v25 = call_wide(f_003A2900, 0x212A2C, v19, u64(0x406520));
        uint64_t v31 = call_wide(f_003A2E78, 0x212A38, v8);
        uint64_t v36 = call_wide(f_003A2BA8, 0x212A44, v25, v31);
        call(f_00331E48, 0x212A50, 0x406518 /* "fps: %f" */, v36);
    }
    call(f_00212788, 0x212A58);
    call(f_0034E820, 0x212A64, 0);
    call(f_00212E60, 0x212A74, Num(0.0f), Num(0.0f), Num(0.0f));
    call(f_0034E848, 0x212A80, (int32_t)0xFF00FF00u);
    return tail(frame, f_0033ECB8, Num(0.0f), Num(1.0f), Num(0.7f));
}
DECOMP_PORT(002129D0, kDiffNoResult)

static void decomp_00212AB8(void) {
    return tail(f_00214AE0);
}
DECOMP_PORT(00212AB8, 0)

static void decomp_00212AC0(void) {
    return tail(f_00215790);
}
DECOMP_PORT(00212AC0, kDiffNoResult)

static void decomp_00212AC8(void) {
    Frame frame(0x40);
    if (i32(0x495D50) == 0) i32(0x495D50) = call(f_00337718, 0x212AF4);
    i32(0x495D54) = call(f_00337718, 0x212B00);
    i32(0x3D1B08) = i32(0x3D1B08) + 1;
    Num r24 = call_f(f_002111D0, 0x212B20, -1);
    call(f_00212C68, 0x212B2C, r24);
    call(f_00214C98, 0x212B34);
    call(f_00212B58, 0x212B3C, r24);
    return tail(frame, f_00230D88);
}
DECOMP_PORT(00212AC8, kDiffNoResult)

// CameraBuildViewportProjection
static void decomp_00212B58(void) {
    Frame frame(0x20);
    const Num x0 = arg_f(0);
    int32_t v7 = call(f_00211378, 0x212B70);
    int32_t v21 = 1 < v7 ? v7 : 1;
    Num r39 = f32(0x495D58) / to_float(3 >= v21 ? v21 : 4);
    if (i32(0x3D1B0C) != 0) return tail(frame, f_0034E530, Num(1.0f), Num(150.0f), Num(f32(0x3D1B10)));
    call(f_0034E530, 0x212C0C, Num(max(0.0f, min((x0 - 0.39269912f) / 0.78539824f, 1.0f)) * -2.65f + 3.0f), r39, x0);
    return tail(frame, f_0033ECB8, Num(r39 * 0.1f), Num(r39 + r39), Num(0.5f));
}
DECOMP_PORT_INSIDE(00212B58, kDiffNoResult)

static void decomp_00212C68(void) {
    const Num x0 = arg_f(0);
    return tail(f_0034E530, Num(1.0f), Num(1000.0f), x0);
}
DECOMP_PORT(00212C68, kDiffNoResult)

static void decomp_00212C88(void) {
    return tail(f_00214D20);
}
DECOMP_PORT(00212C88, kDiffNoResult)

static void decomp_00212C90(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v5 = self < 2;
    Num r13 = call_f(f_002111D0, 0x212CB4, -1);
    if (v5 == 0) {
        call(f_00212C68, 0x212CC4, r13);
        call(f_00214C98, 0x212CCC);
    }
    int32_t v23 = call(f_00212B58, 0x212CD4, r13);
    if (v5 != 0) return ret(v23);
    return tail(frame, f_00230D88);
}
DECOMP_PORT(00212C90, kDiffNoResult)

static void decomp_00212D08(void) {
    Frame frame(0x30);
    Num r10 = call_f(f_002111D0, 0x212D24, -1);
    call(f_00212C68, 0x212D30, r10);
    call(f_00214C98, 0x212D38);
    call(f_00212B58, 0x212D40, r10);
    return tail(frame, f_00230D88);
}
DECOMP_PORT(00212D08, kDiffNoResult)

static void decomp_00212D58(void) {
    Frame frame(0x10);
    Num r6 = call_f(f_002111D0, 0x212D68, -1);
    return tail(frame, f_00212B58, r6);
}
DECOMP_PORT(00212D58, kDiffNoResult)

static void decomp_00212D78(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x212D8C, 0x495D48));
}
DECOMP_PORT(00212D78, 0)

static void decomp_00212D98(void) {
    f32(0x3D1B10) = 1.0733776f;
    return ret(0x3D0000);
}
DECOMP_PORT(00212D98, kDiffNoResult)

// DrawDistanceGetFar
static void decomp_00212DB0(void) {
    return ret_f(f32(0x495D58), 0x490000);
}
DECOMP_PORT(00212DB0, kDiffFloatRet)

static void decomp_00212DC0(void) {
    return ret_f(f32(0x495D58), 0x490000);
}
DECOMP_PORT(00212DC0, kDiffFloatRet)

static void decomp_00212DD0(void) {
    if (i32(0x3D1B0C) == 0) return ret(i32(0x495D64));
    return ret(0);
}
DECOMP_PORT(00212DD0, 0)

// ConfigGetHighDetailCar
static void decomp_00212DF0(void) {
    return ret(i32(0x495D6C));
}
DECOMP_PORT(00212DF0, 0)

static void decomp_00212E00(void) {
    return ret(i32(0x495D5C));
}
DECOMP_PORT(00212E00, 0)

static void decomp_00212E10(void) {
    return ret(i32(0x495D68));
}
DECOMP_PORT(00212E10, 0)

static void decomp_00212E20(void) {
    return ret(i32(0x3D1B0C));
}
DECOMP_PORT(00212E20, 0)

static void decomp_00212E30(void) {
    i32(0x3D1B0C) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00212E30, 0)

static void decomp_00212E40(void) {
    i32(0x3D1B0C) = 1;
    return ret(1);
}
DECOMP_PORT(00212E40, kDiffNoResult)

static void decomp_00212E50(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    if (self != 0) i32(self) = 0;
    return;
}
DECOMP_PORT(00212E50, kDiffNoResult)

static void decomp_00212E60(void) {
    Frame frame(0x50);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v16 = call(f_003A3BC8, 0x212E94, Num(x0 * 255.0f));
    int32_t v21 = call(f_003A3BC8, 0x212EA0, Num(x1 * 255.0f));
    int32_t v26 = call(f_003A3BC8, 0x212EAC, Num(x2 * 255.0f));
    return tail(frame, f_0034FB58, (v26 & 0xFF) | (int32_t)0xFF000000u | (((v21 & 0xFF) * 0x100) | ((v16 & 0xFF) << 0x10)));
}
DECOMP_PORT(00212E60, kDiffNoResult)

static void decomp_00212EE8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002DD8A0, 0x212EF8, self, b);
    return tail(frame, f_00212F18);
}
DECOMP_PORT(00212EE8, kDiffNoResult)

static void decomp_00212F08(void) {
    return tail(f_002DD868);
}
DECOMP_PORT(00212F08, kDiffNoResult)

static void decomp_00212F10(void) {
    return tail(f_002DD780);
}
DECOMP_PORT(00212F10, kDiffNoResult)

static void decomp_00212F18(void) {
    Frame frame(0x30);
    int32_t v40;
    int32_t v8 = 0;
    int32_t v9 = call(f_001120D8, 0x212F3C, 0x406588 /* "info" */, 0);
    if (v9 != 0) {
        if (call_at(i32(i32(v9) + 0xC), 0x212F5C, v9, 0x406590 /* "house_car_frame64" */) != 0) {
            v8 = 1;
        } else if (call_at(i32(i32(v9) + 0xC), 0x212F7C, v9, 0x4065A8 /* "house_car_loc" */) != 0) {
            v40 = v8;
            if (call_at(i32(i32(v9) + 0xC), 0x212F98, v9, 0x4065B8 /* "house_car_or" */) == 0) return tail(frame, f_002E2E80, v40);
            v8 = 1;
        }
    }
    v40 = v8;
    return tail(frame, f_002E2E80, v40);
}
DECOMP_PORT(00212F18, kDiffNoResult)

static void decomp_00212FC0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x212FD4, 0x495D70));
}
DECOMP_PORT(00212FC0, 0)

static void decomp_00212FE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v30;
    int32_t v11 = self * 0x12C + i32(0x495D80) + 0xC;
    int32_t v14 = b;
    if (((b | v11) & 7) == 0) {
        for (;;) {
            uint64_t v22 = u64(v14 + 8);
            uint64_t v23 = u64(v14 + 0x10);
            uint64_t v24 = u64(v14 + 0x18);
            u64(v11) = u64(v14);
            u64(v11 + 8) = v22;
            u64(v11 + 0x10) = v23;
            u64(v11 + 0x18) = v24;
            v14 += 0x20;
            v11 += 0x20;
            if (v14 == b + 0xA0) break;
        }
    } else {
        for (;;) {
            uint64_t v17 = u64(v14 + 8);
            uint64_t v18 = u64(v14 + 0x10);
            uint64_t v19 = u64(v14 + 0x18);
            u64(v11) = u64(v14);
            u64(v11 + 8) = v17;
            u64(v11 + 0x10) = v18;
            u64(v11 + 0x18) = v19;
            v14 += 0x20;
            v11 += 0x20;
            if (v14 == b + 0xA0) break;
        }
    }
    u64(v11) = u64(v14);
    int32_t v27 = i32(b + 4) - 1;
    if (v27 >= 0) {
        v30 = i32(0x495D80);
    } else {
        v27 = i32(i32(0x495D80) + 0x9600) - 1;
        v30 = i32(0x495D80);
    }
    int32_t v32 = i32(b + 0x38);
    int32_t v33 = i32(v30 + 0x9600);
    int32_t v37 = -1 >= v32 - 1 ? v33 - 1 : v32 - 1;
    i32(v30 + (v33 - 1 < v27 ? v33 - 1 : v27) * 4 + 0x9608) = self;
    i32(v30 + (v33 - 1 < v37 ? v33 - 1 : v37) * 4 + 0x9808) = self;
    return ret(v33 - 1);
}
DECOMP_PORT(00212FE0, kDiffNoResult)
