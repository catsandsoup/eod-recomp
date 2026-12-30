// Shadows of cars and of things that stand still.
// Memory it takes, bytes: "static shadows" 32768, "GroundFireMan" 180, "FireBaseMan" 260, "EngineFireMan" 12, "FuelLeakMan" 68, "BackfireMan" 2564,
// "MiscFireMan" 4.
// State: 0x3DC060, 0x3DC05C, 0x3DC058, 0x3DC064, 0x4AE968, 0x4AE978, 0x4AE970, 0x4AE97C, 0x4AE974, 0x3DC080.
// Called by: effects, event_objects, scene, race_frame.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"

extern "C" {
void f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_00211318(void), f_0030A608(void), f_0030A7E0(void);
void f_0030A8D8(void), f_0030A910(void), f_0030AB08(void), f_0030ABA0(void), f_0030AC08(void), f_0030B950(void), f_0030D3D0(void);
void f_0030F310(void), f_0030F400(void), f_003102B8(void), f_00310A88(void), f_00310EA0(void), f_00331E48(void), f_0034B968(void);
void f_0034C208(void), f_0034C4B0(void), f_0034C798(void), f_0034C7D0(void), f_0034CE78(void), f_0034F620(void), f_0034FC68(void);
}

using namespace decomp_lang;

// TrackShadowsDraw
static void decomp_0030A580(void) {
    Frame frame(0x10);
    if (call(f_0034C7D0, 0x30A59C, 0x4AE970, i32(0x3DC064)) != 0) {
        call(f_0030A608, 0x30A5AC);
        call(f_0030A910, 0x30A5B4);
        return tail(frame, f_0034C798);
    }
    int32_t v24 = 1;
    if (i32(0x4AE968) == 0) {
        i32(0x4AE968) = v24;
        v24 = call(f_00331E48, 0x30A5E4, 0x421C00, 0x421C08 /* "shadow: shadow volumes failed!" */);
    }
    return ret(v24);
}
DECOMP_PORT(0030A580, kDiffNoResult)

// ShadowCasterAdd
static void decomp_0030A5F8(void) {
    const int32_t self = arg(0);
    return tail(f_0030A8D8, self);
}
DECOMP_PORT(0030A5F8, kDiffNoResult)

// StaticShadowAdd
static void decomp_0030A600(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    return tail(f_0030A7E0, self, b, c, x0, x1);
}
DECOMP_PORT(0030A600, kDiffNoResult)

// StaticShadowsDraw
static void decomp_0030A608(void) {
    Frame frame(0x80);
    int32_t v68;
    Num r60;
    int32_t i = 0;
    int32_t v11 = call(f_0034FC68, 0x30A634);
    int32_t v14 = static_shadows::count();
    int32_t v16 = i32(v11 + 0x2C);
    u64(frame.sp) = u64(v11 + 0x24);
    i32(frame.sp + 8) = v16;
    if (v14 > 0) {
        int32_t v18 = static_shadows::shadows();
        for (;;) {
            int32_t v21 = v18 + i * 0x40;
            Num r26 = f32(frame.sp) - f32(v21 + 0x2C);
            f32(frame.sp + 0x10) = r26;
            Num r28 = f32(frame.sp + 4) - f32(v21 + 0x30);
            f32(frame.sp + 0x14) = r28;
            Num r30 = f32(frame.sp + 8) - f32(v21 + 0x34);
            f32(frame.sp + 0x18) = r30;
            Num r36 = call_f(f_0034F620, 0x30A6AC);
            Num r41 = r36 * call_f(f_00211318, 0x30A6B4);
            Num r42 = f32(v21 + 0x3C);
            Num r45 = (r26 * r26 + r28 * r28 + r30 * r30) * (r41 * r41);
            if (!(r42 * r42 < r45)) {
                r60 = f32(v21 + 0x38);
            } else {
                Num r50 = f32(v21 + 0x38);
                r60 = r50 + -r50 * max(0.0f, min((sqrt(r45) - r42) / 5.0f, 1.0f));
            }
            if (!(abs(r60) <= 1.1920929e-07f)) {
                call(f_0034C4B0, 0x30A74C, i32(v21), v21 + 8, i32(v21 + 4), r60);
                v68 = static_shadows::count();
            } else {
                v68 = static_shadows::count();
            }
            ++i;
            v11 = i < v68;
            v18 = static_shadows::shadows();
            if (v11 == 0) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(0030A608, kDiffNoResult)

// CarShadowsStaticInit
static void decomp_0030A788(void) {
    Frame frame(0x10);
    call(f_00119290, 0x30A79C, 0x4AE980);
    f32(0x4AE978) = 0.0f;
    f32(0x4AE970) = 0.0f;
    f32(0x4AE97C) = 0.78539824f;
    f32(0x4AE974) = -1.0f;
    return ret_f(0.78539824f, 0x4B0000);
}
DECOMP_PORT(0030A788, kDiffFloatRet)

// StaticShadowKeep
static void decomp_0030A7E0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v5 = static_shadows::count();
    int32_t v18 = v5 < 0x200;
    if (v18 != 0) {
        int32_t v23 = static_shadows::shadows() + v5 * 0x40;
        i32(v23) = call(f_0034CE78, 0x30A834, self);
        i32(v23 + 4) = c;
        uint64_t v29 = u64(b + 8);
        uint64_t v30 = u64(b + 0x10);
        uint64_t v31 = u64(b + 0x18);
        u64(v23 + 8) = u64(b);
        u64(v23 + 0x10) = v29;
        u64(v23 + 0x18) = v30;
        u64(v23 + 0x20) = v31;
        uint64_t v33 = u64(b + 0x28);
        u64(v23 + 0x28) = u64(b + 0x20);
        u64(v23 + 0x30) = v33;
        f32(v23 + 0x3C) = x1;
        int32_t v34 = static_shadows::count();
        f32(v23 + 0x38) = x0;
        v18 = v34 + 1;
        static_shadows::count() = v18;
    }
    return ret(v18);
}
DECOMP_PORT(0030A7E0, kDiffNoResult)

// ShadowCasterKeep
static void decomp_0030A8D8(void) {
    const int32_t self = arg(0);
    int32_t v3 = shadow_casters::count();
    int32_t v6 = 0x4B0000;
    if (v3 < 0x180) {
        v6 -= 0x1678;
        shadow_casters::count() = v3 + 1;
        i32(v3 * 4 + v6) = self;
    }
    return ret(v6);
}
DECOMP_PORT(0030A8D8, kDiffNoResult)

// ShadowCastersDraw
static void decomp_0030A910(void) {
    Frame frame(0x60);
    int32_t v30;
    int32_t v5 = shadow_casters::count();
    int32_t i = 0;
    if (v5 > 0) {
        for (;;) {
            int32_t v13 = i * 4;
            int32_t v15 = i32(v13 + 0x4AE988);
            Num r21 = call_f_at(i32(i32(v15) + 0x28), 0x30A964, v15);
            if (!(abs(r21) <= 1.1920929e-07f)) {
                int32_t v33 = i32(v13 + 0x4AE988);
                int32_t v37 = call_at(i32(i32(v33) + 0x24), 0x30A9A4, v33);
                call(f_0034C208, 0x30A9B8, v37, i32(v13 + 0x4AE988) + 4, r21);
                v30 = shadow_casters::count();
            } else {
                v30 = shadow_casters::count();
            }
            ++i;
            v5 = i < v30;
            if (v5 == 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0030A910, kDiffNoResult)

// ShadowDirection
static void decomp_0030A9F0(void) {
    return ret(0x4AE970);
}
DECOMP_PORT(0030A9F0, 0)

// ShadowsNothing1
static void decomp_0030AA68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0030AA68, kDiffNoResult)

// ShadowsNothing2
static void decomp_0030AA70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0030AA70, kDiffNoResult)

// ShadowsEnd
static void decomp_0030AA78(void) {
    Frame frame(0x10);
    call(f_0030AB08, 0x30AA88);
    shadow_casters::count() = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(0030AA78, kDiffNoResult)

// ShadowsBegin
static void decomp_0030AAA0(void) {
    Frame frame(0x20);
    call(f_0030AC08, 0x30AAB0);
    call(f_0030ABA0, 0x30AAB8);
    i32(frame.sp) = 0;
    f32(frame.sp + 4) = -1.0f;
    i32(frame.sp + 8) = 0;
    i32(0x3DC064) = 0x50;
    uint64_t v15 = u64(frame.sp);
    int32_t v16 = i32(frame.sp + 8);
    u64(0x4AE970) = v15;
    i32(0x4AE978) = v16;
    return ret(v15);
}
DECOMP_PORT(0030AAA0, kDiffNoResult)

// StaticShadowsFree
static void decomp_0030AB08(void) {
    Frame frame(0x40);
    int32_t v18;
    int32_t v5 = static_shadows::count();
    int32_t i = 0;
    if (v5 <= 0) {
        v18 = static_shadows::shadows();
    } else {
        int32_t v10 = static_shadows::shadows();
        for (;;) {
            int32_t v11 = i * 0x40;
            ++i;
            call(f_0034B968, 0x30AB4C, i32(v11 + v10));
            v5 = i < static_shadows::count();
            v10 = static_shadows::shadows();
            if (v5 == 0) {
                v18 = static_shadows::shadows();
                break;
            }
        }
    }
    if (v18 == 0) {
        static_shadows::shadows() = 0;
    } else {
        v5 = call(f_0012DC38, 0x30AB7C, v18);
        static_shadows::shadows() = 0;
    }
    static_shadows::count() = 0;
    return ret(v5);
}
DECOMP_PORT(0030AB08, kDiffNoResult)

// StaticShadowsInit
static void decomp_0030ABA0(void) {
    Frame frame(0x20);
    int32_t v9 = call(f_0012E7D0, 0x30ABC4, 0x8000, 0x421C28 /* "static shadows" */);
    int32_t v14 = 0x1DF;
    for (;;) {
        v14 -= 0x20;
        if (v14 == -1) {
            static_shadows::shadows() = v9;
            static_shadows::count() = 0;
            return ret(0x3E0000);
        }
    }
}
DECOMP_PORT(0030ABA0, kDiffNoResult)

// ShadowCastersClear
static void decomp_0030AC08(void) {
    shadow_casters::count() = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(0030AC08, kDiffNoResult)

// FireManagersMake
static void decomp_0030AC18(void) {
    Frame frame(0x60);
    int32_t v15 = call(f_0012E870, 0x30AC54, 0xB4, 0x421CC8 /* "GroundFireMan" */);
    fire_managers::ground() = call(f_00310EA0, 0x30AC60, v15);
    int32_t v26 = call(f_0012E870, 0x30AC74, 0x104, 0x421CD8 /* "FireBaseMan" */);
    fire_managers::glow() = call(f_00310A88, 0x30AC80, v26);
    int32_t v37 = call(f_0012E870, 0x30AC94, 0xC, 0x421CE8 /* "EngineFireMan" */);
    fire_managers::engines() = call(f_0030B950, 0x30AC9C, v37);
    int32_t v47 = call(f_0012E870, 0x30ACB0, 0x44, 0x421CF8 /* "FuelLeakMan" */);
    fire_managers::car_fires() = call(f_003102B8, 0x30ACB8, v47);
    int32_t v57 = call(f_0012E870, 0x30ACCC, 0xA04, 0x421D08 /* "BackfireMan" */);
    fire_managers::exhaust_torches() = call(f_0030F400, 0x30ACD4, v57);
    int32_t v67 = call(f_0012E870, 0x30ACE8, 4, 0x421D18 /* "MiscFireMan" */);
    i32(0x3DC09C) = call(f_0030F310, 0x30ACF0, v67);
    call(f_0030D3D0, 0x30AD00, fire_managers::objects());
    i32(0x3DC0A0) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(0030AC18, kDiffNoResult)
