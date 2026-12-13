#pragma once
#include "battle_driver.h"
#include <cstdint>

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
    PieLiveControlUpdate (*get_live_ctrl)() = nullptr;
    void (*set_free_cam_pose)(const float pos[3], const float *yaw, const float *pitch) = nullptr;
};

void set_guest_ops(const GuestOps &ops);
GuestOps guest_ops();

// Direct test helpers (safe in standalone tests without EOD_LIVE_PORT or full runtime).
bool start_on_port(uint16_t port);
void stop();
uint16_t bound_port();
bool is_running();

} // namespace eod::live_link
