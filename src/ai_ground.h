// Where a car can drive: a grid of the reachable ground round the cars, found by asking for the height of the ground
// from where they stand outwards. A wall, a drop, a steep bank or a hole ends it. Pure: src/match_control.cpp asks the
// game, a test asks a made-up yard. The survey can be spread over many frames; nothing uses it before it is done.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace ai {

struct Vec { float x = 0, z = 0; };

class Ground {
public:
    struct Probe { bool there = false; float y = 0, up = 1; };                   // height, and how far the ground faces up: 1 is flat
    using Ask = std::function<Probe(float x, float z, float near_y)>;
    struct Seed { Vec at; float y = 0; };

    static constexpr int kSide = 640;           // cells each way
    static constexpr float kCell = 2.0f;        // m: 1280 m across
    static constexpr float kStep = 0.25f;       // m between two probes, so that no wall slips through
    static constexpr float kClimb = 0.45f, kUp = 0.72f;   // most a car climbs in one step; steepest ground it holds on to

    void begin(std::span<const Seed> cars);     // they stand on good ground
    bool survey(const Ask &ask, int probes);    // does this many more; true when all is known
    void clear() { *this = {}; }
    bool ready() const { return ready_; }
    size_t cells() const { return open_count_; }

    float room(Vec p) const;                    // m to the nearest wall, 0 where no car can be
    Vec open_near(Vec p, float room, float within) const;   // the nearest place with so much room round it; p if there is none
    // How far a car of this half width gets in a straight line, at most the whole way.
    float free_way(Vec from, Vec to, float half_width = 1.0f) const;
    bool straight(Vec from, Vec to, float half_width = 1.0f) const;
    // Round the walls: the furthest point of the way that can be driven to in a straight line. `to` if there is no way.
    // `forward` is where the nose points, {} if that does not matter.
    Vec toward(Vec from, Vec to, Vec forward = {}) const;

private:
    static constexpr uint8_t kOpen = 1, kNoEast = 2, kNoNorth = 4, kAsked = 8;
    int cell(Vec p) const;
    Vec middle(int c) const { return {left_ + (static_cast<float>(c % kSide) + 0.5f) * kCell, down_ + (static_cast<float>(c / kSide) + 0.5f) * kCell}; }
    void measure();
    std::vector<uint8_t> state_;
    std::vector<float> height_, room_;
    std::vector<int> queue_;
    size_t next_ = 0, open_count_ = 0;
    float left_ = 0, down_ = 0;
    bool ready_ = false;
};

}  // namespace ai
