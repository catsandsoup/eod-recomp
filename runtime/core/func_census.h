// func_census.h - opt-in guest function census (EOD_FUNC_CENSUS).
//
//   EOD_FUNC_CENSUS=<path>          count every generated guest function entry (f_00XXXXXX)
//   EOD_FUNC_CENSUS_START_VB=<n>    zero the counts at vblank n (exclude boot / load noise)
//   EOD_FUNC_CENSUS_FRAMES=<n>      write the dump n vblanks after the start and stop counting
//   EOD_FUNC_CENSUS_RACES=1         count only from the start of a race's setup to the end of its results
//   EOD_FUNC_CENSUS_LABEL=<text>    free-form label written in the dump header
//
// The dump is "0x00XXXXXX <count>" lines sorted by count (descending), then address,
// preceded by '#' header lines (label, start/end vblank, measured vblanks). Without
// EOD_FUNC_CENSUS_FRAMES it is written at process exit. Unset, nothing is allocated and
// func_census_vblank() is a single null test. tools/func_census.py joins dumps with
// config/symbols.txt and config/hle.txt (docs/RUNTIME_AND_STATIC_AUDIT.md).
#pragma once
#include <cstdint>

extern "C" uint32_t *g_ee_census;

void func_census_vblank_slow(uint64_t vblank);
inline void func_census_vblank(uint64_t vblank) {
    if (g_ee_census) func_census_vblank_slow(vblank);
}
// Writes the dump now (idempotent; also run at exit).
void func_census_flush();
void func_census_race(bool begins);  // the outermost race setup frame opens or closes (src/race_setup.cpp)
