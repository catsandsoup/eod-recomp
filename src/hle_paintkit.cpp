// hle_paintkit.cpp - Native C++20 Paint Studio hijack, Career livery binder,
// and Live-Link world/input/UI bridge registrar.
// Replaces legacy PS2 Paintkit (f_002D5760) completely with paint_studio::Studio's
// modal loop, zero legacy pkit_*.lyt / MenuRun / Pant / ^paint1..4.tex execution,
// and binds saved 2K/4K/8K liveries onto Career cars via liveries/garage_bindings.json.
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "career_upgrades.h"
#include "core/cpu.h"
#include "core/engine.h"
#include "core/log.h"
#include "core/memory.h"
#include "funcs.h"
#include "gs/gs.h"
#include "hle_showroom.h"
#include "live_link.h"
#include "paint_studio.h"
#include "platform/platform.h"
#include "render/visual_inspector.h"
#include "session_start.h"
#include "ui/overlay.h"
#include "vfs/custom_map.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

extern "C" {
void f_002D5760_orig(void);
void f_0034E8D0_orig(void);
void f_002E2EC8(void);  // CareerGetActiveGarageSlot() -> slot index
void f_002E2EB8(void);  // CareerClearActiveGarageSlotValid()
void f_002E2F00(void);  // CareerSetHubExitFlag(int)
void f_0035C3F8(void);  // FrameWaitVblank
void f_00176710(void);  // RequestPhysicsPause(0)
void f_001766F8(void);  // RequestPhysicsUnpause(0)

// Real 3D frame render pass (mirrors gen/rec_102.c:6726-6735 without MenuRun / Homebase UI)
void f_003698E0(void);  // -> f_0020EEC0 (frame timing update)
void f_0034D5C0(void);  // begin render frame
void f_003698A8(void);  // f_001D41B0(0x1F, 0, 0) + f_0020F168(1, 0) -> ViewportRenderFinish
void f_0034FC78(void);  // end render frame

// Minimal Homebase 3D scene bootstrap & teardown (gen/rec_102.c:5998-6093)
// Used only when f_003694D0 already tore down the scene before CareerRun called f_002D5760.
void f_0036A170(void);  // CareerGetHomebaseEveId()
void f_00125558(void);  // EveGetInfo(eve)
void f_002E2318(void);  // CareerLoadGarageCarHandle(slot)
void f_00210E50(void);  // DAVMapInit(davmap)
void f_002A3478(void);  // SessionDescInit(davmap + 0x3C30)
void f_0036A0C0(void);  // HomebasePopulateDAVMap(davmap, eve)
void f_003698E8(void);  // HomebaseBuildMenu(menu_list) (no MenuRun)
void f_0011F9E8(void);  // EventSetup(davmap, menu_list, 2, 0)
void f_00120650(void);  // EventSetupSelectInitial(davmap, menu_list)
void f_00369B68(void);  // HomebaseApplyModeFlags(mode)
void f_0023CF80(void);
void f_00237760(void);
void f_0020E7B0(void);  // WorldSceneInit(davmap)
void f_002CE158(void);
void f_0026A728(void);
void f_00175648(void);  // WorldSetModeFlags(0x5200, 0)
// Teardown
void f_00369868(void);
void f_0026A760(void);
void f_002CE150(void);
void f_0020EAF8(void);  // WorldSceneShutdown(davmap)
void f_002D5CF0(void);
void f_00211590(void);
void f_00237750(void);
void f_00120F58(void);  // EventCleanup(davmap)
void f_002E2B50(void);
void f_0011FEE8(void);  // EventTeardown(davmap, menu_list, 0)
void f_002E4220(void);
void f_002E23A8(void);  // CareerUnloadGarageCarHandle()
}

namespace {

constexpr uint32_t kPaintkitActive    = 0x003D8198u;  // non-zero while Paint Studio is active (4:3 pillarbox skip)
constexpr uint32_t kCurrentVehicleId  = 0x003D81C4u;  // Career Paint Shop requested vehicle_id (0xFFFFFFFF = none)
constexpr uint32_t kCDBupgrPtr        = 0x003D9398u;  // pointer to eod::CDBupgr
constexpr uint32_t kCareerAbortFlag   = 0x003D93A8u;  // Career hub exit flag set by f_002E2F00(1)
constexpr uint32_t kHomebaseRunning   = 0x003E5A00u;  // cleared by f_003694D0 teardown
constexpr uint32_t kSweenyReopenFlag  = 0x003E5C34u;  // Sweeny's Garage auto-reopen flag (gen/rec_106.c:3243,3285)
constexpr uint32_t kHubExitPending    = 0x004AAFCCu;  // set to 1 by f_002E2F00
constexpr uint32_t kViewportCount     = 0x003D1A74u;  // active 3D viewport count
constexpr uint32_t kViewportArrayPtr  = 0x00495C48u;  // pointer to viewport array (vp0 camera ctx at +0x04)
constexpr uint32_t kVehicleTable      = 0x003CBEE4u;  // pointer to 0x54-byte vehicle records
constexpr uint32_t kVehicleCount      = 0x00439704u;  // vehicle count
constexpr uint32_t kVehicleStride     = 0x54u;
constexpr uint32_t kCarMgrPtrAddr     = 0x00495D80u;
constexpr uint32_t kMaxGarageSlots    = 16u;

inline bool sane(uint32_t addr, uint32_t span) {
    return g_ram && addr != 0 && !(addr & 3u) && span <= EE_RAM_SIZE && addr <= EE_RAM_SIZE - span;
}

inline bool has_live_scene() {
    if (!g_ram) return false;
    const uint32_t vp_base = ee_r32(kViewportArrayPtr);
    const uint32_t vp_count = ee_r32(kViewportCount);
    const uint32_t mgr_ptr = ee_r32(kCarMgrPtrAddr);
    return vp_base != 0u && vp_count > 0u && sane(vp_base + 4u, sizeof(RenderCameraContext)) &&
           sane(mgr_ptr, sizeof(CarMgrTable));
}

uint32_t guest_call(void (*fn)(void), uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0) {
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = a0;
    g_ee.r[5].ud[0] = a1;
    g_ee.r[6].ud[0] = a2;
    g_ee.r[7].ud[0] = a3;
    g_ee.r[31].ud[0] = 0;
    fn();
    const uint32_t v0 = g_ee.r[2].uw[0];
    g_ee = saved;
    return v0;
}

std::string read_guest_string(uint32_t addr, size_t max_len = 40) {
    std::string out;
    while (g_ram && addr && addr < EE_RAM_SIZE && out.size() < max_len) {
        const char c = static_cast<char>(ee_r8(addr++));
        if (!c) break;
        out.push_back(c);
    }
    return out;
}

std::string resolve_car_stem(uint32_t vehicle_id) {
    for (const auto &v : session_catalog::vehicles()) {
        if (v.number == vehicle_id && !v.name.empty()) {
            return v.name;
        }
    }
    if (g_ram) {
        const uint32_t table = ee_r32(kVehicleTable);
        const uint32_t count = ee_r32(kVehicleCount);
        if (table && count > 0 && count <= 4096u && sane(table, count * kVehicleStride)) {
            for (uint32_t i = 0; i < count; ++i) {
                const uint32_t rec = table + i * kVehicleStride;
                if (ee_r32(rec + 4u) == vehicle_id) {
                    std::string stem = read_guest_string(rec + 8u, 32u);
                    if (!stem.empty()) return stem;
                }
            }
        }
    }
    return "car_" + std::to_string(vehicle_id);
}

uint32_t resolve_model_handle(uint32_t vehicle_id) {
    if (!g_ram) return vehicle_id;
    const uint32_t mgr_ptr = ee_r32(kCarMgrPtrAddr);
    if (sane(mgr_ptr, sizeof(CarMgrTable))) {
        const auto *mgr = reinterpret_cast<const CarMgrTable *>(ee_ptr(mgr_ptr));
        for (uint32_t i = 0; i < battle_layout::kMaxCars; ++i) {
            const auto &actor = mgr->actors[i];
            if (!actor.active) continue;
            if (static_cast<uint32_t>(actor.vehicle_id) == vehicle_id && actor.visual_car_ptr != 0) {
                return actor.visual_car_ptr;
            }
        }
        if (mgr->actors[0].active && mgr->actors[0].visual_car_ptr != 0) {
            return mgr->actors[0].visual_car_ptr;
        }
        for (uint32_t i = 0; i < battle_layout::kMaxCars; ++i) {
            if (mgr->actors[i].active && mgr->actors[i].visual_car_ptr != 0) {
                return mgr->actors[i].visual_car_ptr;
            }
        }
    }
    return vehicle_id;
}

int resolve_garage_slot(uint32_t vehicle_id) {
    const uint32_t active = guest_call(f_002E2EC8);
    if (active < kMaxGarageSlots) {
        if (const eod::CDBGarageSlot *s = eod::Garage_GetSlot(active); s && s->vehicle_id == vehicle_id) {
            return static_cast<int>(active);
        }
    }
    const uint32_t count = std::min(eod::Garage_GetCarCount(), kMaxGarageSlots);
    for (uint32_t i = 0; i < count; ++i) {
        if (const eod::CDBGarageSlot *s = eod::Garage_GetSlot(i); s && s->vehicle_id == vehicle_id) {
            return static_cast<int>(i);
        }
    }
    return (active < kMaxGarageSlots) ? static_cast<int>(active) : 0;
}

void render_paint_studio_3d_frame() {
    const uint32_t vp_base = ee_r32(kViewportArrayPtr);
    if (sane(vp_base + 4u, sizeof(RenderCameraContext))) {
        showroom_inject_camera_orbit(vp_base + 4u, 0u);
    }
    guest_call(f_003698E0, 0u);
    guest_call(f_0034D5C0, 0u);
    if (sane(vp_base + 4u, sizeof(RenderCameraContext))) {
        showroom_inject_camera_orbit(vp_base + 4u, 0u);
    }
    guest_call(f_003698A8, 0u);
    guest_call(f_0034FC78, 0u);
}

// ---- Live-Link synthetic input & FPS tracker --------------------------------------
struct PendingKeyRelease {
    int vk = 0;
    int remaining_frames = 0;
    bool post_win32_msg = false;
};

struct PendingMouseRelease {
    int button = 0;  // 0=LMB, 1=RMB
    int remaining_frames = 0;
};

std::mutex g_input_mu;
std::vector<PendingKeyRelease> g_pending_keys;
std::vector<PendingMouseRelease> g_pending_mouse;

uint64_t g_fps_last_us = 0;
uint64_t g_fps_last_frames = 0;
float g_fps_current = 0.0f;

void update_fps_sample() {
    const uint64_t now_us = platform_time_us();
    const uint64_t frames = gs_drawn_frames();
    if (g_fps_last_us == 0) {
        g_fps_last_us = now_us;
        g_fps_last_frames = frames;
        return;
    }
    const uint64_t elapsed_us = now_us - g_fps_last_us;
    if (elapsed_us >= 250000u) {
        const uint64_t df = (frames >= g_fps_last_frames) ? (frames - g_fps_last_frames) : 0u;
        g_fps_current = static_cast<float>(static_cast<double>(df) * 1e6 / static_cast<double>(elapsed_us));
        g_fps_last_us = now_us;
        g_fps_last_frames = frames;
    }
}

bool map_button_to_vk(const std::string &button, int &out_vk) {
    if (button == "cross" || button == "enter" || button == "start") { out_vk = 0x0D; return true; }  // VK_RETURN
    if (button == "circle" || button == "esc") { out_vk = 0x1B; return true; }                       // VK_ESCAPE
    if (button == "triangle") { out_vk = 'T'; return true; }
    if (button == "square") { out_vk = 0x20; return true; }                                          // VK_SPACE
    if (button == "up") { out_vk = 0x26; return true; }                                              // VK_UP
    if (button == "down") { out_vk = 0x28; return true; }                                            // VK_DOWN
    if (button == "left") { out_vk = 0x25; return true; }                                            // VK_LEFT
    if (button == "right") { out_vk = 0x27; return true; }                                           // VK_RIGHT
    if (button == "select") { out_vk = 0x09; return true; }                                          // VK_TAB
    if (button == "l1") { out_vk = 'Q'; return true; }
    if (button == "r1") { out_vk = 'E'; return true; }
    if (button == "f9") { out_vk = 0x78; return true; }                                              // VK_F9
    return false;
}

void tick_live_link_inputs() {
    update_fps_sample();
    std::vector<PendingKeyRelease> release_keys;
    std::vector<PendingMouseRelease> release_mouse;
    {
        std::lock_guard<std::mutex> lk(g_input_mu);
        for (auto it = g_pending_keys.begin(); it != g_pending_keys.end();) {
            if (--it->remaining_frames <= 0) {
                release_keys.push_back(*it);
                it = g_pending_keys.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = g_pending_mouse.begin(); it != g_pending_mouse.end();) {
            if (--it->remaining_frames <= 0) {
                release_mouse.push_back(*it);
                it = g_pending_mouse.erase(it);
            } else {
                ++it;
            }
        }
    }
    for (const auto &k : release_keys) {
        overlay_key(k.vk, false);
#ifdef _WIN32
        if (k.post_win32_msg) {
            if (HWND hwnd = static_cast<HWND>(platform_native_window())) {
                PostMessageA(hwnd, WM_KEYUP, static_cast<WPARAM>(k.vk), 0);
            }
        }
#endif
    }
    for (const auto &m : release_mouse) {
        overlay_mouse_button_ex(m.button, false);
    }
}

bool fill_world_state(eod::live_link::WorldStateSnapshot &out) {
    update_fps_sample();
    const auto &studio = paint_studio::Studio::instance();
    const bool ov_open = overlay_menu_open();
    const EEStateKind ee_state = session_ee_state();
    const bool in_eve = session_in_career_eve();
    const uint32_t sweeny_flag = g_ram ? ee_r32(kSweenyReopenFlag) : 0u;
    const uint32_t pause_flag = g_ram ? ee_r32(0x003CDAC4u) : 0u;
    const uint32_t cdb_addr = g_ram ? ee_r32(kCDBupgrPtr) : 0u;

    out.paint_open = studio.is_open();
    out.paint_car_stem = studio.car_stem();
    out.paint_livery_id = studio.livery_id();
    out.paint_camera_preset = paint_studio::camera_preset_name(studio.active_preset());
    out.paint_layer_count = static_cast<uint32_t>(studio.layers().size());
    out.paint_resolution = studio.width();

    out.overlay_open = ov_open;
    if (out.paint_open) out.overlay_active_panel = "paint_studio";
    else if (visual_inspector::is_active()) out.overlay_active_panel = "inspector";
    else if (ov_open) out.overlay_active_panel = "unified_hub";
    else out.overlay_active_panel = "none";

    out.career_active = (ee_state == EEStateKind::CareerHub ||
                         ee_state == EEStateKind::CareerRoam ||
                         ee_state == EEStateKind::CareerEve ||
                         (cdb_addr != 0u && g_ram && ee_r32(0x003CF19Cu) == 0x08000226u));
    out.career_money = (sane(cdb_addr, sizeof(eod::CDBupgr)))
                           ? reinterpret_cast<const eod::CDBupgr *>(ee_ptr(cdb_addr))->money
                           : 0;
    out.career_garage_count = eod::Garage_GetCarCount();
    const uint32_t cur_vid = g_ram ? ee_r32(kCurrentVehicleId) : 0xFFFFFFFFu;
    if (cur_vid != 0xFFFFFFFFu) {
        out.career_current_vehicle_id = cur_vid;
    } else if (const eod::CDBGarageSlot *s = eod::Garage_GetSlot(eod::Garage_GetActiveCarIndex())) {
        out.career_current_vehicle_id = s->vehicle_id;
    } else {
        out.career_current_vehicle_id = 0xFFFFFFFFu;
    }
    out.career_in_eve = in_eve;

    out.player_model_handle = resolve_model_handle(out.career_current_vehicle_id);

    out.inspector_active = visual_inspector::is_active();
    out.inspector_capture_requested = visual_inspector::is_capture_requested();

    int win_w = 0, win_h = 0;
    overlay_platform_display(&win_w, &win_h);
    out.window_w = win_w;
    out.window_h = win_h;
    out.fps = g_fps_current;

    if (const auto m = eod::vfs::active_map()) {
        out.map_name = m->title;
    } else if (const auto *tw = eod::engine::active_track()) {
        out.map_name = std::string(tw->name());
    }

    if (out.paint_open) {
        out.screen = "paint_studio";
    } else if (ov_open) {
        out.screen = "play_hub";
    } else {
        switch (ee_state) {
        case EEStateKind::Boot:
            out.screen = "loading";
            break;
        case EEStateKind::MainMenu:
            out.screen = "menu";
            break;
        case EEStateKind::CareerHub:
        case EEStateKind::CareerRoam:
            out.screen = (sweeny_flag != 0u) ? "sweenys_garage" : "career_homebase";
            break;
        case EEStateKind::CareerEve:
        case EEStateKind::SoloAction:
        case EEStateKind::SplitScreen:
        case EEStateKind::OnlineMatch:
            out.screen = (pause_flag != 0u) ? "race_paused" : "race_live";
            break;
        }
    }
    return true;
}

// Register live_link Paint Studio, GPU screenshot & World/Input bridges on full eod.exe startup
// without adding gs/paint_studio/overlay link dependencies to standalone live_link_test.
struct PaintBridgeRegistrar {
    PaintBridgeRegistrar() {
        eod::live_link::PaintBridgeOps ops{};
        ops.screenshot = [](const char *path) -> bool {
            return path && *path && gs_screenshot(path);
        };
        ops.paint_state_json = []() -> std::string {
            return paint_studio::Studio::instance().audit_json();
        };
        ops.paint_open = [](uint32_t vehicle_id, int garage_slot, const std::string &car_stem) -> bool {
            const std::string stem = car_stem.empty() ? resolve_car_stem(vehicle_id) : car_stem;
            const uint32_t model_handle = resolve_model_handle(vehicle_id);
            if (g_ram) ee_w32(kPaintkitActive, 1u);
            return paint_studio::Studio::instance().open(vehicle_id, garage_slot, stem, model_handle);
        };
        ops.paint_close = [](bool save) -> bool {
            paint_studio::Studio::instance().close(save);
            if (g_ram) ee_w32(kPaintkitActive, 0u);
            return true;
        };
        ops.paint_camera = [](int preset, bool snap, bool has_yaw, float yaw,
                              bool has_pitch, float pitch, bool has_dist, float dist) -> bool {
            auto &studio = paint_studio::Studio::instance();
            if (preset >= 0 && preset < static_cast<int>(paint_studio::CameraPreset::Count)) {
                studio.set_camera_preset(static_cast<paint_studio::CameraPreset>(preset), snap);
            }
            if (has_yaw || has_pitch) {
                studio.orbit_camera(has_yaw ? yaw : 0.0f, has_pitch ? pitch : 0.0f);
            }
            if (has_dist) {
                studio.zoom_camera(dist);
            }
            if (snap) studio.tick_camera(10.0f);
            return true;
        };
        ops.paint_fill = [](uint32_t rgba, const std::string &finish) -> bool {
            paint_studio::Studio::instance().fill_whole_car(rgba, paint_studio::finish_kind_from_name(finish));
            return true;
        };
        ops.paint_stroke = [](bool screen_space, float x0, float y0, float x1, float y1, float aspect,
                              uint32_t rgba, float radius, float hardness, float opacity, bool symmetry) -> bool {
            auto &studio = paint_studio::Studio::instance();
            if (screen_space) {
                return studio.paint_screen_stroke(x0, y0, x1, y1, aspect, rgba, radius, hardness, opacity, symmetry);
            }
            studio.paint_uv_stroke(x0, y0, x1, y1, rgba, radius, hardness, opacity, symmetry);
            return true;
        };
        ops.paint_decal = [](const std::string &shape, float u, float v, float w, float h,
                             float rot_deg, uint32_t rgba, bool symmetry) -> uint32_t {
            return paint_studio::Studio::instance().add_stripe_or_decal(shape, u, v, w, h, rot_deg, rgba, symmetry);
        };
        ops.paint_undo = []() -> bool { return paint_studio::Studio::instance().undo(); };
        ops.paint_redo = []() -> bool { return paint_studio::Studio::instance().redo(); };
        ops.paint_save = [](std::string *out_design_id) -> bool {
            return paint_studio::Studio::instance().save_current(out_design_id);
        };
        ops.paint_export_png = [](const std::string &path, bool wireframe) -> bool {
            return paint_studio::Studio::instance().export_png(path, wireframe);
        };
        eod::live_link::set_paint_bridge_ops(ops);

        eod::live_link::WorldBridgeOps wops{};
        wops.get_world_state = fill_world_state;
        wops.input_tap = [](const std::string &button, int frames) -> bool {
            int vk = 0;
            if (!map_button_to_vk(button, vk)) return false;
            if (button == "f9") {
                visual_inspector::toggle();
                return true;
            }
            const bool to_game = !overlay_menu_open();
            overlay_key(vk, true);
#ifdef _WIN32
            if (to_game) {
                if (HWND hwnd = static_cast<HWND>(platform_native_window())) {
                    PostMessageA(hwnd, WM_KEYDOWN, static_cast<WPARAM>(vk), 0);
                }
            }
#endif
            std::lock_guard<std::mutex> lk(g_input_mu);
            g_pending_keys.push_back({vk, std::clamp(frames, 1, 120), to_game});
            return true;
        };
        wops.ui_click = [](int x, int y, int button) -> bool {
            overlay_mouse_move(static_cast<float>(x), static_cast<float>(y));
            overlay_mouse_button_ex(button, true);
            std::lock_guard<std::mutex> lk(g_input_mu);
            g_pending_mouse.push_back({button, 2});
            return true;
        };
        wops.tick_inputs = tick_live_link_inputs;
        eod::live_link::set_world_bridge_ops(wops);
    }
} g_paint_bridge_registrar;

}  // namespace

// Bind saved liveries from <user_data_root>/liveries/garage_bindings.json onto all
// owned Career garage cars (called from src/hle_dev_career.cpp on Homebase entry).
extern "C" void eod_paintkit_restore_all(void) {
    if (!g_ram) return;
    auto &studio = paint_studio::Studio::instance();
    const uint32_t total_cars = std::min(eod::Garage_GetCarCount(), kMaxGarageSlots);
    uint32_t bound = 0;
    for (uint32_t slot = 0; slot < total_cars; ++slot) {
        const eod::CDBGarageSlot *s = eod::Garage_GetSlot(slot);
        if (!s || s->vehicle_id == 0 || s->vehicle_id == 0xFFFFFFFFu) continue;
        const std::string car_stem = resolve_car_stem(s->vehicle_id);
        const uint32_t model_handle = resolve_model_handle(s->vehicle_id);
        if (studio.bind_saved_livery_for_car(s->vehicle_id, static_cast<int>(slot), car_stem, model_handle)) {
            ++bound;
        }
    }
    if (bound > 0) {
        LOG(LOG_CORE, "[PAINT_STUDIO] bound %u saved Career livery texture(s)", bound);
    }
}

// f_002D5760(): Career Paint Shop entry point (called from CareerRun 0x00112298).
// Completely replaces legacy PS2 Paintkit (zero pkit_*.lyt, zero MenuRun, zero MC Pant).
// Runs the native C++20 Paint Studio modal loop with live 3D car rendering and orbiting.
extern "C" void f_002D5760(void) {
    if (!g_ram) return;

    const uint32_t vehicle_id = ee_r32(kCurrentVehicleId);
    const int garage_slot = resolve_garage_slot(vehicle_id);
    const std::string car_stem = resolve_car_stem(vehicle_id);

    // Clear the Career hub-exit flag set by f_0037ECB8 (gen/rec_106.c:3292) immediately
    // so nothing reads a stale exit request while Paint Studio is open, and pause physics
    // so the player's car stays parked.
    guest_call(f_002E2F00, 0u);
    ee_w32(kCareerAbortFlag, 0u);
    ee_w32(kHubExitPending, 0u);
    guest_call(f_00176710, 0u);

    // f_003694D0 (gen/rec_102.c:6063-6093) tears down the Homebase 3D scene right before
    // returning to CareerRun (gen/rec_003.c:162). If the scene is absent, re-bootstrap the
    // minimal Homebase 3D world with the car loaded (zero pkit_*.lyt, zero MenuRun, zero Pant).
    const EEState entry_ee = g_ee;
    bool bootstrapped_scene = false;
    uint32_t davmap = 0;
    uint32_t menu_list = 0;

    if (!has_live_scene()) {
        const uint32_t sp_frame = (g_ee.r[29].uw[0] - 0x4200u) & ~0xFu;
        if (sp_frame >= 0x00100000u && sp_frame + 0x4170u <= EE_RAM_SIZE) {
            g_ee.r[29].ud[0] = sp_frame;
            davmap = sp_frame;
            menu_list = sp_frame + 0x3C80u;

            const uint32_t eve_id = guest_call(f_0036A170, 0u);
            guest_call(f_00125558, eve_id);
            guest_call(f_002E2318, static_cast<uint32_t>(garage_slot));
            guest_call(f_00210E50, davmap);
            guest_call(f_002A3478, davmap + 0x3C30u);
            guest_call(f_0036A0C0, davmap, eve_id);
            guest_call(f_003698E8, menu_list);
            guest_call(f_0011F9E8, davmap, menu_list, 2u, 0u);
            guest_call(f_00120650, davmap, menu_list);
            const uint32_t mode_val = ee_r32(davmap + 0x3C44u);
            guest_call(f_00369B68, mode_val);
            guest_call(f_0023CF80, 0u);
            guest_call(f_00237760, 0u);
            guest_call(f_0020E7B0, davmap);
            guest_call(f_002CE158, 0u);
            guest_call(f_0026A728, 0u);
            guest_call(f_00175648, 0x5200u, 0u);
            guest_call(f_00176710, 0u);  // keep physics paused while painting
            bootstrapped_scene = has_live_scene();
            LOG(LOG_CORE, "[PAINT_STUDIO] bootstrapped Homebase 3D scene for live car render (ok=%d, vp_cnt=%u, vp_base=0x%08X)",
                bootstrapped_scene ? 1 : 0, ee_r32(kViewportCount), ee_r32(kViewportArrayPtr));
        }
    }

    const uint32_t model_handle = resolve_model_handle(vehicle_id);

    LOG(LOG_CORE, "[PAINT_STUDIO] opening native Paint Studio (vehicle_id=%u, slot=%d, stem=%s, model=0x%08X, live3d=%d)",
        vehicle_id, garage_slot, car_stem.c_str(), model_handle, has_live_scene() ? 1 : 0);

    auto &studio = paint_studio::Studio::instance();
    ee_w32(kPaintkitActive, 1u);

    if (studio.open(vehicle_id, garage_slot, car_stem, model_handle)) {
        uint64_t last_us = platform_time_us();
        while (studio.is_open()) {
            // Exit ONLY when Paint Studio closes or an explicit session unwind is active.
            // NEVER exit on ee_r32(0x003D93A8).
            if (session_unwind_active()) {
                studio.close(false);
                break;
            }
            const uint64_t now_us = platform_time_us();
            float dt = (now_us > last_us) ? static_cast<float>(now_us - last_us) * 1e-6f : (1.0f / 60.0f);
            if (dt <= 0.0f || dt > 0.25f) dt = 1.0f / 60.0f;
            last_us = now_us;

            studio.tick_camera(dt);

            if (has_live_scene()) {
                render_paint_studio_3d_frame();
            }

            guest_call(f_0035C3F8, 0u);  // vblank + overlay_frame() + live_link_pump()
        }
    }

    if (bootstrapped_scene) {
        // Mirror f_003694D0 teardown (gen/rec_102.c:6064-6093) so CareerRun re-enters Homebase cleanly.
        guest_call(f_00369868, 0u);
        guest_call(f_0026A760, 0u);
        guest_call(f_002CE150, 0u);
        guest_call(f_0020EAF8, davmap);
        guest_call(f_002D5CF0, 0u);
        guest_call(f_00211590, 0u);
        guest_call(f_00237750, 0u);
        ee_w32(kHomebaseRunning, 0u);
        guest_call(f_00120F58, davmap);
        guest_call(f_002E2B50, 0u);
        guest_call(f_0011FEE8, davmap, menu_list, 0u);
        guest_call(f_002E4220, 0u);
        guest_call(f_002E23A8, 0u);
    }
    g_ee = entry_ee;

    // Unpause physics and clear all Career Paint Shop / Sweeny's menu auto-reopen flags
    // so returning to CareerRun goes straight back to Homebase free-roam without a bounce loop.
    guest_call(f_001766F8, 0u);
    ee_w32(kPaintkitActive, 0u);
    ee_w32(kCurrentVehicleId, 0xFFFFFFFFu);
    guest_call(f_002E2EB8, 0u);
    ee_w32(kSweenyReopenFlag, 0u);
    guest_call(f_002E2F00, 0u);
    ee_w32(kCareerAbortFlag, 0u);
    ee_w32(kHubExitPending, 0u);

    studio.bind_saved_livery_for_car(vehicle_id, garage_slot, car_stem, bootstrapped_scene ? 0u : model_handle);
    LOG(LOG_CORE, "[PAINT_STUDIO] exited cleanly to Homebase (vehicle_id=%u, slot=%d)", vehicle_id, garage_slot);
}

// f_0034E8D0(pillarbox_enable, ...): suppresses 4:3 black-bar pillarbox quads while
// Paint Studio is active so full 16:9 / ultrawide viewport stays unobstructed.
extern "C" void f_0034E8D0(void) {
    if (paint_studio::Studio::instance().is_open() || (g_ram && ee_r32(kPaintkitActive) != 0u)) {
        g_ee.r[4].ud[0] = 0;
    }
    f_0034E8D0_orig();
}
