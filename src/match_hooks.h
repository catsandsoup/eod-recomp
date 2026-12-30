// What the game asks a running match (src/match_control.cpp installs these for as long as one is on; otherwise null and
// the game keeps its own rules). Slots are places in the participant table, as at car + 0x1DC; `by` is -1 for the world.
#pragma once
#include <cstdint>
#include <string_view>
#include <vector>

namespace netplay { struct Writer; struct Reader; }

namespace match_hooks {
inline float (*damage)(int by, int victim, float raw) = nullptr;   // what is left of it
inline void (*hit)(int by, int victim, float damage) = nullptr;    // it was done
inline bool (*may_fire)(int slot) = nullptr;
inline bool (*may_return)(int slot) = nullptr;                     // may the event's own referee respawn it now?
inline bool (*over)() = nullptr;
inline bool (*still_in)(uint32_t slot) = nullptr;
inline std::vector<uint32_t> (*places)() = nullptr;                // every slot, best first
// Always installed by match_control.cpp, null in a test without it.
inline void (*step)() = nullptr;                        // once per world step, before the game's own
inline void (*driven)(uint32_t car, bool ai) = nullptr; // after its driver has set the pedals
inline void (*new_world)() = nullptr;                   // a new world is about to be built
// The same moments for the hardest drivers and those who hunt the leader (src/race_drivers.cpp): any event, no match needed.
inline void (*drivers_step)() = nullptr;
inline void (*drivers_driven)(uint32_t car) = nullptr;
inline void (*drivers_hit)(int by, int victim, float damage) = nullptr;
inline void (*drivers_new_world)() = nullptr;
// Offline: the event goes on although the local player is out of it, so its results wait (src/derby_referee.cpp).
inline bool (*goes_on)() = nullptr;
}  // namespace match_hooks

namespace match_control {
// Host: the pages that are due for the guests, empty most of the time. Guest: one page; false if it is broken.
std::vector<netplay::Writer> due(uint64_t now_us);
bool receive(netplay::Reader &r);
// The menu's: this event with the next green light, by the host or offline. Empty: the next race is an ordinary one.
bool start_event(std::string_view name);
}  // namespace match_control
