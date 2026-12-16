#pragma once
// Cross-platform (Windows/macOS/Linux) online lobby, grid-size, bot-count,
// roster validation, and deterministic tick-step boundary invariants.
//
// Pure C++17 with zero graphics, audio, UI, or EE memory dependencies so both
// the game runtime (netplay_session.cpp / battle_bots.cpp) and headless server
// targets compile and test the exact same rules.
#include <algorithm>
#include <array>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <vector>
#include "netplay_slot_mask.h"

namespace netplay {

struct LobbyInvariants {
    static constexpr int kMinLobbyCapacity = 2;
    static constexpr int kMaxLobbyCapacity = static_cast<int>(kMaxSlotBits);  // battle_layout::kMaxCars
    static constexpr int kMaxExplicitAiBots = kMaxLobbyCapacity - 1;
    static constexpr int kAiFillToMax = kMaxLobbyCapacity;  // AI byte value meaning "fill to lobby capacity"
    static constexpr int kAiGameDefault = kAiFillToMax + 1;  // AI byte value meaning "the event's retail roster" (lobby default)
    static constexpr uint32_t kTrailerEventFlag = 0x800u;
    static constexpr uint8_t kAiOwner = 0xFFu;
    static constexpr uint8_t kStartAiEventDefault = 0xFFu;
    static constexpr uint8_t kStartAiLegacyFallback = 0xFEu;
};

// Clamp host lobby capacity so at least 2 players (and all currently connected
// players) always fit, never exceeding kMaxLobbyCapacity.
inline unsigned clamp_lobby_capacity(int desired, int connected_guests, int max_capacity = LobbyInvariants::kMaxLobbyCapacity) {
    const int ceiling = std::clamp(max_capacity, LobbyInvariants::kMinLobbyCapacity, LobbyInvariants::kMaxLobbyCapacity);
    const int floor = std::clamp(1 + std::max(0, connected_guests), LobbyInvariants::kMinLobbyCapacity, ceiling);
    return static_cast<unsigned>(std::clamp(desired, floor, ceiling));
}

// Maximum driver slots for an event type (trailer races pair 1 trailer per
// driver inside the same grid, halving driver capacity).
inline uint32_t max_drivers_for_event(uint32_t event_type, uint32_t max_vehicles = LobbyInvariants::kMaxLobbyCapacity) {
    const bool trailer_race = (event_type & LobbyInvariants::kTrailerEventFlag) != 0;
    return trailer_race ? (max_vehicles / 2u) : max_vehicles;
}

// Canonical event AI bot count shared between host K::Start and guest K_START:
//   -1      = event default: the retail roster (lobby GAME DEFAULT, 1v1 human Battle)
//   0..kMaxExplicitAiBots = explicit AI count, clamped so humans + AI <= max_capacity
inline int resolve_event_ai_count(bool human_battle, int lobby_ai_count, unsigned lobby_capacity, uint32_t human_count) {
    if (human_battle || lobby_ai_count < 0 || lobby_ai_count >= LobbyInvariants::kAiGameDefault) return -1;
    const int clamped_humans = std::clamp(static_cast<int>(human_count), 1, LobbyInvariants::kMaxLobbyCapacity);
    const int remaining_global = std::max(0, LobbyInvariants::kMaxLobbyCapacity - clamped_humans);
    if (lobby_ai_count >= LobbyInvariants::kAiFillToMax) {
        const int cap = std::clamp(static_cast<int>(lobby_capacity), LobbyInvariants::kMinLobbyCapacity, LobbyInvariants::kMaxLobbyCapacity);
        return std::clamp(cap - clamped_humans, 0, remaining_global);
    }
    return std::clamp(lobby_ai_count, 0, std::min(LobbyInvariants::kMaxExplicitAiBots, remaining_global));
}

// Validate the K_START trailing AI byte on the wire.
inline bool valid_start_ai_byte(uint32_t start_ai_byte) {
    return start_ai_byte <= static_cast<uint32_t>(LobbyInvariants::kMaxExplicitAiBots) ||
           start_ai_byte == LobbyInvariants::kStartAiEventDefault ||
           start_ai_byte == LobbyInvariants::kStartAiLegacyFallback;
}

// Resolve guest event_ai_count from K_START wire byte + lobby fallback.
inline int resolve_guest_start_ai_count(uint32_t start_ai_byte, bool human_battle, int lobby_ai_count,
                                        unsigned lobby_capacity, const SlotMask &participant_mask) {
    const uint32_t humans = 1u + static_cast<uint32_t>(participant_mask.count());
    if (start_ai_byte == LobbyInvariants::kStartAiEventDefault) return -1;
    if (start_ai_byte <= static_cast<uint32_t>(LobbyInvariants::kMaxExplicitAiBots)) {
        const int remaining = std::max(0, LobbyInvariants::kMaxLobbyCapacity - static_cast<int>(humans));
        return std::min(static_cast<int>(start_ai_byte), remaining);
    }
    return resolve_event_ai_count(human_battle, lobby_ai_count, lobby_capacity, humans);
}

// Resolve final driver count for Battle/Race grid construction given local
// humans, remote humans, explicit AI override (-1 = none), and event type.
inline uint32_t resolve_grid_driver_count(uint32_t local_humans, uint32_t remote_humans, int override_ai, uint32_t event_type,
                                          uint32_t max_vehicles = LobbyInvariants::kMaxLobbyCapacity) {
    const uint32_t max_drivers = max_drivers_for_event(event_type, max_vehicles);
    const uint32_t ai = override_ai > 0 ? static_cast<uint32_t>(override_ai) : 0u;
    const uint32_t sum = local_humans + remote_humans + ai;
    return std::min(sum, max_drivers);
}

// Validate a decoded K_ROSTER slot vector on a guest:
// - 1..kMaxLobbyCapacity slots
// - every non-AI owner is < kMaxLobbyCapacity and appears at most once
// - host (owner 0) and the local guest (local_id) are both present
template <typename SlotT>
inline bool validate_guest_roster(const std::vector<SlotT> &slots, uint8_t local_id,
                                  size_t max_slots = LobbyInvariants::kMaxLobbyCapacity) {
    if (slots.empty() || slots.size() > max_slots || local_id == 0 || local_id >= max_slots) return false;
    std::array<bool, LobbyInvariants::kMaxLobbyCapacity> seen{};
    for (const auto &s : slots) {
        if (s.owner == LobbyInvariants::kAiOwner) continue;
        if (s.owner >= max_slots || seen[s.owner]) return false;
        seen[s.owner] = true;
    }
    return seen[0] && seen[local_id];
}

// Deterministic per-tick boundary state machine for both in-process online
// sessions and future 24/7 headless dedicated servers.
struct ServerTickGate {
    uint32_t event_id = 0;
    uint32_t tick = 0;
    bool in_event = false;
    bool bound = false;
    bool go = false;
    bool aborted = false;
    bool results_shown = false;

    void begin_event(uint32_t id) {
        event_id = id;
        tick = 0;
        in_event = true;
        bound = false;
        go = false;
        aborted = false;
        results_shown = false;
    }

    void mark_bound_and_go() {
        if (!in_event || aborted) return;
        bound = true;
        go = true;
        tick = 0;
    }

    void abort() { aborted = true; }
    void show_results() { results_shown = true; }
    void end_event() {
        in_event = false;
        bound = false;
        go = false;
        aborted = false;
        results_shown = false;
        tick = 0;
    }

    // Mirrors Session::step_allowed() — single source of truth for step gating.
    bool step_allowed() const {
        return !in_event || (bound && go && !aborted && !results_shown);
    }

    // Advance one simulation tick at step_end(); returns true if the tick
    // completed and was stamped.
    bool advance_tick() {
        if (!in_event || !bound || !go || aborted || results_shown) return false;
        ++tick;
        return true;
    }

    // 30 Hz snapshot cadence (every even completed tick).
    bool should_publish_snapshot() const {
        return in_event && bound && go && !aborted && !results_shown && tick > 0 && (tick & 1u) == 0u;
    }

    // 30 Hz half-rate effects parity matching WorldStepTick (0x00177718).
    uint32_t half_rate_parity() const { return tick & 1u; }
};

// Fixed-timestep accumulator for headless server tick loops (60 Hz default,
// 16,667 us / 59.94 Hz or 16,666 us nominal) with bounded catch-up so stalls
// cannot spiral into unbounded simulation bursts.
struct HeadlessTickScheduler {
    static constexpr uint64_t kDefaultStepUs = 16667ull; // ~60 Hz
    static constexpr uint32_t kDefaultMaxCatchupSteps = 4u;

    uint64_t step_us = kDefaultStepUs;
    uint32_t max_catchup_steps = kDefaultMaxCatchupSteps;
    uint64_t last_time_us = 0;
    uint64_t accumulator_us = 0;
    bool initialized = false;

    void reset(uint64_t now_us = 0) {
        last_time_us = now_us;
        accumulator_us = 0;
        initialized = now_us != 0;
    }

    // Compute how many deterministic ticks to execute for wall-clock `now_us`.
    // Backwards clock jumps are clamped to 0; excess backlog beyond
    // `max_catchup_steps` is shed cleanly without losing phase alignment.
    uint32_t pump(uint64_t now_us) {
        if (!initialized) {
            last_time_us = now_us;
            initialized = true;
            return 0;
        }
        if (now_us <= last_time_us || step_us == 0) {
            last_time_us = now_us;
            return 0;
        }
        const uint64_t delta = now_us - last_time_us;
        last_time_us = now_us;
        const uint64_t max_budget = step_us * static_cast<uint64_t>(std::max(1u, max_catchup_steps));
        accumulator_us = std::min(accumulator_us + delta, max_budget);
        uint32_t steps = 0;
        while (accumulator_us >= step_us && steps < max_catchup_steps) {
            accumulator_us -= step_us;
            ++steps;
        }
        return steps;
    }
};

} // namespace netplay
