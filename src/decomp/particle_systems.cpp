// Particle systems: what one is told (trkefx.val), how it spews, moves and is drawn.
// trkefx.val holds one table per system; ramps give size, brightness, turn and colour over the life of a particle.
// Files: trkefx.val.
// Names it looks up (settings, widgets, parts): Max_particles, Max_life, Spew_rate, Num_per_spew, Type, Random_spread_(xz), Random_spread_(y),
// Velocity_scale_(xz), Velocity_scale_(y), Upwards_kick, Angular_spread, Shading, Gravity, Drag, Random_drift, Wind_scalar, Size_ramp,
// Size_constant, Alpha_ramp, Alpha_constant, Bright_ramp, Bright_constant, Angular_ramp, Angular_constant, Animation_ramp, #Frames,
// Random_initial_frame, Stretch_factor, Aspect_ramp, Aspect_constant, random, texture.
// Memory it takes, bytes: "std particle system" 160, "smoke system" 180, "animated particle system" 168, "blurred particle system" 372, "nonsquare
// particle system" 168, "color particle system" 160, "color blurred particle system" 372, "dust particle system" 164, "fading particle system" 156,
// "rotating particle system" 160, "generic smoke" 180, "generic fire" 168.
// State: 0x3D94E0, 0x3D94D4, 0x3D94D8, 0x3D94DC, 0x3D94D0, 0x3D9490, 0x3D9494.
// Called by: particles, effects, smoke, fireworks, texture_effects, debris, fire, track_effects.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/particles.h"

extern "C" {
void f_0012E870(void), f_001326F8(void), f_00134D60(void), f_00134DD0(void), f_00211460(void), f_002E8648(void), f_002F00B8(void);
void f_002F01F8(void), f_002F06C0(void), f_002F0CF8(void), f_002F0F18(void), f_002F0FD0(void), f_002F5F50(void), f_002F6180(void);
void f_002F63D0(void), f_002F6628(void), f_002F6970(void), f_002F6BB8(void), f_002F6DF0(void), f_002F7140(void), f_002F7380(void);
void f_002F75A0(void), f_002F77D8(void), f_002F7A98(void), f_00300008(void), f_00300180(void), f_00302E20(void), f_00302E98(void);
void f_00302F20(void), f_00302FC0(void), f_00303028(void), f_00303080(void), f_003030E8(void), f_00303110(void), f_003034F8(void);
void f_00303520(void), f_00331DF0(void), f_00331E48(void), f_0034DFE0(void), f_0034F4A8(void), f_0034F710(void), f_0034F760(void);
void f_0034F888(void), f_0034F8D0(void), f_0034FC68(void), f_0035DF10(void), f_00361708(void), f_00361BC8(void), f_003639D0(void);
void f_00363B68(void), f_00363B98(void), f_00363C18(void), f_00363D48(void), f_00363D78(void), f_00363DE8(void), f_00363F18(void);
void f_00363F48(void), f_00363FB0(void), f_003A3CC8(void), f_003A5FD0(void), f_003A72D8(void), f_003A7C70(void);
}

using namespace decomp_lang;

// GenericParticleRelease
static void decomp_002EFFD8(void) {
    const int32_t self = arg(0);
    int32_t v8;
    int32_t i = 0;
    if (particle_lists::generic_count() > 0) {
        for (;;) {
            v8 = i * 0x18;
            int32_t v11 = particle_lists::generic_count();
            if (i32(v8 + 0x4AE6D8) == self) {
                int32_t v16 = i32(v8 + 0x4AE6DC);
                i32(v8 + 0x4AE6DC) = v16 - 1;
                return ret(v16 - 1);
            }
            ++i;
            if (i >= v11) break;
        }
    }
    return tail(f_00331DF0, 0x420160 /* "trackefx: could not find system" */, i);
}
DECOMP_PORT(002EFFD8, kDiffNoResult)

// WeatherParticlesFreeJump
static void decomp_002F0040(void) {
    return tail(f_00303080);
}
DECOMP_PORT(002F0040, kDiffNoResult)

// GenericParticlesFreeJump
static void decomp_002F0048(void) {
    return tail(f_00302F20);
}
DECOMP_PORT(002F0048, kDiffNoResult)

// ParticlesUpdate
static void decomp_002F0050(void) {
    Frame frame(0x10);
    i32(0x3D94D0) = i32(0x3D94D0) + 1;
    call(f_00302E98, 0x2F006C);
    return tail(frame, f_00303028);
}
DECOMP_PORT(002F0050, kDiffNoResult)

// ParticlesDraw
static void decomp_002F0078(void) {
    Frame frame(0x10);
    call(f_002F0F18, 0x2F0088);
    return tail(frame, f_002F0CF8);
}
DECOMP_PORT(002F0078, kDiffNoResult)

// ParticlesReset
static void decomp_002F0098(void) {
    Frame frame(0x10);
    call(f_00302E20, 0x2F00A8);
    return tail(frame, f_00302FC0);
}
DECOMP_PORT(002F0098, kDiffNoResult)

// ParticleQueueRun
static void decomp_002F00B8(void) {
    Frame frame(0x60);
    int32_t v31;
    int32_t v38;
    int32_t i = 0;
    int32_t v7 = particle_lists::queued();
    int32_t v8 = 0;
    if (v7 > 0) {
        for (;;) {
            int32_t v14 = i * 4;
            int32_t v16 = i32(v14 + 0x4AE788);
            int32_t v20 = call_at(i32(i32(v16) + 0x30), 0x2F010C, v16);
            if (call(f_003030E8, 0x2F0114, v20) == 0) {
                if (v8 != 0) {
                    v8 = 0;
                    call(f_00363FB0, 0x2F015C, 0);
                }
                int32_t v43 = i32(v14 + 0x4AE788);
                call_at(i32(i32(v43) + 0x10), 0x2F0170, v43);
                v38 = particle_lists::queued();
            } else {
                if (v8 != 0) {
                    v31 = i32(v14 + 0x4AE788);
                } else {
                    v8 = 1;
                    call(f_00363FB0, 0x2F0130, 1);
                    v31 = i32(v14 + 0x4AE788);
                }
                call_at(i32(i32(v31) + 0x10), 0x2F0144, v31);
                v38 = particle_lists::queued();
            }
            ++i;
            v7 = i < v38;
            if (v7 == 0) {
                if (v8 == 0) break;
                v7 = call(f_00363FB0, 0x2F0194, 0);
                particle_lists::queued() = 0;
                return ret(v7);
            }
        }
    }
    particle_lists::queued() = 0;
    return ret(v7);
}
DECOMP_PORT(002F00B8, kDiffNoResult)

// FadingSpew
static void decomp_002F01B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    return tail(f_00300180, particle_lists::fading(), self, b, x0, x1, x2, x3, x4);
}
DECOMP_PORT(002F01B8, 0)

// RotatingSpew
static void decomp_002F01D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    return tail(f_00300008, i32(0x3D94DC), self, b, x0, x1, x1, x2, x3);
}
DECOMP_PORT(002F01D0, 0)

// ParticleSettingsRead
static void decomp_002F01F8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v342;
    Num r344;
    int32_t i = 0;
    call(f_003A5FD0, 0x2F0244, self, 0, 0x80);
    int32_t v30 = call_at(i32(i32(b) + 0x1C), 0x2F025C, b, 0x4201D0 /* "Max_particles" */);
    int32_t v33 = i32(b);
    i32(self) = v30;
    Num r41 = call_f_at(i32(v33 + 0x24), 0x2F0278, b, 0x4201E0 /* "Max_life" */);
    int32_t v42 = i32(b);
    f32(self + 4) = r41;
    Num r50 = call_f_at(i32(v42 + 0x24), 0x2F0294, b, 0x4201F0 /* "Spew_rate" */);
    int32_t v51 = i32(b);
    f32(self + 8) = r50;
    int32_t v57 = call_at(i32(v51 + 0x1C), 0x2F02B0, b, 0x420200 /* "Num_per_spew" */);
    int32_t v60 = i32(b);
    i32(self + 0xC) = v57;
    int32_t v66 = call_at(i32(v60 + 0x14), 0x2F02CC, b, 0x420210 /* "Type" */);
    for (;;) {
        if (call(f_003A72D8, 0x2F030C, v66, i32(i * 4 + 0x3D9498)) == 0) {
            i32(self + 0x10) = i;
            break;
        }
        ++i;
        if (i >= 0xC) break;
    }
    Num r97 = call_f_at(i32(i32(b) + 0x28), 0x2F0334, b, 0x420218 /* "Random_spread_(xz)" */, Num(0.0f));
    Num r107 = call_f_at(i32(i32(b) + 0x28), 0x2F0350, b, 0x420230 /* "Random_spread_(y)" */, Num(0.0f));
    f32(frame.sp + 8) = r97;
    f32(frame.sp) = r97;
    f32(frame.sp + 4) = r107;
    int32_t v111 = i32(frame.sp + 8);
    u64(self + 0x18) = u64(frame.sp);
    i32(self + 0x20) = v111;
    Num r118 = call_f_at(i32(i32(b) + 0x28), 0x2F038C, b, 0x420248 /* "Velocity_scale_(xz)" */, Num(0.0f));
    int32_t v119 = i32(b);
    Num r128 = call_f_at(i32(v119 + 0x28), 0x2F03A8, b, 0x420260 /* "Velocity_scale_(y)" */, v119, Num(0.0f));
    f32(frame.sp + 8) = r118;
    f32(frame.sp + 4) = r128;
    f32(frame.sp) = r118;
    int32_t v132 = i32(frame.sp + 8);
    u64(self + 0x24) = u64(frame.sp);
    i32(self + 0x2C) = v132;
    Num r139 = call_f_at(i32(i32(b) + 0x28), 0x2F03E4, b, 0x420278 /* "Upwards_kick" */, Num(0.0f));
    int32_t v140 = i32(b);
    f32(self + 0x30) = r139;
    Num r149 = call_f_at(i32(v140 + 0x28), 0x2F0404, b, 0x420288 /* "Angular_spread" */, v140, Num(0.0f));
    int32_t v150 = i32(b);
    f32(self + 0x34) = r149;
    Num r159 = call_f_at(i32(v150 + 0x28), 0x2F0424, b, 0x420298 /* "Shading" */, 0x420000 /* "Allocated:" */, Num(0.0f));
    int32_t v160 = i32(b);
    f32(self + 0x14) = r159;
    Num r169 = call_f_at(i32(v160 + 0x28), 0x2F0444, b, 0x4202A0 /* "Gravity" */, kKeep, 0x420000 /* "Allocated:" */, Num(0.0f));
    int32_t v170 = i32(b);
    f32(self + 0x38) = r169;
    Num r179 = call_f_at(i32(v170 + 0x28), 0x2F0464, b, 0x4202A8 /* "Drag" */, Num(0.0f));
    int32_t v180 = i32(b);
    f32(self + 0x3C) = r179;
    Num r189 = call_f_at(i32(v180 + 0x28), 0x2F0484, b, 0x4202B0 /* "Random_drift" */, 0x420000 /* "Allocated:" */, Num(0.0f));
    int32_t v190 = i32(b);
    f32(self + 0x40) = r189;
    Num r199 = call_f_at(i32(v190 + 0x28), 0x2F04A4, b, 0x4202C0 /* "Wind_scalar" */, kKeep, 0x420000 /* "Allocated:" */, Num(0.0f));
    int32_t v200 = i32(b);
    f32(self + 0x44) = r199;
    Num r209 = call_f_at(i32(v200 + 0x28), 0x2F04C4, b, 0x4202D0 /* "Size_ramp" */, Num(0.0f));
    int32_t v210 = i32(b);
    f32(self + 0x48) = r209;
    Num r219 = call_f_at(i32(v210 + 0x28), 0x2F04E4, b, 0x4202E0 /* "Size_constant" */, 0x420000 /* "Allocated:" */, Num(0.0f));
    int32_t v220 = i32(b);
    f32(self + 0x4C) = r219;
    Num r229 = call_f_at(i32(v220 + 0x28), 0x2F0504, b, 0x4202F0 /* "Alpha_ramp" */, kKeep, 0x420000 /* "Allocated:" */, Num(0.0f));
    int32_t v230 = i32(b);
    f32(self + 0x50) = r229;
    Num r239 = call_f_at(i32(v230 + 0x28), 0x2F0524, b, 0x420300 /* "Alpha_constant" */, Num(0.0f));
    int32_t v240 = i32(b);
    f32(self + 0x54) = r239;
    Num r249 = call_f_at(i32(v240 + 0x28), 0x2F0544, b, 0x420310 /* "Bright_ramp" */, 0x420000 /* "Allocated:" */, Num(0.0f));
    int32_t v250 = i32(b);
    f32(self + 0x58) = r249;
    Num r259 = call_f_at(i32(v250 + 0x28), 0x2F0564, b, 0x420320 /* "Bright_constant" */, kKeep, 0x420000 /* "Allocated:" */, Num(0.0f));
    int32_t v260 = i32(b);
    f32(self + 0x5C) = r259;
    Num r269 = call_f_at(i32(v260 + 0x28), 0x2F0584, b, 0x420330 /* "Angular_ramp" */, Num(0.0f));
    int32_t v270 = i32(b);
    f32(self + 0x60) = r269;
    f32(self + 0x64) = call_f_at(i32(v270 + 0x28), 0x2F05A4, b, 0x420340 /* "Angular_constant" */, 0x420000 /* "Allocated:" */, Num(0.0f));
    if (call(f_00303110, 0x2F05B0, i32(self + 0x10)) == 0) {
        f32(self + 0x68) = 0.0f;
        i32(self + 0x6C) = 0;
        i32(self + 0x70) = 0;
    } else {
        Num r293 = call_f_at(i32(i32(b) + 0x28), 0x2F05D0, b, 0x420358 /* "Animation_ramp" */, Num(0.0f));
        int32_t v294 = i32(b);
        f32(self + 0x68) = r293;
        int32_t v301 = call_at(i32(v294 + 0x20), 0x2F05F0, b, 0x420368 /* "#Frames" */, 1);
        int32_t v304 = i32(b);
        i32(self + 0x6C) = v301;
        i32(self + 0x70) = call_at(i32(v304 + 0x30), 0x2F0610, b, 0x420370 /* "Random_initial_frame" */, 0);
    }
    Num r324 = call_f_at(i32(i32(b) + 0x28), 0x2F0644, b, 0x420388 /* "Stretch_factor" */, kKeep, 0x420000 /* "Allocated:" */, Num(0.0f));
    int32_t v325 = i32(b);
    f32(self + 0x74) = r324;
    Num r334 = call_f_at(i32(v325 + 0x28), 0x2F0664, b, 0x420398 /* "Aspect_ramp" */, Num(0.0f));
    int32_t v335 = i32(b);
    f32(self + 0x78) = r334;
    call_at(i32(v335 + 0x28), 0x2F0684, b, 0x4203A8 /* "Aspect_constant" */, 0x420000 /* "Allocated:" */, Num(0.0f));
    v342 = result();
    r344 = result_f();
    f32(self + 0x7C) = r344;
    return ret(v342);
}
DECOMP_PORT(002F01F8, kDiffNoResult)

// ParticleSystemMake
static void decomp_002F06C0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v13 = i32(self + 0x10);
    int32_t v15 = 0;
    if ((uint32_t)v13 < (uint32_t)0xC) {
        if (v13 == 0) {
            int32_t v142 = call(f_0012E870, 0x2F0720, 0xA0, 0x4203B8 /* "std particle system" */);
            v15 = call(f_002F5F50, 0x2F0734, v142, self, kKeep, c);
            return ret(v15);
        }
        if (v13 == 1) {
            int32_t v129 = call(f_0012E870, 0x2F074C, 0xB4, 0x4203D0 /* "smoke system" */);
            v15 = call(f_002F6180, 0x2F0760, v129, self, kKeep, c);
            return ret(v15);
        }
        if (v13 == 3) {
            int32_t v116 = call(f_0012E870, 0x2F0778, 0xA8, 0x4203E0 /* "animated particle system" */);
            v15 = call(f_002F63D0, 0x2F078C, v116, self, kKeep, c);
            return ret(v15);
        }
        if (v13 == 5) {
            int32_t v103 = call(f_0012E870, 0x2F07A4, 0x174, 0x420400 /* "blurred particle system" */);
            v15 = call(f_002F6628, 0x2F07B8, v103, self, kKeep, c);
            return ret(v15);
        }
        if (v13 == 6) {
            int32_t v90 = call(f_0012E870, 0x2F07D0, 0xA8, 0x420418 /* "nonsquare particle system" */);
            v15 = call(f_002F6970, 0x2F07E4, v90, self, kKeep, c);
            return ret(v15);
        }
        if (v13 == 7) {
            int32_t v77 = call(f_0012E870, 0x2F07FC, 0xA0, 0x420438 /* "color particle system" */);
            v15 = call(f_002F6BB8, 0x2F0810, v77, self, kKeep, c);
            return ret(v15);
        }
        if (v13 == 8) {
            int32_t v64 = call(f_0012E870, 0x2F0828, 0x174, 0x420450 /* "color blurred particle system" */);
            v15 = call(f_002F6DF0, 0x2F083C, v64, self, kKeep, c);
            return ret(v15);
        }
        if (v13 == 9) {
            int32_t v51 = call(f_0012E870, 0x2F0854, 0xA4, 0x420470 /* "dust particle system" */);
            v15 = call(f_002F7140, 0x2F0868, v51, self, kKeep, c);
            return ret(v15);
        }
        if (v13 == 0xA) {
            int32_t v38 = call(f_0012E870, 0x2F0880, 0x9C, 0x420488 /* "fading particle system" */);
            v15 = call(f_002F7380, 0x2F0894, v38, self, kKeep, c);
            return ret(v15);
        }
        if (v13 == 0xB) {
            int32_t v25 = call(f_0012E870, 0x2F08AC, 0xA0, 0x4204A0 /* "rotating particle system" */);
            v15 = call(f_002F75A0, 0x2F08C0, v25, self, kKeep, c);
            return ret(v15);
        }
    }
    call(f_00331DF0, 0x2F08DC, 0x4204C0 /* "particle: invalid particle type %d (%d)" */, i32(self + 0x10), 0x1E2);
    return ret(v15);
}
DECOMP_PORT(002F06C0, 0)

// ParticleSettingsPrint
static void decomp_002F0900(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v168;
    call(f_00331E48, 0x2F094C, 0x420520 /* "TYPE: %s" */, i32(i32(self + 0x10) * 4 + 0x3D9498));
    uint64_t v26 = call_wide(f_003A3CC8, 0x2F095C, Num(f32(self + 4)));
    call(f_00331E48, 0x2F096C, 0x420530 /* "MAX_PARTILES: %d, MAX_LIFE: %0.2f" */, i32(self), v26);
    uint64_t v38 = call_wide(f_003A3CC8, 0x2F097C, Num(f32(self + 8)));
    call(f_00331E48, 0x2F098C, 0x420558 /* "SPEW_RATE: %0.2f, #/SPEW: %d" */, v38, i32(self + 0xC));
    uint64_t v50 = call_wide(f_003A3CC8, 0x2F099C, Num(f32(self + 0x18)));
    uint64_t v55 = call_wide(f_003A3CC8, 0x2F09A8, Num(f32(self + 0x1C)));
    uint64_t v60 = call_wide(f_003A3CC8, 0x2F09B4, Num(f32(self + 0x20)));
    uint64_t v65 = call_wide(f_003A3CC8, 0x2F09C0, Num(f32(self + 0x24)));
    uint64_t v70 = call_wide(f_003A3CC8, 0x2F09CC, Num(f32(self + 0x28)));
    uint64_t v75 = call_wide(f_003A3CC8, 0x2F09D8, Num(f32(self + 0x2C)));
    call(f_00331E48, 0x2F09F8, 0x420578 /* "V_SPREAD: (%0.2f,%0.2f,%0.2f), V_SCALE: (%0.2f,%0.2f,%0.2f)" */, v50, v55, v60, v65, v70, v75);
    uint64_t v91 = call_wide(f_003A3CC8, 0x2F0A08, Num(f32(self + 0x30)));
    uint64_t v96 = call_wide(f_003A3CC8, 0x2F0A14, Num(f32(self + 0x38)));
    uint64_t v101 = call_wide(f_003A3CC8, 0x2F0A20, Num(f32(self + 0x3C)));
    uint64_t v106 = call_wide(f_003A3CC8, 0x2F0A2C, Num(f32(self + 0x40)));
    call(f_00331E48, 0x2F0A44, 0x4205B8 /* "UPWARDS: %0.2f, GRAVITY: %0.2f, DRAG: %0.2f, DRIFT: %0.2f" */, v91, v96, v101, v106);
    uint64_t v120 = call_wide(f_003A3CC8, 0x2F0A54, Num(f32(self + 0x48)));
    uint64_t v125 = call_wide(f_003A3CC8, 0x2F0A60, Num(f32(self + 0x4C)));
    uint64_t v130 = call_wide(f_003A3CC8, 0x2F0A6C, Num(f32(self + 0x50)));
    uint64_t v135 = call_wide(f_003A3CC8, 0x2F0A78, Num(f32(self + 0x54)));
    uint64_t v140 = call_wide(f_003A3CC8, 0x2F0A84, Num(f32(self + 0x58)));
    uint64_t v145 = call_wide(f_003A3CC8, 0x2F0A90, Num(f32(self + 0x5C)));
    call(f_00331E48, 0x2F0AB0, 0x4205F8 /* "SIZE: %0.2fx+%0.2f, ALPHA: %0.2fx+%0.2f, BRIGHT: %0.2fx+%0.2" */, v120, v125, v130, v135, v140, v145);
    uint64_t v161 = call_wide(f_003A3CC8, 0x2F0AC0, Num(f32(self + 0x68)));
    if (i32(self + 0x70) == 0) {
        v168 = 0x420660;
    } else {
        v168 = 0x420658 /* "random" */;
    }
    call(f_00331E48, 0x2F0AEC, 0x420638 /* "#FRAMES: %d, ANIM: %0.2fx (%s)" */, i32(self + 0x6C), v161, v168);
    uint64_t v178 = call_wide(f_003A3CC8, 0x2F0AFC, Num(f32(self + 0x74)));
    uint64_t v183 = call_wide(f_003A3CC8, 0x2F0B08, Num(f32(self + 0x78)));
    uint64_t v188 = call_wide(f_003A3CC8, 0x2F0B14, Num(f32(self + 0x7C)));
    return tail(frame, f_00331E48, 0x420668 /* "STRETCH_FACTOR: %0.2f, ASPECT: %0.2fx+%0.2f" */, v178, v183, v188);
}
DECOMP_PORT(002F0900, 0)

// ParticlesMakeStandard
static void decomp_002F0B50(void) {
    Frame frame(0x100);
    call(f_003A5FD0, 0x2F0B94, frame.sp, 0, 0x80);
    i32(frame.sp) = 0x80;
    f32(frame.sp + 4) = 1.0f;
    f32(frame.sp + 0x40) = 0.05f;
    f32(frame.sp + 0x44) = 0.75f;
    i32(frame.sp + 0x10) = 2;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x38) = -0.1f;
    f32(frame.sp + 0x3C) = 1.5f;
    int32_t v39 = call(f_0012E870, 0x2F0C04, 0xB4, 0x420698 /* "generic smoke" */);
    call(f_002F77D8, 0x2F0C20, v39, frame.sp, kKeep, i32(0x3D9490));
    particle_lists::fading() = v39;
    i32(v39) = 0x4210E8;
    call(f_003A5FD0, 0x2F0C40, frame.sp, 0, 0x80);
    i32(frame.sp) = 0x80;
    f32(frame.sp + 0x3C) = 0.75f;
    f32(frame.sp + 0x40) = 0.05f;
    f32(frame.sp + 0x68) = 1.0f;
    f32(frame.sp + 4) = 1.0f;
    i32(frame.sp + 0x10) = 4;
    f32(frame.sp + 0x38) = -0.15f;
    f32(frame.sp + 0x44) = 0.25f;
    i32(frame.sp + 0x6C) = 0x40;
    i32(frame.sp + 0x70) = 1;
    int32_t v71 = call(f_0012E870, 0x2F0C9C, 0xA8, 0x4206A8 /* "generic fire" */);
    int32_t v80 = call(f_002F7A98, 0x2F0CB8, v71, frame.sp, kKeep, i32(0x3D9494));
    i32(0x3D94DC) = v71;
    i32(v71) = 0x421068;
    return ret(v80);
}
DECOMP_PORT(002F0B50, kDiffNoResult)

// ParticleQueueStandard
static void decomp_002F0CF8(void) {
    Frame frame(0x50);
    int32_t v6 = particle_lists::queued();
    int32_t v11 = particle_lists::fading();
    if (v6 >= 0x10) {
        call(f_002F00B8, 0x2F0D30, kKeep, v6);
        v6 = particle_lists::queued();
    }
    int32_t v18 = v6 + 1;
    int32_t v21 = i32(0x3D94DC);
    i32(v6 * 4 + 0x4AE788) = v11;
    particle_lists::queued() = v18;
    if (v18 >= 0x10) call(f_002F00B8, 0x2F0D68, kKeep, v18);
    int32_t v26 = particle_lists::queued();
    i32(v26 * 4 + 0x4AE788) = v21;
    particle_lists::queued() = v26 + 1;
    return tail(frame, f_002F00B8);
}
DECOMP_PORT(002F0CF8, kDiffNoResult)

// GenericParticleRead
static void decomp_002F0DA0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    int32_t v13;
    if (particle_lists::generic_count() < 8) {
        if (call(f_001326F8, 0x2F0DE8, 0x4206B8 /* "trkefx.val" */) != 0) {
            int32_t v27 = call(f_00134DD0, 0x2F0E0C, 0x4206B8 /* "trkefx.val" */);
            if (call_at(i32(i32(v27) + 0x10), 0x2F0E24, v27, self) != 0) {
                int32_t v55 = call_at(i32(i32(v27) + 8), 0x2F0E60, v27, self);
                int32_t v65 = call_at(i32(i32(v55) + 0x14), 0x2F0E7C, v55, 0x420728 /* "texture" */);
                call(f_003A5FD0, 0x2F0E90, frame.sp, 0, 0x80);
                call(f_002F01F8, 0x2F0E9C, frame.sp, v55);
                int32_t v89 = particle_lists::generic_count() * 0x18 + 0x4AE6C8;
                call(f_003A7C70, 0x2F0EC4, v89, self, 0x10);
                i8(v89 + 0xF) = 0;
                int32_t v97 = call(f_002F06C0, 0x2F0ED8, frame.sp, self, v65);
                int32_t v100 = particle_lists::generic_count();
                i32(v89 + 0x14) = 0;
                i32(v89 + 0x10) = v97;
                particle_lists::generic_count() = v100 + 1;
                call(f_00134D60, 0x2F0EF4, v27);
                v13 = v89;
            } else {
                call(f_00331E48, 0x2F0E40, 0x420700 /* "particle: %s does not contain '%s'" */, 0x4206B8 /* "trkefx.val" */, self);
                call(f_00134D60, 0x2F0E48, v27);
                v13 = 0;
            }
        } else {
            call(f_00331E48, 0x2F0DFC, 0x4206C8 /* "particle: could not load '%s'; track effects disabled" */, 0x4206B8 /* "trkefx.val" */);
            v13 = 0;
        }
    } else {
        v13 = 0;
    }
    return ret(v13);
}
DECOMP_PORT(002F0DA0, 0)

// GenericParticlesQueue
static void decomp_002F0F18(void) {
    Frame frame(0x70);
    int32_t i = 0;
    if (particle_lists::generic_count() > 0) {
        for (;;) {
            int32_t v20 = particle_lists::queued();
            int32_t v23 = i32(i * 0x18 + 0x4AE6D8);
            if (v20 >= 0x10) {
                call(f_002F00B8, 0x2F0F80, kKeep, v20);
                v20 = particle_lists::queued();
            }
            int32_t v29 = particle_lists::generic_count();
            ++i;
            i32(v20 * 4 + 0x4AE788) = v23;
            particle_lists::queued() = v20 + 1;
            if (i >= v29) break;
        }
    }
    return tail(frame, f_002F00B8);
}
DECOMP_PORT(002F0F18, kDiffNoResult)

// FadingDraw
static void decomp_002F0FD0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x18);
    if (v6 > 0) {
        int32_t v8 = call(f_0034FC68, 0x2F0FF4);
        int32_t v15 = i32(self + 0x18);
        int32_t v18 = u8(self + 0x1C);
        int32_t v21 = v18 & 0xFC;
        f32(frame.sp) = f32(v8 + 0x24) + f32(v8 + 0x18);
        f32(frame.sp + 4) = f32(v8 + 0x28) + f32(v8 + 0x1C);
        f32(frame.sp + 8) = f32(v8 + 0x2C) + f32(v8 + 0x20);
        call(f_0034F760, 0x2F1068);
        call(f_0034DFE0, 0x2F1070, 8);
        call(f_0034F8D0, 0x2F1078, -1);
        if (call(f_00363F48, 0x2F1080, 1) != 0) {
            call(f_00363DE8, 0x2F10A4, words_right(low_halves(v18 | (uint64_t)((int64_t)((0x40 >= v15 ? v15 : 0x40) & 0xFF) << 0x20), v21 | (uint64_t)((int64_t)v21 << 0x20)), 1), 0, Num(1.5f), Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)));
            call(f_00363F18, 0x2F10AC);
        }
        call(f_0034F888, 0x2F10B4);
        v6 = call(f_0034F710, 0x2F10BC);
    }
    return ret(v6);
}
DECOMP_PORT(002F0FD0, 0)

// SmokeStep
static void decomp_002F1540(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r134;
    int32_t v139;
    int32_t v14;
    int32_t v20;
    int32_t v23;
    int32_t v28;
    Num r38;
    Num r39;
    Num r42;
    Num r51;
    Num r54;
    Num r57;
    int32_t i;
    Num r65;
    Num r69;
    Num r72;
    int32_t v77;
    Num r78;
    Num r79;
    Num r80;
    Num r85;
    Num r92;
    Num r99;
    Num r110;
    Num r111;
    Num r112;
    Num r113;
    Num r114;
    Num r116;
    int32_t v123;
    int32_t v125;
    v14 = c;
    v20 = self;
    v23 = b;
    v28 = 0;
    if (0.0f < x1 && 0.0f < f32(d + 8)) v28 = 1;
    i32(frame.sp) = 0;
    r38 = f32(d + 0xC);
    r39 = f32(frame.sp);
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    r42 = 1.0f - x1 * r38;
    if (r39 < x1) {
        if (!(r39 < f32(d + 0x10))) {
            r57 = f32(d + 4);
            goto L2F163C;
        }
        call(f_00211460, 0x2F1608, frame.sp);
        r51 = x1 * f32(d + 0x10);
        r54 = f32(frame.sp) * r51;
        f32(frame.sp) = r54;
        r39 = r54;
        f32(frame.sp + 8) = f32(frame.sp + 8) * r51;
        f32(frame.sp + 4) = f32(frame.sp + 4) * r51;
    }
    r57 = f32(d + 4);
L2F163C:
    i = 0;
    f32(frame.sp) = r39 * r42;
    r65 = 0.0f;
    f32(frame.sp + 8) = f32(frame.sp + 8) * r42;
    f32(frame.sp + 4) = (f32(frame.sp + 4) - r57 * x1) * r42;
    if (v14 > 0) {
        for (;;) {
            r69 = x0 - f32(v23 + 0x18);
            r72 = r69 * f32(v23 + 0x1C);
            if (0.0f <= r69) {
                if (!(r72 < 1.0f)) {
                    --v14;
                    goto L2F181C;
                }
                v77 = i32(v23 + 0x14);
                u64(frame.sp + 0x10) = u64(v23 + 0xC);
                i32(frame.sp + 0x18) = v77;
                r78 = f32(frame.sp + 0x10);
                if (v28 != 0) {
                    r79 = f32(d + 8);
                    r80 = -r79;
                    r85 = call_f(f_002E8648, 0x2F16E0, r80, r79);
                    f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + r85;
                    r92 = call_f(f_002E8648, 0x2F16F8, r80, r79);
                    f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + r92;
                    r99 = call_f(f_002E8648, 0x2F1710, r80, r79);
                    f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + r99;
                    r78 = f32(frame.sp + 0x10);
                }
                ++i;
                r110 = f32(frame.sp) + r78 * r42;
                r111 = f32(frame.sp + 4) + f32(frame.sp + 0x14) * r42;
                r112 = f32(v23);
                r113 = f32(frame.sp + 8) + f32(frame.sp + 0x18) * r42;
                r114 = f32(v23 + 4);
                r116 = f32(v23 + 8);
                f32(frame.sp + 0x10) = r110;
                f32(frame.sp + 0x14) = r111;
                f32(frame.sp + 0x18) = r113;
                f32(frame.sp + 0x20) = r112 + r110 * x1;
                f32(frame.sp + 0x24) = r114 + r111 * x1;
                f32(frame.sp + 0x28) = r116 + r113 * x1;
                v123 = i32(frame.sp + 0x28);
                u64(v20) = u64(frame.sp + 0x20);
                i32(v20 + 8) = v123;
                v125 = i32(frame.sp + 0x18);
                u64(v20 + 0xC) = u64(frame.sp + 0x10);
                i32(v20 + 0x14) = v125;
                f32(v20 + 0x18) = f32(v23 + 0x18);
                f32(v20 + 0x1C) = f32(v23 + 0x1C);
                f32(v20 + 0x20) = f32(v23 + 0x20);
                f32(v20 + 0x24) = f32(v23 + 0x24);
                i8(v20 + 0x28) = u8(v23 + 0x28);
                i8(v20 + 0x29) = u8(v23 + 0x29);
                i8(v20 + 0x2A) = u8(v23 + 0x2A);
                i8(v20 + 0x2B) = u8(v23 + 0x2B);
                r134 = f32(v23 + 0x20);
                v20 += 0x2C;
                r65 += r134 + (f32(v23 + 0x24) - r134) * r72;
            }
            --v14;
L2F181C:
            v23 += 0x2C;
            if (v14 == 0) break;
        }
    }
    v139 = i;
    if (e != 0 && i > 0) {
        f32(e) = r65 / to_float(i);
        v139 = i;
    }
    return ret(v139);
}
DECOMP_PORT(002F1540, 0)

// SmokeDrawPuffs
static void decomp_002F1890(void) {
    Frame frame(0xC0);
    int32_t v132 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v11;
    Num r22;
    int32_t v40;
    int32_t v41;
    uint64_t v45;
    uint64_t v46;
    uint64_t v47;
    uint64_t v49;
    Num r56;
    Num r57;
    Num r58;
    Num r59;
    Num r60;
    Num r65;
    Num r66;
    Num r70;
    Num r72;
    Num r77;
    int32_t v93;
    int32_t v94;
    int32_t v104;
    int32_t v105;
    Num r113;
    v11 = self;
    if (b > 0) {
        r22 = call_f(f_0034F4A8, 0x2F18D4, Num(f32(c + 8)));
        call(f_0034F760, 0x2F18DC);
        call(f_0034DFE0, 0x2F18E4, 8);
        call(f_0034F8D0, 0x2F18EC, i32(c + 0xC));
        if (call(f_00363D78, 0x2F18F8, b, i32(c + 0x18)) != 0) {
            v40 = 0;
            v41 = call(f_0034FC68, 0x2F1908);
            v45 = u64(v41 + 8);
            v46 = u64(v41 + 0x10);
            v47 = u64(v41 + 0x18);
            u64(frame.sp) = u64(v41);
            u64(frame.sp + 8) = v45;
            u64(frame.sp + 0x10) = v46;
            u64(frame.sp + 0x18) = v47;
            v49 = u64(v41 + 0x28);
            u64(frame.sp + 0x20) = u64(v41 + 0x20);
            u64(frame.sp + 0x28) = v49;
            if (b > 0) {
                for (;;) {
                    r56 = f32(v11) - f32(frame.sp + 0x24);
                    r57 = f32(v11 + 4);
                    r58 = f32(v11 + 8);
                    r59 = x0 - f32(v11 + 0x18);
                    r60 = f32(c);
                    f32(frame.sp + 0x30) = r56;
                    r65 = f32(c + 4);
                    r66 = r57 - f32(frame.sp + 0x28);
                    f32(frame.sp + 0x34) = r66;
                    r70 = (r59 * r60 + r65) * 0.5f;
                    r72 = r58 - f32(frame.sp + 0x2C);
                    f32(frame.sp + 0x38) = r72;
                    r77 = r56 * f32(frame.sp + 0x18) + r66 * f32(frame.sp + 0x1C) + r72 * f32(frame.sp + 0x20);
                    if (0.0f <= r77 && 1.1920929e-07f < r70 && (5.0f < r77 || r70 < 2.5f)) {
                        v93 = u8(v11 + 0x1D);
                        v94 = u8(v11 + 0x1E) & 0xF0;
                        v104 = u8(v11 + 0x1C) + to_int(r59 * f32(c + 0x14));
                        v105 = i32(c + 0x18);
                        if (v104 >= 0) {
                            if (v104 < v105) {
                                r113 = f32(v11);
                                goto L2F1AC8;
                            }
                            v104 = modulo(v104, v105);
                        } else {
                            v104 = v105 - modulo(0 - v104, v105);
                        }
                        r113 = f32(v11);
L2F1AC8:
                        ++v40;
                        if (call(f_00363C18, 0x2F1ADC, words_right(low_halves(v94 | (uint64_t)((int64_t)v93 << 0x20), v94 | (uint64_t)((int64_t)v94 << 0x20)), 1), v104 & 0xFF, r70, r113, Num(f32(v11 + 4)), Num(f32(v11 + 8))) == 0) break;
                    } else {
                        ++v40;
                    }
                    v11 += 0x20;
                    if (v40 >= b) break;
                }
            }
            call(f_00363D48, 0x2F1AF8);
        }
        call(f_0034F888, 0x2F1B00);
        call(f_0034F710, 0x2F1B08);
        v132 = call(f_0034F4A8, 0x2F1B10, r22);
    }
    return ret(v132);
}
DECOMP_PORT(002F1890, 0)

// AnimatedDraw
static void decomp_002F1B40(void) {
    Frame frame(0x1D0);
    int32_t v226 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v11;
    Num r23;
    int32_t v40;
    int32_t v45;
    uint64_t v47;
    uint64_t v48;
    uint64_t v49;
    uint64_t v51;
    int32_t v52;
    int32_t i;
    uint64_t v62;
    uint64_t v63;
    uint64_t v64;
    Num r67;
    Num r71;
    Num r72;
    Num r73;
    Num r74;
    Num r75;
    Num r80;
    Num r81;
    Num r85;
    Num r87;
    Num r92;
    Num r104;
    Num r107;
    Num r109;
    Num r111;
    Num r113;
    Num r115;
    Num r116;
    Num r117;
    Num r118;
    Num r120;
    int32_t v121;
    int32_t v125;
    int32_t v129;
    int32_t v131;
    Num r132;
    int32_t v133;
    Num r140;
    Num r142;
    Num r144;
    Num r146;
    Num r147;
    Num r148;
    Num r149;
    Num r150;
    Num r151;
    int32_t v171;
    v11 = self;
    if (b > 0) {
        r23 = call_f(f_0034F4A8, 0x2F1B88, Num(f32(c + 8)));
        call(f_0034F760, 0x2F1B90);
        call(f_0034DFE0, 0x2F1B98, 8);
        call(f_0034F8D0, 0x2F1BA0, i32(c + 0xC));
        if (call(f_0035DF10, 0x2F1BA8, b * 4) != 0) {
            v40 = call(f_0034FC68, 0x2F1BB8);
            v45 = 0x420788;
            v47 = u64(v40 + 8);
            v48 = u64(v40 + 0x10);
            v49 = u64(v40 + 0x18);
            u64(frame.sp) = u64(v40);
            u64(frame.sp + 8) = v47;
            u64(frame.sp + 0x10) = v48;
            u64(frame.sp + 0x18) = v49;
            v51 = u64(v40 + 0x28);
            u64(frame.sp + 0x20) = u64(v40 + 0x20);
            u64(frame.sp + 0x28) = v51;
            v52 = frame.sp + 0xB0;
            for (;;) {
                v62 = u64(v45 + 8);
                v63 = u64(v45 + 0x10);
                v64 = u64(v45 + 0x18);
                u64(v52) = u64(v45);
                u64(v52 + 8) = v62;
                u64(v52 + 0x10) = v63;
                u64(v52 + 0x18) = v64;
                v45 += 0x20;
                v52 += 0x20;
                if (v45 == 0x420808 /* "partsys iface" */) {
                    i = 0;
                    if (b > 0) {
                        for (;;) {
                            r67 = f32(v11);
                            r71 = r67 - f32(frame.sp + 0x24);
                            r72 = f32(v11 + 4);
                            r73 = f32(v11 + 8);
                            r74 = x0 - f32(v11 + 0x18);
                            r75 = f32(c);
                            f32(frame.sp + 0x130) = r71;
                            r80 = f32(c + 4);
                            r81 = r72 - f32(frame.sp + 0x28);
                            f32(frame.sp + 0x134) = r81;
                            r85 = (r74 * r75 + r80) * 0.5f;
                            r87 = r73 - f32(frame.sp + 0x2C);
                            f32(frame.sp + 0x138) = r87;
                            r92 = r71 * f32(frame.sp + 0x18) + r81 * f32(frame.sp + 0x1C) + r87 * f32(frame.sp + 0x20);
                            if (0.0f <= r92 && 1.1920929e-07f < r85) {
                                if (5.0f < r92) {
                                    r104 = f32(frame.sp);
                                } else {
                                    if (!(r85 < 2.5f)) goto L2F1FC0;
                                    r104 = f32(frame.sp);
                                }
                                r107 = -r85;
                                r109 = r85 + r85;
                                r111 = f32(frame.sp + 8);
                                r113 = f32(frame.sp + 4);
                                r115 = r74 * f32(c + 0x14) + f32(c + 0x18);
                                r116 = f32(frame.sp + 0xC);
                                r117 = f32(frame.sp + 0x14);
                                r118 = f32(frame.sp + 0x10);
                                r120 = r115 * r107;
                                v121 = u8(v11 + 0x1E);
                                v125 = u8(v11 + 0x1D);
                                v129 = (u8(v11 + 0x1C) & 3) * 0x20;
                                v131 = v129 + frame.sp + 0xB4;
                                r132 = (r115 + r115) * r85;
                                v133 = v129 + frame.sp + 0xB0;
                                r140 = r67 + r104 * r120 + r116 * r107;
                                r142 = r72 + r113 * r120 + r118 * r107;
                                f32(frame.sp + 0x30) = r140;
                                r144 = r73 + r111 * r120 + r117 * r107;
                                f32(frame.sp + 0x34) = r142;
                                r146 = r140 + r104 * r132;
                                r147 = r142 + r113 * r132;
                                f32(frame.sp + 0x38) = r144;
                                r148 = r116 * r109;
                                r149 = r144 + r111 * r132;
                                f32(frame.sp + 0x50) = r146;
                                r150 = r117 * r109;
                                f32(frame.sp + 0x54) = r147;
                                r151 = r118 * r109;
                                f32(frame.sp + 0x58) = r149;
                                f32(frame.sp + 0x90) = r146 + r148;
                                f32(frame.sp + 0x98) = r149 + r150;
                                f32(frame.sp + 0x94) = r147 + r151;
                                f32(frame.sp + 0x74) = r142 + r151;
                                f32(frame.sp + 0x78) = r144 + r150;
                                f32(frame.sp + 0x70) = r140 + r148;
                                f32(frame.sp + 0x48) = f32(v133);
                                f32(frame.sp + 0x4C) = f32(v131);
                                f32(frame.sp + 0x68) = f32(v133 + 8);
                                f32(frame.sp + 0x6C) = f32(v131 + 8);
                                f32(frame.sp + 0x88) = f32(v133 + 0x10);
                                f32(frame.sp + 0x8C) = f32(v131 + 0x10);
                                f32(frame.sp + 0xA8) = f32(v133 + 0x18);
                                f32(frame.sp + 0xAC) = f32(v131 + 0x18);
                                v171 = (v125 << 0x18) | v121 | ((v121 * 0x100) | (v121 << 0x10));
                                i32(frame.sp + 0x40) = v171;
                                i32(frame.sp + 0xA0) = v171;
                                i32(frame.sp + 0x80) = v171;
                                i32(frame.sp + 0x60) = v171;
                                if (call(f_00361708, 0x2F1F3C, i32(frame.sp + 0x40), 0, r140, Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x48)), Num(f32(frame.sp + 0x4C))) != 0 || call(f_00361708, 0x2F1F64, i32(frame.sp + 0x60), 0, Num(f32(frame.sp + 0x50)), Num(f32(frame.sp + 0x54)), Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x6C))) != 0 || call(f_00361708, 0x2F1F8C, i32(frame.sp + 0x80), 1, Num(f32(frame.sp + 0x70)), Num(f32(frame.sp + 0x74)), Num(f32(frame.sp + 0x78)), Num(f32(frame.sp + 0x88)), Num(f32(frame.sp + 0x8C))) != 0 || call(f_00361708, 0x2F1FB4, i32(frame.sp + 0xA0), 1, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(f32(frame.sp + 0x98)), Num(f32(frame.sp + 0xA8)), Num(f32(frame.sp + 0xAC))) != 0) break;
                            }
L2F1FC0:
                            ++i;
                            v11 += 0x20;
                            if (i >= b) break;
                        }
                    }
                    call(f_00361BC8, 0x2F1FD8);
                    break;
                }
            }
        }
        call(f_0034F888, 0x2F1FE0);
        call(f_0034F710, 0x2F1FE8);
        v226 = call(f_0034F4A8, 0x2F1FF0, r23);
    }
    return ret(v226);
}
DECOMP_PORT(002F1B40, 0)

// BlurredDraw
static void decomp_002F2020(void) {
    Frame frame(0xC0);
    int32_t v110 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v11 = self;
    if (b > 0) {
        Num r22 = call_f(f_0034F4A8, 0x2F2064, Num(f32(c + 8)));
        call(f_0034F760, 0x2F206C);
        call(f_0034DFE0, 0x2F2074, 8);
        call(f_0034F8D0, 0x2F207C, i32(c + 0xC));
        if (call(f_00363B98, 0x2F2088, b, Num(f32(c + 0x14))) != 0) {
            int32_t v40 = 0;
            int32_t v41 = call(f_0034FC68, 0x2F2098);
            uint64_t v45 = u64(v41 + 8);
            uint64_t v46 = u64(v41 + 0x10);
            uint64_t v47 = u64(v41 + 0x18);
            u64(frame.sp) = u64(v41);
            u64(frame.sp + 8) = v45;
            u64(frame.sp + 0x10) = v46;
            u64(frame.sp + 0x18) = v47;
            uint64_t v49 = u64(v41 + 0x28);
            u64(frame.sp + 0x20) = u64(v41 + 0x20);
            u64(frame.sp + 0x28) = v49;
            if (b > 0) {
                for (;;) {
                    Num r55 = f32(c);
                    Num r56 = f32(v11) - f32(frame.sp + 0x24);
                    Num r57 = f32(v11 + 4);
                    Num r58 = f32(v11 + 0x18);
                    Num r59 = f32(v11 + 8);
                    f32(frame.sp + 0x30) = r56;
                    Num r63 = f32(c + 4);
                    Num r65 = r57 - f32(frame.sp + 0x28);
                    f32(frame.sp + 0x34) = r65;
                    Num r71 = ((x0 - r58) * r55 + r63) * 0.5f;
                    Num r72 = r59 - f32(frame.sp + 0x2C);
                    f32(frame.sp + 0x38) = r72;
                    Num r77 = r56 * f32(frame.sp + 0x18) + r65 * f32(frame.sp + 0x1C) + r72 * f32(frame.sp + 0x20);
                    if (0.0f <= r77 && 1.1920929e-07f < r71 && (5.0f < r77 || r71 < 2.5f)) {
                        ++v40;
                        if (call(f_003639D0, 0x2F2208, u8(v11 + 0x1E), u8(v11 + 0x1D), r71, Num(f32(v11)), Num(f32(v11 + 4)), Num(f32(v11 + 8)), Num(f32(v11 + 0x24))) == 0) break;
                    } else {
                        ++v40;
                    }
                    v11 += 0x28;
                    if (v40 >= b) break;
                }
            }
            call(f_00363B68, 0x2F2224);
        }
        call(f_0034F888, 0x2F222C);
        call(f_0034F710, 0x2F2234);
        v110 = call(f_0034F4A8, 0x2F223C, r22);
    }
    return ret(v110);
}
DECOMP_PORT(002F2020, 0)

// NonsquareDraw
static void decomp_002F2268(void) {
    Frame frame(0xC0);
    int32_t v110 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v11 = self;
    if (b > 0) {
        Num r22 = call_f(f_0034F4A8, 0x2F22AC, Num(f32(c + 8)));
        call(f_0034F760, 0x2F22B4);
        call(f_0034DFE0, 0x2F22BC, 8);
        call(f_0034F8D0, 0x2F22C4, i32(c + 0xC));
        if (call(f_00363B98, 0x2F22D0, b, Num(0.0f)) != 0) {
            int32_t v40 = 0;
            int32_t v41 = call(f_0034FC68, 0x2F22E0);
            uint64_t v45 = u64(v41 + 8);
            uint64_t v46 = u64(v41 + 0x10);
            uint64_t v47 = u64(v41 + 0x18);
            u64(frame.sp) = u64(v41);
            u64(frame.sp + 8) = v45;
            u64(frame.sp + 0x10) = v46;
            u64(frame.sp + 0x18) = v47;
            uint64_t v49 = u64(v41 + 0x28);
            u64(frame.sp + 0x20) = u64(v41 + 0x20);
            u64(frame.sp + 0x28) = v49;
            if (b > 0) {
                for (;;) {
                    Num r55 = f32(c);
                    Num r56 = f32(v11) - f32(frame.sp + 0x24);
                    Num r57 = f32(v11 + 4);
                    Num r58 = f32(v11 + 0x18);
                    Num r59 = f32(v11 + 8);
                    f32(frame.sp + 0x30) = r56;
                    Num r63 = f32(c + 4);
                    Num r65 = r57 - f32(frame.sp + 0x28);
                    f32(frame.sp + 0x34) = r65;
                    Num r71 = ((x0 - r58) * r55 + r63) * 0.5f;
                    Num r72 = r59 - f32(frame.sp + 0x2C);
                    f32(frame.sp + 0x38) = r72;
                    Num r77 = r56 * f32(frame.sp + 0x18) + r65 * f32(frame.sp + 0x1C) + r72 * f32(frame.sp + 0x20);
                    if (0.0f <= r77 && 1.1920929e-07f < r71 && (5.0f < r77 || r71 < 2.5f)) {
                        ++v40;
                        if (call(f_003639D0, 0x2F2450, u8(v11 + 0x1E), u8(v11 + 0x1D), r71, Num(f32(v11)), Num(f32(v11 + 4)), Num(f32(v11 + 8)), Num(f32(v11 + 0x24))) == 0) break;
                    } else {
                        ++v40;
                    }
                    v11 += 0x28;
                    if (v40 >= b) break;
                }
            }
            call(f_00363B68, 0x2F246C);
        }
        call(f_0034F888, 0x2F2474);
        call(f_0034F710, 0x2F247C);
        v110 = call(f_0034F4A8, 0x2F2484, r22);
    }
    return ret(v110);
}
DECOMP_PORT(002F2268, 0)

// ColourDraw
static void decomp_002F24B0(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v4;
    int32_t v6;
    int32_t v17;
    int32_t v148;
    int32_t v149;
    int32_t v150;
    Num r30;
    int32_t v48;
    int32_t v49;
    uint64_t v53;
    uint64_t v54;
    uint64_t v55;
    uint64_t v57;
    int32_t v58;
    Num r72;
    Num r73;
    Num r75;
    Num r80;
    int32_t v81;
    Num r82;
    int32_t v83;
    Num r84;
    Num r85;
    int32_t v96;
    int32_t v98;
    int32_t v121;
    int32_t v122;
    int32_t v124;
    int32_t v126;
    v4 = 0;
    v6 = 0;
    v17 = 0;
    if (b <= 0) {
        v121 = i32(c + 0x18);
    } else {
        r30 = call_f(f_0034F4A8, 0x2F2514, Num(f32(c + 8)));
        call(f_0034F760, 0x2F251C);
        call(f_0034DFE0, 0x2F2524, 8);
        call(f_0034F8D0, 0x2F252C, i32(c + 0xC));
        if (call(f_00363B98, 0x2F2538, b, Num(f32(c + 0x14))) != 0) {
            v48 = self;
            v49 = call(f_0034FC68, 0x2F2548);
            v53 = u64(v49 + 8);
            v54 = u64(v49 + 0x10);
            v55 = u64(v49 + 0x18);
            u64(frame.sp) = u64(v49);
            u64(frame.sp + 8) = v53;
            u64(frame.sp + 0x10) = v54;
            u64(frame.sp + 0x18) = v55;
            v57 = u64(v49 + 0x28);
            u64(frame.sp + 0x20) = u64(v49 + 0x20);
            u64(frame.sp + 0x28) = v57;
            v58 = 0;
            for (;;) {
                r72 = f32(v48);
                r73 = f32(v48 + 4);
                r75 = f32(v48 + 8);
                r80 = r72 - f32(frame.sp + 0x24);
                v81 = u8(v48 + 0x1D);
                r82 = r73 - f32(frame.sp + 0x28);
                v83 = u8(v48 + 0x1E);
                r84 = ((x0 - f32(v48 + 0x18)) * f32(c) + f32(c + 4)) * 0.5f;
                r85 = r75 - f32(frame.sp + 0x2C);
                f32(frame.sp + 0x30) = r80;
                v6 += v83;
                f32(frame.sp + 0x34) = r82;
                f32(frame.sp + 0x38) = r85;
                v96 = to_int(max(1.0f - (r80 * r80 + r82 * r82 + r85 * r85) / (r84 * r84), 0.0f) * 255.0f) & 0xFF;
                v98 = v96 >= v81 ? v81 : v96;
                v4 += v98;
                if (((v81 - v98) & 0xFF) != 0) {
                    if (r84 <= 1.1920929e-07f) {
                        ++v58;
                        goto L2F2698;
                    }
                    if (call(f_003639D0, 0x2F268C, v83, v81, r84, r72, r73, r75, Num(f32(v48 + 0x24))) == 0) break;
                }
                ++v58;
L2F2698:
                v48 += 0x28;
                if (v58 >= b) break;
            }
            v17 = v58;
            call(f_00363B68, 0x2F26AC);
        }
        call(f_0034F888, 0x2F26B4);
        call(f_0034F710, 0x2F26BC);
        call(f_0034F4A8, 0x2F26C4, r30);
        v121 = i32(c + 0x18);
        if (v17 > 0) {
            v122 = quotient(v4, v17);
            v124 = quotient(v6, v17);
            v126 = i32(c + 0x1C);
            i32(c + 0x20) = v122;
            i32(c + 0x24) = v124;
            v148 = v121 + to_int(to_float(v122 - v121) * 0.2f + 0.5f);
            v149 = v126 + to_int(to_float(v124 - v126) * 0.2f + 0.5f);
            goto L2F27A8;
        }
    }
    v150 = i32(c + 0x1C);
    i32(c + 0x20) = 0;
    i32(c + 0x24) = 0;
    v148 = v121 - to_int(to_float(v121) * 0.2f + 0.5f);
    v149 = v150 - to_int(to_float(v150) * 0.2f + 0.5f);
L2F27A8:
    i32(c + 0x18) = v148;
    i32(c + 0x1C) = v149;
    return ret(call(f_002F0FD0, 0x2F27B8, c));
}
DECOMP_PORT(002F24B0, 0)

// DustDraw
static void decomp_002F27F8(void) {
    Frame frame(0xC0);
    int32_t v145 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v11;
    Num r22;
    int32_t i;
    int32_t v41;
    uint64_t v45;
    uint64_t v46;
    uint64_t v47;
    uint64_t v49;
    Num r56;
    Num r57;
    Num r58;
    Num r60;
    Num r61;
    Num r66;
    Num r67;
    Num r68;
    Num r69;
    Num r70;
    Num r75;
    Num r78;
    Num r85;
    int32_t v87;
    uint64_t v99;
    int32_t v107;
    uint64_t v108;
    int32_t v115;
    int32_t v116;
    Num r124;
    v11 = self;
    if (b > 0) {
        r22 = call_f(f_0034F4A8, 0x2F283C, Num(f32(c + 8)));
        call(f_0034F760, 0x2F2844);
        call(f_0034DFE0, 0x2F284C, 8);
        call(f_0034F8D0, 0x2F2854, i32(c + 0xC));
        if (call(f_00363D78, 0x2F2860, b, i32(c + 0x18)) != 0) {
            i = 0;
            v41 = call(f_0034FC68, 0x2F2870);
            v45 = u64(v41 + 8);
            v46 = u64(v41 + 0x10);
            v47 = u64(v41 + 0x18);
            u64(frame.sp) = u64(v41);
            u64(frame.sp + 8) = v45;
            u64(frame.sp + 0x10) = v46;
            u64(frame.sp + 0x18) = v47;
            v49 = u64(v41 + 0x28);
            u64(frame.sp + 0x20) = u64(v41 + 0x20);
            u64(frame.sp + 0x28) = v49;
            if (b > 0) {
                for (;;) {
                    r56 = f32(v11) - f32(frame.sp + 0x24);
                    r57 = f32(v11 + 4);
                    r58 = f32(v11 + 0x1C);
                    r60 = to_float(u8(v11 + 0x2A));
                    r61 = f32(v11 + 0x18);
                    f32(frame.sp + 0x30) = r56;
                    r66 = f32(v11 + 0x20);
                    r67 = r57 - f32(frame.sp + 0x28);
                    r68 = f32(v11 + 8);
                    r69 = (x0 - r61) * r58;
                    r70 = f32(v11 + 0x24);
                    f32(frame.sp + 0x34) = r67;
                    r75 = r68 - f32(frame.sp + 0x2C);
                    f32(frame.sp + 0x38) = r75;
                    r78 = r66 + (r70 - r66) * r69;
                    r85 = r56 * f32(frame.sp + 0x18) + r67 * f32(frame.sp + 0x1C) + r75 * f32(frame.sp + 0x20);
                    v87 = to_int(r60 + -r60 * r69) & 0xFF;
                    if (0.0f <= r85 && 1.1920929e-07f < r78) {
                        if (5.0f < r85) {
                            v99 = (uint64_t)((int64_t)v87 << 0x20);
                        } else {
                            if (!(r78 < 2.5f)) goto L2F2A68;
                            v99 = (uint64_t)((int64_t)v87 << 0x20);
                        }
                        v107 = u8(v11 + 0x2B) & 0xF0;
                        v108 = v107 | v99;
                        v115 = u8(v11 + 0x28) + to_int(r69 * f32(c + 0x14));
                        v116 = i32(c + 0x18);
                        if (v115 >= 0) {
                            if (v115 < v116) {
                                r124 = f32(v11);
                                goto L2F2A4C;
                            }
                            v115 = modulo(v115, v116);
                        } else {
                            v115 = v116 - modulo(0 - v115, v116);
                        }
                        r124 = f32(v11);
L2F2A4C:
                        if (call(f_00363C18, 0x2F2A60, words_right(low_halves(v108, v107 | (uint64_t)((int64_t)v107 << 0x20)), 1), v115 & 0xFF, r78, r124, Num(f32(v11 + 4)), Num(f32(v11 + 8))) == 0) break;
                    }
L2F2A68:
                    ++i;
                    v11 += 0x2C;
                    if (i >= b) break;
                }
            }
            call(f_00363D48, 0x2F2A80);
        }
        call(f_0034F888, 0x2F2A88);
        call(f_0034F710, 0x2F2A90);
        v145 = call(f_0034F4A8, 0x2F2A98, r22);
    }
    return ret(v145);
}
DECOMP_PORT(002F27F8, 0)

// ColourBlurredDraw
static void decomp_002F2AC8(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v128;
    int32_t v129;
    int32_t v131;
    int32_t v4;
    int32_t v133;
    int32_t v6;
    int32_t v17;
    int32_t v155;
    int32_t v156;
    Num r29;
    int32_t v157;
    int32_t v47;
    int32_t v48;
    uint64_t v52;
    uint64_t v53;
    uint64_t v54;
    uint64_t v56;
    int32_t v57;
    Num r66;
    Num r70;
    Num r71;
    Num r74;
    Num r75;
    Num r76;
    int32_t v80;
    Num r81;
    int32_t v82;
    Num r83;
    Num r84;
    Num r89;
    int32_t v100;
    int32_t v103;
    int32_t v105;
    int32_t v107;
    v4 = 0;
    v6 = 0;
    v17 = 0;
    if (b <= 0) {
        v128 = i32(c + 0x18);
    } else {
        r29 = call_f(f_0034F4A8, 0x2F2B28, Num(f32(c + 8)));
        call(f_0034F760, 0x2F2B30);
        call(f_0034DFE0, 0x2F2B38, 8);
        call(f_0034F8D0, 0x2F2B40, i32(c + 0xC));
        if (call(f_00363B98, 0x2F2B4C, b, Num(f32(c + 0x14))) != 0) {
            v47 = self;
            v48 = call(f_0034FC68, 0x2F2B5C);
            v52 = u64(v48 + 8);
            v53 = u64(v48 + 0x10);
            v54 = u64(v48 + 0x18);
            u64(frame.sp) = u64(v48);
            u64(frame.sp + 8) = v52;
            u64(frame.sp + 0x10) = v53;
            u64(frame.sp + 0x18) = v54;
            v56 = u64(v48 + 0x28);
            u64(frame.sp + 0x20) = u64(v48 + 0x20);
            u64(frame.sp + 0x28) = v56;
            v57 = 0;
            for (;;) {
                r66 = f32(v47 + 0x20);
                r70 = f32(v47);
                r71 = (x0 - f32(v47 + 0x18)) * f32(v47 + 0x1C);
                r74 = f32(v47 + 4);
                r75 = f32(v47 + 8);
                r76 = r70 - f32(frame.sp + 0x24);
                v80 = u8(v47 + 0x2A);
                r81 = r74 - f32(frame.sp + 0x28);
                v82 = u8(v47 + 0x2B);
                r83 = r75 - f32(frame.sp + 0x2C);
                r84 = r66 + (f32(v47 + 0x24) - r66) * r71;
                f32(frame.sp + 0x30) = r76;
                r89 = to_float(v80);
                f32(frame.sp + 0x34) = r81;
                v6 += v82;
                f32(frame.sp + 0x38) = r83;
                v100 = to_int(r89 + -r89 * r71) & 0xFF;
                v103 = to_int(max(1.0f - (r76 * r76 + r81 * r81 + r83 * r83) / (r84 * r84), 0.0f) * 255.0f) & 0xFF;
                v105 = v103 >= v100 ? v100 : v103;
                v107 = (v100 - v105) & 0xFF;
                v4 += v105;
                if (v107 != 0) {
                    if (r84 < 1.1920929e-07f) {
                        ++v57;
                        goto L2F2CD4;
                    }
                    if (call(f_003639D0, 0x2F2CC8, v82, v107, r84, r70, r74, r75, Num(0.0f)) == 0) break;
                }
                ++v57;
L2F2CD4:
                v47 += 0x2C;
                if (v57 >= b) break;
            }
            v17 = v57;
            call(f_00363B68, 0x2F2CE8);
        }
        call(f_0034F888, 0x2F2CF0);
        call(f_0034F710, 0x2F2CF8);
        call(f_0034F4A8, 0x2F2D00, r29);
        v128 = i32(c + 0x18);
        if (v17 > 0) {
            v129 = quotient(v4, v17);
            v131 = quotient(v6, v17);
            v133 = i32(c + 0x1C);
            i32(c + 0x20) = v129;
            i32(c + 0x24) = v131;
            v155 = v128 + to_int(to_float(v129 - v128) * 0.2f + 0.5f);
            v156 = v133 + to_int(to_float(v131 - v133) * 0.2f + 0.5f);
            goto L2F2DE4;
        }
    }
    v157 = i32(c + 0x1C);
    i32(c + 0x20) = 0;
    i32(c + 0x24) = 0;
    v155 = v128 - to_int(to_float(v128) * 0.2f + 0.5f);
    v156 = v157 - to_int(to_float(v157) * 0.2f + 0.5f);
L2F2DE4:
    i32(c + 0x18) = v155;
    i32(c + 0x1C) = v156;
    return ret(call(f_002F0FD0, 0x2F2DF4, c));
}
DECOMP_PORT(002F2AC8, 0)

// GenericParticlesDestroy
static void decomp_002F2E30(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x421198;
    int32_t v9 = i32(self + 0x38);
    if (v9 != 0) call_at(i32(i32(v9) + 8), 0x2F2E6C, v9, 3);
    int32_t v19 = i32(self + 0x34);
    i32(self + 0x38) = 0;
    if (v19 != 0) call_at(i32(i32(v19) + 8), 0x2F2E88, v19, 3);
    i32(self + 0x34) = 0;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002F2E30, 0)

// ParticleDebugMenuDestroy
static void decomp_002F2EA8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x421168;
    int32_t v13 = i32(self + 0x84);
    int32_t v14 = 0;
    if (v13 > 0) {
        int32_t v16 = v14 * 4;
        for (;;) {
            int32_t v18 = i32(self + v16 + 4);
            if (v18 == 0) {
                ++v14;
            } else {
                call_at(i32(i32(v18) + 8), 0x2F2F08, v18, 3);
                v13 = i32(self + 0x84);
                ++v14;
            }
            v16 = v14 * 4;
            if (v14 >= v13) break;
        }
    }
    i32(self + 0x84) = 0;
    i32(self + 0x88) = 0;
    i32(self + 0x8C) = 1;
    return tail(frame, f_00303520, self, b);
}
DECOMP_PORT(002F2EA8, 0)

// ParticleDebugMenuLineAt
static void decomp_002F2F50(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v18;
    int32_t v21;
    int32_t v10 = 0;
    int32_t i = 0;
    if (i32(self + 0x84) > 0) {
        for (;;) {
            v18 = v10 + 1;
            if (b == v10) {
                v21 = i32(self + i * 4 + 4);
                return ret(v21);
            }
            int32_t v23 = self + i * 4 + 4;
            int32_t v24 = i32(v23);
            int32_t v28 = call_at(i32(i32(v24) + 0x18), 0x2F2FC8, v24);
            v33 = i32(v23);
            if (b < v18 + v28) {
                v21 = call_at(i32(i32(v33) + 0x24), 0x2F2FE8, v33, b - v18);
                return ret(v21);
            }
            ++i;
            v10 = v18 + call_at(i32(i32(v33) + 0x18), 0x2F3000, v33);
            if (i >= i32(self + 0x84)) break;
        }
    }
    call(f_00331DF0, 0x2F3024, 0x420848 /* "particle: could not find item #%d (%d)" */, b, 0xB0B);
    v21 = 0;
    return ret(v21);
}
DECOMP_PORT(002F2F50, 0)

// ParticleDebugMenuSetGenericEffect
static void decomp_002F3050(void) {
    return tail(f_00331E48, 0x420870 /* "particle: SetGenericEffect called? (%d)" */, 0xB21);
}
DECOMP_PORT(002F3050, 0)
