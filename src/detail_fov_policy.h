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
    float tan_half;     // 0x4CD378: horizontal/vertical frustum tangent
    float sin_half;     // 0x4CD37C: sin(half_angle) for VU0/MlistVisibilityCalc radius_scale
    float inv_cos_half; // 0x4CD380: 1/cos(half_angle) for CPU FrustumTestSphere sphere radius
};

// Widen CPU/VU0 frustum culling bounds by edge_margin (>= 1.0) without altering the
// 3D projection matrix or disabling behind-camera / outside-frustum culling.
inline FrustumBounds compute_frustum_bounds(float tan_wide, float edge_margin) {
    const double t0 = (std::isfinite(tan_wide) && tan_wide > 1e-4f) ? double(tan_wide) : 0.5;
    const double m = (std::isfinite(edge_margin) && edge_margin > 1.0f) ? double(edge_margin) : 1.0;
    const double max_tan = std::tan(85.0 * (kPi / 180.0));  // ~11.43, always finite & positive
    const double tc = std::min(t0 * m, max_tan);
    const double half = std::atan(tc);
    const double c = std::max(std::cos(half), 1e-4);
    return FrustumBounds{float(tc), float(std::sin(half)), float(1.0 / c)};
}

// Native ProjectionGetFovLodScale (0x3DD638) = tan(fov_wide / 2) / tan(0.85085).
// Wider aspect (16:9, 16:10, 21:9) and higher user FOV inflate tan(fov_wide / 2),
// which causes projected shadows (0x30A608) and car LODs to fade/drop prematurely.
// Undo that inflation and apply the detail tier's shadow distance multiplier.
inline float compensate_lod_scale(float native_lod_scale, float aspect_x_scale,
                                  int fov_deg, float shadow_distance_mult) {
    if (!std::isfinite(native_lod_scale) || native_lod_scale <= 0.0f) return native_lod_scale;
    const double xscale = (std::isfinite(aspect_x_scale) && aspect_x_scale > 0.25f && aspect_x_scale < 1.0f)
                              ? double(aspect_x_scale)
                              : 1.0;
    const double fov_scale = std::max(1.0, double(tangent_scale(fov_deg)));
    const double tier_div = (std::isfinite(shadow_distance_mult) && shadow_distance_mult > 1.0f)
                                ? double(shadow_distance_mult)
                                : 1.0;
    const double compensated = double(native_lod_scale) * xscale / (fov_scale * tier_div);
    return float(std::clamp(compensated, 0.05, double(native_lod_scale)));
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

}  // namespace eod_fov
