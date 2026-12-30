// The derby's end (0x1443E8) and what its survivors get (0x1440B8), by derby_rules.h. Exact ports of both stay in
// src/decomp/arena.cpp; with EOD_DIFF the game plays by those, so that they can be compared.
#include "derby_rules.h"

#include "battle_driver.h"
#include "battle_layout.h"
#include "event_contract.h"
#include "match_hooks.h"
#include "netplay_hooks.h"
#include "core/cpu.h"
#include "core/memory.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>

extern "C" {
void port_001443E8(void);
void port_001440B8(void);
}

namespace {
constexpr uint32_t kTail = battle_layout::kKillDerbyTail, kStride = 0x48, kScore = 0x24, kOut = 0x34;
int32_t word(uint32_t a) { return static_cast<int32_t>(ee_r32(a)); }
bool comparing() { static const bool on = std::getenv("EOD_DIFF") != nullptr; return on; }
// Nobody plays: the computer drives for the seated players too, and nobody else is there.
bool nobody_plays() { return battle_driver_get_live_control().ai_autodrive && !(netplay_hooks::event_active && netplay_hooks::event_active()); }
[[maybe_unused]] const bool installed = [] {
    match_hooks::goes_on = [] {
        if (match_hooks::over) return !match_hooks::over();   // a match of our own can bring a car back
        return !comparing() && nobody_plays() && events::running().referee == events::Referee::Derby && !events::over();
    };
    return true;
}();
}  // namespace

extern "C" void f_001443E8(void) {
    if (comparing()) return port_001443E8();
    const uint32_t self = g_ee.r[4].uw[0];
    derby::Field f{word(self + kTail), word(self + kTail + 0x14), word(self + kTail + 0x10), word(self + kTail + 0xC)};
    // Seats the computer drives for their players are no humans in it: nobody would be left to play for.
    if (nobody_plays()) f.humans = 0;
    if (match_hooks::over ? match_hooks::over() : derby::over(f)) {
        if (!word(self + kTail + 4)) std::fprintf(stderr, "[derby] over: %d cars, %d out, %d of %d humans left\n", f.cars, f.out, f.humans_alive, f.humans);
        ee_w32(self + kTail + 4, 1);
    }
    g_ee.r[2].sd[0] = 1;
}

extern "C" void f_001440B8(void) {
    if (comparing()) return port_001440B8();
    const uint32_t self = g_ee.r[4].uw[0];
    std::array<bool, battle_layout::kMaxCars> out{};
    std::array<int32_t, battle_layout::kMaxCars> score{};
    const size_t n = std::min<size_t>(static_cast<size_t>(std::max(word(self + kTail), 0)), out.size());
    for (size_t i = 0; i < n; ++i) {
        const uint32_t row = self + static_cast<uint32_t>(i) * kStride;
        out[i] = word(row + kOut) == 1;
        score[i] = word(row + kScore);
    }
    derby::reward_survivors(std::span(out).first(n), std::span(score).first(n));
    for (size_t i = 0; i < n; ++i) ee_w32(self + static_cast<uint32_t>(i) * kStride + kScore, static_cast<uint32_t>(score[i]));
}
