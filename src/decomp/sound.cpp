// Sounds: loading, playing in the world and on the dash, volume, engine and tires.
// Settings: effects_volume, quality, sound_mode.
// Limits: 2,048 sounds (8 KB table of pointers); 256 at a time wait to be destroyed when they stop.
// Files: click.sfx, squeal.sfx.
// Names it looks up (settings, widgets, parts): heI, effects_volume, quality, sound_mode, mixer, Mixer, Stereo, Surround, Mono, music_enabled,
// music_volume, Music.
// Memory it takes, bytes: "Sound3D::pool" 36, "SoundDash" 152, "Sound" 148, "SoundManager::snd_tab" 8192, "Null Mixer" 16, "Null Sound" 12,
// "tiresnd" 12.
// State: 0x3D21B8, 0x3D2260, 0x3D2264, 0x496660, 0x496618, 0x4966A8, 0x3D2274, 0x3D2278, 0x49661C, 0x3D2268.
// Called by: driver_model, menu_settings, race_loop, town, ui_loading, menu_main, voices, race_screens, ui_layout.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/sound.h"
#ifndef DECOMP_PARITY_TEST
#include <vector>
#endif

extern "C" {
void f_0010B830(void), f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012FBC0(void);
void f_0012FBE0(void), f_0012FCF0(void), f_00134620(void), f_00134708(void), f_001373C0(void), f_00137450(void), f_00137750(void);
void f_001377C0(void), f_00137838(void), f_001378A8(void), f_00137940(void), f_001D3F98(void), f_00237760(void), f_002377B8(void);
void f_00237840(void), f_00237A28(void), f_00237A80(void), f_00238098(void), f_00238110(void), f_00238440(void), f_00238630(void);
void f_002390B0(void), f_002391D0(void), f_00239458(void), f_002399F0(void), f_00239A00(void), f_00239DE0(void), f_00239F18(void);
void f_0023A328(void), f_0023A3F8(void), f_0023A5E0(void), f_0023A760(void), f_0023A768(void), f_0023A770(void), f_0023A8D0(void);
void f_0023A948(void), f_0023AAF0(void), f_0023ACB8(void), f_0023AE10(void), f_0023B290(void), f_0023B3A0(void), f_0023B538(void);
void f_0023B690(void), f_0023BC28(void), f_0023BFE0(void), f_0023BFF0(void), f_0023C010(void), f_0023C110(void), f_0023C130(void);
void f_0023C228(void), f_0023C3D0(void), f_0023CBB0(void), f_0023CE48(void), f_0023CE80(void), f_0023CF80(void), f_0023CFF0(void);
void f_0023D080(void), f_0023D1C0(void), f_0032EBD0(void), f_00331DF0(void), f_00331E48(void), f_00335928(void), f_00335988(void);
void f_00335CD8(void), f_00335CE0(void), f_00335CE8(void), f_00335CF0(void), f_00336EA8(void), f_00336F98(void), f_00337718(void);
void f_003A5E1C(void), f_003A5ECC(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void), f_003A7AB8(void), f_003A7C70(void);
}

using namespace decomp_lang;

#ifndef DECOMP_PARITY_TEST
namespace {
std::vector<int32_t> g_dying_sounds_overflow;
}  // namespace
#endif

// SoundMakeClick
static void decomp_002377A8(void) {
    return tail(f_00238098, 0x409F68 /* "click.sfx" */, 0);
}
DECOMP_PORT(002377A8, 0)

// SoundBaseDestroy
static void decomp_002377B8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    sound::kind(self) = 0x40A020;
    if (sound::voice(self) != 0) {
        call(f_0023A770, 0x2377F8, sound_manager::manager(), self);
        call(f_0023ACB8, 0x237804, sound_manager::manager(), sound::voice(self));
        sound::voice(self) = 0;
    }
    int32_t v24 = b & 1;
    if (v24 == 0) return ret(v24);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002377B8, 0)

// Sound3DStart
static void decomp_00237840(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10;
    int32_t v76;
    int32_t v16;
    int32_t v84;
    int32_t v25;
    int32_t v29;
    int32_t v30;
    int32_t v33;
    int32_t v40;
    int32_t v41;
    int32_t v48;
    int32_t v49;
    v10 = i32(self + 8);
    v16 = call_at(i32(i32(v10) + 0x20), 0x237870, v10, b, c);
    i32(self + 0x14) = 1;
    if (v16 != 2) {
        if (v16 >= 3) {
            if (v16 != 3) {
                v25 = i32(self + 0x6C);
                goto L2379C8;
            }
            if (i32(self + 0x54) != 0) {
                v33 = i32(0x3C4190);
                if ((v33 & 1) != 0 && (v33 & 0x200) != 0) {
                    if (i32(self + 0x4C) != 0) {
                        i32(self + 0x14) = 0;
                        goto L23795C;
                    }
                    v40 = i32(self + 0x5C);
                } else {
                    v40 = i32(self + 0x5C);
                }
                i32(self + 0x54) = 0;
                if (v40 == 0) {
                    v49 = i32(self + 8);
                    call_at(i32(i32(v49) + 0x14), 0x237950, v49, 1);
                    v48 = i32(self + 0x50);
                    goto L237960;
                }
                v41 = i32(self + 8);
                call_at(i32(i32(v41) + 0x18), 0x237934, v41, 1);
                v48 = i32(self + 0x50);
                goto L237960;
            }
            i32(self + 0x14) = 0;
L23795C:
            v48 = i32(self + 0x50);
L237960:
            if (v48 == 0) {
                v25 = i32(self + 0x6C);
                goto L2379C8;
            }
            v30 = i32(self + 8);
        } else {
            if (v16 != 1) {
                v25 = i32(self + 0x6C);
                goto L2379C8;
            }
            if (i32(self + 0x58) != 0) {
                v29 = i32(self + 8);
                goto L23799C;
            }
            if (i32(self + 0x50) == 0) {
                if (i32(self + 0x60) == 0) {
                    v25 = i32(self + 0x6C);
                    goto L2379C8;
                }
                v29 = i32(self + 8);
                i32(self + 0x60) = 0;
                goto L23799C;
            }
            v30 = i32(self + 8);
        }
        call_at(i32(i32(v30) + 0x24), 0x23797C, v30);
        v25 = i32(self + 0x6C);
        goto L2379C8;
    }
    if (i32(self + 0x50) != 0) {
        v25 = i32(self + 0x6C);
        goto L2379C8;
    }
    v29 = i32(self + 8);
    if (i32(self + 0x58) == 0) {
        call_at(i32(i32(v29) + 0x28), 0x2379C4, v29, 1);
        v25 = i32(self + 0x6C);
        goto L2379C8;
    }
L23799C:
    call_at(i32(i32(v29) + 0x1C), 0x2379AC, v29, 1);
    v25 = i32(self + 0x6C);
L2379C8:
    if (v25 == 0) {
        v84 = i32(self + 0x50);
    } else {
        v76 = i32(self + 8);
        call_at(i32(i32(v76) + 0x54), 0x2379E4, v76, self + 0x6C);
        i32(self + 0x6C) = 0;
        v84 = i32(self + 0x50);
    }
    if (v84 == 0) v84 = call_at(i32(i32(self + 0x80) + 0xC), 0x237A0C, self, b, c);
    return ret(v84);
}
DECOMP_PORT(00237840, kDiffNoResult)

// SoundFree
static void decomp_00237A28(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002399F0, 0x237A50, sound_manager::manager());
    int32_t v15 = i32(self + 8);
    call_at(i32(i32(v15) + 0x50), 0x237A64, v15, b);
    return tail(frame, f_00239A00, sound_manager::manager());
}
DECOMP_PORT(00237A28, kDiffNoResult)

// Sound3DPlace
static void decomp_00237A80(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002399F0, 0x237AA8, sound_manager::manager());
    uint64_t v16 = u64(b + 8);
    int32_t v17 = i32(b + 0x10);
    u64(self + 0x6C) = u64(b);
    u64(self + 0x74) = v16;
    i32(self + 0x7C) = v17;
    return tail(frame, f_00239A00, sound_manager::manager());
}
DECOMP_PORT(00237A80, kDiffNoResult)

// Sound3DNew
static void decomp_00237AF0(void) {
    Frame frame(0x40);
    if (sound_pools::free_3d_count() == 0) {
        int32_t v13 = call(f_0012E870, 0x237B28, 0x24, 0x409F78 /* "Sound3D::pool" */);
        sound_pools::first_free_3d() = call(f_0012FCF0, 0x237B3C, v13, 0x409F78 /* "Sound3D::pool" */, 0x138, 0x94);
    }
    int32_t v24 = call(f_0012FBE0, 0x237B50, sound_pools::first_free_3d());
    int32_t v28 = sound_pools::free_3d_count();
    if (v24 != 0) sound_pools::free_3d_count() = v28 + 1;
    return tail(frame, f_0012FBC0, sound_pools::first_free_3d(), v24);
}
DECOMP_PORT(00237AF0, 0)

// EngineSoundPick
static void decomp_00237B80(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = sound::is_audible(self);
    i32(self + 0x84) = 0;
    i32(self + 0x88) = 0;
    if (v1 != 0) {
        int32_t i = 0;
        if (c > 0) {
            int32_t v8 = i32(self + 0x90);
            for (;;) {
                int32_t v18 = i32(i * 0xC + b + 4);
                Num r21 = f32(v8) - f32(v18 + 0x24);
                f32(frame.sp) = r21;
                Num r24 = f32(v8 + 4) - f32(v18 + 0x28);
                f32(frame.sp + 4) = r24;
                Num r27 = f32(v8 + 8) - f32(v18 + 0x2C);
                f32(frame.sp + 8) = r27;
                Num r33 = r21 * f32(v18) + r24 * f32(v18 + 4) + r27 * f32(v18 + 8);
                Num r41 = r21 * f32(v18 + 0xC) + r24 * f32(v18 + 0x10) + r27 * f32(v18 + 0x14);
                Num r45 = r21 * f32(v18 + 0x18) + r24 * f32(v18 + 0x1C) + r27 * f32(v18 + 0x20);
                f32(frame.sp) = r33;
                Num r48 = r33 * r33 + r41 * r41 + r45 * r45;
                f32(frame.sp + 4) = r41;
                f32(frame.sp + 8) = r45;
                if (r48 < 40000.0f) {
                    i32(self + 0x84) = 1;
                    f32(self + 0x88) = max(min(1.0f, sound::volume(self)) * (4.5f / max(4.5f, sqrt(r48) - max(r45 * 0.75f, 0.0f))), f32(self + 0x88));
                }
                ++i;
                if (i >= c) break;
            }
        }
        v1 = i32(self + 0x84);
        if (v1 == 0) sound::is_audible(self) = 0;
    }
    return ret(v1);
}
DECOMP_PORT(00237B80, 0)

// EngineSoundUpdate
static void decomp_00237CE0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r134;
    int32_t v34;
    int32_t v43;
    int32_t v83;
    Num r85;
    int32_t v15 = i32(self + 0x84);
    if (v15 != 0) {
        int32_t v18 = sound::voice(self);
        if (call_at(i32(i32(v18) + 0x34), 0x237D30, v18, b, c) == 0) {
            call_at(i32(sound::kind(self) + 0x10), 0x237DCC, self, b, c);
            int32_t v70 = sound::voice(self);
            v15 = call_at(i32(i32(v70) + 0x30), 0x237DE0, v70, Num(f32(self + 0x88)));
            int32_t i = 0;
            if (sound::is_playing(self) != 0) {
                Num r79 = 0.0f;
                Num r80 = 0.0f;
                Num r81 = 0.0f;
                Num r82 = 0.0f;
                if (c <= 0) {
                    v83 = sound::voice(self);
                    r85 = sound::pitch(self);
                } else {
                    v83 = sound::voice(self);
                    int32_t v84 = i32(self + 0x90);
                    r85 = sound::pitch(self);
                    for (;;) {
                        int32_t v93 = i * 0xC + b;
                        int32_t v94 = i32(v93 + 4);
                        int32_t v95 = i32(v93 + 8);
                        int32_t v97 = i32(v94 + 0x2C);
                        u64(frame.sp) = u64(v94 + 0x24);
                        i32(frame.sp + 8) = v97;
                        int32_t v99 = i32(v95 + 8);
                        u64(frame.sp + 0x10) = u64(v95);
                        i32(frame.sp + 0x18) = v99;
                        Num r103 = f32(v84) - f32(frame.sp);
                        f32(frame.sp + 0x20) = r103;
                        Num r106 = f32(v84 + 4) - f32(frame.sp + 4);
                        f32(frame.sp + 0x24) = r106;
                        Num r108 = f32(v84 + 8) - f32(frame.sp + 8);
                        Num r112 = sqrt(r103 * r103 + r106 * r106 + r108 * r108);
                        f32(frame.sp + 0x28) = r108;
                        if (0.1f < r112) {
                            Num r118 = 1.0f / r112;
                            Num r120 = r106 * r118;
                            Num r121 = r108 * r118;
                            Num r122 = r103 * r118;
                            f32(frame.sp + 0x24) = r120;
                            r81 += r118;
                            f32(frame.sp + 0x28) = r121;
                            f32(frame.sp + 0x20) = r122;
                            Num r128 = r122 * f32(v94) + r120 * f32(v94 + 4) + r121 * f32(v94 + 8);
                            if (!(r112 < 1.5f)) {
                                r134 = r128 * r118;
                            } else {
                                r134 = r128 * 0.6666667f * r112 * r118;
                            }
                            r79 += r134;
                            Num r142 = r122 * f32(v94 + 0x18) + r120 * f32(v94 + 0x1C) + r121 * f32(v94 + 0x20);
                            int32_t v143 = i32(self + 0x8C);
                            if (r112 < 1.5f) r142 = (r142 - 1.0f) * (r112 * 0.6666667f) + 1.0f;
                            r80 += r142 * r118;
                            Num r154 = f32(v143) - f32(frame.sp + 0x10);
                            f32(frame.sp + 0x30) = r154;
                            Num r160 = f32(v143 + 4) - f32(frame.sp + 0x14);
                            f32(frame.sp + 0x34) = r160;
                            Num r162 = f32(v143 + 8) - f32(frame.sp + 0x18);
                            f32(frame.sp + 0x38) = r162;
                            r82 += 339.97f / (r154 * r122 + r160 * r120 + r162 * r121 + 339.97f) * r118;
                        }
                        ++i;
                        if (i >= c) break;
                    }
                }
                Num r179 = 1.0f / max(0.0001f, r81);
                call_at(i32(i32(v83) + 0x2C), 0x23802C, v83, i, kKeep, v83, Num(r85 * (r82 * r179)), r85, r81);
                int32_t v189 = sound::voice(self);
                call_at(i32(i32(v189) + 0x38), 0x238048, v189, Num(max(-1.0f, min(r79 * r179, 1.0f))));
                int32_t v200 = sound::voice(self);
                v15 = call_at(i32(i32(v200) + 0x3C), 0x238068, v200, Num(max(-1.0f, min(r80 * r179, 1.0f))));
            }
        } else {
            if (sound::volume_changed(self) == 0) {
                v34 = sound::pitch_changed(self);
            } else {
                int32_t v26 = sound::voice(self);
                sound::volume_changed(self) = 0;
                call_at(i32(i32(v26) + 0x30), 0x237D5C, v26, Num(sound::volume(self)));
                v34 = sound::pitch_changed(self);
            }
            if (v34 == 0) {
                v43 = sound::kind(self);
            } else {
                int32_t v35 = sound::voice(self);
                sound::pitch_changed(self) = 0;
                call_at(i32(i32(v35) + 0x2C), 0x237D80, v35, Num(sound::pitch(self)));
                v43 = sound::kind(self);
            }
            call_at(i32(v43 + 0x10), 0x237D98, self, b, c);
            int32_t v52 = sound::voice(self);
            v15 = call_at(i32(i32(v52) + 0x4C), 0x237DB0, v52, i32(self + 0x8C), i32(self + 0x90));
        }
    }
    return ret(v15);
}
DECOMP_PORT(00237CE0, 0)

// SoundMake
static void decomp_00238098(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = b;
    if (b < 0) v6 = 0 - v6;
    int32_t v8 = call(f_00238110, 0x2380BC, self, v6);
    if (v8 == 0) return ret(v8);
    if (b < 0) {
        i32(v8 + 0x58) = 0;
        i32(v8 + 0x54) = 1;
        i32(v8 + 0x5C) = 1;
    } else {
        i32(v8 + 0x5C) = 0;
        i32(v8 + 0x54) = 1;
        i32(v8 + 0x58) = 0;
    }
    return tail(frame, f_0023A8D0, sound_manager::manager(), v8);
}
DECOMP_PORT(00238098, 0)

// SoundMakeKind
static void decomp_00238110(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v35;
    int32_t v43;
    int32_t v15;
    Num r49;
    int32_t v52;
    int32_t v30;
    if (i32(0x3D225C) != 0) {
        v15 = i32(0x3D21C0);
    } else {
        i32(0x3D225C) = 1;
        v15 = 0x3D21C8;
    }
    i32(v15 + 0x80) = 0x40A020;
    call(f_003A7C70, 0x238174, v15 + 0x3C, self, 0xC);
    i8(v15 + 0x48) = 0;
    v30 = sound_manager::manager();
    i32(v15 + 8) = 0;
    i32(v15 + 0x4C) = b;
    i32(v15 + 0x54) = 0;
    i32(v15 + 0x50) = 0;
    i32(v15 + 0x60) = 0;
    i32(v15 + 0x5C) = 0;
    i32(v15 + 0x10) = 0;
    i32(v15 + 0x14) = 0;
    i32(v15 + 0x1C) = 0;
    i32(v15 + 0x20) = 0;
    i32(v15 + 0x6C) = 0;
    i32(v15 + 0x24) = 0;
    i32(v15 + 0x28) = 0;
    i32(v15 + 0x2C) = 0;
    i32(v15 + 0x84) = 0;
    i32(v15 + 0xC) = -100;
    i32(v15 + 0x80) = 0x409FF0;
    f32(v15 + 0x88) = 1.0f;
    i32(v15 + 0x90) = 1;
    f32(v15) = 1.0f;
    f32(v15 + 4) = 1.0f;
    i32(v15 + 0x58) = 1;
    i32(v15 + 0x68) = 1;
    i32(v15 + 0x64) = 1;
    f32(v15 + 0x18) = 1.0f;
    i32(v15 + 0x30) = 1;
    i32(v15 + 0x34) = 1;
    i32(v15 + 0x38) = 1;
    i32(v15 + 0x8C) = 1;
    v35 = call(f_0023A948, 0x238218, v30, self, b);
    i32(v15 + 8) = v35;
    if (v35 != 0) {
        call(f_0023A760, 0x23822C, sound_manager::manager(), v15);
        v43 = i32(v15 + 8);
        if (v43 != 0) {
            r49 = call_f_at(i32(i32(v43) + 0x58), 0x238248, v43);
            goto L238258;
        }
    }
    r49 = 0.0f;
L238258:
    f32(v15 + 0x20) = r49;
    v52 = v15;
    i32(v15 + 0x80) = 0x409FC0;
    if (v52 != 0 && i32(v52 + 8) == 0) {
        call_at(i32(0x409FC8), 0x238284, v52, 3);
        v52 = 0;
    }
    return ret(v52);
}
DECOMP_PORT(00238110, 0)

// SoundMakeDash
static void decomp_002382A8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v33;
    int32_t v39;
    int32_t v47;
    int32_t v18;
    Num r53;
    int32_t v56;
    v18 = call(f_0012E870, 0x2382E4, 0x98, 0x409FA0 /* "SoundDash" */);
    i32(v18 + 0x80) = 0x40A020;
    call(f_003A7C70, 0x238304, v18 + 0x3C, self, 0xC);
    v33 = sound_manager::manager();
    i32(v18 + 0xC) = -100;
    i32(v18 + 0x80) = 0x409FF0;
    f32(v18 + 0x88) = 1.0f;
    i32(v18 + 0x90) = 1;
    i8(v18 + 0x48) = 0;
    i32(v18 + 8) = 0;
    i32(v18 + 0x4C) = b;
    f32(v18) = 1.0f;
    f32(v18 + 4) = 1.0f;
    i32(v18 + 0x54) = 0;
    i32(v18 + 0x50) = 0;
    i32(v18 + 0x58) = 1;
    i32(v18 + 0x60) = 0;
    i32(v18 + 0x5C) = 0;
    i32(v18 + 0x68) = 1;
    i32(v18 + 0x64) = 1;
    i32(v18 + 0x10) = 0;
    i32(v18 + 0x14) = 0;
    i32(v18 + 0x1C) = 0;
    f32(v18 + 0x18) = 1.0f;
    i32(v18 + 0x20) = 0;
    i32(v18 + 0x6C) = 0;
    i32(v18 + 0x24) = 0;
    i32(v18 + 0x30) = 1;
    i32(v18 + 0x28) = 0;
    i32(v18 + 0x34) = 1;
    i32(v18 + 0x2C) = 0;
    i32(v18 + 0x38) = 1;
    i32(v18 + 0x84) = 0;
    i32(v18 + 0x8C) = 1;
    v39 = call(f_0023A948, 0x2383A4, v33, self, b);
    i32(v18 + 8) = v39;
    if (v39 != 0) {
        call(f_0023A760, 0x2383B8, sound_manager::manager(), v18);
        v47 = i32(v18 + 8);
        if (v47 != 0) {
            r53 = call_f_at(i32(i32(v47) + 0x58), 0x2383D4, v47);
            goto L2383E4;
        }
    }
    r53 = 0.0f;
L2383E4:
    f32(v18 + 0x20) = r53;
    i32(v18 + 0xC) = c;
    v56 = v18;
    i32(v18 + 0x80) = 0x409FD8;
    if (v56 != 0 && i32(v56 + 8) == 0) {
        call_at(i32(0x409FE0), 0x238414, v56, 3);
        v56 = 0;
    }
    return ret(v56);
}
DECOMP_PORT(002382A8, 0)

// SoundMake3D
static void decomp_00238440(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v68;
    int32_t v76;
    int32_t v80;
    int32_t v25;
    int32_t v36;
    int32_t v40;
    int32_t v55;
    int32_t v60;
    if (sound_pools::free_3d_count() == 0) {
        v25 = call(f_0012E870, 0x238498, 0x24, 0x409F78 /* "Sound3D::pool" */);
        sound_pools::first_free_3d() = call(f_0012FCF0, 0x2384AC, v25, 0x409F78 /* "Sound3D::pool" */, 0x138, 0x94);
    }
    v36 = call(f_0012FBE0, 0x2384C0, sound_pools::first_free_3d());
    v40 = sound_pools::free_3d_count();
    if (v36 != 0) sound_pools::free_3d_count() = v40 + 1;
    i32(v36 + 0x80) = 0x40A020;
    call(f_003A7C70, 0x2384F0, v36 + 0x3C, self, 0xC);
    i8(v36 + 0x48) = 0;
    v55 = sound_manager::manager();
    i32(v36 + 0x8C) = c;
    i32(v36 + 0x90) = d;
    i32(v36 + 8) = 0;
    i32(v36 + 0x4C) = b;
    i32(v36 + 0x54) = 0;
    i32(v36 + 0x50) = 0;
    i32(v36 + 0x60) = 0;
    i32(v36 + 0x5C) = 0;
    i32(v36 + 0x10) = 0;
    i32(v36 + 0x14) = 0;
    i32(v36 + 0x1C) = 0;
    i32(v36 + 0x20) = 0;
    i32(v36 + 0x6C) = 0;
    i32(v36 + 0x24) = 0;
    i32(v36 + 0x28) = 0;
    i32(v36 + 0x2C) = 0;
    i32(v36 + 0x88) = 0;
    i32(v36 + 0xC) = -100;
    f32(v36 + 0x18) = 1.0f;
    i32(v36 + 0x80) = 0x40A008;
    i32(v36 + 0x84) = 1;
    f32(v36) = 1.0f;
    f32(v36 + 4) = 1.0f;
    i32(v36 + 0x58) = 1;
    i32(v36 + 0x68) = 1;
    i32(v36 + 0x64) = 1;
    i32(v36 + 0x30) = 1;
    i32(v36 + 0x34) = 1;
    i32(v36 + 0x38) = 1;
    v60 = call(f_0023AAF0, 0x238594, v55, self, b);
    i32(v36 + 8) = v60;
    if (v60 != 0) {
        call(f_0023A768, 0x2385A8, sound_manager::manager(), v36);
        v68 = i32(v36 + 8);
        if (v68 != 0) {
            f32(v36 + 0x20) = call_f_at(i32(i32(v68) + 0x58), 0x2385C4, v68);
            goto L2385D8;
        }
    }
    f32(v36 + 0x20) = 0.0f;
L2385D8:
    v76 = v36;
    if (v76 != 0) {
        v80 = v76;
        if (i32(v76 + 8) != 0) return ret(v80);
        call_at(i32(i32(v76 + 0x80) + 8), 0x238600, v76, 3);
        v76 = 0;
    }
    v80 = v76;
    return ret(v80);
}
DECOMP_PORT(00238440, 0)

// SoundMakeFlat
static void decomp_00238630(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v56;
    int32_t v36;
    int32_t v44;
    int32_t v15;
    int32_t v52;
    int32_t v30;
    v15 = call(f_0012E870, 0x238664, 0x94, 0x409FB8 /* "Sound" */);
    i32(v15 + 0x80) = 0x40A020;
    call(f_003A7C70, 0x238684, v15 + 0x3C, self, 0xC);
    v30 = sound_manager::manager();
    i32(v15 + 0xC) = -100;
    i32(v15 + 0x80) = 0x409FF0;
    f32(v15 + 0x88) = 1.0f;
    i32(v15 + 0x90) = 1;
    i8(v15 + 0x48) = 0;
    i32(v15 + 8) = 0;
    i32(v15 + 0x4C) = b;
    f32(v15) = 1.0f;
    f32(v15 + 4) = 1.0f;
    i32(v15 + 0x54) = 0;
    i32(v15 + 0x50) = 0;
    i32(v15 + 0x58) = 1;
    i32(v15 + 0x60) = 0;
    i32(v15 + 0x5C) = 0;
    i32(v15 + 0x68) = 1;
    i32(v15 + 0x64) = 1;
    i32(v15 + 0x10) = 0;
    i32(v15 + 0x14) = 0;
    i32(v15 + 0x1C) = 0;
    f32(v15 + 0x18) = 1.0f;
    i32(v15 + 0x20) = 0;
    i32(v15 + 0x6C) = 0;
    i32(v15 + 0x24) = 0;
    i32(v15 + 0x30) = 1;
    i32(v15 + 0x28) = 0;
    i32(v15 + 0x34) = 1;
    i32(v15 + 0x2C) = 0;
    i32(v15 + 0x38) = 1;
    i32(v15 + 0x84) = 0;
    i32(v15 + 0x8C) = 1;
    v36 = call(f_0023A948, 0x238724, v30, self, b);
    i32(v15 + 8) = v36;
    if (v36 != 0) {
        call(f_0023A760, 0x238738, sound_manager::manager(), v15);
        v44 = i32(v15 + 8);
        if (v44 != 0) {
            f32(v15 + 0x20) = call_f_at(i32(i32(v44) + 0x58), 0x238754, v44);
            goto L238768;
        }
    }
    f32(v15 + 0x20) = 0.0f;
L238768:
    v52 = v15;
    if (v52 != 0) {
        v56 = v52;
        if (i32(v52 + 8) != 0) return ret(v56);
        call_at(i32(i32(v52 + 0x80) + 8), 0x238790, v52, 3);
        v52 = 0;
    }
    v56 = v52;
    return ret(v56);
}
DECOMP_PORT(00238630, 0)

// SoundStaticInit
static void decomp_002387B8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2387CC, 0x496560));
}
DECOMP_PORT(002387B8, 0)

// SoundEffectDestroy
static void decomp_002387D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00239458, 0x2387F0, self, 0);
    if ((b & 1) != 0) i32(0x3D225C) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(002387D8, 0)

// SoundDashUpdate
static void decomp_00238810(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v30;
    int32_t v48;
    if (sound::volume_changed(self) != 0) {
        int32_t v13 = sound::voice(self);
        sound::volume_changed(self) = 0;
        call_at(i32(i32(v13) + 0x30), 0x238850, v13, b, c, Num(sound::volume(self)));
    }
    if (sound::pitch_changed(self) == 0) {
        v30 = sound::kind(self);
    } else {
        int32_t v22 = sound::voice(self);
        sound::pitch_changed(self) = 0;
        call_at(i32(i32(v22) + 0x2C), 0x238874, v22, Num(sound::pitch(self)));
        v30 = sound::kind(self);
    }
    call_at(i32(v30 + 0x10), 0x23888C, self, b, c);
    if (world_sound::near_changed(self) == 0) {
        v48 = world_sound::far_changed(self);
    } else {
        int32_t v40 = sound::voice(self);
        world_sound::near_changed(self) = 0;
        call_at(i32(i32(v40) + 0x38), 0x2388B0, v40, Num(world_sound::near_distance(self)));
        v48 = world_sound::far_changed(self);
    }
    if (v48 != 0) {
        int32_t v50 = sound::voice(self);
        int32_t v52 = i32(v50);
        world_sound::far_changed(self) = 0;
        v48 = call_at(i32(v52 + 0x3C), 0x2388D8, v50, Num(world_sound::far_distance(self)));
    }
    return ret(v48);
}
DECOMP_PORT(00238810, 0)

// SoundDashPick
static void decomp_002388F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v21;
    int32_t v8;
    i32(self + 0x94) = 0;
    int32_t i = 0;
    if (c <= 0) {
        v8 = sound::is_audible(self);
        v21 = i32(self + 0x94);
    } else {
        int32_t v7 = i32(self + 0xC);
        v8 = sound::is_audible(self);
        for (;;) {
            int32_t v10 = i32(self + 0x94);
            int32_t v13 = i * 0xC;
            ++i;
            i32(self + 0x94) = (i32(v13 + b) != v7 ? v10 : v10 | 1) != 0;
            if (i >= c) {
                v21 = i32(self + 0x94);
                break;
            }
        }
    }
    int32_t v23 = v8 == 0 ? 0 : v21 != 0;
    sound::is_audible(self) = v23;
    return ret(v23);
}
DECOMP_PORT(002388F0, 0)

// SoundDashInit
static void decomp_00238968(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v33;
    int32_t v41;
    Num r47;
    int32_t v28;
    sound::kind(self) = 0x40A020;
    call(f_003A7C70, 0x2389B0, self + 0x3C, b, 0xC);
    i8(self + 0x48) = 0;
    v28 = sound_manager::manager();
    sound::voice(self) = 0;
    sound::family(self) = c;
    sound::asks_loop(self) = 0;
    sound::holds(self) = 0;
    sound::asks_end(self) = 0;
    sound::asks_stop(self) = 0;
    sound::is_audible(self) = 0;
    sound::is_playing(self) = 0;
    sound::priority(self) = 0.0f;
    sound::rank(self) = 0.0f;
    i32(self + 0x6C) = 0;
    sound::front_back(self) = 0.0f;
    sound::balance(self) = 0.0f;
    sound::reverb(self) = 0.0f;
    world_sound::near_distance(self) = 0.0f;
    i32(self + 0xC) = -100;
    sound::kind(self) = 0x409FF0;
    world_sound::far_distance(self) = 1.0f;
    world_sound::far_changed(self) = 1;
    sound::pitch(self) = 1.0f;
    sound::volume(self) = 1.0f;
    sound::asks_play(self) = 1;
    sound::pitch_changed(self) = 1;
    sound::volume_changed(self) = 1;
    sound::loudest(self) = 1.0f;
    sound::front_back_changed(self) = 1;
    sound::balance_changed(self) = 1;
    sound::reverb_changed(self) = 1;
    world_sound::near_changed(self) = 1;
    v33 = call(f_0023A948, 0x238A50, v28, b, c);
    sound::voice(self) = v33;
    if (v33 != 0) {
        call(f_0023A760, 0x238A64, sound_manager::manager(), self);
        v41 = sound::voice(self);
        if (v41 != 0) {
            r47 = call_f_at(i32(i32(v41) + 0x58), 0x238A80, v41);
            goto L238A90;
        }
    }
    r47 = 0.0f;
L238A90:
    i32(self + 0xC) = d;
    sound::rank(self) = r47;
    sound::kind(self) = 0x409FD8;
    return ret(self);
}
DECOMP_PORT(00238968, 0)

// SoundUpdate
static void decomp_00238AC8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v30;
    int32_t v48;
    if (sound::volume_changed(self) != 0) {
        int32_t v13 = sound::voice(self);
        sound::volume_changed(self) = 0;
        call_at(i32(i32(v13) + 0x30), 0x238B08, v13, b, c, Num(sound::volume(self)));
    }
    if (sound::pitch_changed(self) == 0) {
        v30 = sound::kind(self);
    } else {
        int32_t v22 = sound::voice(self);
        sound::pitch_changed(self) = 0;
        call_at(i32(i32(v22) + 0x2C), 0x238B2C, v22, Num(sound::pitch(self)));
        v30 = sound::kind(self);
    }
    call_at(i32(v30 + 0x10), 0x238B44, self, b, c);
    if (world_sound::near_changed(self) == 0) {
        v48 = world_sound::far_changed(self);
    } else {
        int32_t v40 = sound::voice(self);
        world_sound::near_changed(self) = 0;
        call_at(i32(i32(v40) + 0x38), 0x238B68, v40, Num(world_sound::near_distance(self)));
        v48 = world_sound::far_changed(self);
    }
    if (v48 != 0) {
        int32_t v50 = sound::voice(self);
        int32_t v52 = i32(v50);
        world_sound::far_changed(self) = 0;
        v48 = call_at(i32(v52 + 0x3C), 0x238B90, v50, Num(world_sound::far_distance(self)));
    }
    return ret(v48);
}
DECOMP_PORT(00238AC8, 0)

// SoundInit
static void decomp_00238BA8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    sound::kind(self) = 0x40A020;
    call(f_003A7C70, 0x238BE8, self + 0x3C, b, 0xC);
    i8(self + 0x48) = 0;
    int32_t v25 = sound_manager::manager();
    sound::voice(self) = 0;
    sound::family(self) = c;
    sound::asks_loop(self) = 0;
    sound::holds(self) = 0;
    sound::asks_end(self) = 0;
    sound::asks_stop(self) = 0;
    sound::is_audible(self) = 0;
    sound::is_playing(self) = 0;
    sound::priority(self) = 0.0f;
    sound::rank(self) = 0.0f;
    i32(self + 0x6C) = 0;
    sound::front_back(self) = 0.0f;
    sound::balance(self) = 0.0f;
    sound::reverb(self) = 0.0f;
    world_sound::near_distance(self) = 0.0f;
    i32(self + 0xC) = -100;
    sound::kind(self) = 0x409FF0;
    world_sound::far_distance(self) = 1.0f;
    world_sound::far_changed(self) = 1;
    sound::pitch(self) = 1.0f;
    sound::volume(self) = 1.0f;
    sound::asks_play(self) = 1;
    sound::pitch_changed(self) = 1;
    sound::volume_changed(self) = 1;
    sound::loudest(self) = 1.0f;
    sound::front_back_changed(self) = 1;
    sound::balance_changed(self) = 1;
    sound::reverb_changed(self) = 1;
    world_sound::near_changed(self) = 1;
    int32_t v30 = call(f_0023A948, 0x238C88, v25, b, c);
    sound::voice(self) = v30;
    if (v30 != 0) {
        call(f_0023A760, 0x238C9C, sound_manager::manager(), self);
        int32_t v38 = sound::voice(self);
        if (v38 != 0) {
            sound::rank(self) = call_f_at(i32(i32(v38) + 0x58), 0x238CB8, v38);
            return ret(self);
        }
    }
    sound::rank(self) = 0.0f;
    return ret(self);
}
DECOMP_PORT(00238BA8, 0)

// EngineSoundInit
static void decomp_00238CF0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    sound::kind(self) = 0x40A020;
    call(f_003A7C70, 0x238D40, self + 0x3C, b, 0xC);
    i8(self + 0x48) = 0;
    int32_t v31 = sound_manager::manager();
    i32(self + 0x8C) = d;
    i32(self + 0x90) = e;
    sound::voice(self) = 0;
    sound::family(self) = c;
    sound::asks_loop(self) = 0;
    sound::holds(self) = 0;
    sound::asks_end(self) = 0;
    sound::asks_stop(self) = 0;
    sound::is_audible(self) = 0;
    sound::is_playing(self) = 0;
    sound::priority(self) = 0.0f;
    sound::rank(self) = 0.0f;
    i32(self + 0x6C) = 0;
    sound::front_back(self) = 0.0f;
    sound::balance(self) = 0.0f;
    sound::reverb(self) = 0.0f;
    i32(self + 0x88) = 0;
    i32(self + 0xC) = -100;
    sound::loudest(self) = 1.0f;
    sound::kind(self) = 0x40A008;
    i32(self + 0x84) = 1;
    sound::pitch(self) = 1.0f;
    sound::volume(self) = 1.0f;
    sound::asks_play(self) = 1;
    sound::pitch_changed(self) = 1;
    sound::volume_changed(self) = 1;
    sound::front_back_changed(self) = 1;
    sound::balance_changed(self) = 1;
    sound::reverb_changed(self) = 1;
    int32_t v36 = call(f_0023AAF0, 0x238DE0, v31, b, c);
    sound::voice(self) = v36;
    if (v36 != 0) {
        call(f_0023A768, 0x238DF4, sound_manager::manager(), self);
        int32_t v44 = sound::voice(self);
        if (v44 != 0) {
            sound::rank(self) = call_f_at(i32(i32(v44) + 0x58), 0x238E10, v44);
            return ret(self);
        }
    }
    sound::rank(self) = 0.0f;
    return ret(self);
}
DECOMP_PORT(00238CF0, 0)

// Sound3DPoolEnd
static void decomp_00238E50(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = sound_pools::first_free_3d();
    sound_pools::free_3d_count() = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x238E80, v6, 3);
    sound_pools::first_free_3d() = 0;
    return ret(v2);
}
DECOMP_PORT(00238E50, 0)

// Sound3DDelete
static void decomp_00238E98(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x238EB4, sound_pools::first_free_3d(), self);
    int32_t v13 = sound_pools::free_3d_count() - 1;
    sound_pools::free_3d_count() = v13;
    if (v13 == 0) {
        int32_t v14 = sound_pools::first_free_3d();
        if (v14 == 0) {
            sound_pools::first_free_3d() = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x238EE4, v14, 3);
            sound_pools::first_free_3d() = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00238E98, 0)

// Sound3DNewAgain
static void decomp_00238EF8(void) {
    Frame frame(0x40);
    if (sound_pools::free_3d_count() == 0) {
        int32_t v13 = call(f_0012E870, 0x238F30, 0x24, 0x409F78 /* "Sound3D::pool" */);
        sound_pools::first_free_3d() = call(f_0012FCF0, 0x238F44, v13, 0x409F78 /* "Sound3D::pool" */, 0x138, 0x94);
    }
    int32_t v24 = call(f_0012FBE0, 0x238F58, sound_pools::first_free_3d());
    int32_t v28 = sound_pools::free_3d_count();
    if (v24 != 0) sound_pools::free_3d_count() = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(00238EF8, 0)

// SoundBaseUpdate
static void decomp_00238F88(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v30;
    if (sound::volume_changed(self) != 0) {
        int32_t v13 = sound::voice(self);
        sound::volume_changed(self) = 0;
        call_at(i32(i32(v13) + 0x30), 0x238FC8, v13, b, c, Num(sound::volume(self)));
    }
    if (sound::pitch_changed(self) == 0) {
        v30 = sound::kind(self);
    } else {
        int32_t v22 = sound::voice(self);
        sound::pitch_changed(self) = 0;
        call_at(i32(i32(v22) + 0x2C), 0x238FEC, v22, Num(sound::pitch(self)));
        v30 = sound::kind(self);
    }
    return ret(call_at(i32(v30 + 0x10), 0x239004, self, b, c));
}
DECOMP_PORT(00238F88, 0)

// SoundBaseApplyChanges
static void decomp_00239020(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v24;
    if (sound::front_back_changed(self) == 0) {
        v15 = sound::balance_changed(self);
    } else {
        int32_t v7 = sound::voice(self);
        sound::front_back_changed(self) = 0;
        call_at(i32(i32(v7) + 0x40), 0x239054, v7, Num(sound::front_back(self)));
        v15 = sound::balance_changed(self);
    }
    if (v15 == 0) {
        v24 = sound::reverb_changed(self);
    } else {
        int32_t v16 = sound::voice(self);
        sound::balance_changed(self) = 0;
        call_at(i32(i32(v16) + 0x44), 0x239078, v16, Num(sound::balance(self)));
        v24 = sound::reverb_changed(self);
    }
    if (v24 != 0) {
        int32_t v26 = sound::voice(self);
        int32_t v28 = i32(v26);
        sound::reverb_changed(self) = 0;
        v24 = call_at(i32(v28 + 0x48), 0x2390A0, v26, Num(sound::reverb(self)));
    }
    return ret(v24);
}
DECOMP_PORT(00239020, 0)

// SoundWantsVoice
static void decomp_002390B0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x14);
    int32_t v5 = 0;
    if (v4 != 0 && 0.05f < f32(self + 4)) v5 = 1;
    i32(self + 0x10) = v5;
    if (v5 != 0) v4 = call_at(i32(i32(self + 0x80) + 0x14), 0x239100, self);
    return ret(v4);
}
DECOMP_PORT(002390B0, kDiffNoResult)

// SoundBaseInit
static void decomp_00239110(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    sound::kind(self) = 0x40A020;
    call(f_003A7C70, 0x239140, self + 0x3C, b, 0xC);
    i32(self + 0xC) = -100;
    sound::family(self) = c;
    sound::loudest(self) = 1.0f;
    sound::reverb_changed(self) = 1;
    i8(self + 0x48) = 0;
    sound::voice(self) = 0;
    sound::pitch(self) = 1.0f;
    sound::volume(self) = 1.0f;
    sound::asks_loop(self) = 0;
    sound::holds(self) = 0;
    sound::asks_play(self) = 1;
    sound::asks_end(self) = 0;
    sound::asks_stop(self) = 0;
    sound::pitch_changed(self) = 1;
    sound::volume_changed(self) = 1;
    sound::is_audible(self) = 0;
    sound::is_playing(self) = 0;
    sound::priority(self) = 0.0f;
    sound::rank(self) = 0.0f;
    i32(self + 0x6C) = 0;
    sound::front_back(self) = 0.0f;
    sound::front_back_changed(self) = 1;
    sound::balance(self) = 0.0f;
    sound::balance_changed(self) = 1;
    sound::reverb(self) = 0.0f;
    return ret_f(1.0f, self);
}
DECOMP_PORT(00239110, kDiffFloatRet)

// SoundClassName
static void decomp_002391D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    uint64_t v7 = u64(0x409F38);
    uint64_t v8 = u64(0x409F40);
    u64(frame.sp) = u64(0x409F30);
    u64(frame.sp + 8) = v7;
    u64(frame.sp + 0x10) = v8;
    uint64_t v10 = u64(0x409F50);
    u64(frame.sp + 0x18) = u64(0x409F48);
    u64(frame.sp + 0x20) = v10;
    if (self >= 0xA) {
        v13 = 0x409F58 /* "<invalid>" */;
    } else {
        v13 = i32(frame.sp + self * 4);
    }
    return ret(v13);
}
DECOMP_PORT(002391D0, 0)

// SoundListenerCount
static void decomp_00239258(void) {
    return ret(i32(sound_manager::manager() + 0xC));
}
DECOMP_PORT(00239258, 0)

// SoundMixerFreeMemory
static void decomp_00239268(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_0023C110, 0x239278);
    int32_t v7 = call(f_0023C130, 0x239280, v3);
    return ret(call_at(i32(i32(v7) + 0x38), 0x239294, v7));
}
DECOMP_PORT(00239268, kDiffNoResult)

// SoundMixerUnloadFile
static void decomp_002392A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0023C110, 0x2392B4);
    int32_t v10 = call(f_0023C130, 0x2392BC, v6);
    return ret(call_at(i32(i32(v10) + 0x34), 0x2392D0, v10, self));
}
DECOMP_PORT(002392A0, kDiffNoResult)

// SoundMixerLoadFile
static void decomp_002392E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0023C110, 0x2392FC);
    int32_t v13 = call(f_0023C130, 0x239304, v9);
    return ret(call_at(i32(i32(v13) + 0x30), 0x23931C, v13, self, b));
}
DECOMP_PORT(002392E0, kDiffNoResult)

// SoundMixerHasFile
static void decomp_00239330(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0023C110, 0x239344);
    int32_t v10 = call(f_0023C130, 0x23934C, v6);
    return ret(call_at(i32(i32(v10) + 0x2C), 0x239360, v10, self));
}
DECOMP_PORT(00239330, kDiffNoResult)

// SoundMixerVoicesLeft
static void decomp_00239370(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_0023C110, 0x239380);
    int32_t v7 = call(f_0023C130, 0x239388, v3);
    return ret(call_at(i32(i32(v7) + 0x3C), 0x23939C, v7));
}
DECOMP_PORT(00239370, 0)

// SoundThreadPause
static void decomp_002393A8(void) {
    i32(sound_manager::manager() + 4) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(002393A8, 0)

// SoundThreadGo
static void decomp_002393B8(void) {
    i32(sound_manager::manager() + 4) = 1;
    return ret(0x3D0000);
}
DECOMP_PORT(002393B8, kDiffNoResult)

// SoundIsOn
static void decomp_002393D0(void) {
    return ret(sound_manager::manager() != 0);
}
DECOMP_PORT(002393D0, 0)

// SoundRestart
static void decomp_002393E0(void) {
    Frame frame(0x110);
    return ret(call(f_00331E48, 0x2393F4, 0x409E48 /* "SoundRestart(): nop" */));
}
DECOMP_PORT(002393E0, kDiffNoResult)

// SoundDashDestroy
static void decomp_00239400(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00239458, self, b);
}
DECOMP_PORT(00239400, 0)

// Sound3DSetFar
static void decomp_00239408(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r1 = f32(self + 0x88);
    if (!(x0 == r1)) {
        f32(self + 0x88) = x0;
        i32(self + 0x90) = 1;
    }
    return ret_f(r1, 1);
}
DECOMP_PORT(00239408, kDiffFloatRet)

// Sound3DSetNear
static void decomp_00239430(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r1 = f32(self + 0x84);
    if (!(x0 == r1)) {
        f32(self + 0x84) = x0;
        i32(self + 0x8C) = 1;
    }
    return ret_f(r1, 1);
}
DECOMP_PORT(00239430, kDiffFloatRet)

// SoundDestroy
static void decomp_00239458(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002377B8, self, b);
}
DECOMP_PORT(00239458, 0)

// Sound3DGetFar
static void decomp_00239460(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x88));
}
DECOMP_PORT(00239460, kDiffFloatRet)

// EngineSoundDestroy
static void decomp_00239468(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_002377B8, 0x239488, self, 0);
    if ((b & 1) != 0) {
        call(f_0012FBC0, 0x2394A0, sound_pools::first_free_3d(), self);
        v10 = sound_pools::free_3d_count() - 1;
        sound_pools::free_3d_count() = v10;
        if (v10 == 0) {
            int32_t v23 = sound_pools::first_free_3d();
            if (v23 == 0) {
                sound_pools::first_free_3d() = 0;
            } else {
                v10 = call_at(i32(i32(v23 + 0x20) + 8), 0x2394D0, v23, 3);
                sound_pools::first_free_3d() = 0;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(00239468, 0)

// SoundBaseNothing
static void decomp_002394E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002394E8, 0)

// SoundHasDevice
static void decomp_002394F0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 8) != 0);
}
DECOMP_PORT(002394F0, 0)

// SoundGetRank
static void decomp_00239500(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x20));
}
DECOMP_PORT(00239500, kDiffFloatRet)

// SoundIsAudible
static void decomp_00239508(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x10));
}
DECOMP_PORT(00239508, 0)

// SoundGetName
static void decomp_00239510(void) {
    const int32_t self = arg(0);
    return ret(self + 0x3C);
}
DECOMP_PORT(00239510, 0)

// SoundGetDevice
static void decomp_00239518(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 8));
}
DECOMP_PORT(00239518, 0)

// SoundGetFlag
static void decomp_00239520(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(00239520, 0)

// SoundGetClass
static void decomp_00239528(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x4C));
}
DECOMP_PORT(00239528, 0)

// SoundClearHold
static void decomp_00239530(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x50) = 0;
    return;
}
DECOMP_PORT(00239530, 0)

// SoundSetHold
static void decomp_00239538(void) {
    const int32_t self = arg(0);
    i32(self + 0x50) = 1;
    return ret(1);
}
DECOMP_PORT(00239538, 0)

// SoundSetFlag
static void decomp_00239548(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0xC) = b;
    return;
}
DECOMP_PORT(00239548, 0)

// SoundIsPlaying
static void decomp_00239550(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14));
}
DECOMP_PORT(00239550, 0)

// SoundGetVolume
static void decomp_00239558(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 4));
}
DECOMP_PORT(00239558, kDiffFloatRet)

// SoundGetPriority
static void decomp_00239560(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1C));
}
DECOMP_PORT(00239560, kDiffFloatRet)

// SoundSetLoudest
static void decomp_00239568(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    f32(self + 0x18) = x0;
    return;
}
DECOMP_PORT(00239568, 0)

// SoundSetReverb
static void decomp_00239570(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r1 = f32(self + 0x2C);
    if (!(x0 == r1)) {
        f32(self + 0x2C) = x0;
        i32(self + 0x38) = 1;
    }
    return ret_f(r1, 1);
}
DECOMP_PORT(00239570, kDiffFloatRet)

// SoundSetBalance
static void decomp_00239598(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r1 = f32(self + 0x28);
    if (!(x0 == r1)) {
        f32(self + 0x28) = x0;
        i32(self + 0x34) = 1;
    }
    return ret_f(r1, 1);
}
DECOMP_PORT(00239598, kDiffFloatRet)

// SoundSetFrontBack
static void decomp_002395C0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r1 = f32(self + 0x24);
    if (!(x0 == r1)) {
        f32(self + 0x24) = x0;
        i32(self + 0x30) = 1;
    }
    return ret_f(r1, 1);
}
DECOMP_PORT(002395C0, kDiffFloatRet)

// SoundSetVolume
static void decomp_002395E8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    if (!(x0 == f32(self + 4))) {
        f32(self + 4) = x0;
        i32(self + 0x64) = 1;
    }
    return ret(1);
}
DECOMP_PORT(002395E8, kDiffNoResult)

// SoundSetPitch
static void decomp_00239610(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r1 = f32(self);
    if (!(x0 == r1)) {
        f32(self) = x0;
        i32(self + 0x68) = 1;
    }
    return ret_f(r1, 1);
}
DECOMP_PORT(00239610, kDiffFloatRet)

// SoundAskStop
static void decomp_00239638(void) {
    const int32_t self = arg(0);
    i32(self + 0x58) = 0;
    i32(self + 0x60) = 1;
    return ret(1);
}
DECOMP_PORT(00239638, 0)

// SoundAskLoop
static void decomp_00239648(void) {
    const int32_t self = arg(0);
    i32(self + 0x58) = 0;
    i32(self + 0x54) = 1;
    i32(self + 0x5C) = 1;
    return ret(1);
}
DECOMP_PORT(00239648, 0)

// SoundAskPlay
static void decomp_00239660(void) {
    const int32_t self = arg(0);
    i32(self + 0x58) = 0;
    i32(self + 0x54) = 1;
    i32(self + 0x5C) = 0;
    return ret(1);
}
DECOMP_PORT(00239660, kDiffNoResult)

// SoundAskEnd
static void decomp_00239678(void) {
    const int32_t self = arg(0);
    i32(self + 0x60) = 0;
    i32(self + 0x58) = 1;
    return ret(1);
}
DECOMP_PORT(00239678, 0)

// SoundManagerCreate
static void decomp_00239688(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v116;
    i32(self) = 0;
    sound_manager::sounds(self) = 0;
    sound_manager::sound_count(self) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    i32(self + 0x50) = 0;
    i32(self + 0x54) = 0;
    i32(self + 0x58) = 0;
    i32(self + 0x5C) = 0;
    int32_t v16 = 2;
    for (;;) {
        --v16;
        if (v16 == -1) {
            int32_t v22 = call(f_0012E7D0, 0x23973C, 0x2000, 0x40A040 /* "SoundManager::snd_tab" */);
            sound_manager::sounds(self) = v22;
            if (v22 != 0) {
                sound_manager::mixer(self) = b;
                sound_manager::sound_count(self) = 0;
                i32(0x3D2268) = self;
                call(f_003A5FD0, 0x239768, self + 0x60, 0, 0x100);
                i32(0x49657C) = 0;
                Num r42 = f32(0x49657C);
                f32(0x496578) = 1.0f;
                f32(0x496570) = r42;
                f32(0x496598) = 1.0f;
                i32(0x4965A4) = 0;
                f32(0x496568) = r42;
                i32(0x496580) = 0;
                i32(0x496584) = 0;
                f32(0x496588) = 1.0f;
                i32(0x49658C) = 0;
                i32(0x496590) = 0;
                i32(0x496594) = 0;
                i32(0x49659C) = 0;
                i32(0x4965A0) = 0;
                i32(self + 0xC) = 1;
                f32(0x49656C) = r42;
                sound_manager::plays_all(self) = 0;
                sound_manager::waits(self) = 0;
                sound_manager::stops_answering(self) = 0;
                int32_t v49 = i32(0x40A060 /* "heI" */);
                u64(frame.sp) = u64(0x40A058);
                i32(frame.sp + 8) = v49;
                call(f_0023B3A0, 0x239818, self, frame.sp, 0);
                call(f_0023B3A0, 0x239828, self, frame.sp, 1);
                call(f_0023B3A0, 0x239838, self, frame.sp, 2);
                call(f_0023B3A0, 0x239848, self, frame.sp, 3);
                call(f_003A5FD0, 0x239858, self + 0x568, 0, 8);
                call(f_003A5FD0, 0x239868, self + 0x164, 0, 0x84);
                call(f_003A5FD0, 0x239878, self + 0x570, 0, 0x10);
                i32(self + 0x18) = sound_manager::sounds(self);
                i32(self + 0x20) = sound_manager::sounds(self);
                i32(self + 0x28) = sound_manager::sounds(self);
                i32(self + 0x30) = sound_manager::sounds(self);
                i32(self + 0x38) = sound_manager::sounds(self);
                i32(self + 0x40) = sound_manager::sounds(self);
                i32(self + 0x48) = sound_manager::sounds(self);
                i32(self + 0x50) = sound_manager::sounds(self);
                i32(self + 0x58) = sound_manager::sounds(self);
                sound_manager::thread(self) = 0;
                i32(self + 0x584) = call(f_00335CF0, 0x2398CC);
                call(f_00336EA8, 0x2398DC, 0x23B608, 1);
                call(f_0023B538, 0x2398E4);
                v116 = self;
                if (i32(self) != 0) return ret(v116);
                call(f_00335CD8, 0x239900);
                int32_t v123 = sound_manager::sounds(self);
                i32(self + 0x584) = 0;
                if (v123 != 0) call(f_0012DC38, 0x239914, v123);
                sound_manager::sounds(self) = 0;
            }
            v116 = self;
            return ret(v116);
        }
    }
}
DECOMP_PORT(00239688, 0)

// SoundThreadStep
static void decomp_00239948(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x160);
    if (call_at(i32(i32(v6) + 0x18), 0x23996C, v6) == 0) return tail(frame, f_003A5FD0, 0x3D2270, 0, 8);
    i32(self) = 1;
    return tail(frame, f_003A5E1C, 0x3D2270, 0x40A078, 8);
}
DECOMP_PORT(00239948, 0)

// SoundThreadFlush
static void decomp_002399B8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x160);
    call_at(i32(i32(v4) + 0x24), 0x2399D4, v4);
    return tail(frame, f_003A5FD0, 0x3D2270, 0, 8);
}
DECOMP_PORT(002399B8, 0)

// SoundLock
static void decomp_002399F0(void) {
    return tail(f_00335CE8);
}
DECOMP_PORT(002399F0, kDiffNoResult)

// SoundUnlock
static void decomp_00239A00(void) {
    return tail(f_00335CE0);
}
DECOMP_PORT(00239A00, kDiffNoResult)

// SoundManagerDestroy
static void decomp_00239A10(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v42;
    int32_t v57;
    int32_t v12 = i32(self);
    if (v12 == 0) {
        v42 = b & 1;
    } else {
        call(f_00335CE8, 0x239A58);
        int32_t i = 0;
        call(f_003A5E1C, 0x239A70, 0x3D2270, 0x40A090, 8);
        call(f_00335CE0, 0x239A80);
        call(f_0023B290, 0x239A88, self);
        v42 = b & 1;
        if (sound_manager::sound_count(self) <= 0) {
            v57 = sound_manager::sounds(self);
        } else {
            int32_t v46 = sound_manager::sounds(self);
            for (;;) {
                int32_t v47 = i * 4;
                ++i;
                call(f_00331E48, 0x239AC4, 0x40A098 /* "undestroyed sound: %s" */, i32(v47 + v46) + 0x3C);
                if (i >= sound_manager::sound_count(self)) {
                    v57 = sound_manager::sounds(self);
                    break;
                }
                v46 = sound_manager::sounds(self);
            }
        }
        if (v57 != 0) call(f_0012DC38, 0x239AF8, v57);
        sound_manager::sounds(self) = 0;
        sound_manager::sound_count(self) = 0;
        i32(self) = 0;
        call(f_003A5E1C, 0x239B1C, 0x3D2270, 0x40A088, 8);
        call(f_003A5E1C, 0x239B2C, frame.sp, 0x40A088, 8);
        for (;;) {
            call(f_00335988, 0x239B38, 0x32);
            int32_t v84 = u16(0x3D2272) << 0x10;
            if (v84 != u16(frame.sp + 2) << 0x10 || ((v84 >> 0x10 == -1 || u16(0x3D2274) != u16(frame.sp + 4)) && i32(0x3D2274) != i32(frame.sp + 4))) {
                call(f_00336F98, 0x239B80, 0x23B608);
                v12 = call(f_00335CD8, 0x239B90);
                break;
            }
        }
    }
    if (v42 != 0) v12 = call(f_0012DC30, 0x239BAC, self);
    return ret(v12);
}
DECOMP_PORT(00239A10, kDiffNoResult)

// SoundManagerPump
static void decomp_00239BD8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00337718, 0x239BF0);
    int32_t v14 = v7 - i32(0x4965B0) < 0x11;
    if (v14 == 0) {
        i32(0x4965B0) = v7;
        call(f_00335CE8, 0x239C20);
        if (u16(0x3D2272) != 0) {
            int32_t v32 = frame.sp;
            if (sound_manager::thread(self) == 0) {
                sound_manager::thread(self) = call(f_00335928, 0x239C5C);
                v32 = frame.sp;
            }
            call(f_003A5FD0, 0x239C70, v32, 0, 0x30);
            int32_t v41 = sound_manager::sound_count(self);
            int32_t v44 = i32(self + 0x60);
            i32(frame.sp + 4) = self + 0x64;
            i32(frame.sp + 8) = self + 0x94;
            i32(frame.sp + 0x10) = self + 0xA4;
            i32(frame.sp + 0x14) = self + 0xD4;
            i32(frame.sp + 0x1C) = self + 0xE4;
            i32(frame.sp + 0x20) = self + 0x114;
            int32_t v51 = i32(self + 0xA0);
            int32_t v52 = i32(self + 0xE0);
            int32_t v53 = i32(self + 0x120);
            i32(frame.sp) = v44;
            i32(frame.sp + 0xC) = v51;
            i32(frame.sp + 0x18) = v52;
            i32(frame.sp + 0x24) = v53;
            i32(frame.sp + 0x28) = self + 0x124;
            i32(frame.sp + 0x2C) = self + 0x154;
            int32_t i = 0;
            if (v41 > 0) {
                int32_t v55 = sound_manager::sounds(self);
                for (;;) {
                    int32_t v59 = i * 4 + v55;
                    ++i;
                    call(f_002390B0, 0x239CFC, i32(v59), frame.sp, i32(self + 0xC));
                    if (i >= sound_manager::sound_count(self)) break;
                    v55 = sound_manager::sounds(self);
                }
            }
            call(f_0023A3F8, 0x239D18, self);
            int32_t j = 0;
            call(f_00239F18, 0x239D24, self);
            if (sound_manager::sound_count(self) > 0) {
                int32_t v77 = sound_manager::sounds(self);
                for (;;) {
                    int32_t v81 = j * 4 + v77;
                    ++j;
                    call(f_00237840, 0x239D54, i32(v81), frame.sp, i32(self + 0xC));
                    if (j >= sound_manager::sound_count(self)) break;
                    v77 = sound_manager::sounds(self);
                }
            }
            call(f_0023A328, 0x239D6C, self);
            call(f_00239DE0, 0x239D74, self);
            int32_t v96 = sound_manager::mixer(self);
            call_at(i32(i32(v96) + 0x20), 0x239D88, v96, frame.sp);
            int32_t v104 = sound_manager::asked_file(self);
            if (v104 != 0 && sound_manager::answer(self) == 0) {
                sound_manager::answer(self) = call(f_0023AE10, 0x239DAC, self, v104, sound_manager::asked_class(self));
                sound_manager::is_answered(self) = 1;
            }
            v14 = call(f_00335CE0, 0x239DC8);
        } else {
            v14 = call(f_00335CE0, 0x239C44);
        }
    }
    return ret(v14);
}
DECOMP_PORT(00239BD8, 0)

// SoundManagerAnswer
static void decomp_00239DE0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v43;
    int32_t v44;
    int32_t v10 = sound_manager::stops_answering(self);
    if (v10 != 0) {
        v44 = sound_manager::replaced_count(self);
    } else {
        v10 = sound_manager::dying_count(self);
        int32_t i = 0;
        if (v10 > 0) {
            int32_t v13 = i * 4;
            for (;;) {
                int32_t v14 = self + v13 + 0x164;
                int32_t v16 = i32(i32(v14) + 8);
                if (call_at(i32(i32(v16) + 0x20), 0x239E3C, v16) != 3) {
                    v43 = sound_manager::dying_count(self);
                } else {
                    int32_t v24 = i32(v14);
                    if (v24 == 0) {
                        v32 = sound_manager::dying_count(self);
                    } else {
                        call_at(i32(i32(v24 + 0x80) + 8), 0x239E64, v24, 3);
                        v32 = sound_manager::dying_count(self);
                    }
                    i32(v14) = 0;
                    sound_manager::dying_count(self) = v32 - 1;
                    call(f_003A5ECC, 0x239E90, self + v13 + 0x164, self + v13 + 0x168, (v32 - 1 - i) * 4);
                    v43 = sound_manager::dying_count(self);
                }
                ++i;
                v10 = i < v43;
                v13 = i * 4;
                if (v10 == 0) break;
            }
        }
#ifndef DECOMP_PARITY_TEST
        for (size_t oi = 0; oi < g_dying_sounds_overflow.size(); ) {
            const int32_t snd = g_dying_sounds_overflow[oi];
            const int32_t v16 = snd ? i32(snd + 8) : 0;
            if (!v16 || call_at(i32(i32(v16) + 0x20), 0x239E3C, v16) == 3) {
                if (snd != 0) call_at(i32(i32(snd + 0x80) + 8), 0x239E64, snd, 3);
                g_dying_sounds_overflow.erase(g_dying_sounds_overflow.begin() + static_cast<std::ptrdiff_t>(oi));
            } else {
                ++oi;
            }
        }
#endif
        v44 = sound_manager::replaced_count(self);
    }
    int32_t v45 = 0;
    if (v44 > 0) {
        for (;;) {
            int32_t v48 = self + v45 * 4 + 0x568;
            int32_t v49 = i32(v48);
            if (v49 == 0) {
                ++v45;
            } else {
                call_at(i32(i32(v49) + 8), 0x239EDC, v49, 3);
                v44 = sound_manager::replaced_count(self);
                ++v45;
            }
            v10 = v45 < v44;
            i32(v48) = 0;
            if (v10 == 0) break;
        }
    }
    sound_manager::replaced_count(self) = 0;
    return ret(v10);
}
DECOMP_PORT(00239DE0, kDiffNoResult)

// SoundManagerPickVoices
static void decomp_00239F18(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    int32_t v128;
    int32_t v129;
    int32_t j;
    int32_t v131;
    int32_t v132;
    int32_t v133;
    int32_t v135;
    int32_t v137;
    int32_t v10;
    int32_t v138;
    int32_t v139;
    int32_t v147;
    int32_t v148;
    int32_t v153;
    uint64_t v27;
    uint64_t v28;
    int32_t v30;
    int32_t v32;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v41;
    int32_t v45;
    int32_t v46;
    int32_t v48;
    int32_t i;
    int32_t v50;
    int32_t v52;
    int32_t v59;
    int32_t v64;
    int32_t v77;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v82;
    int32_t v83;
    int32_t v84;
    int32_t v85;
    int32_t v87;
    int32_t v90;
    int32_t v95;
    int32_t v96;
    int32_t v97;
    int32_t v98;
    int32_t v100;
    int32_t v103;
    int32_t v108;
    int32_t v110;
    int32_t v111;
    int32_t v113;
    int32_t v116;
    int32_t v121;
    int32_t v123;
    int32_t v124;
    int32_t v126;
    v10 = call(f_0023BFE0, 0x239F3C);
    v27 = u64(0x40A0B8);
    v28 = u64(0x40A0C0);
    u64(frame.sp) = u64(0x40A0B0);
    u64(frame.sp + 8) = v27;
    u64(frame.sp + 0x10) = v28;
    v30 = i32(0x40A0D0);
    u64(frame.sp + 0x18) = u64(0x40A0C8);
    i32(frame.sp + 0x20) = v30;
    v32 = i32(v10 * 0x2C + 0x40A200);
    call(f_003A5FD0, 0x239FBC, frame.sp + 0x30, 0, 0x24);
    v36 = 0;
    if (v32 <= 0) {
        v38 = frame.sp + 0x60;
        v64 = v38;
    } else {
        v37 = sound_manager::plays_all(self);
        v38 = frame.sp + 0x60;
        v41 = v36 * 4;
        for (;;) {
            i32(frame.sp + v41 + 0x30) = 0;
            if (v37 != 0) {
                v45 = v36 + 1;
                if (i32(frame.sp + v41) != 0) goto L23A05C;
            }
            v46 = v36 * 8;
            v48 = i32(self + v46 + 0x1C);
            i = 0;
            if (v48 <= 0) {
                v45 = v36 + 1;
            } else {
                v50 = v36 + 1;
                v52 = self + v46 + 0x18;
                for (;;) {
                    v59 = frame.sp + v41 + 0x30;
                    if (i32(i32(i * 4 + i32(v52)) + 0x10) != 0) i32(v59) = i32(v59) + 1;
                    ++i;
                    v52 = self + v46 + 0x18;
                    if (i >= v48) {
                        v36 = v50;
                        goto L23A060;
                    }
                }
            }
L23A05C:
            v36 = v45;
L23A060:
            v41 = v36 * 4;
            if (v36 >= 9) {
                v64 = v38;
                break;
            }
        }
    }
    call(f_003A5FD0, 0x23A088, v64, 0, 0x24);
    v77 = v38;
    for (;;) {
        v79 = 1;
        v80 = 0;
        if (v32 <= 0) break;
        v81 = v77;
        v82 = v10 * 0x2C + 0x40A204;
        v83 = frame.sp + 0x30;
        v84 = i32(v83);
        for (;;) {
            if (v84 != 0) {
                v85 = i32(v82);
                v87 = v32 < v85 ? v32 : v85;
                if (v87 >= v84) {
                    i32(v81) = i32(v81) + v84;
                    v95 = i32(v83);
                    i32(v83) = 0;
                    v32 -= v95;
                } else {
                    v32 -= v87;
                    v79 = 0;
                    v90 = i32(v81) + v87;
                    i32(v81) = v90;
                    i32(v83) = i32(v83) - v90;
                }
            }
            v96 = v80 + 1;
            if (v32 > 0) {
                v97 = i32(v83 + 4);
                if (v97 != 0) {
                    v98 = i32(v82 + 4);
                    v100 = v32 < v98 ? v32 : v98;
                    if (v100 >= v97) {
                        i32(v81 + 4) = i32(v81 + 4) + v97;
                        v108 = i32(v83 + 4);
                        i32(v83 + 4) = 0;
                        v32 -= v108;
                    } else {
                        v32 -= v100;
                        v79 = 0;
                        v103 = i32(v81 + 4) + v100;
                        i32(v81 + 4) = v103;
                        i32(v83 + 4) = i32(v83 + 4) - v103;
                    }
                }
                if (v32 > 0) {
                    v110 = i32(v83 + 8);
                    if (v110 == 0) {
                        v81 += 0xC;
                    } else {
                        v111 = i32(v82 + 8);
                        v113 = v32 < v111 ? v32 : v111;
                        if (v113 >= v110) {
                            i32(v81 + 8) = i32(v81 + 8) + v110;
                            v121 = i32(v83 + 8);
                            i32(v83 + 8) = 0;
                            v32 -= v121;
                        } else {
                            v32 -= v113;
                            v79 = 0;
                            v116 = i32(v81 + 8) + v113;
                            i32(v81 + 8) = v116;
                            i32(v83 + 8) = i32(v83 + 8) - v116;
                        }
                        v81 += 0xC;
                    }
                    v82 += 0xC;
                    v83 += 0xC;
                    v80 = v96 + 2;
                    if (v32 > 0 && v80 < 9) {
                        v84 = i32(v83);
                        continue;
                    }
                }
            }
            if (v79 != 0) goto L23A218;
            if (v32 > 0) break;
            v123 = v38;
            goto L23A21C;
        }
    }
L23A218:
    v123 = v38;
L23A21C:
    v124 = 0;
    v126 = 0;
    for (;;) {
        v128 = self + v126 + 0x18;
        v129 = i32(v128 + 4);
        j = 0;
        if (v129 <= 0) {
            ++v124;
        } else {
            v131 = i32(v128);
            v132 = v124 + 1;
            v133 = j * 4;
            for (;;) {
                v135 = i32(v133 + v131);
                v137 = v124 * 4;
                if (i32(v135 + 0x10) != 0) {
                    v138 = v123 + v137;
                    v139 = i32(v138);
                    if (v139 != 0) {
                        i32(v135 + 0x50) = 0;
                        i32(v138) = v139 - 1;
                        goto L23A27C;
                    }
                }
                i32(v135 + 0x50) = 1;
L23A27C:
                ++j;
                v133 = j * 4;
                if (j >= v129) {
                    v124 = v132;
                    break;
                }
            }
        }
        v126 = v124 * 8;
        if (v124 >= 9) {
            v147 = 0 - v32;
            if (v32 > 0) {
                v148 = v147 & 3;
                if (v148 == 0) {
                    v153 = v32 - 4;
L23A2EC:
                    for (;;) {
                        if (v153 > 0) break;
                        return ret(v147);
                    }
                } else {
                    v147 = 1;
                    if (v148 < 3) {
                        v147 = v147 < v148;
                        v32 = (v147 == 0 ? v32 - 1 : v32) - 1;
                    }
                    v153 = v32 - 1;
                    if (v153 <= 0) return ret(v147);
                }
                v153 -= 4;
                goto L23A2EC;
            }
            return ret(v147);
        }
    }
}
DECOMP_PORT(00239F18, kDiffNoResult)

// SoundManagerCheckCount
static void decomp_0023A328(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v12 = call(f_0023BFE0, 0x23A354);
    int32_t v15 = 0;
    int32_t v22 = i32(v12 * 0x2C + 0x40A200);
    if (sound_manager::sound_count(self) > 0) {
        for (;;) {
            int32_t v27 = i32(i32(i * 4 + sound_manager::sounds(self)) + 8);
            int32_t v28 = i32(v27);
            ++i;
            v15 = call_at(i32(v28 + 0x20), 0x23A394, v27, v28) == 1 ? v15 + 1 : v15;
            if (i >= sound_manager::sound_count(self)) break;
        }
    }
    int32_t v38 = v22 < v15;
    if (v38 == 0) return ret(v38);
    return tail(frame, f_00331DF0, 0x40A0D8 /* "Hey I suck!  playing > max_sounds (%d > %d)" */, v15, v22);
}
DECOMP_PORT(0023A328, kDiffNoResult)

// SoundManagerSortClasses
static void decomp_0023A3F8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v4;
    int32_t v81;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v26;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v38;
    int32_t v39;
    int32_t v42;
    int32_t v43;
    int32_t v46;
    int32_t v50;
    int32_t v53;
    int32_t v60;
    v4 = 0;
    i32(frame.sp) = self;
    for (;;) {
        if (v4 != 0 && v4 != 1 && v4 != 2 && v4 != 7) {
            v21 = i32(frame.sp);
            v22 = v4 * 8;
            v23 = 1;
            v26 = i32(v22 + v21 + 0x1C);
            v28 = i32(v22 + v21 + 0x18);
            if (1 < v26) {
                v29 = v4 + 1;
                for (;;) {
                    v30 = v23 * 4;
                    v31 = v23;
                    v33 = i32(v30 + v28);
                    if (v23 <= 0) {
                        v35 = v30;
                        v34 = v23 + 1;
                    } else {
                        v34 = v23 + 1;
                        for (;;) {
                            v35 = v31 * 4;
                            v38 = v35;
                            v39 = i32(v35 + v28 - 4);
                            v42 = 1;
                            if (!(f32(v39 + 0x88) < f32(v33 + 0x88))) v42 = 0;
                            v43 = i32(v33 + 0x4C);
                            v46 = v42;
                            if (v43 == i32(v39 + 0x4C)) {
                                if ((uint32_t)(v43 - 3) < (uint32_t)2) {
                                    i32(frame.sp + 0x10) = v26;
                                    v50 = call(f_001D3F98, 0x23A4E4, 0);
                                    v53 = i32(v39 + 0xC);
                                    v26 = i32(frame.sp + 0x10);
                                    if (i32(v33 + 0xC) != v50) {
                                        v46 = 0;
                                        if (v53 == v50 || v42 == 0) goto L23A520;
                                    }
                                    v60 = v38 + v28;
                                    goto L23A528;
                                }
                                v46 = v42;
                            }
L23A520:
                            v60 = v38 + v28;
                            if (v46 == 0) break;
L23A528:
                            --v31;
                            i32(v60) = i32(v60 - 4);
                            if (v31 <= 0) {
                                v35 = v31 * 4;
                                break;
                            }
                        }
                    }
                    v23 = v34;
                    i32(v35 + v28) = v33;
                    if (v23 >= v26) {
                        v4 = v29;
                        goto L23A5A0;
                    }
                }
            }
        }
        ++v4;
L23A5A0:
        for (;;) {
            v65 = v4 < 9;
            if (v65 == 0) return ret(v65);
            if ((uint32_t)v4 < (uint32_t)9) break;
            v81 = call(f_002391D0, 0x23A574, v4);
            call(f_00331DF0, 0x23A590, 0x40A108 /* "%s/%d: Invalid soundclass! (%s)" */, 0x40A128 /* "soundmgr.cpp" */, 0x30C, v81);
            ++v4;
        }
    }
}
DECOMP_PORT(0023A3F8, kDiffNoResult)

// SoundManagerRemove
static void decomp_0023A5E0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v37;
    int32_t v43;
    int32_t v62;
    call(f_00335CE8, 0x23A618);
    int32_t v19 = i32(b + 0x4C);
    int32_t v21 = v19 * 8;
    int32_t v24 = i32(self + v21 + 0x18);
    call(f_003A5ECC, 0x23A64C, v24 + 4, v24, (sound_manager::sound_count(self) - ((v24 - sound_manager::sounds(self)) >> 2)) * 4);
    int32_t v34 = v19 + 1;
    if (v34 >= 9) {
        v37 = self + 0x1C;
        v43 = v37 + v21;
    } else {
        v37 = self + 0x1C;
        for (;;) {
            int32_t v39 = self + v34 * 8 + 0x18;
            ++v34;
            i32(v39) = i32(v39) + 4;
            if (v34 >= 9) {
                v43 = v37 + v21;
                break;
            }
        }
    }
    int32_t i = 1;
    int32_t v47 = i32(self + v21 + 0x18);
    i32(v43) = i32(v43) + 1;
    i32(v47) = b;
    int32_t v49 = sound_manager::sound_count(self);
    sound_manager::sound_count(self) = v49 + 1;
    if (1 < v49 + 1) {
        for (;;) {
            ++i;
            if (i >= v49 + 1) break;
        }
    }
    int32_t v53 = v37;
    int32_t v54 = 0;
    int32_t v55 = 0;
    for (;;) {
        int32_t j = 0;
        if (i32(v53 + v55) <= 0) {
            ++v54;
            v62 = v54 < 9;
        } else {
            ++v54;
            for (;;) {
                ++j;
                if (j >= i32(v53 + v55)) {
                    v62 = v54 < 9;
                    break;
                }
            }
        }
        v55 = v54 * 8;
        if (v62 == 0) return tail(frame, f_00335CE0);
    }
}
DECOMP_PORT(0023A5E0, kDiffNoResult)

// SoundManagerRemoveFlat
static void decomp_0023A760(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0023A5E0, self, b);
}
DECOMP_PORT(0023A760, kDiffNoResult)

// SoundManagerRemove3D
static void decomp_0023A768(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0023A5E0, self, b);
}
DECOMP_PORT(0023A768, kDiffNoResult)

// SoundManager_Remove
static void decomp_0023A770(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v35;
    int32_t v38;
    call(f_00335CE8, 0x23A79C);
    int32_t v16 = i32(b + 0x4C);
    int32_t v18 = 0;
    int32_t v19 = v16 * 8;
    int32_t i = 0;
    if (i32(self + v19 + 0x1C) <= 0) {
        v38 = v16 * 8;
    } else {
        int32_t v26 = i32(self + v19 + 0x18);
        if (i32(v26) != b) {
            int32_t v29 = self + v19 + 0x1C;
            for (;;) {
                ++i;
                if (i >= i32(v29)) break;
                v35 = i * 4 + i32(self + v19 + 0x18);
                v29 = self + v19 + 0x1C;
                if (i32(v35) == b) {
                    v18 = v35;
                    break;
                }
            }
        } else {
            v18 = v26;
        }
        v38 = v16 * 8;
        if (v18 != 0) {
            int32_t v40 = self + v38 + 0x1C;
            sound_manager::sound_count(self) = sound_manager::sound_count(self) - 1;
            int32_t v44 = v18 - sound_manager::sounds(self);
            i32(v40) = i32(v40) - 1;
            call(f_003A5ECC, 0x23A85C, v18, v18 + 4, (sound_manager::sound_count(self) - (v44 >> 2)) * 4);
            int32_t v55 = v16 + 1;
            if (v55 >= 9) return tail(frame, f_00335CE0);
            for (;;) {
                int32_t v59 = self + v55 * 8 + 0x18;
                ++v55;
                i32(v59) = i32(v59) - 4;
                if (v55 >= 9) return tail(frame, f_00335CE0);
            }
        }
    }
    call(f_00331DF0, 0x23A8A8, 0x40A168 /* "SoundManager::Remove(): Can't find sound (%s)." */, b + 0x3C, v38);
    return tail(frame, f_00335CE0);
}
DECOMP_PORT(0023A770, kDiffNoResult)

// SoundManager_DestroyWhenStopped
static void decomp_0023A8D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00335CE8, 0x23A8F8);
    int32_t v15 = sound_manager::dying_count(self);
    if ((uint32_t)v15 >= (uint32_t)sound_manager::kInlineDyingCap) {
#ifdef DECOMP_PARITY_TEST
        call(f_00331DF0, 0x23A928, 0x40A198 /* "SoundManager::DestroyWhenStopped: increase N" */);
#else
        g_dying_sounds_overflow.push_back(b);
#endif
    } else {
        i32(self + v15 * 4 + 0x164) = b;
        sound_manager::dying_count(self) = v15 + 1;
    }
    return tail(frame, f_00335CE0);
}
DECOMP_PORT(0023A8D0, 0)

// SoundManagerAsk3D
static void decomp_0023A948(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v65;
    int32_t v14;
    int32_t v19;
    int32_t v84;
    int32_t v23;
    int32_t v25;
    int32_t v29;
    int32_t v34;
    int32_t v35;
    int32_t v42;
    int32_t v46;
    int32_t v47;
    int32_t v50;
    v14 = call(f_00335928, 0x23A974);
    if (v14 != sound_manager::thread(self)) {
        sound_manager::asked_class(self) = c;
        sound_manager::asked_file(self) = b;
        sound_manager::is_answered(self) = 0;
        for (;;) {
            call(f_00335988, 0x23AA98, 0x19);
            if (sound_manager::is_answered(self) != 0) {
                v84 = sound_manager::answer(self);
                call(f_00335CE8, 0x23AAB4);
                sound_manager::asked_file(self) = 0;
                sound_manager::answer(self) = 0;
                call(f_00335CE0, 0x23AACC);
                v42 = v84;
                break;
            }
        }
    } else {
        v19 = 0;
        if (c >= 3) {
            v19 = 1;
            if (c >= 7) {
                v19 = 0;
                if (c == 8) v19 = 1;
            }
        }
        v23 = 0;
        if (c < 2) v23 = c >= 0;
        v25 = sound_manager::mixer(self);
        v29 = call_at(i32(i32(v25) + 0x10), 0x23A9D0, v25);
        if (i32(v29) == 0) {
            v34 = i32(v29 + 4);
        } else {
            if (v19 == 0) {
                v35 = sound_manager::mixer(self);
                v42 = call_at(i32(i32(v35) + 0x1C), 0x23AA80, v35, b, 2, v23);
                return ret(v42);
            }
            v34 = i32(v29 + 4);
        }
        if (v34 == 0) {
            v47 = i32(v29 + 8);
        } else {
            v46 = 0;
            if (v19 != 0) goto L23AA0C;
            v47 = i32(v29 + 8);
        }
        v46 = v47 != 0 ? 1 : 2;
L23AA0C:
        v50 = sound_manager::mixer(self);
        v42 = call_at(i32(i32(v50) + 0x1C), 0x23AA28, v50, b, v46, v23);
        if (v46 == 0 && v42 == 0) {
            call(f_00331E48, 0x23AA44, 0x40A1C8 /* "Creating 3d sound failed.  Supposed to be impossible." */);
            v65 = sound_manager::mixer(self);
            v42 = call_at(i32(i32(v65) + 0x1C), 0x23AA60, v65, b, 1, v23);
        }
    }
    return ret(v42);
}
DECOMP_PORT(0023A948, 0)

// SoundManagerAskFlat
static void decomp_0023AAF0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v65;
    int32_t v14;
    int32_t v19;
    int32_t v84;
    int32_t v23;
    int32_t v25;
    int32_t v29;
    int32_t v34;
    int32_t v35;
    int32_t v42;
    int32_t v46;
    int32_t v47;
    int32_t v50;
    v14 = call(f_00335928, 0x23AB1C);
    if (v14 != sound_manager::thread(self)) {
        sound_manager::asked_class(self) = c;
        sound_manager::asked_file(self) = b;
        sound_manager::is_answered(self) = 0;
        for (;;) {
            call(f_00335988, 0x23AC40, 0x19);
            if (sound_manager::is_answered(self) != 0) {
                v84 = sound_manager::answer(self);
                call(f_00335CE8, 0x23AC5C);
                sound_manager::asked_file(self) = 0;
                sound_manager::answer(self) = 0;
                call(f_00335CE0, 0x23AC74);
                v42 = v84;
                break;
            }
        }
    } else {
        v19 = 0;
        if (c >= 3) {
            v19 = 1;
            if (c >= 7) {
                v19 = 0;
                if (c == 8) v19 = 1;
            }
        }
        v23 = 0;
        if (c < 2) v23 = c >= 0;
        v25 = sound_manager::mixer(self);
        v29 = call_at(i32(i32(v25) + 0x10), 0x23AB78, v25);
        if (i32(v29) == 0) {
            v34 = i32(v29 + 4);
        } else {
            if (v19 == 0) {
                v35 = sound_manager::mixer(self);
                v42 = call_at(i32(i32(v35) + 0x1C), 0x23AC28, v35, b, 2, v23);
                return ret(v42);
            }
            v34 = i32(v29 + 4);
        }
        if (v34 == 0) {
            v47 = i32(v29 + 8);
        } else {
            v46 = 0;
            if (v19 != 0) goto L23ABB4;
            v47 = i32(v29 + 8);
        }
        v46 = v47 != 0 ? 1 : 2;
L23ABB4:
        v50 = sound_manager::mixer(self);
        v42 = call_at(i32(i32(v50) + 0x1C), 0x23ABD0, v50, b, v46, v23);
        if (v46 == 0 && v42 == 0) {
            call(f_00331E48, 0x23ABEC, 0x40A1C8 /* "Creating 3d sound failed.  Supposed to be impossible." */);
            v65 = sound_manager::mixer(self);
            v42 = call_at(i32(i32(v65) + 0x1C), 0x23AC08, v65, b, 1, v23);
        }
    }
    return ret(v42);
}
DECOMP_PORT(0023AAF0, 0)

// SoundStaticInit2
static void decomp_0023AC98(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x23ACAC, 0x4965A8));
}
DECOMP_PORT(0023AC98, 0)

// SoundManagerAskFree
static void decomp_0023ACB8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00335928, 0x23ACD8);
    if (v10 != sound_manager::thread(self)) {
        if (sound_manager::replaced_count(self) == 1) {
            for (;;) {
                call(f_00335988, 0x23AD20, 0x32);
                if (sound_manager::replaced_count(self) != 1) break;
            }
        }
        call(f_00335CE8, 0x23AD48);
        int32_t v40 = sound_manager::replaced_count(self);
        i32(self + v40 * 4 + 0x568) = b;
        sound_manager::replaced_count(self) = v40 + 1;
        call(f_00335CE0, 0x23AD70);
        for (;;) {
            call(f_00335988, 0x23AD78, 0x32);
            v10 = sound_manager::replaced_count(self);
            if (v10 == 0) break;
        }
    } else if (b != 0) v10 = call_at(i32(i32(b) + 8), 0x23AD00, b, 3);
    return ret(v10);
}
DECOMP_PORT(0023ACB8, kDiffNoResult)

// SoundManagerAskWait
static void decomp_0023AD98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    sound_manager::asked_class(self) = c;
    sound_manager::asked_file(self) = b;
    sound_manager::is_answered(self) = 0;
    for (;;) {
        call(f_00335988, 0x23ADC0, 0x19);
        if (sound_manager::is_answered(self) != 0) {
            int32_t v17 = sound_manager::answer(self);
            call(f_00335CE8, 0x23ADDC);
            sound_manager::asked_file(self) = 0;
            sound_manager::answer(self) = 0;
            call(f_00335CE0, 0x23ADF4);
            return ret(v17);
        }
    }
}
DECOMP_PORT(0023AD98, 0)

// SoundManagerMakeDevice
static void decomp_0023AE10(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v36;
    int32_t v41;
    int32_t v42;
    int32_t v45;
    int32_t v14;
    int32_t v60;
    int32_t v17;
    int32_t v19;
    int32_t v23;
    int32_t v28;
    int32_t v29;
    if (c < 3) {
        v14 = 0;
    } else {
        v14 = 1;
        if (c >= 7) {
            v14 = 0;
            if (c == 8) v14 = 1;
        }
    }
    v17 = 0;
    if (c < 2) v17 = c >= 0;
    v19 = sound_manager::mixer(self);
    v23 = call_at(i32(i32(v19) + 0x10), 0x23AE84, v19, b, c);
    if (i32(v23) == 0) {
        v28 = i32(v23 + 4);
    } else {
        if (v14 == 0) {
            v29 = sound_manager::mixer(self);
            v36 = call_at(i32(i32(v29) + 0x1C), 0x23AF34, v29, b, 2, v17);
            return ret(v36);
        }
        v28 = i32(v23 + 4);
    }
    if (v28 == 0) {
        v42 = i32(v23 + 8);
    } else {
        v41 = 0;
        if (v14 != 0) goto L23AEC0;
        v42 = i32(v23 + 8);
    }
    v41 = v42 != 0 ? 1 : 2;
L23AEC0:
    v45 = sound_manager::mixer(self);
    v36 = call_at(i32(i32(v45) + 0x1C), 0x23AEDC, v45, b, v41, v17);
    if (v41 == 0 && v36 == 0) {
        call(f_00331E48, 0x23AEF8, 0x40A1C8 /* "Creating 3d sound failed.  Supposed to be impossible." */);
        v60 = sound_manager::mixer(self);
        v36 = call_at(i32(i32(v60) + 0x1C), 0x23AF14, v60, b, 1, v17);
    }
    return ret(v36);
}
DECOMP_PORT(0023AE10, 0)

// SoundManagerPause
static void decomp_0023AF50(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v10 = 0;
    sound_manager::stops_answering(self) = 1;
    int32_t v13 = call(f_00335988, 0x23AF80, 0x32);
    int32_t v16 = sound_manager::dying_count(self);
    if (v16 > 0) {
        for (;;) {
            int32_t v19 = self + v10 * 4 + 0x164;
            int32_t v20 = i32(v19);
            if (v20 == 0) {
                ++v10;
            } else {
                call_at(i32(i32(v20 + 0x80) + 8), 0x23AFB4, v20, 3);
                v16 = sound_manager::dying_count(self);
                ++v10;
            }
            v13 = v10 < v16;
            i32(v19) = 0;
            if (v13 == 0) break;
        }
    }
    sound_manager::dying_count(self) = 0;
#ifndef DECOMP_PARITY_TEST
    for (int32_t snd : g_dying_sounds_overflow) {
        if (snd != 0) call_at(i32(i32(snd + 0x80) + 8), 0x23AFB4, snd, 3);
    }
    g_dying_sounds_overflow.clear();
#endif
    sound_manager::stops_answering(self) = 0;
    return ret(v13);
}
DECOMP_PORT(0023AF50, kDiffNoResult)

// SoundClassIs3D
static void decomp_0023AFF0(void) {
    const int32_t b = arg(1);
    if (b >= 3 && (b < 7 || b == 8)) return ret(1);
    return ret(0);
}
DECOMP_PORT(0023AFF0, 0)

// SoundManagerLoudest
static void decomp_0023B020(void) {
    const int32_t self = arg(0);
    int32_t v6;
    int32_t v15;
    int32_t v1 = sound_manager::sound_count(self);
    int32_t i = 1;
    if (1 >= v1) {
        v6 = self + 0x1C;
    } else {
        for (;;) {
            ++i;
            if (i >= v1) {
                v6 = self + 0x1C;
                break;
            }
        }
    }
    int32_t v7 = 0;
    int32_t v8 = 0;
    for (;;) {
        int32_t j = 0;
        if (i32(v6 + v8) <= 0) {
            ++v7;
            v15 = v7 < 9;
        } else {
            ++v7;
            for (;;) {
                ++j;
                if (j >= i32(v6 + v8)) {
                    v15 = v7 < 9;
                    break;
                }
            }
        }
        v8 = v7 * 8;
        if (v15 == 0) return ret(v15);
    }
}
DECOMP_PORT(0023B020, 0)

// SoundHeapSink
static void decomp_0023B0C0(void) {
    Frame frame(0xA0);
    const int32_t b = arg(1);
    int32_t v2;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v25;
    int32_t v26;
    int32_t v29;
    int32_t v30;
    int32_t v33;
    int32_t v38;
    int32_t v41;
    int32_t v48;
    int32_t v51;
    v2 = 1;
    v14 = i32(b + 4);
    v15 = 1 < v14;
    v16 = i32(b);
    if (v15 != 0) {
        v18 = v2;
        v20 = i32(v2 * 4 + v16);
L23B114:
        for (;;) {
            v21 = v2 + 1;
            for (;;) {
                v22 = v18 * 4;
                v25 = v22;
                v26 = i32(v22 + v16 - 4);
                v29 = 1;
                if (!(f32(v26 + 0x88) < f32(v20 + 0x88))) v29 = 0;
                v30 = i32(v20 + 0x4C);
                v33 = v29;
                if (v30 == i32(v26 + 0x4C)) {
                    v33 = v29;
                    if ((uint32_t)(v30 - 3) < (uint32_t)2) {
                        v38 = call(f_001D3F98, 0x23B16C, 0);
                        v41 = i32(v26 + 0xC);
                        if (i32(v20 + 0xC) != v38) {
                            v33 = 0;
                            if (v41 == v38 || v29 == 0) goto L23B19C;
                        }
                        v48 = v25 + v16;
                        goto L23B1A4;
                    }
                }
L23B19C:
                v48 = v25 + v16;
                if (v33 == 0) goto L23B1C4;
L23B1A4:
                --v18;
                i32(v48) = i32(v48 - 4);
                if (v18 > 0) continue;
                v22 = v18 * 4;
L23B1C4:
                for (;;) {
                    v2 = v21;
                    v15 = v2 < v14;
                    i32(v22 + v16) = v20;
                    if (v15 == 0) return ret(v15);
                    v51 = v2 * 4;
                    v18 = v2;
                    v20 = i32(v51 + v16);
                    if (v2 > 0) goto L23B114;
                    v22 = v51;
                    v21 = v2 + 1;
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(0023B0C0, 0)

// SoundManagerFreeWaiting
static void decomp_0023B208(void) {
    Frame frame(0x50);
    int32_t v22 = result();
    const int32_t self = arg(0);
    int32_t v9 = sound_manager::replaced_count(self);
    int32_t v10 = 0;
    if (v9 > 0) {
        for (;;) {
            int32_t v13 = self + v10 * 4 + 0x568;
            int32_t v14 = i32(v13);
            if (v14 == 0) {
                ++v10;
            } else {
                call_at(i32(i32(v14) + 8), 0x23B25C, v14, 3);
                v9 = sound_manager::replaced_count(self);
                ++v10;
            }
            v22 = v10 < v9;
            i32(v13) = 0;
            if (v22 == 0) break;
        }
    }
    sound_manager::replaced_count(self) = 0;
    return ret(v22);
}
DECOMP_PORT(0023B208, 0)

// SoundManagerResume
static void decomp_0023B290(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v10 = 0;
    sound_manager::stops_answering(self) = 1;
    int32_t v13 = call(f_00335988, 0x23B2C0, 0x32);
    int32_t v16 = sound_manager::dying_count(self);
    if (v16 > 0) {
        for (;;) {
            int32_t v19 = self + v10 * 4 + 0x164;
            int32_t v20 = i32(v19);
            if (v20 == 0) {
                ++v10;
            } else {
                call_at(i32(i32(v20 + 0x80) + 8), 0x23B2F4, v20, 3);
                v16 = sound_manager::dying_count(self);
                ++v10;
            }
            v13 = v10 < v16;
            i32(v19) = 0;
            if (v13 == 0) break;
        }
    }
    sound_manager::dying_count(self) = 0;
#ifndef DECOMP_PARITY_TEST
    for (int32_t snd : g_dying_sounds_overflow) {
        if (snd != 0) call_at(i32(i32(snd + 0x80) + 8), 0x23B2F4, snd, 3);
    }
    g_dying_sounds_overflow.clear();
#endif
    sound_manager::stops_answering(self) = 0;
    return ret(v13);
}
DECOMP_PORT(0023B290, kDiffNoResult)

// SoundOrderByPriority
static void decomp_0023B330(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r5 = f32(i32(b) + 0x1C);
    int32_t v7 = 1;
    if (r5 < f32(i32(self) + 0x1C)) v7 = -1;
    return ret_f(r5, v7);
}
DECOMP_PORT(0023B330, kDiffFloatRet)

// SoundManagerWaitStep
static void decomp_0023B360(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v12;
    sound_manager::waits(self) = 1;
    for (;;) {
        call(f_00335988, 0x23B380, 0x32);
        v12 = sound_manager::waits(self);
        if (v12 == 0) return ret(v12);
    }
}
DECOMP_PORT(0023B360, kDiffNoResult)

// SoundManagerSetListeners
static void decomp_0023B398(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0xC) = b;
    return;
}
DECOMP_PORT(0023B398, kDiffNoResult)

// SoundManagerSetListener
static void decomp_0023B3A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v5 = i32(b + 4);
    int32_t v7 = self + c * 0x40 + 0x60;
    i32(v7) = i32(b);
    uint64_t v9 = u64(v5 + 8);
    uint64_t v10 = u64(v5 + 0x10);
    uint64_t v11 = u64(v5 + 0x18);
    u64(v7 + 4) = u64(v5);
    u64(v7 + 0xC) = v9;
    u64(v7 + 0x14) = v10;
    u64(v7 + 0x1C) = v11;
    uint64_t v13 = u64(v5 + 0x28);
    u64(v7 + 0x24) = u64(v5 + 0x20);
    u64(v7 + 0x2C) = v13;
    int32_t v14 = i32(b + 8);
    int32_t v16 = i32(v14 + 8);
    u64(v7 + 0x34) = u64(v14);
    i32(v7 + 0x3C) = v16;
    return ret(v14);
}
DECOMP_PORT(0023B3A0, kDiffNoResult)

// SoundManagerHas
static void decomp_0023B440(void) {
    int32_t v4 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = sound_manager::sound_count(self);
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v3 = sound_manager::sounds(self);
        v4 = i * 4;
        for (;;) {
            int32_t v6 = i32(v4 + v3);
            ++i;
            if (i32(v6 + 0xC) == b) {
                i32(v6 + 0x60) = 0;
                i32(v6 + 0x58) = 1;
            }
            v4 = i * 4;
            if (i >= v1) break;
        }
    }
    return ret(v4);
}
DECOMP_PORT(0023B440, 0)

// SoundThreadStop
static void decomp_0023B490(void) {
    Frame frame(0x40);
    int32_t v30;
    call(f_003A5E1C, 0x23B4C0, 0x3D2270, 0x40A088, 8);
    call(f_003A5E1C, 0x23B4D4, frame.sp, 0x40A088, 8);
    for (;;) {
        call(f_00335988, 0x23B4E0, 0x32);
        v30 = u16(0x3D2272) << 0x10;
        int32_t v31 = v30 >> 0x10;
        if (v30 != u16(frame.sp + 2) << 0x10) break;
        if (v31 == -1 || u16(0x3D2274) != u16(frame.sp + 4)) {
            v30 = i32(frame.sp + 4);
            if (i32(0x3D2274) != v30) break;
        }
    }
    return ret(v30);
}
DECOMP_PORT(0023B490, 0)

// SoundThreadStart
static void decomp_0023B538(void) {
    Frame frame(0x50);
    int32_t v37;
    call(f_003A5E1C, 0x23B564, frame.sp, 0x40A080, 8);
    call(f_003A5E1C, 0x23B580, 0x3D2270, 0x40A080, 8);
    for (;;) {
        call(f_00335988, 0x23B5B8, 0x32);
        call(f_003A5E1C, 0x23B5C8, frame.sp, 0x40A080, 8);
        v37 = u16(0x3D2272) << 0x10;
        int32_t v38 = v37 >> 0x10;
        if (v37 != u16(frame.sp + 2) << 0x10) break;
        if (v38 == -1 || u16(0x3D2274) != u16(frame.sp + 4)) {
            v37 = i32(frame.sp + 4);
            if (i32(0x3D2274) != v37) break;
        }
    }
    return ret(v37);
}
DECOMP_PORT(0023B538, kDiffNoResult)

// SoundRequestInit
static void decomp_0023B5F8(void) {
    const int32_t self = arg(0);
    i32(self) = 0;
    i32(self + 4) = 0;
    return ret(self);
}
DECOMP_PORT(0023B5F8, 0)

// SoundThreadRun
static void decomp_0023B608(void) {
    Frame frame(0x30);
    int32_t v21;
    call(f_003A5E1C, 0x23B628, frame.sp, 0x3D2270, 8);
    if (u16(frame.sp + 2) == 0) {
        v21 = i32(0x3D2268);
    } else {
        call_at(i32(frame.sp + 4), 0x23B648, i32(0x3D2268) + i16(frame.sp));
        v21 = i32(0x3D2268);
    }
    int32_t v22 = i32(v21 + 8);
    if (v22 != 0) {
        int32_t v24 = i32(v21 + 0x160);
        v22 = call_at(i32(i32(v24) + 0x28), 0x23B674, v24);
        i32(i32(0x3D2268) + 8) = 0;
    }
    return ret(v22);
}
DECOMP_PORT(0023B608, 0)

// SoundSettingsLoad
static void decomp_0023B690(void) {
    Frame frame(0x40);
    call(f_00137940, 0x23B6BC, 4, 0x40A298 /* "effects_volume" */, 0x3D2278);
    call(f_0023C010, 0x23B6CC, Num(sound_volume::effects()));
    call(f_00137838, 0x23B6E0, 4, 0x40A2A8 /* "quality" */, 0x3D2280);
    call(f_0023BFF0, 0x23B6E8, i32(0x3D2280));
    call(f_00137838, 0x23B6FC, 4, 0x40A2B0 /* "sound_mode" */, 0x3D2284);
    return tail(frame, f_0023BC28, i32(0x3D2284));
}
DECOMP_PORT(0023B690, 0)

// SoundMixersBegin
static void decomp_0023B718(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    sound_volume::source_count() = 0;
    if (self != 0) {
        call(f_003A5FD0, 0x23B750, 0x496600, 0, 0x20);
        int32_t v16 = sound_mixers::count();
        int32_t v22 = call(f_0012E870, 0x23B76C, 0x10, 0x40A2C0 /* "Null Mixer" */);
        i32(v22) = 0x40A450;
        call(f_003A5FD0, 0x23B78C, v22 + 4, 0, 0xC);
        int32_t v34 = sound_mixers::count();
        i32(v16 * 4 + 0x496600) = v22;
        sound_mixers::count() = v34 + 1;
        call(f_00331E48, 0x23B7A8, 0x40A2D0 /* "added null mixer, n = %d" */, v34 + 1);
        call(f_0023D1C0, 0x23B7B0);
    }
    call(f_00137838, 0x23B7CC, 4, 0x40A2F0 /* "mixer" */, 0x49661C);
    int32_t v54 = i32(0x49661C);
    if (v54 < 0) {
        i32(0x49661C) = 0;
    } else if (v54 >= sound_mixers::count()) i32(0x49661C) = 0;
    call(f_0023B690, 0x23B7F4);
    int32_t v64 = call(f_00137450, 0x23B808, 0x40A2F8 /* "Mixer" */, 0x23B690);
    i32(0x3D2288) = v64;
    return ret(v64);
}
DECOMP_PORT(0023B718, kDiffNoResult)

// SoundMixersEnd
static void decomp_0023B828(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v49;
    int32_t i = 0;
    if (sound_volume::source_count() > 0) {
        int32_t v23 = i * 8;
        for (;;) {
            int32_t v27 = v23 + 0x496620;
            if (i32(v23 + 0x496624) != 0) call(f_00331DF0, 0x23B8AC, 0x40A300 /* "mixer: "%s" never destroyed their volume handle" */, i32(v27 + 4));
            ++i;
            v23 = i * 8;
            if (i >= sound_volume::source_count()) break;
        }
    }
    if (self != 0) {
        int32_t j = 0;
        if (sound_mixers::count() > 0) {
            int32_t v40 = 0x496600;
            for (;;) {
                int32_t v41 = i32(v40);
                if (v41 == 0) {
                    v49 = sound_mixers::count();
                } else {
                    call_at(i32(i32(v41) + 8), 0x23B914, v41, 3);
                    v49 = sound_mixers::count();
                }
                ++j;
                v40 += 4;
                if (j >= v49) break;
            }
        }
    }
    call(f_001377C0, 0x23B93C, 4, 0x40A2F0 /* "mixer" */, i32(0x49661C));
    call(f_001378A8, 0x23B950, 4, 0x40A298 /* "effects_volume" */, Num(sound_volume::effects()));
    call(f_001377C0, 0x23B964, 4, 0x40A2A8 /* "quality" */, i32(0x3D2280));
    call(f_001377C0, 0x23B978, 4, 0x40A2B0 /* "sound_mode" */, i32(0x3D2284));
    return tail(frame, f_001373C0, i32(0x3D2288), 0x23B690);
}
DECOMP_PORT(0023B828, kDiffNoResult)

// SoundMixerAdd
static void decomp_0023B9B8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v64;
    int32_t v39;
    int32_t v14;
    int32_t v79;
    int32_t v62;
    int32_t v31;
    v14 = call_at(i32(i32(self) + 0xC), 0x23B9E4, self, b);
    if (call(f_003A7AB8, 0x23B9F8, v14, 0x40A330 /* "Dream 9407," */, 0xB) != 0) {
        if ((uint32_t)sound_mixers::count() >= (uint32_t)6) {
            v79 = call_at(i32(i32(self) + 0xC), 0x23BACC, self);
            call(f_00331E48, 0x23BAD8, 0x40A358 /* "too many sound devices: %s" */, v79);
            v64 = call_at(i32(i32(self) + 8), 0x23BAEC, self, 3);
            return ret(v64);
        }
        if (b == 1 && call_at(i32(i32(self) + 0x18), 0x23BA58, self) != 0) {
            call_at(i32(i32(self) + 0x24), 0x23BA74, self);
        } else if (b != 0) {
            v39 = i32(self);
            goto L23BA9C;
        }
        v62 = sound_mixers::count();
        v64 = v62 * 4 + 0x496600;
        i32(v64) = self;
        sound_mixers::count() = v62 + 1;
        return ret(v64);
    }
    v31 = call_at(i32(i32(self) + 0xC), 0x23BA18, self);
    call(f_00331E48, 0x23BA24, 0x40A340 /* "tossing bogus mixer: %s" */, v31);
    v39 = i32(self);
L23BA9C:
    v64 = call_at(i32(v39 + 8), 0x23BAAC, self, 3);
    return ret(v64);
}
DECOMP_PORT(0023B9B8, kDiffNoResult)

// SoundQualityOptions
static void decomp_0023BB08(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    if (i32(0x3D228C) == 0) {
        call(f_00134708, 0x23BB48, 0x4965B8, 0x40A3C8 /* "Sound:Quality:Great" */);
        i32(0x3D228C) = 1;
    }
    if (i32(0x3D2290) == 0) {
        call(f_00134708, 0x23BB78, 0x4965C8, 0x40A3E0 /* "Sound:Quality:Awesome" */);
        i32(0x3D2290) = 1;
    }
    if (i32(0x3D2294) == 0) {
        call(f_00134708, 0x23BBA0, 0x4965D8, 0x40A3F8 /* "Sound:Quality:Incredible" */);
        i32(0x3D2294) = 1;
    }
    call(f_0010B830, 0x23BBBC, 0x4965B8);
    i32(frame.sp + 0x10) = i32(0x4965BC);
    call(f_0010B830, 0x23BBCC, 0x4965C8);
    i32(frame.sp + 0x14) = i32(0x4965CC);
    call(f_0010B830, 0x23BBDC, 0x4965D8);
    i32(frame.sp + 0x18) = i32(0x4965DC);
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    return ret(i32(frame.sp + self * 4));
}
DECOMP_PORT(0023BB08, 0)

// SoundModeSet
static void decomp_0023BC28(void) {
    const int32_t self = arg(0);
    i32(0x3D2284) = self;
    return tail(f_001377C0, 4, 0x40A2B0 /* "sound_mode" */, self);
}
DECOMP_PORT(0023BC28, 0)

// SoundStaticInit3
static void decomp_0023BC48(void) {
    Frame frame(0x10);
    call(f_00119290, 0x23BC5C, 0x4965F8);
    return tail(frame, f_00134708, 0x4965E8, 0x40A440 /* "Sound:NoSound" */);
}
DECOMP_PORT(0023BC48, 0)

// SoundEffectsVolumeApply
static void decomp_0023BC78(void) {
    Num r2;
    int32_t v3;
    int32_t v4;
    int32_t v5;
    int32_t v7;
    int32_t v12;
    int32_t v15;
    int32_t v17;
    int32_t v20;
    r2 = 1.0f;
    v3 = 0x496620;
    v4 = sound_volume::source_count();
    v5 = v4;
    if (v4 > 0) {
        v7 = (0 - v5) & 3;
        if (v7 == 0) {
            v15 = i32(v3 + 4);
L23BD04:
            for (;;) {
                v17 = i32(v3 + 0xC);
                if (v15 != 0) r2 *= f32(v3);
                v20 = i32(v3 + 0x14);
                if (v17 != 0) r2 *= f32(v3 + 8);
                v4 = i32(v3 + 0x1C);
                if (v20 != 0) r2 *= f32(v3 + 0x10);
                v5 -= 4;
                if (v4 != 0) r2 *= f32(v3 + 0x18);
                v3 += 0x20;
                if (v5 != 0) break;
                return ret_f(r2, v4);
            }
        } else {
            if (v7 < 3) {
                v12 = i32(v3 + 4);
                if (v7 < 2) {
                    if (v12 != 0) r2 = f32(0x496620);
                    v3 += 8;
                    --v5;
                    v12 = i32(v3 + 4);
                }
                if (v12 == 0) {
                    v3 += 8;
                } else {
                    r2 *= f32(v3);
                    v3 += 8;
                }
                --v5;
            }
            v4 = i32(v3 + 4);
            --v5;
            if (v4 != 0) r2 *= f32(v3);
            v3 += 8;
            if (v5 == 0) return ret_f(r2, v4);
        }
        v15 = i32(v3 + 4);
        goto L23BD04;
    }
    return ret_f(r2, v4);
}
DECOMP_PORT(0023BC78, kDiffFloatRet | kDiffNoResult)

// VolumeSourceSet
static void decomp_0023BD58(void) {
    int32_t v10 = result();
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v21;
    if (self != 0) {
        int32_t v8 = sound_volume::source_count();
        v10 = 0x3D0000;
        f32(self) = max(0.0f, min(x0, 1.0f));
        int32_t i = 0;
        Num r12 = sound_volume::effects();
        if (v8 <= 0) {
            sound_volume::all() = r12;
        } else {
            int32_t v14 = i * 8;
            for (;;) {
                int32_t v16 = v14 + 0x496620;
                int32_t v19 = sound_volume::source_count();
                if (i32(v16 + 4) != 0) r12 *= f32(v16);
                ++i;
                v21 = i < v19;
                v14 = i * 8;
                if (v21 == 0) {
                    sound_volume::all() = r12;
                    return ret(v21);
                }
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(0023BD58, 0)

// VolumeSourceRemove
static void decomp_0023BDE0(void) {
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v1;
    int32_t v35;
    int32_t v4;
    int32_t v11;
    int32_t v12;
    int32_t v16;
    Num r18;
    int32_t v19;
    int32_t v21;
    int32_t v26;
    Num r27;
    int32_t v30;
    v1 = i32(self);
    if (v1 != 0) {
        i32(v1 + 4) = 0;
        v4 = sound_volume::source_count();
        if (v4 > 0 && i32(v4 * 8 + 0x49661C) == 0) {
            for (;;) {
                v11 = 0x496620;
                v12 = sound_volume::source_count();
                sound_volume::source_count() = v12 - 1;
                if (v12 - 1 <= 0) break;
                v16 = i32(v11 + v12 * 8 - 0xC);
                v11 = 0x496620;
                if (v16 != 0) {
                    v1 = i32(v11 + 0x40);
                    goto L23BE58;
                }
            }
        } else {
            v11 = 0x496620;
        }
        v1 = i32(v11 + 0x40);
L23BE58:
        r18 = sound_volume::effects();
        if (v1 > 0) {
            v19 = v1;
            v21 = (0 - v19) & 3;
            if (v21 == 0) {
                v30 = i32(v11 + 4);
L23BEDC:
                for (;;) {
                    v32 = i32(v11 + 0xC);
                    if (v30 != 0) r18 *= f32(v11);
                    v35 = i32(v11 + 0x14);
                    if (v32 != 0) r18 *= f32(v11 + 8);
                    v1 = i32(v11 + 0x1C);
                    if (v35 != 0) r18 *= f32(v11 + 0x10);
                    v19 -= 4;
                    if (v1 != 0) r18 *= f32(v11 + 0x18);
                    v11 += 0x20;
                    if (v19 != 0) break;
                    goto L23BF24;
                }
            } else {
                if (v21 < 3) {
                    v26 = i32(v11 + 4);
                    if (v21 < 2) {
                        r27 = f32(0x496620);
                        if (v26 != 0) r18 *= r27;
                        v11 += 8;
                        --v19;
                        v26 = i32(v11 + 4);
                    }
                    if (v26 == 0) {
                        v11 += 8;
                    } else {
                        r18 *= f32(v11);
                        v11 += 8;
                    }
                    --v19;
                }
                v1 = i32(v11 + 4);
                --v19;
                if (v1 != 0) r18 *= f32(v11);
                v11 += 8;
                if (v19 == 0) goto L23BF24;
            }
            v30 = i32(v11 + 4);
            goto L23BEDC;
        }
L23BF24:
        sound_volume::all() = r18;
        i32(self) = 0;
    }
    return ret(v1);
}
DECOMP_PORT(0023BDE0, kDiffNoResult)

// VolumeSourceAdd
static void decomp_0023BF38(void) {
    const int32_t self = arg(0);
    int32_t v2 = sound_volume::source_count();
    int32_t v4 = 0;
    if ((uint32_t)v2 < (uint32_t)8) {
        sound_volume::source_count() = v2 + 1;
        v4 = v2 * 8 + 0x496620;
        i32(v4 + 4) = self;
        f32(v4) = 1.0f;
    }
    return ret(v4);
}
DECOMP_PORT(0023BF38, 0)

// SoundModeName
static void decomp_0023BF78(void) {
    const int32_t self = arg(0);
    if (self == 1) return ret(0x40A420 /* "Stereo" */);
    if (self >= 2) {
        if (self == 2) return ret(0x40A428 /* "Surround" */);
    } else if (self == 0) return ret(0x40A418 /* "Mono" */);
    return ret(0x40A438);
}
DECOMP_PORT(0023BF78, 0)

// SoundModeGet
static void decomp_0023BFD0(void) {
    return ret(i32(0x3D2284));
}
DECOMP_PORT(0023BFD0, 0)

// SoundQualityGet
static void decomp_0023BFE0(void) {
    return ret(i32(0x3D2280));
}
DECOMP_PORT(0023BFE0, 0)

// SoundQualitySet
static void decomp_0023BFF0(void) {
    const int32_t self = arg(0);
    if ((uint32_t)self >= (uint32_t)3) {
        i32(0x3D2280) = 0;
        return ret(0x3D0000);
    }
    i32(0x3D2280) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(0023BFF0, 0)

// SoundEffectsVolumeSet
static void decomp_0023C010(void) {
    Frame frame(0x20);
    const Num x0 = arg_f(0);
    Num r9 = max(0.0f, min(x0, 1.0f));
    sound_volume::effects() = r9;
    call(f_001378A8, 0x23C04C, 4, 0x40A298 /* "effects_volume" */, r9);
    Num r19 = sound_volume::effects();
    int32_t v21 = sound_volume::source_count();
    int32_t i = 0;
    if (v21 > 0) {
        int32_t v24 = i * 8;
        for (;;) {
            int32_t v26 = v24 + 0x496620;
            int32_t v29 = sound_volume::source_count();
            if (i32(v26 + 4) != 0) r19 *= f32(v26);
            ++i;
            v21 = i < v29;
            v24 = i * 8;
            if (v21 == 0) break;
        }
    }
    sound_volume::all() = r19;
    return ret(v21);
}
DECOMP_PORT(0023C010, 0)

// SoundMasterVolume
static void decomp_0023C0C0(void) {
    return ret_f(sound_volume::all(), 0x3D0000);
}
DECOMP_PORT(0023C0C0, kDiffFloatRet | kDiffNoResult)

// SoundRateOfQuality
static void decomp_0023C0D0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    uint64_t v5 = u64(0x40A3C0);
    u64(frame.sp) = u64(0x40A3B8);
    u64(frame.sp + 8) = v5;
    return ret(i32(frame.sp + self * 4));
}
DECOMP_PORT(0023C0D0, 0)

// SoundMixerCurrent
static void decomp_0023C110(void) {
    return ret(i32(0x49661C));
}
DECOMP_PORT(0023C110, 0)

// SoundMixerSelect
static void decomp_0023C120(void) {
    const int32_t self = arg(0);
    i32(0x49661C) = self;
    return ret(0x490000);
}
DECOMP_PORT(0023C120, kDiffNoResult)

// SoundMixerGet
static void decomp_0023C130(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0x496600));
}
DECOMP_PORT(0023C130, 0)

// SoundMixerCount
static void decomp_0023C148(void) {
    return ret(sound_mixers::count());
}
DECOMP_PORT(0023C148, 0)

// NullMixerCreateSound
static void decomp_0023C158(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x23C170, 0xC, 0x40A288 /* "Null Sound" */);
    i32(v6) = 0x40A490;
    i32(v6 + 8) = 3;
    return ret(v6);
}
DECOMP_PORT(0023C158, 0)

// NullMixerEnd
static void decomp_0023C198(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C198, 0)

// NullMixerUpdate
static void decomp_0023C1A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C1A0, 0)

// NullMixerBegin
static void decomp_0023C1A8(void) {
    return ret(1);
}
DECOMP_PORT(0023C1A8, 0)

// NullMixerIsReady
static void decomp_0023C1B0(void) {
    return ret(1);
}
DECOMP_PORT(0023C1B0, 0)

// NullMixerName
static void decomp_0023C1B8(void) {
    const int32_t self = arg(0);
    return ret(self + 4);
}
DECOMP_PORT(0023C1B8, 0)

// NullMixerGetName
static void decomp_0023C1C0(void) {
    Frame frame(0x20);
    call(f_0010B830, 0x23C1DC, 0x4965E8);
    return ret(i32(0x4965EC));
}
DECOMP_PORT(0023C1C0, 0)

// NullMixerDestroy
static void decomp_0023C1F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0023C228, self, b);
}
DECOMP_PORT(0023C1F0, 0)

// MixerNothing1
static void decomp_0023C1F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C1F8, 0)

// MixerNothing2
static void decomp_0023C200(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C200, 0)

// MixerNothing3
static void decomp_0023C208(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C208, 0)

// MixerNothing4
static void decomp_0023C210(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C210, 0)

// MixerNothing5
static void decomp_0023C218(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C218, 0)

// MixerNothing6
static void decomp_0023C220(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C220, 0)

// MixerDestroy
static void decomp_0023C228(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x40A4F0;
    if ((b & 1) == 0) return ret(0x40A4F0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0023C228, 0)

// SoundFileStringFree
static void decomp_0023C250(void) {
    const int32_t self = arg(0);
    if (i32(self + 8) == i32(0x3CD008)) return ret(0x3D0000);
    return tail(f_00134620, self);
}
DECOMP_PORT(0023C250, 0)

// NullSoundNothing1
static void decomp_0023C278(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C278, 0)

// NullSoundNothing2
static void decomp_0023C280(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C280, 0)

// NullSoundNothing3
static void decomp_0023C288(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C288, 0)

// NullSoundZero
static void decomp_0023C290(void) {
    return ret(0);
}
DECOMP_PORT(0023C290, 0)

// NullSoundNothing4
static void decomp_0023C298(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C298, 0)

// NullSoundNothing5
static void decomp_0023C2A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C2A0, 0)

// NullSoundNothing6
static void decomp_0023C2A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C2A8, 0)

// NullSoundNothing7
static void decomp_0023C2B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C2B0, 0)

// NullSoundGetState
static void decomp_0023C2B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9;
    Num r11;
    int32_t v7 = i32(self + 4);
    call(f_00337718, 0x23C2D8);
    v9 = result();
    r11 = result_f();
    if (v7 + 0x7D0 < v9) i32(self + 8) = 3;
    return ret_f(r11, i32(self + 8));
}
DECOMP_PORT(0023C2B8, kDiffFloatRet)

// NullSoundResume
static void decomp_0023C300(void) {
    const int32_t self = arg(0);
    i32(self + 8) = 1;
    return ret(1);
}
DECOMP_PORT(0023C300, 0)

// NullSoundPause
static void decomp_0023C310(void) {
    const int32_t self = arg(0);
    i32(self + 8) = 2;
    return ret(2);
}
DECOMP_PORT(0023C310, 0)

// NullSoundStop
static void decomp_0023C320(void) {
    const int32_t self = arg(0);
    i32(self + 8) = 3;
    return ret(3);
}
DECOMP_PORT(0023C320, 0)

// NullSoundPlayOnce
static void decomp_0023C330(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r8;
    int32_t v6;
    call(f_00337718, 0x23C344);
    v6 = result();
    r8 = result_f();
    i32(self + 4) = v6;
    i32(self + 8) = 1;
    return ret_f(r8, v6);
}
DECOMP_PORT(0023C330, kDiffFloatRet)

// NullSoundPlayLoop
static void decomp_0023C360(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r8;
    int32_t v6;
    call(f_00337718, 0x23C374);
    v6 = result();
    r8 = result_f();
    i32(self + 4) = v6;
    i32(self + 8) = 1;
    return ret_f(r8, v6);
}
DECOMP_PORT(0023C360, kDiffFloatRet)

// NullSoundIsLoaded
static void decomp_0023C390(void) {
    return ret(1);
}
DECOMP_PORT(0023C390, 0)

// NullSoundDestroy
static void decomp_0023C398(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0023C3D0, self, b);
}
DECOMP_PORT(0023C398, 0)

// MixerSoundZeroVolume
static void decomp_0023C3A0(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0023C3A0, kDiffFloatRet)

// MixerSoundNothing1
static void decomp_0023C3B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C3B0, 0)

// MixerSoundNothing2
static void decomp_0023C3B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C3B8, 0)

// MixerSoundNothing3
static void decomp_0023C3C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023C3C0, 0)

// MixerSoundRebind
static void decomp_0023C3C8(void) {
    return ret(0);
}
DECOMP_PORT(0023C3C8, 0)

// MixerSoundDestroy
static void decomp_0023C3D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x40A530;
    if ((b & 1) == 0) return ret(0x40A530);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0023C3D0, 0)

// MixerZero
static void decomp_0023C3F8(void) {
    return ret(0);
}
DECOMP_PORT(0023C3F8, 0)

// SoundStaticInit4
static void decomp_0023C878(void) {
    Frame frame(0x10);
    call(f_00119290, 0x23C88C, 0x496688);
    Num r10 = f32(0x3F0FF4);
    i32(0x496674) = 0x7B;
    f32(0x496668) = r10;
    i32(0x496670) = 0;
    i32(0x496680) = 0;
    f32(0x49666C) = r10;
    i32(0x496678) = 0;
    i32(0x49667C) = 0;
    return ret_f(r10, 0x490000);
}
DECOMP_PORT(0023C878, kDiffFloatRet)

// EngineSoundSourceDestroy
static void decomp_0023CB10(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x40A768;
    int32_t v13 = i32(self + 0x13C);
    int32_t v14 = 0;
    if (v13 > 0) {
        for (;;) {
            int32_t v21 = i32(v14 * 0x34 + self + 4);
            if (v21 == 0) {
                ++v14;
            } else {
                call_at(i32(i32(v21 + 0x80) + 8), 0x23CB74, v21, 3);
                v13 = i32(self + 0x13C);
                ++v14;
            }
            if (v14 >= v13) break;
        }
    }
    return tail(frame, f_0023CBB0, self, b);
}
DECOMP_PORT(0023CB10, 0)

// CarSoundSourceDestroy
static void decomp_0023CBB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x40A778;
    if ((b & 1) == 0) return ret(0x40A778);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0023CBB0, 0)

// SoundStaticInit5
static void decomp_0023CBD8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x23CBEC, 0x496698);
    Num r10 = f32(0x3F0FF4);
    f32(0x496690) = r10;
    f32(0x496694) = r10;
    return ret_f(r10, 0x490000);
}
DECOMP_PORT(0023CBD8, kDiffFloatRet)

// TireSoundMake
static void decomp_0023CC10(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v10 = call(f_0012E870, 0x23CC34, 0xC, 0x40A7D0 /* "tiresnd" */);
    i32(v10) = 0x40A7D8;
    i32(v10 + 4) = self;
    int32_t v21 = call(f_00238440, 0x23CC60, 0x40A7C0 /* "squeal.sfx" */, 4, self + 0x104, self + 0x88);
    i32(v10 + 8) = v21;
    if (v21 != 0) i32(v21 + 0xC) = i32(i32(v10 + 4) + 0x1DC);
    return ret(v10);
}
DECOMP_PORT(0023CC10, 0)

// TireSoundUpdate
static void decomp_0023CC90(void) {
    const int32_t self = arg(0);
    int32_t v1;
    Num r2;
    int32_t v3;
    Num r39;
    Num r14;
    Num r19;
    int32_t v21;
    Num r25;
    int32_t v27;
    Num r31;
    v1 = i32(self + 4);
    r2 = 0.0f;
    v3 = i32(self + 8);
    r14 = f32(v1 + 0x1A48) - 0.8f;
    if (i8(v1 + 0x1A4C) == 0 && 0.0f < r14) r2 = min(r14, 0.25f);
    r19 = f32(v1 + 0x1A9C) - 0.8f;
    if (i8(v1 + 0x1AA0) == 0) {
        v21 = v1 + 0x1AA8;
        if (!(0.0f < r19)) goto L23CD10;
        r2 += min(r19, 0.25f);
    }
    v21 = v1 + 0x1AA8;
L23CD10:
    r25 = f32(v21 + 0x48) - 0.8f;
    if (i8(v21 + 0x4C) == 0) {
        v27 = v1 + 0x1AFC;
        if (!(0.0f < r25)) goto L23CD3C;
        r2 += min(r25, 0.25f);
    }
    v27 = v1 + 0x1AFC;
L23CD3C:
    r31 = f32(v27 + 0x48) - 0.8f;
    if (i8(v27 + 0x4C) == 0 && 0.0f < r31) r2 += min(r31, 0.25f);
    if (f32(v3) == 1.0f) {
        r39 = f32(v3 + 4);
    } else {
        f32(v3) = 1.0f;
        i32(v3 + 0x68) = 1;
        r39 = f32(v3 + 4);
    }
    if (!(r2 == r39)) {
        f32(v3 + 4) = r2;
        i32(v3 + 0x64) = 1;
    }
    if (!(0.001f < r2)) {
        i32(v3 + 0x60) = 0;
        i32(v3 + 0x58) = 1;
        return ret_f(0.001f, 1);
    }
    i32(v3 + 0x58) = 0;
    i32(v3 + 0x54) = 1;
    i32(v3 + 0x5C) = 1;
    return ret_f(0.001f, 1);
}
DECOMP_PORT(0023CC90, kDiffFloatRet)

// TireSoundDestroy
static void decomp_0023CDE8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x40A7D8;
    int32_t v9 = i32(self + 8);
    if (v9 != 0) {
        call_at(i32(i32(v9 + 0x80) + 8), 0x23CE24, v9, 3);
        i32(self + 8) = 0;
    }
    return tail(frame, f_0023CE48, self, b);
}
DECOMP_PORT(0023CDE8, 0)

// TireSoundSourceDestroy
static void decomp_0023CE48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x40A7E8;
    if ((b & 1) == 0) return ret(0x40A7E8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0023CE48, 0)

// MenuMusicSetName
static void decomp_0023CE70(void) {
    const int32_t self = arg(0);
    return tail(f_003A778C, 0x4966B0, self);
}
DECOMP_PORT(0023CE70, kDiffNoResult)

// MenuMusicStart
static void decomp_0023CE80(void) {
    Frame frame(0x120);
    call(f_0023CF80, 0x23CE90);
    if (i8(0x4966B0) != 0) {
        call(f_003A7068, 0x23CEB0, frame.sp, 0x40A820 /* "*uibig.res/%s" */, 0x4966B0);
        if (i32(0x4966F4) != 0) {
            int32_t v19 = call(f_00238630, 0x23CEC8, frame.sp, 0);
            i32(0x4966A8) = v19;
            if (v19 != 0) {
                Num r26 = f32(0x4966AC);
                int32_t v28 = i32(0x4966A8);
                if (!(r26 == f32(v19 + 4))) {
                    f32(v19 + 4) = r26;
                    i32(v19 + 0x64) = 1;
                    v28 = i32(0x4966A8);
                }
                i32(v28 + 0x54) = 1;
                i32(v28 + 0x58) = 0;
                i32(v28 + 0x5C) = 1;
                call(f_00237A80, 0x23CF24, v28, 0x4966F8);
            }
        }
    }
    i32(0x4966F0) = 1;
    return ret(1);
}
DECOMP_PORT(0023CE80, 0)

// MenuMusicGetName
static void decomp_0023CF40(void) {
    const int32_t self = arg(0);
    return tail(f_003A778C, self, 0x4966B0);
}
DECOMP_PORT(0023CF40, kDiffNoResult)

// SoundStaticInit6
static void decomp_0023CF50(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x23CF64, 0x4966A0));
}
DECOMP_PORT(0023CF50, 0)

// MenuMusicIsPlaying
static void decomp_0023CF70(void) {
    return ret(i32(0x4966F0));
}
DECOMP_PORT(0023CF70, 0)

// MenuMusicStop
static void decomp_0023CF80(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x4966A8);
    if (v5 != 0) {
        call(f_00237A28, 0x23CFA4, v5, 0x4966F8);
        int32_t v11 = i32(0x4966A8);
        i32(v11 + 0x58) = 1;
        i32(v11 + 0x60) = 0;
        if (v11 != 0) call_at(i32(i32(v11 + 0x80) + 8), 0x23CFC8, v11, 3);
        i32(0x4966A8) = 0;
        call(f_0032EBD0, 0x23CFD0);
        call(f_00237760, 0x23CFD8);
    }
    i32(0x4966F0) = 0;
    return ret(0x490000);
}
DECOMP_PORT(0023CF80, kDiffNoResult)

// MenuMusicSetVolume
static void decomp_0023CFF0(void) {
    Frame frame(0x20);
    const Num x0 = arg_f(0);
    int32_t v18;
    Num r19;
    int32_t v12;
    f32(0x4966AC) = x0;
    if (0.01f < x0) {
        v12 = 0x490000;
        if (i32(0x4966F4) != 0) goto L23D044;
        v12 = 0x490000;
        if (i32(0x4966F0) == 0) goto L23D044;
        call(f_0023CE80, 0x23D040);
    }
    v12 = 0x490000;
L23D044:
    v18 = i32(v12 + 0x66A8);
    r19 = f32(0x4966AC);
    if (v18 != 0 && !(r19 == f32(v18 + 4))) {
        v12 = 1;
        f32(v18 + 4) = r19;
        i32(v18 + 0x64) = 1;
    }
    return ret(v12);
}
DECOMP_PORT(0023CFF0, 0)

// MenuMusicVolume
static void decomp_0023D080(void) {
    if (i32(0x4966F4) != 0) return ret_f(f32(0x4966AC), 0x490000);
    return ret_f(0.0f, 0x490000);
}
DECOMP_PORT(0023D080, kDiffFloatRet | kDiffNoResult)

// MenuMusicEnd
static void decomp_0023D0A8(void) {
    Frame frame(0x20);
    call(f_0023CF80, 0x23D0BC);
    call(f_001373C0, 0x23D0CC, i32(0x3D229C), 0x23D180);
    i32(0x3D229C) = -1;
    return ret(-1);
}
DECOMP_PORT(0023D0A8, kDiffNoResult)

// MenuMusicBegin
static void decomp_0023D0E8(void) {
    Frame frame(0x20);
    f32(0x4966AC) = 1.0f;
    i32(0x4966F4) = 1;
    i32(0x4966A8) = 0;
    i32(0x4966F0) = 0;
    call(f_00137750, 0x23D138, 4, 0x40A808 /* "music_enabled" */, 0x4966F4);
    call(f_00137940, 0x23D14C, 4, 0x40A7F8 /* "music_volume" */, 0x4966AC);
    i8(0x4966B0) = 0;
    int32_t v31 = call(f_00137450, 0x23D168, 0x40A818 /* "Music" */, 0x23D180);
    i32(0x3D229C) = v31;
    return ret(v31);
}
DECOMP_PORT(0023D0E8, kDiffNoResult)

// MenuMusicReadVolume
static void decomp_0023D180(void) {
    Frame frame(0x20);
    f32(frame.sp) = call_f(f_0023D080, 0x23D190);
    call(f_00137940, 0x23D1A8, 4, 0x40A7F8 /* "music_volume" */, frame.sp);
    return ret(call(f_0023CFF0, 0x23D1B0, Num(f32(frame.sp))));
}
DECOMP_PORT(0023D180, 0)
