// Phase 4C (4.6) automated test:
//   Exhaustive Asset-by-Asset Culling, Shadows, Player Car Max-Res Textures & Widescreen Frustum Audit
#include "detail_fov_policy.h"
#include "platform/display_rect.h"
#include "render/world_visibility.h"

#include <cmath>
#include <cstdio>
#include <limits>
#include <vector>

namespace {

int g_failures = 0;
#define CHECK(cond)                                                                              \
    do {                                                                                         \
        if (!(cond)) {                                                                           \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                \
            ++g_failures;                                                                        \
        }                                                                                        \
    } while (0)

world_visibility::Frustum make_mlist_frustum(float near_p, float far_p, const eod_fov::FrustumBounds &fb) {
    world_visibility::Frustum f{};
    f.rows[0] = {1.0f, 0.0f, 0.0f};
    f.rows[1] = {0.0f, 1.0f, 0.0f};
    f.rows[2] = {0.0f, 0.0f, 1.0f};
    f.translation = {0.0f, 0.0f, 0.0f};
    f.horizontal_scale = 1.0f / fb.tan_half;
    f.radius_scale = 1.0f / fb.sin_half;
    f.depth_scale = (far_p + near_p) / (far_p - near_p);
    f.depth_offset = far_p * (1.0f - f.depth_scale);
    return f;
}

bool cpu_frustum_test_sphere(float x, float y, float z, float r, float near_p, float far_p,
                             const eod_fov::FrustumBounds &fb) {
    if (z < near_p - r || z > far_p + r) return false;
    const float bound = std::fmax(z * fb.tan_half, 0.0f) + r * fb.inv_cos_half;
    if (std::fabs(x) > bound || std::fabs(y) > bound) return false;
    return true;
}

// 1. Multi-aspect (16:10, 16:9, 21:9) + FOV (60..120) + all detail tiers:
//    Zero left/right edge cutoffs across world/mlist AND CPU sphere-culled asset classes
//    (props, fences, haybales, barriers, trees, cars, wheels, crowd, particles, skidmarks, debris),
//    while behind-camera, beyond-far, and far-outside-frustum objects remain strictly culled.
void test_widescreen_frustum_all_assets() {
    const float base_fov_rad = 0.6545f;  // retail 37.5 deg vertical
    const float near_p = 1.0f;
    const float far_p = 1150.0f;

    struct AspectCase {
        const char *name;
        float xscale;
    };
    const AspectCase aspects[] = {
        {"16:10", projection_x_scale(drawable_aspect(16, 10))},
        {"16:9",  projection_x_scale(drawable_aspect(16, 9))},
        {"21:9",  projection_x_scale(drawable_aspect(21, 9))},
    };
    const int fovs[] = {60, 75, 90, 105, 120};
    const char *tiers[] = {"original", "high", "maximum"};

    for (const auto &ac : aspects) {
        for (int fov_deg : fovs) {
            const float fov_rad = eod_fov::apply_fov_radians(base_fov_rad, fov_deg, ac.xscale);
            const float tan_wide = std::tan(fov_rad * 0.5f) / ac.xscale;
            for (const char *tier_name : tiers) {
                const auto pol = eod_detail::policy(tier_name);
                const float margin = eod_fov::effective_frustum_margin(pol.frustum_edge_margin, ac.xscale, fov_deg);
                CHECK(margin >= 1.08f);  // widescreen always guarded, even on Original

                const auto fb = eod_fov::compute_frustum_bounds(tan_wide, margin);
                CHECK(std::isfinite(fb.tan_half) && fb.tan_half > tan_wide);
                CHECK(std::isfinite(fb.sin_half) && fb.sin_half > 0.0f && fb.sin_half < 1.0f);
                CHECK(std::isfinite(fb.inv_cos_half) && fb.inv_cos_half >= 1.0f);
                CHECK(std::isfinite(fb.inv_cos_guard_ratio) && fb.inv_cos_guard_ratio > 1.0f);

                // Verify guardband clip ratio 0x4CD384 matches f_0034E530_orig formula
                const double half = std::atan(double(fb.tan_half));
                const double guard_half = std::atan(double(fb.tan_half) * 6.3984375);
                const float expected_guard_ratio = float(std::cos(half) / std::cos(guard_half));
                CHECK(std::fabs(fb.inv_cos_guard_ratio - expected_guard_ratio) < 1e-4f);

                const auto vf = make_mlist_frustum(near_p, far_p, fb);

                // Test objects at exact left & right visual screen edges (and 5% outside edge overhang)
                const float depths[] = {10.0f, 40.0f, 150.0f, 500.0f};
                const float radii[] = {0.5f, 2.5f, 5.0f};  // small prop/debris, car, skidmark/track leaf
                for (float z : depths) {
                    const float edge_x = z * tan_wide;
                    for (float r : radii) {
                        // Left & right visual edge + 5% overhang MUST pass both CPU & VU0 mlist tests
                        for (float sign : {-1.0f, 1.0f}) {
                            const float x_edge = sign * edge_x * 1.05f;
                            CHECK(cpu_frustum_test_sphere(x_edge, 0.0f, z, r, near_p, far_p, fb));
                            const auto vis = world_visibility::classify(vf, {x_edge, 0.0f, z}, r);
                            CHECK(vis.visibility != 0);
                        }
                    }
                    // Strictly behind camera MUST be culled
                    CHECK(!cpu_frustum_test_sphere(0.0f, 0.0f, -20.0f, 3.0f, near_p, far_p, fb));
                    CHECK(world_visibility::classify(vf, {0.0f, 0.0f, -20.0f}, 3.0f).visibility == 0);

                    // Strictly beyond far plane MUST be culled
                    CHECK(!cpu_frustum_test_sphere(0.0f, 0.0f, far_p + 100.0f, 3.0f, near_p, far_p, fb));
                    CHECK(world_visibility::classify(vf, {0.0f, 0.0f, far_p + 100.0f}, 3.0f).visibility == 0);

                    // Far outside left/right frustum MUST still be logically culled
                    const float far_off_x = z * fb.tan_half * 2.5f + 50.0f;
                    CHECK(!cpu_frustum_test_sphere(far_off_x, 0.0f, z, 2.0f, near_p, far_p, fb));
                    CHECK(!cpu_frustum_test_sphere(-far_off_x, 0.0f, z, 2.0f, near_p, far_p, fb));
                    CHECK(world_visibility::classify(vf, {far_off_x, 0.0f, z}, 2.0f).visibility == 0);
                }
            }
        }
    }
}

// 2. Projected Shadows (BOTH Car & World/Track):
//    Off-edge casters whose extruded shadows project into left/right widescreen edges MUST NOT pop out,
//    while shadows strictly behind camera or far outside frustum remain culled.
void test_projected_shadows_widescreen_no_edge_cutoff() {
    const float base_fov_rad = 0.6545f;
    const float near_p = 1.0f;
    const float far_p = 1150.0f;
    const float aspects[] = {
        projection_x_scale(drawable_aspect(16, 10)),
        projection_x_scale(drawable_aspect(16, 9)),
        projection_x_scale(drawable_aspect(21, 9)),
    };
    const int fovs[] = {75, 105};
    const eod_detail::Tier tiers[] = {eod_detail::Tier::Original, eod_detail::Tier::High, eod_detail::Tier::Maximum};

    for (float xscale : aspects) {
        for (int fov_deg : fovs) {
            const float fov_rad = eod_fov::apply_fov_radians(base_fov_rad, fov_deg, xscale);
            const float tan_wide = std::tan(fov_rad * 0.5f) / xscale;
            for (auto tier : tiers) {
                const auto pol = eod_detail::policy(tier == eod_detail::Tier::Maximum ? "maximum"
                                                    : tier == eod_detail::Tier::High  ? "high"
                                                                                      : "original");
                const float margin = eod_fov::effective_frustum_margin(pol.frustum_edge_margin, xscale, fov_deg);
                const auto fb = eod_fov::compute_frustum_bounds(tan_wide, margin);

                const float model_r = 2.5f;   // car or roadside barrier
                const float half_ext = 4.0f;  // extruded shadow half-length
                const float raw_r = model_r + half_ext;
                const float padded_r = eod_fov::shadow_cull_radius(model_r, half_ext, xscale, fov_deg, tier);
                CHECK(padded_r > raw_r);

                // Caster positioned just outside left/right widescreen edge (by model_r + 1.5 units)
                // whose extruded shadow still casts across the visible edge MUST PASS culling:
                const float z = 35.0f;
                const float edge_x = z * tan_wide;
                for (float sign : {-1.0f, 1.0f}) {
                    const float caster_x = sign * (edge_x + model_r + 1.5f);
                    CHECK(cpu_frustum_test_sphere(caster_x, 0.0f, z, padded_r, near_p, far_p, fb));
                }

                // Behind-camera shadow caster MUST still be culled
                CHECK(!cpu_frustum_test_sphere(0.0f, 0.0f, -padded_r - 5.0f, padded_r, near_p, far_p, fb));
                // Far-outside shadow caster MUST still be culled
                CHECK(!cpu_frustum_test_sphere(z * fb.tan_half * 3.0f + padded_r * 3.0f, 0.0f, z,
                                               padded_r, near_p, far_p, fb));
            }
        }
    }
}

// 3. 3P/4P Split-screen LOD & Shadow distance compensation (ViewGetLodDistanceFactor = 2.0)
void test_split_screen_lod_and_shadow_parity() {
    const float native_scale = 1.3333f;  // 16:9 native ProjectionGetFovLodScale
    const float xscale = 0.75f;
    const float s_1p_high = eod_fov::compensate_lod_scale(native_scale, xscale, 75, 2.0f, 1, true);
    const float s_2p_high = eod_fov::compensate_lod_scale(native_scale, xscale, 75, 2.0f, 2, true);
    const float s_3p_high = eod_fov::compensate_lod_scale(native_scale, xscale, 75, 2.0f, 3, true);
    const float s_4p_high = eod_fov::compensate_lod_scale(native_scale, xscale, 75, 2.0f, 4, true);

    CHECK(std::fabs(s_1p_high - s_2p_high) < 1e-5f);
    // 3P/4P divides by 2.0 to cancel ViewGetLodDistanceFactor (0x211318 == 2.0f)
    CHECK(std::fabs(s_3p_high * 2.0f - s_1p_high) < 1e-4f);
    CHECK(std::fabs(s_4p_high * 2.0f - s_1p_high) < 1e-4f);

    // Original tier (extend_split_far = false) does not apply split-far 2x override
    const float s_1p_orig = eod_fov::compensate_lod_scale(native_scale, xscale, 75, 1.0f, 1, false);
    const float s_4p_orig = eod_fov::compensate_lod_scale(native_scale, xscale, 75, 1.0f, 4, false);
    CHECK(std::fabs(s_1p_orig - s_4p_orig) < 1e-5f);
}

// 4. Player Car Max-Res Textures (.tm0 mip0 pinning, *0x3DD6CC texel density compensation,
//    and Classic Plume M_SPEC mip-0 linear sampler lock)
void test_player_car_max_res_textures() {
    // (a) *0x3DD6CC texel density compensation across 16:10, 16:9, 21:9, FOV=105, and 4P split-screen
    const float base_tan = std::tan(0.6545f * 0.5f);
    const float ref_4x3_1p = (2.0f * base_tan) / 640.0f;

    const float aspects[] = {
        1.0f,
        projection_x_scale(drawable_aspect(16, 10)),
        projection_x_scale(drawable_aspect(16, 9)),
        projection_x_scale(drawable_aspect(21, 9)),
    };
    const int fovs[] = {75, 90, 105, 120};
    const int vp_widths[] = {640, 320};  // 1P/2P (640) and 3P/4P (320)

    for (float xscale : aspects) {
        for (int fov_deg : fovs) {
            const float fov_rad = eod_fov::apply_fov_radians(0.6545f, fov_deg, xscale);
            const float tan_wide = std::tan(fov_rad * 0.5f) / xscale;
            for (int vw : vp_widths) {
                const float native_mip_scale = (2.0f * tan_wide) / float(vw);
                const float comp = eod_fov::compensate_tex_mip_dist_scale(native_mip_scale, xscale, fov_deg, vw, 640);
                // Compensated metric MUST NOT exceed native 4:3 1P FOV=75 baseline!
                CHECK(comp <= ref_4x3_1p * 1.01f);
                CHECK(comp > 0.0f && std::isfinite(comp));
            }
        }
    }

    // (b) .tm0 hi-res mip0 pinning policy across all detail tiers & 1P..4P split-screen
    const auto p_orig = eod_detail::policy("original");
    const auto p_high = eod_detail::policy("high");
    const auto p_max = eod_detail::policy("maximum");

    for (uint32_t views = 1; views <= 4; ++views) {
        for (uint32_t slot = 0; slot < views; ++slot) {
            // Every active player car is ALWAYS pinned on Original, High, and Maximum!
            CHECK(eod_detail::should_pin_car_tex_mip0(slot, views, p_orig));
            CHECK(eod_detail::should_pin_car_tex_mip0(slot, views, p_high));
            CHECK(eod_detail::should_pin_car_tex_mip0(slot, views, p_max));
        }
        // AI cars: pinned on Maximum, not forcibly pinned over player car on Original/High
        CHECK(!eod_detail::should_pin_car_tex_mip0(views, views, p_orig));
        CHECK(!eod_detail::should_pin_car_tex_mip0(views, views, p_high));
        CHECK(eod_detail::should_pin_car_tex_mip0(views, views, p_max));
    }

    // (c) Classic Plume car body (M_SPEC) mip-0 linear sampler lock
    for (uint32_t wms = 0; wms <= 1; ++wms) {
        for (uint32_t wmt = 0; wmt <= 1; ++wmt) {
            CHECK(eod_detail::use_car_mip0_sampler(false, true, true, wms, wmt));
            const uint32_t idx = eod_detail::car_mip0_sampler_index(wms, wmt);
            CHECK((idx & 1u) == 1u && idx < 8u);  // samplers[1,3,5,7]: LINEAR + maxLOD=0
            // Modern look, untextured, and non-car draws are excluded
            CHECK(!eod_detail::use_car_mip0_sampler(true, true, true, wms, wmt));
            CHECK(!eod_detail::use_car_mip0_sampler(false, false, true, wms, wmt));
            CHECK(!eod_detail::use_car_mip0_sampler(false, true, false, wms, wmt));
        }
    }
    // REGION_CLAMP / REGION_REPEAT (wms/wmt > 1) excluded
    CHECK(!eod_detail::use_car_mip0_sampler(false, true, true, 2, 0));
    CHECK(!eod_detail::use_car_mip0_sampler(false, true, true, 0, 3));
}

// 5. Boundary & NaN/Inf resilience
void test_edge_and_invalid_inputs() {
    const float nan_v = std::numeric_limits<float>::quiet_NaN();
    const float inf_v = std::numeric_limits<float>::infinity();

    CHECK(eod_fov::effective_frustum_margin(nan_v, nan_v, 75) == 1.0f);
    CHECK(eod_fov::effective_frustum_margin(1.0f, 1.0f, 75) == 1.0f);  // 4:3 default untouched
    const auto fb = eod_fov::compute_frustum_bounds(nan_v, inf_v);
    CHECK(std::isfinite(fb.tan_half) && std::isfinite(fb.sin_half) &&
          std::isfinite(fb.inv_cos_half) && std::isfinite(fb.inv_cos_guard_ratio));

    const float sr = eod_fov::shadow_cull_radius(nan_v, -5.0f, 0.75f, 105, eod_detail::Tier::Maximum);
    CHECK(std::isfinite(sr) && sr >= 0.0f);

    const float ms = eod_fov::compensate_tex_mip_dist_scale(0.002f, nan_v, 105, 0, 0);
    CHECK(std::isfinite(ms) && ms > 0.0f);
}

}  // namespace

int main() {
    test_widescreen_frustum_all_assets();
    test_projected_shadows_widescreen_no_edge_cutoff();
    test_split_screen_lod_and_shadow_parity();
    test_player_car_max_res_textures();
    test_edge_and_invalid_inputs();

    if (g_failures != 0) {
        std::fprintf(stderr, "phase4c_culling_shadows_textures_test: %d failures\n", g_failures);
        return 1;
    }
    std::printf("phase4c_culling_shadows_textures_test: PASS (all checks)\n");
    return 0;
}
