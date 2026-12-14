#pragma once
// Phase 4B (4.4 Logical Culling, 4K Crispness & Detail Tiers + 4.5 Live FOV)
// Pure policy & projection/frustum math shared by runtime hooks, Plume renderer,
// frontend UI, and automated unit tests.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

namespace eod_detail {

enum class Tier { Original = 0, High = 1, Maximum = 2 };

struct Policy {
    Tier tier = Tier::Original;
    float draw_distance_mult = 1.0f;   // track mlist cutoff + projection far multiplier (1..8)
    float car_lod_mult = 1.0f;         // car LOD threshold multiplier
    bool force_max_car_lod = false;    // lock cars to highest detail level (+0x550)
    bool force_max_world_lod = false;  // hold nearest world mlist mesh through cutoff
    bool extend_split_far = false;     // restore full far plane in 2P/4P split-screen
    float shadow_distance_mult = 1.0f; // projected shadow fade-out distance multiplier
    float frustum_edge_margin = 1.0f;  // horizontal/vertical frustum guard (>= 1.0; behind-camera culling stays exact)
    bool hw_aniso_filtering = false;   // hardware trilinear + anisotropic sampling in Classic Plume
    uint32_t max_anisotropy = 1;       // target anisotropy (1, 8, 16)
};

inline Tier parse_tier(const std::string &detail) {
    if (detail == "maximum" || detail == "MAXIMUM") return Tier::Maximum;
    if (detail == "high" || detail == "HIGH") return Tier::High;
    return Tier::Original;
}

inline Policy policy(const std::string &detail, float /*configured_draw_distance*/ = 1.0f) {
    const Tier t = parse_tier(detail);
    Policy p{};
    p.tier = t;
    switch (t) {
    case Tier::Original:
        p.draw_distance_mult = 1.0f;
        p.car_lod_mult = 1.0f;
        p.force_max_car_lod = false;
        p.force_max_world_lod = false;
        p.extend_split_far = false;
        p.shadow_distance_mult = 1.0f;
        p.frustum_edge_margin = 1.0f;
        p.hw_aniso_filtering = false;
        p.max_anisotropy = 1;
        break;
    case Tier::High:
        // Tuned for 2P split-screen & crisp high-FPS gameplay.
        p.draw_distance_mult = 3.0f;
        p.car_lod_mult = 3.0f;
        p.force_max_car_lod = false;
        p.force_max_world_lod = false;
        p.extend_split_far = true;
        p.shadow_distance_mult = 2.0f;
        p.frustum_edge_margin = 1.08f;
        p.hw_aniso_filtering = true;
        p.max_anisotropy = 8;
        break;
    case Tier::Maximum:
        // Full 4K / ultrawide crispness: max draw distance, max LODs, 16x aniso, zero edge clip.
        p.draw_distance_mult = 8.0f;
        p.car_lod_mult = 1000.0f;
        p.force_max_car_lod = true;
        p.force_max_world_lod = true;
        p.extend_split_far = true;
        p.shadow_distance_mult = 4.0f;
        p.frustum_edge_margin = 1.15f;
        p.hw_aniso_filtering = true;
        p.max_anisotropy = 16;
        break;
    }
    return p;
}

// Classic Plume hardware trilinear + anisotropic sampling eligibility.
// Excludes Modern look (already uses samplers[8..15]), 2D HUD/minimap, shadow passes,
// and REGION_CLAMP/REGION_REPEAT wrap modes (wms/wmt > 1).
inline bool use_classic_hw_aniso(bool modern, const Policy &p, bool has_tex, bool is_shadow_mask,
                                 bool is_hud_or_shadow_kind, bool shadow_mode_bit,
                                 uint32_t wms, uint32_t wmt) {
    return !modern && p.hw_aniso_filtering && has_tex && !is_shadow_mask &&
           !is_hud_or_shadow_kind && !shadow_mode_bit && wms <= 1u && wmt <= 1u;
}

// PreparedWorldStrip holds sets[0] (Classic GS) and sets[1] (trilinear+aniso 8|wms<<1|wmt<<2).
// When Classic uses hardware anisotropy, its sampler matches sets[1].
inline uint32_t world_strip_set_index(bool modern, bool classic_hw_aniso) {
    return (modern || classic_hw_aniso) ? 1u : 0u;
}

// Phase 4C (4.6): Classic Plume car body (VU1 0x2E0, M_SPEC) mip-0 lock.
// Guarantees player & visible car bodies always sample mip-0 with linear filtering
// (samplers[1|3|5|7]: min/mag LINEAR, maxLOD=0), never downscaling to blurry mip levels.
inline bool use_car_mip0_sampler(bool modern, bool has_tex, bool is_car_body_spec,
                                 uint32_t wms, uint32_t wmt) {
    return !modern && has_tex && is_car_body_spec && wms <= 1u && wmt <= 1u;
}

inline uint32_t car_mip0_sampler_index(uint32_t wms, uint32_t wmt) {
    return 1u | (wms ? 2u : 0u) | (wmt ? 4u : 0u);
}

// Phase 4C (4.6): Pin .tm0 hi-res mip0 textures for all active player cars (slots 0..views-1)
// across all detail tiers & split-screen counts, and for all visible cars on Detail=Maximum.
inline bool should_pin_car_tex_mip0(uint32_t car_slot, uint32_t active_views, const Policy &p) {
    if (p.force_max_car_lod) return true;
    const uint32_t player_count = std::clamp(active_views, 1u, 4u);
    return car_slot < player_count;
}

}  // namespace eod_detail

namespace eod_fov {

inline constexpr int kMinFovDeg = 60;
inline constexpr int kMaxFovDeg = 120;
inline constexpr int kDefaultFovDeg = 75;
inline constexpr int kFovStepDeg = 5;
inline constexpr double kPi = 3.14159265358979323846;

inline int clamp_fov_deg(int deg) {
    return std::clamp(deg, kMinFovDeg, kMaxFovDeg);
}

// Relative tangent scale vs native 75 deg baseline. Exact 1.0f at default.
inline float tangent_scale(int fov_deg) {
    const int clamped = clamp_fov_deg(fov_deg);
    if (clamped == kDefaultFovDeg) return 1.0f;
    const double rad = double(clamped) * (kPi / 360.0);
    const double ref = double(kDefaultFovDeg) * (kPi / 360.0);
    return float(std::tan(rad) / std::tan(ref));
}

// Scale a native camera FOV (radians) for the user's FOV setting while ensuring
// the widescreen-widened horizontal half-FOV stays safely below 82 deg (no matrix inversion).
inline float apply_fov_radians(float base_fov_rad, int fov_deg, float aspect_x_scale) {
    const int clamped = clamp_fov_deg(fov_deg);
    if (!std::isfinite(base_fov_rad) || base_fov_rad <= 0.05f || base_fov_rad >= 3.0f) return base_fov_rad;
    if (clamped == kDefaultFovDeg) return base_fov_rad;
    const double xscale = (std::isfinite(aspect_x_scale) && aspect_x_scale > 0.25f && aspect_x_scale <= 2.0f)
                              ? double(aspect_x_scale)
                              : 1.0;
    const double max_wide_tan = std::tan(82.0 * (kPi / 180.0));  // ~7.115
    const double max_base_tan = max_wide_tan * xscale;
    const double half_tan = std::min(std::tan(double(base_fov_rad) * 0.5) * double(tangent_scale(clamped)),
                                     max_base_tan);
    return float(2.0 * std::atan(half_tan));
}

struct FrustumBounds {
    float tan_half;            // 0x4CD378: horizontal/vertical frustum tangent
    float sin_half;            // 0x4CD37C: sin(half_angle) for VU0/MlistVisibilityCalc radius_scale
    float inv_cos_half;        // 0x4CD380: 1/cos(half_angle) for CPU FrustumTestSphere sphere radius
    float inv_cos_guard_ratio; // 0x4CD384: (1/cos(guard_half)) / (1/cos(half)) for clipFlag guardband
};

// Phase 4C (4.6): Widescreen & FOV frustum edge guard across ALL detail tiers.
// Native 4:3 at 75 deg keeps tier_margin (1.0 / 1.08 / 1.15). Widescreen (16:10, 16:9, 21:9)
// or wider FOV always applies a minimum edge guard (>= 1.08, scaling up for ultrawide) so
// zero assets pop out at left/right edges while behind-camera & far-plane culling stay exact.
inline float effective_frustum_margin(float tier_margin, float aspect_x_scale, int fov_deg) {
    float m = (std::isfinite(tier_margin) && tier_margin >= 1.0f) ? tier_margin : 1.0f;
    const bool wide = std::isfinite(aspect_x_scale) && aspect_x_scale > 0.25f && aspect_x_scale < 0.999f;
    const bool wide_fov = clamp_fov_deg(fov_deg) > kDefaultFovDeg;
    if (wide || wide_fov) {
        float widescreen_floor = 1.08f;
        if (wide && aspect_x_scale < 0.70f) {
            // Ultrawide (e.g., 21:9 -> xscale ~0.571): stronger horizontal edge guard.
            widescreen_floor = 1.14f;
        } else if (wide && aspect_x_scale < 0.80f) {
            // 16:9 (xscale 0.75)
            widescreen_floor = 1.10f;
        }
        m = std::max(m, widescreen_floor);
    }
    return m;
}

// Widen CPU/VU0 frustum culling bounds by edge_margin (>= 1.0) without altering the
// 3D projection matrix or disabling behind-camera / outside-frustum culling.
inline FrustumBounds compute_frustum_bounds(float tan_wide, float edge_margin) {
    const double t0 = (std::isfinite(tan_wide) && tan_wide > 1e-4f) ? double(tan_wide) : 0.5;
    const double m = (std::isfinite(edge_margin) && edge_margin > 1.0f) ? double(edge_margin) : 1.0;
    const double max_tan = std::tan(85.0 * (kPi / 180.0));  // ~11.43, always finite & positive
    const double tc = std::min(t0 * m, max_tan);
    const double half = std::atan(tc);
    const double c = std::max(std::cos(half), 1e-4);
    // Exact guardband clip ratio from f_0034E530_orig (0x40CCC000 = 6.3984375f):
    // 0x4CD384 = (1 / cos(atan(tc * 6.3984375))) / (1 / cos(half)) = cos(half) / cos(guard_half).
    const double guard_half = std::atan(tc * 6.3984375);
    const double c_guard = std::max(std::cos(guard_half), 1e-5);
    return FrustumBounds{float(tc), float(std::sin(half)), float(1.0 / c), float(c / c_guard)};
}

// Phase 4C (4.6): Projected shadow volume frustum culling sphere radius padding.
// Extruded shadow volumes of off-edge casters (cars, barriers, trees, poles) can cast
// diagonally into the visible left/right widescreen edges; pad the culling sphere radius
// without disabling behind-camera or far-outside-frustum rejection.
inline float shadow_cull_radius(float model_radius, float half_extrude, float aspect_x_scale,
                                int fov_deg, eod_detail::Tier tier) {
    const float base_r = (std::isfinite(model_radius) && model_radius > 0.0f ? model_radius : 0.0f) +
                         (std::isfinite(half_extrude) && half_extrude > 0.0f ? half_extrude : 0.0f);
    const bool wide = std::isfinite(aspect_x_scale) && aspect_x_scale > 0.25f && aspect_x_scale < 0.999f;
    const bool wide_fov = clamp_fov_deg(fov_deg) > kDefaultFovDeg;
    float mult = 1.0f;
    float pad = 0.0f;
    if (tier == eod_detail::Tier::Maximum) {
        mult = 1.35f;
        pad = 2.0f;
    } else if (tier == eod_detail::Tier::High) {
        mult = 1.28f;
        pad = 1.5f;
    } else if (wide || wide_fov) {
        mult = 1.25f;
        pad = 1.5f;
    }
    return base_r * mult + pad;
}

// Native ProjectionGetFovLodScale (0x3DD638) = tan(fov_wide / 2) / tan(0.85085).
// Wider aspect (16:9, 16:10, 21:9), higher user FOV, and 3P/4P ViewGetLodDistanceFactor (2.0)
// inflate effective LOD distance, causing projected shadows (0x30A608/0x230830) and car/prop LODs
// to fade/drop prematurely. Undo that inflation and apply the detail tier's shadow distance multiplier.
inline float compensate_lod_scale(float native_lod_scale, float aspect_x_scale,
                                  int fov_deg, float shadow_distance_mult,
                                  int view_count = 1, bool extend_split_far = false) {
    if (!std::isfinite(native_lod_scale) || native_lod_scale <= 0.0f) return native_lod_scale;
    const double xscale = (std::isfinite(aspect_x_scale) && aspect_x_scale > 0.25f && aspect_x_scale < 1.0f)
                              ? double(aspect_x_scale)
                              : 1.0;
    const double fov_scale = std::max(1.0, double(tangent_scale(fov_deg)));
    const double tier_div = (std::isfinite(shadow_distance_mult) && shadow_distance_mult > 1.0f)
                                ? double(shadow_distance_mult)
                                : 1.0;
    const double split_div = (extend_split_far && view_count >= 3) ? 2.0 : 1.0;
    const double compensated = double(native_lod_scale) * xscale / (fov_scale * tier_div * split_div);
    return float(std::clamp(compensated, 0.05, double(native_lod_scale)));
}

// Phase 4C (4.6): Compensate *0x3DD6CC (f_00353A20: 2 * tan_half / viewport_w) for widescreen,
// wider FOV, and split-screen half-width viewports so the .tm0 hi-res mip0 streamer never treats
// car/world textures as 2x-6x farther away than native 4:3 1P.
inline float compensate_tex_mip_dist_scale(float native_scale, float aspect_x_scale,
                                           int fov_deg, int viewport_w, int screen_w) {
    if (!std::isfinite(native_scale) || native_scale <= 0.0f) return native_scale;
    const double xscale = (std::isfinite(aspect_x_scale) && aspect_x_scale > 0.25f && aspect_x_scale < 1.0f)
                              ? double(aspect_x_scale)
                              : 1.0;
    const double fov_scale = std::max(1.0, double(tangent_scale(fov_deg)));
    double vp_ratio = 1.0;
    if (viewport_w > 0 && screen_w > 0 && viewport_w < screen_w) {
        vp_ratio = std::clamp(double(viewport_w) / double(screen_w), 0.25, 1.0);
    }
    const double compensated = double(native_scale) * xscale * vp_ratio / fov_scale;
    return float(std::clamp(compensated, 1e-6, double(native_scale)));
}

// Widened sky-dome visibility half-cone (radians) for SkyDraw (0x223858).
inline float compute_sky_cone_rad(float view_fov_rad, int fov_deg, float aspect_x_scale) {
    const float fov_scaled = apply_fov_radians(view_fov_rad, fov_deg, aspect_x_scale);
    const double xscale = (std::isfinite(aspect_x_scale) && aspect_x_scale > 0.25f && aspect_x_scale < 1.0f)
                              ? double(aspect_x_scale)
                              : 1.0;
    const double wide_fov = 2.0 * std::atan(std::tan(double(fov_scaled) * 0.5) / xscale);
    // Native uses 0.625 * fov; preserve that ratio on the widened horizontal FOV, capped at pi.
    return float(std::min(wide_fov * 0.625, kPi));
}

// Returns true for 2D HUD / minimap / UI / special projections so live 3D FOV scaling
// never shifts or shrinks 2D HUD elements or the minimap on any aspect ratio.
inline bool is_2d_hud_or_special_projection(uint32_t special_proj, uint32_t fov_bits,
                                            float near_z, float far_z,
                                            const float cam_rot[9], const float cam_pos[3]) {
    if (special_proj != 0) return true;
    // Constant 2D HUD / minimap / UI / special FOV bit patterns:
    // 0x3FB84E8A (82.5 deg 2D HUD/UI), 0x3FB844D1 (82.48 deg HUD/minimap),
    // 0x3FC90FDC (90 deg pi/2 special), 0x3FF5BE0D (110 deg 256x256 envmap).
    if (fov_bits == 0x3FB84E8Au || fov_bits == 0x3FB844D1u ||
        fov_bits == 0x3FC90FDCu || fov_bits == 0x3FF5BE0Du) {
        return true;
    }
    // 3P/4P split-screen 2D HUD + minimap projection
    if (fov_bits == 0x3F53858Au && near_z == 1.0f && far_z == 1000.0f) {
        return true;
    }
    // 2D screen-plane camera (identity rotation, pos = (0, 0, -365))
    if (cam_rot && cam_pos &&
        cam_pos[0] == 0.0f && cam_pos[1] == 0.0f && cam_pos[2] == -365.0f &&
        cam_rot[0] == 1.0f && cam_rot[1] == 0.0f && cam_rot[2] == 0.0f &&
        cam_rot[3] == 0.0f && cam_rot[4] == 1.0f && cam_rot[5] == 0.0f &&
        cam_rot[6] == 0.0f && cam_rot[7] == 0.0f && cam_rot[8] == 1.0f) {
        return true;
    }
    return false;
}

}  // namespace eod_fov
