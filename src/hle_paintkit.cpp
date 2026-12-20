// hle_paintkit.cpp - Native C++20 Paint Studio over retail's real indoor 3D Paint Garage,
// Career livery binder, and Live-Link world/input/UI bridge registrar.
// Wraps f_002D5760 so retail loads/tears down paintkit.res + paint.mod + car cleanly
// (avoiding CarTypeIsReal: 0), replaces f_002D5180 (legacy pkit_*.lyt MenuRun loop) with
// paint_studio::Studio rendering f_002AE250(model_control), no-ops f_002D4698 (legacy PS2
// 256x256 Pant memory card bake), and binds saved 2K/4K/8K liveries onto real model handles.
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
#include "core/config.h"
#include "core/cpu.h"
#include "core/engine.h"
#include "core/log.h"
#include "core/memory.h"
#include "funcs.h"
#include "gs/gs.h"
#include "hle_showroom.h"
#include "iop/iop.h"
#include "live_link.h"
#include "paint_studio.h"
#include "platform/platform.h"
#include "render/native_renderer.h"
#include "render/visual_inspector.h"
#include "session_start.h"
#include "ui/overlay.h"
#include "vfs/custom_map.h"
#include "visual_car_list.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

extern "C" {
void f_002D5760_orig(void);
void f_0034E8D0_orig(void);
void f_002E2EC8(void);  // CareerGetActiveGarageSlot() -> slot index
void f_002E2F00(void);  // CareerSetHubExitFlag(int)
void f_0035C3F8(void);  // FrameWaitVblank (also drives overlay_frame + live_link_pump)

// Retail Paint Garage model_control load/unload helpers (gen/rec_072.c:3759, gen/rec_071.c:4395,5955,5992)
void f_00221670(void);  // load aux resource handle ("mid" = 0x00416568)
void f_002AE248(void);  // model_control vtable+0x18 -> f_002AFB18(mc): loads car.mod + paint.mod
void f_002AFA98(void);  // model_control::UnloadCarAndRes(mc)
void f_0034B968(void);  // ModelUnload(model_handle)

// Retail MenuRun / Paint Garage 3D frame render pass (gen/rec_063.c:2118-2187, gen/rec_071.c:4401)
void f_0034D5C0(void);  // begin render frame
void f_0034D8A0(void);  // ViewportSet(x, y, w, h)
void f_0034D988(void);  // RenderLayerMode(2)
void f_00297A88(void);  // MenuCameraInit(mat48*) -> R=I, t=(0, 0, -365.0f)
void f_0034E530(void);  // ProjectionSetPerspective(near, far, fov_rad)
void f_0034D7D0(void);  // CameraSetMatrix(mat48*)
void f_00294D40(void);  // MenuGetCurrentScreen() -> screen* (+0x30 fade alpha)
void f_002AE250(void);  // model_control::Render(mc*) -> car, wheels, extras, paint.mod bay, shopshad
void f_0034FC78(void);  // end render frame

// Defined in src/hle_showroom.cpp
bool showroom_apply_paint_garage_camera(uint32_t model_ctrl_addr);
}

namespace {

// Paintkit globals (allocated in f_002D3B98, freed/zeroed in f_002D4170).
// WARNING: 0x003D8198 is the real template control* pointer (NEVER write 1u/0u to it!).
// sound.cpp / hle_showroom.cpp / f_0034E8D0 only test != 0u.
constexpr uint32_t kTemplateCtrlPtr   = 0x003D8198u;  // template control* (read-only non-null check!)
constexpr uint32_t kModelCtrlPtr      = 0x003D81A0u;  // model_control* (0x524 B, mode 4; +0x44 car handle, +0x6C paint.mod)
constexpr uint32_t kCurrentVehicleId  = 0x003D81C4u;  // Career Paint Shop requested vehicle_id (0xFFFFFFFF = none)
constexpr uint32_t kMenuMgrPtr        = 0x003D7418u;  // menu stack manager (f_00294D40 reads *(*(mgr + 4)))
constexpr uint32_t kScreenWidthAddr   = 0x003DC978u;  // active screen width (MenuRun f_0027BB68)
constexpr uint32_t kScreenHeightAddr  = 0x003DC97Cu;  // active screen height (MenuRun f_0027BB68)
constexpr uint32_t kCDBupgrPtr        = 0x003D9398u;  // pointer to eod::CDBupgr
constexpr uint32_t kCareerAbortFlag   = 0x003D93A8u;  // Career hub exit flag set by f_002E2F00(1)
constexpr uint32_t kSweenyReopenFlag  = 0x003E5C34u;  // Sweeny's Garage auto-reopen flag (gen/rec_106.c:3243,3285)
constexpr uint32_t kHubExitPending    = 0x004AAFCCu;  // set to 1 by f_002E2F00
constexpr uint32_t kVehicleTable      = 0x003CBEE4u;  // dynamic ptr to 0x54-byte vehicle records (f_0012A460)
constexpr uint32_t kVehicleCount      = 0x00439704u;  // dynamic vehicle count
constexpr uint32_t kVehicleStaticTbl  = 0x00439860u;  // static 0x54-byte vehicle records (f_0012A460)
constexpr uint32_t kVehicleStaticCnt  = 0x00439858u;  // static vehicle count
constexpr uint32_t kVehicleStride     = 0x54u;
constexpr uint32_t kModelTablePtr     = 0x004C96C0u;  // ptr to 0x14-byte model table entries (+0x08 header*)
constexpr uint32_t kModelTableStride  = 0x14u;
constexpr uint32_t kModelHandleMax    = 8192u;
constexpr uint32_t kCarMgrPtrAddr     = 0x00495D80u;
constexpr uint32_t kMaxGarageSlots    = 16u;
constexpr uint32_t kInvalidModelHandle = 0xFFFFFFFFu;
constexpr uint32_t kModelCtrlSize     = 0x524u;
constexpr uint32_t kModelCtrlIndexPtr = 0x1Cu;        // mc + 28 (0x003D81C0)
constexpr uint32_t kModelCtrlMode     = 0x28u;        // mc + 40 (mode 4 = Paint Garage)
constexpr uint32_t kModelCtrlCarHdl   = 0x44u;        // mc + 68 (%s.car/low1.mod)
constexpr uint32_t kModelCtrlRoomHdl  = 0x6Cu;        // mc + 108 (paintkit.res/paint.mod)
constexpr uint32_t kModelCtrlAuxA     = 0x70u;        // mc + 112 (f_00221670("mid"))
constexpr uint32_t kModelCtrlAuxB     = 0x74u;        // mc + 116 (f_00221670("mid"))
constexpr uint32_t kModelCtrlShadowTex = 0x1B0u;      // mc + 432 (shopshad.tex)
constexpr uint32_t kModelCtrlVisible  = 0x1ACu;       // mc + 428
constexpr uint32_t kStrMid            = 0x00416568u;  // "mid" (gen/rec_072.c:3769)
constexpr uint32_t kCarInfoStride     = 0x12Cu;       // CarMgr::info (*0x00495D80) stride (race_results.cpp)
constexpr uint32_t kCarInfoStemOff    = 0xF8u;        // ASCII vehicle stem inside CarMgr::info
constexpr uint32_t kVisualCarOwnerCar = 0x3Cu;        // VisualCar + 60 -> owning CarObject*
constexpr uint32_t kVisualCarPrimary  = 0x78u;        // VisualCar + 120
constexpr uint32_t kVisualCarHandles  = 0x21Cu;       // VisualCar + 540
constexpr uint32_t kVisualCarRecords  = 0x220u;       // VisualCar + 544
constexpr uint32_t kVisualCarCountPtr = 0x224u;       // VisualCar + 548
constexpr uint32_t kVisualCarLodIdx   = 0x54Cu;       // VisualCar + 1356
constexpr uint32_t kVisualCarSize     = 0x654u;
constexpr uint32_t kFltOneBits        = 0x3F800000u;
constexpr float kDefaultStudioFovRad  = 0.837758f;    // 48 deg fallback (matches Studio default)

inline bool sane(uint32_t addr, uint32_t span) {
    return g_ram && addr != 0 && !(addr & 3u) && span <= EE_RAM_SIZE && addr <= EE_RAM_SIZE - span;
}

bool is_valid_model_handle(uint32_t model) {
    if (!g_ram || model == 0xFFFFFFFFu || model >= kModelHandleMax) return false;
    const uint32_t tbl = ee_r32(kModelTablePtr);
    if (!tbl || (tbl & 3u)) return false;
    const uint32_t entry = tbl + model * kModelTableStride;
    if (entry < tbl || !sane(entry, kModelTableStride)) return false;
    return ee_r32(entry + 8u) != 0u;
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

void guest_call_f3(void (*fn)(void), float f12, float f13, float f14) {
    const EEState saved = g_ee;
    g_ee.fpr[12].f = f12;
    g_ee.fpr[13].f = f13;
    g_ee.fpr[14].f = f14;
    g_ee.r[31].ud[0] = 0;
    fn();
    g_ee = saved;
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

std::string lookup_car_stem_in_table(uint32_t table, uint32_t count, uint32_t vehicle_id) {
    if (!g_ram || !table || count == 0 || count > 4096u || !sane(table, count * kVehicleStride)) {
        return {};
    }
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t rec = table + i * kVehicleStride;
        if (ee_r32(rec + 4u) == vehicle_id) {
            std::string stem = read_guest_string(rec + 8u, 32u);
            if (!stem.empty()) return stem;
        }
    }
    return {};
}

std::string lookup_car_stem_exact(uint32_t vehicle_id) {
    for (const auto &v : session_catalog::vehicles()) {
        if (v.number == vehicle_id && !v.name.empty()) {
            return v.name;
        }
    }
    if (g_ram) {
        if (std::string s = lookup_car_stem_in_table(ee_r32(kVehicleTable), ee_r32(kVehicleCount), vehicle_id); !s.empty()) {
            return s;
        }
        if (std::string s = lookup_car_stem_in_table(kVehicleStaticTbl, ee_r32(kVehicleStaticCnt), vehicle_id); !s.empty()) {
            return s;
        }
    }
    return {};
}

std::string resolve_car_stem(uint32_t vehicle_id) {
    // Career garage vehicle IDs < 130 map to catalog/kVehicleTable entries at 800 + id (e.g. 65 -> 865 "Top", not 65 "digit").
    if (vehicle_id < 130u) {
        if (std::string stem = lookup_car_stem_exact(800u + vehicle_id); !stem.empty()) {
            return stem;
        }
    }
    if (std::string stem = lookup_car_stem_exact(vehicle_id); !stem.empty()) {
        return stem;
    }
    return "car_" + std::to_string(vehicle_id);
}

void sync_studio_game_data_root() {
    static std::string s_last_root;
    const std::string &root = !g_game_root.empty() ? g_game_root : g_config.data_dir;
    if (!root.empty() && root != s_last_root) {
        paint_studio::Studio::instance().set_game_data_root(root);
        s_last_root = root;
    }
}

void push_unique_valid_handle(std::vector<uint32_t> &out, uint32_t m) {
    if (!is_valid_model_handle(m)) return;
    if (std::find(out.begin(), out.end(), m) == out.end()) {
        out.push_back(m);
    }
}

bool iequals_ascii(const std::string &a, const std::string &b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(a[i])) !=
            std::tolower(static_cast<unsigned char>(b[i]))) {
            return false;
        }
    }
    return true;
}

void collect_model_handles_from_visual_car(uint32_t vc, std::vector<uint32_t> &out) {
    if (!sane(vc, 0x554u)) return;
    const uint32_t handles = ee_r32(vc + kVisualCarHandles);
    const uint32_t records = ee_r32(vc + kVisualCarRecords);
    const uint32_t count_ptr = ee_r32(vc + kVisualCarCountPtr);
    if (sane(count_ptr, 4u)) {
        const uint32_t count = ee_r32(count_ptr);
        if (count > 0 && count <= 16u && sane(records, count * 16u) && sane(handles, count * 4u)) {
            for (uint32_t lod = 0; lod < count; ++lod) {
                push_unique_valid_handle(out, ee_r32(handles + lod * 4u));
            }
        }
    }
    if (sane(vc, kVisualCarSize)) {
        push_unique_valid_handle(out, ee_r32(vc + kVisualCarPrimary));
    }
}

std::vector<uint32_t> collect_model_handles_for_vehicle(uint32_t vehicle_id, int garage_slot) {
    std::vector<uint32_t> out;
    if (!g_ram) return out;

    // 1. Inside the real indoor Paint Garage: model_control + 0x44 holds the live car model handle.
    const uint32_t mc = ee_r32(kModelCtrlPtr);
    if (paint_studio::Studio::instance().is_open() && sane(mc, kModelCtrlSize)) {
        push_unique_valid_handle(out, ee_r32(mc + kModelCtrlCarHdl));
        if (!out.empty()) return out;
    }

    const uint32_t active_slot = eod::Garage_GetActiveCarIndex();
    const bool is_active_slot = (garage_slot >= 0 && static_cast<uint32_t>(garage_slot) == active_slot);

    // 2. Real VisualCar scene list (VisualCarTraversal) matched via owner CarObject* against
    //    kParticipantTable and CarMgr::info (*0x00495D80, stride 0x12C, stem at +0xF8).
    VisualCarTraversal cars(false);
    const uint32_t player_car = sane(battle_layout::kParticipantTable, 4u)
                                    ? ee_r32(battle_layout::kParticipantTable)
                                    : 0u;
    const uint32_t car_info_base = ee_r32(kCarMgrPtrAddr);
    const std::string target_stem = resolve_car_stem(vehicle_id);

    for (uint32_t i = 0; i < cars.limit(); ++i) {
        const uint32_t vc = cars.entry(i);
        if (!sane(vc, kVisualCarSize)) continue;
        const uint32_t owner_car = ee_r32(vc + kVisualCarOwnerCar);

        bool matched = (is_active_slot && owner_car != 0u && owner_car == player_car);
        if (!matched && owner_car != 0u && car_info_base != 0u && !target_stem.empty()) {
            for (uint32_t j = 0; j < battle_layout::kMaxCars; ++j) {
                const uint32_t part_slot = battle_layout::kParticipantTable + j * 4u;
                if (!sane(part_slot, 4u)) break;
                if (ee_r32(part_slot) != owner_car) continue;
                const uint32_t stem_addr = car_info_base + j * kCarInfoStride + kCarInfoStemOff;
                if (sane(stem_addr, 1u) && iequals_ascii(read_guest_string(stem_addr, 32u), target_stem)) {
                    matched = true;
                }
                break;
            }
        }
        if (matched) {
            collect_model_handles_from_visual_car(vc, out);
        }
    }

    // Homebase single-car fallback: first live VisualCar for the active garage slot.
    if (is_active_slot && out.empty() && cars.limit() > 0u && sane(cars.entry(0), kVisualCarSize)) {
        collect_model_handles_from_visual_car(cars.entry(0), out);
    }

    return out;
}

uint32_t resolve_model_handle(uint32_t vehicle_id) {
    if (!g_ram) return kInvalidModelHandle;

    // 1. Inside the real indoor Paint Garage: model_control + 0x44 holds the live car model handle.
    const uint32_t mc = ee_r32(kModelCtrlPtr);
    if (sane(mc, kModelCtrlSize)) {
        const uint32_t pg_model = ee_r32(mc + kModelCtrlCarHdl);
        if (is_valid_model_handle(pg_model)) {
            return pg_model;
        }
    }

    std::vector<uint32_t> handles = collect_model_handles_for_vehicle(
        vehicle_id, static_cast<int>(eod::Garage_GetActiveCarIndex()));
    if (!handles.empty()) return handles[0];

    // 2. Fallback: first live VisualCar entry if exact match isn't populated yet.
    VisualCarTraversal cars(false);
    for (uint32_t i = 0; i < cars.limit(); ++i) {
        const uint32_t vc = cars.entry(i);
        if (!sane(vc, kVisualCarSize)) continue;
        std::vector<uint32_t> tmp;
        collect_model_handles_from_visual_car(vc, tmp);
        if (!tmp.empty()) return tmp[0];
    }

    // Never return 0 (may be a valid kModelTable index) or raw visual_car_ptr/vehicle_id.
    return kInvalidModelHandle;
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

void render_paint_garage_3d_frame(uint32_t mc) {
    if (!sane(mc, kModelCtrlSize)) return;
    if (ee_r32(mc + kModelCtrlCarHdl) == 0xFFFFFFFFu) return;

    const uint32_t saved_sp = g_ee.r[29].uw[0];
    const uint32_t scratch = (saved_sp - 0x80u) & ~0xFu;
    if (scratch < 0x00100000u || scratch + 0x80u > EE_RAM_SIZE) return;

    const uint32_t cam_mat = scratch;
    const uint32_t dummy_node = scratch + 0x30u;
    const uint32_t dummy_scr = scratch + 0x40u;

    ee_w32(mc + kModelCtrlVisible, 1u);

    // f_002AE250 reads fade alpha from f_00294D40() + 0x30 (skips draw if <= 0.2f; derefs null if menu stack empty).
    uint32_t menu_mgr = ee_r32(kMenuMgrPtr);
    bool patched_alpha = false;
    bool patched_node = false;
    uint32_t saved_alpha = 0u;
    uint32_t saved_node = 0u;
    uint32_t active_scr = 0u;

    if (sane(menu_mgr, 8u)) {
        const uint32_t node = ee_r32(menu_mgr + 4u);
        const uint32_t scr = sane(node, 4u) ? ee_r32(node) : 0u;
        if (sane(scr, 0x34u)) {
            active_scr = scr;
            saved_alpha = ee_r32(scr + 0x30u);
            ee_w32(scr + 0x30u, kFltOneBits);
            patched_alpha = true;
        } else {
            std::memset(ee_ptr(dummy_scr), 0, 64u);
            ee_w32(dummy_scr + 0x30u, kFltOneBits);
            ee_w32(dummy_node, dummy_scr);
            saved_node = node;
            ee_w32(menu_mgr + 4u, dummy_node);
            patched_node = true;
        }
    }

    g_ee.r[29].ud[0] = scratch;

    guest_call(f_0034D5C0, 0u);
    const uint32_t sw = ee_r32(kScreenWidthAddr);
    const uint32_t sh = ee_r32(kScreenHeightAddr);
    guest_call(f_0034D8A0, 0u, 0u, sw ? sw : 640u, sh ? sh : 448u);
    guest_call(f_0034D988, 2u);
    guest_call(f_00297A88, cam_mat);
    const float basis_fov_deg = paint_studio::Studio::instance().get_camera_basis().fov_deg;
    const float fov_rad = (basis_fov_deg >= 15.0f && basis_fov_deg <= 110.0f)
                              ? (basis_fov_deg * (3.14159265358979323846f / 180.0f))
                              : kDefaultStudioFovRad;
    guest_call_f3(f_0034E530, 0.5f, 1000.0f, fov_rad);
    guest_call(f_0034D7D0, cam_mat);
    if (patched_alpha || patched_node) {
        guest_call(f_002AE250, mc);
    } else {
        static bool s_warned_menu_mgr = false;
        if (!s_warned_menu_mgr) {
            s_warned_menu_mgr = true;
            LOG(LOG_CORE, "[PAINT_STUDIO] skipping f_002AE250: menu manager 0x%08X unavailable", menu_mgr);
        }
    }
    guest_call(f_0034FC78, 0u);

    g_ee.r[29].ud[0] = saved_sp;

    if (patched_alpha && active_scr) {
        ee_w32(active_scr + 0x30u, saved_alpha);
    } else if (patched_node && sane(menu_mgr, 8u)) {
        ee_w32(menu_mgr + 4u, saved_node);
    }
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

extern "C" void eod_paintkit_sync_bindings(void);
extern "C" void session_set_paint_sync_hook(void (*fn)(void));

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
            sync_studio_game_data_root();
            const std::string stem = car_stem.empty() ? resolve_car_stem(vehicle_id) : car_stem;
            const uint32_t model_handle = resolve_model_handle(vehicle_id);
            return paint_studio::Studio::instance().open(vehicle_id, garage_slot, stem, model_handle);
        };
        ops.paint_close = [](bool save) -> bool {
            paint_studio::Studio::instance().close(save);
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
            const bool was_open = overlay_menu_open();
            const bool consumed = overlay_key(vk, true);
            // Never post duplicate WM_KEYDOWN for VK_ESCAPE or when overlay_key already handled the key.
            const bool to_game = (!was_open && !consumed && vk != 0x1B);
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
        session_set_paint_sync_hook(eod_paintkit_sync_bindings);
    }
} g_paint_bridge_registrar;

struct SlotBindCache {
    uint32_t vehicle_id = 0;
    std::vector<uint32_t> handles;
    uint64_t livery_id = 0;
    bool has_file = true;
};

std::vector<SlotBindCache> g_slot_bind_cache;
uint32_t g_last_sync_model_tbl = 0u;
uint32_t g_last_sync_mgr_ptr = 0u;
uint32_t g_last_sync_car_count = 0u;
uint32_t g_last_sync_first_vc = 0u;
uint32_t g_sync_tick_div = 0u;
bool g_bind_sync_dirty = false;

void bind_saved_liveries_pass(bool force_reload) {
    if (!g_ram || paint_studio::Studio::instance().is_open()) return;
    sync_studio_game_data_root();

    const uint32_t total_cars = std::min(eod::Garage_GetCarCount(), kMaxGarageSlots);
    const uint32_t model_tbl = ee_r32(kModelTablePtr);
    const uint32_t mgr_ptr = ee_r32(kCarMgrPtrAddr);
    VisualCarTraversal cars(false);
    const uint32_t first_vc = (cars.limit() > 0u) ? cars.entry(0) : 0u;

    if (force_reload || model_tbl != g_last_sync_model_tbl ||
        mgr_ptr != g_last_sync_mgr_ptr || total_cars != g_last_sync_car_count ||
        first_vc != g_last_sync_first_vc) {
        g_slot_bind_cache.assign(kMaxGarageSlots, {});
        g_last_sync_model_tbl = model_tbl;
        g_last_sync_mgr_ptr = mgr_ptr;
        g_last_sync_car_count = total_cars;
        g_last_sync_first_vc = first_vc;
        g_bind_sync_dirty = true;
    }

    auto &studio = paint_studio::Studio::instance();
    uint32_t bound_cars = 0;
    uint32_t bound_handles = 0;
    uint32_t deferred_cars = 0;

    for (uint32_t slot = 0; slot < total_cars; ++slot) {
        const eod::CDBGarageSlot *s = eod::Garage_GetSlot(slot);
        if (!s || s->vehicle_id == 0 || s->vehicle_id == kInvalidModelHandle) continue;

        auto &cache = g_slot_bind_cache[slot];
        if (cache.vehicle_id != s->vehicle_id) {
            cache = {};
            cache.vehicle_id = s->vehicle_id;
        }
        if (!force_reload && !cache.has_file) continue;

        const std::vector<uint32_t> handles =
            collect_model_handles_for_vehicle(s->vehicle_id, static_cast<int>(slot));
        if (handles.empty()) {
            ++deferred_cars;
            continue;
        }
        if (!force_reload && handles == cache.handles && cache.livery_id != 0u) {
            continue;
        }

        const std::string car_stem = resolve_car_stem(s->vehicle_id);
        if (studio.bind_saved_livery_for_car(s->vehicle_id, static_cast<int>(slot), car_stem, handles[0])) {
            const uint64_t lid = native::resolve_model_livery(handles[0]);
            for (size_t i = 1; i < handles.size(); ++i) {
                native::bind_model_livery(handles[i], lid);
            }
            cache.handles = handles;
            cache.livery_id = lid;
            cache.has_file = true;
            ++bound_cars;
            bound_handles += static_cast<uint32_t>(handles.size());
            LOG(LOG_CORE, "[PAINT_STUDIO] bound saved Career livery (vehicle_id=%u, slot=%u, stem=%s, livery_id=0x%08llX, primary_handle=%u, lod_handles=%zu)",
                s->vehicle_id, slot, car_stem.c_str(), static_cast<unsigned long long>(lid), handles[0], handles.size());
        } else {
            cache.has_file = false;
            cache.handles.clear();
            cache.livery_id = 0u;
        }
    }

    if (force_reload) {
        if (bound_cars > 0) {
            LOG(LOG_CORE, "[PAINT_STUDIO] bound %u saved Career livery texture(s) across %u model handle(s)",
                bound_cars, bound_handles);
        } else if (deferred_cars > 0) {
            LOG(LOG_CORE, "[PAINT_STUDIO] deferred saved Career livery bind for %u garage car(s) (scene models not yet loaded)",
                deferred_cars);
        }
    }
    g_bind_sync_dirty = (deferred_cars > 0);
}

}  // namespace

// Bind saved liveries from <user_data_root>/liveries/garage_bindings.json onto all
// owned Career garage cars (called from src/hle_dev_career.cpp on Homebase entry and
// after exiting Paint Garage). Re-checked lazily by eod_paintkit_sync_bindings() once
// async track/car loads populate live VisualCar / CarObject model handles.
extern "C" void eod_paintkit_restore_all(void) {
    if (!g_ram) return;
    bind_saved_liveries_pass(true);
}

extern "C" void eod_paintkit_sync_bindings(void) {
    if (!g_ram || paint_studio::Studio::instance().is_open()) return;
    if (++g_sync_tick_div < 10u && !g_bind_sync_dirty) return;
    g_sync_tick_div = 0u;
    bind_saved_liveries_pass(false);
}

// f_002D4698(): legacy PS2 256x256 Pant memory card bake (retired; replaced in config/hle.txt).
extern "C" void f_002D4698(void) {
}

// f_002D5180(): replaces legacy pkit_*.lyt MenuRun loop inside f_002D5390 (called right after
// retail f_002D4278 + f_002CE538 loaded paintkit.res, shopshad.tex, and template structs).
// Because legacy MenuRun's "car_model" widget init is skipped, we trigger model_control's own
// loader (mc+0x70/0x74 "mid" + f_002AE248 -> f_002AFB18) to load %s.car/low1.mod into mc+0x44
// and paintkit.res/paint.mod into mc+0x6C without touching mc+0x10 (null widget ptr).
extern "C" void f_002D5180(void) {
    if (!g_ram) return;

    sync_studio_game_data_root();

    const uint32_t vehicle_id = ee_r32(kCurrentVehicleId);
    const int garage_slot = resolve_garage_slot(vehicle_id);
    const std::string car_stem = resolve_car_stem(vehicle_id);
    const uint32_t mc = ee_r32(kModelCtrlPtr);
    if (sane(mc, kModelCtrlSize) && ee_r32(mc + kModelCtrlCarHdl) == kInvalidModelHandle) {
        const uint32_t mode = ee_r32(mc + kModelCtrlMode);
        if (mode != 2u) {
            if (ee_r32(mc + kModelCtrlAuxA) == 0u) {
                ee_w32(mc + kModelCtrlAuxA, guest_call(f_00221670, kStrMid));
            }
            if (ee_r32(mc + kModelCtrlAuxB) == 0u) {
                ee_w32(mc + kModelCtrlAuxB, guest_call(f_00221670, kStrMid));
            }
        }
        const uint32_t idx_ptr = ee_r32(mc + kModelCtrlIndexPtr);
        guest_call(f_002AE248, mc, 0u, idx_ptr);
    }

    uint32_t pg_model_handle = kInvalidModelHandle;
    int32_t pg_room_handle = -1;
    int32_t pg_shadow_tex = -1;
    if (sane(mc, kModelCtrlSize)) {
        const uint32_t m = ee_r32(mc + kModelCtrlCarHdl);
        if (is_valid_model_handle(m)) pg_model_handle = m;
        pg_room_handle = static_cast<int32_t>(ee_r32(mc + kModelCtrlRoomHdl));
        pg_shadow_tex = static_cast<int32_t>(ee_r32(mc + kModelCtrlShadowTex));
    }

    LOG(LOG_CORE, "[PAINT_STUDIO] opening over real indoor Paint Garage (vehicle_id=%u, slot=%d, stem=%s, mc=0x%08X, pg_model=%d, pg_room=%d, pg_shadow=%d)",
        vehicle_id, garage_slot, car_stem.c_str(), mc,
        (pg_model_handle == kInvalidModelHandle) ? -1 : static_cast<int32_t>(pg_model_handle),
        pg_room_handle, pg_shadow_tex);

    auto &studio = paint_studio::Studio::instance();
    if (studio.open(vehicle_id, garage_slot, car_stem, pg_model_handle)) {
        overlay_platform_set_cursor_unlocked(true);
        uint64_t last_us = platform_time_us();
        while (studio.is_open()) {
            if (session_unwind_active()) {
                studio.close(false);
                break;
            }
            const uint64_t now_us = platform_time_us();
            float dt = (now_us > last_us) ? static_cast<float>(now_us - last_us) * 1e-6f : (1.0f / 60.0f);
            if (dt <= 0.0f || dt > 0.25f) dt = 1.0f / 60.0f;
            last_us = now_us;

            studio.tick_camera(dt);

            if (sane(mc, kModelCtrlSize)) {
                showroom_apply_paint_garage_camera(mc);
                render_paint_garage_3d_frame(mc);
            }

            guest_call(f_0035C3F8, 0u);  // vblank + overlay_frame() + live_link_pump()
        }
        overlay_platform_set_cursor_unlocked(false);
    } else {
        overlay_platform_set_cursor_unlocked(false);
    }

    // f_002D4170 -> mc->vtable+8 (f_002AE178, gen/rec_071.c:4338-4392) never unloads
    // mc+0x44 (car model), mc+0x48 (%s.car resource set), or mc+0x6C (paint.mod).
    // Unload them explicitly here so repeated Paint Garage visits don't OOM (~34 MB/cycle)
    // or leak model handles. Both f_002AFA98 and f_002B39F8 guard against kInvalidModelHandle.
    if (sane(mc, kModelCtrlSize)) {
        guest_call(f_002AFA98, mc);
        const uint32_t room_hdl = ee_r32(mc + kModelCtrlRoomHdl);
        if (is_valid_model_handle(room_hdl)) {
            guest_call(f_0034B968, room_hdl);
            ee_w32(mc + kModelCtrlRoomHdl, kInvalidModelHandle);
        }
    }

    LOG(LOG_CORE, "[PAINT_STUDIO] returning to f_002D5760_orig teardown (vehicle_id=%u, slot=%d)", vehicle_id, garage_slot);
}

// f_002D5760(): wraps retail PaintShopRun so f_002D4278 loads paintkit.res/paint.mod + car,
// f_002D5180 runs native C++20 Paint Studio, f_002D4698 skips legacy Pant bake, and f_002D4170
// + f_002DDFB8 tear down cleanly and reload Homebase without CarTypeIsReal: 0.
extern "C" void f_002D5760(void) {
    if (!g_ram) return;

    f_002D5760_orig();

    // Clear Sweeny's Garage reopen & hub-exit flags so returning to CareerRun doesn't auto-reopen.
    ee_w32(kSweenyReopenFlag, 0u);
    guest_call(f_002E2F00, 0u);
    ee_w32(kCareerAbortFlag, 0u);
    ee_w32(kHubExitPending, 0u);

    // Homebase has been reloaded by f_002DDFB8 inside f_002D5760_orig(); bind newly saved liveries.
    eod_paintkit_restore_all();
    LOG(LOG_CORE, "[PAINT_STUDIO] exited retail Paint Garage cleanly to Homebase");
}

// f_0034E8D0(pillarbox_enable, ...): suppresses 4:3 black-bar pillarbox quads while
// Paint Studio or retail Paintkit (template control* != 0) is active.
extern "C" void f_0034E8D0(void) {
    if (paint_studio::Studio::instance().is_open() || (g_ram && ee_r32(kTemplateCtrlPtr) != 0u)) {
        g_ee.r[4].ud[0] = 0;
    }
    f_0034E8D0_orig();
}
