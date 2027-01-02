// Light an effect throws on the ground.
// Names it looks up (settings, widgets, parts): texture, offset, frequency, radius, min_lap.
// Memory it takes, bytes: "wob fxlight" 36.
// State: 0x3DBFCC, 0x3DBFD0, 0x3DBFC8, 0x4AE938.
// Called by: effects, effect_meshes, race_frame.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E870(void), f_001326F8(void), f_00134D60(void), f_00134DD0(void);
void f_002112E8(void), f_00213238(void), f_00308170(void), f_003081C0(void), f_00308268(void), f_00331E48(void), f_00351320(void);
void f_00355290(void), f_003A5FD0(void), f_003A72D8(void);
}

using namespace decomp_lang;

// ScreenLightAdd
static void decomp_00307B90(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13 = car_lights::on_screen_count() < car_lights::kMaxOnScreen;
    if (v13 != 0) {
        v13 = call(f_001326F8, 0x307BD8, i32(0x3DBFC8));
        if (v13 != 0) {
            int32_t v23 = call(f_00134DD0, 0x307BE8, i32(0x3DBFC8));
            int32_t v32 = call_at(i32(i32(v23) + 8), 0x307C00, v23, b);
            int32_t v35 = car_lights::on_screen_count();
            if (v32 == 0) {
                call(f_00331E48, 0x307D48, 0x421600 /* "fxlight: could not find table '%s'" */, b);
            } else {
                int32_t v43 = call(f_0012E870, 0x307C28, 0x24, 0x4215F0 /* "wob fxlight" */);
                int32_t v52 = call_at(i32(i32(v23) + 8), 0x307C40, v23, b);
                i32(v43) = self;
                int32_t v62 = call_at(i32(i32(v52) + 0x14), 0x307C60, v52, 0x421590 /* "texture" */);
                int32_t v67 = call(f_00355290, 0x307C6C, v62, 0);
                int32_t v70 = i32(v52);
                i32(v43 + 4) = v67;
                call_at(i32(v70 + 0x34), 0x307C8C, frame.sp, v52, 0x4215A8 /* "offset" */);
                int32_t v81 = i32(frame.sp + 8);
                u64(v43 + 8) = u64(frame.sp);
                i32(v43 + 0x10) = v81;
                Num r90 = call_f_at(i32(i32(v52) + 0x24), 0x307CBC, v52, 0x4215B0 /* "frequency" */);
                int32_t v91 = i32(v52);
                f32(v43 + 0x14) = r90;
                Num r99 = call_f_at(i32(v91 + 0x24), 0x307CD8, v52, 0x421540 /* "radius" */);
                int32_t v101 = i32(v52);
                i32(v43 + 0x1C) = 0;
                int32_t v103 = i32(v101 + 0xC);
                f32(v43 + 0x18) = r99;
                if (call_at(v103, 0x307CFC, v52, 0x4215C0 /* "min_lap" */) != 0) {
                    int32_t v112 = i32(v52);
                    int32_t v115 = i32(v112 + 0x1C);
                    i32(v43 + 0x1C) = i32(v43 + 0x1C) | 1;
                    i32(v43 + 0x20) = call_at(v115, 0x307D20, v52, 0x4215C0 /* "min_lap" */, v112);
                }
                int32_t v120 = car_lights::on_screen_count();
                car_lights::set_on_screen(v35, v43);
                car_lights::on_screen_count() = v120 + 1;
            }
            v13 = call(f_00134D60, 0x307D50, v23);
        }
    }
    return ret(v13);
}
DECOMP_PORT(00307B90, kDiffNoResult)

// EffectLightsStaticInit
static void decomp_00307D78(void) {
    Frame frame(0x10);
    call(f_00119290, 0x307D8C, 0x4AE940);
    i32(0x4AE938) = (int32_t)0xFFFF0000u;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(00307D78, 0)

// CarLightsReset
static void decomp_00307DA8(void) {
    int32_t v16;
    int32_t v1 = car_lights::set_count();
    int32_t v2 = 0;
    if (v1 > 0) {
        v1 = 0x3DBFD8;
        for (;;) {
            int32_t v6 = car_lights::get_set_ptr(v2);
            int32_t i = 0;
            if (i32(v6 + 0x1B0) <= 0) {
                ++v2;
                v16 = car_lights::set_count();
            } else {
                int32_t v9 = i32(v6 + 0x1AC);
                ++v2;
                int32_t v10 = i * 0x40;
                for (;;) {
                    int32_t v11 = v10 + v9;
                    ++i;
                    i32(v11 + 0x30) = 0;
                    i32(v11 + 0x34) = 0;
                    i32(v11 + 0x38) = 0;
                    v10 = i * 0x40;
                    if (i >= i32(v6 + 0x1B0)) {
                        v16 = car_lights::set_count();
                        break;
                    }
                }
            }
            v1 = 0x3DBFD8;
            if (v2 >= v16) break;
        }
    }
    return ret(v1);
}
DECOMP_PORT(00307DA8, kDiffNoResult)

// LightsEnd
static void decomp_00307E38(void) {
    Frame frame(0x50);
    int32_t i = 0;
    if (car_lights::set_count() > 0) {
        for (;;) {
            int32_t v15 = car_lights::get_set_ptr(i);
            int32_t v16 = car_lights::set_count();
            if (v15 != 0) {
                call(f_003081C0, 0x307E8C, v15, 3);
                v16 = car_lights::set_count();
            }
            ++i;
            if (i >= v16) break;
        }
    }
    int32_t j = 0;
    int32_t v27 = call(f_003A5FD0, 0x307EC4, 0x3DBFD8, 0, 0x50);
    car_lights::clear_extra_sets();
    car_lights::set_count() = 0;
    if (car_lights::on_screen_count() > 0) {
        for (;;) {
            int32_t v35 = car_lights::get_on_screen(j);
            int32_t v36 = car_lights::on_screen_count();
            if (v35 != 0) {
                call(f_00308170, 0x307EF4, v35, 3);
                v36 = car_lights::on_screen_count();
            }
            ++j;
            v27 = j < v36;
            if (v27 == 0) break;
        }
    }
    car_lights::clear_extra_on_screen();
    car_lights::on_screen_count() = 0;
    return ret(v27);
}
DECOMP_PORT(00307E38, kDiffNoResult)

// ScreenLightsBegin
static void decomp_00307F28(void) {
    Frame frame(0x10);
    int32_t v7 = call(f_003A5FD0, 0x307F44, 0x3DC028, 0, 0x20);
    car_lights::clear_extra_on_screen();
    car_lights::on_screen_count() = 0;
    return ret(v7);
}
DECOMP_PORT(00307F28, kDiffNoResult)

// ScreenLightsEnd
static void decomp_00307F58(void) {
    Frame frame(0x40);
    int32_t v5 = car_lights::on_screen_count();
    int32_t i = 0;
    if (v5 > 0) {
        for (;;) {
            int32_t v13 = car_lights::get_on_screen(i);
            int32_t v14 = car_lights::on_screen_count();
            if (v13 != 0) {
                call(f_00308170, 0x307FA4, v13, 3);
                v14 = car_lights::on_screen_count();
            }
            ++i;
            v5 = i < v14;
            if (v5 == 0) break;
        }
    }
    car_lights::clear_extra_on_screen();
    car_lights::on_screen_count() = 0;
    return ret(v5);
}
DECOMP_PORT(00307F58, 0)

// CarLightsResetSets
static void decomp_00307FD8(void) {
    int32_t v16;
    int32_t v1 = car_lights::set_count();
    int32_t v2 = 0;
    if (v1 > 0) {
        v1 = 0x3DBFD8;
        for (;;) {
            int32_t v6 = car_lights::get_set_ptr(v2);
            int32_t i = 0;
            if (i32(v6 + 0x1B0) <= 0) {
                ++v2;
                v16 = car_lights::set_count();
            } else {
                int32_t v9 = i32(v6 + 0x1AC);
                ++v2;
                int32_t v10 = i * 0x40;
                for (;;) {
                    int32_t v11 = v10 + v9;
                    ++i;
                    i32(v11 + 0x30) = 0;
                    i32(v11 + 0x34) = 0;
                    i32(v11 + 0x38) = 0;
                    v10 = i * 0x40;
                    if (i >= i32(v6 + 0x1B0)) {
                        v16 = car_lights::set_count();
                        break;
                    }
                }
            }
            v1 = 0x3DBFD8;
            if (v2 >= v16) break;
        }
    }
    return ret(v1);
}
DECOMP_PORT(00307FD8, 0)

// CarLightsFree
static void decomp_00308068(void) {
    Frame frame(0x40);
    int32_t i = 0;
    if (car_lights::set_count() > 0) {
        for (;;) {
            int32_t v13 = car_lights::get_set_ptr(i);
            int32_t v14 = car_lights::set_count();
            if (v13 != 0) {
                call(f_003081C0, 0x3080B4, v13, 3);
                v14 = car_lights::set_count();
            }
            ++i;
            if (i >= v14) break;
        }
    }
    int32_t v24 = call(f_003A5FD0, 0x3080E4, 0x3DBFD8, 0, 0x50);
    car_lights::clear_extra_sets();
    car_lights::set_count() = 0;
    return ret(v24);
}
DECOMP_PORT(00308068, 0)

// ScreenLightIsShown
static void decomp_00308100(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v9 = 1;
    if ((i32(self + 0x1C) & 1) != 0) {
        v15 = v9;
        if (call(f_002112E8, 0x30812C, -1) < 0) return ret(v15);
        int32_t v17 = call(f_002112E8, 0x30813C, -1);
        int32_t v21 = call(f_00213238, 0x308144, v17);
        v9 = i32(v21 + 0xC) >= i32(self + 0x20);
    }
    v15 = v9;
    return ret(v15);
}
DECOMP_PORT(00308100, 0)

// ScreenLightDestroy
static void decomp_00308170(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00351320, 0x308190, i32(self + 4));
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00308170, kDiffNoResult)

// CarLightSetDestroy
static void decomp_003081C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self + 0x1AC);
    if (v8 == 0) {
        i32(self + 0x1AC) = 0;
    } else {
        int32_t v13 = v8 + i32(v8 - 0x10) * 0x40;
        int32_t v15 = v13 - 0x40;
        if (v8 != v13) {
            for (;;) {
                call(f_00308268, 0x308204, v15, 0);
                v8 = i32(self + 0x1AC);
                int32_t v21 = v8 != v15;
                v15 -= 0x40;
                if (v21 == 0) break;
            }
        }
        call(f_0012DC38, 0x308218, v8 - 0x10);
        i32(self + 0x1AC) = 0;
    }
    i32(self + 0x1B0) = 0;
    int32_t v27 = call(f_00351320, 0x308230, i32(self + 0x1A4));
    if ((b & 1) == 0) return ret(v27);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(003081C0, kDiffNoResult)

// CarLightDestroy
static void decomp_00308268(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    i32(self + 0x2C) = 0;
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00308268, kDiffNoResult)

// CarLightInit
static void decomp_00308288(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 8) = 0;
    i32(self) = 0;
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(00308288, kDiffNoResult)

// CarLightTextureFind
static void decomp_00308298(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t i = 0;
    if (i32(self + 0x1A0) > 0) {
        int32_t v13 = self;
        for (;;) {
            if (call(f_003A72D8, 0x3082D4, v13, b) == 0) {
                v19 = v13;
                return ret(v19);
            }
            ++i;
            v13 += 0x34;
            if (i >= i32(self + 0x1A0)) break;
        }
    }
    v19 = 0;
    return ret(v19);
}
DECOMP_PORT(00308298, 0)
