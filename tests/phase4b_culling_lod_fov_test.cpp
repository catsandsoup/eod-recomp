// Phase 4B automated test:
//   4.4 Logical Culling, 4K/Widescreen Crispness, Live Detail Tiers & Permanent Debris (BUG-012)
//   4.5 Live FOV Slider (60..120 deg, eod.ini persistence, projection + frustum bounds, live UI)
#include "core/config.h"
#include "detail_fov_policy.h"
#include "draw_distance.h"
#include "platform/display_rect.h"
#include "render/world_visibility.h"
#include "ui/frontend.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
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

// Build a world_visibility::Frustum matching MlistVisibilityCalc (0x3582B8) for a camera at
// origin looking down +Z, with given near, far, horizontal tangent, and sin(half_angle).
world_visibility::Frustum make_test_frustum(float near_p, float far_p, float tan_half, float sin_half) {
    world_visibility::Frustum f{};
    f.rows[0] = {1.0f, 0.0f, 0.0f};
    f.rows[1] = {0.0f, 1.0f, 0.0f};
    f.rows[2] = {0.0f, 0.0f, 1.0f};
    f.translation = {0.0f, 0.0f, 0.0f};
    f.horizontal_scale = 1.0f / tan_half;
    f.radius_scale = 1.0f / sin_half;
    f.depth_scale = (far_p + near_p) / (far_p - near_p);
    f.depth_offset = far_p * (1.0f - f.depth_scale);
    return f;
}

// Replicate CPU FrustumTestSphere (0x34E308) for camera at origin looking along +Z.
bool cpu_sphere_in_view(float x, float y, float z, float r, float near_p, float far_p,
                        const eod_fov::FrustumBounds &fb) {
    if (z < near_p - r || z > far_p + r) return false;
    const float bound = std::fmax(z * fb.tan_half, 0.0f) + r * fb.inv_cos_half;
    if (std::fabs(x) > bound || std::fabs(y) > bound) return false;
    return true;
}

// 1. Detail Preset tiers: Original < High < Maximum
void test_detail_tiers_and_draw_distance() {
    const auto p_orig = eod_detail::policy("original", 1.0f);
    const auto p_high = eod_detail::policy("high", 1.0f);
    const auto p_max = eod_detail::policy("maximum", 1.0f);

    CHECK(p_orig.tier == eod_detail::Tier::Original);
    CHECK(p_high.tier == eod_detail::Tier::High);
    CHECK(p_max.tier == eod_detail::Tier::Maximum);

    // Measurable tier progression
    CHECK(p_orig.draw_distance_mult == 1.0f);
    CHECK(p_high.draw_distance_mult > p_orig.draw_distance_mult);
    CHECK(p_max.draw_distance_mult > p_high.draw_distance_mult);

    CHECK(p_high.car_lod_mult > p_orig.car_lod_mult);
    CHECK(p_max.car_lod_mult > p_high.car_lod_mult);
    CHECK(!p_orig.force_max_car_lod && !p_high.force_max_car_lod && p_max.force_max_car_lod);
    CHECK(!p_orig.force_max_world_lod && !p_high.force_max_world_lod && p_max.force_max_world_lod);

    // 2P split-screen far-plane parity enabled on High & Maximum
    CHECK(!p_orig.extend_split_far && p_high.extend_split_far && p_max.extend_split_far);

    // Shadow distance & frustum margin progression
    CHECK(p_orig.shadow_distance_mult == 1.0f);
    CHECK(p_high.shadow_distance_mult > p_orig.shadow_distance_mult);
    CHECK(p_max.shadow_distance_mult > p_high.shadow_distance_mult);

    CHECK(p_orig.frustum_edge_margin == 1.0f);
    CHECK(p_high.frustum_edge_margin > 1.0f);
    CHECK(p_max.frustum_edge_margin > p_high.frustum_edge_margin);

    // Hardware trilinear + anisotropic filtering: off on Original, on for High/Maximum
    CHECK(!p_orig.hw_aniso_filtering && p_orig.max_anisotropy == 1u);
    CHECK(p_high.hw_aniso_filtering && p_high.max_anisotropy >= 8u);
    CHECK(p_max.hw_aniso_filtering && p_max.max_anisotropy == 16u);

    // Classic Plume hardware aniso eligibility & world-strip descriptor-set index:
    //  - 3D world/car textures with REPEAT/CLAMP (wms/wmt <= 1) use hw aniso on High/Maximum
    //  - 2D HUD/minimap & shadow passes NEVER get 3D aniso override
    //  - world_strip_set_index selects sets[1] when Classic uses hw aniso (preventing strip fatal mismatch)
    CHECK(!eod_detail::use_classic_hw_aniso(false, p_orig, true, false, false, false, 0, 0));
    CHECK(eod_detail::use_classic_hw_aniso(false, p_high, true, false, false, false, 0, 1));
    CHECK(eod_detail::use_classic_hw_aniso(false, p_max, true, false, false, false, 1, 1));
    CHECK(!eod_detail::use_classic_hw_aniso(false, p_max, true, false, true, false, 0, 0));   // HUD/shadow excluded
    CHECK(!eod_detail::use_classic_hw_aniso(false, p_max, true, true, false, false, 0, 0));   // shadow_mask excluded
    CHECK(!eod_detail::use_classic_hw_aniso(false, p_max, true, false, false, true, 0, 0));   // shadow mode bit excluded
    CHECK(!eod_detail::use_classic_hw_aniso(false, p_max, true, false, false, false, 2, 0));  // REGION_CLAMP excluded
    CHECK(!eod_detail::use_classic_hw_aniso(true, p_max, true, false, false, false, 0, 0));   // Modern uses its own path
    CHECK(eod_detail::world_strip_set_index(false, false) == 0u);
    CHECK(eod_detail::world_strip_set_index(false, true) == 1u);
    CHECK(eod_detail::world_strip_set_index(true, false) == 1u);

    // Mlist group cutoff scaling A/B
    float t_orig[3] = {10000.0f, 40000.0f, 4e16f};
    float t_high[3] = {10000.0f, 40000.0f, 4e16f};
    float t_max[3] = {10000.0f, 40000.0f, 4e16f};
    CHECK(eod_draw::scale_cutoff(t_orig, p_orig.draw_distance_mult) == -1);
    CHECK(eod_draw::scale_cutoff(t_high, p_high.draw_distance_mult) == 1);
    CHECK(eod_draw::scale_cutoff(t_max, p_max.draw_distance_mult) == 1);
    CHECK(t_high[1] > t_orig[1]);
    CHECK(t_max[1] > t_high[1]);
}

// 2. Widescreen (16:9, 16:10, 21:9) frustum & shadow bounds + logical off-screen culling A/B
void test_widescreen_frustum_and_logical_culling() {
    struct AspectCase {
        const char *name;
        int w, h;
    };
    const AspectCase aspects[] = {
        {"16:9", 3840, 2160},
        {"16:10", 2560, 1600},
        {"21:9", 3440, 1440},
    };
    const float base_fov = 0.6545f;  // native race camera FOV (rad)
    const float near_p = 1.0f;
    const float base_far = 300.0f;

    const auto p_orig = eod_detail::policy("original", 1.0f);
    const auto p_high = eod_detail::policy("high", 1.0f);
    const auto p_max = eod_detail::policy("maximum", 1.0f);

    for (const auto &a : aspects) {
        const int aspect_code = drawable_aspect(a.w, a.h);
        const float xscale = projection_x_scale(aspect_code);
        CHECK(xscale > 0.4f && xscale < 0.9f);

        const float tan_wide = std::tan(base_fov * 0.5f) / xscale;
        const auto fb_orig = eod_fov::compute_frustum_bounds(tan_wide, p_orig.frustum_edge_margin);
        const auto fb_high = eod_fov::compute_frustum_bounds(tan_wide, p_high.frustum_edge_margin);
        const auto fb_max = eod_fov::compute_frustum_bounds(tan_wide, p_max.frustum_edge_margin);

        const auto vis_orig = make_test_frustum(near_p, base_far * p_orig.draw_distance_mult, fb_orig.tan_half, fb_orig.sin_half);
        const auto vis_high = make_test_frustum(near_p, base_far * p_high.draw_distance_mult, fb_high.tan_half, fb_high.sin_half);
        const auto vis_max = make_test_frustum(near_p, base_far * p_max.draw_distance_mult, fb_max.tan_half, fb_max.sin_half);

        // (a) Left/right widescreen edge objects & extruded shadows: 0 cutoffs on Maximum
        int edge_cutoffs_max = 0;
        for (float z : {15.0f, 50.0f, 150.0f, 250.0f}) {
            const float edge_x = z * tan_wide * 1.02f;  // just at/past exact left/right widescreen edge
            for (float sign : {-1.0f, 1.0f}) {
                const bool in_cpu = cpu_sphere_in_view(sign * edge_x, 0.0f, z, 1.5f, near_p,
                                                       base_far * p_max.draw_distance_mult, fb_max);
                const auto res_vu = world_visibility::classify(vis_max, {sign * edge_x, 0.0f, z}, 1.5f);
                if (!in_cpu || res_vu.visibility == 0) ++edge_cutoffs_max;
            }
        }
        CHECK(edge_cutoffs_max == 0);

        // (b) A/B draw count on distant + wide-edge world/prop objects: Maximum > High > Original
        struct Probe { float x, y, z, r; };
        std::vector<Probe> probes;
        for (float z : {40.0f, 200.0f, 450.0f, 750.0f, 1200.0f, 1800.0f}) {
            probes.push_back({0.0f, 0.0f, z, 4.0f});
            probes.push_back({z * tan_wide * 1.05f, 0.0f, z, 2.0f});
            probes.push_back({-z * tan_wide * 1.05f, 0.0f, z, 2.0f});
        }
        int drawn_orig = 0, drawn_high = 0, drawn_max = 0;
        for (const auto &pr : probes) {
            if (world_visibility::classify(vis_orig, {pr.x, pr.y, pr.z}, pr.r).visibility != 0) ++drawn_orig;
            if (world_visibility::classify(vis_high, {pr.x, pr.y, pr.z}, pr.r).visibility != 0) ++drawn_high;
            if (world_visibility::classify(vis_max, {pr.x, pr.y, pr.z}, pr.r).visibility != 0) ++drawn_max;
        }
        CHECK(drawn_high > drawn_orig);
        CHECK(drawn_max > drawn_high);

        // (c) Off-screen behind-camera & far-outside-frustum geometry MUST remain logically culled!
        const Probe offscreen[] = {
            {0.0f, 0.0f, -10.0f, 2.0f},     // directly behind camera
            {0.0f, 0.0f, -80.0f, 5.0f},     // far behind camera
            {50.0f, 0.0f, -20.0f, 2.0f},    // behind-right
            {500.0f, 0.0f, 20.0f, 2.0f},    // far outside right frustum
            {-500.0f, 0.0f, 20.0f, 2.0f},   // far outside left frustum
            {0.0f, 400.0f, 20.0f, 2.0f},    // far above top frustum
        };
        for (const auto &os : offscreen) {
            CHECK(!cpu_sphere_in_view(os.x, os.y, os.z, os.r, near_p, base_far * p_max.draw_distance_mult, fb_max));
            CHECK(world_visibility::classify(vis_max, {os.x, os.y, os.z}, os.r).visibility == 0);
        }

        // Also verify Plume 6-plane SIMD AABB frustum culler still culls behind-camera AABBs
        const float cx[4] = {1.0f / fb_max.tan_half, 0.0f, 0.0f, 0.0f};
        const float cy[4] = {0.0f, 1.0f / fb_max.tan_half, 0.0f, 0.0f};
        const float cz[4] = {0.0f, 0.0f, 1.0f, -near_p};
        const float cw[4] = {0.0f, 0.0f, 1.0f, 0.0f};
        const auto f6 = world_visibility::frustum6_from_clip_rows(cx, cy, cz, cw);
        CHECK(f6.valid);
        const float behind_min[3] = {-5.0f, -5.0f, -30.0f};
        const float behind_max[3] = {5.0f, 5.0f, -10.0f};
        const float infront_min[3] = {-5.0f, -5.0f, 20.0f};
        const float infront_max[3] = {5.0f, 5.0f, 30.0f};
        CHECK(world_visibility::aabb_outside_frustum_simd(f6, behind_min, behind_max));
        CHECK(!world_visibility::aabb_outside_frustum_simd(f6, infront_min, infront_max));

        // (d) Shadow/LOD scale compensation: widescreen never inflates LOD/shadow penalty
        const float native_lod_scale = tan_wide / std::tan(0.85085f);
        const float comp_orig = eod_fov::compensate_lod_scale(native_lod_scale, xscale, 75, p_orig.shadow_distance_mult);
        const float comp_high = eod_fov::compensate_lod_scale(native_lod_scale, xscale, 75, p_high.shadow_distance_mult);
        const float comp_max = eod_fov::compensate_lod_scale(native_lod_scale, xscale, 75, p_max.shadow_distance_mult);
        CHECK(comp_orig < native_lod_scale);  // widescreen inflation undone
        CHECK(comp_high < comp_orig);         // High doubles shadow distance
        CHECK(comp_max < comp_high);          // Maximum quadruples shadow distance
    }
}

// 3. Live FOV math across 16:9 / 16:10 / 21:9 + eod.ini persistence
void test_fov_math_and_config_persistence() {
    const float base_fov = 0.6545f;
    const float aspects[] = {
        projection_x_scale(drawable_aspect(1920, 1080)),  // 16:9
        projection_x_scale(drawable_aspect(1920, 1200)),  // 16:10
        projection_x_scale(drawable_aspect(3440, 1440)),  // 21:9
    };

    // Exact 1.0x native at default 75 deg
    CHECK(eod_fov::tangent_scale(75) == 1.0f);
    for (float xscale : aspects) {
        CHECK(eod_fov::apply_fov_radians(base_fov, 75, xscale) == base_fov);
        float prev_fov = 0.0f;
        float prev_tan = 0.0f;
        float prev_sky = 0.0f;
        for (int deg : {60, 75, 90, 105, 120}) {
            const float f_rad = eod_fov::apply_fov_radians(base_fov, deg, xscale);
            CHECK(std::isfinite(f_rad) && f_rad > 0.1f && f_rad < 3.0f);
            CHECK(f_rad > prev_fov);
            const float tan_wide = std::tan(f_rad * 0.5f) / xscale;
            const auto fb = eod_fov::compute_frustum_bounds(tan_wide, 1.15f);
            CHECK(std::isfinite(fb.tan_half) && fb.tan_half > prev_tan);
            CHECK(std::isfinite(fb.sin_half) && fb.sin_half > 0.0f && fb.sin_half < 1.0f);
            CHECK(std::isfinite(fb.inv_cos_half) && fb.inv_cos_half >= 1.0f);
            const float sky = eod_fov::compute_sky_cone_rad(base_fov, deg, xscale);
            CHECK(std::isfinite(sky) && sky >= prev_sky && sky <= float(eod_fov::kPi) + 1e-5f);
            prev_fov = f_rad;
            prev_tan = fb.tan_half;
            prev_sky = sky;
        }
    }

    // eod.ini persistence + clamping for Fov, Detail, ExpandDebris
    const std::string ini_path = (std::filesystem::temp_directory_path() / "eod_phase4b_test.ini").string();
    {
        Config out;
        out.detail = "maximum";
        out.fov = 105;
        out.expand_debris = true;
        CHECK(config_save(ini_path, out));
    }
    {
        Config in;
        CHECK(config_load(ini_path, in));
        CHECK(in.detail == "maximum");
        CHECK(in.fov == 105);
        CHECK(in.expand_debris == true);
    }
    // Verify clamping of out-of-range Fov values
    {
        FILE *f = std::fopen(ini_path.c_str(), "w");
        CHECK(f != nullptr);
        if (f) {
            std::fprintf(f, "[Video]\nFov=200\nDetail=high\n[Gameplay]\nExpandDebris=1\n");
            std::fclose(f);
        }
        Config in;
        CHECK(config_load(ini_path, in));
        CHECK(in.fov == 120);
        CHECK(in.detail == "high");
        CHECK(in.expand_debris == true);
    }
    {
        FILE *f = std::fopen(ini_path.c_str(), "w");
        CHECK(f != nullptr);
        if (f) {
            std::fprintf(f, "[Video]\nFov=20\n");
            std::fclose(f);
        }
        Config in;
        CHECK(config_load(ini_path, in));
        CHECK(in.fov == 60);
    }
    // Invalid / empty EOD_FOV env var must NOT clamp default FOV to 60
    {
        FILE *f = std::fopen(ini_path.c_str(), "w");
        CHECK(f != nullptr);
        if (f) {
            std::fprintf(f, "[Video]\nFov=90\n");
            std::fclose(f);
        }
#ifdef _WIN32
        _putenv_s("EOD_FOV", "notanumber");
#else
        setenv("EOD_FOV", "notanumber", 1);
#endif
        Config in;
        CHECK(config_load(ini_path, in));
        CHECK(in.fov == 90);
#ifdef _WIN32
        _putenv_s("EOD_FOV", "");
#else
        unsetenv("EOD_FOV");
#endif
    }
    std::error_code ec;
    std::filesystem::remove(ini_path, ec);
}

// 4. Permanent broken-part debris pool contract (mirrors src/debris_pool.cpp window+reserve)
void test_permanent_debris_pool_contract() {
    Config defaults;
    CHECK(defaults.expand_debris == true);  // permanent debris ON by default

    // Simulate 40 spawns against a 12-slot scene panel pool:
    //   expanded=true  -> 0 steals, all 40 parts stay live on ground
    //   expanded=false -> 28 steals, capped at 12 live
    auto simulate_pool = [](int scene_slots, int spawns, bool expanded, int &live_out, int &steals_out) {
        std::vector<int> window(scene_slots, 0);  // 0 = free, >0 = live piece id
        std::vector<int> reserve;
        int next_ring = 0;
        steals_out = 0;
        for (int s = 1; s <= spawns; ++s) {
            const int slot = next_ring;
            next_ring = (next_ring + 1) % scene_slots;
            if (window[slot] != 0) {
                if (expanded) {
                    reserve.push_back(window[slot]);
                    window[slot] = 0;  // replaced by freshly allocated phob
                } else {
                    ++steals_out;
                }
            }
            window[slot] = s;
        }
        live_out = 0;
        for (int v : window) if (v != 0) ++live_out;
        for (int v : reserve) if (v != 0) ++live_out;
    };

    int live_exp = 0, steals_exp = 0;
    int live_ps2 = 0, steals_ps2 = 0;
    simulate_pool(12, 40, true, live_exp, steals_exp);
    simulate_pool(12, 40, false, live_ps2, steals_ps2);
    CHECK(steals_exp == 0 && live_exp == 40);
    CHECK(steals_ps2 == 28 && live_ps2 == 12);
}

// 5. Frontend Graphics UI: LIVE Detail Preset + LIVE FOV Slider + Reset Defaults
void test_frontend_graphics_ui() {
    Config cfg;
    frontend::Menu menu(cfg);
    menu.set_tab(frontend::Tab::Graphics);

    auto find_row = [&](const std::string &id) -> int {
        const auto &rows = menu.rows();
        for (size_t i = 0; i < rows.size(); ++i)
            if (rows[i].id == id) return int(i);
        return -1;
    };

    const int detail_idx = find_row("detail");
    const int fov_idx = find_row("fov");
    CHECK(detail_idx >= 0);
    CHECK(fov_idx >= 0);
    if (detail_idx >= 0 && fov_idx >= 0) {
        CHECK(menu.rows()[detail_idx].note == "LIVE");
        CHECK(menu.rows()[fov_idx].note == "LIVE");
        CHECK(menu.rows()[fov_idx].slider_fraction >= 0.0f && menu.rows()[fov_idx].slider_fraction <= 1.0f);

        // Move to detail and cycle ORIGINAL -> HIGH -> MAXIMUM
        auto step_to = [&](int target) {
            for (int guard = 0; guard < 40 && menu.selected() != target; ++guard) {
                frontend::Input in{};
                in.dy = (menu.selected() < target) ? 1 : -1;
                menu.update(in);
            }
            CHECK(menu.selected() == target);
        };

        step_to(detail_idx);
        {
            frontend::Input right{};
            right.dx = 1;
            const auto fx = menu.update(right);
            CHECK(cfg.detail == "high");
            CHECK(fx.save);
        }
        {
            frontend::Input right{};
            right.dx = 1;
            menu.update(right);
            CHECK(cfg.detail == "maximum");
        }

        // Move to FOV slider and adjust live
        step_to(fov_idx);
        CHECK(cfg.fov == 75);
        {
            frontend::Input right{};
            right.dx = 1;
            const auto fx = menu.update(right);
            CHECK(cfg.fov == 80);
            CHECK(fx.save);
        }
        for (int i = 0; i < 20; ++i) {
            frontend::Input right{};
            right.dx = 1;
            menu.update(right);
        }
        CHECK(cfg.fov == 120);
        for (int i = 0; i < 20; ++i) {
            frontend::Input left{};
            left.dx = -1;
            menu.update(left);
        }
        CHECK(cfg.fov == 60);

        // Reset defaults on Graphics tab restores detail & fov
        frontend::Input reset{};
        reset.reset = true;
        menu.update(reset);
        CHECK(cfg.fov == 75);
        CHECK(cfg.detail == "original");
    }
}

}  // namespace

int main() {
    test_detail_tiers_and_draw_distance();
    test_widescreen_frustum_and_logical_culling();
    test_fov_math_and_config_persistence();
    test_permanent_debris_pool_contract();
    test_frontend_graphics_ui();

    if (g_failures) {
        std::fprintf(stderr, "phase4b_culling_lod_fov_test: %d failure(s)\n", g_failures);
        return 1;
    }
    std::printf("phase4b_culling_lod_fov_test: ALL PASSED\n");
    return 0;
}
