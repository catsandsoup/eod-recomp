// Meshes effects are made of, and the pieces a car loses.
// Files: %s%d.mod, %s.car/lights.val.
// Names it looks up (settings, widgets, parts): EfxVerts, EfxIndices, light, loc, normal, radius, color, seq, info, texture, name, t%d.
// Memory it takes, bytes: "car chunk sys" 5428, "LightSet" 436.
// State: 0x3DBFCC, 0x3DBFD0, 0x3DBF90, 0x3DBF9C, 0x3DBFB8, 0x3DBFA8, 0x3DBF94, 0x3DBF98, 0x3DBFB4, 0x3DBFA0.
// Called by: effects, debris.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"

extern "C" {
void f_00119290(void), f_0012A460(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012F3C8(void);
void f_0012F4F0(void), f_00134D60(void), f_00134DB0(void), f_00211200(void), f_002114B0(void), f_002114D0(void), f_002117E8(void);
void f_002117F0(void), f_002121D0(void), f_002131D0(void), f_00213238(void), f_00213260(void), f_002E8718(void), f_002E87A0(void);
void f_00305750(void), f_00305908(void), f_00305F30(void), f_003063E8(void), f_00306470(void), f_003065A0(void), f_00306660(void);
void f_003066D8(void), f_00306860(void), f_00306950(void), f_00306978(void), f_003071E8(void), f_00307390(void), f_00307800(void);
void f_00308100(void), f_00308288(void), f_0030B118(void), f_00331DF0(void), f_0034B968(void), f_0034BF90(void), f_0034CE78(void);
void f_0034DEC0(void), f_0034DFE0(void), f_0034F700(void), f_0034F710(void), f_0034F760(void), f_0034F888(void), f_0034F8D0(void);
void f_0034FC68(void), f_00351320(void), f_00355290(void), f_00363DE8(void), f_00363F18(void), f_00363F48(void), f_00363FB0(void);
void f_0039BB28(void), f_0039BD68(void), f_0039C750(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A778C(void);
}

using namespace decomp_lang;

// EfxMeshesBegin
static void decomp_003056F8(void) {
    Frame frame(0x10);
    call(f_00305750, 0x305710, 0x3DBF90, 0x20);
    return tail(frame, f_00305750, 0x3DBFA8, 0x20);
}
DECOMP_PORT(003056F8, kDiffNoResult)

// EfxMeshesEnd
static void decomp_00305728(void) {
    Frame frame(0x10);
    call(f_00305908, 0x30573C, 0x3DBFA8);
    return tail(frame, f_00305908, 0x3DBF90);
}
DECOMP_PORT(00305728, kDiffNoResult)

// EfxMeshInit
static void decomp_00305750(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v37;
    int32_t v40;
    int32_t i;
    int32_t v10;
    int32_t v42;
    int32_t v47;
    int32_t v16;
    int32_t v48;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v24;
    int32_t v30;
    v10 = b * 4;
    i32(self + 4) = b;
    i32(self + 8) = call(f_0012E7D0, 0x305780, b * 0x80, 0x421410 /* "EfxVerts" */);
    v16 = 0;
    if (v10 == 0) {
        v30 = i32(self + 4);
    } else {
        v18 = i32(self + 8);
        for (;;) {
            v20 = v16 + 1;
            v21 = 0;
            v22 = v18 + v16 * 0x20;
            for (;;) {
                v24 = v21 + v22;
                i8(v22 + v21) = 0;
                i8(v24 + 1) = 0;
                i8(v24 + 2) = 0;
                i8(v24 + 3) = 0;
                v21 += 0x10;
                i8(v24 + 4) = 0;
                i8(v24 + 5) = 0;
                i8(v24 + 6) = 0;
                i8(v24 + 7) = 0;
                i8(v24 + 8) = 0;
                i8(v24 + 9) = 0;
                i8(v24 + 0xA) = 0;
                i8(v24 + 0xB) = 0;
                i8(v24 + 0xC) = 0;
                i8(v24 + 0xD) = 0;
                i8(v24 + 0xE) = 0;
                i8(v24 + 0xF) = 0;
                if ((uint32_t)v21 >= (uint32_t)0x20) {
                    v16 = v20;
                    if ((uint32_t)v16 < (uint32_t)v10) {
                        v18 = i32(self + 8);
                        break;
                    }
                    v30 = i32(self + 4);
                    goto L305828;
                }
            }
        }
    }
L305828:
    v37 = call(f_0012E7D0, 0x30583C, v30 * 0xC, 0x421420 /* "EfxIndices" */);
    v40 = i32(self + 4);
    i = 0;
    i32(self + 0xC) = v37;
    if (v40 != 0) {
        v42 = v37;
        for (;;) {
            v47 = i * 0xC;
            v48 = (i * 4) & 0xFFFF;
            ++i;
            v37 = v47 + v42;
            i16(v37 + 6) = v48 + 2;
            i16(v37 + 0xA) = v48 + 3;
            i16(v37 + 8) = v48 + 1;
            i16(v37) = v48;
            i16(v37 + 2) = v48 + 1;
            i16(v37 + 4) = v48 + 2;
            if ((uint32_t)i >= (uint32_t)v40) break;
        }
    }
    return ret(v37);
}
DECOMP_PORT(00305750, kDiffNoResult)

// EffectMeshesStaticInit
static void decomp_003058A8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x3058BC, 0x4AE7F0);
    i32(0x3DBF90) = 0;
    i32(0x3DBF9C) = 0;
    i32(0x3DBFB8) = 0x34DB70;
    i32(0x3DBFA8) = 0;
    i32(0x3DBF94) = 0;
    i32(0x3DBF98) = 0;
    i32(0x3DBFB4) = 0;
    i32(0x3DBFA0) = 0x34DB70;
    i32(0x3DBFAC) = 0;
    i32(0x3DBFB0) = 0;
    return ret(0x34DB70);
}
DECOMP_PORT(003058A8, 0)

// EfxMeshFree
static void decomp_00305908(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    i32(self + 4) = 0;
    int32_t v6 = i32(self + 8);
    i32(self) = 0;
    if (v6 != 0) v7 = call(f_0012DC38, 0x305930, v6);
    int32_t v10 = i32(self + 0xC);
    i32(self + 8) = 0;
    if (v10 != 0) v7 = call(f_0012DC38, 0x305944, v10);
    i32(self + 0xC) = 0;
    return ret(v7);
}
DECOMP_PORT(00305908, kDiffNoResult)

// GlassPiecesBegin
static void decomp_00305958(void) {
    Frame frame(0x80);
    int32_t v97;
    int32_t v5 = 0x4AE7F8;
    for (;;) {
        Num chance = call_f(f_0012F3C8, 0x3059B8, 0, Num(-1.0f), Num(1.0f));
        Num r29 = 1.0f - chance * chance;
        Num r30 = sqrt(r29);
        Num chance2 = call_f(f_0012F3C8, 0x3059D4, 0, Num(-r30), r30);
        Num r46 = -1.0f;
        if (0.0f < call_f(f_0012F3C8, 0x3059F4, 0, Num(-1.0f), Num(1.0f))) r46 = 1.0f;
        f32(frame.sp) = chance;
        f32(frame.sp + 4) = chance2;
        int32_t v51 = v5 + 0x34;
        f32(frame.sp + 8) = sqrt(r29 - chance2 * chance2) * r46;
        int32_t v53 = i32(frame.sp + 8);
        u64(v5) = u64(frame.sp);
        i32(v5 + 8) = v53;
        f32(v5 + 0xC) = call_f(f_0012F3C8, 0x305A4C, 0, Num(3.0f), Num(10.0f));
        Num chance3 = call_f(f_0012F3C8, 0x305A60, 0, Num(-1.0f), Num(1.0f));
        Num r68 = 1.0f - chance3 * chance3;
        Num r69 = sqrt(r68);
        Num chance4 = call_f(f_0012F3C8, 0x305A7C, 0, Num(-r69), r69);
        Num r85 = -1.0f;
        if (0.0f < call_f(f_0012F3C8, 0x305A9C, 0, Num(-1.0f), Num(1.0f))) r85 = 1.0f;
        f32(frame.sp) = chance3;
        f32(frame.sp + 4) = chance4;
        f32(frame.sp + 8) = sqrt(r68 - chance4 * chance4) * r85;
        int32_t v92 = i32(frame.sp + 8);
        u64(v5 + 0x34) = u64(frame.sp);
        i32(v5 + 0x3C) = v92;
        v5 += 0x68;
        v97 = v5 < 0x4AE930;
        f32(v51 + 0xC) = call_f(f_0012F3C8, 0x305AF0, 0, Num(3.0f), Num(10.0f));
        if (v97 == 0) return ret(v97);
    }
}
DECOMP_PORT(00305958, kDiffNoResult)

// GlassPiecesUpdate
static void decomp_00305B30(void) {
    Frame frame(0xB0);
    int32_t v82;
    int32_t i = 0;
    int32_t v8 = 0;
    Num r20 = call_f(f_002114D0, 0x305B78);
    for (;;) {
        int32_t v28 = v8 + 0x4AE7F8;
        Num r32 = r20 * f32(v28 + 0xC);
        Num r35 = f32(v28) * r32;
        Num r36 = f32(v28 + 8) * r32;
        Num r37 = f32(v28 + 4) * r32;
        f32(frame.sp) = r35;
        Num r41 = sqrt(r35 * r35 + r37 * r37 + r36 * r36);
        f32(frame.sp + 8) = r36;
        f32(frame.sp + 4) = r37;
        if (!(0.0001f < r41)) {
            f32(v28 + 0x10) = 1.0f;
            f32(v28 + 0x30) = 1.0f;
            i32(v28 + 0x14) = 0;
            i32(v28 + 0x18) = 0;
            i32(v28 + 0x1C) = 0;
            f32(v28 + 0x20) = 1.0f;
            i32(v28 + 0x24) = 0;
            i32(v28 + 0x28) = 0;
            i32(v28 + 0x2C) = 0;
        } else {
            Num r43 = 1.0f / r41;
            Num r45 = r43 * r36;
            Num r46 = r43 * r37;
            Num r47 = r43 * r35;
            Num r50 = call_f(f_0039BD68, 0x305C00, r41);
            Num r55 = call_f(f_0039BB28, 0x305C0C, r41);
            Num r56 = 1.0f - r55;
            Num r61 = r56 * r47;
            Num r64 = r61 * r45;
            Num r65 = r61 * r46;
            Num r66 = r50 * r45;
            Num r67 = r50 * r46;
            Num r70 = r50 * r47;
            Num r71 = r56 * r46 * r45;
            f32(v28 + 0x10) = r56 * (r47 * r47) + r55;
            f32(v28 + 0x14) = r65 + r66;
            f32(v28 + 0x18) = r64 - r67;
            f32(v28 + 0x1C) = r65 - r66;
            f32(v28 + 0x24) = r71 + r70;
            f32(v28 + 0x20) = r56 * (r46 * r46) + r55;
            f32(v28 + 0x28) = r64 + r67;
            f32(v28 + 0x2C) = r71 - r70;
            f32(v28 + 0x30) = r56 * (r45 * r45) + r55;
        }
        ++i;
        v82 = i < 6;
        v8 += 0x34;
        if (v82 == 0) return ret(v82);
    }
}
DECOMP_PORT(00305B30, kDiffNoResult)

// CarChunkSystemDestroy
static void decomp_00305D10(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4214B8;
    call(f_00306470, 0x305D38, self);
    call(f_00306660, 0x305D40, self);
    return tail(frame, f_00306950, self, b);
}
DECOMP_PORT(00305D10, 0)

// CarChunkSystemStep
static void decomp_00305D60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    if (abs(call_f(f_002114B0, 0x305D74)) <= 1.1920929e-07f) return ret(1);
    call(f_00305F30, 0x305DA8, self);
    return tail(frame, f_003063E8, self);
}
DECOMP_PORT(00305D60, 0)

// CarChunkSystemAdd
static void decomp_00305DC8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v19 = i32(self + 0x1530);
    int32_t v20 = v19 < 0x40;
    if (v20 != 0) {
        int32_t v30 = self + v19 * 0x4C + 0x230;
        int32_t roll = call(f_0012F4F0, 0x305E2C, 0, 6);
        int32_t v42 = i32(b + 8);
        u64(v30 + 0x24) = u64(b);
        i32(v30 + 0x2C) = v42;
        int32_t v45 = roll * 0x34 + 0x4AE808;
        uint64_t v47 = u64(v45 + 8);
        uint64_t v48 = u64(v45 + 0x10);
        uint64_t v49 = u64(v45 + 0x18);
        u64(v30) = u64(v45);
        u64(v30 + 8) = v47;
        u64(v30 + 0x10) = v48;
        u64(v30 + 0x18) = v49;
        i32(v30 + 0x20) = i32(v45 + 0x20);
        int32_t v52 = i32(c + 8);
        u64(v30 + 0x30) = u64(c);
        i32(v30 + 0x38) = v52;
        i16(v30 + 0x40) = (int16_t)d;
        i32(v30 + 0x3C) = 0;
        int32_t v53 = i32(self + 0x22C);
        i32(v30 + 0x44) = 2;
        int32_t roll2 = call(f_0012F4F0, 0x305ED8, 0, v53);
        i8(v30 + 0x49) = e;
        i8(v30 + 0x4A) = roll;
        i8(v30 + 0x48) = roll2;
        i8(v30 + 0x4B) = call(f_0012F4F0, 0x305EF0, 0, 0x20) == 0;
        v20 = i32(self + 0x1530) + 1;
        i32(self + 0x1530) = v20;
    }
    return ret(v20);
}
DECOMP_PORT(00305DC8, 0)

// CarChunkUpdateAll
static void decomp_00305F30(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    int32_t v7;
    int32_t i;
    int32_t v139;
    int32_t v12;
    Num r141;
    int32_t v14;
    Num r27;
    Num r159;
    int32_t v36;
    int32_t v166;
    Num r43;
    int32_t v173;
    int32_t v174;
    uint64_t v176;
    uint64_t v177;
    uint64_t v178;
    Num r51;
    Num r52;
    int32_t v181;
    int32_t v183;
    Num r56;
    int32_t v58;
    int32_t v59;
    int32_t v61;
    int32_t v62;
    int32_t v81;
    Num r84;
    Num r86;
    Num r88;
    Num r89;
    Num r91;
    Num r92;
    Num r93;
    Num r94;
    Num r95;
    Num r98;
    Num r100;
    Num r101;
    Num r102;
    Num r104;
    Num r107;
    Num r117;
    v7 = 0;
    i = 0;
    v12 = self + 0x230;
    v14 = v12;
    call(f_002114D0, 0x305F84);
    r27 = call_f(f_002114B0, 0x305F8C);
    call(f_002117E8, 0x305FA4, i32(0x3DBFBC), i32(0x3DBFC0));
    v36 = i32(self + 0x1530);
    if (v36 > 0) {
        for (;;) {
            r43 = f32(v12 + 0x3C);
            if (r43 < 0.0f) {
                ++v7;
            } else {
                if (15.0f <= r43) {
                    ++v7;
                } else {
                    r51 = r43 + r27;
                    r52 = f32(v12 + 0x34);
                    r56 = f32(v12 + 0x38);
                    f32(frame.sp) = f32(v12 + 0x30);
                    f32(frame.sp + 8) = r56;
                    v58 = i16(v12 + 0x40);
                    v59 = i32(v12 + 0x44);
                    f32(frame.sp + 4) = r52 - r27 * 9.81f;
                    v61 = i32(v12 + 0x2C);
                    u64(frame.sp + 0x10) = u64(v12 + 0x24);
                    i32(frame.sp + 0x18) = v61;
                    i16(frame.sp + 0x40) = v58;
                    v62 = u8(v12 + 0x4A);
                    if (v59 != 2) {
                        r141 = f32(frame.sp);
                        if (v59 != 3) {
                            if (!(r51 < 5.5f)) {
                                ++v7;
                                goto L306370;
                            }
                            r159 = f32(frame.sp + 0x14);
                            if (2.0f < r51) f32(frame.sp + 0x14) = r159 - r27 * 0.0508f;
                            i32(frame.sp) = 0;
                            i32(frame.sp + 4) = 0;
                            i32(frame.sp + 8) = 0;
                        } else {
                            f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + r141 * r27;
                            f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + f32(frame.sp + 4) * r27;
                            f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + f32(frame.sp + 8) * r27;
                        }
                    } else {
                        f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + f32(frame.sp) * r27;
                        f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + f32(frame.sp + 4) * r27;
                        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + f32(frame.sp + 8) * r27;
                        u64(frame.sp + 0x20) = u64(frame.sp + 0x10);
                        i32(frame.sp + 0x28) = i32(frame.sp + 0x18);
                        i32(frame.sp + 0x30) = 0;
                        f32(frame.sp + 0x34) = 1.0f;
                        i32(frame.sp + 0x38) = 0;
                        i32(frame.sp + 0x60) = 0;
                        v81 = call(f_002121D0, 0x3060D0, frame.sp + 0x40, frame.sp + 0x20, frame.sp + 0x30, frame.sp + 0x60);
                        r84 = f32(frame.sp + 0x10);
                        if (v81 == 0) {
                            v59 = 3;
                        } else {
                            r86 = f32(frame.sp + 0x14);
                            r88 = r84 - f32(frame.sp + 0x20);
                            r89 = f32(frame.sp + 0x18);
                            r91 = r86 - f32(frame.sp + 0x24);
                            r92 = f32(frame.sp + 0x30);
                            r93 = r89 - f32(frame.sp + 0x28);
                            r94 = f32(frame.sp + 0x34);
                            r95 = f32(frame.sp + 0x38);
                            r98 = r88 * r92 + r91 * r94 + r93 * r95;
                            f32(frame.sp + 0x50) = r88;
                            f32(frame.sp + 0x54) = r91;
                            f32(frame.sp + 0x58) = r93;
                            if (!(r98 < 0.0f)) {
                                v139 = v59 - 2;
                                goto L3062A0;
                            }
                            r100 = f32(frame.sp);
                            r101 = -r98;
                            r102 = f32(frame.sp + 4);
                            r104 = f32(frame.sp + 8);
                            r107 = r100 * r92 + r102 * r94 + r104 * r95;
                            r117 = abs(r107) * 0.4f - r107;
                            f32(frame.sp + 0x10) = r84 + r92 * r101;
                            f32(frame.sp + 0x18) = r89 + r95 * r101;
                            f32(frame.sp + 0x14) = r86 + r94 * r101;
                            f32(frame.sp + 8) = r104 + r95 * r117;
                            f32(frame.sp) = r100 + r92 * r117;
                            f32(frame.sp + 4) = r102 + r94 * r117;
                            v62 = call(f_002E8718, 0x3061BC, 6) & 0xFF;
                            if (f32(frame.sp + 4) < 0.2f) {
                                r51 = 0.0f;
                                v59 = 1;
                            }
                        }
                    }
                    v139 = v59 - 2;
L3062A0:
                    v166 = i32(frame.sp + 0x18);
                    u64(v14 + 0x24) = u64(frame.sp + 0x10);
                    i32(v14 + 0x2C) = v166;
                    if ((uint32_t)v139 >= (uint32_t)2) {
                        v173 = v12;
                    } else {
                        v173 = v62 * 0x34 + 0x4AE808;
                    }
                    v174 = u16(frame.sp + 0x40);
                    ++i;
                    v176 = u64(v173 + 8);
                    v177 = u64(v173 + 0x10);
                    v178 = u64(v173 + 0x18);
                    u64(v14) = u64(v173);
                    u64(v14 + 8) = v176;
                    u64(v14 + 0x10) = v177;
                    u64(v14 + 0x18) = v178;
                    i32(v14 + 0x20) = i32(v173 + 0x20);
                    v181 = i32(frame.sp + 8);
                    u64(v14 + 0x30) = u64(frame.sp);
                    i32(v14 + 0x38) = v181;
                    f32(v14 + 0x3C) = r51;
                    i16(v14 + 0x40) = v174;
                    i32(v14 + 0x44) = v59;
                    i8(v14 + 0x48) = u8(v12 + 0x48);
                    v183 = u8(v12 + 0x49);
                    i8(v14 + 0x4A) = v62;
                    i8(v14 + 0x49) = v183;
                    i8(v14 + 0x4B) = u8(v12 + 0x4B);
                    v14 += 0x4C;
                    v36 = i32(self + 0x1530);
                    ++v7;
                }
            }
L306370:
            v12 += 0x4C;
            if (v7 >= v36) break;
        }
    }
    i32(self + 0x1530) = i;
    return ret(call(f_002117F0, 0x306384));
}
DECOMP_PORT(00305F30, kDiffNoResult)

// EffectMeshesStaticInit2
static void decomp_003063C8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x3063DC, 0x4AE930));
}
DECOMP_PORT(003063C8, 0)

// CarChunkReset
static void decomp_003063E8(void) {
    Frame frame(0x60);
    int32_t v21 = result();
    const int32_t self = arg(0);
    int32_t v10 = i32(self + 0x1530);
    int32_t i = 0;
    if (v10 > 0) {
        int32_t v12 = self + 0x260;
        int32_t v13 = self + 0x254;
        int32_t v14 = self + 0x230;
        for (;;) {
            int32_t v16 = v13;
            if (u8(v14 + 0x4B) != 0) {
                call(f_0030B118, 0x306434, v16, v12);
                v10 = i32(self + 0x1530);
            }
            ++i;
            v12 += 0x4C;
            v13 += 0x4C;
            v21 = i < v10;
            v14 += 0x4C;
            if (v21 == 0) break;
        }
    }
    return ret(v21);
}
DECOMP_PORT(003063E8, 0)

// CarChunkFreeTextures
static void decomp_00306470(void) {
    Frame frame(0x40);
    int32_t v11 = result();
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v35;
    int32_t v38;
    int32_t v14;
    int32_t v17;
    int32_t v20;
    int32_t v23;
    int32_t v26;
    int32_t v29;
    int32_t v4 = 0x81;
    int32_t v9 = self + 4;
    for (;;) {
        int32_t v10 = i32(v9);
        if (v10 == -1) {
            v14 = i32(v9 + 4);
        } else {
            v11 = call(f_00351320, 0x3064A4, v10);
            i32(v9) = -1;
            v14 = i32(v9 + 4);
        }
        if (v14 == -1) {
            v17 = i32(v9 + 8);
        } else {
            v11 = call(f_00351320, 0x3064BC, v14);
            i32(v9 + 4) = -1;
            v17 = i32(v9 + 8);
        }
        if (v17 == -1) {
            v20 = i32(v9 + 0xC);
        } else {
            v11 = call(f_00351320, 0x3064D4, v17);
            i32(v9 + 8) = -1;
            v20 = i32(v9 + 0xC);
        }
        if (v20 == -1) {
            v23 = i32(v9 + 0x10);
        } else {
            v11 = call(f_00351320, 0x3064EC, v20);
            i32(v9 + 0xC) = -1;
            v23 = i32(v9 + 0x10);
        }
        if (v23 == -1) {
            v26 = i32(v9 + 0x14);
        } else {
            v11 = call(f_00351320, 0x306504, v23);
            i32(v9 + 0x10) = -1;
            v26 = i32(v9 + 0x14);
        }
        if (v26 == -1) {
            v29 = i32(v9 + 0x18);
        } else {
            v11 = call(f_00351320, 0x30651C, v26);
            i32(v9 + 0x14) = -1;
            v29 = i32(v9 + 0x18);
        }
        if (v29 == -1) {
            v32 = i32(v9 + 0x1C);
        } else {
            v11 = call(f_00351320, 0x306534, v29);
            i32(v9 + 0x18) = -1;
            v32 = i32(v9 + 0x1C);
        }
        if (v32 == -1) {
            v35 = i32(v9 + 0x20);
        } else {
            v11 = call(f_00351320, 0x30654C, v32);
            i32(v9 + 0x1C) = -1;
            v35 = i32(v9 + 0x20);
        }
        if (v35 == -1) {
            v38 = i32(v9 + 0x24);
        } else {
            v11 = call(f_00351320, 0x306564, v35);
            i32(v9 + 0x20) = -1;
            v38 = i32(v9 + 0x24);
        }
        v4 -= 0xA;
        if (v38 != -1) {
            v11 = call(f_00351320, 0x30657C, v38);
            i32(v9 + 0x24) = -1;
        }
        v9 += 0x28;
        if (v4 < 0) return ret(v11);
    }
}
DECOMP_PORT(00306470, kDiffNoResult)

// CarChunkLoadTextures
static void decomp_003065A0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v7 = self + 4;
    int32_t v9 = 0;
    for (;;) {
        v15 = v9 < 0x82;
        if (v9 >= call(f_002E87A0, 0x3065F8)) break;
        v15 = v9 < 0x82;
        if (v9 >= call(f_00213260, 0x30660C)) break;
        int32_t v22 = call(f_00213238, 0x3065D0, v9);
        ++v9;
        int32_t v26 = call(f_0012A460, 0x3065DC, i32(v22 + 0x120));
        i32(v7) = call(f_00355290, 0x3065E8, v26 + 0x28, 0);
        v7 += 4;
    }
    if (v15 != 0) {
        for (;;) {
            v15 = self + v9 * 4 + 4;
            ++v9;
            i32(v15) = -1;
            if (v9 >= 0x82) break;
        }
    }
    return ret(v15);
}
DECOMP_PORT(003065A0, kDiffNoResult)

// CarChunkFreeModels
static void decomp_00306660(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = i32(self + 0x22C);
    int32_t i = 0;
    if (v9 > 0) {
        int32_t v12 = i * 4;
        for (;;) {
            int32_t v13 = self + v12 + 0x20C;
            ++i;
            call(f_0034B968, 0x3066A0, i32(v13));
            i32(v13) = -1;
            v9 = i < i32(self + 0x22C);
            v12 = i * 4;
            if (v9 == 0) break;
        }
    }
    return ret(v9);
}
DECOMP_PORT(00306660, kDiffNoResult)

// CarChunkLoadModels
static void decomp_003066D8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15;
    i32(self + 0x22C) = 0;
    for (;;) {
        v15 = i32(self + 0x22C);
        int32_t v17 = v15 + 1;
        if (v15 >= 8) break;
        call(f_003A7068, 0x306730, frame.sp, 0x4214A8 /* "%s%d.mod" */, b, v17);
        int32_t v25 = call(f_0034CE78, 0x306738, frame.sp);
        if (v25 == -1) {
            v15 = i32(self + 0x22C);
            break;
        }
        i32(self + i32(self + 0x22C) * 4 + 0x20C) = v25;
        i32(self + 0x22C) = i32(self + 0x22C) + 1;
    }
    int32_t v34 = v15;
    int32_t v35 = v34 < 8;
    if (v35 != 0) {
        for (;;) {
            v35 = self + v34 * 4 + 0x20C;
            ++v34;
            i32(v35) = -1;
            if (v34 >= 8) break;
        }
    }
    return ret(v35);
}
DECOMP_PORT(003066D8, kDiffNoResult)

// CarChunkSystemDraw
static void decomp_003067B8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = i32(self + 0x1530);
    int32_t i = 0;
    if (v9 > 0) {
        v9 = 0x4C;
        for (;;) {
            int32_t v15 = i * v9;
            ++i;
            int32_t v17 = self + v15 + 0x230;
            call(f_0034BF90, 0x306828, i32(self + u8(v17 + 0x48) * 4 + 0x20C), v17, i32(self + u8(v17 + 0x49) * 4 + 4));
            v9 = 0x4C;
            if (i >= i32(self + 0x1530)) break;
        }
    }
    return ret(v9);
}
DECOMP_PORT(003067B8, 0)

// CarChunkSystemClear
static void decomp_00306858(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x1530) = 0;
    return;
}
DECOMP_PORT(00306858, 0)

// CarChunkSystemInit
static void decomp_00306860(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4214B8;
    int32_t v10 = 0x1F;
    for (;;) {
        v10 -= 0x20;
        if (v10 == -1) {
            call(f_003066D8, 0x3068AC, self, b);
            call(f_003065A0, 0x3068B4, self);
            i32(self + 0x1530) = 0;
            return ret(self);
        }
    }
}
DECOMP_PORT(00306860, 0)

// ChunkSystemMake
static void decomp_003068D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    if (self != 0) {
        call(f_00331DF0, 0x30691C, 0x421450 /* "chunk: invalid chunk type %d" */, self);
        v16 = 0;
    } else {
        int32_t v11 = call(f_0012E870, 0x3068F8, 0x1534, 0x421440 /* "car chunk sys" */);
        v16 = call(f_00306860, 0x306904, v11, b);
    }
    return ret(v16);
}
DECOMP_PORT(003068D0, 0)

// ChunksReset
static void decomp_00306930(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00306930, kDiffNoResult)

// ChunksEnd
static void decomp_00306938(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00306938, kDiffNoResult)

// ChunkKindIsCar
static void decomp_00306940(void) {
    const int32_t b = arg(1);
    return ret((uint32_t)(b - 2) < (uint32_t)2);
}
DECOMP_PORT(00306940, 0)

// ChunkSystemDestroy
static void decomp_00306950(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4214D8;
    if ((b & 1) == 0) return ret(0x4214D8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00306950, 0)

// CarLightsRead
static void decomp_00306978(void) {
    Frame frame(0x140);
    int32_t v260;
    int32_t v10;
    int32_t v267;
    Num chance;
    int32_t v271;
    int32_t v272;
    int32_t v273;
    int32_t v274;
    int32_t v276;
    Num r277;
    int32_t v278;
    Num r279;
    Num r281;
    int32_t v285;
    int32_t v30;
    Num r291;
    int32_t v37;
    int32_t v294;
    int32_t v303;
    int32_t v48;
    int32_t v306;
    int32_t v308;
    int32_t v309;
    int32_t v61;
    int32_t v62;
    int32_t v321;
    int32_t v329;
    int32_t v82;
    int32_t v338;
    int32_t v85;
    int32_t v88;
    int32_t v344;
    int32_t v90;
    int32_t v91;
    int32_t v95;
    int32_t v353;
    int32_t v109;
    int32_t v113;
    int32_t v366;
    int32_t v115;
    int32_t v368;
    int32_t v372;
    int32_t v128;
    int32_t v130;
    int32_t v135;
    Num r395;
    int32_t v398;
    int32_t v143;
    int32_t v151;
    int32_t v158;
    Num r416;
    int32_t i;
    uint64_t v167;
    int32_t v168;
    int32_t v419;
    int32_t v180;
    Num r437;
    int32_t v440;
    int32_t v194;
    int32_t v197;
    int32_t v199;
    Num r458;
    int32_t v460;
    uint64_t v211;
    int32_t v469;
    int32_t v221;
    int32_t v484;
    uint64_t v234;
    uint64_t v237;
    int32_t v242;
    int32_t v252;
    v10 = 0;
    call(f_003A5FD0, 0x3069C8, 0x3DBFD8, 0, 0x50);
    car_lights::clear_extra_sets();
    i32(frame.sp + 0x74) = frame.sp + 0x60;
    car_lights::set_count() = 0;
    for (;;) {
        v30 = car_lights::set_count() < car_lights::kMaxSets;
        if (v30 == 0) break;
        v30 = v10 < call(f_00213260, 0x3071A4);
        if (v30 == 0) break;
        v37 = call(f_002131D0, 0x3069F0, v10);
        call(f_003A7068, 0x306A04, frame.sp, 0x4215C8 /* "%s.car/lights.val" */, v37 + 0xF8);
        v48 = call(f_00134DB0, 0x306A0C, frame.sp);
        if (v48 == 0) {
            i32(frame.sp + 0x78) = v10 + 1;
            v10 = i32(frame.sp + 0x78);
        } else {
            v61 = 0;
            i32(frame.sp + 0x70) = car_lights::set_count() * 8 + 0x3DBFD8;
            v62 = call(f_0012E870, 0x306A44, 0x1B4, 0x4215E0 /* "LightSet" */);
            i32(v62 + 0x1A0) = 0;
            i32(v62 + 0x1A4) = -1;
            i32(v62 + 0x1B0) = 0;
            i32(frame.sp + 0x78) = v10 + 1;
            i32(frame.sp + 0x7C) = v10 * 4;
L306CEC:
            for (;;) {
                if (call_at(i32(i32(v48) + 0xC), 0x306D00, v48, v61) == 0) {
                    v82 = call(f_0012E7D0, 0x306D20, (i32(v62 + 0x1B0) * 0x40) | 0x10, 0x421598 /* "LightSet:tab" */);
                    v85 = i32(v62 + 0x1B0);
                    i32(v82) = v85;
                    v88 = v85 - 1;
                    if (v85 != 0) {
                        v90 = ~v88 & 3;
                        v91 = v82 + 0x40;
                        if (v90 != 0) {
                            if (v90 < 3) {
                                v95 = v91;
                                if (v90 < 2) {
                                    v88 = v85 - 2;
                                    call(f_00308288, 0x306D64, v95);
                                    i32(v91 - 4) = 0;
                                    i32(v91 + 0xC) = 0;
                                    v91 = v82 + 0x80;
                                }
                                --v88;
                                call(f_00308288, 0x306D7C, v91);
                                i32(v91 + 0xC) = 0;
                                i32(v91 - 4) = 0;
                                v91 += 0x40;
                            }
                            --v88;
                            call(f_00308288, 0x306D94, v91);
                            i32(v91 + 0xC) = 0;
                            i32(v91 - 4) = 0;
                            v91 += 0x40;
                            if (v88 == -1) goto L306E04;
                        }
                        for (;;) {
                            v109 = v91 + 0x40;
                            call(f_00308288, 0x306DB4, v91);
                            v113 = v91 + 0x80;
                            i32(v91 + 0xC) = 0;
                            i32(v91 - 4) = 0;
                            v115 = v91 + 0xC0;
                            v91 += 0x100;
                            v88 -= 4;
                            call(f_00308288, 0x306DD4, v109);
                            i32(v109 - 4) = 0;
                            i32(v109 + 0xC) = 0;
                            call(f_00308288, 0x306DE4, v113);
                            i32(v113 - 4) = 0;
                            i32(v113 + 0xC) = 0;
                            call(f_00308288, 0x306DF4, v115);
                            i32(v115 - 4) = 0;
                            i32(v115 + 0xC) = 0;
                            if (v88 == -1) break;
                        }
                    }
L306E04:
                    i32(v62 + 0x1AC) = v82 + 0x10;
                    v128 = 0;
                    i32(v62 + 0x1B0) = 0;
                    if (v61 > 0) {
                        v130 = i32(v48);
                        for (;;) {
                            v135 = call_at(i32(v130 + 0xC), 0x306E30, v48, v128);
                            v143 = call_at(i32(i32(v135) + 8), 0x306E44, v135);
                            if (call(f_003A72D8, 0x306E50, v143, 0x421558 /* "light" */) != 0) {
                                ++v128;
                            } else {
                                v151 = i32(v62 + 0x1B0);
                                v158 = v151 * 0x40 + i32(v62 + 0x1AC);
                                i32(v62 + 0x1B0) = v151 + 1;
                                i = 0;
                                call_at(i32(i32(v135) + 0x34), 0x306E90, frame.sp + 0x30, v135, 0x421530 /* "loc" */);
                                v167 = u64(frame.sp + 0x30);
                                v168 = i32(frame.sp + 0x38);
                                u64(v158 + 0x10) = v167;
                                i32(v158 + 0x18) = v168;
                                call_at(i32(i32(v135) + 0x34), 0x306EC4, frame.sp + 0x30, v135, 0x421538 /* "normal" */, kKeep, v167, v168);
                                v180 = i32(frame.sp + 0x38);
                                u64(v158 + 0x1C) = u64(frame.sp + 0x30);
                                i32(v158 + 0x24) = v180;
                                f32(v158 + 0x28) = call_f_at(i32(i32(v135) + 0x24), 0x306EF4, v135, 0x421540 /* "radius" */);
                                v194 = i32(frame.sp + 0x74);
                                f32(frame.sp + 0x60) = 1.0f;
                                f32(v194 + 8) = 1.0f;
                                v197 = i32(v135);
                                f32(v194 + 4) = 1.0f;
                                v199 = i32(frame.sp + 0x68);
                                u64(frame.sp + 0x50) = u64(frame.sp + 0x60);
                                i32(frame.sp + 0x58) = v199;
                                call_at(i32(v197 + 0x38), 0x306F48, frame.sp + 0x40, v135, 0x421548 /* "color" */, frame.sp + 0x50, v199, v194, 0x420000 /* "Allocated:" */);
                                u64(frame.sp + 0x30) = u64(frame.sp + 0x40);
                                i32(frame.sp + 0x38) = i32(frame.sp + 0x48);
                                v211 = (uint64_t)((int64_t)0xFF00 << 0x18);
                                v221 = i32(i32(v135) + 0x14);
                                v234 = (uint64_t)((int64_t)(to_int(max(0.0f, min(f32(frame.sp + 0x34) * 255.0f, 255.0f))) & 0xFC) << 0x20);
                                v237 = (to_int(max(0.0f, min(f32(frame.sp + 0x30) * 255.0f, 255.0f))) & 0xFC) | v234;
                                q128(v158) = words_right(low_halves((to_int(max(0.0f, min(f32(frame.sp + 0x38) * 255.0f, 255.0f))) & 0xFF) | v211, v237), 1);
                                v242 = call_at(v221, 0x306FEC, v135, 0x421550 /* "seq" */, v234, v237, v211, 0x420000 /* "Allocated:" */);
                                ++v128;
                                if (i32(v62 + 0x1A0) <= 0) {
                                    v260 = 0;
                                } else {
                                    for (;;) {
                                        v252 = i * 0x34 + v62;
                                        ++i;
                                        if (call(f_003A72D8, 0x307014, v252, v242) == 0) {
                                            v260 = v252;
                                            break;
                                        }
                                        if (i >= i32(v62 + 0x1A0)) {
                                            v260 = 0;
                                            break;
                                        }
                                    }
                                }
                                i32(v158 + 0x3C) = v260;
                                i32(v158 + 0x2C) = 1;
                            }
                            if (v128 >= v61) break;
                            v130 = i32(v48);
                        }
                    }
                    v267 = 0;
                    chance = call_f(f_0012F3C8, 0x307070, 0, Num(0.0f), Num(20.0f));
                    v271 = i32(v62 + 0x1B0);
                    f32(v62 + 0x1A8) = chance;
                    if (v271 > 0) {
                        v272 = i32(v62 + 0x1AC);
                        v273 = v267 * 0x40;
                        for (;;) {
                            v274 = v273 + v272;
                            v276 = i32(v274 + 0x3C);
                            r277 = f32(v62 + 0x1A8);
                            if (v276 == 0) {
                                ++v267;
                            } else {
                                v278 = i32(v274 + 0x34);
                                r279 = f32(v274 + 0x38);
                                r281 = r277 - r279;
                                ++v267;
                                if (f32(v276 + v278 * 4 + 0x10) < r281) {
                                    v285 = v278 + 1;
                                    for (;;) {
                                        i32(v274 + 0x34) = v285;
                                        r291 = f32(v276 + v278 * 4 + 0x10);
                                        v294 = modulo(v285, i32(v276 + 0x30));
                                        i32(v274 + 0x30) = i32(v274 + 0x30) ^ 1;
                                        r279 += r291;
                                        r281 -= r291;
                                        f32(v274 + 0x38) = r279;
                                        v278 = v294;
                                        i32(v274 + 0x34) = v294;
                                        v285 = v278 + 1;
                                        if (!(f32(v276 + v278 * 4 + 0x10) < r281)) {
                                            v271 = i32(v62 + 0x1B0);
                                            break;
                                        }
                                    }
                                }
                            }
                            v273 = v267 * 0x40;
                            if (v267 >= v271) break;
                        }
                    }
                    v303 = i32(frame.sp + 0x7C);
                    v306 = car_lights::set_count();
                    v308 = i32(frame.sp + 0x70);
                    v309 = visual_car(v303 + 0x3D1C90);
                    car_lights::set_count() = v306 + 1;
                    car_lights::set_set_entry(v306, v62, v309);
                    (void)v308;
                    call(f_00134D60, 0x307174, v48);
                    v10 = i32(frame.sp + 0x78);
                    break;
                }
                v321 = call_at(i32(i32(v48) + 0xC), 0x306A84, v48, v61);
                v329 = call_at(i32(i32(v321) + 8), 0x306A98, v321);
                if (call(f_003A72D8, 0x306AA4, v329, 0x421558 /* "light" */) != 0) {
                    v344 = call_at(i32(i32(v321) + 8), 0x306ACC, v321);
                    if (call(f_003A72D8, 0x306ADC, v344, 0x421550 /* "seq" */) != 0) {
                        v469 = call_at(i32(i32(v321) + 8), 0x306CA0, v321);
                        v338 = v61 + 1;
                        if (call(f_003A72D8, 0x306CB0, v469, 0x421560 /* "info" */) == 0) {
                            v484 = call_at(i32(i32(v321) + 0x14), 0x306CD0, v321, 0x421590 /* "texture" */);
                            i32(v62 + 0x1A4) = call(f_00355290, 0x306CDC, v484, 0);
                        }
                    } else {
                        v353 = i32(v62 + 0x1A0);
                        if ((uint32_t)v353 >= (uint32_t)8) {
                            v338 = v61 + 1;
                        } else {
                            i32(v62 + 0x1A0) = v353 + 1;
                            v338 = v61 + 1;
                            v366 = 0;
                            v368 = v353 * 0x34 + v62;
                            v372 = call_at(i32(i32(v321) + 0x14), 0x306B30, v321, 0x421520 /* "name" */);
                            call(f_003A778C, 0x306B3C, v368, v372);
                            i32(v368 + 0x30) = 0;
                            for (;;) {
                                call(f_003A7068, 0x306B50, frame.sp + 0x20, 0x421528 /* "t%d" */, v366);
                                r395 = call_f_at(i32(i32(v321) + 0x28), 0x306B6C, v321, frame.sp + 0x20, Num(-1.0f));
                                if (!(0.0f <= r395)) break;
                                v398 = i32(v368 + 0x30);
                                f32(v368 + v398 * 4 + 0x10) = r395;
                                i32(v368 + 0x30) = v398 + 1;
                                call(f_003A7068, 0x306BA0, frame.sp + 0x20, 0x421528 /* "t%d" */, v366 + 1);
                                r416 = call_f_at(i32(i32(v321) + 0x28), 0x306BBC, v321, frame.sp + 0x20, Num(-1.0f));
                                if (!(0.0f <= r416)) break;
                                v419 = i32(v368 + 0x30);
                                f32(v368 + v419 * 4 + 0x10) = r416;
                                i32(v368 + 0x30) = v419 + 1;
                                call(f_003A7068, 0x306BF0, frame.sp + 0x20, 0x421528 /* "t%d" */, v366 + 2);
                                r437 = call_f_at(i32(i32(v321) + 0x28), 0x306C0C, v321, frame.sp + 0x20, Num(-1.0f));
                                if (!(0.0f <= r437)) break;
                                v440 = i32(v368 + 0x30);
                                f32(v368 + v440 * 4 + 0x10) = r437;
                                i32(v368 + 0x30) = v440 + 1;
                                call(f_003A7068, 0x306C40, frame.sp + 0x20, 0x421528 /* "t%d" */, v366 + 3);
                                r458 = call_f_at(i32(i32(v321) + 0x28), 0x306C5C, v321, frame.sp + 0x20, Num(-1.0f));
                                v366 += 4;
                                if (!(0.0f <= r458)) break;
                                v460 = i32(v368 + 0x30);
                                f32(v368 + v460 * 4 + 0x10) = r458;
                                i32(v368 + 0x30) = v460 + 1;
                                if ((uint32_t)v366 >= (uint32_t)8) {
                                    v61 = v338;
                                    goto L306CEC;
                                }
                            }
                        }
                    }
                } else {
                    v338 = v61 + 1;
                    i32(v62 + 0x1B0) = i32(v62 + 0x1B0) + 1;
                }
                v61 = v338;
            }
        }
    }
    return ret(v30);
}
DECOMP_PORT(00306978, kDiffNoResult)

// CarLightsUpdate
static void decomp_003071E8(void) {
    Frame frame(0x50);
    int32_t v5;
    int32_t v6;
    int32_t v13;
    int32_t i;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    Num r30;
    Num r31;
    int32_t v32;
    int32_t v33;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    Num r42;
    Num r45;
    int32_t v48;
    Num r54;
    int32_t v57;
    v5 = car_lights::set_count();
    v6 = 0;
    if (v5 > 0) {
        v5 = 0x3DBFD8;
        for (;;) {
            v13 = car_lights::get_set_ptr(v6);
            if (!(call_f(f_002114B0, 0x307228) < 0.0f)) {
                ++v6;
            } else {
                i = 0;
                if (i32(v13 + 0x1B0) <= 0) {
                    ++v6;
                } else {
                    v21 = i32(v13 + 0x1AC);
                    ++v6;
                    v22 = i * 0x40;
                    for (;;) {
                        v23 = v22 + v21;
                        ++i;
                        i32(v23 + 0x30) = 0;
                        i32(v23 + 0x34) = 0;
                        i32(v23 + 0x38) = 0;
                        v22 = i * 0x40;
                        if (i >= i32(v13 + 0x1B0)) break;
                    }
                }
            }
            r30 = call_f(f_002114D0, 0x307294);
            r31 = f32(v13 + 0x1A8);
            v32 = 0;
            v33 = i32(v13 + 0x1B0);
            if (v33 > 0) {
                v35 = i32(v13 + 0x1AC);
                v36 = v32 * 0x40;
                for (;;) {
                    v37 = v36 + v35;
                    v39 = i32(v37 + 0x3C);
                    v40 = v32 + 1;
                    if (v39 != 0) {
                        v41 = i32(v37 + 0x34);
                        r42 = f32(v37 + 0x38);
                        r45 = r30 + r31 - r42;
                        v32 = v40;
                        if (!(f32(v39 + v41 * 4 + 0x10) < r45)) goto L307354;
                        v48 = v41 + 1;
                        for (;;) {
                            i32(v37 + 0x34) = v48;
                            r54 = f32(v39 + v41 * 4 + 0x10);
                            v57 = modulo(v48, i32(v39 + 0x30));
                            i32(v37 + 0x30) = i32(v37 + 0x30) ^ 1;
                            r42 += r54;
                            r45 -= r54;
                            f32(v37 + 0x38) = r42;
                            v41 = v57;
                            i32(v37 + 0x34) = v57;
                            v48 = v41 + 1;
                            if (!(f32(v39 + v41 * 4 + 0x10) < r45)) {
                                v33 = i32(v13 + 0x1B0);
                                break;
                            }
                        }
                    }
                    v32 = v40;
L307354:
                    v36 = v32 * 0x40;
                    if (v32 >= v33) break;
                }
            }
            v5 = 0x3DBFD8;
            if (v6 >= car_lights::set_count()) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(003071E8, kDiffNoResult)

// CarLightsDraw
static void decomp_00307390(void) {
    Frame frame(0xC0);
    int32_t v6;
    int32_t v29;
    int32_t v32;
    int32_t v36;
    int32_t v45;
    int32_t v46;
    int32_t v49;
    int32_t v51;
    int32_t v53;
    Num r59;
    Num r61;
    Num r62;
    Num r66;
    Num r67;
    Num r68;
    Num r72;
    Num r73;
    Num r74;
    Num r118;
    Num r119;
    Num r121;
    Num r126;
    Num r127;
    Num r128;
    Num r135;
    Num r136;
    Num r137;
    Num r141;
    Num r142;
    Num r143;
    Num r174;
    Num r175;
    Num r176;
    Num r177;
    Num r178;
    Num r179;
    Num r190;
    Num r194;
    Num r196;
    Num r197;
    Num r201;
    Num r203;
    Num r204;
    v6 = 0;
    call(f_0034F760, 0x3073C0);
    call(f_0034F700, 0x3073C8, 1);
    call(f_0034DEC0, 0x3073D0, 0x80);
    call(f_0034DFE0, 0x3073D8, 8);
    if (car_lights::set_count() > 0) {
        v29 = v6 * 8;
        for (;;) {
            v32 = car_lights::get_set_ptr(v6);
            v36 = i32(car_lights::get_set_car(v6) + 0x3C);
            call(f_0034F8D0, 0x307408, i32(v32 + 0x1A4));
            if (call(f_00363F48, 0x307410, i32(v32 + 0x1B0)) == 0) {
                ++v6;
            } else {
                v45 = 0;
                v46 = call(f_00211200, 0x307420, -1);
                v49 = i32(v32 + 0x1B0);
                if (v49 <= 0) {
                    ++v6;
                } else {
                    ++v6;
                    v51 = i32(v32 + 0x1AC);
                    for (;;) {
                        v53 = v45 * 0x40 + v51;
                        if (i32(v53 + 0x30) != 0) {
                            if (frame.sp != v53 + 0x10) {
                                f32(frame.sp) = f32(v53 + 0x10) * f32(v36) + f32(v53 + 0x14) * f32(v36 + 0xC) + f32(v53 + 0x18) * f32(v36 + 0x18);
                                f32(frame.sp + 4) = f32(v53 + 0x10) * f32(v36 + 4) + f32(v53 + 0x14) * f32(v36 + 0x10) + f32(v53 + 0x18) * f32(v36 + 0x1C);
                                f32(frame.sp + 8) = f32(v53 + 0x10) * f32(v36 + 8) + f32(v53 + 0x14) * f32(v36 + 0x14) + f32(v53 + 0x18) * f32(v36 + 0x20);
                            } else {
                                r59 = f32(frame.sp);
                                r61 = f32(frame.sp + 4);
                                r62 = f32(frame.sp + 8);
                                r66 = f32(v36 + 4);
                                r67 = f32(v36 + 0x1C);
                                r68 = f32(v36 + 0x10);
                                r72 = f32(v36 + 8);
                                r73 = f32(v36 + 0x14);
                                r74 = f32(v36 + 0x20);
                                f32(frame.sp) = r59 * f32(v36) + r61 * f32(v36 + 0xC) + r62 * f32(v36 + 0x18);
                                f32(frame.sp + 4) = r59 * r66 + r61 * r68 + r62 * r67;
                                f32(frame.sp + 8) = r59 * r72 + r61 * r73 + r62 * r74;
                            }
                            f32(frame.sp) = f32(frame.sp) + f32(v36 + 0x24);
                            f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v36 + 0x28);
                            f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v36 + 0x2C);
                            r118 = f32(frame.sp);
                            r119 = f32(frame.sp + 4);
                            r121 = f32(frame.sp + 8);
                            f32(frame.sp + 0x10) = f32(v46 + 0x24) - r118;
                            f32(frame.sp + 0x14) = f32(v46 + 0x28) - r119;
                            f32(frame.sp + 0x18) = f32(v46 + 0x2C) - r121;
                            if (frame.sp + 0x20 != v53 + 0x1C) {
                                f32(frame.sp + 0x20) = f32(v53 + 0x1C) * f32(v36) + f32(v53 + 0x20) * f32(v36 + 0xC) + f32(v53 + 0x24) * f32(v36 + 0x18);
                                f32(frame.sp + 0x24) = f32(v53 + 0x1C) * f32(v36 + 4) + f32(v53 + 0x20) * f32(v36 + 0x10) + f32(v53 + 0x24) * f32(v36 + 0x1C);
                                f32(frame.sp + 0x28) = f32(v53 + 0x1C) * f32(v36 + 8) + f32(v53 + 0x20) * f32(v36 + 0x14) + f32(v53 + 0x24) * f32(v36 + 0x20);
                            } else {
                                r126 = f32(v53 + 0x24);
                                r127 = f32(v53 + 0x1C);
                                r128 = f32(v53 + 0x20);
                                r135 = f32(v36 + 4);
                                r136 = f32(v36 + 0x1C);
                                r137 = f32(v36 + 0x10);
                                r141 = f32(v36 + 8);
                                r142 = f32(v36 + 0x14);
                                r143 = f32(v36 + 0x20);
                                f32(frame.sp + 0x20) = r127 * f32(v36) + r128 * f32(v36 + 0xC) + r126 * f32(v36 + 0x18);
                                f32(frame.sp + 0x24) = r127 * r135 + r128 * r137 + r126 * r136;
                                f32(frame.sp + 0x28) = r127 * r141 + r128 * r142 + r126 * r143;
                            }
                            r174 = f32(frame.sp + 0x20);
                            r175 = f32(frame.sp + 0x10);
                            r176 = f32(frame.sp + 0x24);
                            r177 = f32(frame.sp + 0x14);
                            r178 = f32(frame.sp + 0x28);
                            r179 = f32(frame.sp + 0x18);
                            if (!(0.0f < r174 * r175 + r176 * r177 + r178 * r179)) {
                                ++v45;
                                goto L30778C;
                            }
                            r190 = rsqrt(1.0f, r175 * r175 + r177 * r177 + r179 * r179);
                            r194 = r175 * r190;
                            r196 = r179 * r190;
                            r197 = r177 * r190;
                            f32(frame.sp + 0x10) = r194;
                            f32(frame.sp + 0x18) = r196;
                            f32(frame.sp + 0x14) = r197;
                            r201 = 1.0f - (r174 * r194 + r176 * r197 + r178 * r196);
                            r203 = f32(v46 + 0x28);
                            r204 = f32(v46 + 0x2C);
                            f32(frame.sp + 0x30) = r118 + (f32(v46 + 0x24) - r118) * 0.1f;
                            f32(frame.sp + 0x38) = r121 + (r204 - r121) * 0.1f;
                            f32(frame.sp + 0x34) = r119 + (r203 - r119) * 0.1f;
                            u64(frame.sp) = u64(frame.sp + 0x30);
                            i32(frame.sp + 8) = i32(frame.sp + 0x38);
                            call(f_00363DE8, 0x307784, q128(v53), 0, Num(f32(v53 + 0x28) * (1.0f - r201 * r201 * r201)), Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)));
                            v49 = i32(v32 + 0x1B0);
                        }
                        ++v45;
L30778C:
                        if (v45 >= v49) break;
                        v51 = i32(v32 + 0x1AC);
                    }
                }
                call(f_00363F18, 0x3077AC);
            }
            call(f_0034F888, 0x3077C0);
            v29 = v6 * 8;
            if (v6 >= car_lights::set_count()) break;
        }
    }
    return ret(call(f_0034F710, 0x3077D8));
}
DECOMP_PORT(00307390, kDiffNoResult)

// ScreenLightsDraw
static void decomp_00307800(void) {
    Frame frame(0x70);
    int32_t v111;
    int32_t i = 0;
    call(f_0034F760, 0x307824);
    call(f_0034DFE0, 0x30782C, 8);
    if (car_lights::on_screen_count() > 0) {
        for (;;) {
            int32_t v21 = car_lights::get_on_screen(i);
            if (call(f_00308100, 0x307854, v21) == 0) {
                v111 = car_lights::on_screen_count();
            } else {
                int32_t v26 = call(f_0034FC68, 0x307864);
                int32_t v29 = i32(v21);
                if (frame.sp != v21 + 8) {
                    f32(frame.sp) = f32(v21 + 8) * f32(v29 + 4) + f32(v21 + 0xC) * f32(v29 + 0x10) + f32(v21 + 0x10) * f32(v29 + 0x1C);
                    f32(frame.sp + 4) = f32(v21 + 8) * f32(v29 + 8) + f32(v21 + 0xC) * f32(v29 + 0x14) + f32(v21 + 0x10) * f32(v29 + 0x20);
                    f32(frame.sp + 8) = f32(v21 + 8) * f32(v29 + 0xC) + f32(v21 + 0xC) * f32(v29 + 0x18) + f32(v21 + 0x10) * f32(v29 + 0x24);
                } else {
                    Num r37 = f32(frame.sp);
                    Num r38 = f32(frame.sp + 4);
                    Num r39 = f32(frame.sp + 8);
                    Num r43 = f32(v29 + 8);
                    Num r44 = f32(v29 + 0x20);
                    Num r45 = f32(v29 + 0x14);
                    Num r49 = f32(v29 + 0xC);
                    Num r50 = f32(v29 + 0x18);
                    Num r51 = f32(v29 + 0x24);
                    f32(frame.sp) = r37 * f32(v29 + 4) + r38 * f32(v29 + 0x10) + r39 * f32(v29 + 0x1C);
                    f32(frame.sp + 4) = r37 * r43 + r38 * r45 + r39 * r44;
                    f32(frame.sp + 8) = r37 * r49 + r38 * r50 + r39 * r51;
                }
                f32(frame.sp) = f32(frame.sp) + f32(v29 + 0x28);
                f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v29 + 0x2C);
                f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v29 + 0x30);
                Num r98 = f32(frame.sp) - f32(v26 + 0x24);
                f32(frame.sp + 0x10) = r98;
                Num r101 = f32(frame.sp + 4) - f32(v26 + 0x28);
                f32(frame.sp + 0x14) = r101;
                Num r103 = f32(frame.sp + 8) - f32(v26 + 0x2C);
                f32(frame.sp + 0x18) = r103;
                v111 = car_lights::on_screen_count();
                if (!(r98 * f32(v26 + 0x18) + r101 * f32(v26 + 0x1C) + r103 * f32(v26 + 0x20) <= 0.0f)) {
                    call(f_0034F8D0, 0x3079F8, i32(v21 + 4));
                    if (call(f_00363F48, 0x307A00, 1) != 0) {
                        Num r122 = call_f(f_002114D0, 0x307A10);
                        Num r127 = call_f(f_0039C750, 0x307A1C, r122, Num(f32(v21 + 0x14)));
                        Num r146 = r127 / f32(v21 + 0x14) - 0.5f;
                        call(f_00363DE8, 0x307AA4, words_right(low_halves((uint64_t)((int64_t)(to_int((1.0f - r146 * r146 * 4.0f) * 255.0f) & 0xFF) << 0x20) | 0xFF, (uint64_t)((int64_t)0xFC << 0x20) | 0xFC), 1), 0, Num(f32(v21 + 0x18)), Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)));
                        call(f_00363F18, 0x307AAC);
                    }
                    call(f_0034F888, 0x307AB4);
                    v111 = car_lights::on_screen_count();
                }
            }
            ++i;
            if (i >= v111) break;
        }
    }
    return ret(call(f_0034F710, 0x307AD0));
}
DECOMP_PORT(00307800, kDiffNoResult)

// CarLightsBegin
static void decomp_00307AF0(void) {
    return tail(f_00306978);
}
DECOMP_PORT(00307AF0, kDiffNoResult)

// CarLightsUpdateJump
static void decomp_00307AF8(void) {
    return tail(f_003071E8);
}
DECOMP_PORT(00307AF8, kDiffNoResult)

// LightsDraw
static void decomp_00307B00(void) {
    Frame frame(0x30);
    if (car_lights::set_count() <= 0) {
        int32_t v8 = car_lights::on_screen_count();
        if (v8 <= 0) return ret(v8);
    }
    call(f_00363FB0, 0x307B40, 1);
    int32_t v19 = car_lights::on_screen_count();
    if (car_lights::set_count() > 0) {
        call(f_00307390, 0x307B54);
        v19 = car_lights::on_screen_count();
    }
    if (v19 > 0) call(f_00307800, 0x307B68);
    return tail(frame, f_00363FB0, 0);
}
DECOMP_PORT(00307B00, kDiffNoResult)
