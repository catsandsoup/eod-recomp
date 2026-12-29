// live_car_grab.h - a car the Creation Kit holds under the mouse cursor while the button is down.
// The game places it on every frame, so it cannot lag behind, fall or keep any speed.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <deque>

namespace eod::live_link {

class CarGrab {
public:
    static constexpr float kMaxThrow = 25.f;      // m/s
    static constexpr double kThrowWindow = .12;   // the last moments of the drag decide the throw
    static constexpr double kTimeout = 1.5;       // the editor repeats itself; silence means it is gone
    static constexpr float kRideHeight = .45f;    // a car's middle above the ground it stands on

    bool active = false;
    std::uint32_t slot = 0;
    float cursor[2]{};
    float yaw = 0;
    double heard = 0;

    // `along`: distance from the eye to the car on the cursor's ray.
    void begin(std::uint32_t car_slot, const float at[3], const float eye[3], const float dir[3], float along, double now) {
        active = true, slot = car_slot, reach_ = along, heard = now;
        trail_.clear();
        for (int k = 0; k < 3; ++k) offset_[k] = at[k] - (eye[k] + dir[k] * along);
    }
    // Where the car goes for this cursor ray. `solid` is the distance to whatever the ray meets, or
    // negative for the sky: the car stops in front of it instead of going through.
    void place(const float eye[3], const float dir[3], float solid, double now, float out[3]) {
        const float t = solid > 0 ? std::min(reach_, solid) : reach_;
        for (int k = 0; k < 3; ++k) out[k] = eye[k] + dir[k] * t + offset_[k];
        trail_.push_back({now, {dir[0], dir[1], dir[2]}});
        while (trail_.size() > 2 && now - trail_[1].time > kThrowWindow) trail_.pop_front();
    }
    // The speed the hand had, not that of the car, which may just have been set down on a hill.
    void let_go(double now, bool on_ground, float vel[3]) {
        active = false;
        vel[0] = vel[1] = vel[2] = 0;
        if (trail_.size() < 2 || now - trail_.back().time > kThrowWindow) return;
        const auto &a = trail_.front(), &b = trail_.back();
        const double dt = b.time - a.time;
        if (dt < .008) return;
        for (int k = 0; k < 3; ++k) vel[k] = float((b.dir[k] - a.dir[k]) * reach_ / dt);
        if (on_ground) vel[1] = std::max(vel[1], 0.f);
        const float speed = std::sqrt(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
        const float keep = speed < 1.f ? 0.f : std::min(1.f, kMaxThrow / speed);
        for (int k = 0; k < 3; ++k) vel[k] *= keep;
    }

private:
    struct Point { double time; float dir[3]; };
    std::deque<Point> trail_;
    float offset_[3]{}, reach_ = 0;
};

} // namespace eod::live_link
