// Fireworks: sources, systems, lists and effects, and what sets them off (fireworks.val).
// Limits: free lists sized when a race loads: 848 bytes of sources, 976 of effects, 176 of lists, 176 of systems, 96 of spewers. An empty list
// prints "exceeded ... limit" and the firework is left out.
// Names it looks up (settings, widgets, parts): effect, name, spewer, system, type, particle, explosion, trail, spew, flipbook, max_count,
// num_per_spew, max_life, random_spread, gravity, drag, texture, radius, alpha_ramp, alpha_constant, shape, count, speed, axis, list, color,
// lifetime, smoke, delay, interval, loc, dir, trigger, events, stop, spew_rate, start_radius, end_radius, alpha, brightness, max_segments, source.
// Memory it takes, bytes: "list_node_t::pool" 36, "fw sys" 116, "fw sys" 68, "fw sys" 20, "fw sys" 8, "fw sys" 60, "fw sys" 72, "fwSource tab" 848,
// "fwEffect tab" 976, "fwList tab" 176, "fwSystem tab" 176, "fwSpewer tab" 96.
// State: 0x3DC120, 0x3DC124, 0x3DC0D8, 0x3DC0D4, 0x3DC0E4, 0x3DC0E0, 0x3DC0EC, 0x3DC0F8, 0x3DC108, 0x3DC104.
// Called by: texture_effects, effects, water.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/fireworks.h"

extern "C" {
void f_0010B000(void), f_00119290(void), f_00120C50(void), f_00120C80(void), f_00120DA8(void), f_00125388(void), f_0012DC30(void);
void f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012F3C8(void), f_0012FBC0(void), f_0012FBE0(void), f_0012FCF0(void);
void f_00134D60(void), f_0015FFF0(void), f_00211200(void), f_00211230(void), f_00211378(void), f_00211410(void), f_002114B0(void);
void f_002114D0(void), f_002117E8(void), f_002117F0(void), f_00212500(void), f_00212778(void), f_0021C658(void), f_002E8768(void);
void f_002F01B8(void), f_002F01F8(void), f_00303120(void), f_00303160(void), f_00303308(void), f_00308E10(void), f_003091D0(void);
void f_00309648(void), f_0030B0F8(void), f_00314AF8(void), f_00314B60(void), f_00314D00(void), f_00314E60(void), f_00314E78(void);
void f_00315330(void), f_003159E0(void), f_00315BE8(void), f_00316508(void), f_00316510(void), f_00316868(void), f_00316A50(void);
void f_00316D40(void), f_00316DA8(void), f_00316FC8(void), f_00317030(void), f_00317250(void), f_003175A0(void), f_00317780(void);
void f_00317898(void), f_00317DA0(void), f_00317E08(void), f_00318028(void), f_00318200(void), f_003183A0(void), f_003183C8(void);
void f_003185E8(void), f_003187C8(void), f_00318960(void), f_00318980(void), f_00318BE0(void), f_00318D00(void), f_00318E18(void);
void f_00319068(void), f_00319290(void), f_003192A0(void), f_00319308(void), f_00319388(void), f_003193F0(void), f_003194E0(void);
void f_00319710(void), f_00319808(void), f_003198A0(void), f_00319C48(void), f_00319CD0(void), f_00319D68(void), f_00319EA0(void);
void f_00319F20(void), f_0031A080(void), f_0031A178(void), f_0031A268(void), f_0031A300(void), f_0031A438(void), f_0031A560(void);
void f_0031A660(void), f_0031A6F8(void), f_0031ABE0(void), f_0031AC68(void), f_0031ADF8(void), f_0031AFD0(void), f_0031B0A8(void);
void f_0031B0B8(void), f_0031B5A8(void), f_0031B5F0(void), f_0031BC70(void), f_0031BCC0(void), f_0031BCC8(void), f_0031BCD0(void);
void f_0031BCD8(void), f_00331DF0(void), f_00331E48(void), f_0034CBE8(void), f_0034F888(void), f_0034F8D0(void), f_0034FC68(void);
void f_00351320(void), f_00355290(void), f_0035DF10(void), f_00361708(void), f_00361BC8(void), f_00363DE8(void), f_00363F18(void);
void f_00363F48(void), f_00363FB0(void), f_0039BB28(void), f_0039BD68(void), f_003A3CC8(void), f_003A5FD0(void), f_003A72D8(void);
void f_003A7648(void), f_003A7AB8(void), f_003A7C70(void);
}

using namespace decomp_lang;

// FireworkNodeNew
static void decomp_003148D0(void) {
    Frame frame(0x40);
    if (firework_files::nodes_in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x314908, 0x24, 0x422428 /* "list_node_t::pool" */);
        firework_files::node_pool() = call(f_0012FCF0, 0x31491C, v13, 0x422428 /* "list_node_t::pool" */, 0x20, 0x10);
    }
    int32_t v24 = call(f_0012FBE0, 0x314930, firework_files::node_pool());
    int32_t v28 = firework_files::nodes_in_use();
    if (v24 != 0) firework_files::nodes_in_use() = v28 + 1;
    return tail(frame, f_0012FBC0, firework_files::node_pool(), v24);
}
DECOMP_PORT(003148D0, 0)

// FireworksStartEffect
static void decomp_00314960(void) {
    Frame frame(0x90);
    int32_t v5 = firework_files::shared();
    i32(frame.sp + 0x10) = firework_files::of_track();
    i32(frame.sp + 0x14) = v5;
    uint64_t v13 = u64(frame.sp + 0x10);
    u64(frame.sp) = v13;
    int32_t v14 = i32(frame.sp);
    if (v14 != 0) {
        int32_t v16 = 0;
        for (;;) {
            v13 = call_at(i32(i32(v14) + 0xC), 0x314A38, v14, v16);
            if (v13 == 0) break;
            int32_t v31 = call_at(i32(i32(v14) + 0xC), 0x3149D8, v14, v16);
            int32_t v39 = call_at(i32(i32(v31) + 8), 0x3149EC, v31);
            if (call(f_003A72D8, 0x3149F8, v39, 0x422450 /* "effect" */) != 0) {
                ++v16;
            } else {
                int32_t v52 = call_at(i32(i32(v31) + 0x14), 0x314A14, v31, 0x422448 /* "name" */);
                v13 = call(f_003183C8, 0x314A1C, v52);
                ++v16;
                if (v13 == 0) return ret(v13);
            }
        }
    }
    int32_t v58 = i32(frame.sp + 4);
    int32_t v59 = 0;
    if (v58 != 0) {
        for (;;) {
            v13 = call_at(i32(i32(v58) + 0xC), 0x314AC8, v58, v59);
            if (v13 == 0) break;
            int32_t v74 = call_at(i32(i32(v58) + 0xC), 0x314A68, v58, v59);
            int32_t v82 = call_at(i32(i32(v74) + 8), 0x314A7C, v74);
            if (call(f_003A72D8, 0x314A88, v82, 0x422450 /* "effect" */) != 0) {
                ++v59;
            } else {
                int32_t v95 = call_at(i32(i32(v74) + 0x14), 0x314AA4, v74, 0x422448 /* "name" */);
                v13 = call(f_003183C8, 0x314AAC, v95);
                ++v59;
                if (v13 == 0) break;
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(00314960, 0)

// FireworkSparksDestroy
static void decomp_00314AF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4230F8;
    int32_t v9 = i32(self + 0x34);
    if (v9 != 0) call(f_0012DC38, 0x314B2C, v9);
    i32(self + 0x34) = 0;
    call(f_00351320, 0x314B38, i32(self + 0x30));
    i32(self + 0x30) = -1;
    return tail(frame, f_0031BC70, self, b);
}
DECOMP_PORT(00314AF8, 0)

// FireworkSparksDraw
static void decomp_00314B60(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v13 = i32(self + 0x38);
    if (v13 <= 0) return ret(v13);
    Num r17 = call_f(f_002114D0, 0x314BA0);
    call(f_00363FB0, 0x314BAC, 1);
    call(f_0034F8D0, 0x314BB4, i32(self + 0x30));
    int32_t i = 0;
    if (call(f_00363F48, 0x314BBC, i32(self + 0x38)) != 0) {
        int32_t v33 = i32(self + 0x34);
        if (i32(self + 0x38) > 0) {
            for (;;) {
                int32_t v45 = i32(v33 + 0x1C);
                int32_t v63 = to_int((f32(self + 0x28) * (r17 - f32(v33 + 0x18)) + f32(self + 0x2C)) * 255.0f);
                int32_t v65 = 0 >= v63 ? 0 : v63;
                ++i;
                if (call(f_00363DE8, 0x314C7C, words_right(low_halves((v45 & 0xFF) | (uint64_t)((int64_t)((0xFE >= v65 ? v65 : 0xFF) & 0xFF) << 0x20), ((int32_t)((uint32_t)(v45 & 0xFF0000) >> 0x10) & -4) | (uint64_t)((int64_t)((int32_t)((uint32_t)v45 >> 8) & 0xFC) << 0x20)), 1), 0, Num(f32(self + 0x24)), Num(f32(v33)), Num(f32(v33 + 4)), Num(f32(v33 + 8))) == 0) break;
                v33 += 0x24;
                if (i >= i32(self + 0x38)) break;
            }
        }
        call(f_00363F18, 0x314C9C);
    }
    call(f_0034F888, 0x314CA4);
    return tail(frame, f_00363FB0, 0);
}
DECOMP_PORT(00314B60, 0)

// FireworkSparksAddOne
static void decomp_00314D00(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v23;
    if (i32(self + 0x38) < i32(self + 4)) {
        Num r27 = call_f(f_002114D0, 0x314D58);
        int32_t v28 = i32(self + 0x38);
        Num r30 = f32(self + 0x10);
        int32_t v35 = i32(self + 0x34);
        int32_t v37 = i32(c + 8);
        u64(frame.sp) = u64(c);
        i32(frame.sp + 8) = v37;
        int32_t v40 = v35 + v28 * 0x24;
        Num chance = call_f(f_0012F3C8, 0x314D98, 0, Num(-r30), r30);
        Num r46 = f32(self + 0x14);
        f32(frame.sp) = f32(frame.sp) + chance;
        Num chance2 = call_f(f_0012F3C8, 0x314DB4, 0, Num(-r46), r46);
        Num r54 = f32(self + 0x18);
        f32(frame.sp + 4) = f32(frame.sp + 4) + chance2;
        Num chance3 = call_f(f_0012F3C8, 0x314DD0, 0, Num(-r54), r54);
        int32_t v61 = 0;
        f32(frame.sp + 8) = f32(frame.sp + 8) + chance3;
        int32_t v64 = i32(b + 8);
        u64(v40) = u64(b);
        i32(v40 + 8) = v64;
        int32_t v66 = i32(frame.sp + 8);
        u64(v40 + 0xC) = u64(frame.sp);
        i32(v40 + 0x14) = v66;
        f32(v40 + 0x18) = r27;
        i32(v40 + 0x1C) = d;
        if (e != 0) v61 = i32(e) != 0 ? e : v61;
        int32_t v68 = i32(self + 0x38);
        v23 = 1;
        i32(v40 + 0x20) = v61;
        i32(self + 0x38) = v68 + 1;
    } else {
        v23 = 0;
    }
    return ret(v23);
}
DECOMP_PORT(00314D00, 0)

// FireworkGlitterDestroy
static void decomp_00314E60(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4230D8;
    return tail(f_00314AF8, self, b);
}
DECOMP_PORT(00314E60, 0)

// FireworkSpinnersInit
static void decomp_00314E78(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self) = 0x4230F8;
    uint64_t v18 = u64(b + 0xC);
    uint64_t v19 = u64(b + 0x14);
    uint64_t v20 = u64(b + 0x1C);
    u64(self + 4) = u64(b + 4);
    u64(self + 0xC) = v18;
    u64(self + 0x14) = v19;
    u64(self + 0x1C) = v20;
    int32_t v22 = i32(b + 0x2C);
    u64(self + 0x24) = u64(b + 0x24);
    i32(self + 0x2C) = v22;
    f32(self + 0x1C) = f32(self + 0x1C) * 9.81f;
    f32(self + 0x28) = f32(self + 0x28) / f32(self + 0xC);
    i32(self + 0x30) = call(f_00355290, 0x314F38, 0x422520, 0);
    int32_t v42 = call(f_0012E7D0, 0x314F58, i32(self + 4) * 0x24, 0x422460 /* "fw part tab" */);
    int32_t v46 = i32(self + 4);
    int32_t v47 = v46 - 1;
    if (v46 != 0) {
        for (;;) {
            --v47;
            if (v47 == -1) break;
        }
    }
    i32(self + 0x34) = v42;
    i32(self) = 0x4230B8;
    i32(self + 0x38) = 0;
    f32(self + 0x3C) = f32(b + 0x50);
    int32_t v55 = call(f_00316DA8, 0x314FBC, c);
    i32(self + 0x40) = v55;
    if (v55 == 0) call(f_00331DF0, 0x314FD4, 0x422528 /* "fireworks: could not find spewer '%s'" */, c);
    int32_t v67 = call(f_0012E7D0, 0x314FE4, i32(self + 4) * 4, 0x422550 /* "spew counter tab" */);
    int32_t v70 = i32(self + 4);
    int32_t i = 0;
    i32(self + 0x44) = v67;
    if (v70 > 0) {
        for (;;) {
            int32_t v73 = i * 4;
            ++i;
            i32(v73 + v67) = 0;
            if (i >= v70) break;
        }
    }
    return ret(self);
}
DECOMP_PORT(00314E78, 0)

// FireworkSpinnersDestroy
static void decomp_00315038(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4230B8;
    int32_t v9 = i32(self + 0x44);
    if (v9 != 0) call(f_0012DC38, 0x31506C, v9);
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    return tail(frame, f_00314E60, self, b);
}
DECOMP_PORT(00315038, 0)

// FireworkSpinnersStep
static void decomp_00315090(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v28;
    Num r17 = call_f(f_002114D0, 0x3150C8);
    Num r21 = call_f(f_002114B0, 0x3150D0);
    if (!(abs(r21) <= 1.1920929e-07f)) {
        int32_t v31 = i32(self + 0x34);
        int32_t i = 0;
        int32_t v33 = i32(self + 0x44);
        int32_t j = 0;
        v28 = i32(self + 0x38);
        int32_t v35 = v31;
        int32_t v36 = v33;
        if (v28 > 0) {
            int32_t v38 = u16(0x406408);
            for (;;) {
                Num r42 = r17 - f32(v31 + 0x18);
                if (!(r42 < 0.0f) && !(f32(self + 0xC) <= r42)) {
                    Num r47 = f32(self + 0x1C);
                    Num r49 = f32(self + 0x20);
                    int32_t v51 = i32(v31 + 0x14);
                    u64(frame.sp) = u64(v31 + 0xC);
                    i32(frame.sp + 8) = v51;
                    Num r58 = 1.0f - r49 * r21;
                    Num r61 = f32(frame.sp + 8) * r58;
                    Num r62 = f32(frame.sp) * r58;
                    Num r63 = (f32(frame.sp + 4) - r47 * r21) * r58;
                    f32(frame.sp + 8) = r61;
                    f32(frame.sp) = r62;
                    f32(frame.sp + 4) = r63;
                    f32(frame.sp + 0x10) = f32(v31) + r62 * r21;
                    f32(frame.sp + 0x14) = f32(v31 + 4) + r63 * r21;
                    f32(frame.sp + 0x18) = f32(v31 + 8) + r61 * r21;
                    int32_t v74 = i32(frame.sp + 0x18);
                    u64(v35) = u64(frame.sp + 0x10);
                    i32(v35 + 8) = v74;
                    int32_t v76 = i32(frame.sp + 8);
                    u64(v35 + 0xC) = u64(frame.sp);
                    i32(v35 + 0x14) = v76;
                    int32_t v78 = i32(v31 + 0x1C);
                    int32_t v79 = i32(v31 + 0x20);
                    f32(v35 + 0x18) = f32(v31 + 0x18);
                    i32(v35 + 0x1C) = v78;
                    i32(v35 + 0x20) = v79;
                    Num r80 = f32(v36);
                    int32_t v84 = v31;
                    if (!(1.0f <= r80)) {
                        f32(v33) = r80 + f32(self + 0x3C);
                        v35 += 0x24;
                    } else {
                        int32_t v86 = i32(self + 0x40);
                        int32_t v92 = i32(i32(v86) + 0x18);
                        f32(v33) = r80 - 1.0f + f32(self + 0x3C);
                        call_at(v92, 0x315290, v86, v84, v31 + 0xC, (int16_t)v38, -1, Num(1.0f));
                        v35 += 0x24;
                    }
                    v33 += 4;
                    ++j;
                } else {
                    int32_t v101 = i32(v31 + 0x20);
                    int32_t v102 = v31 + 0xC;
                    if (v101 != 0) {
                        int32_t v103 = i32(v101);
                        int32_t v105 = i32(v103);
                        int32_t v106 = i32(v31 + 0x1C);
                        if (i32(v101 + 8) == 0) v106 = i32(v101 + 4);
                        call_at(i32(v105 + 0x18), 0x3152E4, v103, v31, v102, v106, i32(v101 + 0xC));
                    }
                }
                ++i;
                v28 = i < i32(self + 0x38);
                v31 += 0x24;
                if (v28 == 0) break;
            }
        }
        i32(self + 0x38) = j;
    } else {
        v28 = 1;
    }
    return ret(v28);
}
DECOMP_PORT(00315090, 0)

// FireworkTrailsInit
static void decomp_00315330(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v85;
    int32_t v86;
    i32(self) = 0x4230F8;
    uint64_t v18 = u64(b + 0xC);
    uint64_t v19 = u64(b + 0x14);
    uint64_t v20 = u64(b + 0x1C);
    u64(self + 4) = u64(b + 4);
    u64(self + 0xC) = v18;
    u64(self + 0x14) = v19;
    u64(self + 0x1C) = v20;
    int32_t v22 = i32(b + 0x2C);
    u64(self + 0x24) = u64(b + 0x24);
    i32(self + 0x2C) = v22;
    firework_trails::gravity(self) = firework_trails::gravity(self) * 9.81f;
    firework_trails::alpha_ramp(self) = firework_trails::alpha_ramp(self) / firework_trails::life(self);
    firework_trails::texture(self) = call(f_00355290, 0x3153F4, c, 0);
    int32_t v44 = call(f_0012E7D0, 0x315414, firework_trails::max_count(self) * 0x24, 0x422460 /* "fw part tab" */);
    int32_t v48 = firework_trails::max_count(self);
    int32_t v49 = v48 - 1;
    if (v48 != 0) {
        for (;;) {
            --v49;
            if (v49 == -1) break;
        }
    }
    firework_trails::sparks(self) = v44;
    i32(self) = 0x423098;
    firework_trails::spark_count(self) = 0;
    uint64_t v59 = u64(b + 0x38);
    uint64_t v60 = u64(b + 0x40);
    uint64_t v61 = u64(b + 0x48);
    u64(self + 0x3C) = u64(b + 0x30);
    u64(self + 0x44) = v59;
    u64(self + 0x4C) = v60;
    u64(self + 0x54) = v61;
    firework_trails::line_gravity(self) = firework_trails::line_gravity(self) * 9.81f;
    f32(self + 0x54) = f32(self + 0x54) / firework_trails::line_life(self);
    int32_t v70 = call(f_00355290, 0x3154E4, d, 0);
    int32_t v73 = firework_trails::line_max_count(self);
    int32_t v75 = firework_trails::max_count(self);
    firework_trails::line_texture(self) = v70;
    int32_t v80 = call(f_0012E7D0, 0x315504, v73 * 0x14, 0x422568 /* "fw trail tab" */);
    int32_t v84 = v73 - 1;
    if (v73 == 0) {
        v85 = v75 * 4;
        v86 = v75 - 1;
        firework_trails::points(self) = v80;
    } else {
        v85 = v75 * 4;
        v86 = v75 - 1;
        for (;;) {
            --v84;
            if (v84 == -1) {
                firework_trails::points(self) = v80;
                break;
            }
        }
    }
    firework_trails::lines(self) = call(f_0012E7D0, 0x315550, v85, 0x422568 /* "fw trail tab" */);
    int32_t v97 = call(f_0012E7D0, 0x315568, v75 * 0x24, 0x422578 /* "fw dying tab" */);
    int32_t v101 = v86;
    int32_t v103 = firework_trails::points(self);
    if (v101 == -1) {
        firework_trails::ended_lines(self) = v97;
    } else {
        for (;;) {
            --v101;
            if (v101 == -1) {
                firework_trails::ended_lines(self) = v97;
                break;
            }
        }
    }
    firework_trails::ended_line_count(self) = 0;
    if (v73 > 0) {
        int32_t i = 1;
        int32_t v107 = 0;
        int32_t v108 = v73;
        for (;;) {
            int32_t v109 = v107 + v103;
            int32_t v110 = i < v73;
            ++i;
            v107 += 0x14;
            --v108;
            i32(v109 + 0x10) = v110 == 0 ? 0 : v109 + 0x14;
            if (v108 == 0) {
                v103 = firework_trails::points(self);
                break;
            }
            v103 = firework_trails::points(self);
        }
    }
    firework_trails::free_point(self) = v103;
    return ret(self);
}
DECOMP_PORT(00315330, 0)

// FireworkTrailsDestroy
static void decomp_00315620(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    i32(self) = 0x423098;
    call(f_00316508, 0x315648);
    int32_t v14 = firework_trails::ended_lines(self);
    if (v14 == 0) {
        v18 = firework_trails::lines(self);
    } else {
        call(f_0012DC38, 0x31565C, v14);
        v18 = firework_trails::lines(self);
    }
    firework_trails::ended_lines(self) = 0;
    if (v18 != 0) call(f_0012DC38, 0x315670, v18);
    int32_t v22 = firework_trails::points(self);
    firework_trails::lines(self) = 0;
    if (v22 != 0) call(f_0012DC38, 0x315684, v22);
    firework_trails::points(self) = 0;
    call(f_00351320, 0x315690, firework_trails::line_texture(self));
    firework_trails::line_texture(self) = -1;
    return tail(frame, f_00314AF8, self, b);
}
DECOMP_PORT(00315620, 0)

// FireworkTrailsStep
static void decomp_003156B8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v25;
    Num r14 = call_f(f_002114D0, 0x3156E4);
    Num r18 = call_f(f_002114B0, 0x3156EC);
    if (!(abs(r18) <= 1.1920929e-07f)) {
        int32_t v28 = firework_trails::spark_count(self);
        int32_t i = 0;
        if (v28 > 0) {
            int32_t v30 = firework_trails::sparks(self);
            int32_t j = 0;
            int32_t v32 = v30;
            if (v28 > 0) {
                for (;;) {
                    Num r35 = r14 - f32(v30 + 0x18);
                    if (!(r35 < 0.0f) && !(firework_trails::life(self) <= r35)) {
                        Num r41 = firework_trails::gravity(self);
                        Num r43 = firework_trails::drag(self);
                        int32_t v45 = i32(v30 + 0x14);
                        u64(frame.sp) = u64(v30 + 0xC);
                        i32(frame.sp + 8) = v45;
                        Num r52 = 1.0f - r43 * r18;
                        Num r55 = f32(frame.sp + 8) * r52;
                        Num r56 = f32(frame.sp) * r52;
                        Num r57 = (f32(frame.sp + 4) - r41 * r18) * r52;
                        f32(frame.sp + 8) = r55;
                        f32(frame.sp) = r56;
                        f32(frame.sp + 4) = r57;
                        f32(frame.sp + 0x10) = f32(v30) + r56 * r18;
                        f32(frame.sp + 0x14) = f32(v30 + 4) + r57 * r18;
                        f32(frame.sp + 0x18) = f32(v30 + 8) + r55 * r18;
                        int32_t v68 = i32(frame.sp + 0x18);
                        u64(v32) = u64(frame.sp + 0x10);
                        i32(v32 + 8) = v68;
                        int32_t v70 = i32(frame.sp + 8);
                        u64(v32 + 0xC) = u64(frame.sp);
                        i32(v32 + 0x14) = v70;
                        int32_t v72 = i32(v30 + 0x1C);
                        int32_t v73 = i32(v30 + 0x20);
                        f32(v32 + 0x18) = f32(v30 + 0x18);
                        i32(v32 + 0x1C) = v72;
                        i32(v32 + 0x20) = v73;
                        int32_t v74 = firework_trails::lines(self);
                        int32_t v75 = j * 4;
                        v32 += 0x24;
                        ++j;
                        i32(v75 + v74) = i32(i * 4 + v74);
                    } else {
                        int32_t v80 = i32(v30 + 0x20);
                        int32_t v81 = v30 + 0xC;
                        if (v80 != 0) {
                            int32_t v82 = i32(v80);
                            int32_t v84 = i32(v82);
                            int32_t v85 = i32(v30 + 0x1C);
                            if (i32(v80 + 8) == 0) v85 = i32(v80 + 4);
                            call_at(i32(v84 + 0x18), 0x3158A8, v82, v30, v81, v85, i32(v80 + 0xC));
                        }
                        call(f_0031AFD0, 0x3158C8, self, i32(i * 4 + firework_trails::lines(self)), v30, r14);
                    }
                    ++i;
                    v30 += 0x24;
                    if (i >= firework_trails::spark_count(self)) break;
                }
            }
            firework_trails::spark_count(self) = j;
            if (j > 0) call(f_0031ADF8, 0x3158F4, self, r14);
        }
        v25 = firework_trails::ended_line_count(self);
        if (v25 > 0) v25 = call(f_003159E0, 0x31590C, self, r14, r18);
    } else {
        v25 = 1;
    }
    return ret(v25);
}
DECOMP_PORT(003156B8, 0)

// FireworkTrailsDraw
static void decomp_00315938(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9;
    if (firework_trails::spark_count(self) <= 0 && firework_trails::ended_line_count(self) <= 0) {
        v9 = self;
    } else {
        Num r12 = call_f(f_002114D0, 0x31596C);
        call(f_0034F8D0, 0x315978, firework_trails::line_texture(self));
        if (call(f_0035DF10, 0x315984, firework_trails::line_max_count(self) * 4) != 0) {
            if (firework_trails::spark_count(self) > 0) call(f_0031AC68, 0x3159A0, self, r12);
            if (firework_trails::ended_line_count(self) > 0) call(f_0031ABE0, 0x3159B4, self, r12);
            call(f_00361BC8, 0x3159BC);
        }
        call(f_0034F888, 0x3159C4);
        v9 = self;
    }
    return tail(frame, f_00314B60, v9);
}
DECOMP_PORT(00315938, 0)

// FireworkTrailsStepHead
static void decomp_003159E0(void) {
    Frame frame(0x20);
    int32_t v64 = result();
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v6;
    Num r9;
    int32_t v11;
    int32_t v12;
    int32_t v15;
    int32_t v16;
    Num r18;
    Num r20;
    Num r22;
    Num r24;
    int32_t v27;
    int32_t v33;
    Num r34;
    Num r35;
    Num r36;
    int32_t v37;
    int32_t v38;
    int32_t v48;
    int32_t v49;
    int32_t v54;
    int32_t v56;
    int32_t v58;
    Num r60;
    int32_t v61;
    int32_t v63;
    v6 = 0;
    r9 = firework_trails::line_gravity(self);
    v11 = 0;
    v12 = firework_trails::ended_lines(self);
    v15 = firework_trails::ended_line_count(self);
    v16 = v12;
    r18 = max(0.0f, min(1.0f - firework_trails::line_drag(self) * x1, 1.0f));
    if (v15 > 0) {
        r20 = f32(v12 + 0x1C);
        for (;;) {
            r22 = x0 - r20;
            if (!(0.0f <= r22)) {
                v61 = i32(v12);
            } else {
                r24 = firework_trails::line_life(self);
                if (r22 < r24) {
                    v27 = i32(v12 + 0x18);
                    u64(frame.sp) = u64(v12 + 0x10);
                    i32(frame.sp + 8) = v27;
                    v33 = i32(v12);
                    r34 = f32(frame.sp) * r18;
                    r35 = f32(frame.sp + 8) * r18;
                    r36 = (f32(frame.sp + 4) - r9 * x1) * r18;
                    v37 = i32(v33 + 0x10);
                    f32(frame.sp) = r34;
                    v38 = v33;
                    f32(frame.sp + 8) = r35;
                    f32(frame.sp + 4) = r36;
                    f32(frame.sp + 0x10) = f32(v12 + 4) + r34 * x1;
                    f32(frame.sp + 0x14) = f32(v12 + 8) + r36 * x1;
                    f32(frame.sp + 0x18) = f32(v12 + 0xC) + r35 * x1;
                    if (v37 == 0) {
                        ++v11;
                        ++v6;
                        v48 = v16 + 0x24;
                        v49 = v12 + 0x24;
                        i32(v16) = v33;
                    } else {
                        ++v11;
                        ++v6;
                        v48 = v16 + 0x24;
                        v49 = v12 + 0x24;
                        for (;;) {
                            if (!(r24 <= x0 - f32(v37 + 0xC))) {
                                v38 = v37;
                            } else {
                                v33 = v37;
                                i32(v38 + 0x10) = firework_trails::free_point(self);
                                firework_trails::free_point(self) = v38;
                                v38 = v37;
                            }
                            v54 = i32(v38 + 0x10);
                            v37 = v54;
                            if (v54 == 0) {
                                i32(v16) = v33;
                                break;
                            }
                        }
                    }
                    v56 = i32(frame.sp + 0x18);
                    u64(v16 + 4) = u64(frame.sp + 0x10);
                    i32(v16 + 0xC) = v56;
                    v58 = i32(frame.sp + 8);
                    u64(v16 + 0x10) = u64(frame.sp);
                    i32(v16 + 0x18) = v58;
                    r60 = f32(v12 + 0x1C);
                    i32(v16 + 0x20) = i32(v12 + 0x20);
                    f32(v16 + 0x1C) = r60;
                    v16 = v48;
                    v15 = firework_trails::ended_line_count(self);
                    goto L315BC8;
                }
                v61 = i32(v12);
            }
            v49 = v12 + 0x24;
            if (v61 == 0) {
                ++v6;
            } else {
                ++v6;
                for (;;) {
                    v63 = i32(v61 + 0x10);
                    i32(v61 + 0x10) = firework_trails::free_point(self);
                    firework_trails::free_point(self) = v61;
                    v61 = v63;
                    if (v61 == 0) {
                        v12 = v49;
                        goto L315BCC;
                    }
                }
            }
L315BC8:
            v12 = v49;
L315BCC:
            v64 = v6 < v15;
            if (v64 == 0) break;
            r20 = f32(v12 + 0x1C);
        }
    }
    firework_trails::ended_line_count(self) = v11;
    return ret(v64);
}
DECOMP_PORT(003159E0, 0)

// FireworkTrailsDrawOne
static void decomp_00315BE8(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v261;
    int32_t v13;
    int32_t v278;
    int32_t v25;
    int32_t v282;
    int32_t v31;
    int32_t v35;
    int32_t v291;
    Num r295;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    Num r43;
    Num r44;
    int32_t v45;
    Num r46;
    int32_t v47;
    Num r48;
    int32_t v301;
    Num r304;
    Num r51;
    Num r58;
    Num r59;
    Num r316;
    Num r317;
    Num r318;
    Num r319;
    Num r321;
    Num r322;
    Num r323;
    Num r324;
    Num r327;
    Num r329;
    Num r331;
    Num r76;
    Num r78;
    Num r79;
    int32_t v339;
    Num r85;
    int32_t v345;
    Num r93;
    Num r97;
    int32_t v354;
    Num r99;
    Num r101;
    Num r109;
    Num r110;
    Num r111;
    Num r112;
    Num r114;
    Num r116;
    Num r119;
    Num r120;
    Num r377;
    Num r378;
    Num r379;
    Num r382;
    Num r383;
    Num r384;
    Num r129;
    Num r389;
    int32_t v135;
    int32_t v145;
    int32_t v403;
    Num r148;
    int32_t v150;
    int32_t v409;
    int32_t v159;
    int32_t v418;
    Num r163;
    int32_t v166;
    Num r169;
    int32_t v184;
    Num r185;
    Num r186;
    Num r187;
    Num r188;
    Num r189;
    Num r194;
    Num r195;
    Num r212;
    Num r214;
    Num r215;
    Num r221;
    Num r228;
    Num r232;
    Num r234;
    Num r236;
    Num r244;
    Num r245;
    Num r246;
    Num r247;
    Num r249;
    Num r251;
    Num r254;
    Num r255;
    v13 = b;
    v25 = 0;
    i32(frame.sp + 0x90) = d & 0xFF;
    v31 = call(f_0034FC68, 0x315C50);
    v35 = i32(v31 + 0x20);
    u64(frame.sp) = u64(v31 + 0x18);
    i32(frame.sp + 8) = v35;
    i32(frame.sp + 0x14) = 0;
    v40 = i32(v13 + 0x10);
    v41 = (int32_t)((uint32_t)d >> 0x10) & 0xFF;
    v42 = (int32_t)((uint32_t)d >> 8) & 0xFF;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    r43 = f32(frame.sp + 0x14);
    if (v40 == 0) {
        r44 = f32(frame.sp + 8);
        v45 = frame.sp + 0x40;
        r46 = f32(frame.sp + 4);
        v47 = frame.sp + 0x30;
        r48 = f32(frame.sp);
        r185 = f32(v13);
    } else {
        r44 = f32(frame.sp + 8);
        v45 = frame.sp + 0x40;
        r46 = f32(frame.sp + 4);
        v47 = frame.sp + 0x30;
        r48 = f32(frame.sp);
        for (;;) {
            r51 = f32(v40) - f32(v13);
            f32(frame.sp + 0x30) = r51;
            f32(frame.sp + 0x34) = f32(v40 + 4) - f32(v13 + 4);
            f32(frame.sp + 0x38) = f32(v40 + 8) - f32(v13 + 8);
            if (v45 != frame.sp) {
                f32(frame.sp + 0x40) = f32(v47 + 4) * r44 - f32(v47 + 8) * r46;
                f32(frame.sp + 0x44) = f32(v47 + 8) * r48 - r51 * r44;
                f32(frame.sp + 0x48) = r51 * r46 - f32(v47 + 4) * r48;
            } else {
                r58 = f32(v47 + 4);
                r59 = f32(v47 + 8);
                f32(frame.sp + 0x40) = r58 * r44 - r59 * r46;
                f32(frame.sp + 0x44) = r59 * r48 - r51 * r44;
                f32(frame.sp + 0x48) = r51 * r46 - r58 * r48;
            }
            r76 = f32(frame.sp + 0x40);
            r78 = f32(frame.sp + 0x44);
            r79 = f32(frame.sp + 0x48);
            r85 = sqrt(r76 * r76 + r78 * r78 + r79 * r79);
            if (abs(r85) <= 1.1920929e-07f) {
                v25 = 0;
            } else {
                r93 = 1.0f / r85;
                f32(frame.sp + 0x18) = r79 * r93;
                f32(frame.sp + 0x10) = r76 * r93;
                f32(frame.sp + 0x14) = r78 * r93;
                r97 = f32(frame.sp + 0x10);
                if (v25 == 0) {
                    r99 = f32(frame.sp + 0x14);
                    r101 = f32(frame.sp + 0x18);
                } else {
                    r99 = f32(frame.sp + 0x14);
                    r101 = f32(frame.sp + 0x18);
                    if (!(r97 * f32(frame.sp + 0x20) + r99 * f32(frame.sp + 0x24) + r101 * f32(frame.sp + 0x28) < 1.1920929e-07f)) {
                        r112 = f32(self + 0x50);
                        goto L315E40;
                    }
                    r109 = -r97;
                    r110 = -r99;
                    r111 = -r101;
                    r97 = r109;
                    f32(frame.sp + 0x10) = r109;
                    r99 = r110;
                    f32(frame.sp + 0x14) = r110;
                    r101 = r111;
                    f32(frame.sp + 0x18) = r111;
                }
                r112 = f32(self + 0x50);
L315E40:
                r114 = f32(v13 + 0xC);
                r116 = -r112;
                r119 = f32(self + 0x54);
                r120 = f32(self + 0x58);
                r129 = f32(v13) + r97 * r116;
                v135 = 0;
                f32(frame.sp + 0x50) = r129;
                f32(frame.sp + 0x54) = f32(v13 + 4) + r99 * r116;
                v145 = to_int((r119 * (x1 - r114) + r120) * 255.0f);
                r148 = f32(v13 + 8) + r101 * r116;
                v150 = 0 >= v145 ? 0 : v145;
                f32(frame.sp + 0x58) = r148;
                v159 = ((0xFE >= v150 ? v150 : 0xFF) << 0x18) | i32(frame.sp + 0x90) | ((v42 * 0x100) | (v41 << 0x10));
                f32(frame.sp + 0x70) = f32(v13) + r97 * r112;
                f32(frame.sp + 0x74) = f32(v13 + 4) + r99 * r112;
                r163 = f32(v13 + 8);
                i32(frame.sp + 0x68) = 0;
                f32(frame.sp + 0x88) = 1.0f;
                f32(frame.sp + 0x8C) = r43;
                f32(frame.sp + 0x78) = r163 + r101 * r112;
                f32(frame.sp + 0x6C) = r43;
                i32(frame.sp + 0x80) = v159;
                i32(frame.sp + 0x60) = v159;
                v166 = call(f_00361708, 0x315F48, v159, v25, r129, Num(f32(frame.sp + 0x54)), r148, Num(f32(frame.sp + 0x68)), r43);
                r169 = f32(frame.sp + 0x70);
                if (v166 == 0) v135 = call(f_00361708, 0x315F6C, i32(frame.sp + 0x80), v25, r169, Num(f32(frame.sp + 0x74)), Num(f32(frame.sp + 0x78)), Num(f32(frame.sp + 0x88)), Num(f32(frame.sp + 0x8C))) == 0;
                u64(frame.sp + 0x20) = u64(frame.sp + 0x10);
                i32(frame.sp + 0x28) = i32(frame.sp + 0x18);
                r43 = 1.0f - r43;
                v25 = v135;
                v40 = i32(v13 + 0x10);
                r44 = f32(frame.sp + 8);
                r46 = f32(frame.sp + 4);
                r48 = f32(frame.sp);
            }
            v13 = v40;
            v184 = i32(v13 + 0x10);
            v40 = v184;
            if (v184 == 0) {
                r185 = f32(v13);
                break;
            }
        }
    }
    r186 = f32(c);
    r187 = f32(c + 4);
    r188 = r186 - r185;
    r189 = f32(c + 8);
    f32(frame.sp + 0x30) = r188;
    f32(frame.sp + 0x34) = r187 - f32(v13 + 4);
    f32(frame.sp + 0x38) = r189 - f32(v13 + 8);
    if (v45 != frame.sp) {
        f32(frame.sp + 0x40) = f32(v47 + 4) * r44 - f32(v47 + 8) * r46;
        f32(frame.sp + 0x44) = f32(v47 + 8) * r48 - r188 * r44;
        f32(frame.sp + 0x48) = r188 * r46 - f32(v47 + 4) * r48;
    } else {
        r194 = f32(v47 + 4);
        r195 = f32(v47 + 8);
        f32(frame.sp + 0x40) = r194 * r44 - r195 * r46;
        f32(frame.sp + 0x44) = r195 * r48 - r188 * r44;
        f32(frame.sp + 0x48) = r188 * r46 - r194 * r48;
    }
    r212 = f32(frame.sp + 0x40);
    r214 = f32(frame.sp + 0x44);
    r215 = f32(frame.sp + 0x48);
    r221 = sqrt(r212 * r212 + r214 * r214 + r215 * r215);
    if (abs(r221) <= 1.1920929e-07f) {
        v301 = v41 << 0x10;
        if (v25 != 0) {
            r377 = f32(self + 0x54);
            r378 = f32(self + 0x58);
            r379 = f32(self + 0x50);
            r382 = f32(frame.sp + 0x28);
            r383 = f32(frame.sp + 0x20);
            r384 = -r379;
            r389 = f32(frame.sp + 0x24);
            i32(frame.sp + 0x48) = 0;
            v403 = to_int((r377 * (x1 - x0) + r378) * 255.0f);
            v409 = 0 >= v403 ? 0 : v403;
            f32(frame.sp + 0x30) = r186 + r383 * r384;
            f32(frame.sp + 0x34) = r187 + r389 * r384;
            f32(frame.sp + 0x38) = r189 + r382 * r384;
            v418 = ((0xFE >= v409 ? v409 : 0xFF) << 0x18) | i32(frame.sp + 0x90) | ((v42 * 0x100) | v301);
            f32(frame.sp + 0x50) = r186 + r383 * r379;
            f32(frame.sp + 0x54) = r187 + r389 * r379;
            f32(frame.sp + 0x58) = r189 + r382 * r379;
            f32(v47 + 0x38) = 1.0f;
            f32(frame.sp + 0x6C) = r43;
            f32(frame.sp + 0x4C) = r43;
            i32(frame.sp + 0x60) = v418;
            i32(frame.sp + 0x40) = v418;
            v301 = call(f_00361708, 0x316498, v418, 1, Num(f32(frame.sp + 0x30)), Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x48)), r43);
            if (v301 == 0) v301 = call(f_00361708, 0x3164C0, i32(frame.sp + 0x60), 1, Num(f32(frame.sp + 0x50)), Num(f32(frame.sp + 0x54)), Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x6C)));
        }
    } else {
        r228 = 1.0f / r221;
        f32(frame.sp + 0x18) = r215 * r228;
        f32(frame.sp + 0x10) = r212 * r228;
        f32(frame.sp + 0x14) = r214 * r228;
        r232 = f32(frame.sp + 0x10);
        if (v25 == 0) {
            r234 = f32(frame.sp + 0x14);
            r236 = f32(frame.sp + 0x18);
        } else {
            r234 = f32(frame.sp + 0x14);
            r236 = f32(frame.sp + 0x18);
            if (!(r232 * f32(frame.sp + 0x20) + r234 * f32(frame.sp + 0x24) + r236 * f32(frame.sp + 0x28) < 1.1920929e-07f)) {
                r247 = f32(self + 0x50);
                goto L31614C;
            }
            r244 = -r232;
            r245 = -r234;
            r246 = -r236;
            r232 = r244;
            f32(frame.sp + 0x10) = r244;
            r234 = r245;
            f32(frame.sp + 0x14) = r245;
            r236 = r246;
            f32(frame.sp + 0x18) = r246;
        }
        r247 = f32(self + 0x50);
L31614C:
        r249 = f32(v13 + 0xC);
        r251 = -r247;
        r254 = f32(self + 0x54);
        r255 = f32(self + 0x58);
        v261 = (v42 * 0x100) | (v41 << 0x10);
        f32(frame.sp + 0x30) = f32(v13) + r232 * r251;
        f32(frame.sp + 0x34) = f32(v13 + 4) + r234 * r251;
        v278 = to_int((r254 * (x1 - r249) + r255) * 255.0f);
        v282 = 0 >= v278 ? 0 : v278;
        f32(frame.sp + 0x38) = f32(v13 + 8) + r236 * r251;
        v291 = ((0xFE >= v282 ? v282 : 0xFF) << 0x18) | i32(frame.sp + 0x90) | v261;
        f32(frame.sp + 0x50) = f32(v13) + r232 * r247;
        f32(frame.sp + 0x54) = f32(v13 + 4) + r234 * r247;
        r295 = f32(v13 + 8);
        i32(frame.sp + 0x48) = 0;
        f32(frame.sp + 0x58) = r295 + r236 * r247;
        f32(v47 + 0x38) = 1.0f;
        f32(frame.sp + 0x6C) = r43;
        f32(frame.sp + 0x4C) = r43;
        i32(frame.sp + 0x60) = v291;
        i32(frame.sp + 0x40) = v291;
        v301 = call(f_00361708, 0x316254, v291, v25, Num(f32(frame.sp + 0x30)), Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x48)), r43);
        r304 = f32(frame.sp + 0x50);
        if (v301 == 0) {
            v301 = call(f_00361708, 0x316278, i32(frame.sp + 0x60), v25, r304, Num(f32(frame.sp + 0x54)), Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x6C)));
            if (v301 == 0) {
                r316 = f32(self + 0x54);
                r317 = f32(self + 0x58);
                r318 = f32(self + 0x50);
                r319 = 1.0f - r43;
                r321 = f32(frame.sp + 0x10);
                r322 = f32(frame.sp + 0x18);
                r323 = -r318;
                r324 = f32(frame.sp + 0x14);
                r327 = f32(c + 8);
                r329 = f32(c);
                r331 = f32(c + 4);
                i32(frame.sp + 0x48) = 0;
                v339 = to_int((r316 * (x1 - x0) + r317) * 255.0f);
                v345 = 0 >= v339 ? 0 : v339;
                f32(frame.sp + 0x30) = r329 + r321 * r323;
                f32(frame.sp + 0x34) = r331 + r324 * r323;
                f32(frame.sp + 0x38) = r327 + r322 * r323;
                f32(frame.sp + 0x50) = r329 + r321 * r318;
                f32(frame.sp + 0x54) = r331 + r324 * r318;
                v354 = ((0xFE >= v345 ? v345 : 0xFF) << 0x18) | i32(frame.sp + 0x90) | v261;
                f32(frame.sp + 0x58) = r327 + r322 * r318;
                f32(v47 + 0x38) = 1.0f;
                f32(frame.sp + 0x6C) = r319;
                f32(frame.sp + 0x4C) = r319;
                i32(frame.sp + 0x60) = v354;
                i32(frame.sp + 0x40) = v354;
                v301 = call(f_00361708, 0x31636C, v354, 1, Num(f32(frame.sp + 0x30)), Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x48)), r319);
                if (v301 == 0) v301 = call(f_00361708, 0x316394, i32(frame.sp + 0x60), 1, Num(f32(frame.sp + 0x50)), Num(f32(frame.sp + 0x54)), Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x6C)));
            }
        }
    }
    return ret(v301);
}
DECOMP_PORT(00315BE8, kDiffNoResult)

// FireworksNothing
static void decomp_00316508(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00316508, kDiffNoResult)

// FireworkShapeInit
static void decomp_00316510(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    Num r97;
    Num r99;
    Num r100;
    Num r103;
    i32(self) = 0x423078;
    uint64_t v19 = u64(b + 0x5C);
    uint64_t v20 = u64(b + 0x64);
    int32_t v21 = i32(b + 0x6C);
    u64(self + 4) = u64(b + 0x54);
    u64(self + 0xC) = v19;
    u64(self + 0x14) = v20;
    i32(self + 0x1C) = v21;
    if (i32(self + 4) == 1) {
        int32_t i = 0;
        if (i32(self + 0x1C) == 0) {
            int32_t v26 = i32(self + 0x18);
            u64(frame.sp + 0x20) = u64(self + 0x10);
            i32(frame.sp + 0x28) = v26;
            Num r30 = f32(frame.sp + 0x20);
            Num r32 = f32(frame.sp + 0x24);
            Num r34 = f32(frame.sp + 0x28);
            Num r39 = rsqrt(1.0f, r30 * r30 + r32 * r32 + r34 * r34);
            f32(frame.sp + 0x28) = r34 * r39;
            f32(frame.sp + 0x20) = r30 * r39;
            f32(frame.sp + 0x24) = r32 * r39;
            for (;;) {
                f32(frame.sp) = call_f(f_0012F3C8, 0x31661C, 0, Num(0.0f), Num(1.0f));
                f32(frame.sp + 4) = call_f(f_0012F3C8, 0x316630, 0, Num(0.0f), Num(1.0f));
                Num chance = call_f(f_0012F3C8, 0x316644, 0, Num(0.0f), Num(1.0f));
                f32(frame.sp + 8) = chance;
                Num r64 = f32(frame.sp + 0x24);
                Num r65 = f32(frame.sp + 0x28);
                Num r66 = f32(frame.sp + 4);
                Num r69 = f32(frame.sp);
                Num r70 = f32(frame.sp + 0x20);
                f32(frame.sp + 0x10) = r64 * chance - r65 * r66;
                f32(frame.sp + 0x14) = r65 * r69 - r70 * chance;
                ++i;
                f32(frame.sp + 0x18) = r70 * r66 - r64 * r69;
                if (i >= 0x65) {
                    uint64_t v77 = call_wide(f_003A3CC8, 0x316698, Num(f32(self + 0x10)));
                    uint64_t v82 = call_wide(f_003A3CC8, 0x3166A4, Num(f32(self + 0x14)));
                    uint64_t v87 = call_wide(f_003A3CC8, 0x3166B0, Num(f32(self + 0x18)));
                    call(f_00331DF0, 0x3166C4, 0x422630 /* "fireworks: couldn't form a frame around (%0.2f, %0.2f, %0.2f" */, v77, v82, v87);
                }
                r97 = f32(frame.sp + 0x10);
                r99 = f32(frame.sp + 0x14);
                r100 = f32(frame.sp + 0x18);
                r103 = r97 * r97 + r99 * r99 + r100 * r100;
                if (!(abs(r103) <= 1.1920929e-07f)) {
                    Num r109 = rsqrt(1.0f, r103);
                    Num r110 = f32(frame.sp + 0x28);
                    Num r111 = r100 * r109;
                    Num r112 = f32(frame.sp + 0x20);
                    Num r113 = r97 * r109;
                    Num r114 = f32(frame.sp + 0x24);
                    Num r115 = r99 * r109;
                    f32(frame.sp + 0x18) = r111;
                    f32(frame.sp + 0x34) = r110 * r113 - r112 * r111;
                    f32(frame.sp + 0x38) = r112 * r115 - r114 * r113;
                    f32(frame.sp + 0x30) = r114 * r111 - r110 * r115;
                    f32(frame.sp + 0x10) = r113;
                    f32(frame.sp + 0x14) = r115;
                    int32_t v123 = i32(frame.sp + 0x18);
                    u64(self + 0x20) = u64(frame.sp + 0x10);
                    i32(self + 0x28) = v123;
                    int32_t v125 = i32(frame.sp + 0x28);
                    u64(self + 0x2C) = u64(frame.sp + 0x20);
                    i32(self + 0x34) = v125;
                    int32_t v127 = i32(frame.sp + 0x38);
                    u64(self + 0x38) = u64(frame.sp + 0x30);
                    i32(self + 0x40) = v127;
                    v128 = self;
                    return ret(v128);
                }
            }
        }
    }
    f32(self + 0x20) = 1.0f;
    f32(self + 0x40) = 1.0f;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    f32(self + 0x30) = 1.0f;
    i32(self + 0x34) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x3C) = 0;
    v128 = self;
    return ret(v128);
}
DECOMP_PORT(00316510, 0)

// FireworkShapeDestroy
static void decomp_00316808(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423078;
    return tail(f_0031BC70, self, b);
}
DECOMP_PORT(00316808, 0)

// FireworkShapeEmit
static void decomp_00316820(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v3 = i32(self + 4);
    if (v3 == 0) return tail(f_00316868, self, b, d, e);
    if (v3 == 1) return tail(f_00316A50, self, b, d, e);
    return tail(f_00331DF0, 0x4226D8 /* "fireworks: unknown shape type %d (line %d)" */, i32(self + 4), 0x664, e, e);
}
DECOMP_PORT(00316820, 0)

// FireworkShapeMakeSphere
static void decomp_00316868(void) {
    Frame frame(0xD0);
    int32_t v98 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v20 = 0;
    Num r40 = sqrt(to_float(i32(self + 8)));
    int32_t v47 = to_int(r40 * 1.5f + 0.5f);
    int32_t v49 = to_int((r40 + r40) * 0.33333334f + 0.5f);
    if (v49 > 0) {
        for (;;) {
            int32_t i = 0;
            Num r62 = call_f(f_0039BB28, 0x316958, Num(3.1415927f / to_float(v49) * to_float(v20)));
            if (v47 <= 0) {
                ++v20;
                v98 = v20 < v49;
            } else {
                ++v20;
                for (;;) {
                    Num r66 = 6.2831855f / to_float(v47) * to_float(i);
                    Num r70 = call_f(f_0039BB28, 0x316980, r66);
                    Num r75 = call_f(f_0039BD68, 0x31698C, r66);
                    int32_t v80 = i32(d);
                    int32_t v81 = c;
                    Num r82 = rsqrt(f32(self + 0xC), r70 * r70 + r62 * r62 + r75 * r75);
                    int32_t v83 = i32(d + 8);
                    int32_t v84 = i32(v80);
                    f32(frame.sp + 8) = r75 * r82;
                    f32(frame.sp) = r70 * r82;
                    f32(frame.sp + 4) = r62 * r82;
                    if (v83 == 0) v81 = i32(d + 4);
                    ++i;
                    call_at(i32(v84 + 0x18), 0x3169E8, v80, b, frame.sp, v81, i32(d + 0xC));
                    v98 = v20 < v49;
                    if (i >= v47) break;
                }
            }
            if (v98 == 0) break;
        }
    }
    return ret(v98);
}
DECOMP_PORT(00316868, 0)

// FireworkShapeBurst
static void decomp_00316A50(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v41;
    int32_t v46;
    int32_t v23 = i32(self + 8);
    Num r25 = bits(v23);
    if (i32(self + 0x1C) == 0) {
        uint64_t v48 = u64(self + 0x28);
        uint64_t v49 = u64(self + 0x30);
        uint64_t v50 = u64(self + 0x38);
        u64(frame.sp) = u64(self + 0x20);
        u64(frame.sp + 8) = v48;
        u64(frame.sp + 0x10) = v49;
        u64(frame.sp + 0x18) = v50;
        v41 = i32(self + 0x40);
        i32(frame.sp + 0x20) = v41;
        v46 = 0;
    } else {
        int32_t v29 = call(f_00211200, 0x316ABC, 0);
        int32_t v33 = i32(v29 + 8);
        u64(frame.sp) = u64(v29);
        i32(frame.sp + 8) = v33;
        int32_t v35 = call(f_00211200, 0x316ADC, 0);
        int32_t v39 = i32(v35 + 0x20);
        u64(frame.sp + 0xC) = u64(v35 + 0x18);
        i32(frame.sp + 0x14) = v39;
        v41 = call(f_00211200, 0x316AFC, 0);
        v23 = i32(self + 8);
        int32_t v45 = i32(v41 + 0x14);
        u64(frame.sp + 0x18) = u64(v41 + 0xC);
        i32(frame.sp + 0x20) = v45;
        v46 = 0;
    }
    if (v23 > 0) {
        for (;;) {
            Num r54 = 6.2831855f / to_float(bits_of(r25)) * to_float(v46);
            Num r58 = call_f(f_0039BB28, 0x316B90, r54);
            Num r63 = call_f(f_0039BD68, 0x316B9C, r54);
            int32_t v64 = i32(d);
            int32_t v65 = c;
            i32(frame.sp + 0x34) = 0;
            Num r67 = f32(self + 0xC);
            Num r68 = f32(frame.sp + 0x34);
            Num r69 = r63 * r67;
            Num r71 = r58 * r67;
            int32_t v85 = i32(v64);
            int32_t v89 = i32(d + 8);
            f32(frame.sp + 0x30) = r71 * f32(frame.sp) + r68 * f32(frame.sp + 0xC) + r69 * f32(frame.sp + 0x18);
            f32(frame.sp + 0x34) = r71 * f32(frame.sp + 4) + r68 * f32(frame.sp + 0x10) + r69 * f32(frame.sp + 0x1C);
            f32(frame.sp + 0x38) = r71 * f32(frame.sp + 8) + r68 * f32(frame.sp + 0x14) + r69 * f32(frame.sp + 0x20);
            if (v89 == 0) v65 = i32(d + 4);
            ++v46;
            call_at(i32(v85 + 0x18), 0x316C34, v64, b, frame.sp + 0x30, v65, i32(d + 0xC));
            v41 = v46 < i32(self + 8);
            if (v41 == 0) break;
        }
    }
    return ret(v41);
}
DECOMP_PORT(00316A50, 0)

// FireworkFlashDestroy
static void decomp_00316C78(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423058;
    int32_t v9 = i32(self + 0xC);
    if (v9 != 0) call(f_0012DC38, 0x316CAC, v9);
    i32(self + 0xC) = 0;
    call(f_00309648, 0x316CB8, i32(self + 8));
    i32(self + 8) = 0;
    return tail(frame, f_0031BC70, self, b);
}
DECOMP_PORT(00316C78, 0)

// FireworkLauncherDestroy
static void decomp_00316CD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423038;
    int32_t v9 = i32(self + 4);
    if (v9 != 0) call_at(i32(i32(v9) + 8), 0x316D14, v9, 3);
    i32(self + 4) = 0;
    return tail(frame, f_0031BC70, self, b);
}
DECOMP_PORT(00316CD8, 0)

// FireworkLauncherDraw
static void decomp_00316D38(void) {
    const int32_t self = arg(0);
    return tail(f_00303160, i32(self + 4));
}
DECOMP_PORT(00316D38, 0)

// FireworkSpewerDestroy
static void decomp_00316D40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i8(self) = 0;
    int32_t v7 = i32(self + 0x10);
    if (v7 != 0) {
        call_at(i32(i32(v7) + 8), 0x316D74, v7, 3);
        i32(self + 0x10) = 0;
    }
    int32_t v17 = b & 1;
    if (v17 == 0) return ret(v17);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00316D40, kDiffNoResult)

// FireworkSpewerFind
static void decomp_00316DA8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v67;
    int32_t v19;
    int32_t v89;
    int32_t v98;
    int32_t v37;
    int32_t v38;
    int32_t v41;
    int32_t v43;
    int32_t v44;
    int32_t v114;
    int32_t v59;
    if (call(f_0031A660, 0x316DDC, self) == 0) {
        if (firework_files::spewer_count() < 4) {
            v37 = 0;
            v38 = firework_files::of_track();
            i32(frame.sp + 0x10) = firework_files::shared();
            i32(frame.sp + 0x14) = v38;
            v41 = frame.sp;
            u64(frame.sp) = u64(frame.sp + 0x10);
            for (;;) {
                v43 = i32(v41);
                if (v43 == 0) {
                    ++v37;
                } else {
                    v44 = 0;
                    for (;;) {
                        if (call_at(i32(i32(v43) + 0xC), 0x316F14, v43, v44) == 0) {
                            ++v37;
                            break;
                        }
                        v59 = call_at(i32(i32(v43) + 0xC), 0x316E90, v43, v44);
                        v67 = call_at(i32(i32(v59) + 8), 0x316EA4, v59);
                        if (call(f_003A72D8, 0x316EB0, v67, 0x422798 /* "spewer" */) != 0) {
                            ++v44;
                        } else {
                            if (call_at(i32(i32(v59) + 0xC), 0x316ED0, v59, 0x422448 /* "name" */) != 0) {
                                v89 = call_at(i32(i32(v59) + 0x14), 0x316EE8, v59, 0x422448 /* "name" */);
                                if (call(f_003A7648, 0x316EF4, v89, self) == 0) {
                                    v98 = 0;
                                    if (v59 == 0) goto L316F84;
                                    call(f_0031A438, 0x316F5C, firework_files::spewers() + firework_files::spewer_count() * 0x14, v59);
                                    v114 = firework_files::spewer_count();
                                    firework_files::spewer_count() = v114 + 1;
                                    v98 = i32(v114 * 0x14 + firework_files::spewers() + 0x10);
                                    goto L316F94;
                                }
                            }
                            ++v44;
                        }
                    }
                }
                v41 += 4;
                if ((uint32_t)v37 >= (uint32_t)2) {
                    v98 = 0;
                    break;
                }
            }
L316F84:
            call(f_00331E48, 0x316F94, 0x422528 /* "fireworks: could not find spewer '%s'" */, self);
L316F94:
            v19 = v98;
        } else if (i32(0x3DC0DC) != 0) {
            v19 = 0;
        } else {
            call(f_00331E48, 0x316E20, 0x422770 /* "fireworks: exceeded spewer limit" */);
            i32(0x3DC0DC) = 1;
            v19 = 0;
        }
    } else {
        v19 = call(f_0031A660, 0x316DEC, self);
    }
    return ret(v19);
}
DECOMP_PORT(00316DA8, 0)

// FireworkSystemDestroy
static void decomp_00316FC8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i8(self) = 0;
    int32_t v7 = i32(self + 0x10);
    if (v7 != 0) {
        call_at(i32(i32(v7) + 8), 0x316FFC, v7, 3);
        i32(self + 0x10) = 0;
    }
    int32_t v17 = b & 1;
    if (v17 == 0) return ret(v17);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00316FC8, kDiffNoResult)

// FireworkSystemFind
static void decomp_00317030(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v67;
    int32_t v19;
    int32_t v89;
    int32_t v98;
    int32_t v37;
    int32_t v38;
    int32_t v41;
    int32_t v43;
    int32_t v44;
    int32_t v114;
    int32_t v59;
    if (call(f_0031A268, 0x317064, self) == 0) {
        if (firework_files::system_count() < 8) {
            v37 = 0;
            v38 = firework_files::of_track();
            i32(frame.sp + 0x10) = firework_files::shared();
            i32(frame.sp + 0x14) = v38;
            v41 = frame.sp;
            u64(frame.sp) = u64(frame.sp + 0x10);
            for (;;) {
                v43 = i32(v41);
                if (v43 == 0) {
                    ++v37;
                } else {
                    v44 = 0;
                    for (;;) {
                        if (call_at(i32(i32(v43) + 0xC), 0x31719C, v43, v44) == 0) {
                            ++v37;
                            break;
                        }
                        v59 = call_at(i32(i32(v43) + 0xC), 0x317118, v43, v44);
                        v67 = call_at(i32(i32(v59) + 8), 0x31712C, v59);
                        if (call(f_003A72D8, 0x317138, v67, 0x4227E0 /* "system" */) != 0) {
                            ++v44;
                        } else {
                            if (call_at(i32(i32(v59) + 0xC), 0x317158, v59, 0x422448 /* "name" */) != 0) {
                                v89 = call_at(i32(i32(v59) + 0x14), 0x317170, v59, 0x422448 /* "name" */);
                                if (call(f_003A7648, 0x31717C, v89, self) == 0) {
                                    v98 = 0;
                                    if (v59 == 0) goto L31720C;
                                    call(f_00317250, 0x3171E4, firework_files::systems() + firework_files::system_count() * 0x14, v59);
                                    v114 = firework_files::system_count();
                                    firework_files::system_count() = v114 + 1;
                                    v98 = i32(v114 * 0x14 + firework_files::systems() + 0x10);
                                    goto L31721C;
                                }
                            }
                            ++v44;
                        }
                    }
                }
                v41 += 4;
                if ((uint32_t)v37 >= (uint32_t)2) {
                    v98 = 0;
                    break;
                }
            }
L31720C:
            call(f_00331E48, 0x31721C, 0x4227E8 /* "fireworks: could not find system '%s'" */, self);
L31721C:
            v19 = v98;
        } else if (i32(0x3DC0E8) != 0) {
            v19 = 0;
        } else {
            call(f_00331E48, 0x3170A8, 0x4227B8 /* "fireworks: exceeded system limit" */);
            i32(0x3DC0E8) = 1;
            v19 = 0;
        }
    } else {
        v19 = call(f_0031A268, 0x317074, self);
    }
    return ret(v19);
}
DECOMP_PORT(00317030, 0)

// FireworkSystemRead
static void decomp_00317250(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v151;
    int32_t v27;
    int32_t v156;
    int32_t v48;
    int32_t v182;
    int32_t v187;
    int32_t v60;
    int32_t v61;
    int32_t v78;
    int32_t v83;
    int32_t v213;
    int32_t v218;
    int32_t v96;
    int32_t v99;
    int32_t v100;
    int32_t v230;
    int32_t v117;
    int32_t v122;
    v17 = call_at(i32(i32(b) + 0x14), 0x317288, b, 0x422448 /* "name" */);
    call(f_003A7C70, 0x317298, self, v17, 0x10);
    i8(self + 0xF) = 0;
    v27 = u8(0x422838);
    i8(frame.sp) = v27;
    call(f_003A5FD0, 0x3172B8, frame.sp + 1, 0, 0xF);
    i8(frame.sp + 0x10) = v27;
    call(f_003A5FD0, 0x3172CC, frame.sp + 0x11, 0, 0xF);
    v48 = call_at(i32(i32(b) + 0x4C), 0x3172EC, b, 0x422840 /* "type" */, i32(0x3DC0C8));
    i32(frame.sp + 0x20) = v48;
    if ((uint32_t)v48 >= (uint32_t)2 && v48 != 4 && v48 != 6 && v48 != 5) {
        v60 = frame.sp + 0x20;
        v61 = i32(frame.sp + 0x20);
    } else {
        if (call_at(i32(i32(b) + 0x54), 0x317340, b, 0x422848 /* "particle" */) != 0) {
            v78 = i32(b);
        } else {
            call(f_00331DF0, 0x317358, 0x422858 /* "fireworks: system '%s' has no particle table" */, self);
            v78 = i32(b);
        }
        v60 = frame.sp + 0x20;
        v83 = call_at(i32(v78 + 0x54), 0x317370, b, 0x422848 /* "particle" */);
        call(f_003175A0, 0x317388, kKeep, v60, frame.sp, v83, i32(frame.sp + 0x20));
        v61 = i32(frame.sp + 0x20);
    }
    v96 = v61 < 3;
    if (v61 == 2) {
        if (call_at(i32(i32(b) + 0x54), 0x3174C4, b, 0x4228F8 /* "explosion" */) != 0) {
            v213 = i32(b);
        } else {
            call(f_00331DF0, 0x3174DC, 0x422908 /* "fireworks: system '%s' has no explosion table" */, self);
            v213 = i32(b);
        }
        v218 = call_at(i32(v213 + 0x54), 0x3174F0, b, 0x4228F8 /* "explosion" */);
        call(f_00317780, 0x317500, kKeep, v60, v218);
        v99 = frame.sp + 0x10;
    } else {
        if (v96 != 0) {
            v99 = frame.sp + 0x10;
            if (v61 != 1) {
                v100 = v60;
                goto L31756C;
            }
            if (call_at(i32(i32(b) + 0x54), 0x3173F4, b, 0x422888 /* "trail" */) != 0) {
                v117 = i32(b);
            } else {
                call(f_00331DF0, 0x31740C, 0x422890 /* "fireworks: system '%s' has no trail table" */, self);
                v117 = i32(b);
            }
            v99 = frame.sp + 0x10;
            v122 = call_at(i32(v117 + 0x54), 0x317424, b, 0x422888 /* "trail" */);
            call(f_00319F20, 0x317438, kKeep, v60, v99, v122);
            v100 = v60;
            goto L31756C;
        }
        if (v61 != 3) {
            v99 = frame.sp + 0x10;
            if (v61 != 6) {
                v100 = v60;
                goto L31756C;
            }
            if (call_at(i32(i32(b) + 0x54), 0x31745C, b, 0x4228C0 /* "spew" */) != 0) {
                v151 = i32(b);
            } else {
                call(f_00331DF0, 0x317474, 0x4228C8 /* "fireworks: system '%s' has no spew table" */, self);
                v151 = i32(b);
            }
            v99 = frame.sp + 0x10;
            v156 = call_at(i32(v151 + 0x54), 0x31748C, b, 0x4228C0 /* "spew" */);
            call(f_0031A080, 0x3174A0, kKeep, v60, v99, v156);
            v100 = v60;
            goto L31756C;
        }
        if (call_at(i32(i32(b) + 0x54), 0x317524, b, 0x422938 /* "flipbook" */) != 0) {
            v182 = i32(b);
        } else {
            call(f_00331DF0, 0x31753C, 0x422948 /* "fireworks: system '%s' has no flipbook table" */, self);
            v182 = i32(b);
        }
        v187 = call_at(i32(v182 + 0x54), 0x317550, b, 0x422938 /* "flipbook" */);
        call(f_00319EA0, 0x317564, kKeep, v60, frame.sp, v187);
        v99 = frame.sp + 0x10;
    }
    v100 = v60;
L31756C:
    v230 = call(f_00317898, 0x31757C, kKeep, v100, frame.sp, v99);
    i32(self + 0x10) = v230;
    return ret(v230);
}
DECOMP_PORT(00317250, kDiffNoResult)

// FireworkReadParticle
static void decomp_003175A0(void) {
    Frame frame(0x90);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v77;
    Num r79;
    Num r123;
    int32_t v23 = call_at(i32(i32(d) + 0x1C), 0x3175E8, d, 0x422990 /* "max_count" */, c, d, e);
    int32_t v26 = i32(d);
    i32(b + 4) = v23;
    int32_t v33 = call_at(i32(v26 + 0x20), 0x317608, d, 0x4229A0 /* "num_per_spew" */, 1);
    int32_t v36 = i32(d);
    i32(b + 8) = v33;
    Num r44 = call_f_at(i32(v36 + 0x24), 0x317624, d, 0x4229B0 /* "max_life" */);
    f32(frame.sp + 0x20) = 0.0f;
    f32(frame.sp + 0x24) = 0.0f;
    f32(frame.sp + 0x28) = 0.0f;
    int32_t v49 = i32(d);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    f32(b + 0xC) = r44;
    call_at(i32(v49 + 0x38), 0x31766C, frame.sp, d, 0x4229C0 /* "random_spread" */, frame.sp + 0x10);
    int32_t v59 = i32(frame.sp + 8);
    u64(b + 0x10) = u64(frame.sp);
    i32(b + 0x18) = v59;
    Num r69 = call_f_at(i32(i32(d) + 0x28), 0x3176A0, d, 0x4229D0 /* "gravity" */, Num(0.0f));
    int32_t v70 = i32(d);
    f32(b + 0x1C) = r69;
    call_at(i32(v70 + 0x28), 0x3176C0, d, 0x4229D8 /* "drag" */, Num(0.0f));
    v77 = result();
    r79 = result_f();
    f32(b + 0x20) = r79;
    if (e != 0) {
        v77 = 6;
        if (e != 6) {
            int32_t v86 = call_at(i32(i32(d) + 0x14), 0x3176E8, d, 0x4227A0 /* "texture" */);
            call(f_003A7C70, 0x3176F8, c, v86, 0x10);
            i8(c + 0xF) = 0;
            Num r104 = call_f_at(i32(i32(d) + 0x28), 0x317718, d, 0x422A08 /* "radius" */, Num(0.0f));
            int32_t v105 = i32(d);
            f32(b + 0x24) = r104;
            Num r114 = call_f_at(i32(v105 + 0x28), 0x317738, d, 0x422A10 /* "alpha_ramp" */, Num(0.0f));
            int32_t v115 = i32(d);
            f32(b + 0x28) = r114;
            call_at(i32(v115 + 0x28), 0x317758, d, 0x422A20 /* "alpha_constant" */, Num(0.0f));
            v77 = result();
            r123 = result_f();
            f32(b + 0x2C) = r123;
        }
    }
    return ret(v77);
}
DECOMP_PORT(003175A0, kDiffNoResult)

// FireworkReadShape
static void decomp_00317780(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    uint64_t v49;
    int32_t v18 = call_at(i32(i32(c) + 0x4C), 0x3177BC, c, 0x422AA8 /* "shape" */, i32(0x3DC0CC));
    int32_t v21 = i32(c);
    i32(b + 0x54) = v18;
    int32_t v27 = call_at(i32(v21 + 0x1C), 0x3177D8, c, 0x422AB0 /* "count" */);
    int32_t v30 = i32(c);
    i32(b + 0x58) = v27;
    Num r38 = call_f_at(i32(v30 + 0x24), 0x3177F4, c, 0x422AB8 /* "speed" */);
    int32_t v40 = i32(c);
    f32(b + 0x5C) = r38;
    if (call_at(i32(v40 + 0xC), 0x317814, c, 0x422AC0 /* "axis" */) != 0) {
        call_at(i32(i32(c) + 0x34), 0x317860, frame.sp, c, 0x422AC0 /* "axis" */);
        v49 = u64(frame.sp);
        int32_t v61 = i32(frame.sp + 8);
        u64(b + 0x60) = v49;
        i32(b + 0x68) = v61;
        i32(b + 0x6C) = 0;
    } else {
        i32(frame.sp) = 0;
        v49 = 1;
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        int32_t v51 = i32(frame.sp + 8);
        u64(b + 0x60) = u64(frame.sp);
        i32(b + 0x68) = v51;
        i32(b + 0x6C) = 1;
    }
    return ret(v49);
}
DECOMP_PORT(00317780, kDiffNoResult)

// FireworkSystemMake
static void decomp_00317898(void) {
    Frame frame(0xD0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v131;
    int32_t v10;
    int32_t v143;
    int32_t v145;
    int32_t v153;
    int32_t v26;
    Num r154;
    Num r155;
    Num r156;
    Num r157;
    Num r158;
    uint64_t v35;
    uint64_t v36;
    uint64_t v37;
    int32_t v39;
    int32_t v167;
    int32_t v183;
    int32_t v56;
    int32_t v186;
    int32_t v60;
    int32_t v61;
    int32_t v188;
    int32_t v190;
    int32_t v69;
    int32_t v201;
    int32_t v75;
    int32_t v212;
    uint64_t v92;
    uint64_t v93;
    uint64_t v94;
    int32_t v96;
    int32_t v113;
    int32_t v116;
    int32_t v118;
    int32_t v120;
    v10 = i32(b);
    if ((uint32_t)v10 >= (uint32_t)7) {
        call(f_00331DF0, 0x317D84, 0x422B88 /* "fireworks: invalid system type %d (line %d)" */, v10, 0x8C6, d);
        v75 = 0;
    } else {
        if (v10 == 1) {
            v212 = call(f_0012E870, 0x317A10, 0x74, 0x422B80 /* "fw sys" */);
            v75 = call(f_00315330, 0x317A24, v212, b, c, d);
        } else {
            if (v10 == 2) {
                v201 = call(f_0012E870, 0x317A3C, 0x44, 0x422B80 /* "fw sys" */);
                v75 = call(f_00316510, 0x317A48, v201, b);
            } else {
                if (v10 == 3) {
                    v167 = call(f_0012E870, 0x317A60, 0x14, 0x422B80 /* "fw sys" */);
                    i32(v167 + 4) = i32(b + 0x70);
                    i32(v167) = 0x423058;
                    i32(v167 + 8) = call(f_00308E10, 0x317A84, c, 0);
                    v183 = call(f_0012E7D0, 0x317A9C, i32(v167 + 4) * 0x10, 0x422708 /* "fw origin tab" */);
                    v186 = i32(v167 + 4);
                    v188 = v186 - 1;
                    if (v186 != 0) {
                        v190 = ~v188 & 3;
                        if (v190 != 0) {
                            if (v190 < 3) v188 = (1 >= v190 ? v186 - 2 : v188) - 1;
                            --v188;
                            if (v188 == -1) {
                                i32(v167 + 0xC) = v183;
                                goto L317B08;
                            }
                        }
                        for (;;) {
                            v188 -= 4;
                            if (v188 == -1) break;
                        }
                    }
                    i32(v167 + 0xC) = v183;
L317B08:
                    v75 = v167;
                    i32(v167 + 0x10) = 0;
                } else {
                    if (v10 == 4) {
                        v131 = call(f_0012E870, 0x317B24, 8, 0x422B80 /* "fw sys" */);
                        i32(v131) = 0x423038;
                        call(f_00303120, 0x317B3C, frame.sp);
                        v143 = i32(b + 4);
                        v145 = i32(b + 8);
                        f32(frame.sp + 4) = f32(b + 0xC);
                        i32(frame.sp) = v143;
                        i32(frame.sp + 0xC) = v145;
                        i32(frame.sp + 0x10) = 8;
                        f32(frame.sp + 8) = 1.0f;
                        v153 = i32(b + 0x18);
                        u64(frame.sp + 0x18) = u64(b + 0x10);
                        i32(frame.sp + 0x20) = v153;
                        f32(frame.sp + 0x80) = 1.0f;
                        f32(frame.sp + 0x88) = 1.0f;
                        r154 = f32(b + 0x2C);
                        f32(frame.sp + 0x84) = 1.0f;
                        r155 = f32(b + 0x1C);
                        r156 = f32(b + 0x20);
                        r157 = f32(b + 0x24);
                        r158 = f32(b + 0x28);
                        u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
                        i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
                        f32(frame.sp + 0x38) = r155;
                        f32(frame.sp + 0x3C) = r156;
                        f32(frame.sp + 0x4C) = r157;
                        f32(frame.sp + 0x50) = r158;
                        f32(frame.sp + 0x54) = r154;
                        f32(frame.sp + 0x74) = 1.0f;
                        i32(frame.sp + 0x30) = 0;
                        i32(frame.sp + 0x40) = 0;
                        i32(frame.sp + 0x44) = 0;
                        i32(frame.sp + 0x48) = 0;
                        i32(frame.sp + 0x58) = 0;
                        f32(frame.sp + 0x5C) = 1.0f;
                        i32(v131 + 4) = call(f_00303308, 0x317C00, frame.sp, 0x422750 /* "fw blur sys" */, c);
                        v75 = v131;
                    } else {
                        if (v10 == 5) {
                            v26 = call(f_0012E870, 0x317C1C, 0x3C, 0x422B80 /* "fw sys" */);
                            i32(v26) = 0x4230F8;
                            v92 = u64(b + 0xC);
                            v93 = u64(b + 0x14);
                            v94 = u64(b + 0x1C);
                            u64(v26 + 4) = u64(b + 4);
                            u64(v26 + 0xC) = v92;
                            u64(v26 + 0x14) = v93;
                            u64(v26 + 0x1C) = v94;
                            v96 = i32(b + 0x2C);
                            u64(v26 + 0x24) = u64(b + 0x24);
                            i32(v26 + 0x2C) = v96;
                            f32(v26 + 0x1C) = f32(v26 + 0x1C) * 9.81f;
                            f32(v26 + 0x28) = f32(v26 + 0x28) / f32(v26 + 0xC);
                            i32(v26 + 0x30) = call(f_00355290, 0x317CB8, c, 0);
                            v113 = call(f_0012E7D0, 0x317CD8, i32(v26 + 4) * 0x24, 0x422460 /* "fw part tab" */);
                            v116 = i32(v26 + 4);
                            v118 = v116 - 1;
                            if (v116 != 0) {
                                v120 = ~v118 & 3;
                                if (v120 != 0) {
                                    if (v120 < 3) v118 = (1 >= v120 ? v116 - 2 : v118) - 1;
                                    --v118;
                                    if (v118 == -1) {
                                        i32(v26 + 0x34) = v113;
                                        goto L317D40;
                                    }
                                }
                                for (;;) {
                                    v118 -= 4;
                                    if (v118 == -1) break;
                                }
                            }
                            i32(v26 + 0x34) = v113;
                        } else {
                            if (v10 == 6) {
                                v69 = call(f_0012E870, 0x317D5C, 0x48, 0x422B80 /* "fw sys" */);
                                v75 = call(f_00314E78, 0x317D6C, v69, b, d);
                                return ret(v75);
                            }
                            v26 = call(f_0012E870, 0x3178F0, 0x3C, 0x422B80 /* "fw sys" */);
                            i32(v26) = 0x4230F8;
                            v35 = u64(b + 0xC);
                            v36 = u64(b + 0x14);
                            v37 = u64(b + 0x1C);
                            u64(v26 + 4) = u64(b + 4);
                            u64(v26 + 0xC) = v35;
                            u64(v26 + 0x14) = v36;
                            u64(v26 + 0x1C) = v37;
                            v39 = i32(b + 0x2C);
                            u64(v26 + 0x24) = u64(b + 0x24);
                            i32(v26 + 0x2C) = v39;
                            f32(v26 + 0x1C) = f32(v26 + 0x1C) * 9.81f;
                            f32(v26 + 0x28) = f32(v26 + 0x28) / f32(v26 + 0xC);
                            i32(v26 + 0x30) = call(f_00355290, 0x317990, 0x422520, 0);
                            v56 = call(f_0012E7D0, 0x3179B0, i32(v26 + 4) * 0x24, 0x422460 /* "fw part tab" */);
                            v60 = i32(v26 + 4);
                            v61 = v60 - 1;
                            if (v60 != 0) {
                                for (;;) {
                                    --v61;
                                    if (v61 == -1) break;
                                }
                            }
                            i32(v26 + 0x34) = v56;
                            i32(v26) = 0x4230D8;
                        }
L317D40:
                        v75 = v26;
                        i32(v26 + 0x38) = 0;
                    }
                }
            }
        }
    }
    return ret(v75);
}
DECOMP_PORT(00317898, 0)

// FireworkListDestroy
static void decomp_00317DA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i8(self) = 0;
    int32_t v9 = i32(self + 0x10);
    int32_t v10 = b & 1;
    if (v9 != 0) {
        call(f_00319C48, 0x317DD0, kKeep, v9);
        i32(self + 0x10) = 0;
        v10 = b & 1;
    }
    if (v10 == 0) return ret(v10);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00317DA0, kDiffNoResult)

// FireworkListFind
static void decomp_00317E08(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v67;
    int32_t v19;
    int32_t v89;
    int32_t v98;
    int32_t v37;
    int32_t v38;
    int32_t v41;
    int32_t v43;
    int32_t v44;
    int32_t v114;
    int32_t v59;
    if (call(f_00319CD0, 0x317E3C, self) == 0) {
        if (firework_files::list_count() < 8) {
            v37 = 0;
            v38 = firework_files::of_track();
            i32(frame.sp + 0x10) = firework_files::shared();
            i32(frame.sp + 0x14) = v38;
            v41 = frame.sp;
            u64(frame.sp) = u64(frame.sp + 0x10);
            for (;;) {
                v43 = i32(v41);
                if (v43 == 0) {
                    ++v37;
                } else {
                    v44 = 0;
                    for (;;) {
                        if (call_at(i32(i32(v43) + 0xC), 0x317F74, v43, v44) == 0) {
                            ++v37;
                            break;
                        }
                        v59 = call_at(i32(i32(v43) + 0xC), 0x317EF0, v43, v44);
                        v67 = call_at(i32(i32(v59) + 8), 0x317F04, v59);
                        if (call(f_003A72D8, 0x317F10, v67, 0x422C10 /* "list" */) != 0) {
                            ++v44;
                        } else {
                            if (call_at(i32(i32(v59) + 0xC), 0x317F30, v59, 0x422448 /* "name" */) != 0) {
                                v89 = call_at(i32(i32(v59) + 0x14), 0x317F48, v59, 0x422448 /* "name" */);
                                if (call(f_003A7648, 0x317F54, v89, self) == 0) {
                                    v98 = 0;
                                    if (v59 == 0) goto L317FE0;
                                    call(f_00318028, 0x317FBC, firework_files::lists() + firework_files::list_count() * 0x14, v59);
                                    v114 = firework_files::list_count();
                                    firework_files::list_count() = v114 + 1;
                                    v98 = firework_files::lists() + v114 * 0x14;
                                    goto L317FF0;
                                }
                            }
                            ++v44;
                        }
                    }
                }
                v41 += 4;
                if ((uint32_t)v37 >= (uint32_t)2) {
                    v98 = 0;
                    break;
                }
            }
L317FE0:
            call(f_00331E48, 0x317FF0, 0x422C18 /* "fireworks: could not find list '%s'" */, self);
L317FF0:
            v19 = v98;
        } else if (i32(0x3DC0F4) != 0) {
            v19 = 0;
        } else {
            call(f_00331E48, 0x317E80, 0x422BF0 /* "fireworks: exceeded list limit" */);
            i32(0x3DC0F4) = 1;
            v19 = 0;
        }
    } else {
        v19 = call(f_00319CD0, 0x317E4C, self);
    }
    return ret(v19);
}
DECOMP_PORT(00317E08, 0)

// FireworkListRead
static void decomp_00318028(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = 0;
    int32_t i = 0;
    int32_t v26 = call_at(i32(i32(b) + 0x14), 0x318084, b, 0x422448 /* "name" */);
    call(f_003A7C70, 0x318094, self, v26, 0x10);
    i8(self + 0xF) = 0;
    i32(self + 0x10) = 0;
    int32_t v38 = b;
    for (;;) {
        if (call_at(i32(i32(b) + 0x58), 0x31814C, v38, i) == 0) break;
        int32_t v51 = call_at(i32(i32(b) + 0x58), 0x318164, b, i);
        int32_t v58 = call_at(i32(i32(v51) + 8), 0x318178, v51);
        if (call(f_003A72D8, 0x318184, v58, 0x4227E0 /* "system" */) != 0) break;
        if (firework_files::nodes_in_use() == 0) {
            int32_t v71 = call(f_0012E870, 0x3180C0, 0x24, 0x422428 /* "list_node_t::pool" */);
            firework_files::node_pool() = call(f_0012FCF0, 0x3180D8, v71, 0x422428 /* "list_node_t::pool" */, 0x20, 0x10);
        }
        int32_t v82 = call(f_0012FBE0, 0x3180E4, firework_files::node_pool());
        int32_t v86 = firework_files::nodes_in_use();
        if (v82 != 0) firework_files::nodes_in_use() = v86 + 1;
        int32_t v93 = call_at(i32(i32(b) + 0x58), 0x31810C, b, i);
        call(f_00318200, 0x31811C, self, v82, v93);
        if (v9 == 0) {
            i32(self + 0x10) = v82;
        } else {
            i32(v9 + 0xC) = v82;
        }
        v9 = v82;
        ++i;
        v38 = b;
        if (i >= 4) break;
    }
    int32_t v103 = i32(self + 0x10);
    if (v103 != 0) return ret(v103);
    return tail(frame, f_00331DF0, 0x422C70 /* "fireworks: list '%s' has no nodes!" */, self);
}
DECOMP_PORT(00318028, kDiffNoResult)

// FireworkListReadNode
static void decomp_00318200(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v22 = call_at(i32(i32(c) + 0x14), 0x318248, c, 0x4227E0 /* "system" */, c);
    int32_t v26 = call(f_00317030, 0x318250, v22);
    if (v26 != 0) {
        i32(frame.sp + 0x20) = 0;
    } else {
        int32_t v37 = call_at(i32(i32(c) + 0x14), 0x318278, c, 0x4227E0 /* "system" */);
        call(f_00331DF0, 0x318288, 0x422CC0 /* "fireworks: list '%s' refers to invalid system '%s'" */, self, v37);
        i32(frame.sp + 0x20) = 0;
    }
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    int32_t v50 = i32(c);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    i32(b) = v26;
    call_at(i32(v50 + 0x38), 0x3182D4, frame.sp, c, 0x422CF8 /* "color" */, frame.sp + 0x10);
    int32_t v80 = i32(i32(c) + 0xC);
    int32_t v90 = (to_int(max(0.0f, min(f32(frame.sp), 1.0f)) * 255.0f) & 0xFF) << 0x10;
    int32_t v95 = (to_int(max(0.0f, min(f32(frame.sp + 8), 1.0f)) * 255.0f) & 0xFF) | (int32_t)0xFF000000u | (((to_int(max(0.0f, min(f32(frame.sp + 4), 1.0f)) * 255.0f) & 0xFF) * 0x100) | v90);
    i32(b + 4) = v95;
    int32_t v100 = call_at(v80, 0x31836C, c, 0x422CF8 /* "color" */, v95, v90, (int32_t)0xFF000000u) ^ 1;
    i32(b + 0xC) = 0;
    i32(b + 8) = v100;
    return ret(v100);
}
DECOMP_PORT(00318200, kDiffNoResult)

// FireworkEffectDestroy
static void decomp_003183A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    i8(self) = 0;
    i32(self + 0x50) = 0;
    i32(self + 0x58) = 0;
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(003183A0, kDiffNoResult)

// FireworkEffectFind
static void decomp_003183C8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v67;
    int32_t v19;
    int32_t v89;
    int32_t v98;
    int32_t v37;
    int32_t v38;
    int32_t v41;
    int32_t v43;
    int32_t v44;
    int32_t v114;
    int32_t v59;
    if (call(f_00319808, 0x3183FC, self) == 0) {
        if (firework_files::effect_count() < 8) {
            v37 = 0;
            v38 = firework_files::of_track();
            i32(frame.sp + 0x10) = firework_files::shared();
            i32(frame.sp + 0x14) = v38;
            v41 = frame.sp;
            u64(frame.sp) = u64(frame.sp + 0x10);
            for (;;) {
                v43 = i32(v41);
                if (v43 == 0) {
                    ++v37;
                } else {
                    v44 = 0;
                    for (;;) {
                        if (call_at(i32(i32(v43) + 0xC), 0x318534, v43, v44) == 0) {
                            ++v37;
                            break;
                        }
                        v59 = call_at(i32(i32(v43) + 0xC), 0x3184B0, v43, v44);
                        v67 = call_at(i32(i32(v59) + 8), 0x3184C4, v59);
                        if (call(f_003A72D8, 0x3184D0, v67, 0x422450 /* "effect" */) != 0) {
                            ++v44;
                        } else {
                            if (call_at(i32(i32(v59) + 0xC), 0x3184F0, v59, 0x422448 /* "name" */) != 0) {
                                v89 = call_at(i32(i32(v59) + 0x14), 0x318508, v59, 0x422448 /* "name" */);
                                if (call(f_003A7648, 0x318514, v89, self) == 0) {
                                    v98 = 0;
                                    if (v59 == 0) goto L3185A0;
                                    call(f_003185E8, 0x31857C, firework_files::effects() + firework_files::effect_count() * 0x78, v59);
                                    v114 = firework_files::effect_count();
                                    firework_files::effect_count() = v114 + 1;
                                    v98 = firework_files::effects() + v114 * 0x78;
                                    goto L3185B0;
                                }
                            }
                            ++v44;
                        }
                    }
                }
                v41 += 4;
                if ((uint32_t)v37 >= (uint32_t)2) {
                    v98 = 0;
                    break;
                }
            }
L3185A0:
            call(f_00331E48, 0x3185B0, 0x422D80 /* "fireworks: could not find effect '%s'" */, self);
L3185B0:
            v19 = v98;
        } else if (i32(0x3DC100) != 0) {
            v19 = 0;
        } else {
            call(f_00331E48, 0x318440, 0x422D58 /* "fireworks: exceeded effect limit" */);
            i32(0x3DC100) = 1;
            v19 = 0;
        }
    } else {
        v19 = call(f_00319808, 0x31840C, self);
    }
    return ret(v19);
}
DECOMP_PORT(003183C8, 0)

// FireworkEffectRead
static void decomp_003185E8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v102;
    int32_t i = 0;
    int32_t v20 = call_at(i32(i32(b) + 0x14), 0x31862C, b, 0x422448 /* "name" */);
    call(f_003A7C70, 0x31863C, self, v20, 0x10);
    i8(self + 0xF) = 0;
    int32_t v32 = b;
    for (;;) {
        if (call_at(i32(i32(b) + 0x58), 0x31869C, v32, i) == 0) break;
        int32_t v45 = call_at(i32(i32(b) + 0x58), 0x3186B4, b, i);
        int32_t v52 = call_at(i32(i32(v45) + 8), 0x3186C8, v45);
        if (call(f_003A72D8, 0x3186D8, v52, 0x422C10 /* "list" */) != 0) break;
        int32_t v62 = i * 0x10;
        int32_t v64 = i;
        ++i;
        int32_t v69 = call_at(i32(i32(b) + 0x58), 0x318670, b, v64);
        call(f_003187C8, 0x318680, self, self + v62 + 0x10, v69);
        v32 = b;
        if (i >= 4) break;
    }
    int32_t v79 = i32(b);
    firework_effect::list_count(self) = i;
    Num r86 = call_f_at(i32(v79 + 0x24), 0x3186F8, b, 0x422DD0 /* "lifetime" */);
    firework_effect::lifetime(self) = r86;
    if (!(abs(r86) <= 1.1920929e-07f) && !(r86 < 0.0f)) {
        v102 = i32(b);
    } else {
        call(f_00331DF0, 0x31874C, 0x422DE0, self);
        v102 = i32(b);
    }
    int32_t v108 = call_at(i32(v102 + 0x54), 0x318764, b, 0x422E20 /* "smoke" */);
    if (v108 == 0) {
        firework_effect::has_smoke(self) = 0;
    } else {
        int32_t v117 = call_at(i32(i32(b) + 0x54), 0x318780, b, 0x422E20 /* "smoke" */);
        call(f_00319710, 0x318790, kKeep, self + 0x5C, v117);
        v108 = 1;
        firework_effect::has_smoke(self) = 1;
    }
    return ret(v108);
}
DECOMP_PORT(003185E8, kDiffNoResult)

// FireworkEffectReadList
static void decomp_003187C8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v83;
    int32_t v23 = call_at(i32(i32(c) + 0x14), 0x318814, c, 0x422C10 /* "list" */, c);
    int32_t v27 = call(f_00317E08, 0x31881C, v23);
    int32_t v31 = i32(c);
    if (v27 == 0) {
        int32_t v38 = call_at(i32(v31 + 0x14), 0x318840, c, 0x422C10 /* "list" */);
        call(f_00331DF0, 0x318850, 0x422E28 /* "fireworks: effect '%s' refers to invalid list '%s'" */, self, v38);
        v31 = i32(c);
    }
    int32_t v48 = i32(v27 + 0x10);
    int32_t v50 = i32(v31 + 0x24);
    i32(b) = v48;
    Num r55 = call_f_at(v50, 0x318870, c, 0x422AB8 /* "speed" */, v48);
    int32_t v57 = i32(c);
    f32(b + 4) = r55;
    Num r66 = call_f_at(i32(v57 + 0x28), 0x318894, c, 0x422E60 /* "delay" */, Num(0.0f));
    int32_t v67 = i32(c);
    f32(b + 8) = r66;
    Num r75 = call_f_at(i32(v67 + 0x24), 0x3188B0, c, 0x422A70 /* "interval" */);
    f32(b + 0xC) = r75;
    if (!(abs(r75) <= 1.1920929e-07f)) {
        if (!(r75 < 0.0f)) return ret(0);
        v83 = i32(c);
    } else {
        v83 = i32(c);
    }
    int32_t v92 = call_at(i32(v83 + 0x14), 0x31890C, c, 0x422C10 /* "list" */);
    return tail(frame, f_00331DF0, 0x422E68, v92);
}
DECOMP_PORT(003187C8, kDiffNoResult)

// FireworkObjectDestroy
static void decomp_00318960(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00318960, kDiffNoResult)

// FireworkSourceRead
static void decomp_00318980(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v13;
    if (call(f_00318BE0, 0x3189A0, self) != 0) {
        if (firework_source::count() < 0x10) {
            int32_t v31 = call_at(i32(i32(self) + 0x14), 0x3189FC, self, 0x422450 /* "effect" */);
            int32_t v35 = call(f_003183C8, 0x318A04, v31);
            int32_t v39 = firework_source::count();
            if (v35 != 0) {
                int32_t v47 = i32(i32(self) + 0x34);
                int32_t v53 = firework_source::sources() + v39 * 0x34;
                i32(v53) = v35;
                call_at(v47, 0x318A50, frame.sp, self, 0x422F80 /* "loc" */, v35);
                int32_t v59 = i32(frame.sp + 8);
                u64(v53 + 4) = u64(frame.sp);
                i32(v53 + 0xC) = v59;
                call_at(i32(i32(self) + 0x34), 0x318A84, frame.sp, self, 0x422F88 /* "dir" */);
                int32_t v71 = i32(frame.sp + 8);
                u64(v53 + 0x10) = u64(frame.sp);
                i32(v53 + 0x18) = v71;
                f32(frame.sp + 0x20) = 0.0f;
                f32(frame.sp + 0x24) = 0.0f;
                f32(frame.sp + 0x28) = 0.0f;
                int32_t v76 = i32(self);
                uint64_t v77 = u64(frame.sp + 0x20);
                int32_t v78 = i32(frame.sp + 0x28);
                u64(frame.sp + 0x10) = v77;
                i32(frame.sp + 0x18) = v78;
                call_at(i32(v76 + 0x38), 0x318AE0, frame.sp, self, 0x422CF8 /* "color" */, frame.sp + 0x10, v77, v78);
                int32_t v107 = i32(0x3DC0D0);
                int32_t v111 = i32(i32(self) + 0x4C);
                int32_t v116 = (to_int(max(0.0f, min(f32(frame.sp), 1.0f)) * 255.0f) & 0xFF) << 0x10;
                int32_t v120 = ((to_int(max(0.0f, min(f32(frame.sp + 4), 1.0f)) * 255.0f) & 0xFF) * 0x100) | v116;
                i32(v53 + 0x1C) = (to_int(max(0.0f, min(f32(frame.sp + 8), 1.0f)) * 255.0f) & 0xFF) | (int32_t)0xFF000000u | v120;
                int32_t v124 = call_at(v111, 0x318B80, self, 0x422F90 /* "trigger" */, v107, v120, v116, (int32_t)0xFF000000u);
                int32_t v127 = i32(self);
                i32(v53 + 0x20) = v124;
                Num r136 = call_f_at(i32(v127 + 0x28), 0x318BA0, self, 0x422E60 /* "delay" */, Num(0.0f));
                int32_t v137 = firework_source::count();
                v13 = 1;
                f32(v53 + 0x2C) = 0.0f;
                f32(v53 + 0x24) = r136;
                firework_source::count() = v137 + 1;
                f32(v53 + 0x28) = 0.0f;
                i16(v53 + 0x30) = 0;
                return ret(v13);
            }
        } else {
            v13 = 0;
            if (i32(0x3DC10C) != 0) return ret(v13);
            call(f_00331E48, 0x3189DC, 0x422F58 /* "fireworks: exceeded source limit" */);
            i32(0x3DC10C) = 1;
        }
        v13 = 0;
    } else {
        v13 = 1;
    }
    return ret(v13);
}
DECOMP_PORT(00318980, 0)

// FireworkSourceIsWanted
static void decomp_00318BE0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v64;
    int32_t v34;
    int32_t v69;
    int32_t v16;
    int32_t v53;
    int32_t v25;
    int32_t v26;
    int32_t v30;
    v16 = call_at(i32(i32(self) + 0x4C), 0x318C18, self, 0x422F90 /* "trigger" */, i32(0x3DC0D0));
    if (v16 == 1) {
        v69 = call(f_00120C50, 0x318CC4);
        v64 = v69 >= call(f_00120DA8, 0x318CCC);
    } else {
        if (v16 >= 2) {
            if (v16 != 2) goto L318CD8;
        } else if (v16 != 0) goto L318CD8;
        v25 = 0;
        v26 = call(f_00120C80, 0x318C54);
        v30 = call(f_00125388, 0x318C5C, v26);
        v34 = call(f_0010B000, 0x318C64, i32(v30 + 8));
        if (call_at(i32(i32(self) + 0x54), 0x318C84, self, 0x422F98 /* "events" */) != 0) {
            v53 = call_at(i32(i32(self) + 0x54), 0x318C9C, self, 0x422F98 /* "events" */);
            v25 = call_at(i32(i32(v53) + 0xC), 0x318CB0, v53, v34) != 0;
        }
        v64 = v25;
        return ret(v64);
L318CD8:
        call(f_00331DF0, 0x318CE0, 0x422FA0 /* "fireworks: invalid trigger identifier" */);
        v64 = 0;
    }
    return ret(v64);
}
DECOMP_PORT(00318BE0, 0)

// FireworkSourceCheckStart
static void decomp_00318D00(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v9;
    int32_t v12;
    int32_t v14;
    int32_t v7;
    v7 = u16(self + 0x30);
    v9 = v7 < 2;
    if (v7 == 1) {
        v9 = 2;
        if (firework_source::started(self) <= x0) i16(self + 0x30) = v9;
    } else {
        if (v9 == 0) {
            v9 = 2;
            if (v7 == 2) {
                if (!(f32(firework_source::effect(self) + 0x54) <= x0 - firework_source::started(self))) return tail(frame, f_00318E18, self, x0);
                return tail(frame, f_00319290, self);
            }
        } else {
            if (v7 == 0) {
                v12 = firework_source::trigger(self);
                if (v12 != 0) {
                    v9 = v12 < 3;
                    if (v12 >= 0) {
                        v14 = 1;
                        if (v9 != 0) goto L318D94;
                    }
                    v9 = call(f_00331DF0, 0x318D90, 0x422FC8 /* "fireworks: invalid trigger" */, x0);
                    return ret(v9);
                }
                v9 = call(f_00211410, 0x318D74);
                v14 = i32(v9 + 0x20) == 3;
L318D94:
                if (v14 != 0) return tail(frame, f_003192A0, self);
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(00318D00, kDiffNoResult)

// FireworkSourceRun
static void decomp_00318E18(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v67;
    int32_t v5;
    int32_t v70;
    Num r71;
    Num r75;
    Num r76;
    Num r78;
    int32_t v19;
    Num r21;
    int32_t v22;
    Num r25;
    int32_t v26;
    Num r27;
    int32_t v30;
    Num r31;
    Num r32;
    Num r41;
    int32_t v47;
    int32_t v49;
    int32_t v51;
    int32_t v52;
    int32_t v54;
    v5 = 0;
    v19 = firework_source::effect(self);
    r21 = x0 - firework_source::started(self);
    v22 = firework_source::colour(self);
    r25 = call_f(f_002114B0, 0x318E6C);
    v26 = i32(v19 + 0x50);
    r27 = r21 - r25;
    if (v26 > 0) {
        v30 = v19 + 0x10;
        for (;;) {
            r31 = f32(v30 + 8);
            r32 = f32(v30 + 0xC);
            if (r27 < r31 + 1.1920929e-07f && r31 - 1.1920929e-07f <= r21) {
                r41 = f32(v30 + 4);
            } else {
                if (to_int((r27 - r31) / r32) >= to_int((r21 - r31) / r32)) {
                    ++v5;
                    goto L318F40;
                }
                r41 = f32(v30 + 4);
            }
            v47 = v22;
            v49 = i32(v30);
            v51 = i32(v49);
            v52 = i32(v49 + 8);
            f32(frame.sp) = f32(self + 0x10) * r41;
            v54 = i32(v51);
            f32(frame.sp + 4) = f32(self + 0x14) * r41;
            f32(frame.sp + 8) = f32(self + 0x18) * r41;
            if (v52 == 0) v47 = i32(v49 + 4);
            call_at(i32(v54 + 0x18), 0x318F38, v51, self + 4, frame.sp, v47, i32(v49 + 0xC));
            v26 = i32(v19 + 0x50);
            ++v5;
L318F40:
            v30 += 0x10;
            if (v5 >= v26) break;
        }
    }
    v67 = firework_source::effect(self);
    v70 = v67 + 0x5C;
    if (i32(v67 + 0x58) != 0) {
        r71 = firework_source::smoke_due(self);
        r75 = f32(v67 + 0x5C);
        if (1.0f < r71) {
            r71 -= 1.0f;
            firework_source::smoke_due(self) = r71;
        }
        r76 = r71 + r75;
        firework_source::smoke_due(self) = r76;
        if (1.0f <= r76) {
            r78 = f32(v70 + 0x18);
            f32(frame.sp) = f32(self + 0x10) * r78;
            f32(frame.sp + 4) = f32(self + 0x14) * r78;
            f32(frame.sp + 8) = f32(self + 0x18) * r78;
            v70 = call(f_002F01B8, 0x318FE0, self + 4, frame.sp, Num(f32(v70 + 4)), Num(f32(v70 + 8)), Num(f32(v70 + 0xC)), Num(f32(v70 + 0x10)), Num(f32(v70 + 0x14)));
        }
    }
    return ret(v70);
}
DECOMP_PORT(00318E18, 0)

// FireworkSourceRunNow
static void decomp_00319018(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = u16(self + 0x30);
    if (v7 != 2) return ret(v7);
    Num r11 = call_f(f_002114D0, 0x319040);
    return tail(frame, f_00318E18, self, r11);
}
DECOMP_PORT(00319018, 0)

// FireworkSourceShow
static void decomp_00319068(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_003183C8, 0x319084, b);
    firework_source::effect(self) = v9;
    if (v9 != 0) {
        int32_t v13 = call(f_00211200, 0x31909C, -1);
        f32(frame.sp) = f32(v13 + 0x24) + f32(v13 + 0x18) * 5.0f;
        f32(frame.sp + 4) = f32(v13 + 0x28) + f32(v13 + 0x1C) * 5.0f;
        f32(frame.sp + 8) = f32(v13 + 0x2C) + f32(v13 + 0x20) * 5.0f;
        call(f_00212778, 0x3190F4, frame.sp + 0x10);
        call(f_002117E8, 0x319108, i32(0x3DC0B8), i32(0x3DC0BC));
        if (call(f_00212500, 0x31911C, frame.sp + 0x10, frame.sp, self + 0x10, frame.sp + 0x30) == 0) {
            i32(frame.sp + 0x20) = 0;
            f32(frame.sp + 0x24) = 1.0f;
            i32(frame.sp + 0x28) = 0;
            int32_t v54 = i32(frame.sp + 0x28);
            u64(self + 0x10) = u64(frame.sp + 0x20);
            i32(self + 0x18) = v54;
        }
        call(f_002117F0, 0x319158);
        int32_t v59 = i32(frame.sp + 8);
        u64(self + 4) = u64(frame.sp);
        i32(self + 0xC) = v59;
        firework_source::trigger(self) = 0;
        firework_source::colour(self) = -1;
        v9 = 2;
        firework_source::started(self) = call_f(f_002114D0, 0x319184);
        i16(self + 0x30) = 2;
        firework_source::smoke_due(self) = 0.0f;
    } else {
        i16(self + 0x30) = 0;
    }
    return ret(v9);
}
DECOMP_PORT(00319068, 0)

// FireworksCommand
static void decomp_003191A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v36;
    if (call(f_003A7AB8, 0x3191C8, self, 0x422FE8 /* "start " */, 6) != 0) {
        v36 = self;
    } else {
        if (i8(self + 6) != 0) {
            call(f_0015FFF0, 0x3191F0, kKeep, self + 6);
            return tail(frame, f_00319068, i32(0x3DC110), self + 6);
        }
        v36 = self;
    }
    if (call(f_003A7AB8, 0x31921C, v36, 0x423008 /* "stop" */, 4) != 0) return tail(frame, f_0015FFF0);
    call(f_0015FFF0, 0x319244);
    i16(i32(0x3DC110) + 0x30) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(003191A8, 0)

// FireworksStaticInit
static void decomp_00319260(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x319274, 0x4AEFA0));
}
DECOMP_PORT(00319260, 0)

// FireworksNothing2
static void decomp_00319280(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00319280, kDiffNoResult)

// FireworkSourceArm
static void decomp_00319288(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i16(self + 0x30) = 0;
    return;
}
DECOMP_PORT(00319288, 0)

// FireworkSourceStop
static void decomp_00319290(void) {
    const int32_t self = arg(0);
    i16(self + 0x30) = 3;
    return ret(3);
}
DECOMP_PORT(00319290, kDiffNoResult)

// FireworkSourceStart
static void decomp_003192A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v18;
    Num r8 = call_f(f_002114D0, 0x3192B4);
    Num r9 = firework_source::delay(self);
    Num r14 = r8 + r9;
    firework_source::started(self) = r14;
    if (!(abs(r9) <= 1.1920929e-07f)) {
        v18 = 1;
    } else {
        v18 = 2;
    }
    i16(self + 0x30) = v18;
    return ret_f(r14, v18);
}
DECOMP_PORT(003192A0, kDiffFloatRet | kDiffNoResult)

// FireworkSourceUpdate
static void decomp_00319308(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v2 = 3;
    if (u16(self + 0x30) != 3) {
        call(f_00318D00, 0x319334, self, x0);
        v2 = 2;
        if (u16(self + 0x30) == 2) {
            call(f_00318E18, 0x319350, self, x0);
            v2 = i32(0x3DC11C) & 0x1F;
            if (v2 == 0) v2 = call(f_0030B0F8, 0x319374, self + 4, Num(0.5625f));
        }
    }
    return ret(v2);
}
DECOMP_PORT(00319308, kDiffNoResult)

// FireworkSourceReset
static void decomp_00319388(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    firework_source::smoke_due(self) = 0.0f;
    firework_source::started(self) = 0.0f;
    i16(self + 0x30) = 0;
    return;
}
DECOMP_PORT(00319388, kDiffNoResult)

// FireworkSourceTriggered
static void decomp_00319398(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v4 = firework_source::trigger(self);
    if (v4 != 0) {
        if (v4 >= 0) {
            v10 = 1;
            if (v4 < 3) return ret(v10);
        }
        call(f_00331DF0, 0x3193E0, 0x422FC8 /* "fireworks: invalid trigger" */);
        v10 = 0;
    } else {
        int32_t v5 = call(f_00211410, 0x3193B4);
        v10 = i32(v5 + 0x20) == 3;
    }
    return ret(v10);
}
DECOMP_PORT(00319398, 0)

// FireworkSourcesUpdate
static void decomp_003193F0(void) {
    Frame frame(0x50);
    int32_t i = 0;
    Num r11 = call_f(f_002114D0, 0x319414);
    int32_t v12 = firework_source::count();
    if (v12 > 0) {
        for (;;) {
            int32_t v19 = i * 0x34;
            ++i;
            call(f_00319308, 0x319440, firework_source::sources() + v19, r11);
            v12 = i < firework_source::count();
            if (v12 == 0) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(003193F0, kDiffNoResult)

// FireworkSourcesReset
static void decomp_00319470(void) {
    Frame frame(0x40);
    int32_t v5 = firework_source::count();
    int32_t i = 0;
    if (v5 > 0) {
        for (;;) {
            int32_t v14 = i * 0x34;
            ++i;
            call(f_00319388, 0x3194B4, firework_source::sources() + v14);
            v5 = i < firework_source::count();
            if (v5 == 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00319470, kDiffNoResult)

// FireworkSourcesFree
static void decomp_003194E0(void) {
    Frame frame(0x40);
    int32_t v25 = result();
    int32_t v23;
    int32_t v5 = firework_source::sources();
    if (v5 == 0) {
        firework_source::sources() = 0;
    } else {
        int32_t v13 = i32(v5 - 0x10) * 0x34 + v5;
        if (v5 == v13) {
            v23 = firework_source::sources();
        } else {
            int32_t v15 = v13 - 0x34;
            for (;;) {
                call(f_00318960, 0x31952C, v15, 0);
                int32_t v22 = firework_source::sources() != v15;
                v15 -= 0x34;
                if (v22 == 0) {
                    v23 = firework_source::sources();
                    break;
                }
            }
        }
        v25 = call(f_0012DC38, 0x31954C, v23 - 0x10);
        firework_source::sources() = 0;
    }
    firework_source::count() = 0;
    return ret(v25);
}
DECOMP_PORT(003194E0, kDiffNoResult)

// FireworkSourcesInit
static void decomp_00319578(void) {
    Frame frame(0x90);
    int32_t v12 = 0xF;
    int32_t v18 = call(f_0012E7D0, 0x3195C0, 0x350, 0x422F48 /* "fwSource tab" */);
    i32(v18) = 0x10;
    int32_t v23 = v18 + 0x10;
    for (;;) {
        call(f_003A5FD0, 0x3195E4, v23, 0, 0x34);
        i16(v23 + 0x30) = 0;
        call(f_003A5FD0, 0x3195FC, v23 + 0x34, 0, 0x34);
        i16(v23 + 0x64) = 0;
        call(f_003A5FD0, 0x319614, v23 + 0x68, 0, 0x34);
        i16(v23 + 0x98) = 0;
        call(f_003A5FD0, 0x31962C, v23 + 0x9C, 0, 0x34);
        i16(v23 + 0xCC) = 0;
        call(f_003A5FD0, 0x319644, v23 + 0xD0, 0, 0x34);
        int32_t v59 = v23 + 0x138;
        i16(v23 + 0x100) = 0;
        call(f_003A5FD0, 0x31965C, v23 + 0x104, 0, 0x34);
        int32_t v66 = v23 + 0x16C;
        i16(v23 + 0x134) = 0;
        call(f_003A5FD0, 0x319674, v59, 0, 0x34);
        v23 += 0x1A0;
        i16(v59 + 0x30) = 0;
        call(f_003A5FD0, 0x31968C, v66, 0, 0x34);
        v12 -= 8;
        i16(v66 + 0x30) = 0;
        if (v12 == -1) {
            firework_source::sources() = v18 + 0x10;
            firework_source::count() = 0;
            i32(0x3DC10C) = 0;
            return ret(0x3E0000);
        }
    }
}
DECOMP_PORT(00319578, kDiffNoResult)

// FireworkSourceInit
static void decomp_003196D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x3196F4, self, 0, 0x34);
    i16(self + 0x30) = 0;
    return ret(self);
}
DECOMP_PORT(003196D8, 0)

// FireworkReadSpewer
static void decomp_00319710(void) {
    Frame frame(0x30);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v71;
    Num r73;
    Num r17 = call_f_at(i32(i32(c) + 0x24), 0x319740, c, 0x422A30 /* "spew_rate" */, c);
    int32_t v18 = i32(c);
    f32(b) = r17;
    Num r26 = call_f_at(i32(v18 + 0x24), 0x31975C, c, 0x4229B0 /* "max_life" */);
    int32_t v27 = i32(c);
    f32(b + 4) = r26;
    Num r35 = call_f_at(i32(v27 + 0x24), 0x319778, c, 0x422EF0 /* "start_radius" */);
    int32_t v36 = i32(c);
    f32(b + 8) = r35;
    Num r44 = call_f_at(i32(v36 + 0x24), 0x319794, c, 0x422F00 /* "end_radius" */);
    int32_t v45 = i32(c);
    f32(b + 0xC) = r44;
    Num r53 = call_f_at(i32(v45 + 0x24), 0x3197B0, c, 0x422F10 /* "alpha" */);
    int32_t v54 = i32(c);
    f32(b + 0x10) = r53;
    Num r62 = call_f_at(i32(v54 + 0x24), 0x3197CC, c, 0x422F18 /* "brightness" */);
    int32_t v68 = i32(i32(c) + 0x28);
    f32(b + 0x14) = r62;
    call_at(v68, 0x3197F0, c, 0x422AB8 /* "speed" */, Num(1.0f));
    v71 = result();
    r73 = result_f();
    f32(b + 0x18) = r73;
    return ret(v71);
}
DECOMP_PORT(00319710, kDiffNoResult)

// FireworkEffectByName
static void decomp_00319808(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v25;
    int32_t i = 0;
    if (firework_files::effect_count() > 0) {
        for (;;) {
            v18 = i * 0x78;
            if (call(f_003A72D8, 0x319854, self, firework_files::effects() + v18) == 0) {
                v25 = firework_files::effects() + v18;
                return ret(v25);
            }
            ++i;
            if (i >= firework_files::effect_count()) break;
        }
    }
    v25 = 0;
    return ret(v25);
}
DECOMP_PORT(00319808, 0)

// FireworkEffectsFree
static void decomp_003198A0(void) {
    Frame frame(0x40);
    int32_t v25 = result();
    int32_t v23;
    int32_t v5 = firework_files::effects();
    if (v5 == 0) {
        firework_files::effects() = 0;
    } else {
        int32_t v13 = i32(v5 - 0x10) * 0x78 + v5;
        if (v5 == v13) {
            v23 = firework_files::effects();
        } else {
            int32_t v15 = v13 - 0x78;
            for (;;) {
                call(f_003183A0, 0x3198EC, v15, 0);
                int32_t v22 = firework_files::effects() != v15;
                v15 -= 0x78;
                if (v22 == 0) {
                    v23 = firework_files::effects();
                    break;
                }
            }
        }
        v25 = call(f_0012DC38, 0x31990C, v23 - 0x10);
        firework_files::effects() = 0;
    }
    firework_files::effect_count() = 0;
    return ret(v25);
}
DECOMP_PORT(003198A0, kDiffNoResult)

// FireworkEffectsInit
static void decomp_00319938(void) {
    Frame frame(0x90);
    int32_t v12 = 7;
    int32_t v18 = call(f_0012E7D0, 0x319980, 0x3D0, 0x422D48 /* "fwEffect tab" */);
    i32(v18) = 8;
    int32_t v23 = v18 + 0x10;
    i8(v23) = 0;
    for (;;) {
        call(f_003A5FD0, 0x3199A8, v23 + 0x10, 0, 0x40);
        i32(v23 + 0x50) = 0;
        i32(v23 + 0x58) = 0;
        call(f_003A5FD0, 0x3199C8, v23 + 0x5C, 0, 0x1C);
        i8(v23 + 0x78) = 0;
        call(f_003A5FD0, 0x3199E0, v23 + 0x88, 0, 0x40);
        v12 -= 4;
        i32(v23 + 0xD0) = 0;
        i32(v23 + 0xC8) = 0;
        call(f_003A5FD0, 0x3199FC, v23 + 0xD4, 0, 0x1C);
        i8(v23 + 0xF0) = 0;
        call(f_003A5FD0, 0x319A10, v23 + 0x100, 0, 0x40);
        i32(v23 + 0x148) = 0;
        i32(v23 + 0x140) = 0;
        call(f_003A5FD0, 0x319A28, v23 + 0x14C, 0, 0x1C);
        i8(v23 + 0x168) = 0;
        call(f_003A5FD0, 0x319A3C, v23 + 0x178, 0, 0x40);
        int32_t v69 = v23 + 0x1C4;
        i32(v23 + 0x1C0) = 0;
        i32(v23 + 0x1B8) = 0;
        v23 += 0x1E0;
        call(f_003A5FD0, 0x319A58, v69, 0, 0x1C);
        if (v12 == -1) {
            firework_files::effects() = v18 + 0x10;
            firework_files::effect_count() = 0;
            i32(0x3DC100) = 0;
            return ret(0x3E0000);
        }
        i8(v23) = 0;
    }
}
DECOMP_PORT(00319938, kDiffNoResult)

// FireworkEffectRun
static void decomp_00319AA0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v19;
    int32_t v23;
    Num r25;
    int32_t v26;
    Num r27;
    int32_t v30;
    Num r31;
    Num r32;
    Num r41;
    int32_t v47;
    int32_t v48;
    int32_t v53;
    Num r54;
    Num r55;
    int32_t v56;
    int32_t v57;
    v19 = 0;
    call(f_002114B0, 0x319AE8);
    v23 = result();
    r25 = result_f();
    v26 = firework_effect::list_count(self);
    r27 = x0 - r25;
    if (v26 > 0) {
        v30 = self + 0x10;
        for (;;) {
            r31 = f32(v30 + 8);
            r32 = f32(v30 + 0xC);
            if (r27 < r31 + 1.1920929e-07f && r31 - 1.1920929e-07f <= x0) {
                r41 = f32(v30 + 4);
            } else {
                if (to_int((r27 - r31) / r32) >= to_int((x0 - r31) / r32)) {
                    ++v19;
                    goto L319BB8;
                }
                r41 = f32(v30 + 4);
            }
            v47 = d;
            v48 = i32(v30);
            v53 = i32(v48);
            r54 = f32(c + 4) * r41;
            r55 = f32(c + 8) * r41;
            v56 = i32(v48 + 8);
            v57 = i32(v53);
            f32(frame.sp) = f32(c) * r41;
            f32(frame.sp + 4) = r54;
            f32(frame.sp + 8) = r55;
            if (v56 == 0) v47 = i32(v48 + 4);
            call_at(i32(v57 + 0x18), 0x319BB0, v53, b, frame.sp, v47, i32(v48 + 0xC));
            v26 = firework_effect::list_count(self);
            ++v19;
L319BB8:
            v23 = v19 < v26;
            v30 += 0x10;
            if (v23 == 0) break;
        }
    }
    return ret(v23);
}
DECOMP_PORT(00319AA0, 0)

// FireworkEffectInit
static void decomp_00319BF8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i8(self) = 0;
    call(f_003A5FD0, 0x319C1C, self + 0x10, 0, 0x40);
    firework_effect::list_count(self) = 0;
    firework_effect::has_smoke(self) = 0;
    call(f_003A5FD0, 0x319C34, self + 0x5C, 0, 0x1C);
    return ret(self);
}
DECOMP_PORT(00319BF8, 0)

// FireworkNodesFree
static void decomp_00319C48(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    int32_t v3 = b;
    if (v3 != 0) {
        int32_t v10 = firework_files::node_pool();
        for (;;) {
            int32_t v12 = i32(v3 + 0xC);
            call(f_0012FBC0, 0x319C7C, v10, v3);
            int32_t v16 = firework_files::nodes_in_use();
            firework_files::nodes_in_use() = v16 - 1;
            if (v16 == 1) {
                int32_t v18 = firework_files::node_pool();
                if (v18 == 0) {
                    firework_files::node_pool() = 0;
                } else {
                    call_at(i32(i32(v18 + 0x20) + 8), 0x319CA8, v18, 3);
                    firework_files::node_pool() = 0;
                }
            }
            v3 = v12;
            v10 = firework_files::node_pool();
            if (v3 == 0) break;
        }
    }
    return ret(v3);
}
DECOMP_PORT(00319C48, kDiffNoResult)

// FireworkListByName
static void decomp_00319CD0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v25;
    int32_t i = 0;
    if (firework_files::list_count() > 0) {
        for (;;) {
            v18 = i * 0x14;
            if (call(f_003A72D8, 0x319D1C, self, firework_files::lists() + v18) == 0) {
                v25 = firework_files::lists() + v18;
                return ret(v25);
            }
            ++i;
            if (i >= firework_files::list_count()) break;
        }
    }
    v25 = 0;
    return ret(v25);
}
DECOMP_PORT(00319CD0, 0)

// FireworkListsFree
static void decomp_00319D68(void) {
    Frame frame(0x40);
    int32_t v25 = result();
    int32_t v23;
    int32_t v5 = firework_files::lists();
    if (v5 == 0) {
        firework_files::lists() = 0;
    } else {
        int32_t v13 = i32(v5 - 0x10) * 0x14 + v5;
        if (v5 == v13) {
            v23 = firework_files::lists();
        } else {
            int32_t v15 = v13 - 0x14;
            for (;;) {
                call(f_00317DA0, 0x319DB4, v15, 0);
                int32_t v22 = firework_files::lists() != v15;
                v15 -= 0x14;
                if (v22 == 0) {
                    v23 = firework_files::lists();
                    break;
                }
            }
        }
        v25 = call(f_0012DC38, 0x319DD4, v23 - 0x10);
        firework_files::lists() = 0;
    }
    firework_files::list_count() = 0;
    return ret(v25);
}
DECOMP_PORT(00319D68, kDiffNoResult)

// FireworkListsInit
static void decomp_00319E00(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E7D0, 0x319E1C, 0xB0, 0x422BE0 /* "fwList tab" */);
    i32(v7) = 8;
    i8(v7 + 0x10) = 0;
    i32(v7 + 0x20) = 0;
    i32(v7 + 0xAC) = 0;
    i8(v7 + 0x24) = 0;
    i32(v7 + 0x34) = 0;
    i8(v7 + 0x38) = 0;
    i32(v7 + 0x48) = 0;
    i8(v7 + 0x4C) = 0;
    i32(v7 + 0x5C) = 0;
    i8(v7 + 0x60) = 0;
    i32(v7 + 0x70) = 0;
    i8(v7 + 0x74) = 0;
    i32(v7 + 0x84) = 0;
    i8(v7 + 0x88) = 0;
    i32(v7 + 0x98) = 0;
    i8(v7 + 0x9C) = 0;
    firework_files::lists() = v7 + 0x10;
    firework_files::list_count() = 0;
    i32(0x3DC0F4) = 0;
    return ret(v7);
}
DECOMP_PORT(00319E00, kDiffNoResult)

// FireworkListInit
static void decomp_00319E90(void) {
    const int32_t self = arg(0);
    i8(self) = 0;
    i32(self + 0x10) = 0;
    return ret(self);
}
DECOMP_PORT(00319E90, 0)

// FireworkReadFlipbook
static void decomp_00319EA0(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v18 = call_at(i32(i32(d) + 0x1C), 0x319ED8, d, 0x422990 /* "max_count" */, c, d);
    int32_t v21 = i32(d);
    i32(b + 0x70) = v18;
    int32_t v27 = call_at(i32(v21 + 0x14), 0x319EF4, d, 0x422938 /* "flipbook" */);
    int32_t v33 = call(f_003A7C70, 0x319F04, c, v27, 0x10);
    i8(c + 0xF) = 0;
    return ret(v33);
}
DECOMP_PORT(00319EA0, kDiffNoResult)

// FireworkReadTrail
static void decomp_00319F20(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v20 = call_at(i32(i32(d) + 0x1C), 0x319F60, d, 0x422A60 /* "max_segments" */, c, d);
    int32_t v23 = i32(d);
    i32(b + 0x30) = v20;
    Num r31 = call_f_at(i32(v23 + 0x24), 0x319F7C, d, 0x4229B0 /* "max_life" */);
    int32_t v32 = i32(d);
    f32(b + 0x34) = r31;
    Num r40 = call_f_at(i32(v32 + 0x24), 0x319F98, d, 0x422A70 /* "interval" */);
    int32_t v41 = i32(d);
    f32(b + 0x38) = r40;
    Num r50 = call_f_at(i32(v41 + 0x28), 0x319FB8, d, 0x4229D0 /* "gravity" */, Num(0.0f));
    int32_t v51 = i32(d);
    f32(b + 0x3C) = r50;
    Num r60 = call_f_at(i32(v51 + 0x28), 0x319FD8, d, 0x4229D8 /* "drag" */, Num(0.0f));
    int32_t v61 = i32(d);
    f32(b + 0x40) = r60;
    Num r69 = call_f_at(i32(v61 + 0x24), 0x319FF4, d, 0x422A08 /* "radius" */);
    int32_t v70 = i32(d);
    f32(b + 0x44) = r69;
    Num r79 = call_f_at(i32(v70 + 0x28), 0x31A014, d, 0x422A10 /* "alpha_ramp" */, Num(0.0f));
    int32_t v80 = i32(d);
    f32(b + 0x48) = r79;
    Num r89 = call_f_at(i32(v80 + 0x28), 0x31A034, d, 0x422A20 /* "alpha_constant" */, Num(0.0f));
    int32_t v90 = i32(d);
    f32(b + 0x4C) = r89;
    int32_t v96 = call_at(i32(v90 + 0x14), 0x31A050, d, 0x4227A0 /* "texture" */);
    int32_t v102 = call(f_003A7C70, 0x31A060, c, v96, 0x10);
    i8(c + 0xF) = 0;
    return ret(v102);
}
DECOMP_PORT(00319F20, kDiffNoResult)

// FireworkReadTrailSpewer
static void decomp_0031A080(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r20 = call_f_at(i32(i32(d) + 0x24), 0x31A0B8, d, 0x422A30 /* "spew_rate" */, c, d);
    int32_t v21 = i32(d);
    f32(b + 0x50) = r20;
    int32_t v27 = call_at(i32(v21 + 0x14), 0x31A0D4, d, 0x422798 /* "spewer" */);
    int32_t v33 = call(f_003A7C70, 0x31A0E4, c, v27, 0x10);
    i8(c + 0xF) = 0;
    return ret(v33);
}
DECOMP_PORT(0031A080, kDiffNoResult)

// FireworkSystemsUpdate2
static void decomp_0031A100(void) {
    Frame frame(0x40);
    int32_t v5 = firework_files::system_count();
    int32_t i = 0;
    if (v5 > 0) {
        v5 = 0x14;
        for (;;) {
            int32_t v15 = i32(i * v5 + firework_files::systems() + 0x10);
            int32_t v16 = i32(v15);
            ++i;
            call_at(i32(v16 + 0x14), 0x31A150, v15, v16);
            v5 = 0x14;
            if (i >= firework_files::system_count()) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0031A100, kDiffNoResult)

// FireworkSystemsUpdate
static void decomp_0031A178(void) {
    Frame frame(0x40);
    int32_t v5 = firework_files::system_count();
    int32_t i = 0;
    if (v5 > 0) {
        v5 = 0x14;
        for (;;) {
            int32_t v15 = i32(i * v5 + firework_files::systems() + 0x10);
            int32_t v16 = i32(v15);
            ++i;
            call_at(i32(v16 + 0x10), 0x31A1C8, v15, v16);
            v5 = 0x14;
            if (i >= firework_files::system_count()) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0031A178, kDiffNoResult)

// FireworkSystemsReset
static void decomp_0031A1F0(void) {
    Frame frame(0x40);
    int32_t v5 = firework_files::system_count();
    int32_t i = 0;
    if (v5 > 0) {
        v5 = 0x14;
        for (;;) {
            int32_t v15 = i32(i * v5 + firework_files::systems() + 0x10);
            int32_t v16 = i32(v15);
            ++i;
            call_at(i32(v16 + 0xC), 0x31A240, v15, v16);
            v5 = 0x14;
            if (i >= firework_files::system_count()) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0031A1F0, kDiffNoResult)

// FireworkSystemByName
static void decomp_0031A268(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v28;
    int32_t i = 0;
    if (firework_files::system_count() > 0) {
        for (;;) {
            v18 = i * 0x14;
            int32_t v21 = call(f_003A72D8, 0x31A2B4, self, firework_files::systems() + v18);
            int32_t v25 = firework_files::system_count();
            if (v21 == 0) {
                v28 = i32(v18 + firework_files::systems() + 0x10);
                return ret(v28);
            }
            ++i;
            if (i >= v25) break;
        }
    }
    v28 = 0;
    return ret(v28);
}
DECOMP_PORT(0031A268, 0)

// FireworkSystemsFree
static void decomp_0031A300(void) {
    Frame frame(0x40);
    int32_t v25 = result();
    int32_t v23;
    int32_t v5 = firework_files::systems();
    if (v5 == 0) {
        firework_files::systems() = 0;
    } else {
        int32_t v13 = i32(v5 - 0x10) * 0x14 + v5;
        if (v5 == v13) {
            v23 = firework_files::systems();
        } else {
            int32_t v15 = v13 - 0x14;
            for (;;) {
                call(f_00316FC8, 0x31A34C, v15, 0);
                int32_t v22 = firework_files::systems() != v15;
                v15 -= 0x14;
                if (v22 == 0) {
                    v23 = firework_files::systems();
                    break;
                }
            }
        }
        v25 = call(f_0012DC38, 0x31A36C, v23 - 0x10);
        firework_files::systems() = 0;
    }
    firework_files::system_count() = 0;
    return ret(v25);
}
DECOMP_PORT(0031A300, kDiffNoResult)

// FireworkSystemsInit
static void decomp_0031A398(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E7D0, 0x31A3B4, 0xB0, 0x4227A8 /* "fwSystem tab" */);
    i32(v7) = 8;
    i8(v7 + 0x10) = 0;
    i32(v7 + 0x20) = 0;
    i32(v7 + 0xAC) = 0;
    i8(v7 + 0x24) = 0;
    i32(v7 + 0x34) = 0;
    i8(v7 + 0x38) = 0;
    i32(v7 + 0x48) = 0;
    i8(v7 + 0x4C) = 0;
    i32(v7 + 0x5C) = 0;
    i8(v7 + 0x60) = 0;
    i32(v7 + 0x70) = 0;
    i8(v7 + 0x74) = 0;
    i32(v7 + 0x84) = 0;
    i8(v7 + 0x88) = 0;
    i32(v7 + 0x98) = 0;
    i8(v7 + 0x9C) = 0;
    firework_files::systems() = v7 + 0x10;
    firework_files::system_count() = 0;
    i32(0x3DC0E8) = 0;
    return ret(v7);
}
DECOMP_PORT(0031A398, kDiffNoResult)

// FireworkSystemInit
static void decomp_0031A428(void) {
    const int32_t self = arg(0);
    i8(self) = 0;
    i32(self + 0x10) = 0;
    return ret(self);
}
DECOMP_PORT(0031A428, 0)

// FireworkSpewerRead
static void decomp_0031A438(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00303120, 0x31A460, frame.sp + 0x10);
    int32_t v21 = call_at(i32(i32(b) + 0x14), 0x31A478, b, 0x422448 /* "name" */);
    call(f_003A7C70, 0x31A488, self, v21, 0x10);
    i8(self + 0xF) = 0;
    int32_t v36 = call_at(i32(i32(b) + 0x14), 0x31A4A4, b, 0x4227A0 /* "texture" */);
    call(f_003A7C70, 0x31A4B4, frame.sp, v36, 0x10);
    i8(frame.sp + 0xF) = 0;
    call(f_002F01F8, 0x31A4C4, frame.sp + 0x10, b);
    int32_t v53 = call(f_00303308, 0x31A4D4, frame.sp + 0x10, self, frame.sp);
    i32(self + 0x10) = v53;
    return ret(v53);
}
DECOMP_PORT(0031A438, kDiffNoResult)

// FireworkSpewersDraw
static void decomp_0031A4F0(void) {
    Frame frame(0x40);
    int32_t v5 = firework_files::spewer_count();
    int32_t i = 0;
    if (v5 > 0) {
        v5 = 0x14;
        for (;;) {
            int32_t v13 = i * v5;
            ++i;
            call(f_00303160, 0x31A538, i32(v13 + firework_files::spewers() + 0x10));
            v5 = 0x14;
            if (i >= firework_files::spewer_count()) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0031A4F0, kDiffNoResult)

// FireworkSpewersUpdate
static void decomp_0031A560(void) {
    Frame frame(0x50);
    int32_t i = 0;
    Num r11 = call_f(f_002114D0, 0x31A584);
    int32_t v12 = firework_files::spewer_count();
    if (v12 > 0) {
        v12 = 0x14;
        for (;;) {
            int32_t v21 = i32(i * v12 + firework_files::spewers() + 0x10);
            int32_t v22 = i32(v21);
            ++i;
            call_at(i32(v22 + 0x14), 0x31A5BC, v21, v22, r11);
            v12 = 0x14;
            if (i >= firework_files::spewer_count()) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(0031A560, kDiffNoResult)

// FireworkSpewersReset
static void decomp_0031A5E8(void) {
    Frame frame(0x40);
    int32_t v5 = firework_files::spewer_count();
    int32_t i = 0;
    if (v5 > 0) {
        v5 = 0x14;
        for (;;) {
            int32_t v15 = i32(i * v5 + firework_files::spewers() + 0x10);
            int32_t v16 = i32(v15);
            ++i;
            call_at(i32(v16 + 0xC), 0x31A638, v15, v16);
            v5 = 0x14;
            if (i >= firework_files::spewer_count()) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0031A5E8, kDiffNoResult)

// FireworkSpewerByName
static void decomp_0031A660(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v28;
    int32_t i = 0;
    if (firework_files::spewer_count() > 0) {
        for (;;) {
            v18 = i * 0x14;
            int32_t v21 = call(f_003A72D8, 0x31A6AC, self, firework_files::spewers() + v18);
            int32_t v25 = firework_files::spewer_count();
            if (v21 == 0) {
                v28 = i32(v18 + firework_files::spewers() + 0x10);
                return ret(v28);
            }
            ++i;
            if (i >= v25) break;
        }
    }
    v28 = 0;
    return ret(v28);
}
DECOMP_PORT(0031A660, 0)

// FireworkSpewersFree
static void decomp_0031A6F8(void) {
    Frame frame(0x40);
    int32_t v25 = result();
    int32_t v23;
    int32_t v5 = firework_files::spewers();
    if (v5 == 0) {
        firework_files::spewers() = 0;
    } else {
        int32_t v13 = i32(v5 - 0x10) * 0x14 + v5;
        if (v5 == v13) {
            v23 = firework_files::spewers();
        } else {
            int32_t v15 = v13 - 0x14;
            for (;;) {
                call(f_00316D40, 0x31A744, v15, 0);
                int32_t v22 = firework_files::spewers() != v15;
                v15 -= 0x14;
                if (v22 == 0) {
                    v23 = firework_files::spewers();
                    break;
                }
            }
        }
        v25 = call(f_0012DC38, 0x31A764, v23 - 0x10);
        firework_files::spewers() = 0;
    }
    firework_files::spewer_count() = 0;
    return ret(v25);
}
DECOMP_PORT(0031A6F8, kDiffNoResult)

// FireworkSpewersInit
static void decomp_0031A790(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E7D0, 0x31A7AC, 0x60, 0x422760 /* "fwSpewer tab" */);
    i32(v7) = 4;
    i8(v7 + 0x10) = 0;
    i32(v7 + 0x20) = 0;
    i32(v7 + 0x5C) = 0;
    i8(v7 + 0x24) = 0;
    i32(v7 + 0x34) = 0;
    i8(v7 + 0x38) = 0;
    i32(v7 + 0x48) = 0;
    i8(v7 + 0x4C) = 0;
    firework_files::spewers() = v7 + 0x10;
    firework_files::spewer_count() = 0;
    i32(0x3DC0DC) = 0;
    return ret(v7);
}
DECOMP_PORT(0031A790, kDiffNoResult)

// FireworkSpewerInit
static void decomp_0031A800(void) {
    const int32_t self = arg(0);
    i8(self) = 0;
    i32(self + 0x10) = 0;
    return ret(self);
}
DECOMP_PORT(0031A800, 0)

// FireworkLauncherEmit
static void decomp_0031A810(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v8 = i32(self + 4);
    return ret(call_at(i32(i32(v8) + 0x18), 0x31A840, v8, kKeep, kKeep, i16(0x406408), d, Num(1.0f)));
}
DECOMP_PORT(0031A810, 0)

// FireworkLauncherStep
static void decomp_0031A850(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = i32(i32(self + 4));
    Num r11 = call_f(f_002114D0, 0x31A870);
    return ret(call_at(i32(v8 + 0x14), 0x31A880, i32(self + 4), r11));
}
DECOMP_PORT(0031A850, 0)

// FireworkLauncherClear
static void decomp_0031A898(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0xC), 0x31A8B4, v4));
}
DECOMP_PORT(0031A898, 0)

// FireworkLauncherInit
static void decomp_0031A8C0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self) = 0x423038;
    call(f_00303120, 0x31A8F4, frame.sp);
    int32_t v20 = i32(b + 4);
    int32_t v22 = i32(b + 8);
    f32(frame.sp + 4) = f32(b + 0xC);
    i32(frame.sp) = v20;
    i32(frame.sp + 0xC) = v22;
    i32(frame.sp + 0x10) = 8;
    f32(frame.sp + 8) = 1.0f;
    int32_t v30 = i32(b + 0x18);
    u64(frame.sp + 0x18) = u64(b + 0x10);
    i32(frame.sp + 0x20) = v30;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x88) = 1.0f;
    Num r31 = f32(b + 0x2C);
    f32(frame.sp + 0x84) = 1.0f;
    Num r32 = f32(b + 0x1C);
    Num r33 = f32(b + 0x20);
    Num r34 = f32(b + 0x24);
    Num r35 = f32(b + 0x28);
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x38) = r32;
    f32(frame.sp + 0x3C) = r33;
    f32(frame.sp + 0x4C) = r34;
    f32(frame.sp + 0x50) = r35;
    f32(frame.sp + 0x54) = r31;
    f32(frame.sp + 0x74) = 1.0f;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x40) = 0;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x48) = 0;
    i32(frame.sp + 0x58) = 0;
    f32(frame.sp + 0x5C) = 1.0f;
    i32(self + 4) = call(f_00303308, 0x31A9B8, frame.sp, 0x422750 /* "fw blur sys" */, c);
    return ret(self);
}
DECOMP_PORT(0031A8C0, 0)

// FireworkFlashEmit
static void decomp_0031A9D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x10);
    int32_t v11 = v7 * 0x10;
    if (v7 < i32(self + 4)) {
        int32_t v13 = i32(self + 0xC) + v11;
        int32_t v16 = i32(b + 8);
        u64(v13) = u64(b);
        i32(v13 + 8) = v16;
        Num r19 = call_f(f_002114D0, 0x31AA24);
        int32_t v20 = i32(self + 0x10);
        f32(v13 + 0xC) = r19;
        v11 = v20 + 1;
        i32(self + 0x10) = v11;
    }
    return ret(v11);
}
DECOMP_PORT(0031A9D8, 0)

// FireworkFlashDraw
static void decomp_0031AA48(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t i = 0;
    int32_t j = 0;
    Num r15 = call_f(f_002114D0, 0x31AA78);
    int32_t v16 = i32(self + 0xC);
    int32_t v18 = i32(self + 0x10);
    int32_t v19 = v16;
    if (v18 > 0) {
        for (;;) {
            if (call(f_003091D0, 0x31AAA4, i32(self + 8), v16, Num(r15 - f32(v16 + 0xC))) == 0) {
                v29 = i32(self + 0x10);
            } else {
                uint64_t v28 = u64(v16 + 8);
                u64(v19) = u64(v16);
                u64(v19 + 8) = v28;
                ++j;
                v19 += 0x10;
                v29 = i32(self + 0x10);
            }
            ++i;
            v18 = i < v29;
            v16 += 0x10;
            if (v18 == 0) break;
        }
    }
    i32(self + 0x10) = j;
    return ret(v18);
}
DECOMP_PORT(0031AA48, 0)

// FireworkFlashClear
static void decomp_0031AB10(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x10) = 0;
    return;
}
DECOMP_PORT(0031AB10, 0)

// FireworkFlashInit
static void decomp_0031AB18(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v25;
    int32_t v27;
    int32_t v20;
    int32_t v23;
    i32(self) = 0x423058;
    i32(self + 4) = i32(b + 0x70);
    i32(self + 8) = call(f_00308E10, 0x31AB48, c, 0);
    v20 = call(f_0012E7D0, 0x31AB60, i32(self + 4) * 0x10, 0x422708 /* "fw origin tab" */);
    v23 = i32(self + 4);
    v25 = v23 - 1;
    if (v23 != 0) {
        v27 = ~v25 & 3;
        if (v27 != 0) {
            if (v27 < 3) v25 = (1 >= v27 ? v23 - 2 : v25) - 1;
            --v25;
            if (v25 == -1) {
                i32(self + 0xC) = v20;
                goto L31ABC8;
            }
        }
        for (;;) {
            v25 -= 4;
            if (v25 == -1) break;
        }
    }
    i32(self + 0xC) = v20;
L31ABC8:
    i32(self + 0x10) = 0;
    return ret(self);
}
DECOMP_PORT(0031AB18, 0)

// FireworkTrailsDrawFading
static void decomp_0031ABE0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t i = 0;
    int32_t v12 = firework_trails::ended_line_count(self);
    int32_t v13 = firework_trails::ended_lines(self);
    if (v12 > 0) {
        int32_t v14 = i32(v13);
        for (;;) {
            int32_t v15 = v13 + 4;
            Num r16 = f32(v13 + 0x1C);
            int32_t v18 = i32(v13 + 0x20);
            ++i;
            v13 += 0x24;
            call(f_00315BE8, 0x31AC38, self, v14, v15, v18, r16, x0);
            v12 = i < firework_trails::ended_line_count(self);
            if (v12 == 0) break;
            v14 = i32(v13);
        }
    }
    return ret(v12);
}
DECOMP_PORT(0031ABE0, kDiffNoResult)

// FireworkTrailsDrawLive
static void decomp_0031AC68(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t i = 0;
    int32_t v12 = firework_trails::spark_count(self);
    int32_t v13 = firework_trails::sparks(self);
    if (v12 > 0) {
        for (;;) {
            int32_t v20 = i32(i * 4 + firework_trails::lines(self));
            ++i;
            call(f_00315BE8, 0x31ACC4, self, v20, v13, i32(v13 + 0x1C), x0, x0);
            v12 = i < firework_trails::spark_count(self);
            v13 += 0x24;
            if (v12 == 0) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(0031AC68, kDiffNoResult)

// FireworkTrailCorners
static void decomp_0031ACF0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    Num r3 = f32(c);
    Num r13 = f32(self + 0x50);
    Num r14 = f32(c + 8);
    Num r17 = f32(c + 4);
    Num r18 = -r13;
    Num r21 = f32(b + 8);
    Num r23 = f32(b);
    Num r25 = f32(b + 4);
    i32(frame.sp + 0x18) = 0;
    f32(frame.sp + 0x38) = 1.0f;
    Num r37 = r23 + r3 * r18;
    f32(frame.sp + 0x20) = r23 + r3 * r13;
    Num r38 = r25 + r17 * r18;
    f32(frame.sp + 0x24) = r25 + r17 * r13;
    Num r39 = r21 + r14 * r18;
    f32(frame.sp + 0x28) = r21 + r14 * r13;
    f32(frame.sp) = r37;
    f32(frame.sp + 4) = r38;
    f32(frame.sp + 8) = r39;
    f32(frame.sp + 0x3C) = x0;
    f32(frame.sp + 0x1C) = x0;
    i32(frame.sp + 0x30) = d;
    i32(frame.sp + 0x10) = d;
    int32_t v47 = 0;
    if (call(f_00361708, 0x31ADB4, d, e, r37, r38, r39, Num(f32(frame.sp + 0x18)), x0) == 0) v47 = call(f_00361708, 0x31ADDC, i32(frame.sp + 0x30), e, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C))) == 0;
    return ret(v47);
}
DECOMP_PORT(0031ACF0, 0)

// FireworkTrailsAddPoints
static void decomp_0031ADF8(void) {
    int32_t v30 = result();
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r12;
    int32_t v13;
    Num r20;
    int32_t v1 = firework_trails::spark_count(self);
    int32_t v2 = 0;
    int32_t v3 = firework_trails::sparks(self);
    if (v1 > 0) {
        int32_t v4 = firework_trails::lines(self);
        for (;;) {
            int32_t v5 = v2 * 4;
            int32_t v7 = i32(v5 + v4);
            int32_t v8 = i32(v7 + 0x10);
            int32_t v9 = v7;
            if (v8 == 0) {
                r12 = firework_trails::line_step(self);
                ++v2;
                v13 = v3 + 0x24;
                r20 = f32(v9 + 0xC);
            } else {
                Num r10 = firework_trails::line_life(self);
                int32_t v11 = v8;
                r12 = firework_trails::line_step(self);
                ++v2;
                v13 = v3 + 0x24;
                for (;;) {
                    if (!(r10 <= x0 - f32(v11 + 0xC))) {
                        v9 = v11;
                    } else {
                        v7 = v11;
                        i32(v9 + 0x10) = firework_trails::free_point(self);
                        firework_trails::free_point(self) = v9;
                        v9 = v11;
                    }
                    int32_t v19 = i32(v9 + 0x10);
                    v11 = v19;
                    if (v19 == 0) {
                        r20 = f32(v9 + 0xC);
                        break;
                    }
                }
            }
            int32_t v23 = v5 + v4;
            if (r12 <= x0 - r20) {
                int32_t v24 = firework_trails::free_point(self);
                if (v24 == 0) {
                    v23 = v5 + v4;
                } else {
                    firework_trails::free_point(self) = i32(v24 + 0x10);
                    v23 = v5 + v4;
                    if (v24 != 0) {
                        int32_t v29 = i32(v3 + 8);
                        u64(v24) = u64(v3);
                        i32(v24 + 8) = v29;
                        i32(v24 + 0x10) = 0;
                        i32(v9 + 0x10) = v24;
                        f32(v24 + 0xC) = x0;
                        v1 = firework_trails::spark_count(self);
                        v4 = firework_trails::lines(self);
                        v23 = v5 + v4;
                    }
                }
            }
            i32(v23) = v7;
            v30 = v2 < v1;
            v3 = v13;
            if (v30 == 0) break;
        }
    }
    return ret(v30);
}
DECOMP_PORT(0031ADF8, kDiffNoResult)

// FireworkTrailsCutOld
static void decomp_0031AF10(void) {
    const int32_t self = arg(0);
    int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v1 = i32(b + 0x10);
    int32_t v2 = b;
    if (v1 != 0) {
        Num r4 = firework_trails::line_life(self);
        int32_t v5 = v1;
        for (;;) {
            if (!(r4 <= x0 - f32(v5 + 0xC))) {
                v2 = v5;
            } else {
                b = v5;
                i32(v2 + 0x10) = firework_trails::free_point(self);
                firework_trails::free_point(self) = v2;
                v2 = v5;
            }
            int32_t v11 = i32(v2 + 0x10);
            v5 = v11;
            if (v11 == 0) break;
        }
    }
    if (d != 0 && firework_trails::line_step(self) <= x0 - f32(v2 + 0xC)) {
        int32_t v17 = firework_trails::free_point(self);
        if (v17 != 0) {
            firework_trails::free_point(self) = i32(v17 + 0x10);
            if (v17 != 0) {
                int32_t v23 = i32(c + 8);
                u64(v17) = u64(c);
                i32(v17 + 8) = v23;
                i32(v17 + 0x10) = 0;
                i32(v2 + 0x10) = v17;
                f32(v17 + 0xC) = x0;
            }
        }
    }
    return ret(b);
}
DECOMP_PORT(0031AF10, 0)

// FireworkTrailsKeepEnd
static void decomp_0031AFD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v2 = firework_trails::ended_line_count(self);
    int32_t v6 = 0x24;
    if (v2 < firework_trails::max_count(self)) {
        int32_t v14 = firework_trails::ended_lines(self) + v2 * v6;
        i32(v14) = b;
        int32_t v17 = i32(c + 8);
        u64(v14 + 4) = u64(c);
        i32(v14 + 0xC) = v17;
        int32_t v19 = i32(c + 0x14);
        u64(v14 + 0x10) = u64(c + 0xC);
        i32(v14 + 0x18) = v19;
        f32(v14 + 0x1C) = x0;
        i32(v14 + 0x20) = i32(c + 0x1C);
        int32_t v22 = firework_trails::ended_line_count(self);
        firework_trails::ended_line_count(self) = v22 + 1;
        return ret(v22 + 1);
    }
    int32_t v8 = b;
    if (b != 0) {
        for (;;) {
            v6 = firework_trails::free_point(self);
            int32_t v9 = i32(v8 + 0x10);
            i32(v8 + 0x10) = v6;
            firework_trails::free_point(self) = v8;
            v8 = v9;
            if (v8 == 0) break;
        }
    }
    return ret(v6);
}
DECOMP_PORT(0031AFD0, kDiffNoResult)

// FireworkTrailsFreeChain
static void decomp_0031B078(void) {
    int32_t v2 = result();
    const int32_t self = arg(0);
    int32_t b = arg(1);
    if (b != 0) {
        for (;;) {
            v2 = firework_trails::free_point(self);
            int32_t v3 = i32(b + 0x10);
            i32(b + 0x10) = v2;
            firework_trails::free_point(self) = b;
            b = v3;
            if (b == 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(0031B078, 0)

// FireworkTrailsFreePoint
static void decomp_0031B0A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = firework_trails::free_point(self);
    i32(b + 0x10) = v1;
    firework_trails::free_point(self) = b;
    return ret(v1);
}
DECOMP_PORT(0031B0A8, 0)

// FireworkTrailsNewPoint
static void decomp_0031B0B8(void) {
    const int32_t self = arg(0);
    int32_t v1 = firework_trails::free_point(self);
    int32_t v2 = 0;
    if (v1 != 0) {
        v2 = v1;
        firework_trails::free_point(self) = i32(v2 + 0x10);
    }
    return ret(v2);
}
DECOMP_PORT(0031B0B8, 0)

// FireworkTrailsEmit
static void decomp_0031B0D8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v26;
    int32_t v21 = firework_trails::per_spew(self);
    int32_t i = 0;
    if (v21 > 0) {
        for (;;) {
            v21 = call(f_0031B0B8, 0x31B128, self);
            v26 = v21;
            if (v26 == 0) break;
            int32_t v28 = firework_trails::spark_count(self);
            ++i;
            if (call(f_00314D00, 0x31B14C, self, b, c, d, e) == 0) {
                v21 = call(f_0031B0A8, 0x31B160, self, v26);
                break;
            }
            int32_t v42 = i32(b + 8);
            u64(v26) = u64(b);
            i32(v26 + 8) = v42;
            Num r45 = call_f(f_002114D0, 0x31B184);
            v21 = firework_trails::lines(self);
            int32_t v47 = firework_trails::per_spew(self);
            i32(v26 + 0x10) = 0;
            i32(v28 * 4 + v21) = v26;
            f32(v26 + 0xC) = r45;
            if (i >= v47) break;
        }
    }
    return ret(v21);
}
DECOMP_PORT(0031B0D8, 0)

// FireworkTrailsClear
static void decomp_0031B1D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v11;
    int32_t v12;
    int32_t v14;
    int32_t v15;
    int32_t v19;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v39;
    int32_t v41;
    int32_t v43;
    int32_t v45;
    int32_t v50;
    int32_t v55;
    call(f_00316508, 0x31B1EC);
    v9 = firework_trails::line_max_count(self);
    if (v9 <= 0) {
        v55 = firework_trails::points(self);
    } else {
        v11 = 1;
        v12 = v9;
        v14 = (0 - v12) & 3;
        v15 = 0;
        if (v14 == 0) {
L31B288:
            for (;;) {
                v34 = v15 + 0x14;
                v35 = v11 + 1;
                v36 = v15 + firework_trails::points(self);
                v37 = v15 + 0x28;
                v39 = v11 + 2;
                v41 = v15 + 0x3C;
                i32(v36 + 0x10) = v11 >= v9 ? 0 : v36 + 0x14;
                v43 = v11 + 3;
                v15 += 0x50;
                v11 += 4;
                v12 -= 4;
                v45 = v34 + firework_trails::points(self);
                i32(v45 + 0x10) = v35 >= v9 ? 0 : v45 + 0x14;
                v50 = v37 + firework_trails::points(self);
                i32(v50 + 0x10) = v39 >= v9 ? 0 : v50 + 0x14;
                v29 = v43 < v9;
                v30 = v41 + firework_trails::points(self);
                v31 = v30 + 0x14;
                break;
            }
        } else {
            if (v14 < 3) {
                v19 = v11 < v12;
                if (v14 < 2) {
                    v20 = firework_trails::points(self);
                    v11 = 2;
                    v15 = 0x14;
                    --v12;
                    i32(v20 + 0x10) = v19 == 0 ? 0 : v20 + 0x14;
                }
                v24 = v11 < v9;
                ++v11;
                --v12;
                v25 = v15 + firework_trails::points(self);
                v15 += 0x14;
                i32(v25 + 0x10) = v24 == 0 ? 0 : v25 + 0x14;
            }
            v29 = v11 < v9;
            ++v11;
            --v12;
            v30 = v15 + firework_trails::points(self);
            v31 = v30 + 0x14;
            v15 += 0x14;
        }
        i32(v30 + 0x10) = v29 == 0 ? 0 : v31;
        if (v12 != 0) goto L31B288;
        v55 = firework_trails::points(self);
    }
    firework_trails::spark_count(self) = 0;
    firework_trails::free_point(self) = v55;
    firework_trails::ended_line_count(self) = 0;
    return ret(v55);
}
DECOMP_PORT(0031B1D8, 0)

// FireworkSpinnersEmit
static void decomp_0031B330(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v20 = i32(self + 8);
    int32_t i = 0;
    if (v20 > 0) {
        for (;;) {
            int32_t v22 = i32(self + 0x38);
            v20 = call(f_00314D00, 0x31B394, self, b, c, d, e);
            ++i;
            if (v20 == 0) break;
            v20 = i32(self + 0x44);
            int32_t v33 = i < i32(self + 8);
            i32(v22 * 4 + v20) = 0;
            if (v33 == 0) break;
        }
    }
    return ret(v20);
}
DECOMP_PORT(0031B330, 0)

// FireworkGlitterEmit
static void decomp_0031B3E0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v19 = i32(self + 8);
    int32_t i = 0;
    if (v19 > 0) {
        int32_t v21 = self;
        for (;;) {
            v19 = call(f_00314D00, 0x31B43C, v21, b, c, d, e);
            ++i;
            if (v19 == 0) break;
            v19 = i < i32(self + 8);
            v21 = self;
            if (v19 == 0) break;
        }
    }
    return ret(v19);
}
DECOMP_PORT(0031B3E0, 0)

// FireworkGlitterInit
static void decomp_0031B478(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4230F8;
    uint64_t v11 = u64(b + 0xC);
    uint64_t v12 = u64(b + 0x14);
    uint64_t v13 = u64(b + 0x1C);
    u64(self + 4) = u64(b + 4);
    u64(self + 0xC) = v11;
    u64(self + 0x14) = v12;
    u64(self + 0x1C) = v13;
    int32_t v15 = i32(b + 0x2C);
    u64(self + 0x24) = u64(b + 0x24);
    i32(self + 0x2C) = v15;
    f32(self + 0x1C) = f32(self + 0x1C) * 9.81f;
    f32(self + 0x28) = f32(self + 0x28) / f32(self + 0xC);
    i32(self + 0x30) = call(f_00355290, 0x31B524, 0x422520, 0);
    int32_t v36 = call(f_0012E7D0, 0x31B544, i32(self + 4) * 0x24, 0x422460 /* "fw part tab" */);
    int32_t v40 = i32(self + 4);
    int32_t v41 = v40 - 1;
    if (v40 != 0) {
        for (;;) {
            --v41;
            if (v41 == -1) break;
        }
    }
    i32(self + 0x34) = v36;
    i32(self) = 0x4230D8;
    i32(self + 0x38) = 0;
    return ret(self);
}
DECOMP_PORT(0031B478, 0)

// FireworkNodeFire
static void decomp_0031B5A8(void) {
    Frame frame(0x10);
    int32_t v13 = result();
    const int32_t b = arg(1);
    int32_t v4 = i32(b + 0x20);
    if (v4 != 0) {
        int32_t v6 = i32(v4);
        int32_t v8 = i32(v6);
        int32_t v9 = i32(b + 0x1C);
        if (i32(v4 + 8) == 0) v9 = i32(v4 + 4);
        v13 = call_at(i32(v8 + 0x18), 0x31B5E0, v6, b, b + 0xC, v9, i32(v4 + 0xC));
    }
    return ret(v13);
}
DECOMP_PORT(0031B5A8, kDiffNoResult)

// FireworkSparksStepOne
static void decomp_0031B5F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v12;
    Num r4 = x0 - f32(c + 0x18);
    if (!(r4 < 0.0f) && !(f32(self + 0xC) <= r4)) {
        Num r11 = f32(self + 0x20);
        v12 = 1;
        Num r13 = f32(self + 0x1C);
        int32_t v15 = i32(c + 0x14);
        u64(frame.sp) = u64(c + 0xC);
        i32(frame.sp + 8) = v15;
        Num r22 = 1.0f - r11 * x1;
        Num r26 = f32(c + 4);
        Num r27 = f32(frame.sp + 8) * r22;
        Num r28 = f32(c + 8);
        Num r29 = (f32(frame.sp + 4) - r13 * x1) * r22;
        Num r30 = f32(c);
        Num r31 = f32(frame.sp) * r22;
        f32(frame.sp + 8) = r27;
        f32(frame.sp + 4) = r29;
        f32(frame.sp) = r31;
        f32(frame.sp + 0x18) = r28 + r27 * x1;
        f32(frame.sp + 0x14) = r26 + r29 * x1;
        f32(frame.sp + 0x10) = r30 + r31 * x1;
        int32_t v39 = i32(frame.sp + 0x18);
        u64(b) = u64(frame.sp + 0x10);
        i32(b + 8) = v39;
        int32_t v42 = i32(frame.sp + 8);
        u64(b + 0xC) = u64(frame.sp);
        i32(b + 0x14) = v42;
        Num r44 = f32(c + 0x18);
        int32_t v45 = i32(c + 0x1C);
        i32(b + 0x20) = i32(c + 0x20);
        f32(b + 0x18) = r44;
        i32(b + 0x1C) = v45;
    } else {
        v12 = 0;
    }
    return ret(v12);
}
DECOMP_PORT(0031B5F0, 0)

// FireworkSparksEmit
static void decomp_0031B708(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v19 = i32(self + 8);
    int32_t i = 0;
    if (v19 > 0) {
        int32_t v21 = self;
        for (;;) {
            v19 = call(f_00314D00, 0x31B764, v21, b, c, d, e);
            ++i;
            if (v19 == 0) break;
            v19 = i < i32(self + 8);
            v21 = self;
            if (v19 == 0) break;
        }
    }
    return ret(v19);
}
DECOMP_PORT(0031B708, 0)

// FireworkSparksStep
static void decomp_0031B7A0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v25;
    Num r14 = call_f(f_002114D0, 0x31B7CC);
    Num r18 = call_f(f_002114B0, 0x31B7D4);
    if (!(abs(r18) <= 1.1920929e-07f)) {
        int32_t v28 = i32(self + 0x34);
        int32_t i = 0;
        v25 = i32(self + 0x38);
        int32_t j = 0;
        int32_t v31 = v28;
        if (v25 > 0) {
            for (;;) {
                if (call(f_0031B5F0, 0x31B830, self, v31, v28, r14, r18) == 0) {
                    call(f_0031B5A8, 0x31B84C, kKeep, v28);
                } else {
                    v31 += 0x24;
                    ++j;
                }
                ++i;
                v25 = i < i32(self + 0x38);
                v28 += 0x24;
                if (v25 == 0) break;
            }
        }
        i32(self + 0x38) = j;
    } else {
        v25 = 1;
    }
    return ret(v25);
}
DECOMP_PORT(0031B7A0, 0)

// FireworkSparksClear
static void decomp_0031B890(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x38) = 0;
    return;
}
DECOMP_PORT(0031B890, 0)

// FireworkSparksInit
static void decomp_0031B898(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v36;
    int32_t v39;
    int32_t v41;
    int32_t v43;
    uint64_t v12;
    uint64_t v13;
    uint64_t v14;
    int32_t v16;
    i32(self) = 0x4230F8;
    v12 = u64(b + 0xC);
    v13 = u64(b + 0x14);
    v14 = u64(b + 0x1C);
    u64(self + 4) = u64(b + 4);
    u64(self + 0xC) = v12;
    u64(self + 0x14) = v13;
    u64(self + 0x1C) = v14;
    v16 = i32(b + 0x2C);
    u64(self + 0x24) = u64(b + 0x24);
    i32(self + 0x2C) = v16;
    f32(self + 0x1C) = f32(self + 0x1C) * 9.81f;
    f32(self + 0x28) = f32(self + 0x28) / f32(self + 0xC);
    i32(self + 0x30) = call(f_00355290, 0x31B940, c, 0);
    v36 = call(f_0012E7D0, 0x31B960, i32(self + 4) * 0x24, 0x422460 /* "fw part tab" */);
    v39 = i32(self + 4);
    v41 = v39 - 1;
    if (v39 != 0) {
        v43 = ~v41 & 3;
        if (v43 != 0) {
            if (v43 < 3) v41 = (1 >= v43 ? v39 - 2 : v41) - 1;
            --v41;
            if (v41 == -1) {
                i32(self + 0x34) = v36;
                goto L31B9C8;
            }
        }
        for (;;) {
            v41 -= 4;
            if (v41 == -1) break;
        }
    }
    i32(self + 0x34) = v36;
L31B9C8:
    i32(self + 0x38) = 0;
    return ret(self);
}
DECOMP_PORT(0031B898, 0)

// FireworkNodePoolEnd
static void decomp_0031B9E0(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3E0000;
    int32_t v6 = firework_files::node_pool();
    firework_files::nodes_in_use() = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x31BA10, v6, 3);
    firework_files::node_pool() = 0;
    return ret(v2);
}
DECOMP_PORT(0031B9E0, 0)

// FireworkNodeDelete
static void decomp_0031BA28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x31BA44, firework_files::node_pool(), self);
    int32_t v13 = firework_files::nodes_in_use() - 1;
    firework_files::nodes_in_use() = v13;
    if (v13 == 0) {
        int32_t v14 = firework_files::node_pool();
        if (v14 == 0) {
            firework_files::node_pool() = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x31BA74, v14, 3);
            firework_files::node_pool() = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0031BA28, 0)

// FireworkNodeNew2
static void decomp_0031BA88(void) {
    Frame frame(0x40);
    if (firework_files::nodes_in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x31BAC0, 0x24, 0x422428 /* "list_node_t::pool" */);
        firework_files::node_pool() = call(f_0012FCF0, 0x31BAD4, v13, 0x422428 /* "list_node_t::pool" */, 0x20, 0x10);
    }
    int32_t v24 = call(f_0012FBE0, 0x31BAE8, firework_files::node_pool());
    int32_t v28 = firework_files::nodes_in_use();
    if (v24 != 0) firework_files::nodes_in_use() = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0031BA88, 0)

// FireworksUpdate
static void decomp_0031BB18(void) {
    Frame frame(0x10);
    int32_t v11;
    if (!(abs(call_f(f_002114B0, 0x31BB28)) <= 1.1920929e-07f)) {
        call(f_0031A560, 0x31BB5C);
        call(f_0031A178, 0x31BB64);
        call(f_003193F0, 0x31BB6C);
        call(f_0031BCC0, 0x31BB74);
        v11 = i32(0x3DC11C) + 1;
        i32(0x3DC11C) = v11;
    } else {
        v11 = 1;
    }
    return ret(v11);
}
DECOMP_PORT(0031BB18, kDiffNoResult)

// FireworksNothing3
static void decomp_0031BB90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0031BB90, kDiffNoResult)

// FireworksEnd
static void decomp_0031BB98(void) {
    Frame frame(0x20);
    call(f_0031BCC8, 0x31BBAC);
    call(f_003194E0, 0x31BBB4);
    call(f_003198A0, 0x31BBBC);
    call(f_00319D68, 0x31BBC4);
    call(f_0031A300, 0x31BBCC);
    int32_t v20 = call(f_0031A6F8, 0x31BBD4);
    int32_t v23 = firework_files::of_track();
    if (v23 != 0) {
        v20 = call(f_00134D60, 0x31BBE8, v23);
        firework_files::of_track() = 0;
    }
    int32_t v27 = firework_files::shared();
    if (v27 != 0) {
        v20 = call(f_00134D60, 0x31BC04, v27);
        firework_files::shared() = 0;
    }
    return ret(v20);
}
DECOMP_PORT(0031BB98, kDiffNoResult)

// FireworksBegin
static void decomp_0031BC18(void) {
    Frame frame(0x10);
    call(f_0031BCD8, 0x31BC28);
    call(f_0031BCD0, 0x31BC30);
    i32(0x3DC11C) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(0031BC18, kDiffNoResult)

// FireworkFlashStep
static void decomp_0031BC48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0031BC48, 0)

// FireworkShapeDraw
static void decomp_0031BC50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0031BC50, 0)

// FireworkShapeStep
static void decomp_0031BC58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0031BC58, 0)

// FireworkShapeClear
static void decomp_0031BC60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0031BC60, 0)

// FireworkGlitterDraw
static void decomp_0031BC68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0031BC68, 0)

// FireworkPartDestroy
static void decomp_0031BC70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423118;
    if ((b & 1) == 0) return ret(0x423118);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0031BC70, 0)

// FireworksPrint
static void decomp_0031BC98(void) {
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
DECOMP_PORT(0031BC98, 0)

// FireworksUpdateNothing
static void decomp_0031BCC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0031BCC0, kDiffNoResult)

// FireworksEndNothing
static void decomp_0031BCC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0031BCC8, kDiffNoResult)

// FireworksBeginNothing
static void decomp_0031BCD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0031BCD0, kDiffNoResult)

// FireworksReadSources
static void decomp_0031BCD8(void) {
    Frame frame(0x50);
    int32_t v2 = 0x3E0000;
    int32_t v4 = firework_files::of_track();
    if (v4 != 0) {
        int32_t v9 = 0;
        for (;;) {
            v2 = call_at(i32(i32(v4) + 0xC), 0x31BD64, v4, v9);
            if (v2 == 0) break;
            int32_t v23 = call_at(i32(i32(v4) + 0xC), 0x31BD18, v4, v9);
            int32_t v31 = call_at(i32(i32(v23) + 8), 0x31BD2C, v23);
            if (call(f_003A72D8, 0x31BD38, v31, 0x422458 /* "source" */) != 0) {
                ++v9;
            } else {
                v2 = call(f_00318980, 0x31BD48, v23);
                ++v9;
                if (v2 == 0) break;
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(0031BCD8, kDiffNoResult)

// GlassSpewNearCamera
static void decomp_0031BD88(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v75;
    Num r76;
    int32_t i = 1;
    int32_t v20 = call(f_00211230, 0x31BDCC, 0);
    int32_t v24 = call(f_002E8768, 0x31BDD4, v20);
    Num r31 = f32(self + 4);
    Num r33 = f32(v24 + 0x24) - f32(self + 0x24);
    Num r34 = f32(self + 8);
    Num r35 = f32(self);
    f32(frame.sp) = r33;
    Num r44 = f32(self + 0x18);
    Num r45 = f32(v24 + 0x28) - f32(self + 0x28);
    Num r46 = f32(self + 0xC);
    f32(frame.sp + 4) = r45;
    Num r49 = f32(v24 + 0x2C) - f32(self + 0x2C);
    f32(frame.sp + 8) = r49;
    Num r71 = max(0.0f, abs(r33 * r35 + r45 * r31 + r49 * r34) - x0) + abs(r33 * r46 + r45 * f32(self + 0x10) + r49 * f32(self + 0x14)) + max(0.0f, abs(r33 * r44 + r45 * f32(self + 0x1C) + r49 * f32(self + 0x20)) - x1);
    for (;;) {
        v75 = i < call(f_00211378, 0x31BF64);
        r76 = r71;
        if (v75 == 0) return ret_f(r76, v75);
        int32_t v89 = call(f_00211230, 0x31BEA0, i);
        int32_t v93 = call(f_002E8768, 0x31BEA8, v89);
        Num r98 = f32(self + 4);
        Num r100 = f32(v93 + 0x24) - f32(self + 0x24);
        Num r101 = f32(self + 8);
        Num r102 = f32(self);
        Num r103 = f32(self + 0x18);
        f32(frame.sp) = r100;
        Num r106 = f32(self + 0xC);
        Num r107 = f32(v93 + 0x28) - f32(self + 0x28);
        f32(frame.sp + 4) = r107;
        Num r110 = f32(v93 + 0x2C) - f32(self + 0x2C);
        f32(frame.sp + 8) = r110;
        Num r132 = max(0.0f, abs(r100 * r102 + r107 * r98 + r110 * r101) - x0) + abs(r100 * r106 + r107 * f32(self + 0x10) + r110 * f32(self + 0x14)) + max(0.0f, abs(r100 * r103 + r107 * f32(self + 0x1C) + r110 * f32(self + 0x20)) - x1);
        if (r132 < r71) r71 = r132;
        ++i;
    }
}
DECOMP_PORT(0031BD88, kDiffFloatRet | kDiffNoResult)

// GlassPlaceOnCar
static void decomp_0031BFA0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r130;
    Num r131;
    Num r133;
    Num r139;
    int32_t v12;
    Num r142;
    Num r143;
    Num r144;
    Num r19;
    Num r21;
    Num r22;
    Num r151;
    Num r152;
    Num r153;
    Num r26;
    Num r27;
    Num r28;
    Num r157;
    Num r158;
    Num r159;
    Num r32;
    Num r33;
    Num r34;
    uint64_t v72;
    uint64_t v73;
    uint64_t v75;
    uint64_t v76;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    int32_t v83;
    int32_t v84;
    int32_t v99;
    int32_t v102;
    Num r104;
    Num r105;
    Num r107;
    int32_t v109;
    Num r110;
    Num r115;
    Num r117;
    v12 = call(f_002E8768, 0x31BFC8, b);
    if (frame.sp != v12 + 0x34) {
        f32(frame.sp) = f32(v12 + 0x34) * f32(v12) + f32(v12 + 0x38) * f32(v12 + 4) + f32(v12 + 0x3C) * f32(v12 + 8);
        f32(frame.sp + 4) = f32(v12 + 0x34) * f32(v12 + 0xC) + f32(v12 + 0x38) * f32(v12 + 0x10) + f32(v12 + 0x3C) * f32(v12 + 0x14);
        f32(frame.sp + 8) = f32(v12 + 0x34) * f32(v12 + 0x18) + f32(v12 + 0x38) * f32(v12 + 0x1C) + f32(v12 + 0x3C) * f32(v12 + 0x20);
    } else {
        r19 = f32(frame.sp);
        r21 = f32(frame.sp + 4);
        r22 = f32(frame.sp + 8);
        r26 = f32(v12 + 0xC);
        r27 = f32(v12 + 0x14);
        r28 = f32(v12 + 0x10);
        r32 = f32(v12 + 0x18);
        r33 = f32(v12 + 0x1C);
        r34 = f32(v12 + 0x20);
        f32(frame.sp) = r19 * f32(v12) + r21 * f32(v12 + 4) + r22 * f32(v12 + 8);
        f32(frame.sp + 4) = r19 * r26 + r21 * r28 + r22 * r27;
        f32(frame.sp + 8) = r19 * r32 + r21 * r33 + r22 * r34;
    }
    v72 = u64(0x423178);
    v73 = u64(0x423180);
    u64(frame.sp + 0x10) = u64(0x423170);
    u64(frame.sp + 0x18) = v72;
    u64(frame.sp + 0x20) = v73;
    v75 = u64(0x423190);
    v76 = u64(0x423198);
    u64(frame.sp + 0x28) = u64(0x423188);
    u64(frame.sp + 0x30) = v75;
    u64(frame.sp + 0x38) = v76;
    v78 = i32(0x4231A8);
    u64(frame.sp + 0x40) = u64(0x4231A0);
    i32(frame.sp + 0x48) = v78;
    v79 = visual_car(b * 4 + 0x3D1C90);
    v80 = call(f_0021C658, 0x31C148, v79);
    v83 = frame.sp + 0x1C;
    v84 = frame.sp + 0x20;
    call(f_0034CBE8, 0x31C170, v80, v83, v84, frame.sp + 0x30, frame.sp + 0x34, frame.sp + 0x44, frame.sp + 0x48);
    v99 = 0;
    v102 = 0;
    r104 = 1000.0f;
    for (;;) {
        r105 = f32(v83);
        if (0.0f <= r105) {
            v84 += 0x14;
        } else {
            r107 = f32(v84);
            if (r107 <= 0.0f) {
                v84 += 0x14;
            } else {
                v109 = v102 + frame.sp;
                r110 = f32(frame.sp);
                r115 = f32(frame.sp + 4);
                r117 = f32(frame.sp + 8);
                if (abs(r110 * f32(v109 + 0x10) + r115 * f32(v109 + 0x14) + r117 * f32(v109 + 0x18)) <= 1.1920929e-07f) {
                    v84 += 0x14;
                } else {
                    r130 = 1.0f / (r110 * f32(v109 + 0x10) + r115 * f32(v109 + 0x14) + r117 * f32(v109 + 0x18));
                    r131 = r105 * r130;
                    r133 = r107 * r130;
                    if (0.0f < r131) {
                        if (v99 == 0) {
                            r104 = r131;
                        } else {
                            if (!(r131 < r104)) goto L31C260;
                            r104 = r131;
                        }
                        v99 = 1;
                    }
L31C260:
                    if (!(0.0f < r133)) {
                        v84 += 0x14;
                    } else {
                        if (v99 == 0) {
                            r104 = r133;
                        } else {
                            if (!(r133 < r104)) {
                                v84 += 0x14;
                                goto L31C294;
                            }
                            r104 = r133;
                        }
                        v99 = 1;
                        v84 += 0x14;
                    }
                }
            }
        }
L31C294:
        v83 += 0x14;
        v102 += 0x14;
        if ((uint32_t)v84 >= (uint32_t)(frame.sp + 0x5C)) {
            r139 = f32(frame.sp);
            if (v99 != 0) {
                r142 = r139 * r104;
                r143 = f32(frame.sp + 4) * r104;
                r144 = f32(frame.sp + 8) * r104;
                f32(frame.sp) = r142;
                f32(frame.sp + 4) = r143;
                f32(frame.sp + 8) = r144;
                if (self != frame.sp) {
                    f32(self) = r142 * f32(v12) + r143 * f32(v12 + 0xC) + r144 * f32(v12 + 0x18);
                    f32(self + 4) = r142 * f32(v12 + 4) + r143 * f32(v12 + 0x10) + r144 * f32(v12 + 0x1C);
                    f32(self + 8) = r142 * f32(v12 + 8) + r143 * f32(v12 + 0x14) + r144 * f32(v12 + 0x20);
                } else {
                    r151 = f32(v12 + 4);
                    r152 = f32(v12 + 0x1C);
                    r153 = f32(v12 + 0x10);
                    r157 = f32(v12 + 8);
                    r158 = f32(v12 + 0x14);
                    r159 = f32(v12 + 0x20);
                    f32(frame.sp) = r142 * f32(v12) + r143 * f32(v12 + 0xC) + r144 * f32(v12 + 0x18);
                    f32(frame.sp + 4) = r142 * r151 + r143 * r153 + r144 * r152;
                    f32(frame.sp + 8) = r142 * r157 + r143 * r158 + r144 * r159;
                }
                f32(self) = f32(self) + f32(v12 + 0x24);
                f32(self + 4) = f32(self + 4) + f32(v12 + 0x28);
                f32(self + 8) = f32(self + 8) + f32(v12 + 0x2C);
            }
            return ret(v99);
        }
    }
}
DECOMP_PORT(0031BFA0, 0)
