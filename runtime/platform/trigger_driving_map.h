// trigger_driving_map.h - which controller button does what while driving (Config::drive_pad).
//
// A place on the controller is a PadButton bit; PAD_L2 and PAD_R2 mean the left and right trigger. The game's own
// layout stays at its first set, so every action has one bit the game reads: Cross gas, Square brake, Triangle reverse,
// R1 handbrake, L1 look back, Circle camera, L2 turbo or weapon, Select back on the track. Start always pauses.
#pragma once
#include "platform.h"

#include <cstdint>

namespace pad_mapping {

enum DriveAction { DRIVE_GAS, DRIVE_BRAKE, DRIVE_REVERSE, DRIVE_HANDBRAKE, DRIVE_LOOK_BACK, DRIVE_CAMERA, DRIVE_WEAPON, DRIVE_RECOVER, DRIVE_COUNT };
inline constexpr uint16_t kDriveBit[DRIVE_COUNT] = {PAD_CROSS, PAD_SQUARE, PAD_TRIANGLE, PAD_R1, PAD_L1, PAD_CIRCLE, PAD_L2, PAD_SELECT};
struct DriveSet { const char *name; uint16_t pad[DRIVE_COUNT]; };
// The first is ours; the other two are the original game's Normal and Type 2.
inline constexpr DriveSet kDriveSets[] = {
    {"Triggers", {PAD_R2, PAD_L2, PAD_TRIANGLE, PAD_SQUARE, PAD_L1, PAD_CIRCLE, PAD_R1, PAD_SELECT}},
    {"Face buttons", {PAD_CROSS, PAD_SQUARE, PAD_TRIANGLE, PAD_R1, PAD_L1, PAD_CIRCLE, PAD_L2, PAD_SELECT}},
    {"Shoulder buttons", {PAD_R2, PAD_L1, PAD_TRIANGLE, PAD_CIRCLE, PAD_CROSS, PAD_R1, PAD_L2, PAD_SELECT}}};
// Every button an action can be moved to, in the order a list shows them.
inline constexpr uint16_t kDriveButtons[] = {PAD_CROSS, PAD_CIRCLE, PAD_SQUARE, PAD_TRIANGLE, PAD_L1, PAD_R1, PAD_L2, PAD_R2,
                                             PAD_SELECT, PAD_L3, PAD_R3, PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT};

// Only while driving with the menu closed: menus and the Career's own screens read the plain buttons.
inline bool should_use_modern_triggers(bool driving, bool menu_open) { return driving && !menu_open; }

// `out` holds the plain buttons; lt and rt are the triggers.
inline void apply_gamepad_driving_layout(HostPadState &out, uint8_t lt, uint8_t rt, bool driving,
                                         const uint16_t (&map)[DRIVE_COUNT] = kDriveSets[0].pad, uint8_t digital_threshold = 30) {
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
    uint16_t free = held;  // buttons with no action of their own keep a useful one
    out.buttons = combo ? out.buttons : held & PAD_START;
    const auto press = [&](int action, uint8_t pressure) {
        static constexpr int kPressure[DRIVE_COUNT] = {6, 7, 4, 9, 8, 5, 10, -1};
        if (pressure > digital_threshold) out.buttons |= kDriveBit[action];
        if (const int k = kPressure[action]; k >= 0 && pressure > out.pressure[k]) out.pressure[k] = pressure;
    };
    for (int a = 0; a < DRIVE_COUNT; ++a) {
        press(a, map[a] == PAD_L2 ? lt : map[a] == PAD_R2 ? rt : !combo && held & map[a] ? 255 : 0);
        free &= uint16_t(~map[a]);
    }
    if (combo) return;
    if (free & PAD_CROSS) press(DRIVE_GAS, 255);
    if (free & PAD_SQUARE) press(DRIVE_BRAKE, 255);
    if (free & PAD_R3) press(DRIVE_WEAPON, 255);
    if (free & PAD_L3) { out.buttons |= PAD_R2; out.pressure[11] = 255; }
    out.buttons |= free & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT);
}

}  // namespace pad_mapping
