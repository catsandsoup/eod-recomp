// Display aspect for the Mac renderer's per-frame composition, and an opt-in
// projection trace.
//
// Widescreen follows upstream 1.0 (src/game_patches.cpp): the game's own
// display mode, projected at the drawable or selected fixed ratio (auto follows the game);
// movies stay 4:3. This fork's earlier race-only wide camera
// (docs/NATIVE_CAMERA_ASPECT.md) is retired. The aspect the GS command stream
// carries per frame is the one game_patches_vblank reports through
// platform_set_aspect.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <utility>
#include <vector>
#include "watch_camera.h"
#include "battle_driver.h"
#include "battle_layout.h"
#include "core/config.h"
#include "core/engine.h"
#include "mod_tracks.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "detail_fov_policy.h"
#include "platform/display_rect.h"
#include "platform/platform.h"
#include "platform/presentation.h"
#include "vfs/custom_map.h"

extern "C" void port_0034E530();
extern uint64_t kernel_vblank_count();
struct LodViewCounts { unsigned long long frames, cars, low0, records; };
extern LodViewCounts g_lod_view;  // src/hle_lod.cpp

int eod_presentation_aspect() {
    const int requested = presentation::requested.load(std::memory_order_relaxed);
    return requested >= 0 ? requested : display_aspect(g_config.aspect, presentation::active_drawable());
}

// Camera view of player 0 (EOD_CAMERA_TRACE, diagnostic). The physcam record of player p is
// 0x48CB80 + 0x1B8 p (0x1C2A4C clears four); +0x10 is the requested view (0x1D41B0 writes it),
// +0xC the view in effect (0x1C31A0 copies +0x10 there each frame and switches on it in 0x1D10C0).
// Names: the game's own view-name table 0x108D28 (strings "CameraNames:Cockpit".. 0x3EC6C8..0x3EC7D0
// mapped by 0x109288, then the replay names at 0x3EC4B0..0x3EC4E8). Values past 18 are the physcam
// types the race never offers as a view (0x13 menu frame 0x36E568, 0x1F front end 0x3698A8, ...).
static const char *camera_view_name(uint32_t v) {
    static const char *const kNames[] = {"Cockpit", "Bumper", "Chassis", "Rear", "NearChase", "Chase", "FarChase",
                                         "RearChase", "Overhead", "TV", "Aerial", "Blimp", "Custom", "Finish",
                                         "Pitfork", "Pit Box", "Pit Stop", "Swoop", "Twirl"};
    return v < sizeof kNames / sizeof kNames[0] ? kNames[v] : nullptr;
}
static void camera_view_trace() {
    static uint32_t last_view = 0xFFFFFFFFu, last_race = 0xFFFFFFFFu;
    static unsigned changes;
    const uint32_t view = ee_r32(0x48CB8C), race = ee_r32(0x3C411C);  // race: 0x3C4118 + 4, player 0's chosen view
    if (view == last_view && race == last_race) return;
    if (last_view != 0xFFFFFFFFu && g_lod_view.frames) {
        // what the car batch (0x218E68) drew while the previous view was in effect
        const char *pn = camera_view_name(last_view);
        std::fprintf(stderr,
                     "[camera] view %u (%s) held %llu car batches: %llu visual cars, %llu on Low0 (+0x54C = 0), %llu draw "
                     "records added by 0x218E68\n",
                     last_view, pn ? pn : "physcam type", g_lod_view.frames, g_lod_view.cars, g_lod_view.low0,
                     g_lod_view.records);
    }
    g_lod_view = LodViewCounts{};
    last_view = view, last_race = race;
    if (++changes > 4096) return;
    const char *vn = camera_view_name(view), *rn = camera_view_name(race);
    std::fprintf(stderr, "[camera] view %u (%s) requested %u race_camera %u (%s) change %u at vblank %llu\n", view,
                 vn ? vn : "physcam type", ee_r32(0x48CB90), race, rn ? rn : "-", changes,
                 (unsigned long long)kernel_vblank_count());
}

// EOD_CAMERA_KEYS="<vblank>:<hex key>,..." (test only): pushes each key once through the game's own
// key queue 0x33C168 (KeyPush: 0x4B5778, 4 halfwords, (port << 12) | code; read by 0x33C4E8 /
// 0x33C4F8). In a race 0x113B28 hands the key to 0x113918, which passes it on to 0x1151B0 (via
// 0x115AA8) for player 0's view 0x3C411C, applied by 0x113D90 -> 0x1D41B0 each frame. 0x1151B0's
// keys are the development keyboard's (no retail code queues them; the pad queues only 0x1B,
// 0x43, 0x53, 0x54, 0x58 through 0x333380): 0x374 Rear (3), 0x375 Chase (5), 0x376 FarChase (6),
// 0x377 RearChase (7), 0x378 Overhead (8), 0x37A TV (9); 0x170 cycles {0, 1}, 0x172 {4, 5, 6},
// 0x173 {9, 7, 8} (tables 0x3EDC00..0x3EDC2C). The pad's "view" input (Triangle) is pad event 0
// (0x184280 -> 0x179608 -> 0x1136C0), which cycles 0x3EDC30 = {1, 0, 4, 5, 2}.
extern "C" void f_0033C168(void);

// 0x1151B0 CameraViewKey(port a0, key a1, view* a2) -> 1. Key 0 is the pad's view button: retail
// cycles the five views at 0x3EDC30 {Bumper, Cockpit, NearChase, Chase, Chassis}, remembering the
// pick at 0x3C4130 + 0x1C port and writing it to *a2. Here the same button cycles every race view
// the game has (the rest were only on development keys): FarChase, RearChase, Overhead (top-down),
// TV (cinematic). Aerial (10) and Blimp (11) draw an empty world in a race (replay cameras, measured
// on Hastings): left out. EOD_CAMERA_RETAIL=1 keeps the retail five. Other keys: original.
extern "C" void port_001151B0(void);
extern "C" void f_001151B0(void) {
    static const bool retail = [] { const char *e = std::getenv("EOD_CAMERA_RETAIL"); return e && *e == '1'; }();
    const uint32_t port = g_ee.r[4].uw[0], key = g_ee.r[5].uw[0], view_ptr = g_ee.r[6].uw[0];
    if (retail || !g_config.extra_cameras || key != 0 || port > 3 || !view_ptr) { port_001151B0(); return; }
    static const uint32_t kCycle[] = {1, 0, 4, 5, 2, 6, 7, 8, 9};
    constexpr size_t n = sizeof kCycle / sizeof kCycle[0];
    const uint32_t cur = ee_r32(view_ptr);
    size_t i = 0;
    while (i < n && kCycle[i] != cur) i++;
    const uint32_t next = kCycle[i < n ? (i + 1) % n : 0];
    ee_w32(0x3C4130 + 0x1C * port, next);
    ee_w32(view_ptr, next);
    g_ee.r[2].ud[0] = 1;
}
// With the extra views switched off no player keeps one: each goes back to the last original view he had
// (Chase if there was none). A watched race, the free camera and the editor pick their own views.
static void drop_extra_views() {
    if (g_config.extra_cameras) return;
    static uint32_t original[4] = {5, 5, 5, 5};
    for (uint32_t port = 0; port < 4; ++port) {
        const uint32_t at = 0x3C411C + 0x1C * port, view = ee_r32(at);
        if (view <= 5 && view != 3) { original[port] = view; continue; }
        if (view < 6 || view > 9) continue;
        if (port == 0 && (watch_camera::on() || battle_driver_has_camera_view())) continue;
        ee_w32(at, original[port]);
        ee_w32(0x3C4130 + 0x1C * port, original[port]);
    }
}
static void camera_keys() {
    static std::vector<std::pair<uint64_t, uint32_t>> keys = [] {
        std::vector<std::pair<uint64_t, uint32_t>> k;
        const char *e = std::getenv("EOD_CAMERA_KEYS");
        for (const char *p = e; p && *p;) {
            char *end;
            const uint64_t at = std::strtoull(p, &end, 10);
            if (*end != ':') break;
            const uint32_t key = (uint32_t)std::strtoul(end + 1, &end, 16);
            k.emplace_back(at, key);
            p = *end ? end + 1 : end;
        }
        return k;
    }();
    static size_t next = 0;
    while (next < keys.size() && kernel_vblank_count() >= keys[next].first) {
        const EEState saved = g_ee;
        g_ee.r[4].ud[0] = keys[next].second;
        f_0033C168();
        g_ee = saved;
        std::fprintf(stderr, "[camera] key %03x queued through 0x33C168 at vblank %llu\n", keys[next].second,
                     (unsigned long long)kernel_vblank_count());
        next++;
    }
}

namespace {
struct FreeCamState {
    bool active = false;
    uint64_t last_vblank = 0;
    float pos[3] = {0.0f, 15.0f, 0.0f};
    float yaw = 0.0f;
    float pitch = -0.25f;
};
FreeCamState g_free_cam{};

static float cam_rf(uint32_t addr) {
    const uint32_t u = ee_r32(addr);
    float v;
    std::memcpy(&v, &u, sizeof(v));
    return v;
}
static void cam_wf(uint32_t addr, float v) {
    uint32_t u;
    std::memcpy(&u, &v, sizeof(u));
    ee_w32(addr, u);
}

static void apply_free_cam_override() {
    if (!battle_driver_is_free_cam()) {
        g_free_cam.active = false;
        return;
    }
    constexpr uint32_t kCameraRotation = 0x3E57A8;
    constexpr uint32_t kCameraPosition = 0x3E57CC;
    const uint64_t vb = kernel_vblank_count();
    if (!g_free_cam.active) {
        g_free_cam.active = true;
        g_free_cam.last_vblank = vb;
        g_free_cam.pos[0] = cam_rf(kCameraPosition + 0);
        g_free_cam.pos[1] = cam_rf(kCameraPosition + 4);
        g_free_cam.pos[2] = cam_rf(kCameraPosition + 8);
        const float fx = cam_rf(kCameraRotation + 24);
        const float fy = cam_rf(kCameraRotation + 28);
        const float fz = cam_rf(kCameraRotation + 32);
        if (std::isfinite(fx) && std::isfinite(fy) && std::isfinite(fz)) {
            g_free_cam.yaw = std::atan2(fx, fz);
            g_free_cam.pitch = std::clamp(std::asin(std::clamp(fy, -0.99f, 0.99f)), -1.45f, 1.45f);
        }
    }
    if (vb != g_free_cam.last_vblank) {
        const float dt = std::clamp(static_cast<float>(vb - g_free_cam.last_vblank) * (1.0f / 60.0f), 0.0f, 0.1f);
        g_free_cam.last_vblank = vb;
        const watch_camera::Move keys = watch_camera::move();
        HostPadState pad{};
        platform_get_pad(0, &pad);
        if (keys.keyboard) { pad = {}; pad.lx = pad.ly = pad.rx = pad.ry = 128; }   // the same keys may also be bound to driving
        if (watch_camera::free()) pad.buttons &= ~(PAD_CIRCLE | PAD_SQUARE | PAD_TRIANGLE | PAD_CROSS);   // those pick the camera and the car
        auto axis = [](uint8_t v) -> float {
            const float f = (static_cast<float>(v) - 128.0f) / 127.0f;
            return std::fabs(f) < 0.15f ? 0.0f : f;
        };
        float move_f = -axis(pad.ly);
        float move_r = axis(pad.lx);
        if (pad.buttons & PAD_UP) move_f += 1.0f;
        if (pad.buttons & PAD_DOWN) move_f -= 1.0f;
        if (pad.buttons & PAD_RIGHT) move_r += 1.0f;
        if (pad.buttons & PAD_LEFT) move_r -= 1.0f;
        float move_u = 0.0f;
        if (pad.buttons & PAD_R1) move_u += 1.0f;
        if (pad.buttons & PAD_L1) move_u -= 1.0f;

        move_f += keys.forward; move_r += keys.right; move_u += keys.up;
        float look_x = axis(pad.rx) + keys.turn;
        float look_y = -axis(pad.ry) + keys.tilt;
        if (pad.buttons & PAD_CIRCLE) look_x += 0.8f;
        if (pad.buttons & PAD_SQUARE) look_x -= 0.8f;
        if (pad.buttons & PAD_TRIANGLE) look_y += 0.8f;
        if (pad.buttons & PAD_CROSS) look_y -= 0.8f;

        g_free_cam.yaw += look_x * 2.1f * dt + watch_camera::take_yaw();
        g_free_cam.pitch = std::clamp(g_free_cam.pitch + look_y * 1.6f * dt + watch_camera::take_pitch(), -1.45f, 1.45f);

        const float cy = std::cos(g_free_cam.yaw), sy = std::sin(g_free_cam.yaw);
        const float cp = std::cos(g_free_cam.pitch), sp = std::sin(g_free_cam.pitch);
        const float fwd[3] = {sy * cp, sp, cy * cp};
        const float right[3] = {cy, 0.0f, -sy};
        const float speed = (pad.buttons & PAD_R2) || keys.fast ? 90.0f : ((pad.buttons & PAD_L2) || keys.slow ? 12.0f : 35.0f);
        for (int i = 0; i < 3; ++i) {
            g_free_cam.pos[i] += (fwd[i] * move_f + right[i] * move_r) * speed * dt;
        }
        g_free_cam.pos[1] += move_u * speed * dt;
        // Under the ground there is nothing but black. The nearest car stands on it; away from that car it may slope down.
        if (watch_camera::free()) {
            float nearest = 1e9f, ground = 0;
            for (uint32_t slot = 0; slot < battle_layout::kMaxCars; ++slot) {
                const uint32_t body = ee_r32(battle_layout::kParticipantTable + slot * 4);
                if (!body || (body & 3) || body > EE_RAM_SIZE - 0x1C34) continue;
                const float d = std::hypot(cam_rf(body + 0x88) - g_free_cam.pos[0], cam_rf(body + 0x90) - g_free_cam.pos[2]);
                if (d < nearest) { nearest = d; ground = cam_rf(body + 0x8C); }
            }
            if (nearest < 1e8f) g_free_cam.pos[1] = std::max(g_free_cam.pos[1], ground + 1.8f - std::max(0.0f, nearest - 30.0f) * 0.15f);
        }
    }

    const float cy = std::cos(g_free_cam.yaw), sy = std::sin(g_free_cam.yaw);
    const float cp = std::cos(g_free_cam.pitch), sp = std::sin(g_free_cam.pitch);
    const float fx = sy * cp, fy = sp, fz = cy * cp;
    const float rx = cy, ry = 0.0f, rz = -sy;
    const float ux = -sy * sp, uy = cp, uz = -cy * sp;
    // Rows of the rotation (right, up, forward), then the position. The game keeps two copies: 0x3E57A8 draws, and
    // 0x4CD2F8 (Camera() 0x34FC68) places the sky and decides which cars and props are in view.
    const float camera[12] = {rx, ry, rz, ux, uy, uz, fx, fy, fz, g_free_cam.pos[0], g_free_cam.pos[1], g_free_cam.pos[2]};
    for (uint32_t i = 0; i < 12; ++i) {
        cam_wf(kCameraRotation + i * 4, camera[i]);
        cam_wf(0x4CD2F8 + i * 4, camera[i]);
    }
}

// The game's chase cameras never test walls: its own tracks have low ones the eye sees over. Tracks added by mods can
// have tall ones, so the eye slides along any wall that would come between it and the car. Drawing only.
static float g_chase_eye[6];  // last race chase eye: as the game placed it, then as drawn (live link race.cars)
static void keep_chase_eye_inside_walls() {
    if (battle_driver_is_free_cam() || !mod_tracks::selected()) return;
    const eod::core::TrackWorld *world = eod::engine::active_track();
    if (!world) return;
    constexpr uint32_t kCameraPosition = 0x3E57CC;
    constexpr float kClearance = 0.6f;
    float eye[3] = {cam_rf(kCameraPosition), cam_rf(kCameraPosition + 4), cam_rf(kCameraPosition + 8)};
    float car[2] = {}, nearest = 16.0f * 16.0f;
    bool chase = false;
    // Camera record of viewport p: +0xC view in effect, +0x1C the car it follows.
    const uint32_t views = std::min<uint32_t>(ee_r32(0x00447430), 4u);
    for (uint32_t p = 0; p < views; ++p) {
        const uint32_t view = ee_r32(0x48CB80 + 0x1B8 * p + 0xC), slot = ee_r32(0x48CB80 + 0x1B8 * p + 0x1C);
        if (view < 4 || view > 7 || slot >= battle_layout::kMaxCars) continue;
        const uint32_t body = ee_r32(battle_layout::kParticipantTable + slot * 4);
        if (!body || (body & 3) || body > EE_RAM_SIZE - 0x1C34) continue;
        const float x = cam_rf(body + 0x88), z = cam_rf(body + 0x90), d = (x - eye[0]) * (x - eye[0]) + (z - eye[2]) * (z - eye[2]);
        if (d < nearest) { nearest = d; car[0] = x; car[1] = z; chase = true; }
    }
    if (!chase) return;
    bool moved = false;
    for (int pass = 0; pass < 2; ++pass)  // twice: a corner is two walls
        for (const auto &w : world->barriers) {
            if (w.height < 1.0f) continue;
            const float ax = w.a[0], az = w.a[2], dx = w.b[0] - ax, dz = w.b[2] - az, len = std::hypot(dx, dz);
            if (len < 0.01f) continue;
            float nx = -dz / len, nz = dx / len;
            float inside = (car[0] - ax) * nx + (car[1] - az) * nz;
            if (inside < 0) { nx = -nx; nz = -nz; inside = -inside; }
            const float eye_side = (eye[0] - ax) * nx + (eye[2] - az) * nz;
            if (inside < 0.05f || eye_side >= kClearance) continue;
            // Where the line of sight meets the wall, or the eye's own place beside it.
            const float t = eye_side < 0 ? inside / (inside - eye_side) : 1.0f;
            const float hx = car[0] + (eye[0] - car[0]) * t, hz = car[1] + (eye[2] - car[1]) * t;
            const float along = ((hx - ax) * dx + (hz - az) * dz) / len;
            if (along < 0 || along > len || eye[1] > std::max(w.a[1], w.b[1]) + w.height) continue;
            const float push = std::min(kClearance, inside) - eye_side;
            if (push <= 0) continue;
            eye[0] += nx * push; eye[2] += nz * push;
            moved = true;
        }
    const float placed[2] = {cam_rf(kCameraPosition), cam_rf(kCameraPosition + 8)};
    if (placed[0] != g_chase_eye[3] || placed[1] != g_chase_eye[5]) {  // not a second look at an eye already held back
        g_chase_eye[0] = placed[0]; g_chase_eye[1] = eye[1]; g_chase_eye[2] = placed[1];
    }
    g_chase_eye[4] = eye[1];
    g_chase_eye[3] = eye[0]; g_chase_eye[5] = eye[2];
    if (!moved) return;
    cam_wf(kCameraPosition, eye[0]);
    cam_wf(kCameraPosition + 8, eye[2]);
}
} // namespace

const float *camera_chase_eye() { return g_chase_eye; }

extern "C" void eod_camera_set_free_pose(const float pos[3], const float *yaw, const float *pitch) {
    g_free_cam.active = true;
    g_free_cam.last_vblank = kernel_vblank_count();
    if (pos && std::isfinite(pos[0]) && std::isfinite(pos[1]) && std::isfinite(pos[2])) {
        g_free_cam.pos[0] = pos[0];
        g_free_cam.pos[1] = pos[1];
        g_free_cam.pos[2] = pos[2];
    }
    if (yaw && std::isfinite(*yaw)) g_free_cam.yaw = *yaw;
    if (pitch && std::isfinite(*pitch)) g_free_cam.pitch = std::clamp(*pitch, -1.45f, 1.45f);
}

// Live 3D FOV, widescreen frustum guard, and shadow/LOD scale compensation.
extern "C" void f_0034E530() {
    static const bool trace = std::getenv("EOD_CAMERA_TRACE") != nullptr;
    drop_extra_views();
    if (trace) camera_view_trace();
    if (trace) camera_keys();

    const uint32_t special_proj = ee_r32(0x4CD474);
    const float near_z = g_ee.fpr[12].f;
    const float far_z = g_ee.fpr[13].f;
    const float orig_fov = g_ee.fpr[14].f;
    const uint32_t fov_bits = g_ee.fpr[14].u;
    float cam_rot[9], cam_pos[3];
    for (int i = 0; i < 9; ++i) cam_rot[i] = cam_rf(0x3E57A8 + uint32_t(i) * 4u);
    for (int i = 0; i < 3; ++i) cam_pos[i] = cam_rf(0x3E57CC + uint32_t(i) * 4u);
    const float xscale = cam_rf(0x3DD658);
    const int fov_deg = eod_fov::clamp_fov_deg(g_config.fov);
    const auto detail_pol = eod_detail::policy(g_config.detail, g_config.draw_distance);
    const bool is_2d_or_special = eod_fov::is_2d_hud_or_special_projection(
        special_proj, fov_bits, near_z, far_z, cam_rot, cam_pos);
    const bool apply_main_3d =
        !is_2d_or_special && std::isfinite(orig_fov) && orig_fov > 0.05f && orig_fov < 3.0f;

    if (apply_main_3d && fov_deg != eod_fov::kDefaultFovDeg) {
        g_ee.fpr[14].f = eod_fov::apply_fov_radians(orig_fov, fov_deg, xscale);
    }
    if (apply_main_3d) {
        const auto cmap = eod::vfs::active_map();
        if (cmap && !cmap->visual_track.empty()) {
            const float dynamic_far = battle_driver_is_free_cam()
                                          ? std::max(14000.0f, cmap->collision.world_extent() * 3.0f)
                                          : 5500.0f;
            if (g_ee.fpr[13].f < dynamic_far) g_ee.fpr[13].f = dynamic_far;
        }
    }

    static unsigned count;
    static float last[3];
    const bool changed = g_ee.fpr[12].f != last[0] || g_ee.fpr[13].f != last[1] || g_ee.fpr[14].f != last[2];
    if (trace && (count < 16 || (changed && count < 512))) {  // every view change (near/far/fov) after the first 16
        ++count;
        last[0] = g_ee.fpr[12].f, last[1] = g_ee.fpr[13].f, last[2] = g_ee.fpr[14].f;
        const float base = cam_rf(0x3DD65C);
        std::fprintf(stderr,
                     "[camera] projection ra=%08x near=%.9g far=%.9g fov=%.9g (cfg=%d) xscale=%.9g base=%.9g mode=%u wide=%u letterbox=%u\n",
                     g_ee.r[31].uw[0], double(g_ee.fpr[12].f), double(g_ee.fpr[13].f), double(g_ee.fpr[14].f),
                     fov_deg, double(xscale), double(base), ee_r32(0x3DD660), ee_r32(0x3DD64C), ee_r32(0x3DD650));
    }

    port_0034E530();

    if (apply_main_3d) {
        // Restore unscaled base FOV at 0x4CD488 so NearFarScale (0x34E4D8) and
        // NearFarRestore (0x34E518) never double-scale FOV during reflection passes.
        cam_wf(0x4CD488, orig_fov);

        // Widen CPU/VU0 frustum culling bounds across all detail tiers in widescreen/high-FOV
        // (and on High/Maximum) to eliminate left/right edge object and shadow cutoffs while
        // keeping behind-camera & far-plane culling exact. Also update 0x4CD384 (guardband ratio).
        const float edge_margin = eod_fov::effective_frustum_margin(
            detail_pol.frustum_edge_margin, xscale, fov_deg);
        if (edge_margin > 1.0f) {
            const float tan_wide = cam_rf(0x4CD378);
            const auto fb = eod_fov::compute_frustum_bounds(tan_wide, edge_margin);
            cam_wf(0x4CD378, fb.tan_half);
            cam_wf(0x4CD37C, fb.sin_half);
            cam_wf(0x4CD380, fb.inv_cos_half);
            cam_wf(0x4CD384, fb.inv_cos_guard_ratio);
        }

        // Prevent widescreen aspect ratios, wider FOV, and 3P/4P ViewGetLodDistanceFactor (2.0)
        // from inflating ProjectionGetFovLodScale (0x3DD638), which would prematurely fade
        // projected shadows (0x30A608/0x230830) and drop car/prop/crowd LODs.
        const int views = static_cast<int>(ee_r32(0x3D1A74));
        const float native_lod_scale = cam_rf(0x3DD638);
        const float comp_lod_scale = eod_fov::compensate_lod_scale(
            native_lod_scale, xscale, fov_deg, detail_pol.shadow_distance_mult,
            views, detail_pol.extend_split_far);
        if (comp_lod_scale != native_lod_scale) {
            cam_wf(0x3DD638, comp_lod_scale);
        }

        // Compensate *0x3DD6CC (f_00353A20: 2 * tan_half / viewport_w) so widescreen, high FOV,
        // and split-screen half-width viewports never starve .tm0 hi-res mip0 car/world streaming.
        const float native_mip_scale = cam_rf(0x3DD6CC);
        const int vp_w = static_cast<int>(ee_r32(0x4CD390));
        const int scr_w = static_cast<int>(ee_r32(0x3DC978));
        const float comp_mip_scale = eod_fov::compensate_tex_mip_dist_scale(
            native_mip_scale, xscale, fov_deg, vp_w, scr_w);
        if (comp_mip_scale != native_mip_scale) {
            cam_wf(0x3DD6CC, comp_mip_scale);
        }
    }

    keep_chase_eye_inside_walls();
    apply_free_cam_override();
}
