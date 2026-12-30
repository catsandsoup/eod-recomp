#pragma once
#include <cstdint>

// Called before a new native world is constructed; guest pointers can be reused.
void battle_driver_reset();
// Set the pedals of a car whose driver has just had its say; gear -10 drives on by itself, -1 reverses.
void battle_driver_controls(uint32_t car, float steer, float gas, float brake, float handbrake, int gear);
// One pull of the trigger, if that slot has a loaded launcher.
void battle_driver_fire(uint32_t slot, uint32_t car);

// Apply World Editor controls after the native HumanDriver has produced its input.
void pie_update_player(uint32_t car);
// "AI drives" for the other split-screen seats (pads 1-3).
void pie_update_split_seat(uint32_t car, uint32_t pad);

// [grid] start/live census of every car; call once per world update (cheap unless logging).
void race_census();

// True when PIE 6-DOF Free Cam is active (EOD_FREE_CAM=1 or pie_live_control.ini free_cam=1 or live_link).
bool battle_driver_has_camera_view();
bool battle_driver_is_free_cam();

struct PieLiveControlUpdate {
    bool has_ai_autodrive = false, ai_autodrive = false;
    bool has_free_cam = false, free_cam = false;
    bool has_camera_view = false;
    int camera_view = -1;
    bool has_speed_boost = false;
    float speed_boost = 1.0f;
    bool has_grip_boost = false;
    float grip_boost = 1.0f;
    bool has_ride_height_delta = false;
    float ride_height_delta = 0.0f;
    bool has_arcade_mode = false;
    int arcade_mode = 0;
};

// Direct EE-thread control updates (used by src/live_link.cpp without 16-frame INI polling lag).
void battle_driver_set_live_control(const PieLiveControlUpdate &u);
PieLiveControlUpdate battle_driver_get_live_control();

// Replay onto the native, per-participant launcher. Host replay returns the
// muzzle position and launch velocity it used, for transmission to spectators.
bool battle_chicken_replay_launch(uint32_t slot, float pos[3], float vel[3]);
bool battle_chicken_replay_blast(uint32_t slot, const float pos[3]);
void battle_chicken_cancel(uint32_t slot);
