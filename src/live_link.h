#pragma once
#include "battle_driver.h"
#include <cstdint>
#include <string>
#include <vector>

extern "C" {
void live_link_init();
void live_link_pump();
void live_link_shutdown();
}

namespace eod::live_link {

struct GuestOps {
    void (*repair_car)(uint32_t car) = nullptr;
    void (*set_car_pose)(uint32_t car, const float pose_4x3[12]) = nullptr;
    void (*reset_slot_hud)(uint32_t slot) = nullptr;
    bool (*battle_respawn)(uint32_t master, uint32_t slot) = nullptr;
    bool (*ground_snap_y)(float x, float z, float &out_y) = nullptr;
    void (*pause_sim)() = nullptr;
    void (*unpause_sim)() = nullptr;
    void (*pause_audio)() = nullptr;
    void (*resume_audio)() = nullptr;
    void (*set_live_ctrl)(const PieLiveControlUpdate &u) = nullptr;
    std::string (*match_command)(const std::string &json) = nullptr;   // src/match_control.h
    PieLiveControlUpdate (*get_live_ctrl)() = nullptr;
    void (*set_free_cam_pose)(const float pos[3], const float *yaw, const float *pitch) = nullptr;
};

struct PaintBridgeOps {
    bool (*screenshot)(const char *path) = nullptr;
    std::string (*paint_state_json)() = nullptr;
    bool (*paint_open)(uint32_t vehicle_id, int garage_slot, const std::string &car_stem) = nullptr;
    bool (*paint_close)(bool save) = nullptr;
    bool (*paint_camera)(int preset, bool snap, bool has_yaw, float yaw, bool has_pitch, float pitch, bool has_dist, float dist) = nullptr;
    bool (*paint_fill)(uint32_t rgba, const std::string &finish) = nullptr;
    bool (*paint_stroke)(bool screen_space, float x0, float y0, float x1, float y1, float aspect,
                         uint32_t rgba, float radius, float hardness, float opacity, bool symmetry) = nullptr;
    uint32_t (*paint_decal)(const std::string &shape, float u, float v, float w, float h,
                            float rot_deg, uint32_t rgba, bool symmetry) = nullptr;
    bool (*paint_undo)() = nullptr;
    bool (*paint_redo)() = nullptr;
    bool (*paint_save)(std::string *out_design_id) = nullptr;
    bool (*paint_export_png)(const std::string &path, bool wireframe) = nullptr;
    std::string (*paint_perf_json)(bool reset) = nullptr;  // repaint cost since the last reset
    std::string (*paint_verify_json)() = nullptr;          // partial repaints against a full one
};

struct InspectBridgeOps {
    bool (*inspect_click)(int x, int y) = nullptr;
};

struct UiWidgetNode {
    std::string id;
    std::string label;
    std::string role;
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
    bool enabled = true;
    bool selected = false;
};

struct WorldStateSnapshot {
    std::string screen;
    std::string map_name;
    bool career_active = false;
    int32_t career_money = 0;
    uint32_t career_garage_count = 0;
    uint32_t career_current_vehicle_id = 0xFFFFFFFFu;
    bool career_in_eve = false;
    bool overlay_open = false;
    std::string overlay_active_panel;
    bool paint_open = false;
    std::string paint_car_stem;
    uint64_t paint_livery_id = 0;
    std::string paint_camera_preset;
    uint32_t paint_layer_count = 0;
    uint32_t paint_resolution = 0;
    uint32_t player_model_handle = 0;
    bool inspector_active = false;
    bool inspector_capture_requested = false;
    int window_w = 0;
    int window_h = 0;
    float fps = 0.0f;
    std::string renderer_backend;  // "plume_vulkan" | "d3d11" | "software"
    bool tracy_enabled = false;
    float frame_time_ms = 0.0f;
};

using UiTreeFn = bool (*)(std::string &out_screen, std::vector<UiWidgetNode> &out_widgets);

// One held controller state: sticks -1..1 (up and left negative), triggers 0..1.
struct PadStep {
    std::vector<std::string> buttons;  // pad_a, pad_lb, ... as input.tap
    float lx = 0, ly = 0, rx = 0, ry = 0, lt = 0, rt = 0;
    int frames = 1;
    bool unplugged = false;  // the controller is gone for these frames
};

struct WorldBridgeOps {
    bool (*get_world_state)(WorldStateSnapshot &out) = nullptr;
    bool (*input_tap)(const std::string &button, int frames) = nullptr;
    bool (*ui_click)(int x, int y, int button) = nullptr;  // 0=left, 1=right
    bool (*ui_pointer)(int x,int y,int action,int button) = nullptr; // headless hover/drag: move/down/up
    bool (*ui_text)(const std::string& utf8) = nullptr; // headless real text-input events
    bool (*ui_wheel)(float notches) = nullptr;
    bool (*input_pad)(int port, const std::vector<PadStep> &steps) = nullptr;
    bool (*input_key)(const std::string &key, int frames, bool ctrl, bool shift, bool alt) = nullptr;
    bool (*input_idle)() = nullptr;  // every queued tap, key and controller step has played
    void (*tick_inputs)() = nullptr;
    UiTreeFn get_ui_tree = nullptr;
    std::string (*online_state)() = nullptr;  // JSON, src/netplay_report.cpp
    std::string (*online_do)(const std::string &json) = nullptr;  // {"ok","error"}, src/netplay_report.cpp
};

void set_guest_ops(const GuestOps &ops);
GuestOps guest_ops();
void set_paint_bridge_ops(const PaintBridgeOps &ops);
PaintBridgeOps paint_bridge_ops();
void set_inspect_bridge_ops(const InspectBridgeOps &ops);
InspectBridgeOps inspect_bridge_ops();
void set_world_bridge_ops(const WorldBridgeOps &ops);
WorldBridgeOps world_bridge_ops();
void set_ui_tree_provider(UiTreeFn fn);
UiTreeFn ui_tree_provider();
void update_runtime_telemetry(const std::string &renderer_backend, bool tracy_enabled, float frame_time_ms);

// Direct test helpers (safe in standalone tests without EOD_LIVE_PORT or full runtime).
bool start_on_port(uint16_t port);
void stop();
uint16_t bound_port();
bool is_running();

} // namespace eod::live_link
