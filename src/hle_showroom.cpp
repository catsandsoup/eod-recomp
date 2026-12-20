// hle_showroom.cpp - 3D Showroom, Yard Scene Actor Table & Camera Systems Modernization
// Decompiled reverse-engineering structures and modern 360-degree turntable orbit controls.
#include "hle_showroom.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "core/cpu.h"
#include "core/memory.h"
#include "core/config.h"
#include "core/log.h"
#include "funcs.h"
#include "career_upgrades.h"
#include "decomp_hud_audio_cam.h"
#include "paint_studio.h"
#include "platform/platform.h"

extern "C" {
void f_001D2DC8_orig(void);
}

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace {

inline bool sane(uint32_t p, uint32_t span) {
    return p && !(p & 3) && p <= EE_RAM_SIZE - span;
}

static ShowroomOrbitState s_orbit_state;

} // namespace

ShowroomOrbitState& showroom_get_orbit_state() {
    return s_orbit_state;
}

void showroom_reset_orbit() {
    s_orbit_state.target_yaw = s_orbit_state.default_yaw;
    s_orbit_state.target_pitch = s_orbit_state.default_pitch;
    s_orbit_state.target_distance = s_orbit_state.default_distance;
    s_orbit_state.yaw = s_orbit_state.default_yaw;
    s_orbit_state.pitch = s_orbit_state.default_pitch;
    s_orbit_state.distance = s_orbit_state.default_distance;
    s_orbit_state.idle_timer = 0.0f;
    s_orbit_state.user_controlling = false;
}

void showroom_on_mouse_drag(float dx, float dy) {
    if (!s_orbit_state.enabled) return;
    s_orbit_state.target_yaw += dx * s_orbit_state.mouse_sensitivity_yaw;
    s_orbit_state.target_pitch -= dy * s_orbit_state.mouse_sensitivity_pitch;
    s_orbit_state.target_pitch = std::clamp(s_orbit_state.target_pitch, s_orbit_state.min_pitch, s_orbit_state.max_pitch);
    s_orbit_state.user_controlling = true;
    s_orbit_state.idle_timer = 0.0f;
}

void showroom_on_mouse_wheel(float delta) {
    if (!s_orbit_state.enabled) return;
    s_orbit_state.target_distance -= delta * s_orbit_state.zoom_speed_wheel;
    s_orbit_state.target_distance = std::clamp(s_orbit_state.target_distance, s_orbit_state.min_distance, s_orbit_state.max_distance);
    s_orbit_state.user_controlling = true;
    s_orbit_state.idle_timer = 0.0f;
}

void showroom_on_play_track(const char* track_name, int blend_flag) {
    (void)blend_flag;
    if (!track_name) return;

    // Check if track belongs to showroom / autoshop / garage inspection modes
    const bool is_showroom_track = (std::strstr(track_name, "buy") != nullptr ||
                                    std::strstr(track_name, "garage") != nullptr ||
                                    std::strstr(track_name, "malt") != nullptr);
    if (!is_showroom_track) return;

    // Active track pose evaluated into 0x0048CBD4
    const uint32_t pose_addr = 0x0048CBD4;
    if (sane(pose_addr, sizeof(CameraDirectorTrackPose))) {
        auto* pose = reinterpret_cast<const CameraDirectorTrackPose*>(ee_ptr(pose_addr));
        Vector3f delta = pose->eye - pose->target;
        float dist = delta.length();
        if (dist > 0.1f) {
            s_orbit_state.center = pose->target;
            s_orbit_state.default_distance = dist;
            s_orbit_state.default_pitch = std::asin(std::clamp(delta.y / dist, -0.99f, 0.99f));
            s_orbit_state.default_yaw = std::atan2(delta.x, delta.z);
            showroom_reset_orbit();
        }
    }
}

void showroom_update_camera(float dt) {
    if (paint_studio::Studio::instance().is_open()) return;
    if (!s_orbit_state.enabled) return;
    if (g_ram && ee_r32(0x003D8198) != 0) return;
    if (dt <= 0.0f) dt = 1.0f / 60.0f;

    HostPadState pad;
    platform_get_pad(0, &pad);

    float stick_x = 0.0f;
    float stick_y = 0.0f;
    float zoom_in = 0.0f;
    float zoom_out = 0.0f;

    if (pad.connected) {
        int rx_raw = static_cast<int>(pad.rx) - 128;
        int ry_raw = static_cast<int>(pad.ry) - 128;
        const int kDeadzone = 14;
        if (std::abs(rx_raw) > kDeadzone) {
            stick_x = static_cast<float>(rx_raw > 0 ? rx_raw - kDeadzone : rx_raw + kDeadzone) / (128.0f - kDeadzone);
        }
        if (std::abs(ry_raw) > kDeadzone) {
            stick_y = static_cast<float>(ry_raw > 0 ? ry_raw - kDeadzone : ry_raw + kDeadzone) / (128.0f - kDeadzone);
        }

        if (pad.buttons & PAD_L2) zoom_in = 1.0f;
        else if (pad.pressure[10] > 16) zoom_in = pad.pressure[10] / 255.0f;

        if (pad.buttons & PAD_R2) zoom_out = 1.0f;
        else if (pad.pressure[11] > 16) zoom_out = pad.pressure[11] / 255.0f;

        static bool s_prev_r3 = false;
        bool r3_pressed = (pad.buttons & PAD_R3) && !s_prev_r3;
        s_prev_r3 = (pad.buttons & PAD_R3);
        if (r3_pressed) {
            showroom_reset_orbit();
            s_orbit_state.turntable_enabled = !s_orbit_state.turntable_enabled;
        }
    }

    const bool has_input = (std::abs(stick_x) > 0.01f || std::abs(stick_y) > 0.01f || zoom_in > 0.01f || zoom_out > 0.01f);
    if (has_input) {
        s_orbit_state.target_yaw += stick_x * s_orbit_state.stick_sensitivity_yaw * dt;
        s_orbit_state.target_pitch -= stick_y * s_orbit_state.stick_sensitivity_pitch * dt;
        s_orbit_state.target_distance += (zoom_out - zoom_in) * s_orbit_state.zoom_speed_triggers * dt;
        s_orbit_state.user_controlling = true;
        s_orbit_state.idle_timer = 0.0f;
    } else {
        s_orbit_state.idle_timer += dt;
        if (s_orbit_state.idle_timer > s_orbit_state.recenter_timeout) {
            float diff_yaw = s_orbit_state.default_yaw - s_orbit_state.target_yaw;
            const float pi = static_cast<float>(M_PI);
            while (diff_yaw > pi) diff_yaw -= 2.0f * pi;
            while (diff_yaw < -pi) diff_yaw += 2.0f * pi;
            s_orbit_state.target_yaw += diff_yaw * std::min(1.0f, 1.5f * dt);
            s_orbit_state.target_pitch += (s_orbit_state.default_pitch - s_orbit_state.target_pitch) * std::min(1.0f, 1.5f * dt);
            s_orbit_state.target_distance += (s_orbit_state.default_distance - s_orbit_state.target_distance) * std::min(1.0f, 1.5f * dt);
            if (std::abs(diff_yaw) < 0.01f &&
                std::abs(s_orbit_state.default_pitch - s_orbit_state.target_pitch) < 0.01f &&
                std::abs(s_orbit_state.default_distance - s_orbit_state.target_distance) < 0.05f) {
                s_orbit_state.user_controlling = false;
            }
        }
    }

    s_orbit_state.target_pitch = std::clamp(s_orbit_state.target_pitch, s_orbit_state.min_pitch, s_orbit_state.max_pitch);
    s_orbit_state.target_distance = std::clamp(s_orbit_state.target_distance, s_orbit_state.min_distance, s_orbit_state.max_distance);

    const float kSmoothing = 12.0f;
    s_orbit_state.yaw += (s_orbit_state.target_yaw - s_orbit_state.yaw) * std::min(1.0f, kSmoothing * dt);
    s_orbit_state.pitch += (s_orbit_state.target_pitch - s_orbit_state.pitch) * std::min(1.0f, kSmoothing * dt);
    s_orbit_state.distance += (s_orbit_state.target_distance - s_orbit_state.distance) * std::min(1.0f, kSmoothing * dt);
}

static void write_camera_matrix_48(uint32_t camera_ctx_addr, const Vector3f& right, const Vector3f& up,
                                   const Vector3f& fwd, const Vector3f& eye) {
    // Exact layout read by f_0034D7D0 -> f_0035E0A0 -> 0x003E57A8 (src/decomp_graphics_env.cpp:789,
    // src/hle_camera.cpp:218): 12 packed floats [right(3), up(3), fwd(3), eye(3)].
    auto* mat = reinterpret_cast<float*>(ee_ptr(camera_ctx_addr));
    mat[0] = right.x; mat[1] = right.y; mat[2] = right.z;
    mat[3] = up.x;    mat[4] = up.y;    mat[5] = up.z;
    mat[6] = fwd.x;   mat[7] = fwd.y;   mat[8] = fwd.z;
    mat[9] = eye.x;   mat[10] = eye.y;  mat[11] = eye.z;
}

bool showroom_inject_camera_orbit(uint32_t camera_ctx_addr, uint32_t director_addr) {
    (void)director_addr;
    if (paint_studio::Studio::instance().is_open()) {
        if (!sane(camera_ctx_addr, sizeof(RenderCameraContext))) return false;
        auto* ctx = reinterpret_cast<RenderCameraContext*>(ee_ptr(camera_ctx_addr));
        const paint_studio::CameraBasis basis = paint_studio::Studio::instance().get_camera_basis();

        Vector3f car_origin{0.0f, 0.0f, 0.0f};
        const uint32_t mgr_ptr = ee_r32(0x00495D80);
        if (sane(mgr_ptr, sizeof(CarMgrTable))) {
            const auto* mgr = reinterpret_cast<const CarMgrTable*>(ee_ptr(mgr_ptr));
            const uint32_t vid = paint_studio::Studio::instance().vehicle_id();
            const YardActorEntry* chosen = nullptr;
            for (uint32_t i = 0; i < battle_layout::kMaxCars; ++i) {
                if (mgr->actors[i].active && static_cast<uint32_t>(mgr->actors[i].vehicle_id) == vid) {
                    chosen = &mgr->actors[i];
                    break;
                }
            }
            if (!chosen && mgr->actors[0].active) {
                chosen = &mgr->actors[0];
            }
            if (!chosen) {
                for (uint32_t i = 0; i < battle_layout::kMaxCars; ++i) {
                    if (mgr->actors[i].active && mgr->actors[i].visual_car_ptr != 0) {
                        chosen = &mgr->actors[i];
                        break;
                    }
                }
            }
            if (!chosen) {
                for (uint32_t i = 0; i < battle_layout::kMaxCars; ++i) {
                    if (mgr->actors[i].active) {
                        chosen = &mgr->actors[i];
                        break;
                    }
                }
            }
            if (chosen) {
                car_origin = chosen->position;
                if (car_origin.length_sq() < 1e-6f) {
                    car_origin = {chosen->world_transform.m[3][0],
                                  chosen->world_transform.m[3][1],
                                  chosen->world_transform.m[3][2]};
                }
            }
        }

        const Vector3f eye = car_origin + Vector3f(basis.eye[0], basis.eye[1], basis.eye[2]);
        const Vector3f target = car_origin + Vector3f(basis.target[0], basis.target[1], basis.target[2]);
        Vector3f fwd = (target - eye).normalized();
        if (fwd.length_sq() < 1e-6f) {
            fwd = Vector3f(basis.forward[0], basis.forward[1], basis.forward[2]).normalized();
        }
        // Match game right-handed basis (src/hle_camera.cpp:215-218): right = world_up x fwd, up = fwd x right.
        Vector3f world_up{0.0f, 1.0f, 0.0f};
        if (std::fabs(dot(fwd, world_up)) > 0.995f) {
            world_up = {0.0f, 0.0f, 1.0f};
        }
        const Vector3f right = cross(world_up, fwd).normalized();
        const Vector3f up = cross(fwd, right).normalized();

        write_camera_matrix_48(camera_ctx_addr, right, up, fwd, eye);

        if (basis.fov_deg > 10.0f && basis.fov_deg < 120.0f) {
            ctx->fov = basis.fov_deg * (static_cast<float>(M_PI) / 180.0f);
        }

        const uint32_t cam_global_addr = 0x003E57A8u;
        if (sane(cam_global_addr, 48u)) {
            write_camera_matrix_48(cam_global_addr, right, up, fwd, eye);
        }
        const uint32_t cam_world_pos_addr = 0x004CD31Cu;
        if (sane(cam_world_pos_addr, sizeof(Vector3f))) {
            std::memcpy(ee_ptr(cam_world_pos_addr), &eye, sizeof(Vector3f));
        }
        return true;
    }
    if (!s_orbit_state.enabled) return false;
    if (g_ram && ee_r32(0x003D8198) != 0) {
        s_orbit_state.active = false;
        return false;
    }
    if (!sane(camera_ctx_addr, sizeof(RenderCameraContext))) return false;
    auto* ctx = reinterpret_cast<RenderCameraContext*>(ee_ptr(camera_ctx_addr));

    // Modes 10..13 (0xA..0xD) are the showroom / autoshop / garage inspection modes
    const bool is_showroom_mode = (ctx->mode >= 10 && ctx->mode <= 13);
    if (!is_showroom_mode) {
        s_orbit_state.active = false;
        return false;
    }
    s_orbit_state.active = true;
    if (!s_orbit_state.user_controlling) return false;

    Vector3f center = s_orbit_state.center;
    if (ctx->target_pos.length_sq() > 0.01f) {
        center = ctx->target_pos;
    } else {
        const uint32_t mgr_ptr = ee_r32(0x00495D80);
        if (sane(mgr_ptr, sizeof(CarMgrTable))) {
            auto* mgr = reinterpret_cast<CarMgrTable*>(ee_ptr(mgr_ptr));
            int slot = ctx->participant_slot;
            if (slot >= 0 && slot < static_cast<int>(battle_layout::kMaxCars) && mgr->actors[slot].active) {
                center = mgr->actors[slot].position + Vector3f(0.0f, 0.65f, 0.0f);
            }
        }
    }

    float cos_p = std::cos(s_orbit_state.pitch);
    float sin_p = std::sin(s_orbit_state.pitch);
    float sin_y = std::sin(s_orbit_state.yaw);
    float cos_y = std::cos(s_orbit_state.yaw);

    Vector3f eye;
    eye.x = center.x + s_orbit_state.distance * sin_y * cos_p;
    eye.y = center.y + s_orbit_state.distance * sin_p;
    eye.z = center.z + s_orbit_state.distance * cos_y * cos_p;

    Vector3f fwd = (center - eye).normalized();
    Vector3f world_up = {0.0f, 1.0f, 0.0f};
    Vector3f right = cross(world_up, fwd).normalized();
    if (right.length_sq() < 1e-4f) {
        world_up = {0.0f, 0.0f, 1.0f};
        right = cross(world_up, fwd).normalized();
    }
    Vector3f up = cross(fwd, right).normalized();

    // Write 12 packed floats [right(3), up(3), fwd(3), eye(3)] matching f_0034D7D0 -> f_0035E0A0 -> 0x003E57A8.
    write_camera_matrix_48(camera_ctx_addr, right, up, fwd, eye);

    // Update active camera world position at 0x004CD31C for LOD calculation and culling
    const uint32_t cam_world_pos_addr = 0x004CD31C;
    if (sane(cam_world_pos_addr, sizeof(Vector3f))) {
        std::memcpy(ee_ptr(cam_world_pos_addr), &eye, sizeof(Vector3f));
    }

    return true;
}

extern "C" bool showroom_apply_paint_garage_camera(uint32_t model_ctrl_addr) {
    if (!paint_studio::Studio::instance().is_open()) return false;
    if (!g_ram || !sane(model_ctrl_addr, 0x524u)) return false;

    const paint_studio::CameraBasis basis = paint_studio::Studio::instance().get_camera_basis();
    const float dx = basis.eye[0] - basis.target[0];
    const float dy = basis.eye[1] - basis.target[1];
    const float dz = basis.eye[2] - basis.target[2];
    const float dist = std::sqrt(dx * dx + dy * dy + dz * dz);
    const float safe_dist = (dist > 0.1f) ? dist : 5.0f;

    const float cam_yaw = std::atan2(dx, dz);
    // Clamp pitch to avoid clipping under the garage floor or peeking above paint.mod's back wall into sky.
    const float cam_pitch = std::clamp(
        std::asin(std::clamp(dy / safe_dist, -0.99f, 0.99f)),
        0.06f, 0.72f);

    // Match paint_studio.cpp::get_camera_basis() camera frame:
    //   eye_dir = (sin(yaw)*cos(pitch), sin(pitch), cos(yaw)*cos(pitch))
    //   fwd     = -eye_dir
    //   right   = normalize(fwd x world_up)
    //   up      = normalize(right x fwd)
    const float cp = std::cos(cam_pitch);
    const float sp = std::sin(cam_pitch);
    const float cy = std::cos(cam_yaw);
    const float sy = std::sin(cam_yaw);

    const Vector3f eye_dir{sy * cp, sp, cy * cp};
    const Vector3f fwd = (eye_dir * -1.0f).normalized();
    Vector3f world_up{0.0f, 1.0f, 0.0f};
    if (std::fabs(dot(fwd, world_up)) > 0.995f) {
        world_up = {0.0f, 0.0f, -1.0f};
    }
    const Vector3f right = cross(fwd, world_up).normalized();
    const Vector3f up = cross(right, fwd).normalized();

    // f_002AE250 mode 4 (L_002AF3B0, gen/rec_071.c:5515-5554) copies the 48-byte 3x4
    // matrix verbatim from mc+0xB0..+0xDF and adds mc+0x94/+0x98/+0x9C to mat[9..11].
    // Mode 4 IGNORES mc+0x40/+0x8C/+0x90.
    // Row-vector transform v_world = x*row0 + y*row1 + z*row2 uses the transpose of
    // [right; up; fwd] as the car-to-view rotation rows so MenuRun's fixed camera
    // (f_00297A88 at (0, 0, -365.0f) looking +Z) sees the exact Studio orbit angle.
    constexpr float kMenuCamZ = -365.0f;
    const float view_z = std::clamp(safe_dist, 3.0f, 11.0f);
    const float tx = 0.0f;
    const float ty = -0.45f;  // car mesh origin sits near wheels; lifts center slightly above midline to clear bottom swatch dock
    const float tz = kMenuCamZ + view_z;

    auto wf = [](uint32_t addr, float v) {
        uint32_t u = 0;
        std::memcpy(&u, &v, sizeof(u));
        ee_w32(addr, u);
    };
    // Row 0 (local X) -> mc+0xB0..+0xB8
    wf(model_ctrl_addr + 0xB0u, right.x);
    wf(model_ctrl_addr + 0xB4u, up.x);
    wf(model_ctrl_addr + 0xB8u, fwd.x);
    // Row 1 (local Y) -> mc+0xBC..+0xC4
    wf(model_ctrl_addr + 0xBCu, right.y);
    wf(model_ctrl_addr + 0xC0u, up.y);
    wf(model_ctrl_addr + 0xC4u, fwd.y);
    // Row 2 (local Z) -> mc+0xC8..+0xD0
    wf(model_ctrl_addr + 0xC8u, right.z);
    wf(model_ctrl_addr + 0xCCu, up.z);
    wf(model_ctrl_addr + 0xD0u, fwd.z);
    // Row 3 (translation) -> mc+0xD4..+0xDC
    wf(model_ctrl_addr + 0xD4u, tx);
    wf(model_ctrl_addr + 0xD8u, ty);
    wf(model_ctrl_addr + 0xDCu, tz);

    // Additional translation delta added at L_002AF410 (keep zeroed so framing stays exact).
    wf(model_ctrl_addr + 0x94u, 0.0f);
    wf(model_ctrl_addr + 0x98u, 0.0f);
    wf(model_ctrl_addr + 0x9Cu, 0.0f);
    return true;
}

bool showroom_spawn_yard_car(int slot_id, int vehicle_id, int paint_index, float rot_y) {
    if (slot_id < 0 || slot_id >= static_cast<int>(battle_layout::kMaxCars)) return false;
    const uint32_t mgr_ptr = ee_r32(0x00495D80);
    if (!sane(mgr_ptr, sizeof(CarMgrTable))) return false;
    auto* mgr = reinterpret_cast<CarMgrTable*>(ee_ptr(mgr_ptr));

    auto& entry = mgr->actors[slot_id];
    entry.active = 1;
    entry.slot_id = slot_id;
    entry.flags = 0x52;
    entry.vehicle_id = vehicle_id;
    entry.paint_job_index = paint_index;
    if (slot_id >= mgr->active_count) {
        mgr->active_count = slot_id + 1;
    }

    float c = std::cos(rot_y), s = std::sin(rot_y);
    entry.world_transform.m[0][0] = c;
    entry.world_transform.m[0][1] = 0.0f;
    entry.world_transform.m[0][2] = s;
    entry.world_transform.m[0][3] = 0.0f;

    entry.world_transform.m[1][0] = 0.0f;
    entry.world_transform.m[1][1] = 1.0f;
    entry.world_transform.m[1][2] = 0.0f;
    entry.world_transform.m[1][3] = 0.0f;

    entry.world_transform.m[2][0] = -s;
    entry.world_transform.m[2][1] = 0.0f;
    entry.world_transform.m[2][2] = c;
    entry.world_transform.m[2][3] = 0.0f;

    entry.world_transform.m[3][0] = entry.position.x;
    entry.world_transform.m[3][1] = entry.position.y;
    entry.world_transform.m[3][2] = entry.position.z;
    entry.world_transform.m[3][3] = 1.0f;

    // Sync HomeMaster dealer yard bay vehicle ID (home + 0x4BC + 4 * slot_id)
    const uint32_t home_ptr = ee_r32(0x003CDA04);
    if (sane(home_ptr, 0xC04)) {
        ee_w32(home_ptr + 0x4BC + 4 * slot_id, static_cast<uint32_t>(vehicle_id));
    }

    return true;
}

void showroom_update_turntable(float dt) {
    if (!s_orbit_state.active || !s_orbit_state.turntable_enabled) return;
    s_orbit_state.turntable_angle += s_orbit_state.turntable_speed * dt;
    const float two_pi = 2.0f * static_cast<float>(M_PI);
    while (s_orbit_state.turntable_angle >= two_pi) {
        s_orbit_state.turntable_angle -= two_pi;
    }

    const uint32_t mgr_ptr = ee_r32(0x00495D80);
    if (sane(mgr_ptr, sizeof(CarMgrTable))) {
        auto* mgr = reinterpret_cast<CarMgrTable*>(ee_ptr(mgr_ptr));
        if (mgr->actors[0].active) {
            float c = std::cos(s_orbit_state.turntable_angle);
            float s = std::sin(s_orbit_state.turntable_angle);
            mgr->actors[0].world_transform.m[0][0] = c;
            mgr->actors[0].world_transform.m[0][2] = s;
            mgr->actors[0].world_transform.m[2][0] = -s;
            mgr->actors[0].world_transform.m[2][2] = c;
        }
    }
}

bool showroom_populate_garage_lot() {
    const uint32_t cdb_addr = ee_r32(0x003D9398);
    if (!sane(cdb_addr, sizeof(eod::CDBupgr))) return false;

    auto* cdb = reinterpret_cast<eod::CDBupgr*>(ee_ptr(cdb_addr));
    uint32_t count = std::min(4u, cdb->car_count);
    for (uint32_t i = 0; i < count; ++i) {
        if (cdb->cars[i].flags & 1) { // Owned slot
            showroom_spawn_yard_car(static_cast<int>(i), static_cast<int>(cdb->cars[i].vehicle_id), static_cast<int>(i), 0.0f);
        }
    }
    return true;
}

// -----------------------------------------------------------------------------
// Native Recomp HLE Wrappers
// -----------------------------------------------------------------------------

extern "C" void f_001C31A0(void) {
    const uint32_t camera_ctx_addr = arg_u32(0);
    const uint32_t director_addr = arg_u32(1);
    eod_cam_001C31A0();
    showroom_inject_camera_orbit(camera_ctx_addr, director_addr);
}

extern "C" void f_001D2DC8(void) {
    const uint32_t name_ptr = arg_u32(0);
    const int blend_flag = static_cast<int>(arg_u32(1));
    char track_name[64] = {};
    if (name_ptr && sane(name_ptr, 1)) {
        ee_read_string(name_ptr, track_name, sizeof(track_name));
    }
    f_001D2DC8_orig();
    showroom_on_play_track(track_name, blend_flag);
}
