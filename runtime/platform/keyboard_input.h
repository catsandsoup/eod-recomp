// Keyboard-only PC racing preset. Gamepad mappings are independent.
#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <vector>
#include "platform.h"

namespace keyboard_input {
enum class Context { Menu, Title, Driving };
// SLUS_209.10 producer globals, not elapsed-frame or image heuristics.
inline Context context(uint32_t title, uint32_t alternate_title, uint32_t game_loop, uint32_t modal) {
    if (title || alternate_title) return Context::Title;
    return game_loop && !modal ? Context::Driving : Context::Menu;
}
using Keys = std::array<bool, 256>; // Windows VK codes, shared with config.cpp
struct Binding {
    int key;
    uint16_t button;
    bool turbo = false;
};
inline bool reserved(int k) {
    return k == 'W' || k == 'A' || k == 'S' || k == 'D' || k == 0x0d || k == 0x1b || k == 0x20 ||
           (k >= 0x25 && k <= 0x28);
}
inline bool reserved_paintkit(int k) {
    return reserved(k) || k == 'Q' || k == 'E';
}
// True when the Paintkit editor is open (0x003D8198 != 0) and in active Spray Paint ("Paint Your Car", mode 2)
// or active Decal Placement (mode 3).
inline bool is_paintkit_painting_active(const uint8_t *ram, uint32_t ram_size) {
    if (!ram || ram_size < 0x003D819Cu) return false;
    uint32_t pk = 0;
    std::memcpy(&pk, ram + 0x003D8198u, sizeof(pk));
    if (!pk || (pk & 3u) || pk > ram_size - 0xE4u) return false;
    uint32_t mode = 0;
    std::memcpy(&mode, ram + pk + 0xE0u, sizeof(mode));
    return mode == 2u || mode == 3u;
}
// Controller-first keyboard ownership (matches SDL3): keyboard owns port 0 (P1) when no
// controller is on port 0, and moves to port 1 (P2) when a controller is on port 0 and
// port 1 has no controller (enabling 1-pad + keyboard 2-player split-screen).
inline bool port_uses_keyboard(int port, bool port_controller_connected, bool port0_controller_connected) {
    return (port == 0 && !port_controller_connected) ||
           (port == 1 && !port_controller_connected && port0_controller_connected);
}
class Mapper {
    Keys previous_{}, blocked_{};
    Context previous_context_ = Context::Menu;
    bool initialized_ = false, previous_racing_ = false;
public:
    HostPadState read(const Keys &snapshot, Context ctx, bool racing, const std::vector<Binding> &bindings, bool focused = true, bool paintkit_active = false) {
        const Keys physical = focused ? snapshot : Keys{};
        // Decouple menu navigation vs. driving action keys across modal transitions (BUG-01/BUG-02):
        // - Entering Driving from Menu: block held menu confirm/cancel/nav keys (Enter, Esc, Space,
        //   Q, E, Arrows) until released, while letting held gas/steering (WASD) survive countdown.
        // - Entering Menu/Title from Driving: block all held keys so held driving throttle/steer
        //   never misfires menu navigation or instant confirm/cancel.
        if (initialized_ && ((racing && ctx != previous_context_) || racing != previous_racing_)) {
            const bool entering_menu = racing && ctx != Context::Driving && previous_context_ == Context::Driving;
            for (size_t k = 0; k < physical.size(); ++k) {
                const bool menu_key = (k == 0x0d || k == 0x1b || k == 0x20 || k == 'Q' || k == 'E' ||
                                       (k >= 0x25 && k <= 0x28));
                if ((entering_menu || menu_key) && physical[k] && previous_[k]) blocked_[k] = true;
            }
        }
        Keys keys{};
        for (size_t k = 0; k < keys.size(); ++k) {
            if (!physical[k]) blocked_[k] = false;
            keys[k] = physical[k] && !blocked_[k];
        }
        previous_ = physical;
        previous_context_ = ctx;
        previous_racing_ = racing;
        initialized_ = true;
        HostPadState out;
        out.connected = true;
        if (paintkit_active) {
            for (const Binding &b : bindings)
                if (!b.turbo && b.key > 0 && b.key < 256 && keys[b.key] && !reserved_paintkit(b.key))
                    out.buttons |= b.button;
            // Paintkit nozzle/decal mode: decouple Left Stick (WASD) from D-Pad (Arrows/Q/E).
            out.buttons &= ~(PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT);
            const bool s_up = keys['W'], s_down = keys['S'], s_left = keys['A'], s_right = keys['D'];
            const bool d_up = keys[0x26], d_down = keys[0x28];
            const bool d_left = keys[0x25] || keys['Q'], d_right = keys[0x27] || keys['E'];
            out.lx = s_left == s_right ? 128 : s_left ? 0 : 255;
            out.ly = s_up == s_down ? 128 : s_up ? 0 : 255;
            if (d_left != d_right) out.buttons |= d_left ? PAD_LEFT : PAD_RIGHT;
            if (d_up != d_down) out.buttons |= d_up ? PAD_UP : PAD_DOWN;
            if (keys[0x20] || keys[0x0d]) {
                out.buttons |= PAD_CROSS;
                out.pressure[6] = 255;
            }
            if (keys[0x1b]) out.buttons |= PAD_CIRCLE;
            return out;
        }
        if (ctx == Context::Driving || !racing) {
            // Driving uses the player's remappable action bindings directly (zero reserved-key blocking
            // and zero hardcoded WASD/Space/C overrides), while keeping Escape fixed to Pause.
            for (const Binding &b : bindings) {
                if (b.key > 0 && b.key < 256 && keys[b.key]) {
                    if (b.turbo) out.turbo = true;
                    else out.buttons |= b.button;
                }
            }
            if (ctx == Context::Driving && keys[0x1b]) out.buttons |= PAD_START;
        } else {
            // Menu / Title navigation is strictly isolated from driving remaps so rebinding throttle,
            // brake, steering, reverse, or camera never hijacks menu navigation.
            const bool up = keys['W'] || keys[0x26], down = keys['S'] || keys[0x28];
            const bool left = keys['A'] || keys[0x25], right = keys['D'] || keys[0x27];
            if (left != right) out.buttons |= left ? PAD_LEFT : PAD_RIGHT;
            if (up != down) out.buttons |= up ? PAD_UP : PAD_DOWN;
            if (keys[0x0d]) out.buttons |= ctx == Context::Title ? PAD_START : PAD_CROSS;
            if (keys[0x1b]) out.buttons |= PAD_CIRCLE;
            if (keys['Q']) out.buttons |= PAD_L1;
            if (keys['E']) out.buttons |= PAD_R1;
        }
        const bool left = out.buttons & PAD_LEFT, right = out.buttons & PAD_RIGHT;
        const bool up = out.buttons & PAD_UP, down = out.buttons & PAD_DOWN;
        if (left && right) out.buttons &= ~(PAD_LEFT | PAD_RIGHT);
        if (up && down) out.buttons &= ~(PAD_UP | PAD_DOWN);
        out.lx = left == right ? 128 : left ? 0 : 255;
        out.ly = up == down ? 128 : up ? 0 : 255;
        return out;
    }
};
} // namespace keyboard_input
