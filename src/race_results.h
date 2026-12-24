// race_results.h - final standings of every car (1..battle_layout::kMaxCars) for the Unified UI results view
// (runtime/ui/results_screen.h). Native reads of the game's own standings; no retail menu involved.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "../runtime/ui/results_screen.h"

namespace race_results {

// result_buf: the results struct RunRaceContest fills at race end (src/decomp_race_lifecycle.cpp
// decomp_00114358, sp+0x30 = `result_buf`, after f_001D9B60 / f_00115B70): {+0 count, +4, +8, +0xC finished,
// records of 0xC at +0x10 + slot*0xC whose +0 is the 1-based place}. Grown to kResultsBytes for every car.
// 0 = read the live standings (quit mid-event, or no results struct): master results (vtable+116 of the
// master at 0x3CF194) for arena modes, the race director's per-driver finish order / rank for races.
// track / event: display names for the title (empty: taken from the pending offline match when known).
unified_results::RaceResults collect(uint32_t result_buf = 0, bool aborted = false,
                                     const std::string &track = {}, const std::string &event = {});

// The verdict of an arena event's referee, by slot: 1 for the winners, all of one team alike. False: no referee.
bool referee_places(std::vector<int> &place, uint32_t cars);

// One "[results]" line per car (place, slot, driver, status, time) plus a summary line.
void log(const unified_results::RaceResults &r);

// Per world tick (game_patches.cpp f_001B5840). Developer preview only (EOD_RESULTS_PREVIEW=1): when the
// local player finishes a race, collect, log and show the results view. Real routing calls collect()+show().
void tick();

}  // namespace race_results
