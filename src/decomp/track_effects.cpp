// Effects a track places: lamps, smoke, animals, turning models (trackefx).
// The track file names each effect and its type (light bugs, system, model, composite ...); distances in the same table choose its detail.
// Names it looks up (settings, widgets, parts): type, system, dist, random_scalar, period, texture, lod, offset, axis, model, rads_per_sec,
// limit_to_arc, max_angle, lod%d, off.
// Memory it takes, bytes: "trackefx effect" 992, "trackefx effect" 128, "trackefx effect" 44, "trackefx effect" 108.
// State: 0x3DC164, 0x3DC148, 0x3DC154, 0x3DC158, 0x3DC15C, 0x3DC160, 0x3DC16C, 0x3DC168, 0x3DC170, 0x406408.
// Called by: effects, drones.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/track_effects.h"
#include "layout/effects.h"
#ifndef DECOMP_PARITY_TEST
#include <vector>
#endif

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_0012F4F0(void), f_001326F8(void), f_00134D60(void), f_00134DD0(void);
void f_00211200(void), f_00211378(void), f_002114B0(void), f_002E8648(void), f_002EFFD8(void), f_003032B0(void), f_00327AD8(void);
void f_00327BB8(void), f_00327CC0(void), f_003280F8(void), f_003289B0(void), f_00328B98(void), f_00329728(void), f_003297A0(void);
void f_00329D40(void), f_00329D88(void), f_00329E20(void), f_00329EE8(void), f_00329F58(void), f_0032A080(void), f_0032A0E0(void);
void f_0032A330(void), f_0032A398(void), f_0032A428(void), f_0032A950(void), f_00331DF0(void), f_00331E48(void), f_0034B968(void);
void f_0034BF78(void), f_0034CE78(void), f_0034DFE0(void), f_0034F710(void), f_0034F760(void), f_0034F888(void), f_0034F8D0(void);
void f_00351320(void), f_00355290(void), f_00363DE8(void), f_00363F18(void), f_00363F48(void), f_00363FB0(void), f_0039BB28(void);
void f_0039BD68(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void);
}

using namespace decomp_lang;

#ifndef DECOMP_PARITY_TEST
namespace {
std::vector<int32_t> g_track_effects_overflow;
}  // namespace
#endif

// TrackEffectLoad
static void decomp_00327968(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v66;
    int32_t v76;
    int32_t v81;
    int32_t v22;
    int32_t v24;
    int32_t v25;
    int32_t v43;
    int32_t v62;
    if (call(f_001326F8, 0x327998, i32(0x3DC148)) != 0) {
        v24 = 0;
        v25 = call(f_00134DD0, 0x3279C0, i32(0x3DC148));
        if (call_at(i32(i32(v25) + 0x10), 0x3279D8, v25, self) == 0) {
            call(f_00331E48, 0x327AA8, 0x423870 /* "trackefx: could not find effect '%s'" */, self);
        } else {
            v43 = call_at(i32(i32(v25) + 8), 0x3279F4, v25, self);
            if (call_at(i32(i32(v43) + 0xC), 0x327A14, v43, 0x423898 /* "type" */) != 0) {
                v62 = call_at(i32(i32(v43) + 0x14), 0x327A30, v43, 0x423898 /* "type" */);
                v66 = call(f_0032A398, 0x327A38, v62);
                if (v66 != 0) {
                    v24 = call(f_00327AD8, 0x327A4C, v66);
                    v76 = i32(v24);
                    v81 = call_at(i32(i32(v25) + 8), 0x327A68, v25, self);
                    call_at(i32(v76 + 0x28), 0x327A78, v24, v81);
                    call(f_0032A428, 0x327A80, v24);
                    goto L327AA8;
                }
            }
            call(f_00331E48, 0x327A94, 0x4238A0 /* "trackefx: effect '%s' has invalid type; disabling" */, self);
        }
L327AA8:
        call(f_00134D60, 0x327AB0, v25);
        v22 = v24;
    } else {
        call(f_00331E48, 0x3279B0, 0x423850 /* "trackefx: could not find '%s'" */, i32(0x3DC148));
        v22 = 0;
    }
    return ret(v22);
}
DECOMP_PORT(00327968, 0)

// TrackEffectMake
static void decomp_00327AD8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v17;
    if (self == 2) {
        int32_t v52 = call(f_0012E870, 0x327B50, 0x3E0, 0x4238D8 /* "trackefx effect" */);
        v17 = call(f_0032A080, 0x327B58, v52);
    } else {
        if (self >= 3) {
            if (self == 3) {
                int32_t v42 = call(f_0012E870, 0x327B70, 0x80, 0x4238D8 /* "trackefx effect" */);
                v17 = call(f_00329D88, 0x327B78, v42);
                return ret(v17);
            }
            if (self == 4) {
                int32_t v32 = call(f_0012E870, 0x327B8C, 0x2C, 0x4238D8 /* "trackefx effect" */);
                v17 = call(f_00329D40, 0x327B94, v32);
                return ret(v17);
            }
        } else if (self == 1) {
            int32_t v13 = call(f_0012E870, 0x327B30, 0x6C, 0x4238D8 /* "trackefx effect" */);
            v17 = call(f_0032A330, 0x327B38, v13);
            return ret(v17);
        }
        call(f_00331DF0, 0x327BA4, 0x4238E8 /* "trackefx: invalid effect type %d" */, self);
        v17 = 0;
    }
    return ret(v17);
}
DECOMP_PORT(00327AD8, 0)

// TrackEffectRemove
static void decomp_00327BB8(void) {
    const int32_t self = arg(0);
    int32_t i;
    int32_t v8;
    int32_t v11;
    int32_t v12;
    int32_t v14;
    int32_t v16;
    int32_t v18;
    int32_t v22;
    int32_t v24;
    i = 0;
    if (track_effects::count() > 0) {
        for (;;) {
            v8 = i * 4;
            if (i32(v8 + 0x4AEFE8) == self) {
                v11 = track_effects::count();
                v12 = i;
                v14 = i < v11 - 1;
                track_effects::count() = v11 - 1;
                if (v14 != 0) {
                    v16 = v8 + 0x4AEFE8;
                    v18 = (v11 - 1 - i) & 3;
                    if (v18 == 0) {
                        v24 = i32(v16 + 4);
L327C6C:
                        for (;;) {
                            v12 += 4;
                            v14 = i32(v16 + 0xC);
                            i32(v16) = v24;
                            i32(v16 + 4) = i32(v16 + 8);
                            i32(v16 + 8) = v14;
                            i32(v16 + 0xC) = i32(v16 + 0x10);
                            v16 += 0x10;
                            if (v12 < v11 - 1) break;
                            return ret(v14);
                        }
                    } else {
                        if (v18 < 2) {
                            v14 = i32(v16 + 4);
                        } else {
                            v22 = i32(v16 + 4);
                            if (v18 >= 3) {
                                v12 = i + 1;
                                i32(v16) = v22;
                                v16 += 4;
                                v22 = i32(v16 + 4);
                            }
                            ++v12;
                            i32(v16) = v22;
                            v16 += 4;
                            v14 = i32(v16 + 4);
                        }
                        ++v12;
                        i32(v16) = v14;
                        v16 += 4;
                        if (v12 >= v11 - 1) return ret(v14);
                    }
                    v24 = i32(v16 + 4);
                    goto L327C6C;
                }
                return ret(v14);
            }
            ++i;
            if (i >= track_effects::count()) break;
        }
    }
#ifndef DECOMP_PARITY_TEST
    for (auto it = g_track_effects_overflow.begin(); it != g_track_effects_overflow.end(); ++it) {
        if (*it == self) {
            g_track_effects_overflow.erase(it);
            return ret(0);
        }
    }
#endif
    return tail(f_00331DF0, 0x423940 /* "trackefx: could not remove effect" */, i, 0x3E0000);
}
DECOMP_PORT(00327BB8, kDiffNoResult)

// TrackEffectNearestCamera
static void decomp_00327CC0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v29;
    Num r30;
    int32_t i = 1;
    int32_t v10 = call(f_00211200, 0x327CE4, 0);
    Num r16 = f32(self + 4);
    Num r17 = f32(self) - f32(v10 + 0x24);
    Num r18 = f32(self + 8);
    f32(frame.sp) = r17;
    Num r20 = r16 - f32(v10 + 0x28);
    f32(frame.sp + 4) = r20;
    Num r22 = r18 - f32(v10 + 0x2C);
    Num r25 = r17 * r17 + r20 * r20 + r22 * r22;
    f32(frame.sp + 8) = r22;
    for (;;) {
        v29 = i < call(f_00211378, 0x327D8C);
        r30 = r25;
        if (v29 == 0) return ret_f(r30, v29);
        int32_t v37 = call(f_00211200, 0x327D30, i);
        Num r43 = f32(self + 4);
        Num r44 = f32(self) - f32(v37 + 0x24);
        Num r45 = f32(self + 8);
        f32(frame.sp) = r44;
        Num r47 = r43 - f32(v37 + 0x28);
        f32(frame.sp + 4) = r47;
        Num r49 = r45 - f32(v37 + 0x2C);
        Num r52 = r44 * r44 + r47 * r47 + r49 * r49;
        f32(frame.sp + 8) = r49;
        if (r52 < r25) r25 = r52;
        ++i;
    }
}
DECOMP_PORT(00327CC0, kDiffFloatRet)

// ScrollingTrackEffectDestroy
static void decomp_00327DB0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423C10;
    call(f_002EFFD8, 0x327DDC, scrolling_effect::system(self));
    return tail(frame, f_0032A950, self, b);
}
DECOMP_PORT(00327DB0, 0)

// ScrollingTrackEffectStep
static void decomp_00327DF8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v137;
    int32_t v15;
    Num r24;
    Num r40;
    Num r123;
    if ((scrolling_effect::flags(self) & 2) == 0) {
        if (frame.sp != self + 0x3C) {
            Num r41 = scrolling_effect::offset_x(self);
            r24 = scrolling_effect::place_x_x(self);
            Num r49 = scrolling_effect::place_x_y(self);
            f32(frame.sp) = r41 * r24 + scrolling_effect::offset_y(self) * scrolling_effect::place_y_x(self) + scrolling_effect::offset_z(self) * scrolling_effect::place_z_x(self);
            Num r57 = scrolling_effect::place_x_z(self);
            f32(frame.sp + 4) = r41 * r49 + scrolling_effect::offset_y(self) * scrolling_effect::place_y_y(self) + scrolling_effect::offset_z(self) * scrolling_effect::place_z_y(self);
            r40 = r41 * r57 + scrolling_effect::offset_y(self) * scrolling_effect::place_y_z(self) + scrolling_effect::offset_z(self) * scrolling_effect::place_z_z(self);
        } else {
            Num r21 = f32(frame.sp);
            Num r22 = f32(frame.sp + 4);
            Num r23 = f32(frame.sp + 8);
            r24 = scrolling_effect::place_x_x(self);
            Num r29 = scrolling_effect::place_x_y(self);
            Num r30 = scrolling_effect::place_z_y(self);
            Num r31 = scrolling_effect::place_y_y(self);
            r40 = r21 * scrolling_effect::place_x_z(self) + r22 * scrolling_effect::place_y_z(self) + r23 * scrolling_effect::place_z_z(self);
            f32(frame.sp) = r21 * r24 + r22 * scrolling_effect::place_y_x(self) + r23 * scrolling_effect::place_z_x(self);
            f32(frame.sp + 4) = r21 * r29 + r22 * r31 + r23 * r30;
        }
        f32(frame.sp + 8) = r40;
        f32(frame.sp) = f32(frame.sp) + scrolling_effect::x(self);
        f32(frame.sp + 4) = f32(frame.sp + 4) + scrolling_effect::y(self);
        f32(frame.sp + 8) = f32(frame.sp + 8) + scrolling_effect::z(self);
        if (frame.sp + 0x10 != self + 0x48) {
            Num r96 = scrolling_effect::velocity_x(self);
            Num r104 = scrolling_effect::place_x_y(self);
            f32(frame.sp + 0x10) = r96 * r24 + scrolling_effect::velocity_y(self) * scrolling_effect::place_y_x(self) + scrolling_effect::velocity_z(self) * scrolling_effect::place_z_x(self);
            Num r112 = scrolling_effect::place_z_z(self);
            f32(frame.sp + 0x14) = r96 * r104 + scrolling_effect::velocity_y(self) * scrolling_effect::place_y_y(self) + scrolling_effect::velocity_z(self) * scrolling_effect::place_z_y(self);
            f32(frame.sp + 0x18) = r96 * scrolling_effect::place_x_z(self) + scrolling_effect::velocity_y(self) * scrolling_effect::place_y_z(self) + scrolling_effect::velocity_z(self) * r112;
        } else {
            Num r76 = scrolling_effect::velocity_z(self);
            Num r77 = scrolling_effect::velocity_y(self);
            Num r78 = scrolling_effect::velocity_x(self);
            Num r81 = scrolling_effect::place_x_y(self);
            Num r85 = scrolling_effect::place_y_y(self);
            Num r86 = scrolling_effect::place_z_y(self);
            Num r87 = scrolling_effect::place_z_z(self);
            Num r91 = scrolling_effect::place_x_z(self);
            Num r92 = scrolling_effect::place_y_z(self);
            f32(frame.sp + 0x10) = r78 * r24 + r77 * scrolling_effect::place_y_x(self) + r76 * scrolling_effect::place_z_x(self);
            f32(frame.sp + 0x14) = r78 * r81 + r77 * r85 + r76 * r86;
            f32(frame.sp + 0x18) = r78 * r91 + r77 * r92 + r76 * r87;
        }
        v15 = scrolling_effect::is_on(self);
    } else {
        int32_t v12 = i32(self + 0x44);
        u64(frame.sp) = u64(self + 0x3C);
        i32(frame.sp + 8) = v12;
        int32_t v14 = i32(self + 0x50);
        u64(frame.sp + 0x10) = u64(self + 0x48);
        i32(frame.sp + 0x18) = v14;
        v15 = scrolling_effect::is_on(self);
    }
    if (v15 != 0) {
        call(f_00327CC0, 0x328058, frame.sp);
        v15 = result();
        r123 = result_f();
        if (!(scrolling_effect::reach_squared(self) < r123)) {
            v15 = scrolling_effect::flags(self) & 1;
            if (v15 == 0) {
                v137 = scrolling_effect::system(self);
            } else {
                Num r129 = f32(self + 0x60);
                Num r131 = f32(self + 0x68) + x0;
                f32(self + 0x68) = r131;
                if (r129 + f32(self + 0x64) < r131) i32(self + 0x68) = 0;
                if (f32(self + 0x68) < r129) return ret(v15);
                v137 = scrolling_effect::system(self);
            }
            v15 = call_at(i32(i32(v137) + 0x18), 0x3280E4, v137, frame.sp, frame.sp + 0x10, i16(0x406408), -1, Num(scrolling_effect::random_scalar(self)));
        }
    }
    return ret(v15);
}
DECOMP_PORT(00327DF8, 0)

// ScrollingTrackEffectReadSystem
static void decomp_003280F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v27;
    int32_t v60;
    Num r62;
    int32_t v18 = call_at(i32(i32(b) + 0xC), 0x328134, b, 0x423978 /* "system" */);
    if (v18 == 0) {
        v27 = call_at(i32(i32(b) + 8), 0x328168, b, 0x423978 /* "system" */);
    } else {
        v27 = call_at(i32(i32(b) + 0x14), 0x328150, b, 0x423978 /* "system" */);
    }
    int32_t v37 = call(f_003032B0, 0x328170, v27);
    int32_t v45 = i32(i32(b) + 0x28);
    scrolling_effect::system(self) = v37;
    Num r50 = call_f_at(v45, 0x328194, b, 0x423980 /* "dist" */, Num(1000.0f));
    int32_t v56 = i32(i32(b) + 0x28);
    scrolling_effect::reach_squared(self) = r50 * r50;
    call_at(v56, 0x3281BC, b, 0x423988 /* "random_scalar" */, Num(1.0f));
    v60 = result();
    r62 = result_f();
    scrolling_effect::random_scalar(self) = r62;
    if (v18 != 0) {
        v60 = call_at(i32(i32(b) + 0x54), 0x3281E0, b, 0x423998 /* "period" */);
        if (v60 != 0) {
            int32_t v78 = call_at(i32(i32(b) + 0x54), 0x3281FC, b, 0x423998 /* "period" */);
            return tail(frame, f_0032A0E0, self, v78);
        }
    }
    return ret(v60);
}
DECOMP_PORT(003280F8, kDiffNoResult)

// LightBugsDestroy
static void decomp_00328240(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423BE0;
    call(f_00351320, 0x32826C, i32(self + 0x40));
    i32(self + 0x40) = -1;
    return tail(frame, f_0032A950, self, b);
}
DECOMP_PORT(00328240, 0)

// LightBugsStep
static void decomp_00328290(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v15 = call(f_00329EE8, 0x3282C4, self);
    int32_t v19 = light_bugs::detail_count(self);
    if (v15 != v19) {
        v19 = 0x20;
        int32_t v22 = quotient(0x20, v15 + 1);
        int32_t v24 = light_bugs::step_count(self);
        int32_t v29 = 0;
        Num r31 = 1.0f - (x0 + x0);
        light_bugs::step_count(self) = v24 + 1;
        if (v22 > 0) {
            int32_t v33 = self + 0x68;
            int32_t v34 = self + 0x5C;
            for (;;) {
                if (u8(v34 + 0x18) == 0) {
                    if ((v24 & 0x1F) != v29) {
                        ++v29;
                    } else {
                        call(f_003289B0, 0x328410, self, v34);
                        ++v29;
                    }
                } else {
                    ++v29;
                    f32(frame.sp) = call_f(f_002E8648, 0x32833C, Num(-0.4f), Num(0.4f));
                    f32(frame.sp + 4) = call_f(f_002E8648, 0x32835C, Num(-0.4f), Num(0.4f));
                    Num r62 = call_f(f_002E8648, 0x32837C, Num(-0.4f), Num(0.4f));
                    Num r73 = f32(frame.sp) + f32(v33) * r31;
                    Num r74 = f32(v33 - 0xC);
                    Num r75 = f32(frame.sp + 4) + f32(v33 + 4) * r31;
                    Num r76 = f32(v33 - 8);
                    Num r77 = r62 + f32(v33 + 8) * r31;
                    Num r78 = f32(v33 - 4);
                    f32(frame.sp + 8) = r62;
                    f32(v33) = r73;
                    f32(v33 + 4) = r75;
                    f32(v33 + 8) = r77;
                    f32(v33 - 0xC) = r74 + r73 * x0;
                    f32(v33 - 8) = r76 + r75 * x0;
                    f32(v33 - 4) = r78 + r77 * x0;
                    i8(v33 + 0xC) = call(f_00328B98, 0x3283F4, self, v34);
                }
                v33 += 0x1C;
                v19 = v29 < v22;
                v34 += 0x1C;
                if (v19 == 0) break;
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(00328290, 0)

// LightBugsRestart
static void decomp_00328450(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v16;
    int32_t v17;
    int32_t v19;
    int32_t v22;
    int32_t v24;
    int32_t v25;
    int32_t v30;
    int32_t v31;
    int32_t v32;
    int32_t v35;
    int32_t v44;
    uint64_t v68;
    int32_t v70;
    int32_t v72;
    v10 = call(f_00329EE8, 0x328474, self);
    v16 = v10 + 1;
    if (v10 != light_bugs::detail_count(self)) {
        v17 = 0;
        v19 = quotient(0x20, v16);
        v22 = 0;
        if (v19 > 0) {
            v24 = self + 0x74;
            v25 = v19 & 3;
            if (v19 > 0) {
                if (v25 == 0) {
                    v32 = u8(v24);
                    goto L328510;
                }
                if (v25 < 2) {
                    v31 = u8(v24);
                    goto L3284FC;
                }
                if (v25 < 3) {
                    v30 = u8(v24);
                } else {
                    v24 = self + 0x90;
                    v22 = u8(self + 0x74) != 0;
                    v17 = 1;
                    if (v22 != 0) goto L328570;
                    v30 = u8(v24);
                }
                ++v17;
                v22 = v30 != 0 ? 1 : v22;
                v24 += 0x1C;
                if (v22 != 0) goto L328570;
            }
            v31 = u8(v24);
L3284FC:
            ++v17;
            v24 += 0x1C;
            v22 = v31 != 0 ? 1 : v22;
L328558:
            for (;;) {
                v16 = v17 < v19;
                if (v22 != 0) goto L328570;
                if (v16 != 0) {
                    v32 = u8(v24);
                    break;
                }
                if (v22 == 0) return ret(v16);
                goto L328570;
            }
L328510:
            v35 = v17 + 1;
            if ((v32 != 0 ? 1 : v22) == 0 && u8(v24 + 0x1C) == 0 && u8(v24 + 0x38) == 0) {
                v44 = u8(v24 + 0x54);
                v24 += 0x70;
                v17 = v35 + 3;
                v22 = v44 != 0;
                goto L328558;
            }
L328570:
            call(f_0034F760, 0x328578);
            call(f_0034DFE0, 0x328580, 8);
            call(f_00363FB0, 0x328588, 1);
            call(f_0034F8D0, 0x328590, i32(self + 0x40));
            if (call(f_00363F48, 0x328598, v19) != 0) {
                if (v19 > 0) {
                    v68 = (uint64_t)((int64_t)0xFC << 0x20) | 0xFC;
                    v70 = self + 0x5C;
                    if (v19 > 0 && (v19 & 1) == 0) {
                        v72 = 0;
                    } else {
                        if (u8(v70 + 0x18) != 0 && call(f_00363DE8, 0x32860C, words_right(low_halves((uint64_t)((int64_t)u8(v70 + 0x18) << 0x20) | 0xFF, v68), 1), 0, Num(0.075f), Num(f32(self + 0x5C)), Num(f32(v70 + 4)), Num(f32(v70 + 8))) == 0) goto L3286CC;
                        v70 = self + 0x78;
                        if (1 >= v19) goto L3286CC;
                        v72 = 1;
                    }
                    for (;;) {
                        if (u8(v70 + 0x18) != 0 && call(f_00363DE8, 0x328668, words_right(low_halves((uint64_t)((int64_t)u8(v70 + 0x18) << 0x20) | 0xFF, v68), 1), v72, Num(0.075f), Num(f32(v70)), Num(f32(v70 + 4)), Num(f32(v70 + 8))) == 0) break;
                        if (u8(v70 + 0x34) != 0 && call(f_00363DE8, 0x3286B4, words_right(low_halves((uint64_t)((int64_t)u8(v70 + 0x34) << 0x20) | 0xFF, v68), 1), v72 + 1, Num(0.075f), Num(f32(v70 + 0x1C)), Num(f32(v70 + 0x20)), Num(f32(v70 + 0x24))) == 0) break;
                        v72 += 2;
                        v70 += 0x38;
                        if (v72 >= v19) break;
                    }
                }
L3286CC:
                call(f_00363F18, 0x3286D4);
            }
            call(f_0034F888, 0x3286DC);
            call(f_00363FB0, 0x3286E4, 0);
            return tail(frame, f_0034F710);
        }
    }
    return ret(v16);
}
DECOMP_PORT(00328450, 0)

// LightBugsEnable
static void decomp_00328728(void) {
    return tail(f_00331DF0, 0x4239B8 /* "trackefx: Enable is not supported by this effect" */);
}
DECOMP_PORT(00328728, 0)

// LightBugsSetPlace
static void decomp_00328738(void) {
    return tail(f_00331DF0, 0x4239F0 /* "trackefx: SetFrame is not supported by this effect" */);
}
DECOMP_PORT(00328738, 0)

// LightBugsLoadSettings
static void decomp_00328748(void) {
    return tail(f_00331DF0, 0x423A28 /* "trackefx: light-bugs must be created using mkworld data" */);
}
DECOMP_PORT(00328748, 0)

// LightBugsCreate
static void decomp_00328758(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v13 = i32(b + 0x28);
    u64(self + 0x28) = u64(b + 0x20);
    i32(self + 0x30) = v13;
    Num r18 = f32(b + 0x2C);
    Num r19 = f32(b + 0x34);
    Num r20 = f32(b + 0x30);
    Num r24 = rsqrt(1.0f, r18 * r18 + r20 * r20 + r19 * r19);
    Num r25 = r18 * r24;
    f32(frame.sp) = r25;
    Num r26 = -r25;
    Num r28 = f32(b + 0x30) * r24;
    f32(frame.sp + 4) = r28;
    Num r29 = f32(b + 0x34);
    f32(frame.sp + 0x14) = r26;
    Num r30 = r29 * r24;
    f32(frame.sp + 0x18) = r28;
    Num r31 = -r30;
    f32(frame.sp + 8) = r30;
    f32(frame.sp + 0x10) = r31;
    int32_t v33 = i32(frame.sp + 8);
    u64(self + 0x10) = u64(frame.sp);
    i32(self + 0x18) = v33;
    if (self + 4 != frame.sp && self + 4 != frame.sp + 0x10) {
        light_bugs::place_x_x(self) = r28 * r28 - r30 * r26;
        light_bugs::place_x_y(self) = r30 * r31 - r25 * r28;
        light_bugs::place_x_z(self) = f32(frame.sp) * f32(frame.sp + 0x14) - f32(frame.sp + 4) * f32(frame.sp + 0x10);
    } else {
        light_bugs::place_x_x(self) = r28 * r28 - r30 * r26;
        light_bugs::place_x_z(self) = r25 * r26 - r28 * r31;
        light_bugs::place_x_y(self) = r30 * r31 - r25 * r28;
    }
    if (self + 0x1C != self + 4 && self + 0x1C != self + 0x10) {
        Num r54 = light_bugs::place_x_z(self);
        light_bugs::place_z_x(self) = light_bugs::place_x_y(self) * light_bugs::place_y_z(self) - r54 * light_bugs::place_y_y(self);
        light_bugs::place_z_y(self) = r54 * light_bugs::place_y_x(self) - light_bugs::place_x_x(self) * light_bugs::place_y_z(self);
        light_bugs::place_z_z(self) = light_bugs::place_x_x(self) * light_bugs::place_y_y(self) - light_bugs::place_x_y(self) * light_bugs::place_y_x(self);
    } else {
        Num r69 = light_bugs::place_y_y(self);
        Num r70 = light_bugs::place_y_z(self);
        Num r71 = light_bugs::place_x_y(self);
        Num r72 = light_bugs::place_x_z(self);
        Num r73 = light_bugs::place_y_x(self);
        Num r76 = light_bugs::place_x_x(self);
        light_bugs::place_z_x(self) = r71 * r70 - r72 * r69;
        light_bugs::place_z_z(self) = r76 * r69 - r71 * r73;
        light_bugs::place_z_y(self) = r72 * r73 - r76 * r70;
    }
    Num r81 = f32(b + 0x30);
    Num r83 = f32(b + 0x34);
    Num r85 = f32(b + 0x2C);
    int32_t v92 = i32(i32(c) + 0x14);
    light_bugs::length(self) = sqrt(r85 * r85 + r81 * r81 + r83 * r83);
    light_bugs::radius_at_lamp(self) = f32(b + 0x38);
    light_bugs::radius_at_end(self) = f32(b + 0x3C);
    int32_t v96 = call_at(v92, 0x32895C, c, 0x423A60 /* "texture" */, c, b + 0x2C, b);
    int32_t v101 = call(f_00355290, 0x328968, v96, 0);
    int32_t v104 = i32(c);
    light_bugs::step_count(self) = 0;
    int32_t v107 = i32(v104 + 0x54);
    i32(self + 0x40) = v101;
    int32_t v110 = call_at(v107, 0x328988, c, 0x423A68 /* "lod" */, v104);
    call(f_00329E20, 0x328994, self, v110);
    return ret(call(f_00329F58, 0x32899C, self));
}
DECOMP_PORT(00328758, 0)

// LightBugsPlaceOne
static void decomp_003289B0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r17 = call_f(f_002E8648, 0x3289E4, Num(0.0f), Num(light_bugs::length(self)));
    Num r20 = light_bugs::radius_at_lamp(self);
    Num r33 = call_f(f_002E8648, 0x328A1C, Num(0.0f), Num((r20 + (light_bugs::radius_at_end(self) - r20) * (r17 / light_bugs::length(self))) * 0.7071f));
    Num r35 = -r33;
    f32(frame.sp) = call_f(f_002E8648, 0x328A30, r35, r33);
    f32(frame.sp + 4) = r17;
    Num r45 = call_f(f_002E8648, 0x328A44, r35, r33);
    f32(frame.sp + 8) = r45;
    if (b != frame.sp) {
        Num r68 = f32(frame.sp);
        Num r69 = f32(frame.sp + 4);
        f32(b) = r68 * light_bugs::place_x_x(self) + r69 * light_bugs::place_y_x(self) + r45 * light_bugs::place_z_x(self);
        f32(b + 4) = r68 * light_bugs::place_x_y(self) + r69 * light_bugs::place_y_y(self) + r45 * light_bugs::place_z_y(self);
        f32(b + 8) = r68 * light_bugs::place_x_z(self) + r69 * light_bugs::place_y_z(self) + r45 * light_bugs::place_z_z(self);
    } else {
        Num r50 = f32(frame.sp);
        Num r51 = f32(frame.sp + 4);
        Num r56 = light_bugs::place_x_z(self);
        Num r57 = light_bugs::place_y_z(self);
        Num r58 = light_bugs::place_z_z(self);
        Num r59 = light_bugs::place_y_x(self);
        Num r63 = light_bugs::place_z_x(self);
        Num r64 = light_bugs::place_x_x(self);
        f32(frame.sp + 4) = r50 * light_bugs::place_x_y(self) + r51 * light_bugs::place_y_y(self) + r45 * light_bugs::place_z_y(self);
        f32(frame.sp) = r50 * r64 + r51 * r59 + r45 * r63;
        f32(frame.sp + 8) = r50 * r56 + r51 * r57 + r45 * r58;
    }
    Num r94 = f32(b + 8);
    f32(b) = f32(b) + light_bugs::x(self);
    f32(b + 4) = f32(b + 4) + light_bugs::y(self);
    Num r97 = light_bugs::z(self);
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    f32(b + 8) = r94 + r97;
    int32_t v100 = i32(frame.sp + 0x18);
    u64(b + 0xC) = u64(frame.sp + 0x10);
    i32(b + 0x14) = v100;
    int32_t v102 = call(f_00328B98, 0x328B74, self, b);
    i8(b + 0x18) = v102;
    return ret(v102);
}
DECOMP_PORT(003289B0, kDiffNoResult)

// LightBugsStepOne
static void decomp_00328B98(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r7 = light_bugs::place_y_x(self);
    Num r9 = f32(b) - light_bugs::x(self);
    Num r10 = f32(b + 4);
    Num r11 = f32(b + 8);
    f32(frame.sp) = r9;
    Num r14 = r10 - light_bugs::y(self);
    f32(frame.sp + 4) = r14;
    Num r16 = r11 - light_bugs::z(self);
    f32(frame.sp + 8) = r16;
    Num r21 = r9 * r7 + r14 * light_bugs::place_y_y(self) + r16 * light_bugs::place_y_z(self);
    int32_t v23 = 0;
    if (!(r21 < 0.0f)) {
        Num r24 = light_bugs::length(self);
        if (!(r24 < r21)) {
            Num r26 = -r21;
            Num r27 = light_bugs::radius_at_lamp(self);
            Num r28 = r21 / r24;
            Num r29 = light_bugs::radius_at_end(self);
            Num r32 = r9 + r7 * r26;
            f32(frame.sp + 0x10) = r32;
            Num r34 = r27 + (r29 - r27) * r28;
            Num r38 = r14 + light_bugs::place_y_y(self) * r26;
            f32(frame.sp + 0x14) = r38;
            Num r41 = r16 + light_bugs::place_y_z(self) * r26;
            Num r44 = r32 * r32 + r38 * r38 + r41 * r41;
            f32(frame.sp + 0x18) = r41;
            if (!(r34 * r34 < r44)) v23 = to_int((1.0f - r28 * 0.5f) * ((1.0f - sqrt(r44) / r34) * 255.0f)) & 0xFF;
        }
    }
    return ret(v23);
}
DECOMP_PORT(00328B98, 0)

// SwingingTrackEffectDestroy
static void decomp_00328CD0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423BB0;
    call(f_0034B968, 0x328CFC, swinging_effect::model(self));
    return tail(frame, f_0032A950, self, b);
}
DECOMP_PORT(00328CD0, 0)

// SwingingTrackEffectStep
static void decomp_00328D18(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r15;
    if (swinging_effect::has_limit(self) == 0) {
        r15 = x0 * swinging_effect::speed(self);
    } else {
        Num r9 = swinging_effect::direction(self);
        Num r13 = swinging_effect::angle(self);
        Num r14 = swinging_effect::max_angle(self);
        r15 = r9 * x0 * swinging_effect::speed(self);
        Num r17 = r13 + r15;
        if (!(r14 * r14 < r17 * r17)) {
            swinging_effect::angle(self) = r17;
        } else {
            Num r22 = -1.0f;
            Num r27 = r9 * (r14 + r14 - abs(r17));
            r15 = r27 - r13;
            swinging_effect::angle(self) = r27;
            if (0.0f < r9) r22 = 1.0f;
            swinging_effect::direction(self) = -r22;
        }
    }
    Num r34 = call_f(f_0039BB28, 0x328DC0, r15);
    Num r39 = call_f(f_0039BD68, 0x328DCC, r15);
    Num r40 = -r39;
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = r34;
    f32(frame.sp + 0x18) = r39;
    f32(frame.sp + 0x20) = r34;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 8) = r40;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x1C) = 0;
    Num r44 = f32(frame.sp + 4);
    Num r45 = swinging_effect::turned_x_x(self);
    Num r46 = swinging_effect::turned_y_x(self);
    Num r47 = swinging_effect::turned_z_x(self);
    Num r54 = swinging_effect::turned_x_y(self);
    Num r58 = swinging_effect::turned_y_y(self);
    Num r59 = swinging_effect::turned_z_y(self);
    Num r60 = swinging_effect::turned_x_z(self);
    Num r64 = swinging_effect::turned_y_z(self);
    Num r68 = swinging_effect::turned_z_z(self);
    Num r74 = r60 * r39 + r64 * r44 + r68 * r34;
    swinging_effect::turned_x_x(self) = r45 * r34 + r46 * r44 + r47 * r40;
    swinging_effect::turned_x_z(self) = r60 * r34 + r64 * r44 + r68 * r40;
    swinging_effect::turned_z_z(self) = r74;
    swinging_effect::turned_y_x(self) = r45 * r44 + r46 * 1.0f + r47 * r44;
    swinging_effect::turned_z_x(self) = r45 * r39 + r46 * r44 + r47 * r34;
    swinging_effect::turned_x_y(self) = r54 * r34 + r58 * r44 + r59 * r40;
    swinging_effect::turned_y_y(self) = r54 * r44 + r58 * 1.0f + r59 * r44;
    swinging_effect::turned_z_y(self) = r54 * r39 + r58 * r44 + r59 * r34;
    swinging_effect::turned_y_z(self) = r60 * r44 + r64 * 1.0f + r68 * r44;
    return ret_f(r74, self + 8);
}
DECOMP_PORT(00328D18, kDiffFloatRet)

// SwingingTrackEffectDraw
static void decomp_00328ED0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    if (frame.sp + 0x24 != self + 0x2C) {
        Num r32 = swinging_effect::offset_x(self);
        f32(frame.sp + 0x24) = r32 * swinging_effect::place_x_x(self) + swinging_effect::offset_y(self) * swinging_effect::place_y_x(self) + swinging_effect::offset_z(self) * swinging_effect::place_z_x(self);
        f32(frame.sp + 0x28) = r32 * swinging_effect::place_x_y(self) + swinging_effect::offset_y(self) * swinging_effect::place_y_y(self) + swinging_effect::offset_z(self) * swinging_effect::place_z_y(self);
        f32(frame.sp + 0x2C) = r32 * swinging_effect::place_x_z(self) + swinging_effect::offset_y(self) * swinging_effect::place_y_z(self) + swinging_effect::offset_z(self) * swinging_effect::place_z_z(self);
    } else {
        Num r11 = swinging_effect::offset_x(self);
        Num r12 = f32(frame.sp + 0x28);
        Num r13 = f32(frame.sp + 0x2C);
        Num r20 = swinging_effect::place_x_z(self);
        Num r21 = swinging_effect::place_y_z(self);
        Num r22 = swinging_effect::place_z_z(self);
        Num r23 = swinging_effect::place_y_x(self);
        Num r27 = swinging_effect::place_z_x(self);
        Num r28 = swinging_effect::place_x_x(self);
        f32(frame.sp + 0x28) = r11 * swinging_effect::place_x_y(self) + r12 * swinging_effect::place_y_y(self) + r13 * swinging_effect::place_z_y(self);
        swinging_effect::offset_x(self) = r11 * r28 + r12 * r23 + r13 * r27;
        f32(frame.sp + 0x2C) = r11 * r20 + r12 * r21 + r13 * r22;
    }
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + swinging_effect::x(self);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + swinging_effect::y(self);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + swinging_effect::z(self);
    if (frame.sp != self + 8 && frame.sp != self + 0x38) {
        Num r67 = swinging_effect::place_x_x(self);
        Num r68 = swinging_effect::turned_x_x(self);
        f32(frame.sp) = r67 * r68 + swinging_effect::place_y_x(self) * swinging_effect::turned_x_y(self) + swinging_effect::place_z_x(self) * swinging_effect::turned_x_z(self);
        f32(frame.sp + 0xC) = r67 * swinging_effect::turned_y_x(self) + swinging_effect::place_y_x(self) * swinging_effect::turned_y_y(self) + swinging_effect::place_z_x(self) * swinging_effect::turned_y_z(self);
        f32(frame.sp + 0x18) = r67 * swinging_effect::turned_z_x(self) + swinging_effect::place_y_x(self) * swinging_effect::turned_z_y(self) + swinging_effect::place_z_x(self) * swinging_effect::turned_z_z(self);
        f32(frame.sp + 4) = swinging_effect::place_x_y(self) * r68 + swinging_effect::place_y_y(self) * swinging_effect::turned_x_y(self) + swinging_effect::place_z_y(self) * swinging_effect::turned_x_z(self);
        f32(frame.sp + 0x10) = swinging_effect::place_x_y(self) * swinging_effect::turned_y_x(self) + swinging_effect::place_y_y(self) * swinging_effect::turned_y_y(self) + swinging_effect::place_z_y(self) * swinging_effect::turned_y_z(self);
        f32(frame.sp + 0x1C) = swinging_effect::place_x_y(self) * swinging_effect::turned_z_x(self) + swinging_effect::place_y_y(self) * swinging_effect::turned_z_y(self) + swinging_effect::place_z_y(self) * swinging_effect::turned_z_z(self);
        f32(frame.sp + 8) = swinging_effect::place_x_z(self) * r68 + swinging_effect::place_y_z(self) * swinging_effect::turned_x_y(self) + swinging_effect::place_z_z(self) * swinging_effect::turned_x_z(self);
        f32(frame.sp + 0x14) = swinging_effect::place_x_z(self) * swinging_effect::turned_y_x(self) + swinging_effect::place_y_z(self) * swinging_effect::turned_y_y(self) + swinging_effect::place_z_z(self) * swinging_effect::turned_y_z(self);
        f32(frame.sp + 0x20) = swinging_effect::place_x_z(self) * swinging_effect::turned_z_x(self) + swinging_effect::place_y_z(self) * swinging_effect::turned_z_y(self) + swinging_effect::place_z_z(self) * swinging_effect::turned_z_z(self);
    } else {
        Num r144 = swinging_effect::turned_z_y(self);
        Num r145 = swinging_effect::turned_z_z(self);
        Num r146 = swinging_effect::place_z_z(self);
        Num r147 = swinging_effect::turned_z_x(self);
        Num r148 = swinging_effect::place_x_y(self);
        Num r149 = swinging_effect::place_y_y(self);
        Num r150 = swinging_effect::place_z_y(self);
        Num r151 = swinging_effect::place_x_z(self);
        Num r155 = swinging_effect::place_y_z(self);
        Num r156 = swinging_effect::place_y_x(self);
        Num r160 = swinging_effect::place_z_x(self);
        Num r161 = swinging_effect::place_x_x(self);
        Num r162 = swinging_effect::turned_x_y(self);
        Num r166 = swinging_effect::turned_x_z(self);
        Num r167 = swinging_effect::turned_y_x(self);
        Num r168 = swinging_effect::turned_y_y(self);
        Num r169 = swinging_effect::turned_y_z(self);
        Num r170 = swinging_effect::turned_x_x(self);
        f32(frame.sp + 0x20) = r151 * r147 + r155 * r144 + r146 * r145;
        f32(frame.sp) = r161 * r170 + r156 * r162 + r160 * r166;
        f32(frame.sp + 0xC) = r161 * r167 + r156 * r168 + r160 * r169;
        f32(frame.sp + 0x18) = r161 * r147 + r156 * r144 + r160 * r145;
        f32(frame.sp + 4) = r148 * r170 + r149 * r162 + r150 * r166;
        f32(frame.sp + 0x10) = r148 * r167 + r149 * r168 + r150 * r169;
        f32(frame.sp + 0x1C) = r148 * r147 + r149 * r144 + r150 * r145;
        f32(frame.sp + 8) = r151 * r170 + r155 * r162 + r146 * r166;
        f32(frame.sp + 0x14) = r151 * r167 + r155 * r168 + r146 * r169;
    }
    return ret(call(f_0034BF78, 0x329248, swinging_effect::model(self), frame.sp));
}
DECOMP_PORT(00328ED0, 0)

// SwingingTrackEffectLoadSettings
static void decomp_00329260(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r64;
    Num r75;
    int32_t v19;
    Num r90;
    Num r91;
    Num r92;
    Num r93;
    Num r94;
    Num r97;
    Num r36;
    Num r38;
    Num r39;
    Num r43;
    Num r44;
    Num r45;
    Num r46;
    Num r47;
    Num r48;
    uint64_t v49;
    int32_t v50;
    Num r51;
    Num r52;
    call_at(i32(i32(b) + 0x34), 0x329290, frame.sp, b, 0x423968 /* "offset" */);
    v19 = i32(frame.sp + 8);
    u64(self + 0x2C) = u64(frame.sp);
    i32(self + 0x34) = v19;
    call_at(i32(i32(b) + 0x34), 0x3292C4, frame.sp + 0x10, b, 0x423AA8 /* "axis" */);
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    r36 = f32(frame.sp);
    r38 = f32(frame.sp + 4);
    r39 = f32(frame.sp + 8);
    r43 = rsqrt(1.0f, r36 * r36 + r38 * r38 + r39 * r39);
    r44 = r36 * r43;
    r45 = r39 * r43;
    r46 = r38 * r43;
    r47 = -r44;
    f32(frame.sp + 0x20) = r44;
    r48 = -r45;
    f32(frame.sp + 0x28) = r45;
    f32(frame.sp + 0x24) = r46;
    f32(frame.sp + 0x34) = r47;
    f32(frame.sp + 0x38) = r46;
    f32(frame.sp + 0x30) = r48;
    v49 = u64(frame.sp + 0x20);
    v50 = i32(frame.sp + 0x28);
    u64(self + 0x14) = v49;
    i32(self + 0x1C) = v50;
    if (self + 8 == frame.sp + 0x20) {
        r51 = f32(frame.sp + 0x28);
    } else {
        if (self + 8 != frame.sp + 0x30) {
            r52 = f32(frame.sp + 0x28);
            swinging_effect::turned_x_x(self) = f32(frame.sp + 0x24) * r46 - r52 * r47;
            swinging_effect::turned_x_y(self) = r52 * r48 - r44 * r46;
            swinging_effect::turned_x_z(self) = f32(frame.sp + 0x20) * f32(frame.sp + 0x34) - f32(frame.sp + 0x24) * f32(frame.sp + 0x30);
            goto L3293C8;
        }
        r51 = f32(frame.sp + 0x28);
    }
    r64 = f32(frame.sp + 0x24);
    swinging_effect::turned_x_x(self) = r64 * r46 - r51 * r47;
    swinging_effect::turned_x_y(self) = r51 * r48 - r44 * r46;
    swinging_effect::turned_x_z(self) = r44 * r47 - r64 * r48;
L3293C8:
    if (self + 0x20 != self + 8 && self + 0x20 != self + 0x14) {
        r75 = swinging_effect::turned_x_z(self);
        swinging_effect::turned_z_x(self) = swinging_effect::turned_x_y(self) * swinging_effect::turned_y_z(self) - r75 * swinging_effect::turned_y_y(self);
        swinging_effect::turned_z_y(self) = r75 * swinging_effect::turned_y_x(self) - swinging_effect::turned_x_x(self) * swinging_effect::turned_y_z(self);
        swinging_effect::turned_z_z(self) = swinging_effect::turned_x_x(self) * swinging_effect::turned_y_y(self) - swinging_effect::turned_x_y(self) * swinging_effect::turned_y_x(self);
    } else {
        r90 = swinging_effect::turned_y_y(self);
        r91 = swinging_effect::turned_y_z(self);
        r92 = swinging_effect::turned_x_y(self);
        r93 = swinging_effect::turned_x_z(self);
        r94 = swinging_effect::turned_y_x(self);
        r97 = swinging_effect::turned_x_x(self);
        swinging_effect::turned_z_x(self) = r92 * r91 - r93 * r90;
        swinging_effect::turned_z_z(self) = r97 * r90 - r92 * r94;
        swinging_effect::turned_z_y(self) = r93 * r94 - r97 * r91;
    }
    call(f_00329728, 0x329474, self, b, v49, v50);
    u64(self + 0x38) = u64(self + 8);
    u64(self + 0x40) = u64(self + 0x10);
    u64(self + 0x48) = u64(self + 0x18);
    u64(self + 0x50) = u64(self + 0x20);
    u64(self + 0x58) = u64(self + 0x28);
    u64(self + 0x60) = u64(self + 0x30);
    i32(self + 0x6C) = 1;
    return ret(1);
}
DECOMP_PORT(00329260, 0)

// SwingingTrackEffectCreate
static void decomp_003294F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = i32(b + 0x48);
    u64(self + 0x2C) = u64(b + 0x40);
    i32(self + 0x34) = v10;
    Num r14 = f32(b + 0x4C);
    Num r15 = f32(b + 0x54);
    Num r18 = f32(b + 0x50);
    Num r22 = rsqrt(1.0f, r14 * r14 + r18 * r18 + r15 * r15);
    Num r23 = r14 * r22;
    f32(frame.sp) = r23;
    Num r24 = -r23;
    Num r26 = f32(b + 0x50) * r22;
    f32(frame.sp + 4) = r26;
    Num r27 = f32(b + 0x54);
    f32(frame.sp + 0x14) = r24;
    Num r28 = r27 * r22;
    f32(frame.sp + 0x18) = r26;
    Num r29 = -r28;
    f32(frame.sp + 8) = r28;
    f32(frame.sp + 0x10) = r29;
    int32_t v31 = i32(frame.sp + 8);
    u64(self + 0x14) = u64(frame.sp);
    i32(self + 0x1C) = v31;
    if (self + 8 != frame.sp && self + 8 != frame.sp + 0x10) {
        swinging_effect::turned_x_x(self) = r26 * r26 - r28 * r24;
        swinging_effect::turned_x_y(self) = r28 * r29 - r23 * r26;
        swinging_effect::turned_x_z(self) = f32(frame.sp) * f32(frame.sp + 0x14) - f32(frame.sp + 4) * f32(frame.sp + 0x10);
    } else {
        swinging_effect::turned_x_x(self) = r26 * r26 - r28 * r24;
        swinging_effect::turned_x_z(self) = r23 * r24 - r26 * r29;
        swinging_effect::turned_x_y(self) = r28 * r29 - r23 * r26;
    }
    if (self + 0x20 != self + 8 && self + 0x20 != self + 0x14) {
        Num r52 = swinging_effect::turned_x_z(self);
        swinging_effect::turned_z_x(self) = swinging_effect::turned_x_y(self) * swinging_effect::turned_y_z(self) - r52 * swinging_effect::turned_y_y(self);
        swinging_effect::turned_z_y(self) = r52 * swinging_effect::turned_y_x(self) - swinging_effect::turned_x_x(self) * swinging_effect::turned_y_z(self);
        swinging_effect::turned_z_z(self) = swinging_effect::turned_x_x(self) * swinging_effect::turned_y_y(self) - swinging_effect::turned_x_y(self) * swinging_effect::turned_y_x(self);
    } else {
        Num r67 = swinging_effect::turned_y_y(self);
        Num r68 = swinging_effect::turned_y_z(self);
        Num r69 = swinging_effect::turned_x_y(self);
        Num r70 = swinging_effect::turned_x_z(self);
        Num r71 = swinging_effect::turned_y_x(self);
        Num r74 = swinging_effect::turned_x_x(self);
        swinging_effect::turned_z_x(self) = r69 * r68 - r70 * r67;
        swinging_effect::turned_z_z(self) = r74 * r67 - r69 * r71;
        swinging_effect::turned_z_y(self) = r70 * r71 - r74 * r68;
    }
    call(f_00329728, 0x3296AC, self, c, v31);
    u64(self + 0x38) = u64(self + 8);
    u64(self + 0x40) = u64(self + 0x10);
    u64(self + 0x48) = u64(self + 0x18);
    u64(self + 0x50) = u64(self + 0x20);
    u64(self + 0x58) = u64(self + 0x28);
    u64(self + 0x60) = u64(self + 0x30);
    i32(self + 0x6C) = 1;
    return ret(1);
}
DECOMP_PORT(003294F0, 0)

// SwingingTrackEffectReadModel
static void decomp_00329728(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15 = call_at(i32(i32(b) + 0x14), 0x329758, b, 0x423AB0 /* "model" */);
    int32_t v19 = call(f_0034CE78, 0x329760, v15);
    int32_t v22 = i32(b);
    swinging_effect::model(self) = v19;
    swinging_effect::speed(self) = call_f_at(i32(v22 + 0x24), 0x32977C, b, 0x423AB8 /* "rads_per_sec" */);
    return tail(frame, f_003297A0, self, b);
}
DECOMP_PORT(00329728, kDiffNoResult)

// SwingingTrackEffectReadLimits
static void decomp_003297A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16 = call_at(i32(i32(b) + 0x30), 0x3297D4, b, 0x423AC8 /* "limit_to_arc" */, 0);
    if (v16 != 0) {
        int32_t v20 = i32(b);
        swinging_effect::angle(self) = 0.0f;
        Num r27 = call_f_at(i32(v20 + 0x24), 0x3297F4, b, 0x423AD8 /* "max_angle" */);
        swinging_effect::has_limit(self) = 1;
        swinging_effect::direction(self) = 1.0f;
        swinging_effect::max_angle(self) = r27;
        if (!(r27 < 0.0f)) {
            v16 = 0;
            if (!(abs(r27) <= 1.1920929e-07f)) return ret(v16);
        }
        return tail(frame, f_00331DF0, 0x423AE8 /* "trackefx: zero or negative max_angle!" */);
    }
    swinging_effect::has_limit(self) = 0;
    return ret(v16);
}
DECOMP_PORT(003297A0, kDiffNoResult)

// CompositeTrackEffectDestroy
static void decomp_00329880(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423B80;
    int32_t v13 = i32(self + 0x24);
    int32_t v14 = 0;
    if (v13 > 0) {
        int32_t v16 = v14 * 4;
        for (;;) {
            int32_t v18 = i32(self + v16 + 4);
            if (v18 == 0) {
                ++v14;
            } else {
                call_at(i32(i32(v18) + 8), 0x3298E0, v18, 3);
                v13 = i32(self + 0x24);
                ++v14;
            }
            v16 = v14 * 4;
            if (v14 >= v13) break;
        }
    }
    i32(self + 0x24) = 0;
    return tail(frame, f_0032A950, self, b);
}
DECOMP_PORT(00329880, 0)

// CompositeTrackEffectLoadSettings
static void decomp_00329920(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v64;
    int32_t v36;
    int32_t v40;
    int32_t v74;
    int32_t v48;
    int32_t v17;
    int32_t v82;
    int32_t v87;
    int32_t v91;
    v17 = 0;
    i32(self + 0x24) = 0;
    for (;;) {
        if (call_at(i32(i32(b) + 0x58), 0x329A6C, b, v17) == 0 || i32(self + 0x24) >= 8) {
            i32(self + 0x28) = 1;
            return ret(1);
        }
        v36 = v17 + 1;
        v40 = call_at(i32(i32(b) + 0x58), 0x329990, b, v17);
        v48 = call_at(i32(i32(v40) + 8), 0x3299A4, v40);
        if (call(f_003A72D8, 0x3299B4, v48, i32(0x3DC154)) == 0) {
            v74 = 1;
        } else {
            if (call(f_003A72D8, 0x3299CC, v48, i32(0x3DC158)) == 0) {
                v74 = 2;
            } else {
                v64 = 3;
                if (call(f_003A72D8, 0x3299E4, v48, i32(0x3DC15C)) != 0) {
                    v64 = 4;
                    v74 = 0;
                    if (call(f_003A72D8, 0x3299F8, v48, i32(0x3DC160)) != 0) goto L329A14;
                }
                v74 = v64;
            }
        }
        if (v74 == 4) call(f_00331DF0, 0x329A14, 0x423B10 /* "trackefx: nested composite objects are not allowed" */);
L329A14:
        if (v74 == 0) {
            v17 = v36;
        } else {
            v82 = call(f_00327AD8, 0x329A24, v74);
            v87 = i32(v82);
            v91 = i32(v87 + 0x28);
            i32(self + i32(self + 0x24) * 4 + 4) = v82;
            call_at(v91, 0x329A48, v82, v40, v91, v87);
            i32(self + 0x24) = i32(self + 0x24) + 1;
            v17 = v36;
        }
    }
}
DECOMP_PORT(00329920, 0)

// CompositeTrackEffectCreate
static void decomp_00329AC0(void) {
    return tail(f_00331DF0, 0x423B48 /* "trackefx: composite effects cannot be created manually" */);
}
DECOMP_PORT(00329AC0, 0)

// TrackEffectsStaticInit
static void decomp_00329AD0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x329AE4, 0x4AEFE0));
}
DECOMP_PORT(00329AD0, 0)

// CompositeTrackEffectSetPlace
static void decomp_00329AF0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = i32(self + 0x24);
    int32_t i = 0;
    if (v11 > 0) {
        v11 = i * 4;
        for (;;) {
            int32_t v16 = i32(self + v11 + 4);
            int32_t v17 = i32(v16);
            ++i;
            call_at(i32(v17 + 0x24), 0x329B44, v16, b, v17);
            v11 = i * 4;
            if (i >= i32(self + 0x24)) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(00329AF0, 0)

// CompositeTrackEffectDraw
static void decomp_00329B70(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x24);
    int32_t i = 0;
    if (v8 > 0) {
        v8 = i * 4;
        for (;;) {
            int32_t v12 = i32(self + v8 + 4);
            int32_t v13 = i32(v12);
            ++i;
            call_at(i32(v13 + 0x18), 0x329BB8, v12, v13);
            v8 = i * 4;
            if (i >= i32(self + 0x24)) break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(00329B70, 0)

// CompositeTrackEffectRestart
static void decomp_00329BE0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x24);
    int32_t i = 0;
    if (v8 > 0) {
        v8 = i * 4;
        for (;;) {
            int32_t v12 = i32(self + v8 + 4);
            int32_t v13 = i32(v12);
            ++i;
            call_at(i32(v13 + 0x14), 0x329C28, v12, v13);
            v8 = i * 4;
            if (i >= i32(self + 0x24)) break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(00329BE0, 0)

// CompositeTrackEffectStep
static void decomp_00329C50(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t i = 0;
    int32_t v10 = i32(self + 0x24);
    if (v10 > 0) {
        v10 = i * 4;
        for (;;) {
            int32_t v16 = i32(self + v10 + 4);
            int32_t v17 = i32(v16);
            ++i;
            call_at(i32(v17 + 0x10), 0x329CA4, v16, v17, x0);
            v10 = i * 4;
            if (i >= i32(self + 0x24)) break;
        }
    }
    return ret(v10);
}
DECOMP_PORT(00329C50, 0)

// CompositeTrackEffectStop
static void decomp_00329CD0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x24);
    int32_t i = 0;
    if (v8 > 0) {
        v8 = i * 4;
        for (;;) {
            int32_t v12 = i32(self + v8 + 4);
            int32_t v13 = i32(v12);
            ++i;
            call_at(i32(v13 + 0xC), 0x329D18, v12, v13);
            v8 = i * 4;
            if (i >= i32(self + 0x24)) break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(00329CD0, 0)

// CompositeTrackEffectInit
static void decomp_00329D40(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self) = 0x423B80;
    call(f_003A5FD0, 0x329D6C, self + 4, 0, 0x20);
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    return ret(self);
}
DECOMP_PORT(00329D40, 0)

// SwingingTrackEffectInit
static void decomp_00329D88(void) {
    const int32_t self = arg(0);
    swinging_effect::turned_x_x(self) = 1.0f;
    swinging_effect::turned_z_z(self) = 1.0f;
    swinging_effect::turned_x_y(self) = 0.0f;
    swinging_effect::turned_x_z(self) = 0.0f;
    swinging_effect::turned_y_x(self) = 0.0f;
    swinging_effect::turned_y_y(self) = 1.0f;
    swinging_effect::turned_y_z(self) = 0.0f;
    swinging_effect::turned_z_x(self) = 0.0f;
    swinging_effect::turned_z_y(self) = 0.0f;
    swinging_effect::offset_x(self) = 0.0f;
    swinging_effect::offset_z(self) = 0.0f;
    swinging_effect::offset_y(self) = 0.0f;
    swinging_effect::place_x_x(self) = 1.0f;
    swinging_effect::place_z_z(self) = 1.0f;
    swinging_effect::place_x_y(self) = 0.0f;
    swinging_effect::place_x_z(self) = 0.0f;
    swinging_effect::place_y_x(self) = 0.0f;
    swinging_effect::place_y_y(self) = 1.0f;
    swinging_effect::place_y_z(self) = 0.0f;
    swinging_effect::place_z_x(self) = 0.0f;
    swinging_effect::place_z_y(self) = 0.0f;
    swinging_effect::x(self) = 0.0f;
    i32(self) = 0x423BB0;
    swinging_effect::model(self) = -1;
    swinging_effect::z(self) = 0.0f;
    swinging_effect::y(self) = 0.0f;
    i32(self + 0x6C) = 0;
    return ret(self);
}
DECOMP_PORT(00329D88, 0)

// LightBugsReadDistances
static void decomp_00329E20(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    light_bugs::detail_count(self) = 0;
    for (;;) {
        call(f_003A7068, 0x329E60, frame.sp, 0x423A70 /* "lod%d" */, light_bugs::detail_count(self));
        if (call_at(i32(i32(b) + 0xC), 0x329E74, b, frame.sp) == 0) break;
        Num r34 = call_f_at(i32(i32(b) + 0x24), 0x329E8C, b, frame.sp);
        int32_t v35 = light_bugs::detail_count(self);
        f32(self + v35 * 4 + 0x48) = r34 * r34;
        light_bugs::detail_count(self) = v35 + 1;
        if (v35 + 1 >= 4) break;
    }
    int32_t v41 = light_bugs::detail_count(self);
    if (v41 <= 0) v41 = call(f_00331DF0, 0x329EC8, 0x423A78 /* "trackefx: effect needs at least 1 lod distance" */);
    return ret(v41);
}
DECOMP_PORT(00329E20, kDiffNoResult)

// LightBugsDetail
static void decomp_00329EE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v18;
    Num r9 = call_f(f_00327CC0, 0x329F00, self + 0x28);
    int32_t v10 = light_bugs::detail_count(self);
    int32_t i = 0;
    if (v10 > 0) {
        int32_t v14 = i * 4;
        for (;;) {
            v18 = i;
            if (r9 < f32(self + v14 + 0x48)) return ret(v18);
            ++i;
            v14 = i * 4;
            if (i >= v10) break;
        }
    }
    v18 = v10;
    return ret(v18);
}
DECOMP_PORT(00329EE8, 0)

// LightBugsScatter
static void decomp_00329F58(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v54;
    int32_t v7 = 0x1F;
    int32_t v9 = self + 0x74;
    int32_t v11 = self + 0x5C;
    i32(self + 0x3DC) = 0;
    for (;;) {
        if (call(f_0012F4F0, 0x329F94, 0, 4) != 0) {
            i8(v9) = 0;
        } else {
            call(f_003289B0, 0x329FA8, self, v11);
            i32(self + 0x3DC) = i32(self + 0x3DC) + 1;
        }
        int32_t v25 = v11 + 0x1C;
        if (call(f_0012F4F0, 0x329FC4, 0, 4) != 0) {
            i8(v9 + 0x1C) = 0;
        } else {
            call(f_003289B0, 0x329FD8, self, v25);
            i32(self + 0x3DC) = i32(self + 0x3DC) + 1;
        }
        int32_t v38 = v11 + 0x38;
        if (call(f_0012F4F0, 0x329FF4, 0, 4) != 0) {
            i8(v9 + 0x38) = 0;
        } else {
            call(f_003289B0, 0x32A008, self, v38);
            i32(self + 0x3DC) = i32(self + 0x3DC) + 1;
        }
        int32_t v51 = v11 + 0x54;
        v54 = call(f_0012F4F0, 0x32A024, 0, 4);
        if (v54 != 0) {
            i8(v9 + 0x54) = 0;
        } else {
            call(f_003289B0, 0x32A038, self, v51);
            v54 = i32(self + 0x3DC) + 1;
            i32(self + 0x3DC) = v54;
        }
        v9 += 0x70;
        v7 -= 4;
        v11 += 0x70;
        if (v7 < 0) return ret(v54);
    }
}
DECOMP_PORT(00329F58, 0)

// LightBugsStop
static void decomp_0032A078(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    light_bugs::step_count(self) = 0;
    return;
}
DECOMP_PORT(0032A078, 0)

// LightBugsInit
static void decomp_0032A080(void) {
    const int32_t self = arg(0);
    i32(self) = 0x423BE0;
    light_bugs::place_x_x(self) = 1.0f;
    light_bugs::place_z_z(self) = 1.0f;
    light_bugs::place_x_y(self) = 0.0f;
    light_bugs::place_x_z(self) = 0.0f;
    light_bugs::place_y_x(self) = 0.0f;
    light_bugs::place_y_y(self) = 1.0f;
    light_bugs::place_y_z(self) = 0.0f;
    light_bugs::place_z_x(self) = 0.0f;
    light_bugs::place_z_y(self) = 0.0f;
    light_bugs::x(self) = 0.0f;
    light_bugs::z(self) = 0.0f;
    light_bugs::y(self) = 0.0f;
    light_bugs::detail_count(self) = 0;
    i32(self + 0x3DC) = 0;
    return ret(self);
}
DECOMP_PORT(0032A080, 0)

// TrackEffectReadCommon
static void decomp_0032A0E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v36;
    Num r38;
    int32_t v13 = i32(b);
    int32_t v15 = i32(v13 + 0x24);
    i32(self + 8) = i32(self + 8) | 1;
    Num r19 = call_f_at(v15, 0x32A11C, b, 0x4239A0 /* "off" */, v13);
    int32_t v20 = i32(b);
    f32(self + 0x60) = r19;
    Num r28 = call_f_at(i32(v20 + 0x24), 0x32A138, b, 0x4239A8);
    int32_t v33 = i32(i32(b) + 0x28);
    f32(self + 0x64) = r28;
    call_at(v33, 0x32A158, b, 0x4239B0, Num(0.0f));
    v36 = result();
    r38 = result_f();
    f32(self + 0x68) = r38;
    return ret(v36);
}
DECOMP_PORT(0032A0E0, kDiffNoResult)

// ScrollingTrackEffectCreate
static void decomp_0032A170(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9 = i32(b + 0x10);
    u64(self + 0x3C) = u64(b + 8);
    i32(self + 0x44) = v9;
    uint64_t v12 = u64(b + 0x14);
    int32_t v13 = i32(b + 0x1C);
    u64(self + 0x48) = v12;
    i32(self + 0x50) = v13;
    call(f_003280F8, 0x32A1C0, self, c, kKeep, kKeep, v12);
    scrolling_effect::is_on(self) = 1;
    return ret(1);
}
DECOMP_PORT(0032A170, 0)

// ScrollingTrackEffectLoadSettings
static void decomp_0032A1D8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call_at(i32(i32(b) + 0x34), 0x32A208, frame.sp, b, 0x423968 /* "offset" */);
    int32_t v19 = i32(frame.sp + 8);
    u64(self + 0x3C) = u64(frame.sp);
    i32(self + 0x44) = v19;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    int32_t v24 = i32(b);
    uint64_t v25 = u64(frame.sp + 0x20);
    int32_t v26 = i32(frame.sp + 0x28);
    u64(frame.sp + 0x10) = v25;
    i32(frame.sp + 0x18) = v26;
    call_at(i32(v24 + 0x38), 0x32A264, frame.sp, b, 0x423970, frame.sp + 0x10, v25, v26);
    int32_t v35 = i32(frame.sp + 8);
    u64(self + 0x48) = u64(frame.sp);
    i32(self + 0x50) = v35;
    call(f_003280F8, 0x32A288, self, b, v35);
    scrolling_effect::is_on(self) = 1;
    return ret(1);
}
DECOMP_PORT(0032A1D8, 0)

// ScrollingTrackEffectSetPlace
static void decomp_0032A2A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v2 = u64(b + 8);
    uint64_t v3 = u64(b + 0x10);
    uint64_t v4 = u64(b + 0x18);
    u64(self + 0xC) = u64(b);
    u64(self + 0x14) = v2;
    u64(self + 0x1C) = v3;
    u64(self + 0x24) = v4;
    uint64_t v7 = u64(b + 0x28);
    u64(self + 0x2C) = u64(b + 0x20);
    u64(self + 0x34) = v7;
    int32_t v10 = scrolling_effect::flags(self) & -3;
    scrolling_effect::flags(self) = v10;
    return ret(v10);
}
DECOMP_PORT(0032A2A8, 0)

// ScrollingTrackEffectRestart
static void decomp_0032A320(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0032A320, 0)

// ScrollingTrackEffectStop
static void decomp_0032A328(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0032A328, 0)

// ScrollingTrackEffectInit
static void decomp_0032A330(void) {
    const int32_t self = arg(0);
    scrolling_effect::place_x_x(self) = 1.0f;
    scrolling_effect::place_z_z(self) = 1.0f;
    scrolling_effect::place_x_y(self) = 0.0f;
    scrolling_effect::place_x_z(self) = 0.0f;
    scrolling_effect::place_y_x(self) = 0.0f;
    scrolling_effect::place_y_y(self) = 1.0f;
    scrolling_effect::place_y_z(self) = 0.0f;
    scrolling_effect::place_z_x(self) = 0.0f;
    scrolling_effect::place_z_y(self) = 0.0f;
    scrolling_effect::x(self) = 0.0f;
    i32(self) = 0x423C10;
    scrolling_effect::flags(self) = 2;
    scrolling_effect::z(self) = 0.0f;
    scrolling_effect::system(self) = 0;
    scrolling_effect::y(self) = 0.0f;
    scrolling_effect::is_on(self) = 0;
    return ret(self);
}
DECOMP_PORT(0032A330, 0)

// TrackEffectKindOf
static void decomp_0032A398(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    if (call(f_003A72D8, 0x32A3BC, self, i32(0x3DC154)) != 0) {
        int32_t v14 = i32(0x3DC158);
        if (call(f_003A72D8, 0x32A3D8, self, v14) != 0) {
            int32_t v19 = i32(0x3DC15C);
            if (call(f_003A72D8, 0x32A3F0, self, v19) != 0) {
                int32_t v24 = i32(0x3DC160);
                v13 = 0;
                if (call(f_003A72D8, 0x32A408, self, v24) == 0) v13 = 4;
            } else {
                v13 = 3;
            }
        } else {
            v13 = 2;
        }
    } else {
        v13 = 1;
    }
    return ret(v13);
}
DECOMP_PORT(0032A398, 0)

// TrackEffectAdd
static void decomp_0032A428(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = track_effects::count();
    if (v8 >= track_effects::kInlineCap) {
#ifdef DECOMP_PARITY_TEST
        call(f_00331DF0, 0x32A460, 0x423910 /* "trackefx: exceeded track effect limit of %d" */, 0x18);
        v8 = track_effects::count();
#else
        g_track_effects_overflow.push_back(self);
        return ret(0x4AEFE8);
#endif
    }
    track_effects::count() = v8 + 1;
    i32(v8 * 4 + 0x4AEFE8) = self;
    return ret(0x4AEFE8);
}
DECOMP_PORT(0032A428, kDiffNoResult)

// TrackEffectInit
static void decomp_0032A498(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x32A4B4, self, 0, 0x58);
    return ret(self);
}
DECOMP_PORT(0032A498, kDiffNoResult)

// TrackEffectFree
static void decomp_0032A4C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_00327BB8, 0x32A4DC, self);
    if (self != 0) v6 = call_at(i32(i32(self) + 8), 0x32A4F4, self, 3);
    return ret(v6);
}
DECOMP_PORT(0032A4C8, kDiffNoResult)

// TrackEffectFreeAgain
static void decomp_0032A508(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_00327BB8, 0x32A51C, self);
    if (self != 0) v6 = call_at(i32(i32(self) + 8), 0x32A534, self, 3);
    return ret(v6);
}
DECOMP_PORT(0032A508, kDiffNoResult)

// TrackEffectReadAll
static void decomp_0032A548(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v23;
    if (call(f_001326F8, 0x32A578, i32(0x3DC148)) != 0) {
        int32_t v25 = 0;
        int32_t v26 = call(f_00134DD0, 0x32A5A0, i32(0x3DC148));
        if (call_at(i32(i32(v26) + 0x10), 0x32A5B8, v26, self) == 0) {
            call(f_00331E48, 0x32A614, 0x423870 /* "trackefx: could not find effect '%s'" */, self);
        } else {
            v25 = call(f_00327AD8, 0x32A5C8, i32(b));
            int32_t v44 = i32(v25);
            int32_t v49 = call_at(i32(i32(v26) + 8), 0x32A5E4, v26, self);
            call_at(i32(v44 + 0x2C), 0x32A5F8, v25, b, v49);
            call(f_0032A428, 0x32A600, v25);
        }
        call(f_00134D60, 0x32A61C, v26);
        v23 = v25;
    } else {
        call(f_00331E48, 0x32A590, 0x423850 /* "trackefx: could not find '%s'" */, i32(0x3DC148));
        v23 = 0;
    }
    return ret(v23);
}
DECOMP_PORT(0032A548, 0)

// TrackEffectsDraw
static void decomp_0032A640(void) {
    Frame frame(0x50);
    int32_t v2 = 1;
    int32_t i = 0;
    i32(0x3DC16C) = 1;
    if (track_effects::count() > 0) {
        int32_t v13 = i * 4;
        for (;;) {
            int32_t v16 = i32(v13 + 0x4AEFE8);
            ++i;
            call_at(i32(i32(v16) + 0x14), 0x32A69C, v16);
            v2 = i < track_effects::count();
            v13 = i * 4;
            if (v2 == 0) break;
        }
    }
#ifndef DECOMP_PARITY_TEST
    for (size_t oi = 0; oi < g_track_effects_overflow.size(); ++oi) {
        const int32_t eff = g_track_effects_overflow[oi];
        call_at(i32(i32(eff) + 0x14), 0x32A69C, eff);
    }
#endif
    i32(0x3DC16C) = 0;
    return ret(v2);
}
DECOMP_PORT(0032A640, kDiffNoResult)

// TrackEffectsUpdate
static void decomp_0032A6D0(void) {
    Frame frame(0x60);
    int32_t v17;
    Num r10 = call_f(f_002114B0, 0x32A6F0);
    if (!(abs(r10) <= 1.1920929e-07f)) {
        v17 = 1;
        i32(0x3DC168) = 1;
        int32_t i = 0;
        if (track_effects::count() > 0) {
            int32_t v25 = i * 4;
            for (;;) {
                int32_t v29 = i32(v25 + 0x4AEFE8);
                ++i;
                call_at(i32(i32(v29) + 0x10), 0x32A760, v29, r10);
                v17 = i < track_effects::count();
                v25 = i * 4;
                if (v17 == 0) break;
            }
        }
#ifndef DECOMP_PARITY_TEST
        for (size_t oi = 0; oi < g_track_effects_overflow.size(); ++oi) {
            const int32_t eff = g_track_effects_overflow[oi];
            call_at(i32(i32(eff) + 0x10), 0x32A760, eff, r10);
        }
#endif
        i32(0x3DC168) = 0;
    } else {
        v17 = 1;
    }
    return ret(v17);
}
DECOMP_PORT(0032A6D0, kDiffNoResult)

// TrackEffectsReset
static void decomp_0032A798(void) {
    Frame frame(0x50);
    int32_t v2 = 1;
    int32_t i = 0;
    i32(0x3DC170) = 1;
    if (track_effects::count() > 0) {
        int32_t v13 = i * 4;
        for (;;) {
            int32_t v16 = i32(v13 + 0x4AEFE8);
            ++i;
            call_at(i32(i32(v16) + 0xC), 0x32A7F4, v16);
            v2 = i < track_effects::count();
            v13 = i * 4;
            if (v2 == 0) break;
        }
    }
#ifndef DECOMP_PARITY_TEST
    for (size_t oi = 0; oi < g_track_effects_overflow.size(); ++oi) {
        const int32_t eff = g_track_effects_overflow[oi];
        call_at(i32(i32(eff) + 0xC), 0x32A7F4, eff);
    }
#endif
    i32(0x3DC170) = 0;
    return ret(v2);
}
DECOMP_PORT(0032A798, kDiffNoResult)

// TrackEffectsNothing
static void decomp_0032A828(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0032A828, kDiffNoResult)

// TrackEffectsBegin
static void decomp_0032A830(void) {
    Frame frame(0x10);
    int32_t v7 = call(f_003A5FD0, 0x32A84C, 0x4AEFE8, 0, 0x60);
    track_effects::count() = 0;
#ifndef DECOMP_PARITY_TEST
    g_track_effects_overflow.clear();
#endif
    return ret(v7);
}
DECOMP_PORT(0032A830, kDiffNoResult)

// CompositeTrackEffectEnable
static void decomp_0032A860(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x28) = b;
    return;
}
DECOMP_PORT(0032A860, 0)

// CompositeTrackEffectIsEnabled
static void decomp_0032A868(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x28));
}
DECOMP_PORT(0032A868, 0)

// SwingingTrackEffectSetPlace
static void decomp_0032A870(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v2 = u64(b + 8);
    uint64_t v3 = u64(b + 0x10);
    uint64_t v4 = u64(b + 0x18);
    u64(self + 0x38) = u64(b);
    u64(self + 0x40) = v2;
    u64(self + 0x48) = v3;
    u64(self + 0x50) = v4;
    uint64_t v6 = u64(b + 0x20);
    uint64_t v7 = u64(b + 0x28);
    u64(self + 0x58) = v6;
    u64(self + 0x60) = v7;
    return ret(v6);
}
DECOMP_PORT(0032A870, 0)

// SwingingTrackEffectEnable
static void decomp_0032A8D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x6C) = b;
    return;
}
DECOMP_PORT(0032A8D8, 0)

// SwingingTrackEffectIsEnabled
static void decomp_0032A8E0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x6C));
}
DECOMP_PORT(0032A8E0, 0)

// SwingingTrackEffectRestart
static void decomp_0032A8E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0032A8E8, 0)

// SwingingTrackEffectStop
static void decomp_0032A8F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0032A8F0, 0)

// LightBugsIsEnabled
static void decomp_0032A8F8(void) {
    return ret(1);
}
DECOMP_PORT(0032A8F8, 0)

// TrackEffectSetFlag
static void decomp_0032A900(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = i32(self + 8);
    if (c == 0) {
        int32_t v6 = v1 & ~b;
        i32(self + 8) = v6;
        return ret(v6);
    }
    int32_t v4 = v1 | b;
    i32(self + 8) = v4;
    return ret(v4);
}
DECOMP_PORT(0032A900, 0)

// TrackEffectHasFlag
static void decomp_0032A928(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret((i32(self + 8) & b) != 0);
}
DECOMP_PORT(0032A928, 0)

// ScrollingTrackEffectEnable
static void decomp_0032A938(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    scrolling_effect::is_on(self) = b;
    return;
}
DECOMP_PORT(0032A938, 0)

// ScrollingTrackEffectIsEnabled
static void decomp_0032A940(void) {
    const int32_t self = arg(0);
    return ret(scrolling_effect::is_on(self));
}
DECOMP_PORT(0032A940, 0)

// TrackEffectDraw
static void decomp_0032A948(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0032A948, 0)

// TrackEffectDestroy
static void decomp_0032A950(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423C40;
    if ((b & 1) == 0) return ret(0x423C40);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0032A950, 0)
