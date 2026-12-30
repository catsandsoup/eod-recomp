// Cars that belong to an event: table 0x3CBEE8 (4 x 0x14: event type, +4 per-difficulty, +8 humans drive it, +0xC
// every human, +0x10 chassis name; read by 0x12C580 / 0x12C398 / 0x12C2F0). Gauntlet hearse, Detention bus.
#pragma once

#include "core/memory.h"

#include <cctype>
#include <cstdint>

namespace special_chassis {

inline constexpr uint32_t kGauntlet = 0x4214u, kDetention = 0x09002223u;

// Visits the vehicles (table 0x3CBEE4, 0x54 each: number +4, name +8) with the chassis this event gives its humans.
template <class Fn>
inline void each_vehicle(uint32_t event_type, Fn &&fn) {
    uint32_t name = 0;
    for (uint32_t i = 0; i < 4 && !name; ++i) {
        const uint32_t e = 0x003CBEE8u + i * 0x14u;
        if (event_type && ee_r32(e) == event_type && ee_r32(e + 8)) name = ee_r32(e + 0x10);
    }
    if (!name) return;
    const uint32_t table = ee_r32(0x003CBEE4u), count = ee_r32(0x00439704u);
    if (!table || (table & 3u) || count > 4096 || table > EE_RAM_SIZE - count * 0x54u) return;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t v = table + i * 0x54u;
        for (uint32_t k = 0; k < 32; ++k) {
            const uint8_t a = ee_r8(v + 8 + k), b = ee_r8(name + k);
            if (std::tolower(a) != std::tolower(b)) break;
            if (a) continue;
            if (fn(ee_r32(v + 4))) return;
            break;
        }
    }
}

inline bool drives(uint32_t event_type, uint32_t vehicle) {
    bool yes = false;
    each_vehicle(event_type, [&](uint32_t number) { return yes = number == vehicle; });
    return yes;
}

// Its first vehicle number; false when the event has no such car.
inline bool vehicle(uint32_t event_type, uint32_t &number) {
    bool found = false;
    each_vehicle(event_type, [&](uint32_t n) { number = n; return found = true; });
    return found;
}

}  // namespace special_chassis
