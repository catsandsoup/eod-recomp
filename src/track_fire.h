// What on the track can burn, hay mostly, and setting it alight (src/decomp/fire.cpp). Fires spread by themselves the way
// the game has it: a burning car, burning ground and an exploding tank light what is near.
#pragma once
#include <cstdint>

namespace track_fire {
enum class State : uint8_t { Whole, Burning, Burnt };
struct Thing { float x = 0, y = 0, z = 0; State state = State::Whole; };
int count();                        // on this track; 0 on most
bool look(int n, Thing &out);
bool regrow(int n);                 // whole again, if it has burnt down
bool light(int n);                  // false: no such thing, burnt already, or too many burn
inline void (*caught)(int n) = nullptr;   // told of every one that catches fire, whoever lit it
}  // namespace track_fire
