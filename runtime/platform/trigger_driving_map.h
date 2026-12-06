// trigger_driving_map.h - shared Xbox/PlayStation controller trigger-driving mapper.
//
// When modern trigger-driving is active (RT = analog gas, LT = analog brake),
// the native PS2 L2 action (Chicken Launch / Turbo Boost / Look Back) cannot stay
// on LT without conflicting with braking. We auto-assign RB / R1 (when pressed
// alone, without L1) to fire PAD_L2 (with full pressure) while preserving the
// L1+R1 mod-combo modifier chord and keeping R3 as a secondary L2 alias.
#pragma once
#include "platform.h"

#include <cstdint>

namespace pad_mapping {

// Modern trigger-driving remaps RT/LT -> Cross/Square and RB/R1 -> L2 ONLY while
// driving gameplay is active and the overlay menu is closed, so RB/R1 tab
// switching and L2/R2 mod reordering work in the overlay even when paused mid-race.
inline bool should_use_modern_triggers(bool driving, bool menu_open) {
    return driving && !menu_open;
}

inline void apply_gamepad_driving_layout(HostPadState &out,
                                         uint8_t lt,
                                         uint8_t rt,
                                         bool modern_triggers,
                                         bool graphics_chord,
                                         uint8_t digital_threshold = 30) {
    if (modern_triggers) {
        // Physical face buttons (or a keyboard sharing this port) are full travel;
        // partial trigger pressure must not reduce their existing pressure.
        if (out.buttons & PAD_CROSS) out.pressure[6] = 255;
        if (out.buttons & PAD_SQUARE) out.pressure[7] = 255;

        const bool l1_held = (out.buttons & PAD_L1) != 0;
        const bool r1_held = (out.buttons & PAD_R1) != 0;
        const bool l1_r1_chord = l1_held && r1_held;

        // Auto-assign RB/R1 (when pressed alone, not part of the L1+R1 mod chord)
        // to PAD_L2 (Chicken Launch / Turbo Boost) with zero conflict with RT/LT.
        if (r1_held && !l1_held) {
            out.buttons &= ~PAD_R1;
            out.buttons |= PAD_L2;
            out.pressure[10] = 255;
        }

        // Stick clicks: R3 remains a secondary alias for PAD_L2 (unless the
        // L1+R1+R3 graphics chord is active); L3 maps to PAD_R2 (reverse).
        const uint16_t clicks = out.buttons & (PAD_L3 | PAD_R3);
        out.buttons &= ~(PAD_L3 | PAD_R3);
        if (clicks & PAD_R3) {
            if (graphics_chord && l1_r1_chord) {
                out.buttons |= PAD_R3;
            } else {
                out.buttons |= PAD_L2;
                out.pressure[10] = 255;
            }
        }
        if (clicks & PAD_L3) {
            out.buttons |= PAD_R2;
            out.pressure[11] = 255;
        }

        // Modern analog triggers: RT -> Cross (gas), LT -> Square (brake).
        if (rt > digital_threshold) out.buttons |= PAD_CROSS;
        if (lt > digital_threshold) out.buttons |= PAD_SQUARE;
        if (rt > out.pressure[6]) out.pressure[6] = rt;
        if (lt > out.pressure[7]) out.pressure[7] = lt;
    } else {
        // Classic PS2 layout (or in-menu): LT -> L2, RT -> R2.
        if (lt > digital_threshold) out.buttons |= PAD_L2;
        if (rt > digital_threshold) out.buttons |= PAD_R2;
        if (lt > out.pressure[10]) out.pressure[10] = lt;
        if (rt > out.pressure[11]) out.pressure[11] = rt;
    }
}

}  // namespace pad_mapping
