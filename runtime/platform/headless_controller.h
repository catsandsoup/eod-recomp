// Local LiveLink controller taps used by headless UI verification. Unlike a
// keyboard tap, these take the same HostPadState route as a real controller.
#pragma once

#include "platform.h"

#include <algorithm>
#include <cstdlib>
#include <deque>
#include <mutex>
#include <optional>
#include <string_view>

extern uint64_t kernel_vblank_count();
extern uint64_t kernel_menu_hold_frames();

namespace headless_controller {

inline bool enabled() {
    const auto is_one = [](const char *value) { return value && std::string_view(value) == "1"; };
    return is_one(std::getenv("EOD_HEADLESS")) && is_one(std::getenv("EOD_HEADLESS_UI"));
}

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
        std::lock_guard<std::mutex> lock(mutex_);
        if (queue_.size() >= 16) return false;
        queue_.push_back({*state, std::clamp(frames, 1, 120)});
        connected_ = true;
        return true;
    }

    bool poll(uint64_t frame, HostPadState &out) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!connected_) return false;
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

inline TapQueue &tap_queue() {
    static TapQueue queue;
    return queue;
}

inline bool tap(std::string_view name, int frames) {
    return enabled() && tap_queue().enqueue(name, frames);
}

inline bool poll(int port, HostPadState *out) {
    return port == 0 && enabled() && tap_queue().poll(kernel_vblank_count() + kernel_menu_hold_frames(), *out);
}

} // namespace headless_controller
