// paint_studio_test.cpp - Unit tests for Paint Studio C++20 core engine, BVH raycast,
// brush + symmetry, procedural decals, 20-step undo/redo ring buffer, PNG/JSON persistence,
// and audit_json() diagnostics.
#include "paint_studio.h"
#include "core/host_file.h"
#include "render/native_renderer.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

// Standalone native renderer livery stubs for unit testing without Vulkan/Plume.
namespace {
struct StubLiveryStats {
    uint32_t upload_calls = 0;
    uint32_t clear_calls = 0;
    uint32_t bind_calls = 0;
    uint32_t clear_all_calls = 0;
    uint64_t last_livery_id = 0;
    uint32_t last_w = 0;
    uint32_t last_h = 0;
    uint32_t last_model_handle = 0;
} g_stub;
}  // namespace

namespace native {

void upload_livery_texture(uint64_t livery_id, uint32_t width, uint32_t height, const uint8_t *rgba,
                           uint32_t dx, uint32_t dy, uint32_t dw, uint32_t dh) {
    (void)rgba;
    (void)dx;
    (void)dy;
    (void)dw;
    (void)dh;
    ++g_stub.upload_calls;
    g_stub.last_livery_id = livery_id;
    g_stub.last_w = width;
    g_stub.last_h = height;
}

void clear_livery_texture(uint64_t livery_id) {
    ++g_stub.clear_calls;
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

    // Test bind_saved_livery_for_car reads garage_bindings.json + albedo.png and calls native bind.
    const uint32_t uploads_before = g_stub.upload_calls;
    const uint32_t binds_before = g_stub.bind_calls;
    CHECK(studio.bind_saved_livery_for_car(101, 0, "test_muscle", 99));
    CHECK(g_stub.upload_calls == uploads_before + 1);
    CHECK(g_stub.bind_calls == binds_before + 1);
    CHECK(g_stub.last_model_handle == 99);

    studio.close(false);
    CHECK(!studio.is_open());
}

}  // namespace

int main() {
    const auto tmp_dir = std::filesystem::temp_directory_path() / "eod_paint_studio_test_tmp";
    TempDirGuard guard(tmp_dir);

    test_bvh_raycast_and_screen_stroke(tmp_dir);
    test_fill_decals_and_undo_ring();
    test_persistence_png_and_audit(tmp_dir);

    if (g_failures > 0) {
        std::cerr << "paint_studio_test: " << g_failures << " failure(s)\n";
        return 1;
    }
    std::cout << "paint_studio_test: ALL PASS\n";
    return 0;
}
