// trigger_driving_map.h - which controller button does what while driving (Config::drive_pad).
//
// A place on the controller is a PadButton bit; PAD_L2 and PAD_R2 mean the left and right trigger. The game's own
// Normal preset (0x002AA61C) maps each driving action to a distinct bit: Cross gas, Square brake/auto-reverse,
// Circle dedicated reverse, R2 handbrake (e_brake), L1 look back, Triangle change view, L2 shoot chicken (weapon),
// and Select put back on track. Turbo uses HostPadState::turbo with zero shared pad bit. Start always pauses.
#pragma once
#include "platform.h"

#include <cstdint>

namespace pad_mapping {

enum DriveAction {
    DRIVE_GAS,
    DRIVE_BRAKE,
    DRIVE_REVERSE,
    DRIVE_HANDBRAKE,
    DRIVE_LOOK_BACK,
    DRIVE_CAMERA,
    DRIVE_CHICKEN,
    DRIVE_TURBO,
    DRIVE_RECOVER,
    DRIVE_COUNT
};
inline constexpr DriveAction DRIVE_WEAPON = DRIVE_CHICKEN;
inline constexpr uint16_t kDriveBit[DRIVE_COUNT] = {
    PAD_CROSS,     // DRIVE_GAS       (Button 1: dig_throttle)
    PAD_SQUARE,    // DRIVE_BRAKE     (Button 2: dig_braking)
    PAD_CIRCLE,    // DRIVE_REVERSE   (Button 3: reverse)
    PAD_R2,        // DRIVE_HANDBRAKE (Button 8: e_brake)
    PAD_L1,        // DRIVE_LOOK_BACK (Button 5: mirror_control)
    PAD_TRIANGLE,  // DRIVE_CAMERA    (Button 4: view)
    PAD_L2,        // DRIVE_CHICKEN   (Button 7: horn / weapon trigger)
    0,             // DRIVE_TURBO     (HostPadState::turbo; zero shared PS2 bit)
    PAD_SELECT     // DRIVE_RECOVER   (respawn / put back on track)
};
struct DriveSet { const char *name; uint16_t pad[DRIVE_COUNT]; };
inline constexpr DriveSet kDriveSets[] = {
    {"Triggers",         {PAD_R2,    PAD_L2,     PAD_CIRCLE, PAD_SQUARE, PAD_L1,    PAD_TRIANGLE, PAD_R1, PAD_CROSS, PAD_SELECT}},
    {"Face buttons",     {PAD_CROSS, PAD_SQUARE, PAD_CIRCLE, PAD_R2,     PAD_L1,    PAD_TRIANGLE, PAD_L2, PAD_R1,    PAD_SELECT}},
    {"Shoulder buttons", {PAD_R2,    PAD_L1,     PAD_CIRCLE, PAD_SQUARE, PAD_CROSS, PAD_TRIANGLE, PAD_L2, PAD_R1,    PAD_SELECT}}};
// Every button an action can be moved to, in the order a list shows them.
inline constexpr uint16_t kDriveButtons[] = {PAD_CROSS, PAD_CIRCLE, PAD_SQUARE, PAD_TRIANGLE, PAD_L1, PAD_R1, PAD_L2, PAD_R2,
                                             PAD_SELECT, PAD_L3, PAD_R3, PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT};

// Only while driving with the menu closed: menus and the Career's own screens read the plain buttons.
inline bool should_use_modern_triggers(bool driving, bool menu_open) { return driving && !menu_open; }

// `out` holds the plain buttons; lt and rt are the triggers.
inline void apply_gamepad_driving_layout(HostPadState &out, uint8_t lt, uint8_t rt, bool driving,
                                         const uint16_t (&map)[DRIVE_COUNT] = kDriveSets[0].pad, uint8_t digital_threshold = 30) {
    out.turbo = false;
    const uint16_t lt_bit = lt > digital_threshold ? PAD_L2 : 0, rt_bit = rt > digital_threshold ? PAD_R2 : 0;
    if (!driving) {
        out.buttons |= lt_bit | rt_bit;
        if (lt > out.pressure[10]) out.pressure[10] = lt;
        if (rt > out.pressure[11]) out.pressure[11] = rt;
        return;
    }
    const uint16_t held = out.buttons | lt_bit | rt_bit;
    // LB and RB together hold the cheat combinations: every plain button passes, none of their actions fire.
    const bool combo = (held & (PAD_L1 | PAD_R1)) == (PAD_L1 | PAD_R1);
    uint16_t free = held;
    out.buttons = combo ? out.buttons : held & PAD_START;
    const auto press = [&](int action, uint8_t pressure) {
        static constexpr int kPressure[DRIVE_COUNT] = {6, 7, 5, 11, 8, 4, 10, -1, -1};
        if (action == DRIVE_TURBO) {
            if (pressure > digital_threshold) out.turbo = true;
            return;
        }
        if (pressure > digital_threshold) out.buttons |= kDriveBit[action];
        if (const int k = kPressure[action]; k >= 0 && pressure > out.pressure[k]) out.pressure[k] = pressure;
    };
    for (int a = 0; a < DRIVE_COUNT; ++a) {
        press(a, map[a] == PAD_L2 ? lt : map[a] == PAD_R2 ? rt : !combo && (held & map[a]) ? 255 : 0);
        free &= uint16_t(~map[a]);
    }
    if (combo) return;
    // Keep D-pad left/right steering available when not explicitly assigned to a driving action;
    // never fall through unbound buttons into raw PS2 actions.
    out.buttons |= free & (PAD_LEFT | PAD_RIGHT);
}

}  // namespace pad_mapping
