#pragma once
// Netplay car state: read the native car, impose state on a puppet, smooth remote cars.
// Layout verified in docs/NETPLAY_STATE_SYNC.md (all offsets SLUS_209.10):
//   car object: 4x3 pose at +0x64 (right,up,forward,position), linear velocity +0x104,
//   angular velocity +0x110, controls +0x1B6C.., damage +0x1BEC.
//   physics master: contiguous 0xB0-byte records at *(0x494D30), count *(0x494D28):
//   +0x00 position, +0x10/+0x20/+0x30 rotation rows, +0x40 quaternion xyzw, +0x50 linear
//   velocity, +0x60 angular velocity. The car's copies are refreshed from it every step.
#include <cmath>
#include <cstdint>
#include <vector>
#include "netplay_puppet.h"
#include "battle_layout.h"
namespace netplay_car {
struct State {
    float pose[12] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0};   // rows right/up/forward, then position
    float vel[3] = {}, ang[3] = {};
    float steer = 0, gas = 0, brake = 0, handbrake = 0;
    int32_t gear = 0;
    float damage = 0;
    uint32_t damage_stage = 0;
    uint8_t warp_gen = 0;
};
constexpr uint32_t kPose = 0x64, kVel = 0x104, kAngVel = 0x110, kSteer = 0x1B6C, kGas = 0x1B70,
                   kBrake = 0x1B74, kHandbrake = 0x1B7C, kGear = 0x1B90, kDamage = 0x1BEC, kType = 0x1E0;
// Decomp compatibility mirror for native NetControlMode -> car + 0x1E0 ('P'=0x50, 'A'=0x41, 'S'=0x53).
constexpr uint32_t kTypeHuman = 0x50u, kTypeAiHandoff = 0x41u, kTypeSpectator = 0x53u;
constexpr uint32_t kParticipantTable = battle_layout::kParticipantTable;  // car by description slot (0x179A08; native 0x447458, relocated)
uint32_t slot_count();
uint32_t car_of_slot(uint32_t slot);        // 0 when absent
bool is_human(uint32_t car);                // type 0x50
uint32_t human_controller_of(uint32_t car); // verifies native HumanDriver + pad zero input
uint32_t body_of(uint32_t car);             // physics master record, 0 if not found
uint32_t attached_trailer(uint32_t tow_car); // single native trailer hitched to this tow car
bool valid_state(const State &s);           // finite pose/controls within native world limits
bool read(uint32_t car, State &s);
void write_controls(uint32_t car, const State &s);
void release_controls(uint32_t car);
void write_condition(uint32_t car, const State &s);
void write(uint32_t car, const State &s);   // body record + car copies
// A wheel remembers the ground it last stood on. Moved to lower ground with that memory, a car counts as metres underground
// and is shot into the air. Until the next ground lookup the wheels of this body hang free.
void lift_wheels(uint32_t body);
void set_down(uint32_t car, const State &s);
void before_step();                         // world-step wrapper hooks
void after_step();

void matrix_to_quat(const float rows[9], float q[4]);
void quat_to_matrix(const float q[4], float rows[9]);
State lerp(const State &a, const State &b, float t);   // pose slerp, linear elsewhere
State extrapolate(const State &s, float seconds);       // dead reckoning
void take_back_step(State &body, const State &placed, const State &before);  // the step it was placed ahead, from where it stood before

// Remote car timeline. Nearby solid cars use bounded prediction for contact; at distance the
// play-head runs behind the sender. The sender's clock is estimated from its best arrivals, so
// late packets do not move the play-head, and the delay grows with jitter and snapshot spacing.
// Both computers worked out the same crash: the driver's own car can stay where it is.
bool same_outcome(const State &now, const State &settled);
// Glides a car driven here to where the host settled a crash. A newer verdict during the glide bends it: the
// glide never jumps, starts over or stops dead, however far off or turned round the car is.
class Easing {
public:
    static constexpr float kStride = 1.2f, kTwist = .36f;   // metres and radians per second, kept while the glide takes under two seconds
    static constexpr float kFar = 25.f;   // metres; further off than this the car was put somewhere else, not hit
    State begin(const State &now, const State &settled);   // the state to write now: settled speed, unchanged place
    bool active() const { return active_; }
    void step(State &car);
    State settled(State car) const;   // where the glide will have taken it
    State short_of(State settled) const;   // where the glide has it now
    void settle();   // the car is right where it is: let the glide run out
    void stop() { *this = {}; }
private:
    float left_[6] = {}, speed_[6] = {};   // place and turn still to go, and how fast it goes
    float pull_ = 6.f;
    bool active_ = false;
};
class Remote {
public:
    // Longer than kStallSteps: a driver waiting for a crash verdict from overseas keeps sending the same old place,
    // and a car that ran out of road earlier stood still, then leapt.
    static constexpr float kExtrapolateMax = 45.f;
    static constexpr unsigned kStallSteps = 30;   // half a second without a newer snapshot
    static constexpr float kSpring = 7.f, kSpringFar = 24.f, kSpringUp = 10.f;   // per second; far = 8 m off
    void push(uint32_t tick, const State &s);
    bool ready() const { return !ring_.empty(); }
    float proximity_to(const State &car) const;
    State advance(int buffer_ms = 100, float proximity = 0, unsigned rtt_ms = 0);
    bool stalled() const { return steps_since_sample_ == kStallSteps; }
    void follow_native(const State &s) { shown_ = s; rest_springs(); }
    // First update of a race: the car has rolled off the grid by itself, so glide from there. A car metres off is placed.
    void start_from(const State &s) {
        if (shown_init_ || ring_.empty()) return;
        const float *at = ring_.back().s.pose;
        if (std::hypot(at[9] - s.pose[9], at[10] - s.pose[10], at[11] - s.pose[11]) < 3.f) { follow_native(s); shown_init_ = true; }
    }
    void pass() { ++steps_; }                      // a step on which the car was not shown from here: the sender's clock runs on
    // The game's own physics moved this car for a while (a crash): go on from there without a jump. The clock stays: learnt
    // again from one packet that came two steps late, the car's place was two steps off for everyone the host tells of it.
    void resume(const State &s) { ring_.clear(); known_ = head_init_ = false; steps_since_sample_ = 0; follow_native(s); shown_init_ = true; }
    void reset() { restart_timeline(); shown_init_ = false; steps_since_sample_ = 0; warp_gen_init_ = false; warp_gen_ = 0; }
    float delay_ticks(int buffer_ms) const;        // how far a distant car is shown behind its sender
    // The sender's tick on this machine's step clock, with arrival jitter removed.
    uint32_t local_tick(uint32_t sender_tick, uint32_t local_now) const;
    float jitter() const { return jitter_; }       // steps the latest packets came late
    float newest_tick() const { return ring_.empty() ? 0.f : (float)ring_.back().tick; }
private:
    struct Entry { uint32_t tick; State s; };
    std::vector<Entry> ring_;
    float head_ = 0;
    uint32_t steps_ = 0;                           // local world steps, the clock arrivals are measured on
    float offset_ = 0, jitter_ = 0, spacing_ = 2;  // sender tick minus local step; lateness; gap between snapshots
    unsigned steps_since_sample_ = 0;
    bool known_ = false;                           // the last step lay between two reports
    bool head_init_ = false, shown_init_ = false, clock_ = false;
    bool warp_gen_init_ = false;
    uint8_t warp_gen_ = 0;
    State shown_;
    float fix_vel_[3] = {}, fix_turn_[3] = {};     // speed of the springs that close the position and turn error
    float path_vel_[3] = {}, path_turn_[3] = {};   // speed of the target they follow
    void rest_springs() {
        for (int i = 0; i < 3; ++i) { fix_vel_[i] = fix_turn_[i] = 0; path_vel_[i] = shown_.vel[i]; path_turn_[i] = shown_.ang[i]; }
    }
    void restart_timeline() { ring_.clear(); known_ = head_init_ = clock_ = false; jitter_ = 0; spacing_ = 2; }
    State sample(float tick) const;
};
}  // namespace netplay_car
