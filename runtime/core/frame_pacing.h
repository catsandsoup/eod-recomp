// frame_pacing.h - 60 Hz simulation pacing for 60 / 120 / 144 / 240 Hz / uncapped presentation.
// Every game frame is drawn once at its sim tick; presents above the sim rate re-show that image.
#pragma once

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace frame_pacing {

// Applies g_config.vsync / fps_limit (EOD_TARGET_FPS wins); runtime/main.cpp.
void apply_config();
// VSync-off present cap in Hz (0 = uncapped), for the GS thread's redraw loop (runtime/gs/gs.cpp).
double present_cap_hz();

class FramePacer {
public:
    static constexpr double kSimHz = 60.0;
    static constexpr double kSimDt = 1.0 / kSimHz;
    static constexpr double kMaxFrameDt = 0.25;

    void configure(double target_fps, bool interpolate_override = false, bool has_override = false) {
        target_fps_ = target_fps < 0.0 ? 0.0 : target_fps;
        const bool want_interp = has_override ? interpolate_override
                                              : (target_fps_ == 0.0 || target_fps_ > kSimHz);
        interp_enabled_.store(want_interp, std::memory_order_release);
        reset();
    }

    void configure_from_env() {
        double fps = kSimHz;
        bool fps_set = false;
        if (const char *v = std::getenv("EOD_TARGET_FPS"); v && *v) {
            fps_set = true;
            if (std::strcmp(v, "uncapped") == 0 || std::strcmp(v, "unlimited") == 0) {
                fps = 0.0;
            } else {
                char *end = nullptr;
                const double parsed = std::strtod(v, &end);
                fps = (end != v && parsed >= 0.0) ? parsed : kSimHz;
            }
        }
        bool has_override = false;
        bool override_val = false;
        if (const char *v = std::getenv("EOD_INTERPOLATE"); v && *v) {
            has_override = true;
            override_val = (v[0] != '0');
        }
        if (!fps_set && !has_override) {
            configure(kSimHz, false, true);
        } else {
            configure(fps, override_val, has_override);
        }
    }

    void reset() {
        accumulator_ = 0.0;
        sim_steps_ = 0;
        present_frames_ = 0;
    }

    void advance(double frame_dt_sec) {
        const double clamped = std::clamp(frame_dt_sec, 0.0, kMaxFrameDt);
        accumulator_ += clamped;
    }

    bool should_step_sim() const { return accumulator_ + 1e-9 >= kSimDt; }

    bool consume_sim_step() {
        if (!should_step_sim()) return false;
        accumulator_ -= kSimDt;
        if (accumulator_ < 0.0) accumulator_ = 0.0;
        ++sim_steps_;
        return true;
    }

    double alpha() const {
        if (!interpolation_enabled()) return 1.0;
        return std::clamp(accumulator_ / kSimDt, 0.0, 1.0);
    }

    bool interpolation_enabled() const { return interp_enabled_.load(std::memory_order_acquire); }
    double target_fps() const { return target_fps_; }
    double present_dt() const { return target_fps_ > 0.0 ? (1.0 / target_fps_) : 0.0; }
    uint64_t sim_steps() const { return sim_steps_; }
    uint64_t present_frames() const { return present_frames_; }
    void note_present() { ++present_frames_; }

private:
    double target_fps_ = kSimHz;
    double accumulator_ = 0.0;
    uint64_t sim_steps_ = 0;
    uint64_t present_frames_ = 0;
    std::atomic<bool> interp_enabled_{false};
};

inline FramePacer &global_pacer() {
    static FramePacer pacer;
    return pacer;
}

}  // namespace frame_pacing
