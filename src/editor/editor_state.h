// Native C++20 In-Engine World Editor state, undo stack, PIE snapshot, and document I/O.
// Spec: docs/CPP20_ARCHITECTURE_SPEC.md "Editor parity checklist".
#pragma once
#include <array>
#include <atomic>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/spatial.h"
#include "core/track_world.h"
#include "editor/editor_open_world.h"

namespace eod::editor {

enum class EditorMode : std::uint8_t {
    Closed = 0,
    HomeHub,
    Editing,
    PlayInEditor,
};

enum class EditorTool : std::uint8_t {
    Select = 0,
    Move,     // G
    Rotate,   // R
    Scale,    // T
    Place,    // P
    Scatter,  // B
    Road,     // Road Spline / ILIN route editing
    Terrain,  // Terrain Sculpt & Surface Paint
    Cutout,   // Cutout Volume OBB editing
    AiNodes,  // Visual AI Road Node Graph
    Arena,    // Placeable Live Ambient Venue Arenas
};

enum class TransformSpace : std::uint8_t {
    World = 0,
    Local,
};

enum class PieLaunchMode : std::uint8_t {
    FreeRoam = 0,
    FromCamera,
    Event,
};

enum class SkyPreset : std::uint8_t {
    TrackDefault = 0,
    ClearDay,
    GoldenSunset,
    AnokaNight,
    OvercastStorm,
    DesertNoon,
    Count
};

struct CameraPose {
    core::Vec3 pos{0.f, 25.f, -40.f};
    float yaw_deg = 0.f;
    float pitch_deg = -20.f;
    float fly_speed = 45.f;
};

struct TransformState {
    core::Vec3 pos{0.f, 0.f, 0.f};
    core::Vec3 rot_hpr{0.f, 0.f, 0.f};
    core::Vec3 scale{1.f, 1.f, 1.f};
};

// Fixed-capacity ring-buffer undo command (zero heap churn on hot edits).
enum class UndoKind : std::uint8_t {
    None = 0,
    Transform,
    Visibility,
    Delete,
    BarrierHeight,
    BulkBarrierHeight,
};

struct UndoCommand {
    UndoKind kind = UndoKind::None;
    std::uint32_t target_index = 0;  // object index or barrier index
    TransformState old_tf{};
    TransformState new_tf{};
    bool old_flag = false;
    bool new_flag = false;
    std::uint32_t old_mask = 0xFFFFFFFFu;
    std::uint32_t new_mask = 0xFFFFFFFFu;
    float old_height = 0.f;
    float new_height = 0.f;
    float bulk_clamp_limit = 0.f;
    char label[64] = {};
};

class UndoStack {
public:
    static constexpr std::size_t kCapacity = 256;

    void clear();
    void push(const UndoCommand& cmd);
    bool can_undo() const { return cursor_ > 0; }
    bool can_redo() const { return cursor_ < count_; }
    std::size_t count() const { return count_; }
    std::size_t cursor() const { return cursor_; }

    bool undo(core::TrackWorld* world, std::vector<float>& barrier_heights, std::string& out_label);
    bool redo(core::TrackWorld* world, std::vector<float>& barrier_heights, std::string& out_label);

    // Indexed oldest (0) to newest (count() - 1).
    const UndoCommand& entry(std::size_t i) const;

private:
    std::array<UndoCommand, kCapacity> ring_{};
    std::size_t base_ = 0;
    std::size_t count_ = 0;
    std::size_t cursor_ = 0;
};

// In-process PIE snapshot: captures hot SoA slices + editor camera + barrier heights.
struct PieSnapshot {
    bool active = false;
    PieLaunchMode launch_mode = PieLaunchMode::FreeRoam;
    std::uint64_t track_generation = 0;
    CameraPose camera{};
    core::HotSnapshot hot{};
    std::vector<float> barrier_heights;
    double enter_ms = 0.0;
};

struct CookedTrackEntry {
    std::string stem;          // e.g. "ANOKA"
    std::string display_name;  // e.g. "Anoka"
    std::filesystem::path path;
    bool is_blank_canvas = false;
};

struct ProjectEntry {
    std::string name;
    std::string track_stem;
    std::filesystem::path path;
    std::uint64_t modified_unix = 0;
};

struct LogEntry {
    std::uint8_t level = 0;  // 0=Info, 1=Warn, 2=Error
    double time_sec = 0.0;
    char text[192] = {};
};

struct OverlapReport {
    std::uint32_t obj_index = assets::kInvalid;
    std::uint32_t collision_tri_count = 0;
    std::uint32_t barrier_count = 0;
    std::uint32_t similar_count = 0;
};

// Immutable payload handed to the Background job lane for 60s atomic autosave.
struct AutosaveSnapshot {
    std::string track_stem;
    std::string project_name;
    std::uint32_t event_template_idx = 0;
    std::uint32_t vehicle_idx = 0;
    int ai_count = 6;
    SkyPreset sky = SkyPreset::TrackDefault;
    CameraPose camera{};
    struct ObjEdit {
        std::uint32_t index;
        core::Vec3 pos;
        core::Vec3 rot_hpr;
        core::Vec3 scale;
        std::uint32_t vis_mask;
        std::uint8_t flags;
    };
    std::vector<ObjEdit> edits;
    std::vector<std::pair<std::uint32_t, float>> barrier_overrides;
};

struct EditorState {
    EditorMode mode = EditorMode::Closed;
    EditorTool tool = EditorTool::Select;
    TransformSpace space = TransformSpace::World;

    // Layout & drawers
    bool drawers_collapsed = false;
    bool bottom_drawer_open = false;
    bool show_profiler_hud = false;
    int hub_nav = 0;           // 0=Home, 1=New Project, 2=My Projects
    int explorer_tab = 0;      // 0=Tree, 1=Models, 2=Track, 3=Layers, 4=Spawns
    int bottom_tab = 0;        // 0=Output Log, 1=Undo History, 2=Profiler
    int active_hotbar_slot = 0;

    // Snapping & toolbar settings
    bool snap_grid = true;
    float grid_size_m = 1.0f;
    bool snap_angle = true;
    float angle_snap_deg = 15.0f;
    bool walls_noclip = false;
    float sky_wall_clamp_m = 3.0f;

    int selected_event_template = 0;
    int selected_vehicle = 0;
    int ai_opponent_count = 6;
    SkyPreset sky_preset = SkyPreset::TrackDefault;

    // Track & selection
    std::string active_track_stem;
    std::uint64_t synced_track_generation = 0;
    std::uint32_t selected_object = assets::kInvalid;
    std::uint32_t selected_model = assets::kInvalid;
    std::uint32_t selected_barrier = assets::kInvalid;
    std::vector<std::uint32_t> multi_selection;
    std::vector<float> barrier_heights;
    OverlapReport last_overlap{};

    // Project / document state
    std::string project_name = "Untitled";
    std::filesystem::path project_path;
    bool dirty = false;
    bool has_recovery_autosave = false;
    std::filesystem::path recovery_autosave_path;

    // Search / filter buffers
    char tree_search[128] = {};
    char model_search[128] = {};
    bool models_only_placed = false;
    bool models_show_cars = false;

    // Camera, Undo, PIE
    CameraPose camera{};
    UndoStack undo;
    PieSnapshot pie;

    // Discovered tracks & projects
    std::vector<CookedTrackEntry> cooked_tracks;
    std::vector<ProjectEntry> recent_projects;
    bool catalog_scanned = false;

    // Autosave timer (60 seconds)
    std::uint64_t last_autosave_ns = 0;
    std::atomic<bool> autosave_in_flight{false};
    std::uint64_t boot_ns = 0;

    // Fixed ring output log
    static constexpr std::size_t kLogCapacity = 256;
    std::array<LogEntry, kLogCapacity> logs{};
    std::size_t log_head = 0;
    std::size_t log_count = 0;

    // Active Vec3 drag undo capture
    bool dragging_transform = false;
    std::uint32_t drag_obj = assets::kInvalid;
    TransformState drag_start_tf{};

    // Frame timing for top bar
    float fps_smoothed = 60.f;
    float frame_ms_smoothed = 16.6f;

    // Layer visibility toggles
    bool layer_show_props = true;
    bool layer_show_collision = false;
    bool layer_show_barriers = true;
    bool layer_show_routes = true;
    bool layer_show_markers = true;
    bool layer_show_open_world = true;
    bool layer_show_ai_graph = true;

    // Open-World Layout, Spline, Terrain, Scatter, AI & Arena document state
    OpenWorldDoc open_world{};

    // 3D Viewport interaction state
    bool viewport_rmb_dragging = false;
    bool viewport_mmb_dragging = false;
    bool viewport_lmb_down = false;
    float viewport_lmb_down_x = 0.f;
    float viewport_lmb_down_y = 0.f;
    bool preserve_camera_on_load = false;
};

// Singleton editor state accessor (UI / main thread).
EditorState& state();

// Mutable active TrackWorld pointer (single writer on UI thread), synced when track generation changes.
core::TrackWorld* sync_active_world();

// Logging into the editor's Output Log ring buffer.
void log_msg(std::uint8_t level, const char* fmt, ...);

// Catalog scanning: cooked tracks from eod::engine::cooked_dir()/tracks + recent .eodworld.json projects.
void scan_catalogs();
std::filesystem::path editor_projects_dir();
std::filesystem::path default_autosave_path();

// Track & project lifecycle.
void open_track_in_editor(std::string_view stem, std::string_view project_name = {});
void open_eodtrack_file(const std::filesystem::path& eodtrack_path);
std::optional<std::filesystem::path> browse_eodtrack_file();
bool save_project_json(const std::filesystem::path& path);
bool load_project_json(const std::filesystem::path& path);
void tick_autosave();
void dismiss_recovery_autosave();

// In-process PIE snapshot & restore (O(N) memcpy on hot SoA slices).
bool enter_pie(PieLaunchMode mode);
void exit_pie();

// Spatial queries backed by eod::core + eod::engine::frame_arena().
bool pick_object_at_ray(core::Vec3 origin, core::Vec3 dir, float tmax, core::RayHit& out_hit);
std::optional<float> query_ground_height(float x, float z, float from_y = FLT_MAX);
void snap_selected_to_ground();
void select_similar_objects();
void refresh_selected_overlap();

// SOBL barrier operations.
void clamp_sky_walls(float max_height_m);
void flatten_all_barriers();
void log_tallest_barriers();

}  // namespace eod::editor
