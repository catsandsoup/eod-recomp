// paint_studio_test.cpp - Unit tests for Paint Studio C++20 core engine, BVH raycast,
// brush + symmetry, procedural decals, 20-step undo/redo ring buffer, PNG/JSON persistence,
// and audit_json() diagnostics.
#include "paint_studio.h"
#include "native_garage_appearance.h"
#include "paint_network_raster.h"
#include "render/native_renderer.h"
#include "paint_projection.h"
#include "paint_sheet.h"
#include "paint_png.h"
#include "vinyl_library.h"
#include "paint_uv_domain.h"
#include "core/host_file.h"
#include "render/native_renderer.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <vector>
#include <map>

// Standalone native renderer livery stubs for unit testing without Vulkan/Plume.
namespace {
struct StubLiveryStats {
    uint32_t upload_calls = 0;
    uint64_t uploaded_texels = 0;
    uint32_t clear_calls = 0;
    uint32_t bind_calls = 0;
    uint32_t clear_all_calls = 0;
    uint64_t last_livery_id = 0;
    uint32_t last_w = 0;
    uint32_t last_h = 0;
    uint32_t last_model_handle = 0;
    bool pbr_enabled = false;
    float roughness = 0.f;
    float metallic = 0.f;
    float clearcoat = 0.f;
    uint8_t effect = 0;
    std::vector<uint8_t> material_map;
    std::map<uint64_t, std::vector<uint8_t>> images;  // live textures by livery id
} g_stub;

}  // namespace

namespace native {

// Copies only what the caller says has changed, as the renderer does.
void take_regions(std::vector<uint8_t> &kept, uint32_t width, uint32_t height, const uint8_t *rgba, std::span<const LiveryRegion> regions) {
    const LiveryRegion whole[]{{0, 0, width, height}};
    if (regions.empty() || kept.size() != size_t(width) * height * 4u) regions = whole;
    kept.resize(size_t(width) * height * 4u);
    for (const auto &r : regions) for (uint32_t y = r.y; y < r.y + r.height; ++y) {
        const size_t at = (size_t(y) * width + r.x) * 4u;
        std::copy_n(rgba + at, size_t(r.width) * 4u, kept.data() + at);
    }
}

void upload_livery_texture(uint64_t livery_id, uint32_t width, uint32_t height, const uint8_t *rgba, std::span<const LiveryRegion> regions) {
    take_regions(g_stub.images[livery_id], width, height, rgba, regions);
    for (const auto &r : regions) g_stub.uploaded_texels += uint64_t(r.width) * r.height;
    ++g_stub.upload_calls;
    g_stub.last_livery_id = livery_id;
    g_stub.last_w = width;
    g_stub.last_h = height;
}

void upload_livery_material_map(uint64_t, uint32_t w, uint32_t h, const uint8_t* data, std::span<const LiveryRegion> regions) {
    if (data) take_regions(g_stub.material_map, w, h, data, regions);
    else g_stub.material_map.clear();
}

void set_livery_material(uint64_t, bool enabled, float roughness, float metallic, float clearcoat, uint8_t effect) {
    g_stub.pbr_enabled = enabled;
    g_stub.roughness = roughness;
    g_stub.metallic = metallic;
    g_stub.clearcoat = clearcoat;
    g_stub.effect = effect;
}

void clear_livery_texture(uint64_t livery_id) {
    ++g_stub.clear_calls;
    g_stub.images.erase(livery_id);
    g_stub.last_livery_id = livery_id;
}

void bind_model_livery(uint32_t model_handle, uint64_t livery_id) {
    ++g_stub.bind_calls;
    g_stub.last_model_handle = model_handle;
    g_stub.last_livery_id = livery_id;
}

void clear_all_model_liveries() {
    ++g_stub.clear_all_calls;
}

uint64_t resolve_model_livery(uint32_t model_handle) {
    return (model_handle == g_stub.last_model_handle) ? g_stub.last_livery_id : 0;
}

}  // namespace native

namespace {

int g_failures = 0;

#define CHECK(cond)                                                                              \
    do {                                                                                         \
        if (!(cond)) {                                                                           \
            std::cerr << "FAIL [" << __FILE__ << ":" << __LINE__ << "]: " << #cond << "\n";      \
            ++g_failures;                                                                        \
        }                                                                                        \
    } while (0)

#define CHECK_NEAR(a, b, eps)                                                                    \
    do {                                                                                         \
        if (std::fabs((a) - (b)) > (eps)) {                                                      \
            std::cerr << "FAIL [" << __FILE__ << ":" << __LINE__ << "]: " << #a << " (" << (a)   \
                      << ") != " << #b << " (" << (b) << ") within " << (eps) << "\n";           \
            ++g_failures;                                                                        \
        }                                                                                        \
    } while (0)

struct TempDirGuard {
    std::filesystem::path dir;
    explicit TempDirGuard(std::filesystem::path p) : dir(std::move(p)) {
        std::error_code ec;
        std::filesystem::remove_all(dir, ec);
        std::filesystem::create_directories(dir, ec);
    }
    ~TempDirGuard() {
        std::error_code ec;
        std::filesystem::remove_all(dir, ec);
    }
};

// Build a synthetic car body box + front bumper quad at z = +1.0 facing +Z.
std::vector<paint_studio::MeshTriangle> make_synthetic_car_mesh() {
    std::vector<paint_studio::MeshTriangle> tris;
    auto add_quad = [&](const float p0[3], const float p1[3], const float p2[3], const float p3[3],
                        const float n[3], const float uv0[2], const float uv1[2],
                        const float uv2[2], const float uv3[2], const char *part) {
        paint_studio::MeshTriangle t0, t1;
        t0.part_name = part;
        t1.part_name = part;
        for (int a = 0; a < 3; ++a) {
            t0.v[0][a] = p0[a]; t0.v[1][a] = p1[a]; t0.v[2][a] = p2[a];
            t1.v[0][a] = p0[a]; t1.v[1][a] = p2[a]; t1.v[2][a] = p3[a];
            for (int k = 0; k < 3; ++k) { t0.n[k][a] = n[a]; t1.n[k][a] = n[a]; }
        }
        for (int a = 0; a < 2; ++a) {
            t0.uv[0][a] = uv0[a]; t0.uv[1][a] = uv1[a]; t0.uv[2][a] = uv2[a];
            t1.uv[0][a] = uv0[a]; t1.uv[1][a] = uv2[a]; t1.uv[2][a] = uv3[a];
        }
        tris.push_back(t0);
        tris.push_back(t1);
    };

    // Front bumper facing +Z: x in [-1, 1], y in [-0.5, 0.5], z = +1.0
    // UV: u in [0.1, 0.5], v in [0.2, 0.8] (so center hit at (0,0,1) => u=0.30, v=0.50;
    // mirror symmetry lands at u=0.70, v=0.50!)
    {
        const float p0[3] = {-1.0f, -0.5f,  1.0f};
        const float p1[3] = { 1.0f, -0.5f,  1.0f};
        const float p2[3] = { 1.0f,  0.5f,  1.0f};
        const float p3[3] = {-1.0f,  0.5f,  1.0f};
        const float n[3]  = { 0.0f,  0.0f,  1.0f};
        const float uv0[2] = {0.1f, 0.8f};
        const float uv1[2] = {0.5f, 0.8f};
        const float uv2[2] = {0.5f, 0.2f};
        const float uv3[2] = {0.1f, 0.2f};
        add_quad(p0, p1, p2, p3, n, uv0, uv1, uv2, uv3, "front_bumper");
    }
    // Rear bumper facing -Z: z = -1.0
    {
        const float p0[3] = { 1.0f, -0.5f, -1.0f};
        const float p1[3] = {-1.0f, -0.5f, -1.0f};
        const float p2[3] = {-1.0f,  0.5f, -1.0f};
        const float p3[3] = { 1.0f,  0.5f, -1.0f};
        const float n[3]  = { 0.0f,  0.0f, -1.0f};
        const float uv0[2] = {0.5f, 0.8f};
        const float uv1[2] = {0.9f, 0.8f};
        const float uv2[2] = {0.9f, 0.2f};
        const float uv3[2] = {0.5f, 0.2f};
        add_quad(p0, p1, p2, p3, n, uv0, uv1, uv2, uv3, "rear_bumper");
    }
    // Top roof facing +Y: y = +0.5
    {
        const float p0[3] = {-1.0f,  0.5f,  1.0f};
        const float p1[3] = { 1.0f,  0.5f,  1.0f};
        const float p2[3] = { 1.0f,  0.5f, -1.0f};
        const float p3[3] = {-1.0f,  0.5f, -1.0f};
        const float n[3]  = { 0.0f,  1.0f,  0.0f};
        const float uv0[2] = {0.2f, 0.1f};
        const float uv1[2] = {0.8f, 0.1f};
        const float uv2[2] = {0.8f, 0.4f};
        const float uv3[2] = {0.2f, 0.4f};
        add_quad(p0, p1, p2, p3, n, uv0, uv1, uv2, uv3, "roof_panel");
    }
    return tris;
}

void test_bvh_raycast_and_screen_stroke(const std::filesystem::path &tmp_root) {
    using namespace paint_studio;
    auto &studio = Studio::instance();
    studio.set_user_data_root(host_path_utf8(tmp_root));
    studio.set_game_data_root(host_path_utf8(tmp_root));

    CHECK(studio.open(101, 0, "test_muscle", 42));
    CHECK(studio.is_open());
    CHECK(studio.width() == Studio::kDefaultWidth);
    CHECK(studio.height() == Studio::kDefaultHeight);
    CHECK(g_stub.upload_calls > 0);
    CHECK(g_stub.bind_calls > 0);
    CHECK(g_stub.last_model_handle == 42);

    // Use compact resolution for fast pixel verification.
    studio.set_resolution(256, 128);
    CHECK(studio.width() == 256);
    CHECK(studio.height() == 128);

    studio.load_mesh_triangles(make_synthetic_car_mesh());
    CHECK(studio.mesh_triangle_count() == 6);

    // Position camera directly in front of the front bumper (yaw=0, pitch=0).
    studio.set_camera_preset(CameraPreset::FrontBumper, true);
    studio.orbit_camera(0.0f, -0.10f);  // bring pitch to 0
    for (int i = 0; i < 60; ++i) studio.tick_camera(1.0f / 60.0f);

    const RayHit hit = studio.update_pointer(0.5f, 0.5f, 16.0f / 9.0f);
    CHECK(hit.hit);
    CHECK(hit.part_name == "front_bumper");
    CHECK_NEAR(hit.normal[0], 0.0f, 1e-3f);
    CHECK_NEAR(hit.normal[1], 0.0f, 1e-3f);
    CHECK_NEAR(hit.normal[2], 1.0f, 1e-3f);
    CHECK_NEAR(hit.uv[0], 0.30f, 0.02f);
    CHECK_NEAR(hit.uv[1], 0.50f, 0.02f);

    // The retail +Z front faces the viewer. Vehicle +X appears on screen left.
    const auto front = studio.get_camera_basis();
    CHECK_NEAR(front.right[0], -1.f, 1e-4f);
    CHECK_NEAR(front.up[1], 1.f, 1e-4f);
    const auto screen_left = studio.raycast_screen(.46f,.5f,16.f/9.f);
    const auto screen_right = studio.raycast_screen(.54f,.5f,16.f/9.f);
    CHECK(screen_left.hit && screen_right.hit && screen_left.pos[0] > screen_right.pos[0]);

    // A dock-reduced stage changes only presentation. Project the original
    // surface position through the new camera and ensure the pointer still
    // picks precisely the same texture coordinate.
    const auto saved_camera = studio.capture_camera();
    studio.set_stage_viewport(.1f, .72f);
    const auto stage_camera = studio.get_camera_basis();
    float local[3];
    for (int i = 0; i < 3; ++i) local[i] = hit.pos[i] - stage_camera.eye[i];
    auto component = [&](const float* axis) {
        return local[0] * axis[0] + local[1] * axis[1] + local[2] * axis[2];
    };
    const float half_height = component(stage_camera.forward) *
        std::tan(stage_camera.fov_deg * .5f * 3.14159265358979323846f / 180.f);
    const float px = .5f + component(stage_camera.right) / (2.f * half_height * (16.f / 9.f));
    const float py = .5f - component(stage_camera.up) / (2.f * half_height);
    CHECK(py < .5f);
    const auto stage_hit = studio.raycast_screen(px, py, 16.f / 9.f);
    CHECK(stage_hit.hit);
    CHECK_NEAR(stage_hit.uv[0], hit.uv[0], .001f);
    CHECK_NEAR(stage_hit.uv[1], hit.uv[1], .001f);
    CHECK(studio.capture_camera().current == saved_camera.current);
    CHECK(studio.capture_camera().target == saved_camera.target);
    studio.set_stage_viewport(0.f, 1.f);

    // Fill car dark blue, then paint bright green stroke at screen center with symmetry=true.
    const uint32_t base_col = make_rgba(16, 32, 64, 255);
    const uint32_t stroke_col = make_rgba(0, 240, 40, 255);
    studio.fill_whole_car(base_col, FinishKind::Solid);
    CHECK(studio.eyedropper_at_uv(hit.uv[0], hit.uv[1]) == base_col);

    const bool painted = studio.paint_screen_stroke(0.5f, 0.5f, 0.5f, 0.5f, 16.0f / 9.0f,
                                                    stroke_col, 6.0f, 1.0f, 1.0f, true);
    CHECK(painted);

    // Verify exact raycast hit pixel AND mirrored symmetry pixel (1 - u, v) got stroke_col.
    const uint32_t hit_px = studio.eyedropper_at_uv(hit.uv[0], hit.uv[1]);
    const uint32_t sym_px = studio.eyedropper_at_uv(1.0f - hit.uv[0], hit.uv[1]);
    CHECK(hit_px == stroke_col);
    CHECK(sym_px == stroke_col);

    // Unpainted region far away should remain base_col.
    CHECK(studio.eyedropper_at_uv(0.02f, 0.02f) == base_col);
}

void test_fill_decals_and_undo_ring() {
    using namespace paint_studio;
    auto &studio = Studio::instance();

    studio.fill_whole_car(make_rgba(200, 40, 40, 255), FinishKind::Metallic);
    const std::string hash_after_fill = studio.canvas_sha256();
    CHECK(hash_after_fill.size() == 64);

    // Add a procedural decal with symmetry (adds 2 layers in 1 undo step).
    const size_t layers_before = studio.layers().size();
    const uint32_t decal_id = studio.add_stripe_or_decal("chevron", 0.25f, 0.5f, 0.2f, 0.2f,
                                                         0.0f, make_rgba(255, 255, 0, 255), true);
    CHECK(decal_id != 0);
    CHECK(studio.layers().size() == layers_before + 2);
    CHECK(studio.canvas_sha256() != hash_after_fill);

    // Undo should revert both mirrored decal layers in one step.
    CHECK(studio.undo());
    CHECK(studio.layers().size() == layers_before);
    CHECK(studio.canvas_sha256() == hash_after_fill);

    // Redo restores them.
    CHECK(studio.redo());
    CHECK(studio.layers().size() == layers_before + 2);

    // Test 20-step undo/redo ring buffer overflow (perform 25 distinct edits).
    for (int i = 0; i < 25; ++i) {
        studio.fill_whole_car(make_rgba(static_cast<uint8_t>(i * 10), 50, 100, 255), FinishKind::Solid);
    }
    int undo_steps = 0;
    while (studio.undo()) {
        ++undo_steps;
    }
    CHECK(undo_steps == static_cast<int>(Studio::kMaxUndoSteps));

    int redo_steps = 0;
    while (studio.redo()) {
        ++redo_steps;
    }
    CHECK(redo_steps == static_cast<int>(Studio::kMaxUndoSteps));
}

void test_persistence_png_and_audit(const std::filesystem::path &tmp_root) {
    using namespace paint_studio;
    auto &studio = Studio::instance();

    studio.fill_whole_car(make_rgba(30, 144, 255, 255), FinishKind::Solid);
    studio.add_stripe_or_decal("stripe", 0.5f, 0.5f, 0.12f, 0.9f, 0.0f, make_rgba(255, 255, 255, 255), false);
    const std::string hash_saved = studio.canvas_sha256();
    const size_t saved_layer_count = studio.layers().size();

    // Audit JSON checks before & after painting.
    const std::string json_before = studio.audit_json();
    const char *required_keys[] = {
        "\"car_id\"", "\"car_stem\"", "\"garage_slot\"", "\"resolution\"", "\"active_tool\"",
        "\"color_rgba\"", "\"brush_size_px\"", "\"brush_hardness\"", "\"brush_opacity\"",
        "\"symmetry\"", "\"camera_preset\"", "\"camera_yaw\"", "\"camera_pitch\"",
        "\"camera_dist\"", "\"pointer_x\"", "\"pointer_y\"", "\"raycast_hit\"",
        "\"hit_uv\"", "\"hit_part\"", "\"layer_count\"", "\"layers\"",
        "\"canvas_sha256\"", "\"livery_id\""
    };
    for (const char *k : required_keys) {
        CHECK(json_before.find(k) != std::string::npos);
    }
    CHECK(json_before.find(hash_saved) != std::string::npos);

    // Save current livery to temp store.
    std::string design_id;
    CHECK(studio.save_current(&design_id));
    CHECK(!design_id.empty());

    const auto design_dir = tmp_root / "liveries" / "test_muscle" / design_id;
    CHECK(std::filesystem::exists(design_dir / "design.json"));
    CHECK(std::filesystem::exists(design_dir / "albedo.png"));
    CHECK(std::filesystem::exists(design_dir / "preview.png"));
    CHECK(std::filesystem::exists(tmp_root / "liveries" / "garage_bindings.json"));

    // Export PNG (plain + UV wireframe) and re-import.
    const std::string export_plain = host_path_utf8(tmp_root / "export_plain.png");
    const std::string export_wire  = host_path_utf8(tmp_root / "export_wire.png");
    CHECK(studio.export_png(export_plain, false));
    CHECK(studio.export_png(export_wire, true));
    CHECK(std::filesystem::file_size(host_path(export_plain)) > 100);
    CHECK(std::filesystem::file_size(host_path(export_wire)) > 100);

    // Paint over canvas so hash changes, verify audit_json updates canvas_sha256.
    studio.paint_uv_stroke(0.1f, 0.1f, 0.2f, 0.2f, make_rgba(255, 0, 255, 255), 8.0f, 1.0f, 1.0f, false);
    const std::string hash_painted = studio.canvas_sha256();
    CHECK(hash_painted != hash_saved);
    const std::string json_after = studio.audit_json();
    CHECK(json_after.find(hash_painted) != std::string::npos);

    // Reload saved design.json and confirm exact layer count & canvas hash match.
    CHECK(studio.load_design("test_muscle", design_id));
    CHECK(studio.layers().size() == saved_layer_count);
    CHECK(studio.canvas_sha256() == hash_saved);

    // Import exported PNG onto a blank fill and verify pixel match.
    studio.fill_whole_car(make_rgba(0, 0, 0, 255), FinishKind::Solid);
    CHECK(studio.import_png(export_plain));
    CHECK(studio.canvas_sha256() == hash_saved);

    // An external edit must not replace local painting without the user's explicit
    // conflict resolution. Both versions remain independently inspectable.
    studio.paint_uv_stroke(.1f,.1f,.2f,.2f,0xFF00FFFFu,8.f,1.f,1.f,false);
    const auto imported_layer=studio.layers().back().id;
    const auto external_path=host_path_utf8(tmp_root / "external-conflict.png");
    CHECK(studio.start_external_edit(imported_layer,external_path));
    CHECK(studio.erase_layer_uv_stroke(imported_layer,.1f,.1f,.2f,.2f,8.f,1.f,1.f,false));
    CHECK(studio.export_png(external_path));
    CHECK(studio.external_edit_conflicts());
    studio.external_edit_changed();
    CHECK(studio.external_edit_changed());
    uint32_t preview_w=0,preview_h=0;std::vector<uint8_t> preview;
    CHECK(studio.external_current_preview(preview_w,preview_h,preview));
    CHECK(preview.size()==static_cast<size_t>(preview_w)*preview_h*4);
    CHECK(!studio.accept_external_edit());
    CHECK(studio.accept_external_edit(true));
    CHECK(!studio.external_edit_conflicts());
    studio.stop_external_edit();

    // Test bind_saved_livery_for_car reads garage_bindings.json + albedo.png and calls native bind.
    const uint32_t uploads_before = g_stub.upload_calls;
    const uint32_t binds_before = g_stub.bind_calls;
    CHECK(studio.bind_saved_livery_for_car(101, 0, "test_muscle", 99));
    CHECK(g_stub.upload_calls == uploads_before + 1);
    CHECK(g_stub.bind_calls == binds_before + 1);
    CHECK(g_stub.last_model_handle == 99);

    // Asynchronous save first stages a new independent revision, then commits
    // the selected vehicle binding on the owning thread. Cancellation wins
    // even when the worker finished before the next UI tick.
    const auto wait_save=[&](){
        for(int i=0;i<10000;++i){const auto result=studio.poll_save_apply();if(result!=Studio::SaveState::Writing)return result;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));}
        return Studio::SaveState::Failed;
    };
    const auto prior_id=studio.design_id();
    studio.fill_whole_car(0x6473BDFFu);
    CHECK(studio.begin_save_apply("Async test"));
    CHECK(!studio.begin_save_apply("Second task"));
    CHECK(studio.cancel_save_apply());
    CHECK(wait_save()==Studio::SaveState::Cancelled);
    CHECK(studio.design_id()==prior_id&&studio.is_dirty());
    CHECK(studio.begin_save_apply("Async test"));
    CHECK(wait_save()==Studio::SaveState::Saved);
    CHECK(studio.design_id()!=prior_id&&!studio.is_dirty()&&studio.title()=="Async test");
    CHECK(std::filesystem::exists(tmp_root/"liveries"/"test_muscle"/studio.design_id()/"albedo.png"));

    studio.close(false);
    CHECK(!studio.is_open());
}

void test_native_document_workflows(const std::filesystem::path &tmp_root) {
    auto &studio = paint_studio::Studio::instance();
    CHECK(studio.open(101, -2, "test_muscle", UINT32_MAX));
    studio.set_resolution(128, 64);
    studio.fill_whole_car(0x243344FFu);
    CHECK(paint_studio::material_properties(paint_studio::FinishKind::Metallic).effect == 1);
    CHECK(paint_studio::material_properties(paint_studio::FinishKind::Pearl).effect == 2);
    CHECK(paint_studio::material_properties(paint_studio::FinishKind::Iridescent).effect == 3);
    CHECK(paint_studio::finish_kind_from_name(paint_studio::finish_kind_name(paint_studio::FinishKind::Iridescent)) == paint_studio::FinishKind::Iridescent);
    CHECK(!studio.set_base_material({.35f, .75f, .6f, 4}));
    CHECK(studio.set_base_material({.35f, .75f, .6f, 2}));
    CHECK(g_stub.effect == 2);
    CHECK(g_stub.pbr_enabled);
    CHECK_NEAR(g_stub.roughness, .35f, .001f);
    CHECK_NEAR(g_stub.metallic, .75f, .001f);
    CHECK_NEAR(g_stub.clearcoat, .6f, .001f);
    // An ordinary imported artwork layer must retain the authored base material
    // in the native renderer and the saved package metadata.
    const auto artwork_path = host_path_utf8(tmp_root / "material-artwork.png");
    CHECK(studio.export_png(artwork_path));
    CHECK(studio.import_png(artwork_path));
    CHECK(g_stub.pbr_enabled);
    CHECK(g_stub.effect == 2);
    CHECK(studio.save_as("Baseline", true));
    const std::string applied = studio.design_id();
    const std::string baseline = studio.canvas_sha256();
    CHECK(studio.has_applied_preview());
    const auto applied_pixels = studio.applied_preview_rgba();
    studio.paint_uv_stroke(.5f, .5f, .6f, .6f, 0x662244FFu, 8.f, 1.f, 1.f, false);
    CHECK(studio.applied_preview_rgba() == applied_pixels);
    const auto changed_color = studio.canvas_sha256();
    CHECK(changed_color != baseline);
    studio.set_preview_lighting(paint_studio::PreviewLighting::Night);
    studio.set_applied_comparison(true);
    CHECK(studio.applied_comparison());
    CHECK(studio.canvas_sha256() == changed_color);
    studio.set_applied_comparison(false);
    CHECK(studio.reload_applied_design());
    CHECK(studio.design_id() == applied);
    CHECK(studio.canvas_sha256() == baseline);
    CHECK(!studio.is_dirty());

    // Tentative transforms and placements cancel as a unit without losing redo history.
    CHECK(studio.begin_edit());
    const auto text = studio.add_text_layer("#65", .25f, .5f, .25f, .25f, 0.f, 0xFFFFFFFFu, true);
    CHECK(text != 0);
    CHECK(studio.set_layer_transform(text, .3f, .4f, .2f, .3f, 20.f, false));
    CHECK(studio.canvas_sha256() != baseline);
    CHECK(studio.cancel_edit());
    CHECK(studio.canvas_sha256() == baseline);
    CHECK(!studio.is_dirty());

    CHECK(studio.begin_edit());
    const auto race_number = studio.add_text_layer("#65", .25f, .5f, .3f, .3f, 0.f, 0xFFFFFFFFu, true);
    CHECK(studio.set_layer_text(race_number, "77"));
    CHECK(studio.set_layer_transform(race_number, .3f, .4f, .3f, .3f, 15.f, false));
    CHECK(studio.commit_edit());
    const auto linked = studio.layers().back().id;
    CHECK(studio.layers().back().text == "77");
    CHECK_NEAR(studio.layers().back().uv_x, .7f, .001f);
    CHECK(!studio.layers().back().flip_x);
    const auto text_hash = studio.canvas_sha256();
    CHECK(studio.undo());
    CHECK(studio.canvas_sha256() == baseline);
    CHECK(studio.redo());
    CHECK(studio.canvas_sha256() == text_hash);
    paint_studio::TextStyle style;
    style.face = paint_studio::TextFace::Condensed;
    style.align = paint_studio::TextAlign::Left;
    style.width = .7f;
    style.tracking = 2.f;
    style.outline = .04f;
    style.outline_rgba = 0xFFFFFFFFu;
    style.background_rgba = 0x101010FFu;
    CHECK(studio.set_layer_text_style(race_number, style, 0xD62528FFu));
    CHECK(studio.layers().back().text_style == style);
    CHECK(studio.layers().back().color_rgba == 0xD62528FFu);
    const auto styled_text_hash = studio.canvas_sha256();
    CHECK(styled_text_hash != text_hash);
    CHECK(studio.undo());
    CHECK(studio.canvas_sha256() == text_hash);
    CHECK(studio.redo());
    CHECK(studio.canvas_sha256() == styled_text_hash);
    auto invalid_style = style;
    invalid_style.width = -1.f;
    CHECK(!studio.set_layer_text_style(race_number,invalid_style,0xFFFFFFFFu));
    CHECK(studio.canvas_sha256() == styled_text_hash);
    CHECK(studio.group_layers({race_number, linked}, "Numbers"));
    CHECK(studio.set_layer_locked(race_number, true));
    CHECK(!studio.delete_layer(race_number));
    CHECK(studio.set_layer_locked(race_number, false));
    CHECK(studio.set_layer_material(race_number,paint_studio::FinishKind::Matte));
    CHECK(g_stub.material_map.size()==128u*64u*4u);
    const auto material_map=g_stub.material_map;
    auto minmax=std::minmax_element(material_map.begin(),material_map.end());
    CHECK(*minmax.first!=*minmax.second);
    CHECK(studio.undo());CHECK(g_stub.material_map.empty());
    CHECK(studio.redo());CHECK(g_stub.material_map==material_map);

    studio.paint_uv_stroke(.5f, .25f, .5f, .25f, 0xFF2200FFu, 8.f, 1.f, 1.f, false);
    const auto painted = studio.canvas_sha256();
    CHECK(studio.erase_uv_stroke(.5f, .25f, .5f, .25f, 8.f, 1.f, 1.f, false));
    CHECK(studio.canvas_sha256() != painted);
    CHECK(studio.undo());
    CHECK(studio.canvas_sha256() == painted);
    CHECK(studio.save_draft());
    CHECK(studio.has_draft());
    CHECK(studio.design_id() == applied);
    studio.close(false);

    CHECK(studio.open(101, -2, "test_muscle", UINT32_MAX));
    CHECK(studio.design_id() == applied);
    CHECK(studio.canvas_sha256() == baseline);
    CHECK_NEAR(studio.base_material().roughness, .35f, .001f);
    CHECK_NEAR(studio.base_material().metallic, .75f, .001f);
    CHECK(studio.base_material().effect == 2);
    CHECK(g_stub.effect == 2);
    CHECK(g_stub.pbr_enabled);
    CHECK(studio.recover_draft());
    CHECK(studio.canvas_sha256() == painted);
    CHECK(std::any_of(studio.layers().begin(),studio.layers().end(),[&](const auto &layer) {
        return layer.id==race_number&&layer.text_style.face==paint_studio::TextFace::Condensed&&layer.text_style==style;
    }));
    CHECK(studio.is_dirty());
    CHECK(studio.save_as("Derby 77", true));
    const auto revision = studio.design_id();
    CHECK(revision != applied);
    CHECK(!studio.has_draft());
    CHECK(studio.title() == "Derby 77");
    CHECK(studio.load_design("test_muscle", revision));
    CHECK(studio.canvas_sha256() == painted);
    CHECK(!studio.load_design("test_muscle", "../outside"));
    CHECK(studio.canvas_sha256() == painted);
    auto mesh = studio.mesh_triangles();
    CHECK(!mesh.empty());
    const auto fingerprint = studio.layout_fingerprint();
    CHECK(fingerprint.size() == 64);
    if (!mesh.empty()) {
        // UV overlap across model parts must not pretend to support independent recoloring.
        auto overlap = mesh.front();
        overlap.part_name = "independent duplicate";
        const std::string target = mesh.front().part_name;
        mesh.push_back(overlap);
        studio.load_mesh_triangles(mesh);
        CHECK(studio.layout_fingerprint() != fingerprint);
        CHECK(!studio.fill_part(target, 0xFFFFFFFFu));
        CHECK(studio.canvas_sha256() == painted);
        mesh.pop_back();
        studio.load_mesh_triangles(mesh);
        CHECK(studio.layout_fingerprint() == fingerprint);
    }
    CHECK(studio.export_uv_template(host_path_utf8(tmp_root / "template")));
    CHECK(std::filesystem::exists(tmp_root / "template" / "paint.png"));
    CHECK(std::filesystem::exists(tmp_root / "template" / "uv-guide.png"));
    CHECK(std::filesystem::exists(tmp_root / "template" / "panel-mask.png"));
    CHECK(std::filesystem::exists(tmp_root / "template" / "roughness.png"));
    CHECK(std::filesystem::exists(tmp_root / "template" / "metallic.png"));
    CHECK(std::filesystem::exists(tmp_root / "template" / "clearcoat.png"));
    studio.close(false);
}

void test_reusable_group_store(const std::filesystem::path &tmp_root) {
    using namespace paint_studio;
    auto &studio=Studio::instance();
    CHECK(studio.open(101,-3,"test_muscle",UINT32_MAX));
    studio.set_resolution(128,64);
    studio.fill_whole_car(0x243344FFu);
    const auto baseline=studio.canvas_sha256();
    const auto png=host_path_utf8(tmp_root/"group-artwork.png");
    CHECK(studio.export_png(png));
    TextStyle stencil;stencil.face=TextFace::Stencil;stencil.tracking=.5f;stencil.outline=.02f;
    const auto text=studio.add_text_layer("#65",.2f,.25f,.2f,.2f,15.f,0xffffffffu,true,stencil);
    const auto mirror=studio.layers().back().id;
    const auto decal=studio.add_stripe_or_decal(png,.5f,.65f,.4f,.35f,32.f,0xffffffffu,false);
    CHECK(text&&mirror&&decal);
    CHECK(studio.group_layers({text,mirror,decal},"Numbers"));
    const auto expected=studio.canvas_sha256();
    CHECK(studio.save_reusable_group({text},"Race art"));
    CHECK(studio.canvas_sha256()==expected);
    const auto groups=studio.reusable_groups();
    CHECK(groups.size()==1);
    if(groups.empty()){studio.close(false);return;}
    CHECK(groups.front().layer_count==3);
    CHECK(std::filesystem::exists(tmp_root/"livery_groups"/groups.front().id/ ("layer_"+std::to_string(decal)+".png")));
    CHECK(!studio.save_reusable_group({studio.layers().front().id},"Base"));
    CHECK(!studio.insert_reusable_group("../outside"));
    std::filesystem::remove(host_path(png)); // reusable content must not require the source file.
    const auto existing=studio.layers();
    for(auto it=existing.rbegin();it!=existing.rend();++it){
        if(it->kind=="fill")continue;
        if(std::any_of(studio.layers().begin(),studio.layers().end(),[&](const Layer &layer){return layer.id==it->id;}))CHECK(studio.delete_layer(it->id));
    }
    CHECK(studio.canvas_sha256()==baseline);
    CHECK(studio.insert_reusable_group(groups.front().id));
    CHECK(studio.canvas_sha256()==expected);
    CHECK(studio.layers().size()==4);
    if(studio.layers().size()==4){
        const auto &first=studio.layers()[1],&second=studio.layers()[2],&third=studio.layers()[3];
        CHECK(first.group_id&&first.group_id==second.group_id&&second.group_id==third.group_id);
        CHECK(first.mirror_id==second.id&&second.mirror_id==first.id);
        CHECK(first.text_style==stencil&&second.text_style==stencil);
        CHECK(first.id!=text&&second.id!=mirror&&third.id!=decal);
        CHECK(third.asset_key=="embedded_png");
    }
    CHECK(studio.undo());CHECK(studio.canvas_sha256()==baseline);
    CHECK(studio.redo());CHECK(studio.canvas_sha256()==expected);
    const auto count=studio.layers().size();
    CHECK(!studio.apply_racing_preset("m3_gtr",true));
    CHECK(studio.apply_racing_preset("side_stripes",true));
    CHECK(studio.layers().size()>count);
    CHECK(studio.layers()[1].kind=="text");
    CHECK(studio.undo());CHECK(studio.canvas_sha256()==expected);
    const auto current=studio.design_id();const auto title=studio.title();const auto dirty=studio.is_dirty();
    CHECK(studio.save_variant([&]{return studio.apply_racing_preset("m3_gtr");},"Blue variant"));
    CHECK(studio.design_id()==current&&studio.title()==title&&studio.is_dirty()==dirty);
    CHECK(studio.canvas_sha256()==expected);
    CHECK(studio.apply_racing_preset("racing_stripes"));
    CHECK(studio.layers().size()==5);
    CHECK(studio.layers()[1].group_id!=0&&studio.layers()[1].group_id==studio.layers().back().group_id);
    CHECK(studio.undo());CHECK(studio.canvas_sha256()==expected);
    studio.close(false);
}


void test_surface_projector(const std::filesystem::path &tmp_root) {
    using namespace paint_studio;
    const auto batch = [](const char* texture) {
        std::array<char,24> data{};
        std::memcpy(data.data(),"4SPS",4);
        std::memcpy(data.data()+8,texture,std::strlen(texture));
        return data;
    };
    for(const auto* name:{"Courier.tex","DIGIT.TEX","Fillmore.tex"}){
        const auto body=batch(name);
        CHECK(is_car_livery_batch(body.data(),body.size()));
        CHECK(!is_car_livery_batch(body.data(),body.size()-1));
    }
    // One atlas, separate render batches. A trim UV can overlap a
    // paintable panel without transferring its original chrome to the hood.
    std::array<char,28> panel{};
    const auto alias=batch("Courier.tex");
    std::copy(alias.begin(),alias.end(),panel.begin());
    panel[26]=1;
    for(int group:{1,2,3,4,5,6,9,10,11,17}) {
        panel[24]=char(group);
        CHECK(is_car_livery_batch(panel.data(),panel.size()));
    }
    for(int group:{12,13,20,21}) {
        panel[24]=char(group);
        CHECK(!is_car_livery_batch(panel.data(),panel.size()));
    }
    for(const auto* name:{"C_Detail.tex","Chassis.tex","Engine.tex","all_intr.tex","Bus2.tex"}){
        const auto detail=batch(name);
        CHECK(!is_car_livery_batch(detail.data(),detail.size()));
    }
    auto mesh=make_synthetic_car_mesh();
    projection::Frame frame;
    CHECK(projection::frame(mesh,0,.3f,.6f,frame));
    const auto cover=[](const std::vector<MeshTriangle>& triangles,const projection::Frame& at) {
        const auto found=projection::coverage(triangles,at,128,128,1.f,1.f,.25f,60.f,0.f,0.f,false);
        std::vector<uint32_t> flat;
        for(int y=0;y<128;++y)for(int x=0;x<128;++x)flat.push_back(found.at(x,y));
        return flat;
    };
    const auto front=cover(mesh,frame);
    const auto covered=[](uint32_t x){return x!=0&&x!=projection::blocked;};
    CHECK(std::count_if(front.begin(),front.end(),covered)>20);
    CHECK(!covered(front[64*128+int(.7f*127)]));
    auto shared=mesh;for(int i=0;i<2;++i){auto t=mesh[i];t.part_name="same_uv_other_panel";shared.push_back(t);}
    const auto blocked=cover(shared,frame);
    CHECK(std::count(blocked.begin(),blocked.end(),projection::blocked)>20);
    // The same UV coordinates on a separate detail texture cannot conflict
    // with body paint, even when the detail geometry remains in the BVH.
    auto detail=shared;
    for(size_t i=mesh.size();i<detail.size();++i){
        detail[i].paintable=false;
        for(auto& point:detail[i].v)point[2]-=.5f;
    }
    const auto detail_coverage=cover(detail,frame);
    CHECK(detail_coverage==front);
    projection::Frame invalid_detail;
    CHECK(!projection::frame(detail,static_cast<uint32_t>(mesh.size()),.3f,.6f,invalid_detail));
    auto tilted=mesh[0];for(auto& n:tilted.n){n[0]=1;n[1]=0;n[2]=0;}
    CHECK(!projection::sample(frame,tilted,{.5f,.25f,.25f},4,4,4,30,0,0,false).valid);
    auto deep=mesh[0];for(auto& p:deep.v)p[2]+=3;
    CHECK(!projection::sample(frame,deep,{.5f,.25f,.25f},4,4,.25f,60,0,0,false).valid);
    // Different UV islands can occlude the same projected surface. An exact
    // depth query must reject the hidden paint instead of relying on UV overlap.
    auto covered_mesh=mesh;
    for(int i=0;i<2;++i){auto t=mesh[i];t.part_name="occluding_detail";t.paintable=false;for(auto& p:t.v)p[2]+=.4f;for(auto& uv:t.uv)uv[0]+=.4f;covered_mesh.push_back(t);}
    const auto hidden=cover(covered_mesh,frame);
    CHECK(std::count_if(hidden.begin(),hidden.end(),covered)==0);

    auto &studio=Studio::instance();
    CHECK(studio.open(101,-4,"test_muscle",UINT32_MAX));
    studio.load_mesh_triangles(shared);
    const auto layout=studio.layout_fingerprint();
    for(size_t i=mesh.size();i<shared.size();++i)shared[i].paintable=false;
    studio.load_mesh_triangles(shared);
    CHECK(studio.layout_fingerprint()==layout);
    const auto paintable_parts=studio.paintable_parts();
    CHECK(std::find(paintable_parts.begin(),paintable_parts.end(),"same_uv_other_panel")==paintable_parts.end());
    CHECK(!studio.fill_part("same_uv_other_panel",0xffffffffu));
    studio.load_mesh_triangles(mesh);studio.set_resolution(128,128);studio.fill_whole_car(0x101010ffu);
    const auto before=studio.canvas_sha256();
    CHECK(studio.begin_edit());
    const uint32_t id=studio.add_stripe_or_decal("rect",.3f,.6f,.2f,.2f,0,0xff0000ffu,false);CHECK(id!=0);
    CHECK(studio.set_projector_transform(id,0,.3f,.6f,.2f,.2f,0,false,.35f,.25f,60.f));
    const auto paint=studio.canvas_sha256();CHECK(paint!=before);
    CHECK(studio.eyedropper_at_uv(.7f,.6f)==0x101010ffu);
    CHECK(studio.cancel_edit());CHECK(studio.canvas_sha256()==before);
    const uint32_t committed=studio.add_stripe_or_decal("rect",.3f,.6f,.2f,.2f,0,0xff0000ffu,false);CHECK(committed!=0);
    CHECK(studio.set_projector_transform(committed,0,.3f,.6f,.2f,.2f,0,false,.35f,.25f,60.f));
    CHECK(studio.save_as("Projected panel",true));const auto design=studio.design_id();
    CHECK(studio.load_design("test_muscle",design));CHECK(studio.canvas_sha256()==paint);
    CHECK_NEAR(studio.layers().back().skew,.35f,.001f);
    CHECK(studio.layers().back().projector_triangle!=UINT32_MAX);
    studio.close(false);

    // Opposite side geometry deliberately uses different UV packing and UV
    // axis orientation. Reflection must find the real mesh instead of 1-u.
    std::vector<MeshTriangle> sides(2);
    const float left[3][3]={{-1,-.5f,-1},{-1,.5f,-1},{-1,-.5f,1}};
    const float right[3][3]={{1,-.5f,-1},{1,.5f,-1},{1,-.5f,1}};
    const float uv_left[3][2]={{.05f,.1f},{.05f,.5f},{.35f,.1f}},uv_right[3][2]={{.75f,.65f},{.75f,.95f},{.95f,.65f}};
    std::memcpy(sides[0].v,left,sizeof left);std::memcpy(sides[1].v,right,sizeof right);
    std::memcpy(sides[0].uv,uv_left,sizeof uv_left);std::memcpy(sides[1].uv,uv_right,sizeof uv_right);
    sides[0].part_name="Left door";sides[1].part_name="Right door";
    for(int i=0;i<3;++i){sides[0].n[i][0]=-1;sides[1].n[i][0]=1;}
    projection::Frame lf;projection::Counterpart rf;
    CHECK(projection::frame(sides,0,.15f,.23f,lf));CHECK(projection::counterpart(sides,lf,0.f,.05f,rf));
    CHECK(rf.frame.triangle==1);CHECK(std::abs(rf.u-(1.f-.15f))>.01f);
    const auto exact=projection::mirror_transform(lf,rf.frame,15.f,.2f,false,false);
    const auto readable=projection::mirror_transform(lf,rf.frame,15.f,.2f,false,true);
    CHECK(exact.flip!=readable.flip);
    CHECK(studio.open(101,-5,"test_muscle",UINT32_MAX));studio.load_mesh_triangles(sides);studio.set_resolution(128,128);
    studio.fill_whole_car(0x111111ffu);
    CHECK(studio.begin_edit());auto lettering=studio.add_text_layer("65",.15f,.23f,.15f,.12f,15.f,0xffffffffu,true);
    CHECK(lettering);CHECK(studio.set_projector_transform(lettering,0,.15f,.23f,.15f,.12f,15.f,false,.2f,.25f,60.f));
    CHECK(studio.layers().back().projector_triangle==1);CHECK(studio.layers().back().mirror_readable);
    const auto camera_before=studio.capture_camera();const auto art_before_camera=studio.canvas_sha256();
    studio.set_camera_preset(CameraPreset::Right,true);studio.pan_camera(.2f,.1f);studio.tick_camera(.1f);
    studio.restore_camera(camera_before);CHECK(studio.capture_camera().current==camera_before.current);
    CHECK(studio.capture_camera().target==camera_before.target);CHECK(studio.canvas_sha256()==art_before_camera);CHECK(studio.edit_active());
    CHECK(studio.commit_edit());
    CHECK(studio.save_as("Projected readable mirror",true));const auto mirrored_design=studio.design_id();
    const auto mirror_hash=studio.canvas_sha256();CHECK(studio.load_design("test_muscle",mirrored_design));CHECK(studio.canvas_sha256()==mirror_hash);
    CHECK(studio.begin_edit());CHECK(studio.unlink_mirror(lettering));CHECK(studio.layers().back().mirror_id==0);CHECK(studio.cancel_edit());CHECK(studio.layers().back().mirror_id!=0);
    // Group reorder is a single tentative operation and restores exact order
    // on cancel, including a linked mirror pair with its artwork intact.
    const uint32_t mirror_id=studio.layers().back().id;
    CHECK(studio.group_layers({lettering,mirror_id},"Number pair"));
    const auto top=studio.add_stripe_or_decal("rect",.4f,.4f,.1f,.1f,0,0xff0000ffu,false);CHECK(top!=0);
    const auto order_hash=studio.canvas_sha256();CHECK(studio.begin_edit());CHECK(studio.move_group(lettering,1));
    CHECK(studio.layers().back().id==mirror_id);CHECK(studio.cancel_edit());CHECK(studio.layers().back().id==top);CHECK(studio.canvas_sha256()==order_hash);
    CHECK(studio.begin_edit());CHECK(studio.move_group(lettering,1));CHECK(studio.commit_edit());CHECK(studio.undo());CHECK(studio.layers().back().id==top);

    // Filling the selected brush layer preserves its alpha coverage and other
    // layers and is reversible without baking the artwork onto the body.
    studio.paint_uv_stroke(.15f,.23f,.15f,.23f,0xff0000ffu,5.f,1.f,1.f,false);
    const auto brush_layer=studio.layers().back().id;
    CHECK(studio.layers().back().kind=="paint");const auto before_fill=studio.canvas_sha256();
    CHECK(studio.begin_edit());CHECK(studio.fill_raster_layer(brush_layer,0x00ff00ffu,"Left door"));
    CHECK(studio.canvas_sha256()!=before_fill);CHECK(studio.cancel_edit());CHECK(studio.canvas_sha256()==before_fill);
    CHECK(studio.begin_edit());CHECK(studio.fill_raster_layer(brush_layer,0x00ff00ffu,"Left door"));CHECK(studio.commit_edit());CHECK(studio.undo());CHECK(studio.canvas_sha256()==before_fill);
    studio.close(false);
}

// Front and rear bumpers sharing one patch of texture, as on the Rocket.
void test_bumpers_and_rims(const std::filesystem::path &) {
    using namespace paint_studio;
    const auto batch = [](const char *texture, char group) {
        std::array<char, 28> data{};
        std::memcpy(data.data(), "4SPS", 4);
        std::memcpy(data.data() + 8, texture, std::strlen(texture));
        data[24] = group; data[26] = 1;
        return classify_paint_batch(data.data(), data.size());
    };
    CHECK(batch("Courier.tex", 12) == PaintPart::FrontBumper);
    CHECK(batch("Courier.tex", 13) == PaintPart::RearBumper);
    CHECK(batch("Courier.tex", 9) == PaintPart::Body);
    CHECK(batch("Courier.tex", 20) == PaintPart::None && batch("Courier.tex", 21) == PaintPart::None);
    CHECK(batch("ComTire.tex", 8) == PaintPart::Rim0 && batch("bustire.tex", 8) == PaintPart::Rim3);
    CHECK(batch("ComTire.tex", 0) == PaintPart::None && batch("Tread.tex", 8) == PaintPart::None && batch("Bus2.tex", 12) == PaintPart::None);
    for (const uint64_t body : {uint64_t(1), uint64_t(0xFFFFFFFFu), 0x8000000000000001ull}) {
        const auto front = native_garage::part_livery_id(body, PaintPart::FrontBumper), rim = native_garage::part_livery_id(body, PaintPart::Rim2);
        CHECK(front != rim && !(front >> 63) && !(rim >> 63) && !native::is_unglossed_livery(front) && native::is_unglossed_livery(rim) && !native::is_unglossed_livery(body));
        CHECK(native_garage::belongs_to_livery(front, body) && native_garage::belongs_to_livery(rim, body) && !native_garage::belongs_to_livery(front, body ^ 2));
    }

    auto mesh = make_synthetic_car_mesh();
    for (int i = 0; i < 4; ++i) { mesh[i].damage_group = i < 2 ? 0x1000Cu : 0x1000Du; mesh[i].part_name = "low1.mod:courier.tex"; }
    for (int i = 0; i < 2; ++i) std::memcpy(mesh[i + 2].uv, mesh[i].uv, sizeof mesh[i].uv);
    mesh[4].part_name = mesh[5].part_name = "low1.mod:courier.tex";

    auto &studio = Studio::instance();
    CHECK(studio.open(101, -6, "test_muscle", UINT32_MAX));
    studio.load_mesh_triangles(mesh);
    studio.set_resolution(256, 128);
    studio.fill_whole_car(0xCC0000FFu);
    const auto body = studio.canvas_sha256();
    const auto id = [&](PaintPart part) { return native_garage::part_liveries.get(studio.livery_id(), part); };
    const auto pixel = [&](PaintPart part, float u, float v) {
        const auto it = g_stub.images.find(id(part));
        if (it == g_stub.images.end() || it->second.size() != 256u * 128u * 4u) return 0u;
        const auto *p = &it->second[(size_t(v * 127 + .5f) * 256 + size_t(u * 255 + .5f)) * 4];
        return make_rgba(p[0], p[1], p[2], p[3]);
    };
    CHECK(studio.supports_part(CarPart::FrontBumper) && studio.supports_part(CarPart::RearBumper) && studio.supports_part(CarPart::Rims));
    // Painting the whole body paints both bumpers too, as one step.
    const auto wears = [&](const PartCoat &coat, uint32_t rgba) { return coat.painted && coat.rgba == rgba; };
    CHECK(id(PaintPart::FrontBumper) && id(PaintPart::RearBumper) && pixel(PaintPart::FrontBumper, .3f, .5f) == 0xCC0000FFu);
    CHECK(studio.undo() && !id(PaintPart::FrontBumper) && !studio.part_coats().rear.painted && studio.last_change() == "body paint" && studio.redo());
    // The colour under the pointer shows on them without being kept.
    studio.set_preview_override(true, 0x00CC00FFu, FinishKind::Solid);
    CHECK(pixel(PaintPart::RearBumper, .3f, .5f) == 0x00CC00FFu && wears(studio.part_coats().rear, 0xCC0000FFu));
    studio.set_preview_override(false, 0, FinishKind::Solid);
    CHECK(pixel(PaintPart::RearBumper, .3f, .5f) == 0xCC0000FFu);
    // Finish and shine carry over, and survive a save.
    CHECK(studio.fill_whole_car(0xCC0000FFu, FinishKind::Iridescent, true) && studio.part_coats().front.finish == FinishKind::Iridescent);
    auto shine = studio.base_material();
    shine.metallic = .8f;
    CHECK(studio.set_base_material(shine) && studio.part_coats().rear.material == studio.base_material());
    // One given its own colour, or left factory on purpose, keeps that when the body changes.
    PartCoat original;
    original.factory = true;
    CHECK(studio.set_part_coat(CarPart::FrontBumper, {true, 0x0000FFFFu, FinishKind::Matte}));
    CHECK(studio.fill_whole_car(0x00FF00FFu) && wears(studio.part_coats().front, 0x0000FFFFu) && wears(studio.part_coats().rear, 0x00FF00FFu));
    CHECK(studio.set_part_coat(CarPart::RearBumper, original) && !id(PaintPart::RearBumper));
    CHECK(studio.fill_whole_car(0x00FFFFFFu, FinishKind::Iridescent) && studio.set_base_material(shine) && !studio.part_coats().rear.painted);
    CHECK(studio.set_part_coat(CarPart::FrontBumper, *studio.body_coat()) && studio.part_coats().front.material == studio.base_material());
    CHECK(studio.save_as("Following", true));
    const auto followed = studio.part_coats();
    CHECK(studio.load_design("test_muscle", studio.design_id()) && studio.part_coats() == followed);
    CHECK(studio.fill_whole_car(0xCC0000FFu) && wears(studio.part_coats().front, 0xCC0000FFu) && !studio.part_coats().rear.painted);
    CHECK(studio.match_everything_to_body() && wears(studio.part_coats().rear, 0xCC0000FFu) && studio.undo() && !studio.part_coats().rear.painted);
    // A preset that keeps the base coat keeps the bumpers with it.
    CHECK(studio.redo() && studio.apply_racing_preset("racing_stripes") && wears(studio.part_coats().front, 0xCC0000FFu) && studio.undo());
    CHECK(studio.apply_racing_preset("m3_gtr") && studio.part_coats().front == *studio.body_coat() && studio.undo());
    CHECK(studio.canvas_sha256() == body);

    // Unsaved work outlives a shop that closes by itself, and nothing else.
    CHECK(!studio.has_draft());
    studio.autosave(100'000'000, false);
    CHECK(!studio.has_draft());
    studio.autosave(200'000'000, true);
    for (int wait = 0; wait < 500 && !studio.has_draft(); ++wait) std::this_thread::sleep_for(std::chrono::milliseconds(10));
    studio.close(false);
    CHECK(studio.open(101, -6, "test_muscle", UINT32_MAX) && studio.has_draft() && !studio.is_dirty());
    studio.load_mesh_triangles(mesh);
    CHECK(studio.recover_draft() && studio.is_dirty() && wears(studio.part_coats().rear, 0xCC0000FFu) && studio.canvas_sha256() == body);
    studio.discard_autosave();
    CHECK(!studio.has_draft() && studio.begin_edit() && studio.keep_unsaved_work() && !studio.edit_active() && studio.has_draft());
    CHECK(studio.set_part_coat(CarPart::FrontBumper, {}) && studio.set_part_coat(CarPart::RearBumper, {}));
    CHECK(!id(PaintPart::FrontBumper) && !id(PaintPart::RearBumper));

    // Three different colours; the body canvas never changes.
    CHECK(studio.set_part_coat(CarPart::FrontBumper, {true, 0x0000FFFFu, FinishKind::Matte}));
    CHECK(id(PaintPart::FrontBumper) && !id(PaintPart::RearBumper));
    CHECK(studio.set_part_coat(CarPart::RearBumper, {true, 0xFFFF00FFu, FinishKind::Solid}));
    CHECK(studio.set_part_coat(CarPart::Rims, {true, 0x00FF00FFu, FinishKind::Chrome}));
    CHECK(studio.part_coats().rims.finish == FinishKind::Solid);
    CHECK(studio.canvas_sha256() == body);
    CHECK(pixel(PaintPart::FrontBumper, .3f, .5f) == 0x0000FFFFu && pixel(PaintPart::RearBumper, .3f, .5f) == 0xFFFF00FFu);

    // Undo, redo and a cancelled preview.
    CHECK(studio.undo() && !studio.part_coats().rims.painted && studio.redo() && studio.part_coats().rims.painted);
    const auto coats = studio.part_coats();
    CHECK(studio.begin_edit() && studio.set_part_coat(CarPart::FrontBumper, {true, 0xFFFFFFFFu, FinishKind::Solid}));
    CHECK(pixel(PaintPart::FrontBumper, .3f, .5f) == 0xFFFFFFFFu);
    CHECK(studio.cancel_edit() && studio.part_coats() == coats && pixel(PaintPart::FrontBumper, .3f, .5f) == 0x0000FFFFu);

    // A vinyl belongs to the bumper it was dropped on, despite the shared texels.
    const auto art = studio.add_stripe_or_decal("rect", .3f, .5f, .1f, .1f, 0, 0xFFFFFFFFu, false);
    CHECK(art && studio.set_projector_transform(art, 0, .3f, .5f, .1f, .1f, 0, false, 0, .25f, 60.f));
    CHECK(studio.layers().back().surface == PaintSurface::FrontBumper && studio.canvas_sha256() == body);
    CHECK(pixel(PaintPart::FrontBumper, .3f, .5f) == 0xFFFFFFFFu && pixel(PaintPart::RearBumper, .3f, .5f) == 0xFFFF00FFu);
    CHECK(studio.set_projector_transform(art, 2, .3f, .5f, .1f, .1f, 0, false, 0, .25f, 60.f));
    CHECK(studio.layers().back().surface == PaintSurface::RearBumper);
    CHECK(pixel(PaintPart::FrontBumper, .3f, .5f) == 0x0000FFFFu && pixel(PaintPart::RearBumper, .3f, .5f) == 0xFFFFFFFFu);
    CHECK(!studio.surface_mirrors(PaintSurface::FrontBumper));
    CHECK(studio.surface_height(PaintSurface::FrontBumper) > 0.f && studio.surface_height(PaintSurface::FrontBumper) < 1.f);

    // Save, reload, and the copy races use.
    CHECK(studio.save_as("Bumpers", true));
    const auto design = studio.design_id();
    studio.set_part_coat(CarPart::FrontBumper, {});
    CHECK(!id(PaintPart::FrontBumper));
    CHECK(studio.load_design("test_muscle", design) && studio.part_coats() == coats);
    CHECK(pixel(PaintPart::RearBumper, .3f, .5f) == 0xFFFFFFFFu && studio.layers().back().surface == PaintSurface::RearBumper);
    const auto race = studio.upload_saved_livery_for_car(101, -6, "test_muscle");
    const auto raced = native_garage::part_liveries.get(race, PaintPart::RearBumper);
    CHECK(raced && g_stub.images[raced] == g_stub.images[id(PaintPart::RearBumper)]);

    // Online carries the same bumpers and rims, and they change its identity.
    std::string layout; std::vector<uint8_t> bytes;
    uint32_t w = 0, h = 0, sw = 0, sh = 0;
    CHECK(studio.read_network_appearance(101, -6, "test_muscle", layout, bytes, paint_network_raster::relay_budget, w, h, sw, sh));
    paint_network_raster::Parts parts;
    std::vector<uint8_t> online;
    CHECK(paint_network_raster::decode(bytes, w, h, &online, nullptr, &parts));
    CHECK(parts.rims && parts.rim_rgb == (std::array<uint8_t, 3>{0, 255, 0}));
    CHECK(parts.bumpers[1].rgba == g_stub.images[raced] && parts.bumpers[0].material[0] == 1);

    const auto live = studio.livery_id();
    studio.close(false);
    CHECK(!native_garage::part_liveries.get(live, PaintPart::RearBumper));
}

// Every change repaints only the tiles it touches. The pictures that leaves on the
// car have to be the ones a repaint from nothing makes.
void test_partial_repaint(const std::filesystem::path &tmp_root) {
    using namespace paint_studio;
    auto mesh = make_synthetic_car_mesh();
    for (int i = 0; i < 2; ++i) { mesh[i].damage_group = 0x1000Cu; mesh[i].part_name = "low1.mod:courier.tex"; }
    mesh[2].part_name = mesh[3].part_name = "low1.mod:courier.tex";
    auto &studio = Studio::instance();
    CHECK(studio.open(101, -9, "test_muscle", UINT32_MAX));
    studio.load_mesh_triangles(mesh);
    studio.set_resolution(512, 256);
    // The engine's worker threads, more or less.
    studio.set_parallel([](size_t count, const std::function<void(size_t)> &body) {
        std::atomic<size_t> next{0};
        const auto run = [&] { for (size_t n; (n = next++) < count;) body(n); };
        std::thread other(run);
        run();
        other.join();
    });
    const auto matches_full_repaint = [&] {
        const auto images = g_stub.images;
        const auto material = g_stub.material_map;
        const auto canvas = studio.canvas_rgba();
        studio.load_mesh_triangles(mesh);  // nothing drawn for another mesh is reused
        studio.set_preview_override(true, 0x123456FFu, FinishKind::Matte);
        studio.set_preview_override(false, 0, FinishKind::Solid);
        return canvas == studio.canvas_rgba() && material == g_stub.material_map && images == g_stub.images;
    };
    studio.fill_whole_car(0x335577FFu, FinishKind::Pearl);
    CHECK(matches_full_repaint());

    // A small vinyl on a big canvas sends a small part of it, moving and cancelling included.
    const auto plain = studio.canvas_sha256();
    g_stub.uploaded_texels = 0;
    CHECK(studio.begin_edit());
    auto id = studio.add_stripe_or_decal("star", .7f, .5f, .05f, .05f, 0, 0xFFFFFFFFu, false);
    CHECK(id && studio.set_projector_transform(id, 2, .7f, .5f, .05f, .05f, 0, false, 0, .25f, 60.f));
    CHECK(studio.set_projector_transform(id, 2, .65f, .4f, .05f, .05f, 30, true, .2f, .25f, 60.f));
    CHECK(matches_full_repaint());
    g_stub.uploaded_texels = 0;
    CHECK(studio.set_projector_transform(id, 2, .7f, .5f, .05f, .05f, 0, false, 0, .25f, 60.f));
    CHECK(g_stub.uploaded_texels > 0 && g_stub.uploaded_texels <= 512u * 256u / 2);
    CHECK(studio.cancel_edit() && studio.canvas_sha256() == plain && matches_full_repaint());

    // An edit that ends where it began repaints nothing.
    const auto uploads = g_stub.upload_calls;
    {
        const Studio::Batch one_repaint(studio);
        CHECK(studio.begin_edit());
        CHECK(studio.add_stripe_or_decal("star", .7f, .5f, .05f, .05f, 0, 0xFFFFFFFFu, false));
        CHECK(studio.cancel_edit());
    }
    CHECK(g_stub.upload_calls == uploads && studio.canvas_sha256() == plain);

    // Every kind of vinyl, moved, restyled, reordered, hidden and undone.
    const auto png = host_path_utf8(tmp_root / "partial_repaint.png");
    CHECK(studio.export_png(png));
    TextStyle style;
    style.outline = .1f;
    style.background_rgba = 0x20202080u;
    const uint32_t vinyls[] = {
        studio.add_stripe_or_decal("star", .7f, .5f, .1f, .1f, 0, 0xFFCC00FFu, false),
        studio.add_text_layer("65", .7f, .5f, .2f, .1f, 10, 0xFFFFFFFFu, false, style),
        studio.add_stripe_or_decal(png, .7f, .5f, .2f, .2f, 20, 0xFFFFFFC0u, false),
        studio.add_stripe_or_decal("rect", .2f, .15f, .1f, .05f, 5, 0x00FF00FFu, true),  // flat, with its mirror
        studio.add_stripe_or_decal("star", .7f, .5f, .1f, .1f, 0, 0xFF00FFFFu, false),
    };
    for (size_t n = 0; n < std::size(vinyls); ++n) {
        const uint32_t triangle = n == 3 ? UINT32_MAX : n == 4 ? 0u : 2u;  // the last one goes on the bumper
        const float u = n == 3 ? .25f : n == 4 ? .3f : .65f + .02f * float(n);
        CHECK(vinyls[n] && studio.set_projector_transform(vinyls[n], triangle, u, .5f, .15f, .1f, 15.f * float(n), n & 1, .1f, .25f, 60.f));
        CHECK(matches_full_repaint());
        CHECK(studio.set_projector_transform(vinyls[n], triangle, u + .03f, .45f, .1f, .12f, -20.f, false, 0, .25f, 60.f));
        CHECK(matches_full_repaint());
        CHECK(studio.set_layer_material(vinyls[n], n & 1 ? FinishKind::Chrome : FinishKind::Rust) && matches_full_repaint());
        CHECK(studio.set_projector_transform(vinyls[n], triangle, u, .55f, .1f, .1f, 40.f, false, 0, .25f, 60.f));
        CHECK(matches_full_repaint());
        CHECK(studio.set_layer_color(vinyls[n], 0x8899AAFFu) && matches_full_repaint());
        CHECK(studio.set_layer_opacity(vinyls[n], .5f) && matches_full_repaint());
        CHECK(studio.toggle_layer(vinyls[n]) && matches_full_repaint());
        CHECK(studio.toggle_layer(vinyls[n]) && matches_full_repaint());
    }
    CHECK(studio.set_part_coat(CarPart::FrontBumper, {true, 0x992211FFu, FinishKind::Matte}) && matches_full_repaint());
    CHECK(studio.set_projector_transform(vinyls[4], 0, .25f, .5f, .1f, .1f, 0, false, 0, .25f, 60.f) && matches_full_repaint());
    CHECK(studio.set_projector_transform(vinyls[4], 2, .7f, .5f, .1f, .1f, 0, false, 0, .25f, 60.f) && matches_full_repaint());
    CHECK(studio.move_layer(vinyls[0], 2) && matches_full_repaint());
    studio.paint_uv_stroke(.6f, .4f, .8f, .6f, 0x0000FFFFu, 8.f, .5f, 1.f, true);
    CHECK(matches_full_repaint());
    studio.paint_uv_stroke(.3f, .4f, .8f, .5f, 0xFF0000FFu, 8.f, .5f, .5f, false);
    CHECK(matches_full_repaint());
    CHECK(studio.set_projector_transform(vinyls[0], 2, .72f, .5f, .1f, .1f, 0, false, 0, .25f, 60.f) && matches_full_repaint());
    CHECK(studio.erase_uv_stroke(.6f, .4f, .7f, .5f, 8.f, .5f, 1.f, false) && matches_full_repaint());
    int steps = 0;
    while (studio.undo()) { CHECK(matches_full_repaint()); ++steps; }
    CHECK(steps == int(Studio::kMaxUndoSteps));
    while (studio.redo()) CHECK(matches_full_repaint());

    // Exhausts the car is not fitted with leave no hole in a vinyl. Anything else in front does.
    const auto covered = [&](uint32_t group) {
        auto parts = mesh;
        auto cover = mesh[2];
        for (auto &p : cover.v) p[2] -= .05f;
        cover.damage_group = group;
        cover.paintable = false;
        cover.part_name = "low1.mod:c_detail.tex";
        if (group) parts.push_back(cover);
        // The car's size sets how far a vinyl reaches: keep it the same with and without the cover.
        for (auto &p : cover.v) std::copy_n(mesh[2].v[0], 2, p);
        parts.push_back(cover);
        studio.load_mesh_triangles(parts);
        const auto decal = studio.add_stripe_or_decal("rect", .7f, .5f, .2f, .2f, 0, 0xFFCC00FFu, false);
        CHECK(decal && studio.set_projector_transform(decal, 2, .7f, .5f, .2f, .2f, 0, false, 0, .25f, 60.f));
        const auto picture = studio.canvas_sha256();
        CHECK(studio.delete_layer(decal));
        return picture;
    };
    const auto clear = covered(0);
    CHECK(covered(0x17u) == clear);
    CHECK(covered(0x09u) != clear);
    studio.set_parallel({});
    studio.close(false);
}

void test_authored_wear(const std::filesystem::path &tmp_root) {
    using namespace paint_studio;
    auto &studio = Studio::instance();
    const auto root = tmp_root / "wear";
    std::filesystem::create_directories(root);
    studio.set_user_data_root(host_path_utf8(root));
    studio.set_game_data_root(host_path_utf8(root));
    CHECK(studio.open(101, -8, "wear_car", UINT32_MAX));
    auto mesh = make_synthetic_car_mesh();
    mesh.resize(2); // single bumper island, no ambiguous overlapping panels
    studio.load_mesh_triangles(mesh);
    studio.set_resolution(128,64);
    studio.fill_whole_car(0x406080FFu,FinishKind::Solid);
    const auto base=studio.canvas_sha256();
    const auto untouched=studio.eyedropper_at_uv(.95f,.95f);
    WearSettings wear;
    wear.part="front_bumper";wear.amount=1.f;wear.scale=2.f;wear.seed=65;
    CHECK(studio.begin_edit());
    const auto preview=studio.add_wear_layer(wear);
    CHECK(preview!=0&&studio.canvas_sha256()!=base);
    CHECK(studio.cancel_edit()&&studio.canvas_sha256()==base);
    const auto id=studio.add_wear_layer(wear);
    CHECK(id!=0);
    const auto rust=studio.canvas_sha256();
    CHECK(rust!=base&&studio.eyedropper_at_uv(.95f,.95f)==untouched);
    WearSettings parsed;
    CHECK(studio.wear_settings(id,parsed)&&parsed.seed==65&&parsed.part==wear.part);
    CHECK(!studio.erase_layer_uv_stroke(id,.3f,.4f,.3f,.4f,16.f,1.f,1.f,false));
    wear.kind=WearKind::PrimerChips;wear.seed=12;
    CHECK(studio.update_wear_layer(id,wear));
    const auto primer=studio.canvas_sha256();
    CHECK(primer!=rust);
    CHECK(studio.undo()&&studio.canvas_sha256()==rust);
    CHECK(studio.redo()&&studio.canvas_sha256()==primer);
    CHECK(studio.set_layer_opacity(id,0.f)&&studio.canvas_sha256()==base);
    CHECK(studio.undo()&&studio.canvas_sha256()==primer);
    CHECK(studio.save_reusable_group({id},"Primer wear"));
    const auto groups=studio.reusable_groups();
    CHECK(groups.size()==1);
    CHECK(studio.delete_layer(id)&&studio.canvas_sha256()==base);
    if(!groups.empty()){
        CHECK(studio.insert_reusable_group(groups.front().id));
        CHECK(studio.canvas_sha256()==primer);
        const auto reused=studio.layers().back().id;
        CHECK(studio.wear_settings(reused,parsed)&&parsed.kind==WearKind::PrimerChips&&parsed.seed==12);
    }
    CHECK(studio.save_as("Authored wear",true));
    const auto revision=studio.design_id();
    CHECK(studio.load_design("wear_car",revision));
    CHECK(studio.canvas_sha256()==primer);
    CHECK(studio.wear_settings(studio.layers().back().id,parsed)&&parsed.kind==WearKind::PrimerChips);
    studio.close(false);
}

}  // namespace

// Some cars lay a small bar over the texels of the hood. A wrap must show the hood its
// own piece on every texel, whichever of the two comes first in the model.
void test_wrap_shelves() {
    namespace fs = std::filesystem;
    const auto root = fs::temp_directory_path() / "eod_wrap_shelves";
    const uint8_t dot[4] = {1, 2, 3, 255};
    for (const char *file : {"Bosses/R8_DARIUS.png", "Full wraps/GENERIC_STACKEDGENERIC1.png", "Full wraps/GENERIC_BUSHIDO.png", "Full wraps/GENERIC_COROLLA.png"}) {
        fs::create_directories((root / file).parent_path());
        paint_png::write_png_rgba(host_path_utf8(root / file), 1, 1, dot);
    }
    std::map<std::string, vinyl::Category> got;
    for (const auto &item : vinyl::list_pictures(host_path_utf8(root))) {
        if (!item.placement.stretch) std::exit((std::cerr << "a crew wrap must still cover the whole car\n", 1));
        got[item.name] = item.category;
    }
    fs::remove_all(root);
    const std::map<std::string, vinyl::Category> want{{"Darius: R8", vinyl::Category::Bosses}, {"Stacked Deck 1", vinyl::Category::Crews}, {"Bushido", vinyl::Category::Crews}, {"Corolla", vinyl::Category::Wraps}};
    if (got != want) std::exit((std::cerr << "wraps stand on the wrong shelf or have the wrong name\n", 1));
}

void test_wrap_shared_texels() {
    using namespace paint_studio;
    const auto quad = [](std::vector<MeshTriangle> &mesh, std::array<std::array<float, 3>, 4> p, std::array<float, 3> n, std::array<float, 4> uv) {
        const float at[4][2] = {{uv[0], uv[1]}, {uv[2], uv[1]}, {uv[2], uv[3]}, {uv[0], uv[3]}};
        for (const auto &corner : {std::array{0, 1, 2}, std::array{0, 2, 3}}) {
            MeshTriangle t;
            for (int i = 0; i < 3; ++i) {
                std::copy(p[size_t(corner[i])].begin(), p[size_t(corner[i])].end(), t.v[i]);
                std::copy(n.begin(), n.end(), t.n[i]);
                std::copy_n(at[corner[i]], 2, t.uv[i]);
            }
            mesh.push_back(t);
        }
    };
    const auto car = [&](bool bar_first) {
        std::vector<MeshTriangle> mesh;
        const auto bar = [&] { quad(mesh, {{{-.9f, .2f, -1.9f}, {-.8f, .2f, -1.9f}, {-.8f, .2f, -1.7f}, {-.9f, .2f, -1.7f}}}, {0, 1, 0}, {.1f, .1f, .5f, .9f}); };
        if (bar_first) bar();
        quad(mesh, {{{-1, 1, -2}, {1, 1, -2}, {1, 1, 2}, {-1, 1, 2}}}, {0, 1, 0}, {.1f, .1f, .5f, .9f});
        quad(mesh, {{{1, 0, -2}, {1, 0, 2}, {1, 1, 2}, {1, 1, -2}}}, {1, 0, 0}, {.6f, .1f, .9f, .4f});
        if (!bar_first) bar();
        return mesh;
    };
    for (const bool bar_first : {true, false}) {
        const auto mesh = car(bar_first);
        const auto layout = sheet::measure(mesh);
        CHECK(layout.valid());
        const sheet::Map map(mesh, layout, 128, 64, PaintSurface::Body, {});
        int wrong = 0;
        for (int y = 8; y < 56; ++y) for (int x = 15; x < 62; ++x) {
            const float across = (x / 127.f - .1f) / .4f * 2.f - 1.f, along = (y / 63.f - .1f) / .8f * 4.f - 2.f;
            const auto value = map.texels[size_t(y) * 128 + x];
            if (value == sheet::none) { ++wrong; continue; }
            const auto p = sheet::unpack(value);
            wrong += std::abs((p.x - .5f) * layout.width - across) > .05f || std::abs((sheet::centre_y - p.y) * layout.height - along) > .05f;
        }
        CHECK(wrong == 0);
        for (const auto &row : map.rows) CHECK(row.shared.empty());
    }
}

int main() {
    const auto tmp_dir = std::filesystem::temp_directory_path() / "eod_paint_studio_test_tmp";
    TempDirGuard guard(tmp_dir);

    test_bvh_raycast_and_screen_stroke(tmp_dir);
    test_fill_decals_and_undo_ring();
    test_persistence_png_and_audit(tmp_dir);
    test_native_document_workflows(tmp_dir);
    test_reusable_group_store(tmp_dir);
    test_authored_wear(tmp_dir);
    test_surface_projector(tmp_dir);
    test_bumpers_and_rims(tmp_dir);
    test_partial_repaint(tmp_dir);
    test_wrap_shelves();
    test_wrap_shared_texels();

    if (g_failures > 0) {
        std::cerr << "paint_studio_test: " << g_failures << " failure(s)\n";
        return 1;
    }
    std::cout << "paint_studio_test: ALL PASS\n";
    return 0;
}
