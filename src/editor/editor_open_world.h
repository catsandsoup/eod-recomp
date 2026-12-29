// Native C++20 Open-World Layout, 3D Road Spline, Terrain Sculpt/Paint, Forge Asset Brush,
// AI Node Graph, Ambient Venue Arena, and 1-Click In-Process Re-Cook support for eod_editor.
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include "core/spatial.h"

namespace eod::editor {

struct OwCutoutVolume {
    core::Vec3 center{0.f, 0.f, 0.f};
    core::Vec3 half_extents{18.f, 12.f, 18.f};
    float yaw_deg = 0.f;
};

struct OwRegion {
    int region_id = 1;
    std::string name;
    core::Vec3 translation{0.f, 0.f, 0.f};
    float yaw_deg = 0.f;
    bool relight_daytime = false;
    float trim_padding_m = 0.f;
    bool has_portal = false;
    core::Vec3 portal_pos{0.f, 0.f, 0.f};
    core::Vec3 portal_tangent{0.f, 0.f, 1.f};
    float portal_width = 22.f;
    float approx_radius_m = 320.f;
    bool overlapping = false;
    std::vector<OwCutoutVolume> cutouts;
};

struct OwSplinePoint {
    core::Vec3 pos{0.f, 0.f, 0.f};
    float width = 28.f;
    float bank_deg = 0.f;
};

struct OwHighwaySpline {
    std::string name;
    std::string kind = "state";          // interstate | state | connector | dirt
    std::string material = "tarmac_hwy"; // tarmac_hwy | tarmac_rural | dirt | concrete
    std::string guardrail = "auto";      // auto | w_beam | jersey | none
    float shoulder_width = 5.f;
    bool closed = false;
    std::vector<OwSplinePoint> points;
};

struct OwCustomProp {
    std::string category = "barrels";           // barriers | haybales | tires | barrels | trees | barns | trailers | billboards | ramps
    std::string collision_class = "smashable";  // solid | smashable | visual_only
    core::Vec3 pos{0.f, 0.f, 0.f};
    float yaw_deg = 0.f;
    float scale = 1.f;
    bool ground_snap = true;
};

struct OwAmbientArena {
    std::string name = "Afton Figure-8";
    std::string event_kind = "figure8_jump";  // figure8_jump | suicide_race | oval | demolition | cruise
    std::string roster = "random_retail";     // random_retail | muscle | bangers | buses
    core::Vec3 center{0.f, 0.f, 0.f};
    float radius_m = 95.f;
    int car_count = 16;
    bool non_hostile = true;
};

struct OwCustomAiNode {
    core::Vec3 pos{0.f, 0.f, 0.f};
    float speed_mps = 32.f;
    float width_m = 14.f;
    std::string tag = "CRUISE";  // PAVED | DIRT | CRUISE | RACE | VENUE_LOOP
    bool one_way = false;
    bool jump_hint = false;
    bool offroad_shortcut = false;
    std::vector<int> links;
};

struct OwPortalSocket {
    std::string region_name;
    std::string label;
    core::Vec3 center{0.f, 0.f, 0.f};
    core::Vec3 left_xyz{0.f, 0.f, 0.f};
    core::Vec3 right_xyz{0.f, 0.f, 0.f};
    core::Vec3 tangent{0.f, 0.f, 1.f};
    float width = 22.f;
};

struct OwSpawnCluster {
    std::string name = "Spawn Cluster";
    std::string mode_tag = "free_roam";  // free_roam | drag | stunts | arena
    core::Vec3 center{0.f, 0.f, 0.f};
    float yaw_deg = 0.f;
    int slot_count = 16;
    float ghost_sec = 4.f;
};

struct OwTrigger {
    std::string name = "Trigger";
    std::string kind = "checkpoint";  // checkpoint | finish_gate | jump_zone | drift_zone | repair_pad | speed_trap | oob_reset
    core::Vec3 pos{0.f, 0.f, 0.f};
    core::Vec3 half_extents{12.f, 6.f, 12.f};
    float yaw_deg = 0.f;
};

struct OwPrefab {
    std::string name;
    std::vector<OwCustomProp> items;  // positions stored relative to prefab origin
};

struct OwAiBehaviorLayer {
    std::string zone_name = "County Highways";
    std::string behavior = "highway_cruiser";  // highway_cruiser | street_racer | venue_arena | parked_meet
    std::string roster = "random";             // random | muscle | bangers | buses_mix
    float aggression = 0.25f;
    float rubber_band = 0.0f;
    float speed_mult = 1.0f;
    bool hostile_demo = false;
};

struct OwLayerFlags {
    bool locked = false;
    bool hidden = false;
};

struct OwLayerState {
    OwLayerFlags terrain{};
    OwLayerFlags roads{};
    OwLayerFlags props{};
    OwLayerFlags ai_nodes{};
    OwLayerFlags collision{};
};

struct OwIssuePin {
    std::uint32_t id = 0;
    std::string severity = "warn";   // error | warn | info
    std::string category = "seam";   // blue_void | seam | guardrail | clearance | floating_prop | collision | ai | grip
    std::string message;
    core::Vec3 pos{0.f, 0.f, 0.f};
    bool resolved = false;
};

struct OwDryRunPreview {
    bool active = false;
    std::string summary;
    std::vector<core::Vec3> highlight_points;
    std::vector<std::pair<core::Vec3, core::Vec3>> highlight_segments;
};

enum class TerrainBrushMode : std::uint8_t {
    Raise = 0,
    Lower,
    Smooth,
    Flatten,
    ConformToRoads,
    SurfacePaint,
    Plateau,
    RampToHeight,
    Noise,
};

struct OwTerrainDelta {
    static constexpr std::uint32_t kGridN = 240;
    float extent_m = 5000.f;
    bool initialized = false;
    bool dirty = false;
    std::vector<float> height_delta;      // (kGridN + 1)^2
    std::vector<std::uint8_t> surf_paint; // kGridN^2 (0xFF=auto, 5=Grass, 2=Dirt, 14=Rock, 0=Asphalt)

    void ensure_init(float extent = 5000.f);
    bool load_from(const std::filesystem::path& path);
    bool save_to(const std::filesystem::path& path) const;
    void apply_brush(TerrainBrushMode mode, float wx, float wz, float radius_m, float strength,
                     float flatten_target_y, std::uint8_t paint_surface_id);
    float sample_delta(float wx, float wz) const;
};

struct OwAuditReport {
    bool ran = false;
    bool passed = false;
    std::uint32_t void_gaps = 0;
    std::uint32_t terrain_clips = 0;
    std::uint32_t portal_snaps = 0;
    std::uint32_t spawns = 0;
    std::uint32_t spawns_missed = 0;
    std::uint32_t overlapping_regions = 0;
    std::uint32_t steep_segments = 0;
    float worst_seam_step_m = 0.f;
    float max_grade_pct = 0.f;
    double cook_ms = 0.0;
    std::string sha256;
    std::string summary;
};

struct OpenWorldDoc {
    bool active = false;
    std::filesystem::path layout_path;
    std::string world_name = "REDWOOD_COUNTY";
    std::string layout_mode = "multi_highway";
    float valley_floor_y = -114.f;
    float fog_start_m = 450.f;
    float fog_end_m = 2800.f;
    bool dirty = false;

    std::vector<OwRegion> regions;
    std::vector<OwHighwaySpline> highways;
    std::vector<OwCustomProp> custom_props;
    std::vector<OwAmbientArena> ambient_arenas;
    std::vector<OwCustomAiNode> custom_ai_nodes;
    std::vector<OwSpawnCluster> spawn_clusters;
    std::vector<OwTrigger> triggers;
    std::vector<OwPrefab> prefabs;
    std::vector<OwAiBehaviorLayer> ai_behaviors;
    OwLayerState layers;
    std::vector<OwIssuePin> issue_pins;
    std::uint32_t next_pin_id = 1;
    OwDryRunPreview dry_run_preview;
    OwTerrainDelta terrain;
    OwAuditReport last_audit;

    // Grouped Undo/Redo transaction stack for OpenWorldDoc (1 entry per single or batch edit)
    struct Transaction {
        std::string label;
        std::string before_json;
        std::string after_json;
        bool has_terrain = false;
        std::vector<float> before_height;
        std::vector<std::uint8_t> before_surf;
        std::vector<float> after_height;
        std::vector<std::uint8_t> after_surf;
    };
    std::vector<Transaction> tx_undo;
    std::size_t tx_cursor = 0;

    // Selection state for Open-World mode
    int selected_region = -1;
    int selected_cutout = -1;
    int selected_highway = -1;
    int selected_spline_pt = -1;
    int selected_prop = -1;
    int selected_arena = -1;
    int selected_ai_node = -1;

    // Terrain brush parameters
    TerrainBrushMode terrain_brush = TerrainBrushMode::Raise;
    float brush_radius_m = 65.f;
    float brush_strength = 2.5f;
    float flatten_target_y = 10.f;
    std::uint8_t paint_surface_id = 2;  // 5=Grass, 2=Dirt/Sand, 14=Rock, 0=Asphalt

    // Forge Asset Palette & Smart Scatter Brush parameters
    int prop_category_idx = 4;        // default: Trees
    int prop_collision_idx = 1;       // 0=SOLID, 1=SMASHABLE, 2=VISUAL_ONLY
    float scatter_radius_m = 55.f;
    float scatter_spacing_m = 16.f;
    float scatter_scale_jitter = 0.20f;
    bool scatter_exclude_roads = true;
    std::uint64_t scatter_rng = 0xE0DF046E12345678ULL;
};

// Locate default open_world_layout.json in repo/app config paths.
std::filesystem::path default_open_world_layout_path();

// Load an existing open_world_layout.json (+ optional terrain_delta.bin) into OpenWorldDoc.
bool load_open_world_layout(OpenWorldDoc& doc, const std::filesystem::path& path, std::string& out_err);

// Save OpenWorldDoc back to layout_json (preserving untouched sections like connectors/spawns) + terrain_delta.bin.
bool save_open_world_layout(const OpenWorldDoc& doc, const std::filesystem::path& path, std::string& out_err);

// Create a brand new blank 5 km / 10 km / custom terrain template project.
bool create_blank_open_world_template(OpenWorldDoc& doc, const std::filesystem::path& out_layout_path,
                                      const std::string& world_name, float size_km, std::string& out_err);

// Recompute region overlap flags & road spline grade statistics.
void refresh_open_world_diagnostics(OpenWorldDoc& doc);

// Check if (wx, wz) lies on any highway spline corridor (used for road asphalt exclusion in scatter brush).
bool point_on_road_corridor(const OpenWorldDoc& doc, float wx, float wz, float extra_margin_m = 4.f);

// Find nearest portal socket within max_dist_m for Road Spline magnet-snap.
bool find_nearest_portal_snap(const OpenWorldDoc& doc, float wx, float wz, float max_dist_m,
                              core::Vec3& out_pos, float& out_width, std::string& out_label);

// Conform terrain height delta smoothly along all highway splines.
void conform_terrain_to_roads(OpenWorldDoc& doc);

// Scatter props using Poisson-like spacing inside (wx, wz, radius), honoring road exclusion.
int scatter_props_at(OpenWorldDoc& doc, float wx, float wz);

// 1-Click In-Process Re-Cook: saves layout + terrain_delta.bin, runs nk::build_open_world(),
// updates last_audit, and hot-reloads OPEN_WORLD in eod::engine!
bool recook_open_world(OpenWorldDoc& doc, bool enter_pie_after = false);

// Auto-cook helper: checks if open_world_layout.json SHA changed since last cook and re-cooks if needed.
bool autocook_open_world_if_stale(const std::filesystem::path& layout_path, std::string& out_msg);

// Deterministic JSON serialization for byte-identical Undo/Redo & atomic saves (strips issue_pins).
std::string serialize_open_world_layout_json(const OpenWorldDoc& doc, const std::filesystem::path& base_path_for_merge = {});
bool apply_open_world_layout_json(OpenWorldDoc& doc, const std::string& json_text, std::string& out_err);

// Grouped Undo/Redo transactions (1 named Undo entry per single or batch edit).
void commit_open_world_transaction(OpenWorldDoc& doc, const std::string& label,
                                   std::string before_json, bool capture_terrain,
                                   std::vector<float> before_height = {},
                                   std::vector<std::uint8_t> before_surf = {});
bool undo_open_world_transaction(OpenWorldDoc& doc, std::string& out_label);
bool redo_open_world_transaction(OpenWorldDoc& doc, std::string& out_label);

// Extract real portal sockets (left_xyz, right_xyz, width, tangent) across all regions.
std::vector<OwPortalSocket> extract_portal_sockets(const OpenWorldDoc& doc);

// Road junction merge (T_JUNCTION | Y_INTERCHANGE | ROUNDABOUT | OVERPASS).
bool merge_road_junction(OpenWorldDoc& doc, int spline_a, int spline_b, const std::string& mode, std::string& out_err);

// Projectile-motion stunt ramp solver for sedan | truck | bus at target speed (mph).
struct StuntSolution {
    bool feasible = false;
    float gap_m = 0.f;
    float delta_y_m = 0.f;
    float speed_mps = 0.f;
    float launch_angle_deg = 22.f;
    float ramp_height_m = 4.f;
    float ramp_length_m = 16.f;
    float runup_length_m = 60.f;
    float landing_downslope_deg = 18.f;
    float apex_height_m = 0.f;
    float airtime_sec = 0.f;
    std::string note;
};
StuntSolution solve_stunt_jump(core::Vec3 launch_pos, core::Vec3 landing_pos,
                               const std::string& vehicle_preset, float target_speed_mph);

// Strict legal/export hygiene check: rejects retail .TRK/.CAR/.RES/.ISO/SLUS_209.10 paths.
bool is_forbidden_retail_path(const std::filesystem::path& p);

}  // namespace eod::editor
