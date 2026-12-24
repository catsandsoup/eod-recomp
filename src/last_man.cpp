#include "last_man.h"

#include "battle_layout.h"
#include "core/memory.h"
#include "netplay_hooks.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace {
constexpr uint32_t kRaceLaps = 0x0048501Cu;   // race lap count
constexpr uint32_t kDriverCount = 0x0048522Cu;
constexpr uint32_t kRaceClock = 0x003CDACCu;  // float race seconds
constexpr uint32_t kDrvSlot = 0x08, kDrvLap = 0x40;

std::vector<int> g_order;
std::vector<int> g_out_per_lap;  // index = completed laps
float g_last_clock = 0.0f;

float race_clock() {
    const uint32_t w = ee_r32(kRaceClock);
    float f;
    std::memcpy(&f, &w, 4);
    return f;
}
}  // namespace

namespace last_man {
int survivors(int cars, int laps, int completed) {
    int left = std::max(cars, 1);
    if (laps < 1) laps = 1;
    for (int c = 1; c <= completed && left > 1; ++c) {
        const int laps_left = laps - c + 1;
        left -= laps_left <= 1 ? left - 1 : (left - 1 + laps_left - 1) / laps_left;
    }
    return left;
}

const std::vector<int> &elimination_order() { return g_order; }
}  // namespace last_man

// Inject before `slt s6, v0, a1` at 0x1B9A00 (v0 = threshold, a1 = rank): returns the survivor count
// for this driver's completed laps; logs each elimination and each lap's total.
extern "C" int32_t eod_last_man_survivors(uint32_t driver, int32_t rank) {
    const float now = race_clock();
    if (now < g_last_clock) g_order.clear(), g_out_per_lap.clear();  // a new race
    g_last_clock = now;
    const int cars = static_cast<int>(ee_r32(kDriverCount));
    const int laps = static_cast<int>(ee_r32(kRaceLaps));
    const int completed = std::max(0, static_cast<int>(ee_r32(driver + kDrvLap)) - 1);
    const int left = last_man::survivors(cars, laps, completed);
    const int host_says = netplay_hooks::last_man_out ? netplay_hooks::last_man_out(ee_r32(driver + kDrvSlot)) : -1;
    if (host_says >= 0) return host_says ? 0 : cars;   // the caller puts out every car ranked below the number left
    if (rank > left) {
        const int slot = static_cast<int>(ee_r32(driver + kDrvSlot));
        if (std::find(g_order.begin(), g_order.end(), slot) == g_order.end()) g_order.push_back(slot);
        if (g_out_per_lap.size() <= static_cast<size_t>(completed)) g_out_per_lap.resize(completed + 1, 0);
        const int prev = completed > 0 ? last_man::survivors(cars, laps, completed - 1) : cars;
        const int n = ++g_out_per_lap[completed];
        std::fprintf(stderr, "[lastman] lap %d/%d: slot %d out (rank %d > %d)\n", completed, laps, slot, rank, left);
        if (n == prev - left)
            std::fprintf(stderr, "[lastman] lap %d/%d: %d eliminated, %d left\n", completed, laps, n, left);
    }
    return left;
}
