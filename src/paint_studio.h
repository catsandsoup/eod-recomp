// paint_studio.h - Native C++20 3D Paint Studio engine, BVH raycaster, 2K/4K/8K
// non-destructive layer compositor, and cross-platform livery store.
// Pure native PC module (zero legacy console Paintkit/Pant/MenuRun dependencies).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace paint_studio {

enum class CameraPreset : uint32_t {
    Hero34 = 0,
    Left,
    Right,
    FrontBumper,
    RearBumper,
    TopRoof,
    Hood,
    Count
};

enum class FinishKind : uint32_t {
    Solid = 0,
    Metallic,
    Matte,
    Pearl,
    Chrome,
    Rust,
    Count
};

enum class ToolKind : uint32_t {
    Brush = 0,
    Fill,
    Decal,
    Eyedropper,
    Count
};

// Packed 0xRRGGBBAA color helpers (canvas storage is byte-order [R, G, B, A]).
constexpr uint32_t make_rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
    return (static_cast<uint32_t>(r) << 24) |
           (static_cast<uint32_t>(g) << 16) |
           (static_cast<uint32_t>(b) << 8) |
           static_cast<uint32_t>(a);
}
constexpr uint8_t rgba_r(uint32_t c) { return static_cast<uint8_t>((c >> 24) & 0xFFu); }
constexpr uint8_t rgba_g(uint32_t c) { return static_cast<uint8_t>((c >> 16) & 0xFFu); }
constexpr uint8_t rgba_b(uint32_t c) { return static_cast<uint8_t>((c >> 8) & 0xFFu); }
constexpr uint8_t rgba_a(uint32_t c) { return static_cast<uint8_t>(c & 0xFFu); }

const char *camera_preset_name(CameraPreset preset);
const char *finish_kind_name(FinishKind finish);
const char *tool_kind_name(ToolKind tool);
FinishKind finish_kind_from_name(std::string_view name);
ToolKind tool_kind_from_name(std::string_view name);

struct RayHit {
    bool hit = false;
    float pos[3] = {};
    float normal[3] = {};
    float uv[2] = {};
    uint32_t tri_idx = 0;
    std::string part_name;
};

struct MeshTriangle {
    float v[3][3] = {};
    float n[3][3] = {};
    float uv[3][2] = {};
    std::string part_name;
};

struct CameraBasis {
    float eye[3] = {};
    float target[3] = {};
    float right[3] = {};
    float up[3] = {};
    float forward[3] = {};
    float fov_deg = 48.0f;
};

struct Layer {
    uint32_t id = 0;
    std::string name;
    std::string kind;  // "fill" | "stock" | "paint" | "decal" | "import"
    bool visible = true;
    uint32_t color_rgba = 0xFFFFFFFFu;
    FinishKind finish = FinishKind::Solid;
    float opacity = 1.0f;
    float uv_x = 0.5f;
    float uv_y = 0.5f;
    float uv_w = 0.25f;
    float uv_h = 0.25f;
    float rot_deg = 0.0f;
    bool flip_x = false;
    std::string asset_key;
};

struct StockPaintInfo {
    uint32_t vehicle_id = 0;
    std::string label;
    std::string tex_name;
};

class Studio {
public:
    static constexpr uint32_t kDefaultWidth = 2048;
    static constexpr uint32_t kDefaultHeight = 1024;
    static constexpr size_t kMaxUndoSteps = 20;

    static Studio &instance();

    // Lifecycle
    bool open(uint32_t vehicle_id, int garage_slot, const std::string &car_stem, uint32_t model_handle = 0);
    void close(bool save_changes);
    bool is_open() const { return open_; }

    // Path configuration (UTF-8; uses host_path() internally for Windows/macOS safety).
    void set_user_data_root(const std::string &utf8_root);
    void set_game_data_root(const std::string &utf8_root);
    std::string user_data_root() const;
    std::string game_data_root() const;

    // Mesh & CPU BVH
    bool load_car_mesh_from_archive(const std::string &car_stem);
    void load_mesh_triangles(const std::vector<MeshTriangle> &tris);
    size_t mesh_triangle_count() const { return triangles_.size(); }

    // Spherical Orbit Camera + 7 Preset Pivots
    void set_camera_preset(CameraPreset preset, bool snap = false);
    void orbit_camera(float delta_yaw_rad, float delta_pitch_rad);
    void pan_camera(float delta_right, float delta_up);
    void zoom_camera(float delta_dist);
    void tick_camera(float dt_sec);
    CameraBasis get_camera_basis() const;
    RayHit raycast_screen(float norm_x, float norm_y, float aspect) const;
    RayHit update_pointer(float norm_x, float norm_y, float aspect);

    // Canvas resolution & Undo/Redo (20-step ring buffer)
    void set_resolution(uint32_t width, uint32_t height);
    bool undo();
    bool redo();
    bool can_undo() const;
    bool can_redo() const;

    // Painting & Livery Tools
    void fill_whole_car(uint32_t rgba, FinishKind finish = FinishKind::Solid);
    void set_preview_override(bool active, uint32_t rgba, FinishKind finish);
    bool preview_override_active() const { return preview_override_active_; }
    bool is_dirty() const { return dirty_; }
    bool apply_racing_preset(const std::string &preset_id);
    std::vector<std::string> stock_liveries() const;
    bool apply_stock_livery(uint32_t paint_vehicle_id);
    bool apply_stock_livery(const std::string &paint_name);
    void paint_uv_stroke(float u0, float v0, float u1, float v1,
                         uint32_t rgba, float radius_px, float hardness,
                         float opacity, bool symmetry);
    bool paint_screen_stroke(float nx0, float ny0, float nx1, float ny1, float aspect,
                             uint32_t rgba, float radius_px, float hardness,
                             float opacity, bool symmetry);
    uint32_t add_stripe_or_decal(const std::string &shape_or_asset,
                                 float u, float v, float w, float h,
                                 float rot_deg, uint32_t rgba, bool symmetry);
    uint32_t eyedropper_at_uv(float u, float v) const;
    bool eyedropper_at_screen(float nx, float ny, float aspect, uint32_t &out_rgba);

    // Layer operations
    bool toggle_layer(uint32_t layer_id);
    bool delete_layer(uint32_t layer_id);
    bool move_layer(uint32_t layer_id, int delta);
    uint32_t duplicate_layer(uint32_t layer_id);
    bool set_layer_opacity(uint32_t layer_id, float opacity);

    // Cross-platform 2026 Livery Store (<user_data_root>/liveries/)
    bool save_current(std::string *out_design_id = nullptr);
    bool load_design(const std::string &car_stem, const std::string &design_id);
    bool export_png(const std::string &path_utf8, bool with_uv_wireframe = false) const;
    bool import_png(const std::string &path_utf8);
    bool bind_saved_livery_for_car(uint32_t vehicle_id, int garage_slot,
                                   const std::string &car_stem, uint32_t model_handle);

    // Diagnostics / Audit
    std::string audit_json() const;
    std::string canvas_sha256() const;

    // Public UI state accessors & mutators
    uint32_t color_rgba() const { return color_rgba_; }
    void set_color_rgba(uint32_t rgba) { color_rgba_ = rgba; }

    float brush_size_px() const { return brush_size_px_; }
    void set_brush_size_px(float px);

    float brush_hardness() const { return brush_hardness_; }
    void set_brush_hardness(float hardness);

    float brush_opacity() const { return brush_opacity_; }
    void set_brush_opacity(float opacity);

    bool symmetry() const { return symmetry_; }
    void set_symmetry(bool enabled) { symmetry_ = enabled; }

    bool detail_mask_enabled() const { return detail_mask_enabled_; }
    void set_detail_mask_enabled(bool enabled) { detail_mask_enabled_ = enabled; }

    bool hud_hidden() const { return hud_hidden_; }
    void set_hud_hidden(bool hidden) { hud_hidden_ = hidden; }

    bool daylight_preview() const { return daylight_preview_; }
    void set_daylight_preview(bool daylight) { daylight_preview_ = daylight; }

    ToolKind active_tool() const { return active_tool_; }
    void set_active_tool(ToolKind tool) { active_tool_ = tool; }

    CameraPreset active_preset() const { return active_preset_; }
    void set_active_preset(CameraPreset preset) { set_camera_preset(preset, false); }

    FinishKind active_finish() const { return active_finish_; }
    void set_active_finish(FinishKind finish) { active_finish_ = finish; }

    const std::vector<Layer> &layers() const { return layers_; }
    const std::vector<StockPaintInfo> &stock_paints() const { return stock_paints_; }
    const std::string &car_stem() const { return car_stem_; }
    uint32_t vehicle_id() const { return vehicle_id_; }
    int garage_slot() const { return garage_slot_; }
    uint32_t width() const { return width_; }
    uint32_t height() const { return height_; }
    uint32_t livery_id() const { return livery_id_; }
    uint32_t model_handle() const { return model_handle_; }
    const RayHit &last_hit() const { return last_hit_; }
    const std::vector<uint8_t> &canvas_rgba() const { return canvas_; }

private:
    Studio() = default;
    Studio(const Studio &) = delete;
    Studio &operator=(const Studio &) = delete;

    struct BvhNode {
        float bmin[3] = {};
        float bmax[3] = {};
        uint32_t left = 0;
        uint32_t right = 0;
        uint32_t first_tri = 0;
        uint32_t tri_count = 0;
    };

    struct RasterImage {
        uint32_t width = 0;
        uint32_t height = 0;
        std::vector<uint8_t> rgba;
    };

    struct UndoSnapshot {
        std::vector<Layer> layers;
        std::unordered_map<uint32_t, std::shared_ptr<const RasterImage>> rasters;
        uint32_t next_layer_id = 1;
    };

    void rebuild_bvh();
    uint32_t build_bvh_recursive(uint32_t start, uint32_t count);
    void populate_stock_paints();

    void push_undo_snapshot();
    void apply_snapshot(const UndoSnapshot &snap);
    void reset_history();

    std::shared_ptr<RasterImage> ensure_mutable_paint_layer(uint32_t &out_layer_id);
    void paint_dab_into(RasterImage &img, float cx, float cy, uint32_t rgba,
                        float radius_px, float hardness, float opacity,
                        int &dirty_x0, int &dirty_y0, int &dirty_x1, int &dirty_y1);
    void paint_uv_stroke_internal(RasterImage &img, float u0, float v0, float u1, float v1,
                                  uint32_t rgba, float radius_px, float hardness,
                                  float opacity, bool symmetry,
                                  int &dirty_x0, int &dirty_y0, int &dirty_x1, int &dirty_y1);

    void composite_and_upload(int x0 = 0, int y0 = 0, int x1 = -1, int y1 = -1);
    std::shared_ptr<const RasterImage> load_decal_png_cached(const std::string &path_utf8);
    void update_sha256_cache() const;

    bool open_ = false;
    uint32_t vehicle_id_ = 0;
    int garage_slot_ = -1;
    std::string car_stem_;
    uint32_t model_handle_ = 0;
    uint32_t livery_id_ = 0;
    std::string design_id_;

    std::string user_data_root_override_;
    std::string game_data_root_override_;

    // Canvas & Layers
    uint32_t width_ = kDefaultWidth;
    uint32_t height_ = kDefaultHeight;
    std::vector<uint8_t> canvas_;  // width_ * height_ * 4 (RGBA8)
    std::vector<Layer> layers_;
    std::unordered_map<uint32_t, std::shared_ptr<const RasterImage>> layer_rasters_;
    std::unordered_map<std::string, std::shared_ptr<const RasterImage>> decal_cache_;
    uint32_t next_layer_id_ = 1;

    // 20-step Undo/Redo ring buffer
    std::array<UndoSnapshot, kMaxUndoSteps> undo_ring_{};
    size_t undo_head_ = 0;
    size_t undo_count_ = 0;
    std::array<UndoSnapshot, kMaxUndoSteps> redo_ring_{};
    size_t redo_head_ = 0;
    size_t redo_count_ = 0;

    // Mesh & BVH
    std::vector<MeshTriangle> triangles_;
    std::vector<uint32_t> bvh_tri_indices_;
    std::vector<BvhNode> bvh_nodes_;
    float model_center_[3] = {0.0f, 0.5f, 0.0f};
    float model_radius_ = 2.0f;

    // Orbit Camera
    CameraPreset active_preset_ = CameraPreset::Hero34;
    float cam_yaw_ = 0.62f;
    float cam_pitch_ = 0.26f;
    float cam_dist_ = 5.2f;
    float cam_pan_x_ = 0.0f;
    float cam_pan_y_ = 0.0f;
    float cam_target_yaw_ = 0.62f;
    float cam_target_pitch_ = 0.26f;
    float cam_target_dist_ = 5.2f;
    float cam_target_pan_x_ = 0.0f;
    float cam_target_pan_y_ = 0.0f;
    float cam_fov_deg_ = 48.0f;

    // Non-destructive hover preview & dirty flag
    bool dirty_ = false;
    bool preview_override_active_ = false;
    uint32_t preview_override_rgba_ = 0xFFFFFFFFu;
    FinishKind preview_override_finish_ = FinishKind::Solid;

    // Pointer & Raycast
    float pointer_x_ = 0.5f;
    float pointer_y_ = 0.5f;
    RayHit last_hit_{};

    // Tool & UI State
    ToolKind active_tool_ = ToolKind::Brush;
    FinishKind active_finish_ = FinishKind::Solid;
    uint32_t color_rgba_ = 0xE63946FFu;
    float brush_size_px_ = 36.0f;
    float brush_hardness_ = 0.65f;
    float brush_opacity_ = 1.0f;
    bool symmetry_ = false;
    bool detail_mask_enabled_ = true;
    bool hud_hidden_ = false;
    bool daylight_preview_ = true;

    std::vector<StockPaintInfo> stock_paints_;

    mutable bool sha256_dirty_ = true;
    mutable std::string cached_sha256_;
};

}  // namespace paint_studio
