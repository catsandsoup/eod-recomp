// paint_studio.h - Native C++20 3D Paint Studio engine, BVH raycaster, 2K/4K/8K
// non-destructive layer compositor, and cross-platform livery store.
// Pure native PC module (zero legacy console Paintkit/Pant/MenuRun dependencies).
#pragma once

#include <array>
#include <atomic>
#include <functional>
#include <limits>
#include <future>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "paint_uv_domain.h"

namespace paint_network_raster { struct Parts; }
namespace vinyl { struct Art; struct Item; }

namespace paint_studio {
namespace projection { struct Coverage; struct SharedTexels; }
namespace sheet { struct Layout; struct Map; }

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

// Finish effect in the alpha channel of a material picture: none, flakes, pearl
// and iridescent. The values for the first three are in saved designs.
constexpr uint8_t pack_paint_effect(uint8_t effect) {
    return effect==1?128:effect==2?255:effect==3?192:0;
}

enum class FinishKind : uint32_t {
    Solid = 0,
    Metallic,
    Matte,
    Pearl,
    Chrome,
    Rust,
    Iridescent,
    Count
};

enum class PreviewLighting { Garage, Daylight, Night, Neutral };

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

// The compositor’s normalized shape coverage, also used for faithful UI thumbnails.
float procedural_shape_coverage(std::string_view shape, float x, float y);

struct RayHit {
    bool hit = false;
    float pos[3] = {};
    float normal[3] = {};
    float uv[2] = {};
    uint32_t tri_idx = 0;
    std::string part_name;
    float screen[2] = {};  // where on screen it was hit
};

struct MeshTriangle {
    float v[3][3] = {};
    float n[3][3] = {};
    float uv[3][2] = {};
    std::string part_name;
    // Non-livery materials participate in occlusion but never share the paint UV canvas.
    bool paintable = true;
    // Original 4SPS damage group and VU bone offsets (one-based, per zone).
    uint32_t damage_group = 0;
    uint16_t dent_bones[3][2] = {};
    float dent_weights[3][2] = {};
    bool dent_bound[3] = {};
};

// Vinyls and text live on one surface each. Bumpers do not share the body
// canvas because front and rear reuse the same texels on many cars.
enum class PaintSurface : uint8_t { Body, FrontBumper, RearBumper };
inline PaintSurface surface_of(const MeshTriangle& t) {
    const uint32_t group = t.paintable ? t.damage_group & 0xFFFFu : 0u;
    return group == 12u ? PaintSurface::FrontBumper : group == 13u ? PaintSurface::RearBumper : PaintSurface::Body;
}
// The model carries every exhaust a car can be fitted with; at most one is on it.
// They cover paint but are no reason not to aim at it or to leave a hole in a vinyl.
inline bool is_optional_exhaust(const MeshTriangle& t) {
    const uint32_t group = t.damage_group & 0xFFFFu;
    return !t.paintable && group >= 0x14u && group <= 0x1Au;
}
const char *surface_name(PaintSurface surface);
bool surface_from_name(std::string_view name, PaintSurface &out);

struct CameraBasis {
    float eye[3] = {};
    float target[3] = {};
    float right[3] = {};
    float up[3] = {};
    float forward[3] = {};
    float fov_deg = 48.0f;
};
struct CameraState {
    CameraPreset preset=CameraPreset::Hero34;
    std::array<float,5> current{},target{};
};

struct PaintMaterial {
    float roughness = 0.28f;
    float metallic = 0.0f;
    float clearcoat = 0.65f;
    uint8_t effect = 0; // 0 standard, 1 metallic flakes, 2 pearlescent interference
    bool operator==(const PaintMaterial &) const = default;
};

PaintMaterial material_properties(FinishKind finish);

// Bumpers, rims and the interior are painted separately from the body and default to factory.
enum class CarPart : uint8_t { FrontBumper, RearBumper, Rims, Interior, Count };
constexpr bool is_unglossed(CarPart part) { return part == CarPart::Rims || part == CarPart::Interior; }  // colour only, no finish
struct PartCoat {
    bool painted = false;
    uint32_t rgba = 0xFFFFFFFFu;
    FinishKind finish = FinishKind::Solid;  // unused where is_unglossed
    bool factory = false;  // unpainted on purpose, so painting the whole body leaves it alone
    PaintMaterial material{};  // set by the studio: the finish's own, or the body's while it matches the body
    bool operator==(const PartCoat &) const = default;
};
struct PartCoats {
    PartCoat front, rear, rims, interior;
    PartCoat &operator[](CarPart part) { return part == CarPart::FrontBumper ? front : part == CarPart::RearBumper ? rear : part == CarPart::Rims ? rims : interior; }
    const PartCoat &operator[](CarPart part) const { return const_cast<PartCoats &>(*this)[part]; }
    bool operator==(const PartCoats &) const = default;
};
// Finished bumper textures and the rim and cabin colours of one body livery. An
// empty image, rims=false or interior=false keeps the factory part.
struct PartImage {
    uint32_t width = 0, height = 0;
    std::vector<uint8_t> rgba;
    bool pbr = false;
    PaintMaterial material{};
    std::vector<uint8_t> finish;  // each point's own finish, as large as rgba; empty: material everywhere
};
struct PartImages {
    std::array<PartImage, 2> bumpers;  // front, rear
    bool rims = false, interior = false;
    uint32_t rims_rgba = 0xFFFFFFFFu, interior_rgba = 0xFFFFFFFFu;
};
void publish_part_liveries(uint64_t body_livery, const PartImages &parts, const std::string &game_data_root);
void clear_part_liveries(uint64_t body_livery);
PartImages network_part_images(paint_network_raster::Parts &&parts);

enum class WearKind : uint32_t { Rust, PrimerChips, Scuffs };
struct WearSettings {
    WearKind kind = WearKind::Rust;
    float amount = 0.40f;
    float scale = 2.0f;
    uint32_t seed = 65;
    std::string part; // empty targets all paintable body UVs
};
const char *wear_kind_name(WearKind kind);

enum class TextFace : uint32_t { Block, Condensed, Stencil };
enum class TextAlign : uint32_t { Left, Center, Right };
struct TextStyle {
    TextFace face = TextFace::Block;
    TextAlign align = TextAlign::Center;
    float tracking = 1.0f; // spacing measured in glyph cells
    float width = 1.0f; // proportion of the artwork box used by lettering
    float outline = 0.0f; // proportion of glyph height
    uint32_t outline_rgba = 0x000000FFu;
    uint32_t background_rgba = 0x00000000u;
    bool operator==(const TextStyle &) const = default;
};
bool valid_text_style(const TextStyle &style);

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
    bool locked = false;
    uint32_t group_id = 0;
    std::string group_name;
    std::string text;
    TextStyle text_style{};
    uint32_t mirror_id = 0;
    bool mirror_readable = false;
    PaintMaterial material{};
    bool pbr = false;
    bool stock_tinted = false;
    bool keep_rust = false;  // repaint leaves the factory rust showing
    float skew = 0.f;
    uint32_t projector_triangle = UINT32_MAX;
    float projector_depth = .25f;
    float projector_angle = 60.f;
    PaintSurface surface = PaintSurface::Body;
    // Lies on the unfolded car (paint_sheet.h) and so also reaches the bumpers. uv_x and
    // uv_y are its place on the sheet, uv_w and uv_h lengths as fractions of the car's.
    bool sheet = false;
    std::shared_ptr<const vinyl::Art> vinyl;  // asset_key "vinyl": its picture is drawn from this
    std::vector<uint32_t> vinyl_colors;       // the player's choice for its leading palette entries
    bool operator==(const Layer &) const = default;
};

struct StockPaintInfo {
    uint32_t vehicle_id = 0;
    std::string label;
    std::string tex_name;
};

struct ReusableGroup {
    std::string id, name;
    size_t layer_count = 0;
};

class Studio {
public:
    static constexpr uint32_t kDefaultWidth = 2048;
    static constexpr uint32_t kDefaultHeight = 1024;
    static constexpr size_t kMaxUndoSteps = 20;

    static Studio &instance();

    // Lifecycle
    bool open(uint32_t vehicle_id, int garage_slot, const std::string &car_stem, uint32_t model_handle = 0,
              const std::vector<uint32_t> &compatible_stock_ids = {});
    void close(bool save_changes);
    // Restore the current vehicle binding without dismissing the Garage.
    bool reload_applied_design();
    bool is_open() const { return open_; }

    // Path configuration (UTF-8; uses host_path() internally for Windows/macOS safety).
    void set_user_data_root(const std::string &utf8_root);
    void set_game_data_root(const std::string &utf8_root);
    std::string user_data_root() const;
    std::string game_data_root() const;

    // Spreads repaints over the engine's worker threads: runs body(0..count-1).
    using Parallel = std::function<void(size_t count, const std::function<void(size_t)> &body)>;
    void set_parallel(Parallel parallel) { parallel_ = std::move(parallel); }

    // Several changes made while one of these is alive are repainted once, at its end.
    class Batch {
    public:
        explicit Batch(Studio &studio) : studio_(studio) { ++studio_.batch_depth_; }
        ~Batch() { if (!--studio_.batch_depth_ && std::exchange(studio_.batch_pending_, false)) studio_.composite_and_upload(); }
        Batch(const Batch &) = delete;
        Batch &operator=(const Batch &) = delete;
    private:
        Studio &studio_;
    };

    // Time spent repainting and sending pictures to the renderer, for tuning.
    struct RepaintCost { uint64_t repaints = 0, uploaded_texels = 0; double total_ms = 0, max_ms = 0; };
    RepaintCost repaint_cost() const { return repaint_cost_; }
    void reset_repaint_cost() { repaint_cost_ = {}; }
    // Repaints everything from scratch and counts texels that differ from the
    // pictures the partial repaints had left. All zero when they are right.
    struct RepaintCheck { size_t body = 0, material = 0, bumpers = 0; };
    RepaintCheck verify_repaint();

    // Mesh & CPU BVH
    bool load_car_mesh_from_archive(const std::string &car_stem);
    void load_mesh_triangles(const std::vector<MeshTriangle> &tris);
    size_t mesh_triangle_count() const { return triangles_.size(); }
    const std::vector<MeshTriangle> &mesh_triangles() const { return triangles_; }

    // Spherical Orbit Camera + 7 Preset Pivots
    void set_camera_preset(CameraPreset preset, bool snap = false);
    void orbit_camera(float delta_yaw_rad, float delta_pitch_rad);
    void pan_camera(float delta_right, float delta_up);
    void zoom_camera(float delta_dist);
    void tick_camera(float dt_sec);
    // Walls, floor and ceiling around the car, which the camera stays in front of.
    using RoomTriangle = std::array<std::array<float, 3>, 3>;
    void set_room(std::vector<RoomTriangle> room) { room_ = std::move(room); room_reach_ = std::numeric_limits<float>::max(); }
    // Screen-space usable stage. Shared by the preview and pointer raycast.
    void set_stage_viewport(float top, float bottom);
    CameraBasis get_camera_basis() const;
    CameraState capture_camera() const;
    void restore_camera(const CameraState& state);
    float projector_model_scale() const { return model_radius_*2.f; }
    RayHit raycast_screen(float norm_x, float norm_y, float aspect) const;
    RayHit nearest_paint(float &norm_x, float &norm_y, float aspect) const;
    RayHit update_pointer(float norm_x, float norm_y, float aspect);
    // Where artwork aimed here goes. It never leaves the car: off the paintwork it
    // takes the nearest visible paint on screen, and the pointer is kept within the
    // car's outline. On a bumper it slides up or down until all of it fits.
    RayHit aim_artwork(float norm_x, float norm_y, float aspect, float height);

    // Canvas resolution & Undo/Redo (20-step ring buffer)
    void set_resolution(uint32_t width, uint32_t height);
    bool undo();
    bool redo();
    bool can_undo() const;
    bool can_redo() const;
    // What the last undo or redo changed, for telling the player.
    const std::string &last_change() const { return last_change_; }

    // Painting & Livery Tools
    // Paints the body and every bumper that has not been given a look of its own.
    // False while the base layer is locked.
    bool fill_whole_car(uint32_t rgba, FinishKind finish = FinishKind::Solid, bool finish_only = false);
    // The paint the whole body wears; empty while it still has its factory paint.
    std::optional<PartCoat> body_coat() const;
    static bool follows_body(const PartCoat &coat, const std::optional<PartCoat> &body) {
        return coat.painted ? body && coat.rgba == body->rgba && coat.finish == body->finish : !coat.factory;
    }
    // Drops separately painted panels and bumpers so that one colour covers the car.
    bool match_everything_to_body();
    // Name of an opaque picture that hides whatever colour the body is painted, or empty.
    std::string covering_picture() const;
    bool can_keep_rust() const;
    bool keep_rust() const;
    bool set_keep_rust(bool keep);
    std::vector<std::string> paintable_parts() const;
    bool supports_part(CarPart part) const;
    const PartCoats &part_coats() const { return part_coats_; }
    bool set_part_coat(CarPart part, const PartCoat &coat);
    // True where a bumper's left and right halves share one piece of texture.
    bool surface_mirrors(PaintSurface surface) const;
    // Height of a surface in the units vinyl sizes use.
    float surface_height(PaintSurface surface) const;
    static constexpr float kBumperArtworkFit = .85f;
    bool fill_part(const std::string &part_name, uint32_t rgba);
    bool fill_raster_layer(uint32_t layer_id,uint32_t rgba,const std::string& part_name = {});
    uint32_t add_wear_layer(const WearSettings &settings);
    bool wear_settings(uint32_t layer_id, WearSettings &out) const;
    bool update_wear_layer(uint32_t layer_id, const WearSettings &settings);
    void set_preview_override(bool active, uint32_t rgba, FinishKind finish, bool finish_only = false);
    bool preview_override_active() const { return preview_override_active_; }
    bool is_dirty() const { return dirty_; }
    bool apply_racing_preset(const std::string &preset_id, bool additive = false);
    // Saves the design as `change` would leave it under a new name; the open design stays as it is.
    bool save_variant(const std::function<bool()> &change, const std::string &name);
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
    // Puts a library vinyl where it belongs on this car. 0 when it cannot be read.
    uint32_t add_vinyl(const vinyl::Item &item, bool mirror);
    bool set_vinyl_color(uint32_t layer_id, size_t part, uint32_t rgba);
    // The unfolded car; not valid() on a car without paint.
    const sheet::Layout &sheet_layout();
    // Between the screen and the unfolded car. False where the car is not, or is turned away.
    bool sheet_from_screen(float norm_x, float norm_y, float aspect, float &u, float &v);
    bool screen_from_sheet(float u, float v, float aspect, float &norm_x, float &norm_y);
    // Corners -.5...5 of a sheet layer on the sheet, and the way back.
    void sheet_layer_point(const Layer &layer, float x, float y, float &u, float &v);
    bool set_mirrored(uint32_t layer_id, bool on);  // adds or removes the other side's copy
    uint32_t eyedropper_at_uv(float u, float v) const;
    bool eyedropper_at_screen(float nx, float ny, float aspect, uint32_t &out_rgba);

    // Layer operations
    bool toggle_layer(uint32_t layer_id);
    bool delete_layer(uint32_t layer_id);
    bool move_layer(uint32_t layer_id, int delta);
    uint32_t duplicate_layer(uint32_t layer_id);
    bool set_layer_opacity(uint32_t layer_id, float opacity);
    bool rename_layer(uint32_t layer_id, const std::string &name);
    bool set_layer_locked(uint32_t layer_id, bool locked);
    bool set_layer_color(uint32_t layer_id, uint32_t rgba);
    bool set_layer_transform(uint32_t layer_id, float u, float v, float w, float h, float rotation, bool flip_x);
    bool mirror_fits(uint32_t triangle, float u, float v) const;  // is there a matching spot on the other side of the car
    bool set_projector_transform(uint32_t layer_id, uint32_t triangle, float u, float v,
                                 float w, float h, float rotation, bool flip_x, float skew,
                                 float depth, float angle);
    bool set_mirror_readable(uint32_t layer_id, bool readable);
    bool unlink_mirror(uint32_t layer_id);
    bool move_group(uint32_t layer_id,int direction);
    bool set_layer_material(uint32_t layer_id, FinishKind finish);
    bool match_car_finish(uint32_t layer_id);  // artwork shines like the paint under it
    PaintMaterial base_material() const;
    bool set_base_material(PaintMaterial material);
    bool group_layers(const std::vector<uint32_t> &ids, const std::string &name);
    bool ungroup_layer(uint32_t layer_id);
    bool save_reusable_group(const std::vector<uint32_t> &ids, const std::string &name) const;
    std::vector<ReusableGroup> reusable_groups() const;
    bool insert_reusable_group(const std::string &id);
    uint32_t add_text_layer(const std::string &text, float u, float v, float w, float h,
                            float rotation, uint32_t rgba, bool symmetry = false, const TextStyle &style = {});
    bool set_layer_text(uint32_t layer_id, const std::string &text);
    bool set_layer_text_style(uint32_t layer_id, const TextStyle &style, uint32_t fill_rgba);
    bool erase_layer_uv_stroke(uint32_t layer_id, float u0, float v0, float u1, float v1, float radius_px,
                               float hardness, float opacity, bool symmetry);
    bool erase_uv_stroke(float u0, float v0, float u1, float v1, float radius_px,
                         float hardness, float opacity, bool symmetry);
    bool begin_edit();
    bool commit_edit();
    bool cancel_edit();
    bool edit_active() const { return edit_active_; }

    // Cross-platform 2026 Livery Store (<user_data_root>/liveries/)
    bool save_current(std::string *out_design_id = nullptr);
    enum class SaveState { Idle, Writing, Saved, Cancelled, Failed };
    bool begin_save_apply(const std::string &title = {});
    bool cancel_save_apply();
    SaveState poll_save_apply();
    float save_progress() const;
    bool save_cancelling() const { return save_job_ && save_job_->cancel.load(); }
    bool saving_apply() const { return save_job_ != nullptr; }
    bool save_draft();
    bool has_draft() const;
    bool source_read_only() const { return source_read_only_; }
    bool recover_draft();
    // Writes unsaved work beside the drafts in the background, for a crash or a closed
    // window. Call every frame; it only starts while `idle`.
    void autosave(uint64_t now_us, bool idle);
    void discard_autosave();
    // Something other than the player is closing the shop: keep unsaved work as a draft.
    bool keep_unsaved_work();
    bool save_as(const std::string &name, bool apply = true);
    bool export_uv_template(const std::string &directory_utf8) const;
    bool import_baked_png(const std::string &path_utf8);
    bool start_external_edit(uint32_t layer_id, const std::string &path_utf8);
    bool accept_external_edit(bool overwrite_conflict = false);
    bool external_edit_conflicts() const;
    bool external_current_preview(uint32_t &width, uint32_t &height, std::vector<uint8_t> &rgba) const;
    bool external_edit_changed() const;
    void stop_external_edit();
    bool load_design(const std::string &car_stem, const std::string &design_id);
    bool delete_design(const std::string &car_stem, const std::string &design_id);
    bool export_png(const std::string &path_utf8, bool with_uv_wireframe = false) const;
    bool import_png(const std::string &path_utf8, const std::string &part = {});
    // Read-only baked network appearance, reduced only to meet the byte budget.
    bool read_network_appearance(uint32_t vehicle_id, int garage_slot, const std::string& car_stem,
                                 std::string& layout, std::vector<uint8_t>& pixels, size_t budget,
                                 uint32_t& width, uint32_t& height, uint32_t& source_width, uint32_t& source_height) const;
    std::string network_layout(const std::string& car_stem) const;
    uint64_t upload_saved_livery_for_car(uint32_t vehicle_id, int garage_slot, const std::string &car_stem);
    // The same saved design as plain pictures, for the menu's 3D car. False: the car wears its stock paint.
    // Rims are the four shared wheel atlases in PaintPart::Rim0.. order, interior the cabins in Interior0.. order. Safe on any thread.
    struct SavedAppearance { PartImage body; std::array<PartImage, 2> bumpers; std::array<PartImage, 4> rims; std::array<PartImage, std::size(kInteriorTextures)> interior; };
    // The painted cars in the Career garage, as the vehicle numbers races know them.
    // They wear their Career design in every seat that has no design of its own.
    struct CareerCar { uint32_t vehicle = 0; int garage_slot = 0; std::string car_stem; };
    static std::vector<CareerCar> career_cars(const std::string &user_root);
    static bool saved_appearance(const std::string &user_root, const std::string &game_root, uint32_t vehicle_id, int garage_slot,
                                 const std::string &car_stem, SavedAppearance &out);
    // The paint another player sent, as read_network_appearance packed it.
    static bool sent_appearance(const std::vector<uint8_t> &bytes, uint32_t width, uint32_t height, const std::string &game_root, SavedAppearance &out);
    bool bind_saved_livery_for_car(uint32_t vehicle_id, int garage_slot,
                                   const std::string &car_stem, uint32_t model_handle);

    // Diagnostics / Audit
    std::string audit_json() const;
    std::string canvas_sha256() const;
    std::string layout_fingerprint() const;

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

    PreviewLighting preview_lighting() const { return preview_lighting_; }
    void set_preview_lighting(PreviewLighting lighting) { preview_lighting_ = lighting; }
    bool daylight_preview() const { return preview_lighting_ == PreviewLighting::Daylight; }
    void set_daylight_preview(bool daylight) { preview_lighting_ = daylight ? PreviewLighting::Daylight : PreviewLighting::Garage; }
    bool has_applied_preview() const { return !applied_preview_rgba_.empty(); }
    bool applied_comparison() const { return applied_comparison_; }
    void set_applied_comparison(bool enabled) { applied_comparison_ = enabled && has_applied_preview(); }
    const std::vector<uint8_t>& applied_preview_rgba() const { return applied_preview_rgba_; }
    uint32_t applied_preview_width() const { return applied_preview_width_; }
    uint32_t applied_preview_height() const { return applied_preview_height_; }
    uint64_t applied_preview_revision() const { return applied_preview_revision_; }
    PaintMaterial applied_preview_material() const { return applied_preview_material_; }
    PaintMaterial preview_material() const { return preview_override_active_ ? material_properties(preview_override_finish_) : base_material(); }

    ToolKind active_tool() const { return active_tool_; }
    void set_active_tool(ToolKind tool) { active_tool_ = tool; }

    CameraPreset active_preset() const { return active_preset_; }
    float model_radius() const { return model_radius_; }
    void set_active_preset(CameraPreset preset) { set_camera_preset(preset, false); }

    FinishKind active_finish() const { return active_finish_; }
    void set_active_finish(FinishKind finish) { active_finish_ = finish; }

    const std::vector<Layer> &layers() const { return layers_; }
    const std::vector<StockPaintInfo> &stock_paints() const { return stock_paints_; }
    const std::string &design_id() const { return design_id_; }
    const std::string &title() const { return title_; }
    const std::string &car_stem() const { return car_stem_; }
    uint32_t vehicle_id() const { return vehicle_id_; }
    int garage_slot() const { return garage_slot_; }
    uint32_t width() const { return width_; }
    uint32_t height() const { return height_; }
    uint32_t livery_id() const { return livery_id_; }
    uint32_t model_handle() const { return model_handle_; }
    const RayHit &last_hit() const { return last_hit_; }
    float pointer_x() const { return pointer_x_; }
    float pointer_y() const { return pointer_y_; }
    const std::vector<uint8_t> &canvas_rgba() const { return canvas_; }
    // The design as it looks right now, and a number that moves whenever that changes.
    uint64_t look_revision() const { return look_revision_; }
    SavedAppearance look(uint32_t widest) const;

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
    std::shared_ptr<RasterImage> make_part_raster(const std::string &part, uint32_t rgba) const;
    std::shared_ptr<RasterImage> make_wear_raster(const WearSettings &settings) const;

    struct UndoSnapshot {
        std::vector<Layer> layers;
        std::unordered_map<uint32_t, std::shared_ptr<const RasterImage>> rasters;
        uint32_t next_layer_id = 1;
        uint32_t width = 0;
        uint32_t height = 0;
        uint32_t color = 0;
        FinishKind finish = FinishKind::Solid;
        PartCoats parts{};
    };
    // Everything the bumper and rim textures depend on.
    struct PartState {
        uint32_t livery = 0, width = 0, height = 0, mesh = 0;
        PartCoats coats;
        std::vector<Layer> art;
        std::vector<std::shared_ptr<const RasterImage>> rasters;
        std::shared_ptr<const RasterImage> factory;
        bool operator==(const PartState &) const = default;
    };
    PartState part_state() const;
    struct Tiles;
    void compose_parts();
    bool draw_bumper(PaintSurface surface, Tiles &dirty);
    std::shared_ptr<const RasterImage> make_blank_bumper(PaintSurface surface, uint32_t w, uint32_t h) const;
    // The layers one picture was last drawn from. Comparing it with the current
    // ones tells which 64 px tiles have to be drawn again.
    struct Artwork {
        std::vector<Layer> layers;
        std::vector<std::shared_ptr<const RasterImage>> rasters;
        std::vector<std::shared_ptr<const projection::Coverage>> coverage;  // surface vinyls only
    };
    Artwork gather_artwork(PaintSurface surface, uint32_t w, uint32_t h, const Artwork *previous);
    static void mark_changes(const Artwork &before, const Artwork &after, const Tiles *strokes, Tiles &dirty);
    // Everything else the body picture depends on; any difference repaints all of it.
    struct BodyBase {
        uint32_t livery = 0, width = 0, height = 0, mesh = 0, preview_rgba = 0;
        FinishKind preview_finish = FinishKind::Solid;
        bool mapped = false, preview = false, preview_finish_only = false;
        PaintMaterial material{};
        std::shared_ptr<const RasterImage> coat, details;
        bool operator==(const BodyBase &) const = default;
    };
    struct BodyPicture { BodyBase base; Artwork art; };
    void draw_body(const Artwork &art, bool mapped, int x0, int y0, int x1, int y1);
    // A bumper without its vinyls, and the vinyls last drawn over it.
    struct BumperPicture {
        uint32_t mesh = 0, width = 0, height = 0;
        PartCoat coat;
        std::shared_ptr<const RasterImage> factory;
        std::array<std::shared_ptr<const RasterImage>, 2> blank;  // plain, and as large as the vinyls need
        std::optional<Artwork> art;
    };
    void run_parallel(size_t count, const std::function<void(size_t)> &body) const;
    template <class Blend>
    void draw_projected_layer(const Layer &layer, const RasterImage *image, const projection::Coverage &coverage,
                              uint8_t *canvas, uint32_t w, uint32_t h,
                              int x0, int y0, int x1, int y1, Blend &&blend) const;

    void rebuild_bvh();
    uint32_t build_bvh_recursive(uint32_t start, uint32_t count);
    void populate_stock_paints();

    UndoSnapshot capture_snapshot() const;
    void record_undo(UndoSnapshot snapshot);
    void push_undo_snapshot();
    Layer *find_layer(uint32_t id);
    bool write_design(const std::string &id, bool apply);
    bool apply_saved_revision(const std::string &id);
    void remember_applied_preview();
    struct SaveJob {
        std::atomic<bool> cancel{false};
        std::atomic<unsigned> step{0};
        std::string id, title;
        std::shared_ptr<Studio> saving;  // what is being written
        PartState parts;
        std::future<bool> worker;
    };
    std::shared_ptr<SaveJob> save_job_;
    std::shared_ptr<SaveJob> save_worker_job_;
    std::shared_ptr<SaveJob> autosave_job_;
    uint64_t change_serial_ = 0, autosaved_serial_ = 0, autosave_due_us_ = 0;
    std::shared_ptr<SaveJob> start_save(const std::string &id, const std::string &title);
    void stop_autosave();
    std::string draft_id() const;
    std::string autosave_id() const { return "_autosave" + draft_id(); }
    std::filesystem::path design_folder(const std::string &id) const;
    PartCoats shown_coats() const;
    void carry_bumpers(const std::optional<PartCoat> &before, bool unpainted_too = true);
    void apply_snapshot(const UndoSnapshot &snap);
    void reset_history();

    std::shared_ptr<RasterImage> ensure_mutable_paint_layer(uint32_t &out_layer_id);
    void paint_dab_into(RasterImage &img, float cx, float cy, uint32_t rgba,
                        float radius_px, float hardness, float opacity,
                        int &dirty_x0, int &dirty_y0, int &dirty_x1, int &dirty_y1, bool erase = false);
    void paint_uv_stroke_internal(RasterImage &img, float u0, float v0, float u1, float v1,
                                  uint32_t rgba, float radius_px, float hardness,
                                  float opacity, bool symmetry,
                                  int &dirty_x0, int &dirty_y0, int &dirty_x1, int &dirty_y1, bool erase = false);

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
    std::string title_ = "Untitled Design";
    bool source_read_only_ = false;
    std::string share_origin_json_;
    bool edit_active_ = false;
    bool edit_changed_ = false;
    bool edit_dirty_before_ = false;
    UndoSnapshot edit_snapshot_{};
    uint32_t external_layer_id_ = 0;
    std::string external_path_;
    std::string external_hash_;
    std::shared_ptr<const RasterImage> external_base_;
    mutable int64_t external_observed_time_ = 0;
    mutable uintmax_t external_observed_size_ = 0;
    mutable bool external_stamp_seen_ = false;
    mutable bool external_stamp_validated_ = false;
    mutable bool external_candidate_changed_ = false;

    std::string user_data_root_override_;
    std::string game_data_root_override_;

    // Canvas & Layers
    uint32_t width_ = kDefaultWidth;
    uint32_t height_ = kDefaultHeight;
    std::vector<uint8_t> canvas_;  // width_ * height_ * 4 (RGBA8)
    std::vector<uint8_t> material_canvas_; // linear RGBA roughness, metalness, clearcoat, effect
    std::vector<uint8_t> baked_material_canvas_; // preserved for flattened-only imported designs
    std::vector<Layer> layers_;
    std::unordered_map<uint32_t, std::shared_ptr<const RasterImage>> layer_rasters_;
    std::unordered_map<std::string, std::shared_ptr<const RasterImage>> decal_cache_;
    uint32_t next_layer_id_ = 1;
    PartCoats part_coats_{};
    std::array<std::shared_ptr<RasterImage>, 2> bumpers_;              // finished front, rear; null = factory
    std::array<std::shared_ptr<RasterImage>, 2> baked_bumpers_;  // preserved for flattened-only imported designs
    std::optional<PartState> composed_parts_;
    std::optional<BodyPicture> composed_body_;
    std::vector<std::shared_ptr<const projection::SharedTexels>> shared_texels_;  // of triangles_ as they were at shared_mesh_
    const projection::SharedTexels *shared_texels(PaintSurface surface, uint32_t w, uint32_t h);
    uint32_t shared_mesh_ = 0;
    struct Sheet;
    std::shared_ptr<Sheet> sheet_;  // the unfolded car, of triangles_ as they were at its mesh
    Sheet &unfolded();
    // Smaller copies of vinyl pictures, so that they do not shimmer where they are drawn small.
    struct Scaled { std::weak_ptr<const RasterImage> source; std::vector<std::shared_ptr<const RasterImage>> levels; };
    std::vector<Scaled> scaled_;
    std::shared_ptr<const RasterImage> sized_for(const std::shared_ptr<const RasterImage> &image, float texels_across);
    std::shared_ptr<const RasterImage> vinyl_raster(const Layer &layer) const;
    std::array<BumperPicture, 2> composed_bumpers_;
    Parallel parallel_;
    int batch_depth_ = 0;
    RepaintCost repaint_cost_;
    bool batch_pending_ = false;
    std::shared_ptr<const RasterImage> factory_paint_;  // the paint job the car itself carries
    uint32_t mesh_revision_ = 0;
    uint64_t look_revision_ = 0;

    // 20-step Undo/Redo ring buffer
    std::array<UndoSnapshot, kMaxUndoSteps> undo_ring_{};
    size_t undo_head_ = 0;
    size_t undo_count_ = 0;
    std::array<UndoSnapshot, kMaxUndoSteps> redo_ring_{};
    size_t redo_head_ = 0;
    size_t redo_count_ = 0;
    std::string last_change_;

    // Mesh & BVH
    std::vector<MeshTriangle> triangles_;
    std::vector<uint32_t> bvh_tri_indices_;
    std::vector<BvhNode> bvh_nodes_;
    float model_center_[3] = {0.0f, 0.5f, 0.0f};
    float paint_middle_ = 0.0f;  // x of the plane mirrored vinyls cross
    float model_radius_ = 2.0f;

    // Orbit Camera
    CameraPreset active_preset_ = CameraPreset::Hero34;
    float cam_yaw_ = 0.62f;
    float cam_pitch_ = 0.26f;
    float cam_dist_ = 5.2f;
    float cam_pan_x_ = 0.0f;
    float cam_pan_y_ = 0.0f;
    std::vector<RoomTriangle> room_;
    float room_reach_ = std::numeric_limits<float>::max();  // how far back the camera can go this way
    float cam_target_yaw_ = 0.62f;
    float cam_target_pitch_ = 0.26f;
    float cam_target_dist_ = 5.2f;
    float cam_target_pan_x_ = 0.0f;
    float cam_target_pan_y_ = 0.0f;
    float cam_fov_deg_ = 48.0f;
    float stage_top_ = 0.0f;
    float stage_bottom_ = 1.0f;

    // Non-destructive hover preview & dirty flag
    bool dirty_ = false;
    bool preview_override_active_ = false;
    bool preview_finish_only_ = false;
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
    PreviewLighting preview_lighting_ = PreviewLighting::Daylight;
    bool applied_comparison_ = false;
    std::vector<uint8_t> applied_preview_rgba_;
    uint32_t applied_preview_width_ = 0, applied_preview_height_ = 0;
    uint64_t applied_preview_revision_ = 0;
    PaintMaterial applied_preview_material_{};

    std::vector<StockPaintInfo> stock_paints_;
    std::vector<uint32_t> compatible_stock_ids_;
    std::shared_ptr<const RasterImage> clean_coat_, clean_coat_scaled_;  // factory rust, for Keep Rust
    std::shared_ptr<const RasterImage> details_, details_scaled_;      // lamps, grilles and vents kept over fresh paint

    mutable bool sha256_dirty_ = true;
    mutable std::string cached_sha256_;
};

}  // namespace paint_studio
