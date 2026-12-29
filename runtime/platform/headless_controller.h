// LiveLink controller input for headless UI verification and agent-driven runs
// (EOD_VIRTUAL_PADS, src/agent_mcp.cpp). It takes the same HostPadState route as a
// real controller.
#pragma once

#include "platform.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdlib>
#include <deque>
#include <mutex>
#include <optional>
#include <string_view>

extern uint64_t kernel_vblank_count();
extern uint64_t kernel_menu_hold_frames();

namespace headless_controller {

// EOD_VIRTUAL_PADS=1..4: that many controllers are plugged in from the start, in windowed runs too.
inline int virtual_pads() {
    static const int count = [] {
        const char *v = std::getenv("EOD_VIRTUAL_PADS");
        return v ? std::clamp(std::atoi(v), 0, 4) : 0;
    }();
    return count;
}

inline bool enabled() {
    if (virtual_pads() > 0) return true;
    const auto is_one = [](const char *value) { return value && std::string_view(value) == "1"; };
    return is_one(std::getenv("EOD_HEADLESS")) && is_one(std::getenv("EOD_HEADLESS_UI"));
}

// Keys an agent holds down (virtual-key codes). The game's own keyboard reading adds them to the real ones, so keyboard
// driving is tested through the same code a player uses.
struct HeldKeys {
    std::array<std::atomic<bool>, 256> down{};
    std::atomic<bool> used{false};              // ever: from then on an idle test controller does not speak over the keyboard
    void set(int vk, bool on) { if (vk > 0 && vk < 256) { down[static_cast<size_t>(vk)] = on; if (on) used = true; } }
    bool any() const { return std::any_of(down.begin(), down.end(), [](const auto &k) { return k.load(); }); }
};
inline HeldKeys held_keys;

inline std::optional<HostPadState> state_for(std::string_view name) {
    HostPadState state;
    state.connected = true;
    struct Button { std::string_view name; uint16_t mask; };
    constexpr Button buttons[] = {{"pad_up",PAD_UP},{"pad_down",PAD_DOWN},{"pad_left",PAD_LEFT},
        {"pad_right",PAD_RIGHT},{"pad_a",PAD_CROSS},{"pad_b",PAD_CIRCLE},{"pad_x",PAD_SQUARE},
        {"pad_y",PAD_TRIANGLE},{"pad_lb",PAD_L1},{"pad_rb",PAD_R1},{"pad_lt",PAD_L2},
        {"pad_rt",PAD_R2},{"pad_start",PAD_START},{"pad_select",PAD_SELECT},
        {"pad_l3",PAD_L3},{"pad_r3",PAD_R3}};
    for (const auto &button : buttons) {
        if (button.name != name) continue;
        state.buttons = button.mask;
        constexpr uint16_t order[] = {PAD_RIGHT,PAD_LEFT,PAD_UP,PAD_DOWN,PAD_TRIANGLE,PAD_CIRCLE,
            PAD_CROSS,PAD_SQUARE,PAD_L1,PAD_R1,PAD_L2,PAD_R2};
        for (int i = 0; i < 12; ++i) if (button.mask & order[i]) state.pressure[i] = 255;
        return state;
    }
    const bool left = name.starts_with("pad_ls_");
    if (!left && !name.starts_with("pad_rs_")) return std::nullopt;
    const auto direction = name.substr(7);
    auto &x = left ? state.lx : state.rx;
    auto &y = left ? state.ly : state.ry;
    if (direction == "up") y = 0;
    else if (direction == "down") y = 255;
    else if (direction == "left") x = 0;
    else if (direction == "right") x = 255;
    else return std::nullopt;
    return state;
}

class TapQueue {
public:
    bool enqueue(std::string_view name, int frames) {
        const auto state = state_for(name);
        if (!state) return false;
        return enqueue(*state, std::clamp(frames, 1, 120));
    }

    bool enqueue(const HostPadState &state, int frames) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (queue_.size() >= 256) return false;
        queue_.push_back({state, std::max(frames, 1)});
        connected_ = true;
        return true;
    }

    bool idle() {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty() && remaining_ == 0;
    }

    bool poll(uint64_t frame, HostPadState &out, bool plugged_in = false) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!connected_ && !plugged_in) return false;
        if (!last_frame_ || *last_frame_ != frame) {
            last_frame_ = frame;
            // Each button remains down for the requested observed frames, then
            // emits a neutral frame so repeated taps produce distinct edges.
            if (remaining_ > 0) {
                if (--remaining_ == 0) current_ = neutral();
            } else if (!queue_.empty()) {
                current_ = queue_.front().state;
                remaining_ = queue_.front().frames;
                queue_.pop_front();
            } else {
                current_ = neutral();
            }
        }
        if (!current_.connected) return false;  // pulled out for a while
        out = current_;
        return true;
    }

private:
    struct Tap { HostPadState state; int frames; };
    static HostPadState neutral() {
        HostPadState state;
        state.connected = true;
        return state;
    }
    std::mutex mutex_;
    std::deque<Tap> queue_;
    HostPadState current_ = neutral();
    std::optional<uint64_t> last_frame_;
    bool connected_ = false;
    int remaining_ = 0;
};

inline TapQueue &tap_queue(int port = 0) {
    static TapQueue queues[4];
    return queues[std::clamp(port, 0, 3)];
}

// "pad_a" is the first controller, "p2.pad_a" .. "p4.pad_a" the others.
inline bool tap(std::string_view name, int frames) {
    int port = 0;
    if (name.size() > 3 && name[0] == 'p' && name[2] == '.') {
        port = name[1] - '1';
        name.remove_prefix(3);
    }
    if (port < 0 || port > 3 || (port > 0 && port >= virtual_pads())) return false;
    return enabled() && tap_queue(port).enqueue(name, frames);
}

inline bool poll(int port, HostPadState *out) {
    const bool plugged_in = port >= 0 && port < virtual_pads();
    return (port == 0 || plugged_in) && enabled() &&
           tap_queue(port).poll(kernel_vblank_count() + kernel_menu_hold_frames(), *out, plugged_in);
}

} // namespace headless_controller
