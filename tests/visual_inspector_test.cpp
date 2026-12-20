// visual_inspector_test.cpp - Unit tests for the pure C++20 F9 Visual & Geometry Inspector.
#include "render/visual_inspector.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {

void check(bool cond, const char *msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::fflush(stderr);
        std::abort();
    }
}

void test_sky_zero_hit_json() {
    auto rep = visual_inspector::analyze_hits(640, 360, 1280, 720, "Anoka", {});
    check(rep.hits_at_pixel.empty(), "sky click must have 0 3D hits");
    check(rep.ui_hits_at_pixel.empty(), "sky click must have 0 UI hits");
    check(!rep.z_fighting_suspects.detected, "sky click must not flag z-fighting");
    check(rep.depth_format == "D32_SFLOAT", "depth_format must be D32_SFLOAT");
    check(rep.reverse_z, "reverse_z must be true");
    check(rep.depth_func == "GREATER_EQUAL", "depth_func must be GREATER_EQUAL");

    const std::string json = visual_inspector::build_context_json(rep);
    check(json.find("\"hits_at_pixel\": []") != std::string::npos, "JSON must contain empty hits_at_pixel");
    check(json.find("\"ui_hits_at_pixel\": []") != std::string::npos, "JSON must contain empty ui_hits_at_pixel");
    check(json.find("\"detected\": false") != std::string::npos, "JSON must have z_fighting_suspects.detected=false");
    check(json.find("\"depth_format\": \"D32_SFLOAT\"") != std::string::npos, "JSON must record D32_SFLOAT");
    check(json.find("\"reverse_z\": true") != std::string::npos, "JSON must record reverse_z=true");
    check(json.find("\"depth_func\": \"GREATER_EQUAL\"") != std::string::npos, "JSON must record GREATER_EQUAL");
}

void test_z_fighting_and_sorting() {
    std::vector<visual_inspector::InspectHit> hits;
    // Create 10 3D hits, with two closest hits within 0.02m of each other (Z-fighting pair).
    for (int i = 0; i < 10; ++i) {
        visual_inspector::InspectHit h{};
        h.source = (i % 2 == 0) ? "cooked_world" : "classic_flush";
        h.kind = "KIND_WORLD";
        h.draw_submission_index = static_cast<uint32_t>(100 + i);
        h.tex_name_or_id = "track_tex_" + std::to_string(i);
        h.pipeline_key = 0xC1u;
        h.bias_tier = 0;
        h.blend_mode = "OPAQUE";
        h.cull_mode = "NONE";
        if (i == 0) {
            h.depth_ndc = 0.85000f;
            h.linear_depth_m = 12.00f;
        } else if (i == 1) {
            h.depth_ndc = 0.84998f;
            h.linear_depth_m = 12.02f;  // 0.02m delta <= 0.05m -> Z-fighting!
        } else {
            h.depth_ndc = 0.70f - 0.05f * static_cast<float>(i);
            h.linear_depth_m = 20.0f + 5.0f * static_cast<float>(i);
        }
        hits.push_back(h);
    }

    auto rep = visual_inspector::analyze_hits(320, 240, 1280, 720, "Bemidji", hits);
    check(rep.hits_at_pixel.size() == 8u, "hits_at_pixel must be capped at top 8");
    check(rep.hits_at_pixel[0].draw_submission_index == 100u, "nearest Reversed-Z hit must sort first");
    check(rep.hits_at_pixel[1].draw_submission_index == 101u, "second nearest hit must sort second");
    check(rep.hits_at_pixel[0].depth_delta_from_closest == 0.0f, "closest hit delta must be 0");
    check(rep.hits_at_pixel[1].depth_delta_m > 0.019f && rep.hits_at_pixel[1].depth_delta_m < 0.021f,
          "depth_delta_m must reflect ~0.02m");
    check(rep.z_fighting_suspects.detected, "pair within 0.05m must trigger z_fighting_suspects.detected=true");
    check(!rep.z_fighting_suspects.pairs.empty(), "z_fighting_suspects.pairs must be populated");

    const std::string json = visual_inspector::build_context_json(rep);
    check(json.find("\"detected\": true") != std::string::npos, "JSON must flag z-fighting detected=true");

    // Well-separated pair (> 0.05m) must NOT flag Z-fighting.
    std::vector<visual_inspector::InspectHit> clean_hits;
    visual_inspector::InspectHit a{};
    a.source = "cooked_world"; a.kind = "KIND_WORLD"; a.depth_ndc = 0.9f; a.linear_depth_m = 10.0f;
    a.draw_submission_index = 1; a.tex_name_or_id = "road";
    visual_inspector::InspectHit b{};
    b.source = "cooked_world"; b.kind = "KIND_WORLD"; b.depth_ndc = 0.5f; b.linear_depth_m = 25.0f;
    b.draw_submission_index = 2; b.tex_name_or_id = "wall";
    clean_hits.push_back(a);
    clean_hits.push_back(b);
    auto clean_rep = visual_inspector::analyze_hits(100, 100, 1280, 720, "Anoka", clean_hits);
    check(!clean_rep.z_fighting_suspects.detected, "well-separated surfaces must not flag z-fighting");
}

void test_hud_ui_hit_recording() {
    visual_inspector::InspectHit ui{};
    ui.source = "hud_ui";
    ui.kind = "KIND_UI_WIDGET";
    ui.draw_submission_index = 7;
    ui.tex_name_or_id = "imgui_overlay";
    ui.blend_mode = "ALPHA_BLEND";
    ui.ui_widget_id = "HitRow#4";
    ui.ui_rect = {100.0f, 200.0f, 400.0f, 240.0f};
    ui.has_ui_rect = true;

    visual_inspector::InspectHit hud{};
    hud.source = "hud_ui";
    hud.kind = "KIND_HUD";
    hud.draw_submission_index = 12;
    hud.tex_name_or_id = "tex:0x1234";
    hud.blend_mode = "ALPHA_BLEND";
    hud.ui_widget_id = "retail_hud#12";
    hud.ui_rect = {10.0f, 10.0f, 150.0f, 80.0f};
    hud.has_ui_rect = true;

    auto rep = visual_inspector::analyze_hits(120, 210, 1280, 720, "HomeBase", {ui, hud});
    check(rep.hits_at_pixel.empty(), "HUD/UI hits must go to ui_hits_at_pixel, not 3D hits_at_pixel");
    check(rep.ui_hits_at_pixel.size() == 2u, "both HUD and UI hits must be preserved");
    const std::string json = visual_inspector::build_context_json(rep);
    check(json.find("\"ui_widget_id\": \"HitRow#4\"") != std::string::npos, "JSON must include ui_widget_id");
    check(json.find("\"ui_rect\": [100.0, 200.0, 400.0, 240.0]") != std::string::npos, "JSON must include ui_rect");
    check(json.find("\"ui_widget_id\": \"retail_hud#12\"") != std::string::npos, "JSON must include retail HUD id");
}

void test_crosshair_stamping() {
    constexpr int W = 160;
    constexpr int H = 120;
    constexpr uint32_t kBg = 0xFF332211u;
    std::vector<uint32_t> img(static_cast<size_t>(W) * static_cast<size_t>(H), kBg);

    const int cx = 80;
    const int cy = 60;
    visual_inspector::stamp_crosshair_and_banner(img, W, H, cx, cy, "Anoka", 3);

    auto px_at = [&](int x, int y) {
        return img[static_cast<size_t>(y) * static_cast<size_t>(W) + static_cast<size_t>(x)];
    };

    constexpr uint32_t kRed = 0xFF2020FFu;
    // Open center gap (4px center: cx, cx+1, cx-1, cy, cy+1, cy-1 must stay background)
    check(px_at(cx, cy) == kBg, "center pixel (cx,cy) must remain open gap");
    check(px_at(cx + 1, cy + 1) == kBg, "center pixel (cx+1,cy+1) must remain open gap");
    // Horizontal arms (2px stroke at cy and cy+1, dx in [-12..-2] and [2..12])
    check(px_at(cx - 5, cy) == kRed, "left crosshair arm row 0 must be red");
    check(px_at(cx - 5, cy + 1) == kRed, "left crosshair arm row 1 (2px stroke) must be red");
    check(px_at(cx + 12, cy) == kRed, "right crosshair tip (+12) must be red");
    check(px_at(cx + 13, cy) == kBg, "outside crosshair (+13) must stay background");
    // Vertical arms (2px stroke at cx and cx+1, dy in [-12..-2] and [2..12])
    check(px_at(cx, cy - 6) == kRed, "top crosshair arm col 0 must be red");
    check(px_at(cx + 1, cy - 6) == kRed, "top crosshair arm col 1 (2px stroke) must be red");
    check(px_at(cx, cy + 12) == kRed, "bottom crosshair tip (+12) must be red");
    check(px_at(cx, cy + 13) == kBg, "outside crosshair (+13) must stay background");
    // Corner banner region (8,8) must be modified from background
    check(px_at(10, 10) != kBg, "corner banner must stamp pixels in top-left");
}

void test_projected_triangle_and_lifecycle() {
    // Simple clip-space triangle covering (0, 0) at Reversed-Z = 0.75, w = 10.0.
    const float v0[4] = {-5.0f, -5.0f, 7.5f, 10.0f};
    const float v1[4] = { 5.0f, -5.0f, 7.5f, 10.0f};
    const float v2[4] = { 0.0f,  5.0f, 7.5f, 10.0f};
    float hz = 0.0f, hw = 0.0f;
    check(visual_inspector::test_projected_triangle(v0, v1, v2, 0.0f, 0.0f, hz, hw), "center must hit triangle");
    check(std::fabs(hz - 0.75f) < 1e-4f, "interpolated Reversed-Z must be 0.75");
    check(std::fabs(hw - 10.0f) < 1e-3f, "interpolated clip-W must be 10.0");
    check(!visual_inspector::test_projected_triangle(v0, v1, v2, 0.9f, 0.9f, hz, hw), "outside point must miss");

    // State machine + hooks + end-to-end finalize_capture
    static int s_pauses = 0, s_unpauses = 0, s_unlocks = 0, s_locks = 0;
    visual_inspector::HostHooks hooks{};
    hooks.pause_physics = [] { ++s_pauses; };
    hooks.unpause_physics = [] { ++s_unpauses; };
    hooks.set_cursor_unlocked = [](bool u) { if (u) ++s_unlocks; else ++s_locks; };
    hooks.read_display = [](std::vector<uint32_t> &rgba, int &w, int &h) {
        w = 64; h = 48;
        rgba.assign(static_cast<size_t>(w) * static_cast<size_t>(h), 0xFF102030u);
        return true;
    };
    hooks.active_map_name = []() -> std::string { return "Mankato"; };
    hooks.time_us = []() -> uint64_t { return 1000000ull; };
    visual_inspector::set_host_hooks(hooks);

    check(!visual_inspector::is_active(), "initially inactive");
    check(!visual_inspector::is_capture_requested(), "capture initially false");
    visual_inspector::toggle();
    check(visual_inspector::is_active(), "toggle ON");
    check(s_pauses == 1 && s_unlocks == 1, "pause + cursor unlock called on ON");

    visual_inspector::request_capture(32, 24, 64, 48);
    check(visual_inspector::is_capture_requested(), "capture armed");
    visual_inspector::InspectHit h{};
    h.source = "classic_flush";
    h.kind = "KIND_QUEUE";
    h.depth_ndc = 0.8f;
    h.linear_depth_m = 8.0f;
    h.tex_name_or_id = "tex:0xabc";
    visual_inspector::record_hit(h);

    const std::filesystem::path tmp_dir = std::filesystem::temp_directory_path() / "eod_vis_inspect_test";
    std::error_code ec;
    std::filesystem::remove_all(tmp_dir, ec);
    check(visual_inspector::finalize_capture(tmp_dir.string()), "finalize_capture must succeed");
    check(!visual_inspector::is_capture_requested(), "capture flag must reset after finalize");
    check(std::filesystem::exists(tmp_dir / "shot.png"), "shot.png must be written");
    check(std::filesystem::exists(tmp_dir / "context.json"), "context.json must be written");
    check(!visual_inspector::toast_message(1500000ull).empty(), "toast active within 1.5s");
    check(visual_inspector::toast_message(3000000ull).empty(), "toast expired after 1.5s");

    std::filesystem::remove_all(tmp_dir, ec);
    visual_inspector::toggle();
    check(!visual_inspector::is_active(), "toggle OFF");
    check(s_unpauses == 1 && s_locks == 1, "unpause + cursor restore called on OFF");
}

void test_deferred_capture_wait_and_repick() {
    static int s_repick_calls = 0;
    static bool s_repick_ready = false;

    visual_inspector::HostHooks hooks{};
    hooks.read_display = [](std::vector<uint32_t> &rgba, int &w, int &h) {
        w = 32; h = 24;
        rgba.assign(static_cast<size_t>(w) * static_cast<size_t>(h), 0xFF223344u);
        return true;
    };
    hooks.active_map_name = []() -> std::string { return "HomeBase"; };
    hooks.time_us = []() -> uint64_t { return 2000000ull; };
    visual_inspector::set_host_hooks(hooks);
    visual_inspector::set_active(true);

    const std::filesystem::path tmp_dir = std::filesystem::temp_directory_path() / "eod_vis_inspect_defer_test";
    std::error_code ec;
    std::filesystem::remove_all(tmp_dir, ec);

    // Case A: wait while !is_scene_picked(), then mark_scene_picked() completes capture.
    visual_inspector::set_repick_callback(nullptr);
    visual_inspector::request_capture(16, 12, 32, 24);
    check(visual_inspector::is_capture_requested(), "defer-A armed");
    check(!visual_inspector::is_scene_picked(), "defer-A initially unpicked");
    check(!visual_inspector::finalize_capture(tmp_dir.string(), false), "defer-A vblank 1 must wait");
    check(visual_inspector::is_capture_requested(), "defer-A must remain requested after vblank 1");
    check(!visual_inspector::finalize_capture(tmp_dir.string(), false), "defer-A vblank 2 must wait");
    check(visual_inspector::is_capture_requested(), "defer-A must remain requested after vblank 2");
    check(!std::filesystem::exists(tmp_dir / "context.json"), "defer-A must not write context.json while waiting");
    visual_inspector::mark_scene_picked();
    check(visual_inspector::is_scene_picked(), "defer-A marked picked");
    check(visual_inspector::finalize_capture(tmp_dir.string(), false), "defer-A must finalize once picked");
    check(!visual_inspector::is_capture_requested(), "defer-A flag cleared after finalize");
    check(std::filesystem::exists(tmp_dir / "shot.png"), "defer-A wrote shot.png");
    check(std::filesystem::exists(tmp_dir / "context.json"), "defer-A wrote context.json");
    std::filesystem::remove_all(tmp_dir, ec);

    // Case B: repick_cb returns false while cache unavailable, then true and repicks scene.
    s_repick_calls = 0;
    s_repick_ready = false;
    visual_inspector::set_repick_callback([]() -> bool {
        ++s_repick_calls;
        if (!s_repick_ready) return false;
        visual_inspector::clear_scene_hits();
        visual_inspector::InspectHit wall{};
        wall.source = "cooked_world";
        wall.kind = "KIND_WORLD";
        wall.depth_ndc = 0.88f;
        wall.linear_depth_m = 6.5f;
        wall.draw_submission_index = 42;
        wall.tex_name_or_id = "sweeny_wall";
        visual_inspector::record_hit(wall);
        return true;
    });
    visual_inspector::request_capture(16, 12, 32, 24);
    visual_inspector::InspectHit overlay{};
    overlay.source = "hud_ui";
    overlay.kind = "KIND_UI_WIDGET";
    overlay.ui_widget_id = "BtnInspect#1";
    visual_inspector::record_ui_hit(overlay);
    // record_hit would mark_scene_picked(), so do NOT call it before testing wait.
    check(!visual_inspector::finalize_capture(tmp_dir.string(), false), "defer-B must wait while repick_cb returns false");
    check(s_repick_calls == 1 && visual_inspector::is_capture_requested(), "defer-B repick called and still requested");
    s_repick_ready = true;
    check(visual_inspector::finalize_capture(tmp_dir.string(), false), "defer-B must finalize when repick_cb returns true");
    check(s_repick_calls == 2 && !visual_inspector::is_capture_requested(), "defer-B repick succeeded and cleared flag");
    {
        std::ifstream ifs(tmp_dir / "context.json");
        std::string json((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        check(json.find("\"sweeny_wall\"") != std::string::npos, "defer-B context.json must include repicked sweeny_wall");
        check(json.find("\"BtnInspect#1\"") != std::string::npos, "defer-B context.json must preserve KIND_UI_WIDGET hit");
    }
    std::filesystem::remove_all(tmp_dir, ec);

    // Case C: max wait bound (4 vblanks) prevents hanging forever when no scene pick happens.
    visual_inspector::set_repick_callback(nullptr);
    visual_inspector::request_capture(16, 12, 32, 24);
    check(!visual_inspector::finalize_capture(tmp_dir.string(), false), "defer-C wait 1");
    check(!visual_inspector::finalize_capture(tmp_dir.string(), false), "defer-C wait 2");
    check(!visual_inspector::finalize_capture(tmp_dir.string(), false), "defer-C wait 3");
    check(visual_inspector::finalize_capture(tmp_dir.string(), false), "defer-C wait 4 must finalize");
    check(!visual_inspector::is_capture_requested(), "defer-C cleared after fallback finalize");
    std::filesystem::remove_all(tmp_dir, ec);

    // Case D: force_immediate=true (paused CMD_REDRAW) finalizes even when !is_scene_picked().
    visual_inspector::request_capture(16, 12, 32, 24);
    check(visual_inspector::finalize_capture(tmp_dir.string(), true), "defer-D force_immediate must finalize immediately");
    check(!visual_inspector::is_capture_requested(), "defer-D cleared");
    std::filesystem::remove_all(tmp_dir, ec);

    visual_inspector::set_repick_callback(nullptr);
    visual_inspector::set_active(false);
}

void test_clear_scene_hits_preserves_ui_widgets() {
    visual_inspector::HostHooks hooks{};
    hooks.read_display = [](std::vector<uint32_t> &rgba, int &w, int &h) {
        w = 16; h = 16;
        rgba.assign(static_cast<size_t>(w) * static_cast<size_t>(h), 0xFF000000u);
        return true;
    };
    hooks.active_map_name = []() -> std::string { return "HomeBase"; };
    visual_inspector::set_host_hooks(hooks);
    visual_inspector::set_active(true);
    visual_inspector::set_repick_callback(nullptr);

    visual_inspector::request_capture(8, 8, 16, 16);

    visual_inspector::InspectHit world_hit{};
    world_hit.source = "cooked_world"; world_hit.kind = "KIND_WORLD";
    world_hit.tex_name_or_id = "removed_world"; world_hit.depth_ndc = 0.8f; world_hit.linear_depth_m = 5.0f;
    visual_inspector::record_hit(world_hit);

    visual_inspector::InspectHit classic_hit{};
    classic_hit.source = "classic_flush"; classic_hit.kind = "KIND_QUEUE";
    classic_hit.tex_name_or_id = "removed_classic"; classic_hit.depth_ndc = 0.7f; classic_hit.linear_depth_m = 8.0f;
    visual_inspector::record_hit(classic_hit);

    visual_inspector::InspectHit retail_hud{};
    retail_hud.source = "hud_ui"; retail_hud.kind = "KIND_HUD";
    retail_hud.ui_widget_id = "retail_hud#3"; retail_hud.tex_name_or_id = "removed_hud";
    visual_inspector::record_hit(retail_hud);

    visual_inspector::InspectHit overlay_widget{};
    overlay_widget.source = "hud_ui"; overlay_widget.kind = "KIND_UI_WIDGET";
    overlay_widget.ui_widget_id = "kept_overlay#9";
    visual_inspector::record_ui_hit(overlay_widget);

    visual_inspector::clear_scene_hits();

    const std::filesystem::path tmp_dir = std::filesystem::temp_directory_path() / "eod_vis_inspect_clear_test";
    std::error_code ec;
    std::filesystem::remove_all(tmp_dir, ec);
    check(visual_inspector::finalize_capture(tmp_dir.string(), true), "clear test finalize");
    std::ifstream ifs(tmp_dir / "context.json");
    std::string json((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
    check(json.find("removed_world") == std::string::npos, "cooked_world hit must be cleared");
    check(json.find("removed_classic") == std::string::npos, "classic_flush hit must be cleared");
    check(json.find("retail_hud#3") == std::string::npos, "retail KIND_HUD hit must be cleared");
    check(json.find("kept_overlay#9") != std::string::npos, "KIND_UI_WIDGET overlay hit must be preserved");
    std::filesystem::remove_all(tmp_dir, ec);
    visual_inspector::set_active(false);
}

void test_ndc_y_and_reverse_z_5k() {
    // 5120x2839 Vulkan positive-height viewport: NDC y = -1 is top, +1 is bottom.
    int px = 0, py = 0, ww = 0, wh = 0;
    float nx = 0.0f, ny = 0.0f;

    visual_inspector::request_capture(2560, 0, 5120, 2839);
    visual_inspector::capture_query(px, py, ww, wh, nx, ny);
    check(ny < -0.99f && ny > -1.0f, "top pixel y=0 must map near NDC y=-1");

    visual_inspector::request_capture(2560, 2838, 5120, 2839);
    visual_inspector::capture_query(px, py, ww, wh, nx, ny);
    check(ny > 0.99f && ny < 1.0f, "bottom pixel y=2838 must map near NDC y=+1");

    // Homebase click (3208, 1292) in 5120x2839
    visual_inspector::request_capture(3208, 1292, 5120, 2839);
    visual_inspector::capture_query(px, py, ww, wh, nx, ny);
    const float exp_nx = (2.0f * (3208.0f + 0.5f) / 5120.0f) - 1.0f;
    const float exp_ny = (2.0f * (1292.0f + 0.5f) / 2839.0f) - 1.0f;
    check(std::fabs(nx - exp_nx) < 1e-6f && std::fabs(ny - exp_ny) < 1e-6f, "5K NDC mapping mismatch");

    // Top-half triangle (ndc_y in [-0.9, -0.1]) must hit top query and miss bottom query.
    const float top_v0[4] = {-0.5f, -0.9f, 0.90f, 1.0f};
    const float top_v1[4] = { 0.5f, -0.9f, 0.90f, 1.0f};
    const float top_v2[4] = { 0.0f, -0.1f, 0.90f, 1.0f};
    float hz = 0.0f, hw = 0.0f;
    check(visual_inspector::test_projected_triangle(top_v0, top_v1, top_v2, 0.0f, -0.5f, hz, hw), "top point must hit top tri");
    check(!visual_inspector::test_projected_triangle(top_v0, top_v1, top_v2, 0.0f, 0.5f, hz, hw), "bottom point must miss top tri");

    // Reversed-Z: larger NDC z (0.85) is closer than smaller NDC z (0.40).
    const float near_v0[4] = {-6.0f, -6.0f, 8.5f, 10.0f};
    const float near_v1[4] = { 6.0f, -6.0f, 8.5f, 10.0f};
    const float near_v2[4] = { 0.0f,  6.0f, 8.5f, 10.0f};
    const float far_v0[4]  = {-12.0f, -12.0f, 8.0f, 20.0f};
    const float far_v1[4]  = { 12.0f, -12.0f, 8.0f, 20.0f};
    const float far_v2[4]  = {  0.0f,  12.0f, 8.0f, 20.0f};
    float z_near = 0.0f, w_near = 0.0f, z_far = 0.0f, w_far = 0.0f;
    check(visual_inspector::test_projected_triangle(near_v0, near_v1, near_v2, nx, ny, z_near, w_near), "near wall hit at 5K click");
    check(visual_inspector::test_projected_triangle(far_v0, far_v1, far_v2, nx, ny, z_far, w_far), "far wall hit at 5K click");
    check(z_near > z_far, "Reversed-Z closer surface must have larger NDC z");
    check(w_near < w_far, "closer surface must have smaller linear clip-W");

    // Behind-camera triangle (w <= 0) must be rejected; out-of-range Z rejected iff check_depth=true.
    const float behind_v0[4] = {-1.0f, -1.0f, 0.5f, -1.0f};
    check(!visual_inspector::test_projected_triangle(behind_v0, near_v1, near_v2, 0.0f, 0.0f, hz, hw), "w<=0 must be rejected");
    const float badz_v0[4] = {-1.0f, -1.0f, 1.5f, 1.0f};
    const float badz_v1[4] = { 1.0f, -1.0f, 1.5f, 1.0f};
    const float badz_v2[4] = { 0.0f,  1.0f, 1.5f, 1.0f};
    check(!visual_inspector::test_projected_triangle(badz_v0, badz_v1, badz_v2, 0.0f, 0.0f, hz, hw, true), "z>1 rejected with check_depth=true");
    check(visual_inspector::test_projected_triangle(badz_v0, badz_v1, badz_v2, 0.0f, 0.0f, hz, hw, false), "z>1 allowed for HUD check_depth=false");

    visual_inspector::InspectHit h_near{}, h_far{};
    h_near.source = "cooked_world"; h_near.kind = "KIND_WORLD"; h_near.depth_ndc = z_near; h_near.linear_depth_m = w_near;
    h_near.draw_submission_index = 20; h_near.tex_name_or_id = "wall_near";
    h_far.source = "cooked_world"; h_far.kind = "KIND_WORLD"; h_far.depth_ndc = z_far; h_far.linear_depth_m = w_far;
    h_far.draw_submission_index = 10; h_far.tex_name_or_id = "wall_far";
    auto rep = visual_inspector::analyze_hits(3208, 1292, 5120, 2839, "HomeBase", {h_far, h_near});
    check(rep.hits_at_pixel.size() == 2u && rep.hits_at_pixel[0].tex_name_or_id == "wall_near",
          "Reversed-Z sorting must place higher depth_ndc first");

    // Additional Z-fighting boundary checks (<=0.05m and NDC fallback <=1e-4).
    visual_inspector::InspectHit zf_a{}, zf_b{};
    zf_a.source = "cooked_world"; zf_a.kind = "KIND_WORLD"; zf_a.depth_ndc = 0.80f; zf_a.linear_depth_m = 10.00f;
    zf_a.draw_submission_index = 1; zf_a.tex_name_or_id = "decal_a";
    zf_b.source = "cooked_world"; zf_b.kind = "KIND_WORLD"; zf_b.depth_ndc = 0.79999f; zf_b.linear_depth_m = 10.04f;
    zf_b.draw_submission_index = 2; zf_b.tex_name_or_id = "decal_b";
    auto zf_rep = visual_inspector::analyze_hits(100, 100, 1280, 720, "HomeBase", {zf_a, zf_b});
    check(zf_rep.z_fighting_suspects.detected, "0.04m separation (<=0.05m) must trigger z_fighting_suspects.detected");

    // Same tex + same draw index must not flag self-z-fighting.
    auto self_rep = visual_inspector::analyze_hits(100, 100, 1280, 720, "HomeBase", {zf_a, zf_a});
    check(!self_rep.z_fighting_suspects.detected, "identical tex+draw must not trigger z-fighting");

    // NDC-only fallback (no linear_depth_m) within 1e-4.
    visual_inspector::InspectHit ndc_a{}, ndc_b{};
    ndc_a.source = "classic_flush"; ndc_a.kind = "KIND_WORLD"; ndc_a.depth_ndc = 0.75000f; ndc_a.linear_depth_m = -1.0f;
    ndc_a.draw_submission_index = 1; ndc_a.tex_name_or_id = "t1";
    ndc_b.source = "classic_flush"; ndc_b.kind = "KIND_WORLD"; ndc_b.depth_ndc = 0.75005f; ndc_b.linear_depth_m = -1.0f;
    ndc_b.draw_submission_index = 2; ndc_b.tex_name_or_id = "t2";
    auto ndc_rep = visual_inspector::analyze_hits(100, 100, 1280, 720, "HomeBase", {ndc_a, ndc_b});
    check(ndc_rep.z_fighting_suspects.detected, "NDC delta <= 1e-4 without linear_depth_m must trigger z-fighting");
    visual_inspector::set_active(false);
}

}  // namespace

int main() {
    test_sky_zero_hit_json();
    test_z_fighting_and_sorting();
    test_hud_ui_hit_recording();
    test_crosshair_stamping();
    test_projected_triangle_and_lifecycle();
    test_deferred_capture_wait_and_repick();
    test_clear_scene_hits_preserves_ui_widgets();
    test_ndc_y_and_reverse_z_5k();
    std::printf("PASS: visual_inspector_test (8/8)\n");
    return 0;
}
