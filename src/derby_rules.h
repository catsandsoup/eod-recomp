// When a demolition derby is over, and what its survivors get. Pure; src/derby_referee.cpp asks for the game's own fields.
#pragma once
#include <cstdint>
#include <span>

namespace derby {

struct Field { int cars = 0, out = 0, humans = 0, humans_alive = 0; };

// The original also ended a field without any human at once, since no human was alive. Such a field plays to its last car.
inline bool over(const Field &f) { return f.out >= f.cars - 1 || (f.humans > 0 && f.humans_alive == 0); }

// A point to each car still running. The original first drew lots among them, a wreck and one or two points for each
// draw, until one was left: wrecks nobody made. Those are not made up here.
inline void reward_survivors(std::span<const bool> out, std::span<int32_t> score) {
    for (size_t i = 0; i < out.size() && i < score.size(); ++i) if (!out[i]) ++score[i];
}

}  // namespace derby
