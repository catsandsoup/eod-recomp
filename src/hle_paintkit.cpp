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
#include "core/host_file.h"
#include "core/log.h"
#include "core/memory.h"
#include "core/original_menus.h"
#include "funcs.h"
#include "gs/gs.h"
#include "hle_showroom.h"
#include "iop/iop.h"
#include "live_link.h"
#include "paint_studio.h"
#include "native_garage.h"
#include "paint_interior.h"
#include "native_garage_damage.h"
#include "native_garage_appearance.h"
#include "native_garage_parts.h"
#include "native_garage_retail_parts.h"
#include "netplay_car.h"
#include "netplay_report.h"
#include "netplay_session.h"
#include "platform/platform.h"
#include "platform/headless_controller.h"
#include "render/native_renderer.h"
#include "render/visual_inspector.h"
#include "session_start.h"
#include "ui/overlay.h"
#include "vfs/custom_map.h"
#include "visual_car_list.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cmath>
#include <limits>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

extern "C" {
void port_002D5760(void);
void port_0034E8D0(void);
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
void port_0034E530(void);  // Retail ProjectionSetPerspective(near, far, horizontal fov_rad)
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

native_garage::Request g_garage_request;
native_garage::Page g_garage_page = native_garage::Page::Garage;
bool g_garage_active = false;
uint32_t g_live_owner = 0;
std::array<float, 12> g_live_body{};  // matrix the live car was last drawn with
bool g_live_body_drawn = false;
uint64_t g_applied_revision = 0;
std::string g_applied_design;
constexpr uint32_t kGaragePause = 0x003CDAC4u;
constexpr uint32_t kScreenFade = 0x003CDAB4u;  // 0 = the picture is fully up
bool paint_after_arrival = false;
bool g_paused_by_studio = false;
bool g_garage_compat_scene = false;
int g_garage_selected_slot = -1;
native_garage::InstanceAppearances g_instance_appearances;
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
constexpr uint32_t kVisualCarPrimary  = 0x78u;        // VisualCar + 120
constexpr uint32_t kVisualCarHandles  = 0x21Cu;       // VisualCar + 540
constexpr uint32_t kVisualCarRecords  = 0x220u;       // VisualCar + 544
constexpr uint32_t kVisualCarCountPtr = 0x224u;       // VisualCar + 548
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

std::vector<uint32_t> compatible_stock_paints(uint32_t vehicle_id, const std::string& stem, bool career) {
    const uint32_t canonical = career && vehicle_id < 130u ? 800u + vehicle_id : vehicle_id;
    // Career numbers below 130 name a different car in the retail texture set
    // (Career 51 is the Rocket, texture 51 a Hurricane), so only offer the canonical ID.
    std::vector<uint32_t> compatible{canonical};
    for (const auto& car : session_catalog::vehicles()) {
        if (car.number != canonical || car.name != stem || car.is_trailer) continue;
        for(uint32_t id:session_catalog::paints(car.name))
            if(std::find(compatible.begin(),compatible.end(),id)==compatible.end())compatible.push_back(id);
        break;
    }
    // The selected car's own texture is valid even before the catalog finishes
    // initializing. Do not scan every car texture in the archive.
    return compatible;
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

// 0x189380 writes to the physics message at CarObject+4. 0x21BDF0
// reads that same offset from VisualCar+52. +60 points to the current
// frame's message, never to the CarObject that owns the appearance.
uint32_t visual_owner(uint32_t visual) {
    const uint32_t key=ee_r32(visual+52);
    const uint32_t count=ee_r32(0x003CE548u);
    if (count>battle_layout::kMaxCars*2) return 0;
    for (uint32_t i=0;i<count;++i) {
        const auto car=ee_r32(battle_layout::kCarObjList+4*i);
        if (sane(car,8) && ee_r32(car+4)==key) return car;
    }
    return 0;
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

// Model handles are render identities, not participant identities. If a model is
// shared by more than one live car, binding it would paint every instance. Leave
// that shared handle alone until the renderer supports per-instance appearance.
std::vector<uint32_t> collect_unshared_handles_for_car(uint32_t owner) {
    std::vector<uint32_t> handles, other_handles;
    if (!owner) return handles;
    VisualCarTraversal cars(false);
    for (uint32_t i = 0; i < cars.limit(); ++i) {
        const uint32_t vc = cars.entry(i);
        if (!sane(vc, kVisualCarSize)) continue;
        collect_model_handles_from_visual_car(vc, visual_owner(vc) == owner ? handles : other_handles);
    }
    std::erase_if(handles, [&](uint32_t handle) {
        return std::find(other_handles.begin(), other_handles.end(), handle) != other_handles.end();
    });
    return handles;
}

uint32_t career_vehicle_owner(uint32_t vehicle_id, int garage_slot) {
    if (!g_ram) return 0;
    const uint32_t current = guest_call(f_002E2EC8);
    const uint32_t active_slot = current < eod::Garage_GetCarCount() ? current : eod::Garage_GetActiveCarIndex();
    if (garage_slot < 0 || static_cast<uint32_t>(garage_slot) != active_slot) return 0;
    const auto* owned = eod::Garage_GetSlot(active_slot);
    if (!owned || owned->vehicle_id != vehicle_id) return 0;
    for (uint32_t i = 0; i < netplay_car::slot_count(); ++i) {
        const uint32_t car = netplay_car::car_of_slot(i);
        if (car && netplay_car::is_human(car) && (ee_r8(car + 0x250u) & 3u) == 0u) return car;
    }
    VisualCarTraversal cars(false);
    if (session_ee_state() == EEStateKind::CareerRoam && cars.limit() == 1u && sane(cars.entry(0), kVisualCarSize))
        return visual_owner(cars.entry(0));
    return 0;
}

std::vector<uint32_t> collect_model_handles_for_vehicle(uint32_t vehicle_id, int garage_slot) {
    if (!g_ram) return {};
    const uint32_t mc = ee_r32(kModelCtrlPtr);
    if (paint_studio::Studio::instance().is_open() && sane(mc, kModelCtrlSize)) {
        std::vector<uint32_t> handles;
        push_unique_valid_handle(handles, ee_r32(mc + kModelCtrlCarHdl));
        if (!handles.empty()) return handles;
    }
    return collect_unshared_handles_for_car(career_vehicle_owner(vehicle_id, garage_slot));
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
    const float vertical_rad = (basis_fov_deg >= 15.0f && basis_fov_deg <= 110.0f)
                                 ? (basis_fov_deg * (3.14159265358979323846f / 180.0f))
                                 : kDefaultStudioFovRad;
    // The retail projection expects the horizontal angle on the 4:3 source
    // viewport. Studio expresses the vertical angle. The retail matrix and
    // native feed apply the aspect correction, so convert exactly once.
    const float horizontal_rad=2.f*std::atan(std::tan(vertical_rad*.5f)*(4.f/3.f));
    guest_call_f3(port_0034E530, 0.5f, 1000.0f, horizontal_rad);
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

// Key names of the agent tools (input.key): letters, digits, F1-F12 and the names below.
bool key_name_to_vk(const std::string &key, int &vk) {
    if (key.size() == 1 && std::isalnum(static_cast<unsigned char>(key[0]))) {
        vk = std::toupper(static_cast<unsigned char>(key[0]));
        return true;
    }
    if (key.size() >= 2 && key.size() <= 3 && key[0] == 'f' && std::isdigit(static_cast<unsigned char>(key[1]))) {
        const int n = std::atoi(key.c_str() + 1);
        vk = 0x6F + n;
        return n >= 1 && n <= 12;
    }
    struct Name { const char *name; int vk; };
    static constexpr Name names[] = {{"enter", 0x0D}, {"escape", 0x1B}, {"esc", 0x1B}, {"space", 0x20}, {"tab", 0x09}, {"backspace", 0x08},
        {"delete", 0x2E}, {"home", 0x24}, {"end", 0x23}, {"left", 0x25}, {"up", 0x26}, {"right", 0x27}, {"down", 0x28}, {"pageup", 0x21},
        {"pagedown", 0x22}, {"[", 0xDB}, {"]", 0xDD}, {"-", 0xBD}, {"=", 0xBB}, {".", 0xBE}, {",", 0xBC}, {"shift", 0x10}, {"ctrl", 0x11}, {"alt", 0x12}};
    for (const auto &n : names) if (key == n.name) { vk = n.vk; return true; }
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
        headless_controller::held_keys.set(k.vk, false);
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
    if (!g_ram) return false;  // the page that asks for the disc: no game yet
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
    // kCurrentVehicleId is the retail Paint Shop request, which can be zero
    // or stale at Homebase. Report the owned vehicle identity instead.
    const uint32_t active_slot = guest_call(f_002E2EC8);
    out.career_current_vehicle_id = 0xFFFFFFFFu;
    if (native_garage::is_active() && native_garage::context().origin == native_garage::Origin::Career) {
        out.career_current_vehicle_id = studio.vehicle_id();
    } else if (active_slot < out.career_garage_count) {
        if (const auto* owned = eod::Garage_GetSlot(active_slot))
            out.career_current_vehicle_id = owned->vehicle_id;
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
            return paint_studio::Studio::instance().open(vehicle_id, garage_slot, stem, model_handle,
                compatible_stock_paints(vehicle_id,stem,garage_slot>=0));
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
        ops.paint_perf_json = [](bool reset) -> std::string {
            auto &studio = paint_studio::Studio::instance();
            const auto cost = studio.repaint_cost();
            if (reset) studio.reset_repaint_cost();
            char text[192];
            std::snprintf(text, sizeof(text), "{\"repaints\":%llu,\"total_ms\":%.3f,\"max_ms\":%.3f,\"uploaded_texels\":%llu}",
                          static_cast<unsigned long long>(cost.repaints), cost.total_ms, cost.max_ms,
                          static_cast<unsigned long long>(cost.uploaded_texels));
            return text;
        };
        ops.paint_verify_json = []() -> std::string {
            const auto check = paint_studio::Studio::instance().verify_repaint();
            char text[192];
            std::snprintf(text, sizeof(text), "{\"identical\":%s,\"body_texels\":%zu,\"material_texels\":%zu,\"bumper_texels\":%zu}",
                          check.body + check.material + check.bumpers ? "false" : "true", check.body, check.material, check.bumpers);
            return text;
        };
        eod::live_link::set_paint_bridge_ops(ops);

        eod::live_link::WorldBridgeOps wops{};
        wops.get_world_state = fill_world_state;
        wops.input_tap = [](const std::string &button, int frames) -> bool {
            if (button.starts_with("pad_") || (button.size() > 3 && button[0] == 'p' && button[2] == '.')) return headless_controller::tap(button, frames);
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
        wops.ui_pointer=[](int x,int y,int action,int button) -> bool {
            if(!headless_controller::enabled())return false;
            overlay_mouse_move(static_cast<float>(x),static_cast<float>(y));
            if(action)overlay_mouse_button_ex(button,action==1);
            return true;
        };
        wops.ui_text=[](const std::string& utf8) -> bool {
            if(!headless_controller::enabled())return false;
            overlay_paste(utf8.c_str());return true;
        };
        wops.ui_wheel = [](float notches) -> bool {
            if (!headless_controller::enabled()) return false;
            overlay_mouse_wheel(notches);
            return true;
        };
        wops.input_pad = [](int port, const std::vector<eod::live_link::PadStep> &steps) -> bool {
            if (!headless_controller::enabled() || port < 0 || (port > 0 && port >= headless_controller::virtual_pads())) return false;
            std::vector<HostPadState> states;
            for (const auto &step : steps) {
                HostPadState state;
                state.connected = !step.unplugged;
                for (const auto &name : step.buttons) {
                    const auto button = headless_controller::state_for(name);
                    if (!button || !button->buttons) return false;  // sticks have their own fields
                    state.buttons |= button->buttons;
                    for (int i = 0; i < 12; ++i) state.pressure[i] = std::max(state.pressure[i], button->pressure[i]);
                }
                const auto stick = [](float v) { return static_cast<uint8_t>(std::lround(v < 0 ? 128 + v * 128 : 128 + v * 127)); };
                state.lx = stick(step.lx); state.ly = stick(step.ly); state.rx = stick(step.rx); state.ry = stick(step.ry);
                state.pressure[10] = std::max(state.pressure[10], static_cast<uint8_t>(std::lround(step.lt * 255)));
                state.pressure[11] = std::max(state.pressure[11], static_cast<uint8_t>(std::lround(step.rt * 255)));
                states.push_back(state);
            }
            for (size_t n = 0; n < states.size(); ++n)
                if (!headless_controller::tap_queue(port).enqueue(states[n], steps[n].frames)) return false;
            return true;
        };
        wops.input_key = [](const std::string &key, int frames, bool ctrl, bool shift, bool alt) -> bool {
            int vk = 0;
            if (!headless_controller::enabled() || !key_name_to_vk(key, vk)) return false;
            std::vector<int> held;
            if (ctrl) held.push_back(0x11);
            if (shift) held.push_back(0x10);
            if (alt) held.push_back(0x12);
            for (int modifier : held) overlay_key(modifier, true);
            overlay_key(vk, true);
            held.insert(held.begin(), vk);
            std::lock_guard<std::mutex> lk(g_input_mu);
            for (int k : held) {
                headless_controller::held_keys.set(k, true);
                const auto same = std::find_if(g_pending_keys.begin(), g_pending_keys.end(), [&](const PendingKeyRelease &p) { return p.vk == k; });
                if (same != g_pending_keys.end()) same->remaining_frames = std::max(same->remaining_frames, frames);   // still down: held longer
                else g_pending_keys.push_back({k, frames, false});
            }
            return true;
        };
        wops.input_idle = []() -> bool {
            std::lock_guard<std::mutex> lk(g_input_mu);
            bool idle = g_pending_keys.empty() && g_pending_mouse.empty();
            for (int port = 0; port < 4; ++port) idle &= headless_controller::tap_queue(port).idle();
            return idle;
        };
        wops.tick_inputs = tick_live_link_inputs;
        wops.online_state = netplay::report_json;
        eod::live_link::set_world_bridge_ops(wops);
        session_set_paint_sync_hook(eod_paintkit_sync_bindings);
    }
} g_paint_bridge_registrar;

struct SlotBindCache {
    uint32_t vehicle_id = 0;
    uint32_t owner = 0;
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

struct RaceSeatBinding {
    uint32_t vehicle_id = 0;
    uint32_t owner = 0;
    int storage_slot = 0;
    uint64_t livery_id = 0;
    bool checked = false;
    std::vector<uint32_t> handles;
};
std::array<RaceSeatBinding, 4> g_race_seat_bindings{};
uint32_t g_race_model_table = 0;
uint32_t g_race_car_info_table = 0;

void clear_race_binding(RaceSeatBinding& binding) {
    g_instance_appearances.erase(binding.owner, binding.livery_id);
    for (uint32_t handle : binding.handles) {
        if (binding.livery_id && native::resolve_model_livery(handle) == binding.livery_id)
            native::bind_model_livery(handle, 0);
    }
    binding = {};
}

void bind_race_seats(EEStateKind mode) {
    if (!g_ram || paint_studio::Studio::instance().is_open()) return;
    const bool online = mode == EEStateKind::OnlineMatch;
    const bool split = mode == EEStateKind::SplitScreen;
    const auto& match = session_pending_offline();
    if ((!online && !split && mode != EEStateKind::SoloAction) || (!online && !match.active)) {
        for (auto& binding : g_race_seat_bindings) clear_race_binding(binding);
        return;
    }
    sync_studio_game_data_root();
    const uint32_t model_table = ee_r32(kModelTablePtr);
    const uint32_t car_info_table = ee_r32(kCarMgrPtrAddr);
    if (g_race_model_table != model_table || g_race_car_info_table != car_info_table) {
        for (auto& binding : g_race_seat_bindings) clear_race_binding(binding);
        g_race_model_table = model_table;
        g_race_car_info_table = car_info_table;
    }
    // The offline transition contains the precise car selected for each local
    // pad. Online only the local primary driver's selection is available here.
    const uint32_t online_vehicle = online ? netplay::session().snapshot().car_pic : 0;
    auto& studio = paint_studio::Studio::instance();
    std::array<bool, 4> seen{};
    for (uint32_t i = 0; i < netplay_car::slot_count(); ++i) {
        const uint32_t owner = netplay_car::car_of_slot(i);
        if (!owner || !netplay_car::is_human(owner)) continue;
        const uint32_t seat = ee_r8(owner + 0x250u) & 3u;
        if (online && seat != 0u) continue;
        if (!online && seat >= static_cast<uint32_t>(std::clamp(match.humans, 1, 4))) continue;
        const uint32_t id = online ? online_vehicle : match.seat_vehicles[seat];
        const int storage_slot = online ? -7 : split ? -3 - static_cast<int>(seat) : -2;
        if (!id) continue;
        const std::string stem = lookup_car_stem_exact(id);
        if (stem.empty()) continue;
        // A fallback race selection may have changed the model if two local
        // seats chose the same stock number. Only apply to the matching model.
        const uint32_t stem_addr = car_info_table + i * kCarInfoStride + kCarInfoStemOff;
        if (!car_info_table || !sane(stem_addr, 32u) || !iequals_ascii(read_guest_string(stem_addr, 32), stem)) continue;
        seen[seat] = true;
        const auto handles = collect_unshared_handles_for_car(owner);
        RaceSeatBinding& cache = g_race_seat_bindings[seat];
        if (cache.checked && cache.vehicle_id == id && cache.owner == owner && cache.storage_slot == storage_slot && cache.handles == handles) continue;
        clear_race_binding(cache);
        cache.vehicle_id = id;
        cache.owner = owner;
        cache.storage_slot = storage_slot;
        cache.handles = handles;
        cache.checked = true;
        cache.livery_id = studio.upload_saved_livery_for_car(id, storage_slot, stem);
        if (cache.livery_id) {
            g_instance_appearances.set(owner, cache.livery_id);
            // Unique model handles also carry appearance to standalone damaged
            // panels. The body scope itself is always per owner.
            for (uint32_t handle : handles) native::bind_model_livery(handle, cache.livery_id);
            LOG(LOG_CORE, "[GARAGE] restored local race appearance seat=%u vehicle=%u handles=%zu", seat, id, handles.size());
        }
    }
    for (size_t seat = 0; seat < seen.size(); ++seat) {
        if (!seen[seat]) clear_race_binding(g_race_seat_bindings[seat]);
    }
}

void clear_career_binding(SlotBindCache& cache) {
    g_instance_appearances.erase(cache.owner, cache.livery_id);
    for (uint32_t handle : cache.handles) {
        if (cache.livery_id && native::resolve_model_livery(handle) == cache.livery_id)
            native::bind_model_livery(handle, 0);
    }
    cache = {};
}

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
        for (auto& cache : g_slot_bind_cache) clear_career_binding(cache);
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
            clear_career_binding(cache);
            cache.vehicle_id = s->vehicle_id;
        }
        if (!force_reload && !cache.has_file) continue;

        const uint32_t owner = career_vehicle_owner(s->vehicle_id, static_cast<int>(slot));
        const std::vector<uint32_t> handles = collect_unshared_handles_for_car(owner);
        if (!force_reload && handles == cache.handles && owner == cache.owner && cache.livery_id != 0u) continue;
        clear_career_binding(cache);
        cache.vehicle_id = s->vehicle_id;
        if (!owner) {
            ++deferred_cars;
            continue;
        }
        const std::string car_stem = resolve_car_stem(s->vehicle_id);
        const uint64_t lid = studio.upload_saved_livery_for_car(s->vehicle_id, static_cast<int>(slot), car_stem);
        if (lid) {
            g_instance_appearances.set(owner, lid);
            for (uint32_t handle : handles) native::bind_model_livery(handle, lid);
            cache.owner = owner;
            cache.handles = handles;
            cache.livery_id = lid;
            cache.has_file = true;
            ++bound_cars;
            bound_handles += static_cast<uint32_t>(handles.size());
            LOG(LOG_CORE, "[PAINT_STUDIO] bound saved Career livery (vehicle_id=%u, slot=%u, stem=%s, livery_id=0x%08llX, lod_handles=%zu)",
                s->vehicle_id, slot, car_stem.c_str(), static_cast<unsigned long long>(lid), handles.size());
        } else {
            cache.has_file = false;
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
    const auto mode = session_ee_state();
    if (mode == EEStateKind::CareerRoam || mode == EEStateKind::CareerHub || mode == EEStateKind::CareerEve) {
        bind_race_seats(mode); // clears retired race instances
        bind_saved_liveries_pass(false);
    } else {
        for (auto& cache : g_slot_bind_cache) clear_career_binding(cache);
        bind_race_seats(mode);
    }
}

// f_002D4698(): legacy PS2 256x256 Pant memory card bake (retired; replaced in config/hle.txt).
extern "C" void f_002D4698(void) {
}

// f_002D5180(): replaces legacy pkit_*.lyt MenuRun loop inside f_002D5390 (called right after
// retail f_002D4278 + f_002CE538 loaded paintkit.res, shopshad.tex, and template structs).
// Because legacy MenuRun's "car_model" widget init is skipped, we trigger model_control's own
// loader (mc+0x70/0x74 "mid" + f_002AE248 -> f_002AFB18) to load %s.car/low1.mod into mc+0x44
// and paintkit.res/paint.mod into mc+0x6C without touching mc+0x10 (null widget ptr).
extern "C" void f_002D5180_orig(void);
extern "C" void f_002D5180(void) {
    if (!g_ram) return;
    if (original_menus_for_test()) { f_002D5180_orig(); return; }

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
    if (studio.open(vehicle_id, garage_slot, car_stem, pg_model_handle,
        compatible_stock_paints(vehicle_id,car_stem,true))) {
        g_garage_request = {native_garage::Origin::Career, vehicle_id, 0, car_stem};
        g_garage_page = native_garage::Page::PaintShop;
        g_garage_selected_slot = garage_slot;
        g_garage_active = true;
        g_garage_compat_scene = true;
        native_garage::set_damage_preview(studio,false);
        studio.set_preview_lighting(paint_studio::PreviewLighting::Garage);
        overlay_platform_set_cursor_unlocked(true);
        uint64_t last_us = platform_time_us();
        while (studio.is_open()) {
            if (session_unwind_active()) {
                studio.keep_unsaved_work();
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
        g_garage_active = false;
        g_garage_compat_scene = false;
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

    LOG(LOG_CORE, "[PAINT_STUDIO] returning to port_002D5760 teardown (vehicle_id=%u, slot=%d)", vehicle_id, garage_slot);
}

// f_002D5760(): wraps retail PaintShopRun so f_002D4278 loads paintkit.res/paint.mod + car,
// f_002D5180 runs native C++20 Paint Studio, f_002D4698 skips legacy Pant bake, and f_002D4170
// + f_002DDFB8 tear down cleanly and reload Homebase without CarTypeIsReal: 0.
extern "C" void f_002D5760(void) {
    if (!g_ram) return;

    port_002D5760();

    // Clear Sweeny's Garage reopen & hub-exit flags so returning to CareerRun doesn't auto-reopen.
    ee_w32(kSweenyReopenFlag, 0u);
    guest_call(f_002E2F00, 0u);
    ee_w32(kCareerAbortFlag, 0u);
    ee_w32(kHubExitPending, 0u);

    // Homebase has been reloaded by f_002DDFB8 inside port_002D5760(); bind newly saved liveries.
    eod_paintkit_restore_all();
    LOG(LOG_CORE, "[PAINT_STUDIO] exited retail Paint Garage cleanly to Homebase");
}

// f_0034E8D0(pillarbox_enable, ...): suppresses 4:3 black-bar pillarbox quads while
// Paint Studio or retail Paintkit (template control* != 0) is active.
extern "C" void f_0034E8D0(void) {
    if (paint_studio::Studio::instance().is_open() || (g_ram && ee_r32(kTemplateCtrlPtr) != 0u)) {
        g_ee.r[4].ud[0] = 0;
    }
    port_0034E8D0();
}

namespace native_garage {
namespace {

constexpr int direct_slot(Origin origin, int seat) {
    switch (origin) {
    case Origin::Solo: return -2;
    case Origin::SplitScreen: return -3 - seat;
    case Origin::Online: return -7;
    case Origin::Career: return -1;
    }
    return -1;
}

const session_catalog::Vehicle* selected_catalog_vehicle() {
    // Career ownership identifies a vehicle independently of its race paint ID.
    uint32_t id = g_garage_request.vehicle_id;
    if (g_garage_request.origin == Origin::Career && id < 130u) id += 800u;
    for (const auto& car : session_catalog::vehicles()) {
        if (car.number == id) return &car;
    }
    return nullptr;
}

// The loaded catalog has four arrays of 0x78-byte records. The exact fields
// below follow the asset-reader and purchase paths, not the old guessed
// CatalogPart struct. See f_002DE518, f_002DFE38, f_002DFC68, f_002DE288.
constexpr uint32_t kPartGroups = 0x004AAF78u;
constexpr uint32_t kPartCounts = 0x004AAF88u;
constexpr uint32_t kVehiclePriceTable = 0x003D93C0u;
constexpr uint32_t kPartStride = 0x78u;
constexpr uint32_t kMaxPartRecords = 63u; // allocation 0x1D88 in catalog loader

using mechanical::Upgrade;

std::string category_label(uint32_t value) {
    static constexpr const char* labels[] = {"Engine", "Suspension", "Weight / aero", "Brakes", "Chassis reinforcement"};
    return value < std::size(labels) ? labels[value] : "Performance";
}

const std::vector<retail_parts::CatalogEntry>& original_catalog() {
    static std::string root;
    static std::vector<retail_parts::CatalogEntry> cache;
    const auto current = paint_studio::Studio::instance().game_data_root();
    if (root != current) {
        root = current;
        cache = retail_parts::read_catalog(host_path(root));
    }
    return cache;
}

const std::vector<retail_parts::Inspection>& original_stock() {
    static std::string root, stem;
    static std::vector<retail_parts::Inspection> cache;
    const auto current = paint_studio::Studio::instance().game_data_root();
    if (root != current || stem != g_garage_request.car_stem) {
        root = current;
        stem = g_garage_request.car_stem;
        cache = retail_parts::inspect_stock(host_path(root), stem);
    }
    return cache;
}

std::vector<Upgrade> catalog_upgrades(uint32_t chassis_class, uint32_t vehicle_id) {
    std::vector<Upgrade> result;
    if (chassis_class >= 4 || vehicle_id >= 130 || !sane(kVehiclePriceTable, 4)) return result;
    const uint32_t prices = ee_r32(kVehiclePriceTable);
    if (!sane(prices, (vehicle_id + 1) * 0x14u)) return result;
    const auto car_price = static_cast<int32_t>(ee_r32(prices + vehicle_id * 0x14u + 8u));
    if (car_price < 0) return result;
    const uint32_t base = ee_r32(kPartGroups + 4u * chassis_class);
    const uint32_t count = ee_r32(kPartCounts + 4u * chassis_class);
    if (!count || count > kMaxPartRecords || !sane(base, count * kPartStride)) return result;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t rec = base + i * kPartStride;
        Upgrade part;
        part.key = ee_r32(rec + 0x14u);
        part.category = ee_r32(rec + 0x1Cu);
        // Original inventory stores signed byte identifiers. Reject unrepresentable
        // values until the save schema is replaced alongside the vehicle build.
        if (part.key > 127u || part.category > 127u) continue;
        uint32_t multiplier_bits = ee_r32(rec + 0x10u);
        float multiplier;
        std::memcpy(&multiplier, &multiplier_bits, sizeof(float));
        // f_002DFC68: single precision multiply, add 0.5, convert to integer.
        const float quote = std::floor(multiplier * static_cast<float>(car_price) + 0.5f);
        if (!std::isfinite(quote) || quote < 0 || static_cast<double>(quote) > std::numeric_limits<int32_t>::max()) continue;
        part.cost = static_cast<int>(quote);
        part.name = read_guest_string(ee_r32(rec), 96);
        part.detail = read_guest_string(ee_r32(rec + 8u), 240);
        if (!retail_parts::authentic(original_catalog(), chassis_class, part.category, part.name)) continue;
        bool valid = true;
        for (size_t field = 0; field < part.delta.size(); ++field) {
            // tuning fields +4..+56 and +64 receive additive catalog deltas.
            // +60 is not changed by native purchase/removal. +68 is unchanged.
            const uint32_t offset = static_cast<uint32_t>((field + 1) * sizeof(float));
            if (offset == 60u || offset == 68u) continue;
            const uint32_t bits = ee_r32(rec + 0x2Cu + offset);
            std::memcpy(&part.delta[field], &bits, sizeof(float));
            if (!std::isfinite(part.delta[field])) { valid = false; break; }
        }
        if (valid) result.push_back(std::move(part));
    }
    return result;
}

// Read only a validated loaded Career snapshot. The historical part records
// contain vehicle IDs in byte 1, so duplicate IDs cannot yet distinguish owners.
struct PartContext {
    uint32_t save_addr = 0;
    eod::CDBupgr save{};
    int slot = -1;
    uint32_t id = 0;
    std::vector<Upgrade> catalog;
    std::string error;
};

PartContext part_context() {
    PartContext c;
    if (!is_active() || g_garage_request.origin != Origin::Career) {
        c.error = "Mechanical upgrades are available on owned Career cars.";
        return c;
    }
    c.slot = g_garage_selected_slot;
    c.id = g_garage_request.vehicle_id;
    c.save_addr = ee_r32(kCDBupgrPtr);
    if (c.slot < 0 || c.slot >= 4 || c.id > 127 || !sane(c.save_addr, sizeof(c.save))) {
        c.error = "This car needs the expanded native parts inventory before upgrades can be installed.";
        return c;
    }
    std::memcpy(&c.save, ee_ptr(c.save_addr), sizeof(c.save));
    if (c.save.car_count > 4u || c.save.part_count > std::size(c.save.parts) ||
        static_cast<uint32_t>(c.slot) >= c.save.car_count || c.save.cars[c.slot].vehicle_id != c.id) {
        c.error = "Vehicle ownership changed. Reopen the Garage.";
        return c;
    }
    uint32_t duplicates = 0;
    const uint32_t owned_count = eod::Garage_GetCarCount();
    for (uint32_t i = 0; i < owned_count; ++i) {
        const auto* car = eod::Garage_GetSlot(i);
        if (car && car->vehicle_id == c.id) ++duplicates;
    }
    if (duplicates != 1u) {
        c.error = "Identical owned cars require individual native parts identities.";
        return c;
    }
    const auto* car = selected_catalog_vehicle();
    if (!car || car->is_trailer || car->car_class >= 4u) {
        c.error = "No validated mechanical parts catalog for this vehicle.";
        return c;
    }
    c.catalog = catalog_upgrades(car->car_class, c.id);
    if (c.catalog.empty()) c.error = "No compatible upgrades are loaded for this car.";
    return c;
}


} // namespace

int design_slot(Origin origin, int seat) { return direct_slot(origin, seat); }

bool open_from_menu(const Request& request, std::string& error) {
    auto& studio = paint_studio::Studio::instance();
    if (studio.is_open()) { error = "Finish editing the current car first."; return false; }
    if (request.seat < 0 || request.seat >= 4 || request.input_port < -1 || request.input_port >= 4) {
        error = "Invalid player seat or input device."; return false;
    }
    Request selected = request;
    int slot = direct_slot(request.origin, request.seat);
    if (request.origin == Origin::Career) {
        const auto mode = session_ee_state();
        if ((mode != EEStateKind::CareerRoam && mode != EEStateKind::CareerHub) || session_unwind_active()) {
            error = "Return to Career free roam first."; return false;
        }
        const uint32_t active = guest_call(f_002E2EC8);
        const uint32_t preferred = active < eod::Garage_GetCarCount() ? active : eod::Garage_GetActiveCarIndex();
        if (preferred >= eod::Garage_GetCarCount()) { error = "No selected owned car."; return false; }
        const auto* owned = eod::Garage_GetSlot(preferred);
        if (!owned) { error = "Selected owned car is unavailable."; return false; }
        selected.vehicle_id = owned->vehicle_id;
        selected.car_stem = resolve_car_stem(selected.vehicle_id);
        slot = static_cast<int>(preferred);
    } else {
        const auto exact = lookup_car_stem_exact(request.vehicle_id);
        if (exact.empty()) { error = "Selected car is no longer in the vehicle catalog."; return false; }
        selected.car_stem = exact;
    }
    if (!selected.vehicle_id || selected.vehicle_id == kInvalidModelHandle || selected.car_stem.empty()) {
        error = "Choose a compatible vehicle first."; return false;
    }
    sync_studio_game_data_root();
    // Keep the game world and VisualCar alive. The archive mesh in Studio
    // serves UV picking only. No scene transition, reload or model swap.
    uint32_t owner = 0;
    native::InteriorPlacement bay{};
    if (selected.origin == Origin::Career) {
        if (session_ee_state()!=EEStateKind::CareerRoam) { error="Enter the garage during Career free roam."; return false; }
        if (ee_r32(kScreenFade)) {  // pausing while Career is still arriving would leave the room black: tick() opens it
            paint_after_arrival = true;
            return true;
        }
        owner = career_vehicle_owner(selected.vehicle_id,slot);
        netplay_car::State car;
        LOG(LOG_CORE, "[garage] Career slot=%d id=%u stem=%s owner=%08x",slot,selected.vehicle_id,selected.car_stem.c_str(),owner);
        if (!owner || !netplay_car::read(owner,car) || netplay::session().active()) {
            error = "Enter Drive Around with your owned car before opening the Garage.";
            return false;
        }
        bay=paint_room(studio.game_data_root(),car.pose);
        if (!bay.model) {
            error="Could not load paint.mod and its textures from PAINTKIT.RES.";
            return false;
        }
    }
    if (!studio.open(selected.vehicle_id, slot, selected.car_stem, kInvalidModelHandle,
        compatible_stock_paints(selected.vehicle_id,selected.car_stem,selected.origin==Origin::Career)) || studio.mesh_triangle_count() == 0) {
        if (studio.is_open()) studio.close(false);
        error = "The selected car has no accessible editable body mesh.";
        return false;
    }
    // Invalidate the previous completed match's cache. The editor operates on
    // its scratch identity; a later launch reads the newly applied revision.
    if (selected.origin != Origin::Career) {
        for (auto& binding : g_race_seat_bindings) clear_race_binding(binding);
    }
    native::active_interior=bay;
    std::vector<paint_studio::Studio::RoomTriangle> walls;
    if (bay.model) {
        const auto& room=*bay.model;
        for (const auto& part:room.parts) for (uint32_t i=0;i+2<part.index_count;i+=3) {
            auto& wall=walls.emplace_back();
            for (int k=0;k<3;++k) std::copy_n(room.vertices[part.base_vertex+room.indices[part.first_index+i+k]].p,3,wall[k].begin());
        }
    }
    studio.set_room(std::move(walls));
    g_live_owner = owner;
    g_live_body_drawn = false;
    g_applied_revision = studio.applied_preview_revision();
    g_applied_design = studio.design_id();
    g_paused_by_studio = owner && ee_r32(kGaragePause)==0;
    if (g_paused_by_studio) ee_w32(kGaragePause,1);
    g_garage_request = std::move(selected);
    g_garage_selected_slot = slot;
    g_garage_page = owner ? Page::PaintShop : Page::Garage;
    g_garage_active = true;
    g_garage_compat_scene = false;
    set_damage_preview(studio,false);
    studio.set_preview_lighting(paint_studio::PreviewLighting::Garage);
    error.clear();
    return true;
}

void set_remote_appearance(uint32_t owner, uint64_t livery_id) {
    if (!livery_id || sane(owner, 0x1C34u)) g_instance_appearances.set(owner, livery_id);
}

const Request& context() { return g_garage_request; }
bool is_active() { return g_garage_active && paint_studio::Studio::instance().is_open(); }
uint32_t live_owner() { return is_active() ? g_live_owner : 0; }
bool live_body_matrix(float out[12]) {
    if (!live_owner() || !g_live_body_drawn) return false;
    std::copy(g_live_body.begin(), g_live_body.end(), out);
    return true;
}
bool uses_compatibility_scene() { return g_garage_compat_scene; }
Page page() { return g_garage_page; }
void set_page(Page value) { if (is_active()) g_garage_page = value; }

// Allow the retail modal to release the car and restore its transform
// before freezing it for the studio camera.
static int pending_paint_frames = 0;
void request_paint_after_menu() { pending_paint_frames = 2; }

void tick() {
    if (paint_after_arrival) {
        if (session_ee_state() != EEStateKind::CareerRoam || session_unwind_active()) {
            paint_after_arrival = false;
        } else if (!ee_r32(kScreenFade)) {
            paint_after_arrival = false;
            std::string reason;
            if (!open_from_menu({Origin::Career}, reason))
                LOG(LOG_CORE, "[garage] Career Paint selection failed: %s", reason.c_str());
        }
    }
    if (pending_paint_frames) {
        const uint32_t home = g_ram ? ee_r32(0x003CDA04u) : 0;
        if (!sane(home, 3068) || session_unwind_active()) {
            pending_paint_frames = 0;
        } else if (ee_r32(0x003CDA00u) == 9 && ee_r32(home + 3064) && --pending_paint_frames == 0) {
            std::string reason;
            if (!open_from_menu({Origin::Career}, reason))
                LOG(LOG_CORE, "[garage] Career Paint selection failed: %s", reason.c_str());
        }
    }
    if (!g_garage_active || g_garage_compat_scene) return;
    auto& studio = paint_studio::Studio::instance();
    const auto mode = session_ee_state();
    static uint64_t last_camera_tick = 0;
    const uint64_t now = platform_time_us();
    const float dt = last_camera_tick && now > last_camera_tick ?
        std::clamp(static_cast<float>(now - last_camera_tick) * 1e-6f, 0.0f, 0.1f) : 1.0f / 60.0f;
    last_camera_tick = now;
    if (studio.is_open()) studio.tick_camera(dt);
    const bool lost_owner = g_live_owner &&
        (mode != EEStateKind::CareerRoam || career_vehicle_owner(g_garage_request.vehicle_id,g_garage_selected_slot)!=g_live_owner);
    if (g_paused_by_studio && !lost_owner && studio.is_open() && !ee_r32(kGaragePause))
        ee_w32(kGaragePause,1);
    if (g_live_owner && !lost_owner && studio.is_open() &&
        g_applied_revision != studio.applied_preview_revision()) {
        // Keep comparison tied to the last applied texture even as the
        // working texture changes again in this same editing session.
        const auto saved = studio.upload_saved_livery_for_car(studio.vehicle_id(),g_garage_selected_slot,studio.car_stem());
        if (saved) g_instance_appearances.set(g_live_owner,saved);
        g_applied_revision = studio.applied_preview_revision();
        g_applied_design = studio.design_id();
    }
    const bool room_left = g_garage_request.origin == Origin::Online && !netplay::session().active();
    if (studio.is_open() && (lost_owner || room_left || session_unwind_active() || mode == EEStateKind::OnlineMatch ||
        mode == EEStateKind::CareerEve || mode == EEStateKind::SoloAction || mode == EEStateKind::SplitScreen)) {
        // The caller has started an event or disconnected. Preserve authoring
        // work as a draft before allowing the runtime transition to continue.
        if (!studio.keep_unsaved_work()) return;
        studio.close(false);
    }
    if (!studio.is_open()) {
        if (g_paused_by_studio && mode == EEStateKind::CareerRoam && g_ram && ee_r32(kGaragePause)==1) ee_w32(kGaragePause,0);
        // Re-enter the same retail Upgrades / Paint / Drive chooser for
        // either entry point. Only Drive hands controls back to free roam.
        if (g_live_owner && !lost_owner && !session_unwind_active()) {
            career_warp_arm(4,-1,1);
            career_leave_hub_menu();
        }
        g_paused_by_studio = false;
        inspection_light = {};
        native::active_interior={};
        g_live_owner = 0;
        if (g_garage_request.origin == Origin::Career && g_ram) bind_saved_liveries_pass(true);
        set_damage_preview(studio,false);
        g_garage_active = false;
        g_garage_selected_slot = -1;
        g_garage_page = Page::Garage;
    }
}

std::vector<VehicleChoice> vehicles() {
    if (!is_active()) return {};
    std::vector<VehicleChoice> list;
    if (g_garage_request.origin != Origin::Career || g_garage_compat_scene) {
        list.push_back({g_garage_selected_slot, g_garage_request.vehicle_id, g_garage_request.car_stem, true});
        return list;
    }
    const uint32_t count = eod::Garage_GetCarCount();
    for (uint32_t i = 0; i < count; ++i) {
        const auto* car = eod::Garage_GetSlot(i);
        if (!car || !car->vehicle_id || car->vehicle_id == kInvalidModelHandle) continue;
        list.push_back({static_cast<int>(i), car->vehicle_id, resolve_car_stem(car->vehicle_id),
                        static_cast<int>(i) == g_garage_selected_slot});
    }
    return list;
}

bool select_owned_car(int slot, std::string& error) {
    if (!is_active() || g_garage_request.origin != Origin::Career || g_garage_compat_scene) {
        error = "Return to the vehicle selector to choose another car."; return false;
    }
    if (slot == g_garage_selected_slot) return true;
    if (live_owner()) { error="Switch cars in Career before editing another vehicle."; return false; }
    auto& studio = paint_studio::Studio::instance();
    if (studio.is_dirty()) { error = "Save or discard this working livery before changing cars."; return false; }
    if (slot < 0 || static_cast<uint32_t>(slot) >= eod::Garage_GetCarCount()) { error = "This car is no longer owned."; return false; }
    const auto* owned = eod::Garage_GetSlot(static_cast<uint32_t>(slot));
    if (!owned || !owned->vehicle_id) { error = "Selected car is unavailable."; return false; }
    const std::string stem = resolve_car_stem(owned->vehicle_id);
    const uint32_t id = owned->vehicle_id;
    const Request previous = g_garage_request;
    const int previous_slot = g_garage_selected_slot;
    studio.close(false);
    if (!studio.open(id, slot, stem, kInvalidModelHandle,compatible_stock_paints(id,stem,true)) || studio.mesh_triangle_count() == 0) {
        if (studio.is_open()) studio.close(false);
        studio.open(previous.vehicle_id, previous_slot, previous.car_stem, kInvalidModelHandle,
            compatible_stock_paints(previous.vehicle_id,previous.car_stem,true));
        error = "This car has no accessible editable body mesh.";
        return false;
    }
    g_garage_request.vehicle_id = id;
    g_garage_request.car_stem = stem;
    g_garage_selected_slot = slot;
    g_garage_page = Page::Garage;
    set_damage_preview(studio,false);
    studio.set_preview_lighting(paint_studio::PreviewLighting::Garage);
    return true;
}

std::vector<PartStatus> parts() {
    const PartContext c = part_context();
    std::vector<PartStatus> result;
    // The actual Career shop upgrades have a real installation transaction.
    if (c.error.empty()) for (const auto& upgrade : c.catalog) {
        int quote = 0;
        std::string reason;
        const bool available = mechanical::quote(c.save, c.slot, c.catalog, upgrade,
            g_config.career_multistage_upgrades, g_config.career_free_swap, quote, reason);
        std::string details = upgrade.detail;
        if (!reason.empty()) details += (details.empty() ? "" : " · ") + reason;
        const int installed = mechanical::installed_index(c.save,c.id,upgrade.category);
        const bool already_installed = installed >= 0 && c.save.parts[installed].part_id == upgrade.key;
        result.push_back({category_label(upgrade.category), upgrade.name, std::move(details), upgrade.key, quote, available, false, already_installed});
    }
    // Original parts may be inspected in every entry context.
    for (const auto& stock : original_stock()) {
        std::string detail = "Fixed original assembly. Inspect its actual specifications.";
        if (!c.error.empty()) detail += " " + c.error;
        result.push_back({"Stock assembly", stock.name, std::move(detail), stock.key, 0, false, true, true});
    }
    if (result.empty() && !c.error.empty()) result.push_back({"Parts", "Unavailable", c.error, 0, 0, false});
    return result;
}

PartFit inspect_part(uint32_t key) {
    PartFit fit;
    if (key >= retail_parts::kStockFront) {
        for (const auto& stock : original_stock()) if (stock.key == key) {
            fit.name = stock.name;
            fit.compatibility = "Installed original vehicle assembly";
            fit.effects = stock.values;
            fit.inspection_only = true;
            fit.already_installed = true;
            fit.artwork_compatibility = "Inspection preserves the selected vehicle and artwork. The retail shop has no cosmetic replacement for this component.";
            return fit;
        }
        fit.compatibility = "Stock component unavailable for the selected vehicle.";
        fit.inspection_only = true;
        return fit;
    }
    const auto c = part_context();
    if (!c.error.empty()) { fit.compatibility = c.error; return fit; }
    const auto* upgrade = mechanical::find(c.catalog, key);
    if (!upgrade) { fit.compatibility = "Part is no longer in the compatible catalog."; return fit; }
    fit.name = upgrade->name;
    fit.balance_before = fit.balance_after = c.save.money;
    const int installed = mechanical::installed_index(c.save,c.id,upgrade->category);
    fit.already_installed = installed >= 0 && c.save.parts[installed].part_id == upgrade->key;
    fit.artwork_compatibility = "Compatible with the current artwork. Retail upgrades change tuning only; the assembled body, component UVs and painting layout are retained.";
    auto candidate = c.save;
    std::string reason;
    fit.can_install = mechanical::quote(c.save,c.slot,c.catalog,*upgrade,
        g_config.career_multistage_upgrades,g_config.career_free_swap,fit.price,reason);
    if (!fit.can_install) { fit.compatibility = reason; return fit; }
    if (!mechanical::apply(candidate,c.slot,c.catalog,key,g_config.career_multistage_upgrades,
            g_config.career_free_swap,reason)) {fit.can_install=false;fit.compatibility=reason;return fit;}
    fit.balance_after = candidate.money;
    fit.compatibility = "Original retail mechanical upgrade. The same vehicle and fitted stock assembly remain in the Garage.";
    const auto& before = c.save.cars[c.slot].tuning;
    const auto& after = candidate.cars[c.slot].tuning;
    // f_002DE518 names these fields explicitly in the catalogue loader;
    // older CarTuningBlock member names do not match the retail offsets.
    static constexpr std::pair<unsigned,const char*> fields[] = {
        {4,"Power"}, {8,"Redline"}, {12,"Peak torque RPM"}, {16,"RPM scale"},
        {20,"Mass"}, {24,"Drag"}, {28,"Peak power RPM"}, {32,"Front grip"}, {36,"Rear grip"},
        {40,"Front downforce"}, {44,"Rear downforce"}, {48,"Front compliance"},
        {52,"Rear compliance"}, {56,"Braking"}, {64,"Damage scale"}
    };
    for (const auto& [offset,label] : fields) {
        float a=0,b=0;
        std::memcpy(&a,reinterpret_cast<const char*>(&before)+offset,sizeof(float));
        std::memcpy(&b,reinterpret_cast<const char*>(&after)+offset,sizeof(float));
        if (a == b || !std::isfinite(a) || !std::isfinite(b)) continue;
        char text[128];
        std::snprintf(text,sizeof(text),"%s: %.3f to %.3f",label,a,b);
        fit.effects.emplace_back(text);
    }
    return fit;
}

VehicleInspection inspect_condition() {
    if(!is_active() || g_garage_request.origin != Origin::Career || g_garage_selected_slot < 0) return {};
    const auto* car = eod::Garage_GetSlot(static_cast<uint32_t>(g_garage_selected_slot));
    if(!car || car->vehicle_id != g_garage_request.vehicle_id || !std::isfinite(car->tuning.condition)) return {};
    return {true,std::clamp(car->tuning.condition,0.f,1.f)};
}

bool install_part(uint32_t key, std::string& error) {
    if (is_active() && page()==Page::PaintShop) { error="Performance upgrades belong in the Auto Shop."; return false; }
    if (key >= retail_parts::kStockFront) { error = "Stock inspection has no installation transaction."; return false; }
    PartContext c = part_context();
    if (!c.error.empty()) { error = c.error; return false; }
    if (!mechanical::apply(c.save, c.slot, c.catalog, key,
                           g_config.career_multistage_upgrades, g_config.career_free_swap, error)) return false;
    std::memcpy(ee_ptr(c.save_addr), &c.save, sizeof(c.save));
    error.clear();
    return true;
}

} // namespace native_garage

// Scope the queued submission by VisualCar owner. These two compatibility
// entry points are called for every actual car body / attached part, including
// cloned cars that alias geometry handles. The scope never enters guest RAM.
extern "C" void port_002189C8(void);
extern "C" void port_00218C38(void);
extern "C" void port_00220740(void);
namespace {
// The paint a car shows now: its bound design, or the open editor's unsaved one.
uint64_t vehicle_appearance(uint32_t owner) {
    if (owner && owner == native_garage::live_owner()) {
        const auto& studio = paint_studio::Studio::instance();
        if (!studio.applied_comparison() && (studio.is_dirty() || studio.edit_active() ||
            studio.preview_override_active() || studio.design_id()!=g_applied_design || native_garage::inspection_light.livery))
            return studio.livery_id();
    }
    return g_instance_appearances.get(owner);
}
void submit_vehicle_geometry(void (*submit)(void)) {
    const uint32_t visual_car = g_ee.r[4].uw[0];
    if (!sane(visual_car, kVisualCarSize) ||
        (g_garage_compat_scene && paint_studio::Studio::instance().is_open())) {
        submit();
        return;
    }
    const uint32_t owner = visual_owner(visual_car);
    if (owner && owner == native_garage::live_owner()) {
        // VisualCarSubmitModel draws every attached panel with the 4x3 at +4.
        std::memcpy(g_live_body.data(), ee_ptr(visual_car + 4u), sizeof(g_live_body));
        g_live_body_drawn = std::all_of(g_live_body.begin(), g_live_body.end(), [](float v) { return std::isfinite(v); });
        auto& studio = paint_studio::Studio::instance();
        using Light = paint_studio::PreviewLighting;
        auto& light = native_garage::inspection_light;
        switch (studio.preview_lighting()) {
            case Light::Daylight: light={studio.livery_id(),{1.35f,1.3f,1.22f},{1.2f,1.2f,1.2f}}; break;
            case Light::Night: light={studio.livery_id(),{.36f,.46f,.7f},{.45f,.55f,.85f}}; break;
            case Light::Neutral: light={studio.livery_id(),{.68f,.68f,.68f},{1.5f,1.5f,1.5f}}; break;
            default: light={}; break;
        }
    }
    // Only replace the paintable material on the current owner. No shared
    // model binding, so unrelated vehicles with the same body stay stock.
    native_garage::AppearanceScope scope(vehicle_appearance(owner));
    submit();
}
}
// Wheels are also drawn outside the car's own submission (the far-car loop, the
// second view, and wheels knocked off, whose debris record points back at the
// car's wheel object). Every wheel object holds its car's index at +8.
void native_garage::submit_wheel(uint32_t wheel, void (*submit)(void)) {
    auto& studio = paint_studio::Studio::instance();
    if (g_garage_compat_scene && studio.is_open()) {
        AppearanceScope scope(studio.livery_id());
        submit();
        return;
    }
    const uint32_t index = sane(wheel, 16) ? ee_r32(wheel + 8) : UINT32_MAX;
    const uint32_t owner = index < battle_layout::kMaxCars ? ee_r32(battle_layout::kCarObjList + 4 * index) : 0;
    if (!sane(owner, 8)) { submit(); return; }
    AppearanceScope scope(vehicle_appearance(owner));
    submit();
}
extern "C" void f_00220740(void) { native_garage::submit_wheel(g_ee.r[4].uw[0], port_00220740); }
extern "C" void f_002189C8(void) { submit_vehicle_geometry(port_002189C8); }
extern "C" void f_00218C38(void) { submit_vehicle_geometry(port_00218C38); }
