// hle_paintkit.cpp - Native C++20 Paint Studio hijack & Career livery binder.
// Replaces legacy PS2 Paintkit (f_002D5760) completely with paint_studio::Studio's
// modal loop, zero legacy pkit_*.lyt / MenuRun / Pant / ^paint1..4.tex execution,
// and binds saved 2K/4K/8K liveries onto Career cars via liveries/garage_bindings.json.
#include "career_upgrades.h"
#include "core/cpu.h"
#include "core/log.h"
#include "core/memory.h"
#include "funcs.h"
#include "gs/gs.h"
#include "hle_showroom.h"
#include "live_link.h"
#include "paint_studio.h"
#include "platform/platform.h"
#include "session_start.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>

extern "C" {
void f_002D5760_orig(void);
void f_0034E8D0_orig(void);
void f_002E2EC8(void);  // CareerGetActiveGarageSlot() -> slot index
void f_002E2F00(void);  // CareerSetHubExitFlag(int)
void f_0035C3F8(void);  // FrameWaitVblank
}

namespace {

constexpr uint32_t kPaintkitActive   = 0x003D8198u;  // non-zero while Paint Studio is active (4:3 pillarbox skip)
constexpr uint32_t kCurrentVehicleId = 0x003D81C4u;  // Career Paint Shop requested vehicle_id (0xFFFFFFFF = none)
constexpr uint32_t kCareerAbortFlag  = 0x003D93A8u;  // Career exit/abort flag
constexpr uint32_t kVehicleTable     = 0x003CBEE4u;  // pointer to 0x54-byte vehicle records
constexpr uint32_t kVehicleCount     = 0x00439704u;  // vehicle count
constexpr uint32_t kVehicleStride    = 0x54u;
constexpr uint32_t kCarMgrPtrAddr    = 0x00495D80u;
constexpr uint32_t kMaxGarageSlots   = 16u;

inline bool sane(uint32_t addr, uint32_t span) {
    return g_ram && addr != 0 && !(addr & 3u) && span <= EE_RAM_SIZE && addr <= EE_RAM_SIZE - span;
}

uint32_t guest_call(void (*fn)(void), uint32_t a0 = 0) {
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = a0;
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

// Register live_link Paint Studio & GPU screenshot bridge on full eod.exe startup
// without adding gs/paint_studio link dependencies to standalone live_link_test.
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
// Completely replaces legacy PS2 Paintkit (zero pkit_*.lyt, zero MenuRun, zero MC Pant,
// zero Homebase unload/reload hitch). Runs the native C++20 Paint Studio modal loop.
extern "C" void f_002D5760(void) {
    if (!g_ram) return;

    const uint32_t vehicle_id = ee_r32(kCurrentVehicleId);
    const int garage_slot = resolve_garage_slot(vehicle_id);
    const std::string car_stem = resolve_car_stem(vehicle_id);
    const uint32_t model_handle = resolve_model_handle(vehicle_id);

    LOG(LOG_CORE, "[PAINT_STUDIO] opening native Paint Studio (vehicle_id=%u, slot=%d, stem=%s, model=0x%08X)",
        vehicle_id, garage_slot, car_stem.c_str(), model_handle);

    auto &studio = paint_studio::Studio::instance();
    ee_w32(kPaintkitActive, 1u);

    if (studio.open(vehicle_id, garage_slot, car_stem, model_handle)) {
        uint64_t last_us = platform_time_us();
        while (studio.is_open()) {
            if (ee_r32(kCareerAbortFlag) != 0u) {
                studio.close(false);
                break;
            }
            const uint64_t now_us = platform_time_us();
            float dt = (now_us > last_us) ? static_cast<float>(now_us - last_us) * 1e-6f : (1.0f / 60.0f);
            if (dt <= 0.0f || dt > 0.25f) dt = 1.0f / 60.0f;
            last_us = now_us;

            studio.tick_camera(dt);

            const EEState saved = g_ee;
            g_ee.r[31].ud[0] = 0;
            f_0035C3F8();  // vblank + overlay_frame() + live_link_pump()
            g_ee = saved;
        }
    }

    // Cleanly return CareerRun (0x00112298) to Homebase free-roam with zero reload hitch.
    ee_w32(kPaintkitActive, 0u);
    ee_w32(kCurrentVehicleId, 0xFFFFFFFFu);
    guest_call(f_002E2F00, 0u);

    studio.bind_saved_livery_for_car(vehicle_id, garage_slot, car_stem, model_handle);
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
