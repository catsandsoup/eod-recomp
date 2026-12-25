#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "netplay_slot_mask.h"

namespace netplay {

enum class EventCompletionMode { Native, Race, Derby, Battle, LastMan };
enum class EventFinishState : uint8_t { Active, Finished, Totalled, Disconnected, TimedOut, Survivor, Withdrawn, Completed, BattleScore, Eliminated };

// Native session event types at SessionDescription + 0x9A4 (SLUS_209.10).
inline EventCompletionMode event_completion_mode(uint32_t event_type) {
    switch (event_type) {
    case 0x00042108: // Forward-Backward Race
    case 0x02002109: // Backward Race
    case 0x0001210A: // Suicide Race
    case 0x0010210B: // Shortcut Race
    case 0x0002210C: // Flagpole Race
    case 0x0020210D: // Reverse Race
    case 0x00402112: // Stop-and-Go Race
    case 0x00042119: // Whip Around Race
    case 0x00002110: // No-Rules Race
    case 0x0000210E: // Jump Race
    case 0x01002105: // Figure-8
    case 0x0100210F: // Figure-8 Jump Race
    case 0x0000011F: // School Bus Race
    case 0x00008125: // Chain Race
    case 0x00002B02: // Trailer Race: the finish ends it, the referee's points decide it
    case 0x00003904: // Egg Trailer Race
    case 0x01002906: // Figure-8 Trailer Race
        return EventCompletionMode::Race;
    case 0x00082118: // Last Man Race
        return EventCompletionMode::LastMan;
    case 0x1880221E: // Demolition Derby
        return EventCompletionMode::Derby;
    case 0x18000224: // Battle
        return EventCompletionMode::Battle;
    default:
        return EventCompletionMode::Native;
    }
}

// All wire timestamps are milliseconds modulo 2^32. Signed differences
// stay valid across wrap for the bounded intervals used by a single event.
class EventHostClock {
public:
    void anchor(uint32_t host, uint32_t local) {
        if (!sampled_) offset_ = host - local;
    }
    void observe(uint32_t sent, uint32_t received, uint32_t host) {
        const uint32_t rtt = received - sent;
        if (rtt > 2000) return;
        const uint32_t offset = host - (sent + rtt / 2);
        if (!sampled_ || rtt <= best_rtt_) { take(rtt, offset, received); return; }
        // The route may have become longer: every 30 seconds the best reading since then counts, never one bad one.
        if (rtt <= next_rtt_) { next_rtt_ = rtt; next_offset_ = offset; }
        if (received - sampled_at_ >= 30000) take(next_rtt_, next_offset_, received);
    }
    uint32_t host_ms(uint32_t local) const { return local + offset_; }
    uint32_t round_trip_ms() const { return best_rtt_; }

private:
    void take(uint32_t rtt, uint32_t offset, uint32_t now) {
        sampled_ = true; sampled_at_ = now; best_rtt_ = rtt; offset_ = offset; next_rtt_ = UINT32_MAX;
    }
    bool sampled_ = false;
    uint32_t sampled_at_ = 0, best_rtt_ = 0, offset_ = 0;
    uint32_t next_rtt_ = UINT32_MAX, next_offset_ = 0;
};

// The length of a route: the best ping of the last 10 to 20 seconds. A laptop's radio leaves the network twice a
// second (AirDrop); pings that meet those pauses drift in and out of step with them and say nothing about the route.
class RoutePing {
public:
    void observe(uint32_t ping_ms, uint32_t now_ms) {
        if (!known_ || now_ms - since_ >= 10000) { before_ = known_ ? best_ : ping_ms; best_ = ping_ms; since_ = now_ms; known_ = true; }
        else if (ping_ms < best_) best_ = ping_ms;
    }
    bool known() const { return known_; }
    uint32_t ms() const { return std::min(best_, before_); }

private:
    bool known_ = false;
    uint32_t best_ = 0, before_ = 0, since_ = 0;
};

struct EventResultSlot {
    EventFinishState state = EventFinishState::Active;
    uint8_t rank = 0;
    uint64_t observed_at_ms = 0;
};

struct EventResultRow {
    uint8_t slot;
    EventFinishState state;
    uint8_t rank;
    std::string name;
    int32_t score = 0;                   // battle points; in other arena events the place, shared by a whole team
    uint8_t laps = 0;                    // laps completed
    uint32_t time_ms = 0, best_ms = 0;   // race time and best lap, 0 = none
};

// One car in the host's running order: the only ranking anybody shows in an online race.
struct Standing {
    uint8_t slot = 0;
    EventFinishState state = EventFinishState::Active;
    uint8_t laps = 0;
    uint32_t time_ms = 0, best_ms = 0;
};
// Cars over the line go first, by race time; the rest keep the order they came in (their place on the track).
inline void rank_standings(std::vector<Standing> &cars) {
    std::stable_sort(cars.begin(), cars.end(), [](const Standing &a, const Standing &b) {
        const bool fa = a.state == EventFinishState::Finished, fb = b.state == EventFinishState::Finished;
        return fa != fb ? fa : fa && a.time_ms < b.time_ms;
    });
}

class EventCompletion {
public:
    static constexpr std::size_t kSlots = kMaxSlotBits;  // battle_layout::kMaxCars
    static constexpr uint64_t kCountdownUs = 30000000;
    // Finish reports repeat every 100 ms. Allow lost retries and a high
    // one-way delay while still presenting the outcome within two seconds.
    static constexpr uint64_t kReportSettleUs = 750000;
    static constexpr uint64_t kDerbySettleUs = 250000;

    void reset(EventCompletionMode mode, const SlotMask &participants) {
        *this = {};
        mode_ = mode;
        participants_ = participants;
    }

    bool participates(std::size_t slot) const {
        return slot_in(participants_, slot);
    }

    void record(std::size_t slot, EventFinishState state, uint64_t now, uint64_t observed_at = 0) {
        if (complete_ || !participates(slot) || slots_[slot].state != EventFinishState::Active) return;
        // Battle deaths are respawnable. Its native host arbiter owns victory.
        if (mode_ == EventCompletionMode::Battle && state != EventFinishState::Disconnected &&
            state != EventFinishState::Withdrawn) return;
        const uint64_t at = observed_at ? std::min(observed_at, now) : now;
        if (deadline_ && (at >= deadline_ || now >= deadline_ + kReportSettleUs)) return;
        if (state == EventFinishState::Eliminated && mode_ != EventCompletionMode::LastMan) return;
        const bool native_end = mode_ == EventCompletionMode::Native && state == EventFinishState::Completed;
        if (!native_end && state != EventFinishState::Finished && state != EventFinishState::Totalled && state != EventFinishState::Eliminated &&
            state != EventFinishState::Disconnected && state != EventFinishState::Withdrawn) return;
        if (state == EventFinishState::Finished) {
            if (mode_ != EventCompletionMode::Race) return;
            // Retries and different network paths can reverse report order.
            const uint64_t deadline = (at / 1000) * 1000 + kCountdownUs;
            if (!deadline_ || deadline < deadline_) deadline_ = deadline;
        }
        slots_[slot].state = state;
        slots_[slot].observed_at_ms = at / 1000;
    }

    bool update(uint64_t now, bool mode_timed_out = false, bool host_objective_ended = false) {
        if (complete_ || participants_ == 0) return false;
        std::size_t active = 0, last_slot = 0;
        for (std::size_t slot = 0; slot < kSlots; ++slot) {
            if (participates(slot) && slots_[slot].state == EventFinishState::Active) {
                ++active;
                last_slot = slot;
            }
        }
        if (mode_ == EventCompletionMode::Battle) {
            if (!host_objective_ended) return false;
        } else if (mode_ == EventCompletionMode::Native) {
            if (active && !mode_timed_out && !host_objective_ended) return false;
        } else if (mode_ == EventCompletionMode::LastMan) {
            if (active > 1 && !host_objective_ended) return false;
            if (active == 1) slots_[last_slot] = {EventFinishState::Survivor, 1};
        } else if (mode_ == EventCompletionMode::Derby) {
            // Its referee also ends it: drivers whose clock ran out are not wrecked.
            if (active > 1 && !mode_timed_out && !host_objective_ended) return false;
            // The other owner's wreck report can arrive a few frames later.
            // A short settle window lets a final mutual wreck end without a winner.
            if (active == 1 && !mode_timed_out && !host_objective_ended) {
                if (!derby_settle_until_) derby_settle_until_ = now + kDerbySettleUs;
                if (now < derby_settle_until_) return false;
            }
            if (active == 1) slots_[last_slot] = {EventFinishState::Survivor, 1};
        } else if (active != 0 && !mode_timed_out && (!deadline_ || now < deadline_ + kReportSettleUs)) {
            return false;
        }
        if (active != 0) {
            for (std::size_t slot = 0; slot < kSlots; ++slot) {
                if (participates(slot) && slots_[slot].state == EventFinishState::Active)
                    slots_[slot].state = mode_ == EventCompletionMode::Battle ? EventFinishState::BattleScore :
                        mode_ == EventCompletionMode::Native ?
                        EventFinishState::Completed : EventFinishState::TimedOut;
            }
        }
        // Only native line crossings receive a race rank. A retransmission
        // arriving later cannot move an earlier crossing down the standings.
        if (mode_ == EventCompletionMode::Race && deadline_) {
            for (auto &slot : slots_)
                if (slot.observed_at_ms >= deadline_ / 1000)
                    slot.state = EventFinishState::TimedOut;
        }
        for (std::size_t i = 0; i < kSlots; ++i) {
            if (slots_[i].state != EventFinishState::Finished) continue;
            uint8_t rank = 1;
            for (std::size_t j = 0; j < kSlots; ++j) {
                if (slots_[j].state != EventFinishState::Finished) continue;
                if (slots_[j].observed_at_ms < slots_[i].observed_at_ms ||
                    (slots_[j].observed_at_ms == slots_[i].observed_at_ms && j < i)) ++rank;
            }
            slots_[i].rank = rank;
        }
        complete_ = true;
        return true;
    }

    uint64_t deadline() const { return deadline_; }
    EventFinishState state(std::size_t slot) const { return slots_[slot].state; }
    uint8_t rank(std::size_t slot) const { return slots_[slot].rank; }
    uint64_t observed_ms(std::size_t slot) const { return slots_[slot].observed_at_ms; }

private:
    EventCompletionMode mode_ = EventCompletionMode::Native;
    SlotMask participants_;
    uint64_t deadline_ = 0;
    uint64_t derby_settle_until_ = 0;
    bool complete_ = false;
    std::array<EventResultSlot, kSlots> slots_{};
};

}  // namespace netplay
