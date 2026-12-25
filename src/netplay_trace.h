#pragma once
#include <cstdint>
// Diagnostic only: observes bytes returned by the native SDK pad read.
void netplay_trace_pad(int port, int slot, uint32_t length, const uint8_t *data);

// Every car on every world step, for race.motion (src/live_link.cpp) and the race_measure tool.
namespace motion_watch {
struct Car {
    uint32_t steps = 0, hops = 0, turn_hops = 0, frozen = 0, placed = 0, worst_tick = 0;   // frozen: times it stood still for four steps with speed on
    // A hop: further in one step than in the steps before and after. A crash changes speed once and is none.
    float worst_hop = 0, worst_turn = 0;   // metres, degrees
    // Surge: how much faster or slower the car is seen to move than its driver goes, over ten steps, in percent.
    uint32_t surges = 0, surge_steps = 0; float worst_surge = 0, surge_sum = 0;
    bool human = false, remote = false;
};
constexpr float kSurge = 5.f;   // percent
constexpr float kHop = .03f, kTurnHop = 2.f;   // an AI car hit on this computer, no network involved, twitches up to 1.2 degrees
struct Clock { uint32_t steps = 0, late = 0, doubled = 0, skipped = 0; float worst_ms = 0; };
const Car &car(uint32_t slot);
const Clock &clock();
void reset();
void put_back(uint32_t slot);   // it returned to the race somewhere else: no hop, however short the way
}
