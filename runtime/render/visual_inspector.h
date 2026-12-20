// visual_inspector.h - Pure C++20 F9 In-Game Visual & Geometry Inspector.
// Click any 3D surface, car, track mesh, or HUD/UI widget to dump
// debug_inspect/shot.png (with 24px red crosshair + corner stamp) and
// debug_inspect/context.json (geometry provenance, Reversed-Z depth state,
// Z-fighting pair detection, and HUD/UI widget hits).
#pragma once

#include <cstddef>
#include <cstdint>
#include <source_location>
#include <string>
#include <vector>

namespace visual_inspector {

struct UiRect {
    float x0 = 0.0f;
    float y0 = 0.0f;
    float x1 = 0.0f;
    float y1 = 0.0f;
};

struct InspectHit {
    std::string source;               // "classic_flush", "cooked_world", "hud_ui"
    float depth_ndc = 0.0f;           // Vulkan Reversed-Z NDC [0..1] (1 = near, 0 = far)
    float depth_delta_from_closest = 0.0f;
    float linear_depth_m = -1.0f;     // eye-space clip-W / approx meters when available
    float depth_delta_m = -1.0f;      // |linear_depth_m - closest_linear_depth_m|
    uint32_t draw_submission_index = 0;
    std::string kind;                 // "KIND_WORLD", "KIND_QUEUE", "KIND_HUD", "KIND_UI_WIDGET", ...
    std::string tex_name_or_id;
    uint32_t pipeline_key = 0;
    uint8_t bias_tier = 0;
    float depth_bias = 0.0f;
    float depth_bias_clamp = 0.0f;
    float slope_scaled_depth_bias = 0.0f;
    std::string cull_mode = "NONE";
    std::string blend_mode = "OPAQUE";
    bool alpha_test = false;
    std::string ui_widget_id;
    UiRect ui_rect{};
    bool has_ui_rect = false;
    std::string source_file;
    uint32_t source_line = 0;
    std::string source_func;
};

struct ZFightingPair {
    size_t index_a = 0;
    size_t index_b = 0;
    uint32_t draw_index_a = 0;
    uint32_t draw_index_b = 0;
    float depth_delta_ndc = 0.0f;
    float depth_delta_m = -1.0f;
};

struct ZFightingSummary {
    bool detected = false;
    float threshold_m = 0.05f;
    float threshold_ndc = 1.0e-4f;
    std::vector<ZFightingPair> pairs;
};

struct CaptureReport {
    int click_x = 0;
    int click_y = 0;
    int window_w = 0;
    int window_h = 0;
    float ndc_x = 0.0f;
    float ndc_y = 0.0f;
    std::string map_name;
    std::string depth_format = "D32_SFLOAT";
    bool reverse_z = true;
    std::string depth_func = "GREATER_EQUAL";
    std::vector<InspectHit> hits_at_pixel;     // top 8 3D hits sorted nearest-first
    std::vector<InspectHit> ui_hits_at_pixel;  // HUD + Unified UI hits covering (click_x, click_y)
    ZFightingSummary z_fighting_suspects;
};

struct HostHooks {
    void (*pause_physics)() = nullptr;
    void (*unpause_physics)() = nullptr;
    void (*set_cursor_unlocked)(bool unlocked) = nullptr;
    bool (*read_display)(std::vector<uint32_t> &rgba, int &w, int &h) = nullptr;
    bool (*write_png)(const char *path, const std::vector<uint32_t> &rgba, int w, int h) = nullptr;
    std::string (*active_map_name)() = nullptr;
    uint64_t (*time_us)() = nullptr;
};

// Runtime host wiring (called once during startup; safe to omit in unit tests).
void set_host_hooks(const HostHooks &hooks);

// Renderer-side callback invoked during finalize_capture() to pick against the
// complete cached frame (both live mid-frame clicks and paused CMD_REDRAW).
// Returns true if a cached frame was available and tested (even with 0 hits).
void set_repick_callback(bool (*fn)());

// State machine (F9 / UI toggle / Esc).
void toggle();
void set_active(bool active);
bool is_active();

// Zero-overhead fast check for render hot paths.
bool is_capture_requested();

// Arm a single-frame capture at window pixel (px, py) within (win_w, win_h).
void request_capture(int px, int py, int win_w, int win_h);

// Current capture query (valid while is_capture_requested() is true).
void capture_query(int &px, int &py, int &win_w, int &win_h, float &ndc_x, float &ndc_y);

// Mark that a scene picking pass actually executed for the current capture.
void mark_scene_picked();
bool is_scene_picked();

// Remove prior 3D / retail HUD hits while preserving overlay KIND_UI_WIDGET hits.
void clear_scene_hits();

// Record a 3D or HUD/UI hit during an armed capture.
void record_hit(InspectHit hit, std::source_location loc = std::source_location::current());
void record_ui_hit(InspectHit hit, std::source_location loc = std::source_location::current());

// Finalize armed capture: readback framebuffer, stamp crosshair + corner text,
// write <output_dir>/shot.png and <output_dir>/context.json, reset capture flag.
// When force_immediate is false and no scene picking pass has executed yet,
// defers for a few vblanks so mid-frame clicks do not finalize with 0 hits.
bool finalize_capture(const std::string &output_dir = "debug_inspect", bool force_immediate = false);

// Toast message (valid for 1.5s after capture completes).
std::string toast_message(uint64_t now_us);

// ---- Pure helpers (also exercised directly by unit tests) ------------------
void decode_bias_tier(uint8_t tier, float &depth_bias, float &clamp, float &slope);
std::string decode_pipeline_blend_mode(uint32_t pipeline_key);
const char *kind_to_string(uint32_t kind);

// Clip-space point-in-triangle test against Vulkan Reversed-Z NDC (ndc_x, ndc_y).
// When check_depth is false (un-depth-tested KIND_HUD / 2D overlays), Z range clipping is skipped.
bool test_projected_triangle(const float v0[4], const float v1[4], const float v2[4],
                             float ndc_x, float ndc_y, float &out_ndc_z, float &out_clip_w,
                             bool check_depth = true);

// Sorts 3D hits nearest-first (top 8), separates HUD/UI hits, detects Z-fighting pairs.
CaptureReport analyze_hits(int px, int py, int win_w, int win_h,
                           const std::string &map_name,
                           std::vector<InspectHit> raw_hits);

// Formats CaptureReport into deterministic pretty-printed JSON.
std::string build_context_json(const CaptureReport &report);

// Stamps a 24px red crosshair (2px stroke, 4px open center gap) at (cx, cy)
// and a compact corner stamp ("map | (x,y) | N hits") directly into an RGBA buffer.
void stamp_crosshair_and_banner(std::vector<uint32_t> &rgba, int w, int h,
                                int cx, int cy,
                                const std::string &map_name,
                                size_t hit_count);

}  // namespace visual_inspector
