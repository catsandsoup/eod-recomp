// Last Man Race (event 0x00082118) lap eliminations, scaled to any car and lap count.
// Retail (0x1B9650 RaceDriverCrossLine, event bit 0x80000 at 0x484FEC): a driver crossing the line with
// lap (+0x40, after the increment) and rank (+0x44) is out (+0x94 = 3) when rank > cars - lap + 1, cars =
// 0x48522C, with the session lap count forced to cars - 1 (0x120940). Native rule: after c completed laps of L,
// survivors S(c) = S(c-1) - ceil((S(c-1) - 1) / (L - c + 1)), S(0) = cars, so exactly one car is left when lap L
// ends; L = cars - 1 gives S(c) = cars - c, the retail threshold. Hooked at 0x1B9A00 (tools/recomp.py).
#pragma once
#include <cstdint>
#include <vector>

namespace last_man {
int survivors(int cars, int laps, int completed);
// Slots in the order they were eliminated (first out first), for the current race.
const std::vector<int> &elimination_order();
}  // namespace last_man
