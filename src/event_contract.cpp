#include "event_contract.h"

#include "battle_layout.h"
#include "match_hooks.h"
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "ee.h"
#include "core/memory.h"

extern "C" {
void f_001DA4E8_orig(void);
void f_001DA528_orig(void);
}

namespace events {
namespace {
constexpr uint32_t kReferee = 0x003CF194u, kStarted = 0x003CF198u, kType = 0x003CF19Cu;
constexpr uint32_t kAskStillIn = 0x24, kAskOver = 0x28;   // methods of the referee

uint32_t ask(uint32_t master, uint32_t method, uint32_t slot, uint32_t ra) {
    const EEState saved = g_ee;
    g_ee.r[4].sd[0] = static_cast<int32_t>(master);
    g_ee.r[5].sd[0] = static_cast<int32_t>(slot);
    g_ee.r[29].sd[0] = static_cast<int32_t>(g_ee.r[29].uw[0] - 0x10u);
    g_ee.r[31].sd[0] = static_cast<int32_t>(ra);
    ee_call(ee_r32(ee_r32(master) + method));
    const uint32_t answer = g_ee.r[2].uw[0];
    g_ee = saved;
    return answer;
}

uint32_t ask_over(uint32_t m) {
    switch (running().referee) {
    case Referee::RedRover: case Referee::OldDerby: return ee_r32(m + 20);
    case Referee::Soccer:       return ee_r32(m + 0xF04) == 7;
    case Referee::Survival:     return ee_r32(m + 4476);
    case Referee::Derby:        return ee_r32(m + battle_layout::kKillDerbyTail + 4);
    case Referee::Gauntlet:     return ee_r32(m + 4) < 2;
    case Referee::King:         return ee_r32(m + 12);
    case Referee::PointToPoint: return ee_r32(m + 0x6AE4);
    case Referee::Wrangling:    return ee_r32(m + 20) == 2;
    case Referee::Detention:    return ee_r32(m + 16);
    case Referee::Trailer:      return ee_r32(m + battle_layout::kTrailerMasterTail + 0x0C);
    case Referee::Capture:      return ee_r32(m + 0x8028) == 2;
    case Referee::Battle:       return ee_r32(m + 4) == 2;
    default:                    return ask(m, kAskOver, 0, 0x001DA514u);   // free roam and the jumps
    }
}

uint32_t ask_still_in(uint32_t m, uint32_t slot) {
    switch (running().referee) {
    case Referee::RedRover: case Referee::OldDerby: return ee_r32(ee_r32(m + 8) + slot * 16 + 8) == 0xFFFFFFFFu && !ask_over(m);
    case Referee::Derby:        return ee_r32(m + 8 + slot * 0x48 + 0x2C) != 1 && !ask_over(m);
    case Referee::Soccer: case Referee::Gauntlet: case Referee::King: case Referee::Survival: return ask_over(m) ^ 1u;
    case Referee::PointToPoint: return ee_r32(m + 0x6AE0) && ee_r32(m + battle_layout::kP2PRecords + slot * 0x30 + 0x28);
    case Referee::Detention:    return !ask_over(m) && !ee_r32(ee_r32(m + 4) + slot * 16 + 4);
    case Referee::Trailer:      return ee_r32(m + slot * 0x1C + 0xC);
    case Referee::Capture:      return ee_r32(m + 0x8028) == 1;
    case Referee::Battle:       return ee_r32(m + 4) == 1;
    default:                    return ask(m, kAskStillIn, slot, 0x001DA56Cu);   // wrangling asks the car itself
    }
}

void gate_over() {
    const uint32_t m = ee_r32(kReferee);
    if (match_hooks::over) { g_ee.r[2].sd[0] = match_hooks::over(); return; }
    g_ee.r[2].sd[0] = static_cast<int32_t>(m ? ask_over(m) : 0u);
}
void gate_still_in() {
    const uint32_t m = ee_r32(kReferee);
    if (match_hooks::still_in) { g_ee.r[2].sd[0] = match_hooks::still_in(g_ee.r[4].uw[0]); return; }
    g_ee.r[2].sd[0] = static_cast<int32_t>(!m ? 1u : ee_r32(kStarted) ? ask_still_in(m, g_ee.r[4].uw[0]) : 0u);
}
}  // namespace

const Contract &running() { return of(ee_r32(kType)); }

uint32_t referee() {
    const uint32_t m = ee_r32(kReferee);
    return m && !(m & 3u) && m < EE_RAM_SIZE - 0x9000u ? m : 0u;
}

bool over() {
    if (match_hooks::over) return match_hooks::over();   // a match of our own judges (event_rules.h)
    const uint32_t m = referee();
    return m && ask_over(m);
}

bool still_in(uint32_t slot) {
    if (match_hooks::still_in) return match_hooks::still_in(slot);
    const uint32_t m = referee();
    return !m || (ee_r32(kStarted) && ask_still_in(m, slot));
}
}  // namespace events

// What the rest of the game asks: 17 callers of "still in" (AI, HUD, map), 2 of "over" (announcer).
extern "C" void f_001DA4E8(void) { diff_run(0x001DA4E8u, events::gate_over, f_001DA4E8_orig); }
extern "C" void f_001DA528(void) { diff_run(0x001DA528u, events::gate_still_in, f_001DA528_orig); }
