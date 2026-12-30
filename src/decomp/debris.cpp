// Sparks, feathers, grass and other small pieces that fly off.
// Files: spark.tex, expseq.val, feather.tex.
// Names it looks up (settings, widgets, parts): engine, arm, debris, feathers.
// State: 0x3D9474, 0x3D9470, 0x3D946C, 0x3D9478, 0x4AE688, 0x406408, 0x4AE698, 0x3D9460, 0x4AE540.
// Called by: effects, smoke, fire, weapon_models.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"

extern "C" {
void f_00119290(void), f_0012F470(void), f_002114B0(void), f_002114D0(void), f_0021CAF8(void), f_0021CD90(void), f_002E7D78(void);
void f_002E7EE8(void), f_002E8478(void), f_002E8648(void), f_002E8768(void), f_002E87B0(void), f_002E8C00(void), f_002E9150(void);
void f_002E92F8(void), f_002E94A0(void), f_002ED840(void), f_002EE160(void), f_002EE900(void), f_002EEA98(void), f_002F00B8(void);
void f_00303120(void), f_00303160(void), f_00303308(void), f_003068D0(void), f_00308560(void), f_00309E00(void), f_0030A0B8(void);
void f_0030A148(void), f_0030B0F8(void), f_00331E48(void);
}

using namespace decomp_lang;

// EngineSmokeReadCars
static void decomp_002ED840(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t i = 0;
    for (;;) {
        v18 = i < call(f_002E87B0, 0x2ED918);
        int32_t v19 = i;
        if (v18 == 0) return ret(v18);
        int32_t v28 = call(f_002E7D78, 0x2ED880, v19);
        int32_t v41 = i * 0xC;
        int32_t v47 = v41 + self;
        if (call(f_002E8478, 0x2ED890, v28, 0x41FBD0 /* "engine" */) == 0) {
            f32(frame.sp + 4) = 2.0f;
            i32(frame.sp) = 0;
            i32(frame.sp + 8) = 0;
            int32_t v59 = i32(frame.sp + 8);
            u64(v47) = u64(frame.sp);
            i32(v47 + 8) = v59;
        } else {
            call(f_002E7EE8, 0x2ED8C0, frame.sp, v28, 0x41FBD0 /* "engine" */, 0x41FBD8 /* "arm" */, v41);
            int32_t v55 = i * 0xC + self;
            int32_t v57 = i32(frame.sp + 8);
            u64(v55) = u64(frame.sp);
            i32(v55 + 8) = v57;
        }
        ++i;
    }
}
DECOMP_PORT(002ED840, kDiffNoResult)

// EngineSmokeUpdateSystems
static void decomp_002ED948(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r9 = call_f(f_002114D0, 0x2ED960);
    int32_t v10 = i32(self + 0x600);
    call_at(i32(i32(v10) + 0x14), 0x2ED978, v10, r9);
    int32_t v19 = i32(self + 0x604);
    call_at(i32(i32(v19) + 0x14), 0x2ED98C, v19, r9);
    int32_t v27 = i32(self + 0x608);
    return ret(call_at(i32(i32(v27) + 0x14), 0x2ED9A0, v27, r9));
}
DECOMP_PORT(002ED948, kDiffNoResult)

// EngineSmokeReset
static void decomp_002ED9B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x600);
    call_at(i32(i32(v6) + 0xC), 0x2ED9DC, v6);
    int32_t v13 = i32(self + 0x604);
    call_at(i32(i32(v13) + 0xC), 0x2ED9F0, v13);
    int32_t v20 = i32(self + 0x608);
    return ret(call_at(i32(i32(v20) + 0xC), 0x2EDA04, v20));
}
DECOMP_PORT(002ED9B8, kDiffNoResult)

// EngineSmokeInit
static void decomp_002EDA18(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002ED840, 0x2EDA2C, self);
    call(f_002E9150, 0x2EDA34, self);
    call(f_002E92F8, 0x2EDA3C, self);
    call(f_002E94A0, 0x2EDA44, self);
    return ret(self);
}
DECOMP_PORT(002EDA18, 0)

// SmallFireSmokeSpew
static void decomp_002EDA58(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = i32(i32(0x3D9460));
    return ret(call_at(i32(i32(v11) + 0x18), 0x2EDA9C, v11, self, b, i16(0x406408), -1, self, Num(1.0f)));
}
DECOMP_PORT(002EDA58, kDiffNoResult)

// LargeFireSmokeSpew
static void decomp_002EDAA8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = i32(i32(0x3D9460) + 4);
    return ret(call_at(i32(i32(v11) + 0x18), 0x2EDAEC, v11, self, b, i16(0x406408), -1, self, Num(1.0f)));
}
DECOMP_PORT(002EDAA8, kDiffNoResult)

// AmbientDustDrawSystem
static void decomp_002EDAF8(void) {
    const int32_t self = arg(0);
    return tail(f_00303160, i32(self + 8));
}
DECOMP_PORT(002EDAF8, 0)

// SparksBegin
static void decomp_002EDB00(void) {
    Frame frame(0xF0);
    call(f_00303120, 0x2EDB2C, frame.sp);
    f32(frame.sp + 0x80) = 0.65f;
    f32(frame.sp + 4) = 0.8f;
    f32(frame.sp + 8) = 1.0f;
    f32(frame.sp + 0x88) = 0.65f;
    i32(frame.sp + 0xC) = 1;
    i32(frame.sp + 0x10) = 5;
    i32(frame.sp) = 0x60;
    f32(frame.sp + 0x84) = 0.65f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 0.075f;
    f32(frame.sp + 0x88) = 0.075f;
    f32(frame.sp + 0x84) = 0.075f;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x38) = 0.2f;
    f32(frame.sp + 0x58) = -0.1f;
    f32(frame.sp + 0x5C) = 1.0f;
    f32(frame.sp + 0x4C) = 0.05f;
    f32(frame.sp + 0x50) = -3.0f;
    f32(frame.sp + 0x54) = 3.0f;
    f32(frame.sp + 0x74) = 0.75f;
    i32(frame.sp + 0x30) = 0;
    f32(frame.sp + 0x3C) = 1.0f;
    i32(frame.sp + 0x40) = 0;
    i32(frame.sp + 0x48) = 0;
    sparks::long_sparks() = call(f_00303308, 0x2EDC4C, frame.sp, 0x41FEA0 /* "long sparks" */, 0x41FEB0 /* "spark.tex" */);
    i32(frame.sp) = 0xA0;
    f32(frame.sp + 4) = 0.3f;
    int32_t v67 = call(f_00303308, 0x2EDC80, frame.sp, 0x41FEC0 /* "short sparks" */, 0x41FEB0 /* "spark.tex" */);
    int32_t v70 = sparks::long_sparks();
    sparks::short_sparks() = v67;
    call_at(i32(i32(v70) + 0x2C), 0x2EDC98, v70);
    call(f_00308560, 0x2EDCA4);
    int32_t v82 = sparks::short_sparks();
    call_at(i32(i32(v82) + 0x2C), 0x2EDCB8, v82);
    call(f_00308560, 0x2EDCC4);
    sparks::debris() = call(f_003068D0, 0x2EDCD4, 0, 0x41FED0 /* "debris" */);
    i32(0x4AE698) = call(f_00309E00, 0x2EDCE8, 0x41FED8 /* "expseq.val" */);
    i32(0x4AE688) = 0;
    call(f_002EE160, 0x2EDCFC);
    call(f_0021CD90, 0x2EDD0C, 0x2EE5B0, 1);
    call(f_0021CD90, 0x2EDD1C, 0x2EE2A8, 2);
    return ret(call(f_0021CD90, 0x2EDD2C, 0x2EE778, 3));
}
DECOMP_PORT(002EDB00, kDiffNoResult)

// SparksEnd
static void decomp_002EDD50(void) {
    Frame frame(0x40);
    call(f_0021CAF8, 0x2EDD74, 0x2EE778);
    call(f_0021CAF8, 0x2EDD80, 0x2EE2A8);
    int32_t v19 = call(f_0021CAF8, 0x2EDD8C, 0x2EE5B0);
    int32_t v22 = sparks::feathers();
    if (v22 != 0) v19 = call_at(i32(i32(v22) + 8), 0x2EDDA8, v22, 3);
    sparks::feathers() = 0;
    int32_t v30 = i32(0x4AE698);
    if (v30 != 0) v19 = call(f_0030A0B8, 0x2EDDC4, v30);
    i32(0x4AE698) = 0;
    int32_t v34 = sparks::debris();
    if (v34 != 0) v19 = call_at(i32(i32(v34) + 8), 0x2EDDE4, v34, 3);
    sparks::debris() = 0;
    int32_t v42 = sparks::short_sparks();
    if (v42 != 0) v19 = call_at(i32(i32(v42) + 8), 0x2EDE08, v42, 3);
    sparks::short_sparks() = 0;
    int32_t v50 = sparks::long_sparks();
    if (v50 == 0) {
        sparks::long_sparks() = 0;
    } else {
        v19 = call_at(i32(i32(v50) + 8), 0x2EDE2C, v50, 3);
        sparks::long_sparks() = 0;
    }
    return ret(v19);
}
DECOMP_PORT(002EDD50, kDiffNoResult)

// SparksUpdate
static void decomp_002EDE48(void) {
    Frame frame(0xA0);
    int32_t v57;
    Num r12 = call_f(f_002114D0, 0x2EDE70);
    int32_t v15 = sparks::long_sparks();
    call_at(i32(i32(v15) + 0x14), 0x2EDE8C, v15, r12);
    int32_t v24 = sparks::short_sparks();
    int32_t v25 = i32(v24);
    call_at(i32(v25 + 0x14), 0x2EDEA4, v24, v25, r12);
    int32_t v33 = sparks::feathers();
    int32_t v34 = i32(v33);
    call_at(i32(v34 + 0x14), 0x2EDEBC, v33, v34, r12);
    int32_t v42 = sparks::debris();
    int32_t v43 = i32(v42);
    call_at(i32(v43 + 0x10), 0x2EDED4, v42, v43);
    if (!(abs(call_f(f_002114B0, 0x2EDEDC)) <= 1.1920929e-07f)) {
        int32_t v60 = 0;
        for (;;) {
            v57 = v60 < call(f_002E87B0, 0x2EE0E8);
            if (v57 == 0) break;
            int32_t v77 = call(f_002E8768, 0x2EDF24, v60);
            int32_t i = 0;
            int32_t v82 = v60 + 1;
            for (;;) {
                int32_t v88 = i * 0x2C;
                if ((i32(v77 + v88 + 0x88) & 0x100) != 0) {
                    if (frame.sp != v88 + v77 + 0x68) {
                        f32(frame.sp) = f32(v88 + v77 + 0x68) * f32(v77) + f32(v88 + v77 + 0x6C) * f32(v77 + 0xC) + f32(v88 + v77 + 0x70) * f32(v77 + 0x18);
                        f32(frame.sp + 4) = f32(v88 + v77 + 0x68) * f32(v77 + 4) + f32(v88 + v77 + 0x6C) * f32(v77 + 0x10) + f32(v88 + v77 + 0x70) * f32(v77 + 0x1C);
                        f32(frame.sp + 8) = f32(v88 + v77 + 0x68) * f32(v77 + 8) + f32(v88 + v77 + 0x6C) * f32(v77 + 0x14) + f32(v88 + v77 + 0x70) * f32(v77 + 0x20);
                    } else {
                        Num r98 = f32(frame.sp);
                        Num r100 = f32(frame.sp + 4);
                        Num r101 = f32(frame.sp + 8);
                        Num r105 = f32(v77 + 4);
                        Num r106 = f32(v77 + 0x1C);
                        Num r107 = f32(v77 + 0x10);
                        Num r111 = f32(v77 + 8);
                        Num r112 = f32(v77 + 0x14);
                        Num r113 = f32(v77 + 0x20);
                        f32(frame.sp) = r98 * f32(v77) + r100 * f32(v77 + 0xC) + r101 * f32(v77 + 0x18);
                        f32(frame.sp + 4) = r98 * r105 + r100 * r107 + r101 * r106;
                        f32(frame.sp + 8) = r98 * r111 + r100 * r112 + r101 * r113;
                    }
                    f32(frame.sp) = f32(frame.sp) + f32(v77 + 0x24);
                    f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v77 + 0x28);
                    f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v77 + 0x2C);
                    int32_t v159 = i32(v77 + 0x3C);
                    u64(frame.sp + 0x10) = u64(v77 + 0x34);
                    i32(frame.sp + 0x18) = v159;
                    f32(frame.sp + 0x10) = f32(frame.sp + 0x10) * 0.7f;
                    f32(frame.sp + 0x18) = f32(frame.sp + 0x18) * 0.7f;
                    f32(frame.sp + 0x14) = f32(frame.sp + 0x14) * 0.7f + 10.0f;
                    call(f_002EEA98, 0x2EE0CC);
                }
                ++i;
                if (i >= 4) {
                    v60 = v82;
                    break;
                }
            }
        }
    } else {
        v57 = 1;
    }
    return ret(v57);
}
DECOMP_PORT(002EDE48, kDiffNoResult)

// SparksDraw
static void decomp_002EE118(void) {
    Frame frame(0x10);
    call(f_00303160, 0x2EE130, sparks::feathers());
    call(f_00303160, 0x2EE13C, sparks::long_sparks());
    call(f_00303160, 0x2EE148, sparks::short_sparks());
    call(f_002F00B8, 0x2EE150);
    return tail(frame, f_002EE900);
}
DECOMP_PORT(002EE118, kDiffNoResult)

// FeathersMake
static void decomp_002EE160(void) {
    Frame frame(0xB0);
    call(f_00303120, 0x2EE174, frame.sp);
    f32(frame.sp + 0x80) = 5.0f;
    f32(frame.sp + 4) = 3.5f;
    f32(frame.sp + 8) = 0.25f;
    f32(frame.sp + 0x88) = 5.0f;
    i32(frame.sp + 0xC) = 1;
    i32(frame.sp + 0x10) = 0xB;
    i32(frame.sp) = 0x40;
    f32(frame.sp + 0x84) = 5.0f;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x34) = 12.0f;
    f32(frame.sp + 0x3C) = 4.0f;
    f32(frame.sp + 0x40) = 0.15f;
    f32(frame.sp + 0x4C) = 0.25f;
    f32(frame.sp + 0x64) = 1.0f;
    f32(frame.sp + 0x60) = -0.5f;
    f32(frame.sp + 0x38) = 0.25f;
    f32(frame.sp + 0x44) = 1.0f;
    i32(frame.sp + 0x48) = 0;
    f32(frame.sp + 0x54) = 1.0f;
    f32(frame.sp + 0x5C) = 1.0f;
    int32_t v39 = call(f_00303308, 0x2EE26C, frame.sp, 0x41FF00 /* "feathers" */, 0x41FF10 /* "feather.tex" */);
    int32_t v42 = i32(v39);
    sparks::feathers() = v39;
    call_at(i32(v42 + 0x2C), 0x2EE288, v39, v42);
    return ret(call(f_00308560, 0x2EE294));
}
DECOMP_PORT(002EE160, kDiffNoResult)

// SparksOnHit
static void decomp_002EE2A8(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    Num r137;
    Num r138;
    int32_t i;
    Num r144;
    Num r145;
    Num r22;
    Num r23;
    Num r24;
    Num r151;
    int32_t v152;
    Num r30;
    int32_t v159;
    int32_t v160;
    Num r36;
    int32_t v39;
    int32_t v41;
    int32_t v47;
    int32_t v49;
    Num r50;
    Num r62;
    Num r63;
    Num r68;
    Num r74;
    Num r77;
    Num r81;
    Num r84;
    int32_t v87;
    Num r88;
    Num r90;
    Num r96;
    int32_t v98;
    Num r99;
    int32_t v123;
    int32_t j;
    i = 0;
    r22 = f32(self + 0x18);
    r23 = f32(self + 0x20);
    r24 = f32(self + 0x1C);
    r30 = sqrt(r22 * r22 + r24 * r24 + r23 * r23);
    r36 = max(0.0f, min(r30 * 0.0001f, 2.0f));
    v39 = to_int(r36 * 4.0f);
    v41 = call(f_002E8768, 0x2EE348, i32(self + 0x30));
    v47 = i16(v41 + 0x30);
    v49 = i32(self + 8);
    u64(frame.sp) = u64(self);
    r50 = r30 * 0.0008f;
    i32(frame.sp + 8) = v49;
    f32(frame.sp + 4) = f32(frame.sp + 4) + max(4.0f, min(r50, 7.0f));
    if (v39 > 0) {
        for (;;) {
            r62 = min(6.0f, r50);
            r63 = -r62;
            r68 = call_f(f_002E8648, 0x2EE3C0, r63, r62);
            r74 = f32(frame.sp) + r68;
            r77 = call_f(f_002E8648, 0x2EE3DC, Num(-2.5f), Num(2.5f));
            r81 = f32(frame.sp + 4) + r77;
            r84 = call_f(f_002E8648, 0x2EE3F0, r63, r62);
            v87 = i32(self + 0x34);
            r88 = f32(frame.sp + 8) + r84;
            f32(frame.sp + 0x10) = r74;
            f32(frame.sp + 0x14) = r81;
            f32(frame.sp + 0x18) = r88;
            if (v87 == 0x6E) {
                r90 = f32(self + 0x24);
                r96 = r90 * r74 + f32(self + 0x28) * r81 + f32(self + 0x2C) * r88;
                v98 = sparks::debris();
                if (!(r96 < 0.0f)) goto L2EE478;
                r99 = -r96;
                f32(frame.sp + 0x10) = r74 + r90 * r99;
                f32(frame.sp + 0x14) = r81 + f32(self + 0x28) * r99;
                f32(frame.sp + 0x18) = r88 + f32(self + 0x2C) * r99;
            }
            v98 = sparks::debris();
L2EE478:
            ++i;
            call_at(i32(i32(v98) + 0x18), 0x2EE498, v98, self + 0xC, frame.sp + 0x10, v47, i32(self + 0x30));
            if (i >= v39) break;
        }
    }
    v123 = to_int(r36 * 10.0f);
    j = 0;
    if (v123 > 0) {
        for (;;) {
            ++j;
            r137 = call_f(f_002E8648, 0x2EE4FC, Num(-3.0f), Num(3.0f));
            r138 = f32(frame.sp);
            r144 = call_f(f_002E8648, 0x2EE510, Num(-3.0f), Num(3.0f));
            r145 = f32(frame.sp + 4);
            r151 = call_f(f_002E8648, 0x2EE524, Num(-3.0f), Num(3.0f));
            v152 = sparks::short_sparks();
            v159 = i16(0x406408);
            v160 = i32(i32(v152) + 0x18);
            f32(frame.sp + 0x10) = r138 + r137;
            f32(frame.sp + 0x14) = r145 + r144;
            f32(frame.sp + 0x18) = f32(frame.sp + 8) + r151;
            call_at(v160, 0x2EE564, v152, self + 0xC, frame.sp + 0x10, v159, -1, Num(1.0f));
            if (j >= v123) break;
        }
    }
    return ret(0x38);
}
DECOMP_PORT(002EE2A8, 0)

// SparksOnScrape
static void decomp_002EE5B0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    Num r18 = f32(self);
    Num r19 = f32(self + 4);
    Num r20 = f32(self + 8);
    Num r27 = sqrt(r18 * r18 + r19 * r19 + r20 * r20);
    Num r32 = call_f(f_002E8648, 0x2EE624, Num(-0.15f), Num(0.15f));
    Num r33 = f32(self + 0xC);
    Num r39 = call_f(f_002E8648, 0x2EE638, Num(-0.15f), Num(0.15f));
    Num r40 = f32(self + 0x10);
    Num r46 = call_f(f_002E8648, 0x2EE64C, Num(-0.15f), Num(0.15f));
    Num r47 = f32(self + 0x14);
    int32_t v49 = sparks::short_sparks();
    int32_t v52 = i16(self + 0x18);
    int32_t v57 = i32(i32(v49) + 0x18);
    f32(frame.sp) = r33 + r32;
    f32(frame.sp + 4) = r40 + r39;
    f32(frame.sp + 8) = r47 + r46;
    call_at(v57, 0x2EE688, v49, frame.sp, self, v52, -1, r27);
    int32_t v62 = sparks::long_sparks();
    call_at(i32(i32(v62) + 0x18), 0x2EE6B0, v62, frame.sp, self, i16(self + 0x18), -1, r27);
    Num r79 = call_f(f_002E8648, 0x2EE6BC, Num(-0.15f), Num(0.15f));
    Num r80 = f32(self + 0xC);
    Num r86 = call_f(f_002E8648, 0x2EE6D0, Num(-0.15f), Num(0.15f));
    Num r87 = f32(self + 0x10);
    Num r93 = call_f(f_002E8648, 0x2EE6E4, Num(-0.15f), Num(0.15f));
    Num r94 = f32(self + 0x14);
    int32_t v96 = sparks::short_sparks();
    int32_t v99 = i16(self + 0x18);
    int32_t v104 = i32(i32(v96) + 0x18);
    f32(frame.sp) = r80 + r79;
    f32(frame.sp + 4) = r87 + r86;
    f32(frame.sp + 8) = r94 + r93;
    call_at(v104, 0x2EE720, v96, frame.sp, self, v99, -1, r27);
    int32_t v109 = sparks::long_sparks();
    call_at(i32(i32(v109) + 0x18), 0x2EE748, v109, frame.sp, self, i16(self + 0x18), -1, r27);
    return ret(0x20);
}
DECOMP_PORT(002EE5B0, 0)

// SparksOnCrash
static void decomp_002EE778(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    Num r11;
    int32_t v16;
    Num r23;
    int32_t v29;
    int32_t v33;
    int32_t v34;
    Num r40;
    int32_t i;
    int32_t v51;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v63;
    i32(frame.sp) = 0;
    r11 = f32(self + 0xC);
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    call(f_002E8C00, 0x2EE7B0, self, frame.sp, r11);
    v16 = i32(0x4AE698);
    if (v16 != 0) {
        if ((uint32_t)i32(0x4AE688) >= (uint32_t)0x10) {
            r40 = f32(self + 0xC);
            goto L2EE82C;
        }
        r23 = call_f(f_002114D0, 0x2EE7DC);
        v29 = i32(0x4AE688) * 0x14;
        f32(v29 + 0x4AE548) = r23;
        v33 = i32(self + 8);
        u64(v29 + 0x4AE54C) = u64(self);
        i32(v29 + 0x4AE554) = v33;
        v34 = i32(0x4AE688);
        i32(0x4AE688) = v34 + 1;
        i32(v34 * 0x14 + 0x4AE558) = v16;
    }
    r40 = f32(self + 0xC);
L2EE82C:
    i = 0;
    call(f_0030B0F8, 0x2EE840, self, Num(r40 * r40));
    v51 = call(f_0012F470, 0x2EE850, 0, 0xA, 0x14);
    i32(frame.sp) = 0;
    v55 = sparks::feathers();
    v56 = i32(v55);
    i32(frame.sp + 4) = 0;
    v57 = i32(v56 + 0x1C);
    i32(frame.sp + 8) = 0;
    call_at(v57, 0x2EE870, v55);
    if (v51 > 0) {
        v63 = sparks::feathers();
        for (;;) {
            ++i;
            call_at(i32(i32(v63) + 0x18), 0x2EE8AC, v63, self, frame.sp, i16(0x406408), -1, Num(1.0f));
            v63 = sparks::feathers();
            if (i >= v51) break;
        }
    }
    return ret(0x14);
}
DECOMP_PORT(002EE778, 0)

// DebrisStaticInit
static void decomp_002EE8E0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2EE8F4, 0x4AE690));
}
DECOMP_PORT(002EE8E0, 0)

// CrashFlashDraw
static void decomp_002EE900(void) {
    Frame frame(0x70);
    int32_t v37;
    int32_t i = 0;
    Num r12 = call_f(f_002114D0, 0x2EE928);
    int32_t v14 = 0x4AE548;
    if (i32(0x4AE688) > 0) {
        int32_t v17 = v14;
        int32_t v19 = v17 + 4;
        int32_t v20 = v17;
        Num r21 = f32(v20);
        for (;;) {
            if (call(f_0030A148, 0x2EE960, i32(v19 + 0xC), v19, Num(r12 - r21)) != 0) {
                v19 += 0x14;
                v20 += 0x14;
                ++i;
                v37 = i32(v17 + 0x140);
            } else {
                int32_t v28 = i32(v17 + 0x140);
                i32(v17 + 0x140) = v28 - 1;
                int32_t v33 = v28 * 0x14 + v17 - 0x14;
                uint64_t v35 = u64(v33 + 8);
                int32_t v36 = i32(v33 + 0x10);
                u64(v19 - 4) = u64(v33);
                u64(v19 + 4) = v35;
                i32(v19 + 0xC) = v36;
                v37 = i32(v17 + 0x140);
            }
            v14 = i < v37;
            if (v14 == 0) break;
            r21 = f32(v20);
        }
    }
    return ret(v14);
}
DECOMP_PORT(002EE900, kDiffNoResult)

// FeathersSpew
static void decomp_002EE9E8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i = 0;
    int32_t v17 = call(f_0012F470, 0x2EEA24, 0, 1, 2);
    int32_t v20 = v17;
    if (v20 > 0) {
        int32_t v23 = sparks::feathers();
        for (;;) {
            ++i;
            call_at(i32(i32(v23) + 0x18), 0x2EEA64, v23, self, b, i16(0x406408), -1, Num(1.0f));
            v17 = i < v20;
            v23 = sparks::feathers();
            if (v17 == 0) break;
        }
    }
    return ret(v17);
}
DECOMP_PORT(002EE9E8, kDiffNoResult)

// DebrisSayGrass
static void decomp_002EEA98(void) {
    Frame frame(0x10);
    int32_t v3 = i32(0x4AE540);
    if (v3 == 0) {
        i32(0x4AE540) = 1;
        v3 = call(f_00331E48, 0x2EEAC8, 0x41FEE8, 0x41FEF0 /* "debris: GRASS!" */);
    }
    return ret(v3);
}
DECOMP_PORT(002EEA98, kDiffNoResult)

// FeathersDraw
static void decomp_002EEAD8(void) {
    Frame frame(0x10);
    int32_t v4 = sparks::debris();
    return ret(call_at(i32(i32(v4) + 0x14), 0x2EEAF8, v4));
}
DECOMP_PORT(002EEAD8, kDiffNoResult)

// SparksReset
static void decomp_002EEB08(void) {
    Frame frame(0x10);
    int32_t v3 = sparks::long_sparks();
    call_at(i32(i32(v3) + 0xC), 0x2EEB28, v3);
    int32_t v12 = sparks::short_sparks();
    int32_t v13 = i32(v12);
    call_at(i32(v13 + 0xC), 0x2EEB40, v12, v13);
    int32_t v20 = sparks::feathers();
    int32_t v21 = i32(v20);
    call_at(i32(v21 + 0xC), 0x2EEB58, v20, v21);
    int32_t v28 = sparks::debris();
    int32_t v29 = i32(v28);
    return ret(call_at(i32(v29 + 0xC), 0x2EEB70, v28, v29));
}
DECOMP_PORT(002EEB08, kDiffNoResult)
