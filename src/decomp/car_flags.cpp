// The flag on a car: cloth of springs, its pole and how it is drawn.
// A grid of points joined by springs, drawn as strips; efx.val of the car says where the pole stands.
// Files: %s.car/efx.val.
// Names it looks up (settings, widgets, parts): carflag, offset, axis.
// Memory it takes, bytes: "carflag mesh tab" 13312, "carflag tab" 7168, "carflag frame tab" 6144.
// State: 0x3DC1B4, 0x3DC1AC, 0x3DC1B0, 0x3DC1A8, 0x3DC1B8, 0x3DC1BC, 0x3DC19C, 0x4240A0, 0x4240A8, 0x424098.
// Called by: effects.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"

extern "C" {
void f_00119290(void), f_00120C50(void), f_00120C80(void), f_00120D10(void), f_00125388(void), f_0012DC38(void), f_0012E7D0(void);
void f_001326F8(void), f_00134D60(void), f_00134DD0(void), f_00179888(void), f_001D9F98(void), f_002112B8(void), f_002112E8(void);
void f_00211460(void), f_002114B0(void), f_00213238(void), f_00213260(void), f_0021CAF8(void), f_0021CD90(void), f_002E8768(void);
void f_0032C4C0(void), f_0032C538(void), f_0032C5F8(void), f_0032C738(void), f_0032C918(void), f_0032CB88(void), f_0032CFB0(void);
void f_0032D3C0(void), f_0032D590(void), f_0032DB08(void), f_0032DB68(void), f_0032DFA8(void), f_0032E0D8(void), f_0032E120(void);
void f_00331E48(void), f_0034B968(void), f_0034BF90(void), f_0034CE78(void), f_0034F888(void), f_0034F8D0(void), f_00351320(void);
void f_00355290(void), f_0035DF10(void), f_00361708(void), f_00361BC8(void), f_003A7068(void);
}

using namespace decomp_lang;

// CarFlagsBegin
static void decomp_0032C348(void) {
    Frame frame(0x20);
    int32_t v9 = call(f_0012E7D0, 0x32C36C, 0x3400, 0x424008 /* "carflag mesh tab" */);
    int32_t v16 = 0x7E;
    int32_t v18 = 7;
    for (;;) {
        v18 -= 4;
        if (v18 == -1) {
            int32_t v19 = v16;
            if (v19 != -1) {
                v16 = v19 - 1;
                v18 = 7;
            } else {
                i32(0x3DC1A8) = v9;
                int32_t v26 = call(f_0012E7D0, 0x32C3FC, 0x1C00, 0x424020 /* "carflag tab" */);
                int32_t v31 = 0x7E;
                for (;;) {
                    --v31;
                    if (v31 == -1) {
                        car_flags::models() = v26;
                        int32_t v39 = call(f_0012E7D0, 0x32C440, 0x1800, 0x424030 /* "carflag frame tab" */);
                        int32_t v44 = 0x7E;
                        for (;;) {
                            --v44;
                            if (v44 == -1) {
                                car_flags::poles() = v39;
                                call(f_0032C738, 0x32C46C);
                                call(f_0032C4C0, 0x32C474);
                                i32(0x3DC1B8) = call(f_0034CE78, 0x32C480, i32(0x3DC19C));
                                int32_t v59 = call(f_0032E120, 0x32C48C);
                                i32(0x3DC1BC) = call(f_00355290, 0x32C498, v59, 0);
                                return tail(frame, f_0021CD90, 0x32DF38, 9);
                            }
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(0032C348, kDiffNoResult)

// CarFlagsResetJump
static void decomp_0032C4C0(void) {
    return tail(f_0032E0D8);
}
DECOMP_PORT(0032C4C0, kDiffNoResult)

// CarFlagsUpdate
static void decomp_0032C4C8(void) {
    if (car_flags::model_count() <= 0) return ret(0x3E0000);
    return tail(f_0032DB08);
}
DECOMP_PORT(0032C4C8, kDiffNoResult)

// CarFlagsDraw
static void decomp_0032C4E8(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00179888, 0x32C4F8);
    if (v3 == 0) {
        v3 = 0x3E0000;
        if (car_flags::model_count() > 0) {
            call(f_0032CFB0, 0x32C518);
            call(f_0032DFA8, 0x32C520);
            return tail(frame, f_0032DB68);
        }
    }
    return ret(v3);
}
DECOMP_PORT(0032C4E8, kDiffNoResult)

// CarFlagsAreWanted
static void decomp_0032C538(void) {
    Frame frame(0x210);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v6 = call(f_00120C80, 0x32C54C);
    int32_t v10 = call(f_00125388, 0x32C554, v6);
    int32_t v13 = i32(v10 + 8);
    if ((v13 & 0x2000) != 0) {
        v18 = 1;
        if ((v13 & 0x200) != 0) return ret(v18);
        v18 = 0;
        if ((v13 & 0x100) == 0) return ret(v18);
        v18 = 0;
        if (call(f_00120C50, 0x32C5A0) <= 0) return ret(v18);
        call(f_00120D10, 0x32C5B0, frame.sp);
        int32_t v30 = i32(frame.sp + 0x1E0);
        int32_t i = 0;
        if (v30 > 0) {
            int32_t v32 = i32(self + 0x68);
            int32_t v33 = i * 0x10;
            for (;;) {
                ++i;
                if (i32(frame.sp + v33) == v32) {
                    v18 = i32(frame.sp + v33 + 4) == 1;
                    return ret(v18);
                }
                if (i >= v30) break;
                v33 = i * 0x10;
            }
        }
    }
    v18 = 0;
    return ret(v18);
}
DECOMP_PORT(0032C538, 0)

// CarFlagAxes
static void decomp_0032C5F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(b + 8);
    Num r4 = f32(b + 4);
    Num r6 = f32(b);
    Num r12 = rsqrt(1.0f, r6 * r6 + r4 * r4 + r1 * r1);
    Num r13 = r1 * r12;
    Num r14 = r6 * r12;
    Num r15 = r4 * r12;
    Num r16 = -r13;
    f32(frame.sp + 8) = r13;
    Num r17 = -r14;
    f32(frame.sp) = r14;
    f32(frame.sp + 4) = r15;
    f32(frame.sp + 0x10) = r16;
    f32(frame.sp + 0x14) = r17;
    f32(frame.sp + 0x18) = r15;
    int32_t v19 = i32(frame.sp + 8);
    u64(self + 0xC) = u64(frame.sp);
    i32(self + 0x14) = v19;
    f32(self + 8) = r14 * r17 - r15 * r16;
    f32(self + 4) = r13 * r16 - r14 * r15;
    f32(self) = r15 * r15 - r13 * r17;
    if (self + 0x18 != self && self + 0x18 != self + 0xC) {
        Num r31 = f32(self + 8);
        f32(self + 0x18) = f32(self + 4) * f32(self + 0x14) - r31 * f32(self + 0x10);
        f32(self + 0x1C) = r31 * f32(self + 0xC) - f32(self) * f32(self + 0x14);
        f32(self + 0x20) = f32(self) * f32(self + 0x10) - f32(self + 4) * f32(self + 0xC);
    } else {
        Num r46 = f32(self + 0x10);
        Num r47 = f32(self + 0x14);
        Num r48 = f32(self + 4);
        Num r49 = f32(self + 8);
        Num r50 = f32(self + 0xC);
        Num r53 = f32(self);
        f32(self + 0x18) = r48 * r47 - r49 * r46;
        f32(self + 0x20) = r53 * r46 - r48 * r50;
        f32(self + 0x1C) = r49 * r50 - r53 * r47;
    }
    return ret(self + 0xC);
}
DECOMP_PORT(0032C5F8, kDiffNoResult)

// CarFlagsReadModels
static void decomp_0032C738(void) {
    Frame frame(0x110);
    int32_t v20;
    int32_t v4 = 0;
    for (;;) {
        v20 = v4 < call(f_00213260, 0x32C8E0);
        if (v20 == 0) return ret(v20);
        int32_t v33 = call(f_00213238, 0x32C788, v4);
        call(f_003A7068, 0x32C7A4, frame.sp, 0x424058 /* "%s.car/efx.val" */, v33 + 0xF8);
        if (call(f_001326F8, 0x32C7AC, frame.sp) == 0) {
            ++v4;
        } else {
            if (call(f_0032C538, 0x32C7BC, v33 + 0xB4) != 0) {
                int32_t v56 = call(f_00134DD0, 0x32C7D0, frame.sp);
                if (call_at(i32(i32(v56) + 0x10), 0x32C7E8, v56, 0x424068 /* "carflag" */) == 0) {
                    call(f_00331E48, 0x32C8CC, 0x424070 /* "carflag: %s has no carflag entry" */, v33 + 0xF8);
                } else {
                    int32_t v70 = car_flags::model_count();
                    int32_t v75 = call_at(i32(i32(v56) + 8), 0x32C808, v56, 0x424068 /* "carflag" */);
                    int32_t v84 = car_flags::models();
                    int32_t v88 = v70 * 0x38 + v84;
                    call_at(i32(i32(v75) + 0x34), 0x32C834, frame.sp + 0x60, v75, 0x424048 /* "offset" */, v84);
                    u64(frame.sp + 0x40) = u64(frame.sp + 0x60);
                    i32(frame.sp + 0x48) = i32(frame.sp + 0x68);
                    call_at(i32(i32(v75) + 0x34), 0x32C864, frame.sp + 0x60, v75, 0x424050 /* "axis" */);
                    u64(frame.sp + 0x50) = u64(frame.sp + 0x60);
                    i32(frame.sp + 0x58) = i32(frame.sp + 0x68);
                    int32_t v109 = i32(frame.sp + 0x48);
                    u64(v88 + 0x24) = u64(frame.sp + 0x40);
                    i32(v88 + 0x2C) = v109;
                    call(f_0032C5F8, 0x32C8A0, v88, frame.sp + 0x50);
                    int32_t v114 = car_flags::model_count();
                    i32(v114 * 0x38 + car_flags::models() + 0x30) = v4;
                    car_flags::model_count() = v114 + 1;
                }
                call(f_00134D60, 0x32C8D4, v56);
            }
            ++v4;
        }
    }
}
DECOMP_PORT(0032C738, kDiffNoResult)

// CarFlagHang
static void decomp_0032C918(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v18 = car_flags::poles() + self * 0x30;
    Num r22 = f32(v18 + 0xC);
    Num r24 = f32(v18 + 0x24);
    int32_t v25 = i32(0x3DC1A8) + self * 0x68;
    i32(v25 + 0x64) = v25 + 0x30;
    i32(v25 + 0x60) = v25;
    Num r30 = r24 + r22 * 0.3f;
    f32(frame.sp) = r30;
    f32(frame.sp + 4) = f32(v18 + 0x28) + f32(v18 + 0x10) * 0.3f;
    f32(frame.sp + 8) = f32(v18 + 0x2C) + f32(v18 + 0x14) * 0.3f;
    f32(frame.sp + 0x10) = f32(v18 + 0x24) + f32(v18 + 0xC) * 0.6f;
    f32(frame.sp + 0x14) = f32(v18 + 0x28) + f32(v18 + 0x10) * 0.6f;
    f32(frame.sp + 0x18) = f32(v18 + 0x2C) + f32(v18 + 0x14) * 0.6f;
    f32(v25) = r30 + f32(v18) * 0.15f;
    f32(v25 + 4) = f32(frame.sp + 4) + f32(v18 + 4) * 0.15f;
    f32(v25 + 8) = f32(frame.sp + 8) + f32(v18 + 8) * 0.15f;
    f32(v25 + 0xC) = f32(frame.sp + 0x10) + f32(v18) * 0.15f;
    f32(v25 + 0x10) = f32(frame.sp + 0x14) + f32(v18 + 4) * 0.15f;
    f32(v25 + 0x14) = f32(frame.sp + 0x18) + f32(v18 + 8) * 0.15f;
    f32(v25 + 0x18) = f32(frame.sp) + f32(v18) * 0.3f;
    f32(v25 + 0x1C) = f32(frame.sp + 4) + f32(v18 + 4) * 0.3f;
    f32(v25 + 0x20) = f32(frame.sp + 8) + f32(v18 + 8) * 0.3f;
    f32(v25 + 0x24) = f32(frame.sp + 0x10) + f32(v18) * 0.3f;
    f32(v25 + 0x28) = f32(frame.sp + 0x14) + f32(v18 + 4) * 0.3f;
    f32(v25 + 0x2C) = f32(frame.sp + 0x18) + f32(v18 + 8) * 0.3f;
    u64(v25 + 0x30) = u64(v25);
    i32(v25 + 0x38) = i32(v25 + 8);
    int32_t v106 = i32(v25 + 0x64);
    int32_t v107 = i32(v25 + 0x60);
    int32_t v109 = i32(v107 + 0x14);
    u64(v106 + 0xC) = u64(v107 + 0xC);
    i32(v106 + 0x14) = v109;
    int32_t v110 = i32(v25 + 0x60);
    int32_t v111 = i32(v25 + 0x64);
    int32_t v113 = i32(v110 + 0x20);
    u64(v111 + 0x18) = u64(v110 + 0x18);
    i32(v111 + 0x20) = v113;
    int32_t v114 = i32(v25 + 0x60);
    int32_t v115 = i32(v25 + 0x64);
    int32_t v117 = i32(v114 + 0x2C);
    u64(v115 + 0x24) = u64(v114 + 0x24);
    i32(v115 + 0x2C) = v117;
    i32(self * 0x38 + car_flags::models() + 0x34) = 0;
    return ret(0x38);
}
DECOMP_PORT(0032C918, kDiffNoResult)

// CarFlagsMovePoles
static void decomp_0032CB88(void) {
    Frame frame(0x60);
    int32_t v5 = car_flags::model_count();
    int32_t i = 0;
    if (v5 > 0) {
        for (;;) {
            int32_t v17 = i * 0x38;
            int32_t v20 = call(f_002E8768, 0x32CBD4, i32(v17 + car_flags::models() + 0x30));
            int32_t v30 = v17 + car_flags::models();
            int32_t v31 = i * 0x30 + car_flags::poles();
            if (v31 + 0x24 != v30 + 0x24) {
                f32(v31 + 0x24) = f32(v30 + 0x24) * f32(v20) + f32(v30 + 0x28) * f32(v20 + 0xC) + f32(v30 + 0x2C) * f32(v20 + 0x18);
                f32(v31 + 0x28) = f32(v30 + 0x24) * f32(v20 + 4) + f32(v30 + 0x28) * f32(v20 + 0x10) + f32(v30 + 0x2C) * f32(v20 + 0x1C);
                f32(v31 + 0x2C) = f32(v30 + 0x24) * f32(v20 + 8) + f32(v30 + 0x28) * f32(v20 + 0x14) + f32(v30 + 0x2C) * f32(v20 + 0x20);
            } else {
                Num r34 = f32(v30 + 0x24);
                Num r35 = f32(v31 + 0x28);
                Num r36 = f32(v31 + 0x2C);
                Num r43 = f32(v20 + 4);
                Num r44 = f32(v20 + 0x1C);
                Num r45 = f32(v20 + 0x10);
                Num r49 = f32(v20 + 8);
                Num r50 = f32(v20 + 0x14);
                Num r51 = f32(v20 + 0x20);
                f32(v30 + 0x24) = r34 * f32(v20) + r35 * f32(v20 + 0xC) + r36 * f32(v20 + 0x18);
                f32(v31 + 0x28) = r34 * r43 + r35 * r45 + r36 * r44;
                f32(v31 + 0x2C) = r34 * r49 + r35 * r50 + r36 * r51;
            }
            f32(v31 + 0x24) = f32(v31 + 0x24) + f32(v20 + 0x24);
            f32(v31 + 0x28) = f32(v31 + 0x28) + f32(v20 + 0x28);
            f32(v31 + 0x2C) = f32(v31 + 0x2C) + f32(v20 + 0x2C);
            if (v31 != v30 && v31 != v20) {
                f32(v31) = f32(v20) * f32(v30) + f32(v20 + 0xC) * f32(v30 + 4) + f32(v20 + 0x18) * f32(v30 + 8);
                f32(v31 + 0xC) = f32(v20) * f32(v30 + 0xC) + f32(v20 + 0xC) * f32(v30 + 0x10) + f32(v20 + 0x18) * f32(v30 + 0x14);
                f32(v31 + 0x18) = f32(v20) * f32(v30 + 0x18) + f32(v20 + 0xC) * f32(v30 + 0x1C) + f32(v20 + 0x18) * f32(v30 + 0x20);
                f32(v31 + 4) = f32(v20 + 4) * f32(v30) + f32(v20 + 0x10) * f32(v30 + 4) + f32(v20 + 0x1C) * f32(v30 + 8);
                f32(v31 + 0x10) = f32(v20 + 4) * f32(v30 + 0xC) + f32(v20 + 0x10) * f32(v30 + 0x10) + f32(v20 + 0x1C) * f32(v30 + 0x14);
                f32(v31 + 0x1C) = f32(v20 + 4) * f32(v30 + 0x18) + f32(v20 + 0x10) * f32(v30 + 0x1C) + f32(v20 + 0x1C) * f32(v30 + 0x20);
                f32(v31 + 8) = f32(v20 + 8) * f32(v30) + f32(v20 + 0x14) * f32(v30 + 4) + f32(v20 + 0x20) * f32(v30 + 8);
                f32(v31 + 0x14) = f32(v20 + 8) * f32(v30 + 0xC) + f32(v20 + 0x14) * f32(v30 + 0x10) + f32(v20 + 0x20) * f32(v30 + 0x14);
                f32(v31 + 0x20) = f32(v20 + 8) * f32(v30 + 0x18) + f32(v20 + 0x14) * f32(v30 + 0x1C) + f32(v20 + 0x20) * f32(v30 + 0x20);
            } else {
                Num r173 = f32(v20 + 0xC);
                Num r174 = f32(v20 + 0x18);
                Num r175 = f32(v20);
                Num r176 = f32(v30);
                Num r177 = f32(v30 + 4);
                Num r178 = f32(v30 + 8);
                Num r179 = f32(v30 + 0xC);
                Num r183 = f32(v30 + 0x10);
                Num r184 = f32(v30 + 0x14);
                Num r185 = f32(v30 + 0x20);
                Num r189 = f32(v30 + 0x18);
                Num r190 = f32(v30 + 0x1C);
                Num r194 = f32(v20 + 4);
                Num r195 = f32(v20 + 0x10);
                Num r196 = f32(v20 + 0x1C);
                Num r197 = f32(v20 + 0x20);
                Num r201 = f32(v20 + 8);
                Num r205 = f32(v20 + 0x14);
                f32(v31 + 0x20) = r201 * r189 + r205 * r190 + r197 * r185;
                f32(v31) = r175 * r176 + r173 * r177 + r174 * r178;
                f32(v31 + 0xC) = r175 * r179 + r173 * r183 + r174 * r184;
                f32(v31 + 0x18) = r175 * r189 + r173 * r190 + r174 * r185;
                f32(v31 + 4) = r194 * r176 + r195 * r177 + r196 * r178;
                f32(v31 + 0x10) = r194 * r179 + r195 * r183 + r196 * r184;
                f32(v31 + 0x1C) = r194 * r189 + r195 * r190 + r196 * r185;
                f32(v31 + 8) = r201 * r176 + r205 * r177 + r197 * r178;
                f32(v31 + 0x14) = r201 * r179 + r205 * r183 + r197 * r184;
            }
            int32_t v225 = car_flags::model_count();
            if (i32(i * 0x38 + car_flags::models() + 0x34) != 0) {
                call(f_0032C918, 0x32CF7C, i);
                v225 = car_flags::model_count();
            }
            ++i;
            v5 = i < v225;
            if (v5 == 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0032CB88, kDiffNoResult)

// CarFlagsDrawPoles
static void decomp_0032CFB0(void) {
    Frame frame(0x50);
    int32_t v5 = car_flags::model_count();
    int32_t i = 0;
    if (v5 > 0) {
        v5 = 0x38;
        for (;;) {
            int32_t v14 = i * v5;
            int32_t v15 = v14 + car_flags::models();
            int32_t v18 = car_flags::model_count();
            if (i32(v15 + 0x34) != 0) {
                int32_t v20 = call(f_002E8768, 0x32D000, i32(v15 + 0x30));
                int32_t v31 = i * 0x30 + car_flags::poles();
                int32_t v32 = v14 + car_flags::models();
                if (v31 + 0x24 != v32 + 0x24) {
                    f32(v31 + 0x24) = f32(v32 + 0x24) * f32(v20) + f32(v32 + 0x28) * f32(v20 + 0xC) + f32(v32 + 0x2C) * f32(v20 + 0x18);
                    f32(v31 + 0x28) = f32(v32 + 0x24) * f32(v20 + 4) + f32(v32 + 0x28) * f32(v20 + 0x10) + f32(v32 + 0x2C) * f32(v20 + 0x1C);
                    f32(v31 + 0x2C) = f32(v32 + 0x24) * f32(v20 + 8) + f32(v32 + 0x28) * f32(v20 + 0x14) + f32(v32 + 0x2C) * f32(v20 + 0x20);
                } else {
                    Num r35 = f32(v32 + 0x24);
                    Num r36 = f32(v31 + 0x28);
                    Num r37 = f32(v31 + 0x2C);
                    Num r44 = f32(v20 + 4);
                    Num r45 = f32(v20 + 0x1C);
                    Num r46 = f32(v20 + 0x10);
                    Num r50 = f32(v20 + 8);
                    Num r51 = f32(v20 + 0x14);
                    Num r52 = f32(v20 + 0x20);
                    f32(v32 + 0x24) = r35 * f32(v20) + r36 * f32(v20 + 0xC) + r37 * f32(v20 + 0x18);
                    f32(v31 + 0x28) = r35 * r44 + r36 * r46 + r37 * r45;
                    f32(v31 + 0x2C) = r35 * r50 + r36 * r51 + r37 * r52;
                }
                f32(v31 + 0x24) = f32(v31 + 0x24) + f32(v20 + 0x24);
                f32(v31 + 0x28) = f32(v31 + 0x28) + f32(v20 + 0x28);
                f32(v31 + 0x2C) = f32(v31 + 0x2C) + f32(v20 + 0x2C);
                if (v31 != v32 && v31 != v20) {
                    f32(v31) = f32(v20) * f32(v32) + f32(v20 + 0xC) * f32(v32 + 4) + f32(v20 + 0x18) * f32(v32 + 8);
                    f32(v31 + 0xC) = f32(v20) * f32(v32 + 0xC) + f32(v20 + 0xC) * f32(v32 + 0x10) + f32(v20 + 0x18) * f32(v32 + 0x14);
                    f32(v31 + 0x18) = f32(v20) * f32(v32 + 0x18) + f32(v20 + 0xC) * f32(v32 + 0x1C) + f32(v20 + 0x18) * f32(v32 + 0x20);
                    f32(v31 + 4) = f32(v20 + 4) * f32(v32) + f32(v20 + 0x10) * f32(v32 + 4) + f32(v20 + 0x1C) * f32(v32 + 8);
                    f32(v31 + 0x10) = f32(v20 + 4) * f32(v32 + 0xC) + f32(v20 + 0x10) * f32(v32 + 0x10) + f32(v20 + 0x1C) * f32(v32 + 0x14);
                    f32(v31 + 0x1C) = f32(v20 + 4) * f32(v32 + 0x18) + f32(v20 + 0x10) * f32(v32 + 0x1C) + f32(v20 + 0x1C) * f32(v32 + 0x20);
                    f32(v31 + 8) = f32(v20 + 8) * f32(v32) + f32(v20 + 0x14) * f32(v32 + 4) + f32(v20 + 0x20) * f32(v32 + 8);
                    f32(v31 + 0x14) = f32(v20 + 8) * f32(v32 + 0xC) + f32(v20 + 0x14) * f32(v32 + 0x10) + f32(v20 + 0x20) * f32(v32 + 0x14);
                    f32(v31 + 0x20) = f32(v20 + 8) * f32(v32 + 0x18) + f32(v20 + 0x14) * f32(v32 + 0x1C) + f32(v20 + 0x20) * f32(v32 + 0x20);
                } else {
                    Num r174 = f32(v20 + 0xC);
                    Num r175 = f32(v20 + 0x18);
                    Num r176 = f32(v20);
                    Num r177 = f32(v32);
                    Num r178 = f32(v32 + 4);
                    Num r179 = f32(v32 + 8);
                    Num r180 = f32(v32 + 0xC);
                    Num r184 = f32(v32 + 0x10);
                    Num r185 = f32(v32 + 0x14);
                    Num r186 = f32(v32 + 0x20);
                    Num r190 = f32(v32 + 0x18);
                    Num r191 = f32(v32 + 0x1C);
                    Num r195 = f32(v20 + 4);
                    Num r196 = f32(v20 + 0x10);
                    Num r197 = f32(v20 + 0x1C);
                    Num r198 = f32(v20 + 0x20);
                    Num r202 = f32(v20 + 8);
                    Num r206 = f32(v20 + 0x14);
                    f32(v31 + 0x20) = r202 * r190 + r206 * r191 + r198 * r186;
                    f32(v31) = r176 * r177 + r174 * r178 + r175 * r179;
                    f32(v31 + 0xC) = r176 * r180 + r174 * r184 + r175 * r185;
                    f32(v31 + 0x18) = r176 * r190 + r174 * r191 + r175 * r186;
                    f32(v31 + 4) = r195 * r177 + r196 * r178 + r197 * r179;
                    f32(v31 + 0x10) = r195 * r180 + r196 * r184 + r197 * r185;
                    f32(v31 + 0x1C) = r195 * r190 + r196 * r191 + r197 * r186;
                    f32(v31 + 8) = r202 * r177 + r206 * r178 + r198 * r179;
                    f32(v31 + 0x14) = r202 * r180 + r206 * r184 + r198 * r185;
                }
                call(f_0032C918, 0x32D390, i);
                v18 = car_flags::model_count();
            }
            ++i;
            v5 = 0x38;
            if (i >= v18) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0032CFB0, kDiffNoResult)

// CarFlagsWind
static void decomp_0032D3C0(void) {
    Frame frame(0x30);
    call(f_00211460, 0x32D3D0, frame.sp);
    int32_t v12 = 0;
    int32_t v21 = car_flags::model_count();
    f32(frame.sp) = f32(frame.sp) * 0.000055555563f;
    f32(frame.sp + 8) = f32(frame.sp + 8) * 0.000055555563f;
    f32(frame.sp + 4) = f32(frame.sp + 4) * 0.000055555563f - 0.00054500013f;
    if (v21 > 0) {
        for (;;) {
            int32_t v29 = v12 + 1;
            int32_t v33 = 3;
            int32_t v37 = i32(0x3DC1A8) + v12 * 0x68;
            int32_t v38 = i32(v37 + 0x60);
            int32_t v39 = i32(v37 + 0x64);
            int32_t v40 = v38;
            int32_t v41 = v39;
            for (;;) {
                int32_t v43 = v40 + 0xC;
                int32_t v45 = v41 + 0xC;
                v33 -= 2;
                Num r49 = f32(frame.sp) + f32(v40) * 1.98f;
                f32(frame.sp + 0x10) = r49;
                f32(frame.sp + 0x14) = f32(frame.sp + 4) + f32(v40 + 4) * 1.98f;
                f32(frame.sp + 0x18) = f32(frame.sp + 8) + f32(v40 + 8) * 1.98f;
                f32(v41) = r49 + f32(v41) * -0.98f;
                f32(v41 + 4) = f32(frame.sp + 0x14) + f32(v41 + 4) * -0.98f;
                f32(v41 + 8) = f32(frame.sp + 0x18) + f32(v41 + 8) * -0.98f;
                Num r67 = f32(v40 + 0xC);
                v40 += 0x18;
                Num r72 = f32(frame.sp) + r67 * 1.98f;
                f32(frame.sp + 0x10) = r72;
                f32(frame.sp + 0x14) = f32(frame.sp + 4) + f32(v43 + 4) * 1.98f;
                f32(frame.sp + 0x18) = f32(frame.sp + 8) + f32(v43 + 8) * 1.98f;
                f32(v41 + 0xC) = r72 + f32(v41 + 0xC) * -0.98f;
                v41 += 0x18;
                f32(v45 + 4) = f32(frame.sp + 0x14) + f32(v45 + 4) * -0.98f;
                f32(v45 + 8) = f32(frame.sp + 0x18) + f32(v45 + 8) * -0.98f;
                if (v33 < 0) {
                    int32_t v90 = car_flags::model_count();
                    v12 = v29;
                    i32(v37 + 0x64) = v38;
                    v21 = v12 < v90;
                    i32(v37 + 0x60) = v39;
                    if (v21 != 0) break;
                    return ret(v21);
                }
            }
        }
    }
    return ret(v21);
}
DECOMP_PORT(0032D3C0, kDiffNoResult)

// CarFlagsMoveCloth
static void decomp_0032D590(void) {
    Frame frame(0x90);
    int32_t v5 = car_flags::model_count();
    int32_t i = 0;
    if (v5 > 0) {
        for (;;) {
            call(f_002E8768, 0x32D5E0, i32(car_flags::models() + i * 0x38 + 0x30));
            int32_t v28 = i * 0x30;
            int32_t v36 = i * 0x68;
            ++i;
            int32_t v43 = car_flags::poles() + v28;
            v5 = i32(i32(0x3DC1A8) + v36 + 0x60);
            Num r56 = f32(v43 + 0x24) + f32(v43 + 0xC) * 0.3f;
            f32(frame.sp) = r56;
            Num r64 = f32(v43 + 0x28) + f32(v43 + 0x10) * 0.3f;
            f32(frame.sp + 4) = r64;
            Num r68 = f32(v43 + 0x2C) + f32(v43 + 0x14) * 0.3f;
            f32(frame.sp + 8) = r68;
            f32(frame.sp + 0x10) = f32(v43 + 0x24) + f32(v43 + 0xC) * 0.6f;
            f32(frame.sp + 0x14) = f32(v43 + 0x28) + f32(v43 + 0x10) * 0.6f;
            f32(frame.sp + 0x18) = f32(v43 + 0x2C) + f32(v43 + 0x14) * 0.6f;
            Num r82 = r56 - f32(v5);
            f32(frame.sp + 0x20) = r82;
            Num r84 = r64 - f32(v5 + 4);
            f32(frame.sp + 0x24) = r84;
            Num r86 = r68 - f32(v5 + 8);
            f32(frame.sp + 0x28) = r86;
            Num r95 = 0.5f - 0.0225f / (r82 * r82 + r84 * r84 + r86 * r86 + 0.0225f);
            f32(v5) = f32(v5) + r82 * r95;
            f32(v5 + 4) = f32(v5 + 4) + f32(frame.sp + 0x24) * r95;
            f32(v5 + 8) = f32(v5 + 8) + f32(frame.sp + 0x28) * r95;
            Num r107 = f32(frame.sp + 0x10) - f32(v5 + 0xC);
            f32(frame.sp + 0x20) = r107;
            Num r110 = f32(frame.sp + 0x14) - f32(v5 + 0x10);
            f32(frame.sp + 0x24) = r110;
            Num r112 = f32(frame.sp + 0x18) - f32(v5 + 0x14);
            f32(frame.sp + 0x28) = r112;
            Num r119 = 0.5f - 0.0225f / (r107 * r107 + r110 * r110 + r112 * r112 + 0.0225f);
            f32(v5 + 0xC) = f32(v5 + 0xC) + r107 * r119;
            f32(v5 + 0x10) = f32(v5 + 0x10) + f32(frame.sp + 0x24) * r119;
            f32(v5 + 0x14) = f32(v5 + 0x14) + f32(frame.sp + 0x28) * r119;
            Num r132 = f32(v5 + 0x18) - f32(v5);
            f32(frame.sp + 0x20) = r132;
            Num r135 = f32(v5 + 0x1C) - f32(v5 + 4);
            f32(frame.sp + 0x24) = r135;
            Num r138 = f32(v5 + 0x20) - f32(v5 + 8);
            f32(frame.sp + 0x28) = r138;
            Num r147 = 0.5f - 0.0225f / (r132 * r132 + r135 * r135 + r138 * r138 + 0.0225f);
            Num r148 = r147 * 0.5f;
            Num r149 = r147 * -0.5f;
            f32(v5) = f32(v5) + r132 * r148;
            f32(v5 + 4) = f32(v5 + 4) + f32(frame.sp + 0x24) * r148;
            f32(v5 + 8) = f32(v5 + 8) + f32(frame.sp + 0x28) * r148;
            f32(v5 + 0x18) = f32(v5 + 0x18) + f32(frame.sp + 0x20) * r149;
            f32(v5 + 0x1C) = f32(v5 + 0x1C) + f32(frame.sp + 0x24) * r149;
            f32(v5 + 0x20) = f32(v5 + 0x20) + f32(frame.sp + 0x28) * r149;
            Num r172 = f32(v5 + 0x24) - f32(v5 + 0xC);
            f32(frame.sp + 0x20) = r172;
            Num r175 = f32(v5 + 0x28) - f32(v5 + 0x10);
            f32(frame.sp + 0x24) = r175;
            Num r178 = f32(v5 + 0x2C) - f32(v5 + 0x14);
            f32(frame.sp + 0x28) = r178;
            Num r185 = 0.5f - 0.0225f / (r172 * r172 + r175 * r175 + r178 * r178 + 0.0225f);
            Num r186 = r185 * 0.5f;
            Num r187 = r185 * -0.5f;
            f32(v5 + 0xC) = f32(v5 + 0xC) + r172 * r186;
            f32(v5 + 0x10) = f32(v5 + 0x10) + f32(frame.sp + 0x24) * r186;
            f32(v5 + 0x14) = f32(v5 + 0x14) + f32(frame.sp + 0x28) * r186;
            f32(v5 + 0x24) = f32(v5 + 0x24) + f32(frame.sp + 0x20) * r187;
            f32(v5 + 0x28) = f32(v5 + 0x28) + f32(frame.sp + 0x24) * r187;
            f32(v5 + 0x2C) = f32(v5 + 0x2C) + f32(frame.sp + 0x28) * r187;
            Num r212 = f32(v5 + 0xC) - f32(v5);
            f32(frame.sp + 0x20) = r212;
            Num r215 = f32(v5 + 0x10) - f32(v5 + 4);
            f32(frame.sp + 0x24) = r215;
            Num r218 = f32(v5 + 0x14) - f32(v5 + 8);
            f32(frame.sp + 0x28) = r218;
            Num r228 = 0.5f - 0.09f / (r212 * r212 + r215 * r215 + r218 * r218 + 0.09f);
            Num r229 = r228 * 0.5f;
            Num r230 = r228 * -0.5f;
            f32(v5) = f32(v5) + r212 * r229;
            f32(v5 + 4) = f32(v5 + 4) + f32(frame.sp + 0x24) * r229;
            f32(v5 + 8) = f32(v5 + 8) + f32(frame.sp + 0x28) * r229;
            f32(v5 + 0xC) = f32(v5 + 0xC) + f32(frame.sp + 0x20) * r230;
            f32(v5 + 0x10) = f32(v5 + 0x10) + f32(frame.sp + 0x24) * r230;
            f32(v5 + 0x14) = f32(v5 + 0x14) + f32(frame.sp + 0x28) * r230;
            Num r252 = f32(v5 + 0x24) - f32(v5 + 0x18);
            f32(frame.sp + 0x20) = r252;
            Num r255 = f32(v5 + 0x28) - f32(v5 + 0x1C);
            f32(frame.sp + 0x24) = r255;
            Num r258 = f32(v5 + 0x2C) - f32(v5 + 0x20);
            f32(frame.sp + 0x28) = r258;
            int32_t v266 = i < car_flags::model_count();
            Num r267 = 0.5f - 0.09f / (r252 * r252 + r255 * r255 + r258 * r258 + 0.09f);
            Num r268 = r267 * 0.5f;
            Num r269 = r267 * -0.5f;
            f32(v5 + 0x18) = f32(v5 + 0x18) + r252 * r268;
            f32(v5 + 0x1C) = f32(v5 + 0x1C) + f32(frame.sp + 0x24) * r268;
            f32(v5 + 0x20) = f32(v5 + 0x20) + f32(frame.sp + 0x28) * r268;
            f32(v5 + 0x24) = f32(v5 + 0x24) + f32(frame.sp + 0x20) * r269;
            f32(v5 + 0x28) = f32(v5 + 0x28) + f32(frame.sp + 0x24) * r269;
            f32(v5 + 0x2C) = f32(v5 + 0x2C) + f32(frame.sp + 0x28) * r269;
            if (v266 == 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0032D590, kDiffNoResult)

// CarFlagsStep
static void decomp_0032DB08(void) {
    Frame frame(0x10);
    if (abs(call_f(f_002114B0, 0x32DB18)) <= 1.1920929e-07f) return ret(1);
    call(f_0032CB88, 0x32DB4C);
    call(f_0032D3C0, 0x32DB54);
    return tail(frame, f_0032D590);
}
DECOMP_PORT(0032DB08, kDiffNoResult)

// CarFlagsDrawCloth
static void decomp_0032DB68(void) {
    Frame frame(0x110);
    int32_t v128;
    Num r129;
    int32_t v131;
    int32_t v135;
    int32_t v142;
    Num r143;
    int32_t v157;
    Num r160;
    uint64_t v33;
    uint64_t v34;
    int32_t v35;
    int32_t v36;
    uint64_t v39;
    uint64_t v40;
    int32_t v41;
    int32_t i;
    int32_t v171;
    int32_t v179;
    int32_t v56;
    int32_t v185;
    int32_t v61;
    int32_t v193;
    int32_t v66;
    int32_t v70;
    int32_t v96;
    int32_t v101;
    Num r110;
    int32_t v111;
    int32_t v113;
    int32_t v116;
    Num r117;
    call(f_0034F8D0, 0x32DBAC, i32(0x3DC1BC));
    if (call(f_0035DF10, 0x32DBBC, car_flags::model_count() * 6) != 0) {
        v33 = u64(0x4240A0);
        v34 = u64(0x4240A8);
        u64(frame.sp) = u64(0x424098);
        u64(frame.sp + 8) = v33;
        u64(frame.sp + 0x10) = v34;
        v35 = 1;
        v36 = car_flags::model_count();
        v39 = u64(0x4240B8);
        v40 = u64(0x4240C0);
        u64(frame.sp + 0x20) = u64(0x4240B0);
        u64(frame.sp + 0x28) = v39;
        u64(frame.sp + 0x30) = v40;
        v41 = 0;
        if (v36 > 0) {
            for (;;) {
                if (call(f_002112E8, 0x32DC70, -1) == v41) {
                    v56 = call(f_002112B8, 0x32DC80, -1);
                    v61 = 0;
                    if ((uint32_t)v56 < (uint32_t)3) goto L32DEB4;
                    if (v56 != 0xA) v61 = v56 != 0xB;
                    if (v61 == 0) goto L32DEB4;
                }
                v66 = call(f_00120C80, 0x32DCB4);
                v70 = call(f_00125388, 0x32DCBC, v66);
                if (((i32(v70 + 8) >> 9) & 1) == 0 || call(f_001D9F98, 0x32DCD8, v41) != 0) {
                    v96 = car_flags::poles() + v41 * 0x30;
                    v101 = i32(v41 * 0x38 + car_flags::models() + 0x30);
                    r110 = f32(v96 + 0x24) + f32(v96 + 0xC) * 0.3f;
                    v111 = visual_car(v101 * 4 + 0x3D1C90);
                    v113 = i32(0x3DC1A8);
                    v116 = v41 * 0x68;
                    r117 = f32(v111 + 0x554);
                    f32(frame.sp + 0x40) = r110;
                    v35 = 0;
                    v128 = to_int(r117 * 255.0f);
                    r129 = f32(v96 + 0x28) + f32(v96 + 0x10) * 0.3f;
                    v131 = 0 >= v128 ? 0 : v128;
                    f32(frame.sp + 0x44) = r129;
                    v135 = (0xFE >= v131 ? v131 : 0xFF) & 0xFF;
                    v142 = v135 | (int32_t)0xFF000000u | ((v135 * 0x100) | (v135 << 0x10));
                    r143 = f32(v96 + 0x2C) + f32(v96 + 0x14) * 0.3f;
                    f32(frame.sp + 0x48) = r143;
                    f32(frame.sp + 0x50) = f32(v96 + 0x24) + f32(v96 + 0xC) * 0.6f;
                    f32(frame.sp + 0x54) = f32(v96 + 0x28) + f32(v96 + 0x10) * 0.6f;
                    f32(frame.sp + 0x58) = f32(v96 + 0x2C) + f32(v96 + 0x14) * 0.6f;
                    v157 = call(f_00361708, 0x32DE18, v142, 0, r110, r129, r143, Num(f32(frame.sp)), Num(f32(frame.sp + 0x20)));
                    r160 = f32(frame.sp + 4);
                    if (v157 == 0) {
                        v35 = call(f_00361708, 0x32DE3C, v142, 0, Num(f32(frame.sp + 0x50)), Num(f32(frame.sp + 0x54)), Num(f32(frame.sp + 0x58)), r160, Num(f32(frame.sp + 0x24))) == 0 ? 1 : v35;
                        i = 0;
                        if (v35 != 0) {
                            v171 = v41 + 1;
                            for (;;) {
                                v179 = i * 4 + 8;
                                v185 = i32(v113 + v116 + 0x60) + i * 0xC;
                                ++i;
                                v35 = call(f_00361708, 0x32DE98, v142, 1, Num(f32(v185)), Num(f32(v185 + 4)), Num(f32(v185 + 8)), Num(f32(frame.sp + v179)), Num(f32(frame.sp + v179 + 0x20))) == 0;
                                v193 = i < 4;
                                if (v35 == 0) goto L32DEB8;
                                if (v193 == 0) {
                                    v41 = v171;
                                    goto L32DEBC;
                                }
                            }
                        }
                    }
                }
L32DEB4:
                v171 = v41 + 1;
L32DEB8:
                v41 = v171;
L32DEBC:
                if (v35 == 0 || v171 >= car_flags::model_count()) break;
            }
        }
        call(f_00361BC8, 0x32DED8);
    }
    return ret(call(f_0034F888, 0x32DEE0));
}
DECOMP_PORT(0032DB68, kDiffNoResult)

// CarFlagsStaticInit
static void decomp_0032DF18(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x32DF2C, 0x4AF190));
}
DECOMP_PORT(0032DF18, 0)

// CarFlagOnBreak
static void decomp_0032DF38(void) {
    const int32_t self = arg(0);
    int32_t v18;
    int32_t i = 0;
    if (car_flags::model_count() > 0) {
        int32_t v5 = i32(self);
        int32_t v6 = car_flags::models();
        int32_t v9 = car_flags::model_count();
        if (v5 != i32(v6 + 0x30)) {
            for (;;) {
                ++i;
                if (i >= v9) break;
                v18 = i * 0x38 + car_flags::models();
                if (v5 == i32(v18 + 0x30)) {
                    i32(v18 + 0x34) = 1;
                    break;
                }
                v9 = car_flags::model_count();
            }
        } else {
            i32(v6 + 0x34) = 1;
        }
    }
    return ret(4);
}
DECOMP_PORT(0032DF38, 0)

// CarFlagsHideOwn
static void decomp_0032DFA8(void) {
    Frame frame(0xA0);
    int32_t v32;
    int32_t v35;
    int32_t v5;
    int32_t i;
    int32_t v39;
    int32_t v49;
    int32_t v20;
    int32_t v27;
    v5 = car_flags::model_count();
    i = 0;
    if (v5 > 0) {
        v20 = 0;
        for (;;) {
            if (call(f_002112E8, 0x32E00C, -1) == i) {
                v27 = call(f_002112B8, 0x32E01C, -1);
                v32 = 0;
                if ((uint32_t)v27 < (uint32_t)3) goto L32E090;
                if (v27 != 0xA) v32 = v27 != 0xB;
                if (v32 == 0) goto L32E090;
            }
            v35 = call(f_00120C80, 0x32E04C);
            v39 = call(f_00125388, 0x32E054, v35);
            if (((i32(v39 + 8) >> 9) & 1) == 0) {
                v49 = i32(0x3DC1B8);
            } else {
                if (call(f_001D9F98, 0x32E070, i) == 0) goto L32E090;
                v49 = i32(0x3DC1B8);
            }
            call(f_0034BF90, 0x32E090, v49, car_flags::poles() + v20, i32(0x3DC1BC));
L32E090:
            ++i;
            v5 = i < car_flags::model_count();
            v20 += 0x30;
            if (v5 == 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0032DFA8, kDiffNoResult)

// CarFlagsReset
static void decomp_0032E0D8(void) {
    int32_t v1 = car_flags::model_count();
    int32_t i = 0;
    if (v1 > 0) {
        for (;;) {
            int32_t v8 = i * 0x38;
            ++i;
            int32_t v11 = i < car_flags::model_count();
            v1 = v8 + car_flags::models();
            i32(v1 + 0x34) = 1;
            if (v11 == 0) break;
        }
    }
    return ret(v1);
}
DECOMP_PORT(0032E0D8, kDiffNoResult)

// CarFlagTextureName
static void decomp_0032E120(void) {
    Frame frame(0x10);
    int32_t v14;
    int32_t v3 = call(f_00120C80, 0x32E130);
    int32_t v7 = call(f_00125388, 0x32E138, v3);
    if (((i32(v7 + 8) >> 8) & 1) == 0) {
        v14 = i32(0x3DC1A4);
    } else {
        v14 = i32(0x3DC1A0);
    }
    return ret(v14);
}
DECOMP_PORT(0032E120, 0)

// CarFlagsEnd
static void decomp_0032E168(void) {
    Frame frame(0x50);
    call(f_0021CAF8, 0x32E19C, 0x32DF38);
    call(f_00351320, 0x32E1A4, i32(0x3DC1BC));
    i32(0x3DC1BC) = -1;
    call(f_0034B968, 0x32E1B0, i32(0x3DC1B8));
    int32_t v24 = car_flags::poles();
    i32(0x3DC1B8) = -1;
    if (v24 != 0) call(f_0012DC38, 0x32E1C4, v24);
    car_flags::poles() = 0;
    int32_t v29 = car_flags::models();
    if (v29 != 0) call(f_0012DC38, 0x32E1E0, v29);
    car_flags::models() = 0;
    int32_t v34 = i32(0x3DC1A8);
    if (v34 == 0) {
        i32(0x3DC1A8) = 0;
    } else {
        call(f_0012DC38, 0x32E1F8, v34);
        i32(0x3DC1A8) = 0;
    }
    car_flags::model_count() = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(0032E168, kDiffNoResult)
