#pragma once
// Wave 3 Phase 2: 26+ modes synchronization (Trailer, Chain, Gauntlet, Detention,
// Wrangling, Derby, Battle, Soccer, CTF, Battle Royale, Infection, Fiesta),
// LOG-001 (BR storm warning/elimination), LOG-003 (GREEN->HUMAN control lock),
// LOG-005 (AI damage/totaled parity), LOG-006 (spawn prop bitmask reset).
// Pure C++17 core (zero graphics/audio/SDL/ImGui dependencies; NFR-5).

#include "netplay_protocol_v3.h"
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace netplay::modes_sync {

static constexpr uint8_t kMaxSlots = static_cast<uint8_t>(netplay::kMaxSlotBits);  // battle_layout::kMaxCars

struct TrailerSlotSync {
    uint8_t slot = 0;
    bool has_trailer = false;
    bool hitch_intact = true;
    bool is_dnf = false;
    uint32_t detach_tick = 0;
    uint32_t frozen_lap = 0;
    float trailer_pos[3] = {};
    float trailer_quat[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    float trailer_vel[3] = {};
    float egg_integrity = 1.0f;
};

struct ChainPairSync {
    uint8_t slot_a = v3::kNoSlot;
    uint8_t slot_b = v3::kNoSlot;
    float rest_length_m = 6.5f;
    float tension = 0.0f;
    bool broken = false;
    bool pair_eliminated = false;
};

struct BattleRoyaleHudState {
    bool active = false;
    bool local_outside_storm = false;
    bool local_eliminated = false;
    float storm_radius_m = 0.0f;
    float distance_to_safe_m = 0.0f;
    uint8_t players_alive = 0;
    std::string warning_banner; // non-empty when outside storm or eliminated (LOG-001)
};

struct SlotControlState {
    bool is_human = false;
    bool totaled = false;
    bool is_dnf = false;
    uint32_t lap = 0;
    float damage = 0.0f;
    uint32_t damage_stage = 0;
    bool green_flag_seen = false;
    // LOG-006: per-round cosmetic roof/prop attachment mask (reset to 0 every spawn)
    uint32_t prop_attachment_mask = 0;
};

class ModeSyncEngine {
public:
    void reset(uint32_t event_id, v3::ModeSyncKind kind, uint32_t event_type_code);

    v3::ModeSyncKind kind() const { return kind_; }
    uint32_t event_id() const { return event_id_; }
    bool is_trailer_mode() const;
    bool is_chain_mode() const { return kind_ == v3::ModeSyncKind::ChainRace; }
    bool is_stunt_mode() const { return kind_ == v3::ModeSyncKind::Stunt; }

    // Configure initial slot metadata and zero-initialize all per-round flags (LOG-003/LOG-006).
    void init_slot(uint8_t slot, bool is_human, bool with_trailer);
    void init_chain_pair(uint8_t slot_a, uint8_t slot_b, float rest_len = 6.5f);

    // Mark green flag handoff (rolling start complete -> lock human control, LOG-003).
    void on_green_flag(uint32_t tick);
    bool should_block_autopilot(uint8_t slot) const;

    // Trailer mode (2, 4, 6): update hitch state and enforce RT-9 / ASSERT-TRAILER-DNF:
    // Once hitch_intact == 0, is_dnf becomes 1 immediately and lap freezes.
    void update_trailer_hitch(uint8_t slot, bool hitch_intact, uint32_t tick, uint32_t current_lap);
    v3::TrailerSyncPacket build_trailer_packet(uint8_t slot, uint32_t tick) const;
    void apply_trailer_packet(const v3::TrailerSyncPacket &pkt);

    // Chain race (37): RT-9 — if either car wrecks, BOTH are immediately eliminated.
    void on_car_wrecked(uint8_t slot, uint32_t tick);
    std::vector<v3::ChainSyncPacket> build_chain_packets(uint32_t tick) const;
    void apply_chain_packet(const v3::ChainSyncPacket &pkt);

    // LOG-005: Authoritative damage/totaled parity for both human & AI-fill slots.
    void sync_slot_damage(uint8_t slot, float damage, uint32_t damage_stage, bool totaled);
    void update_slot_lap(uint8_t slot, uint32_t lap);

    // LOG-001: Battle Royale outside-storm warning & elimination feedback.
    void update_battle_royale_local(uint8_t local_slot, float dist_from_center,
                                    float storm_radius_m, uint8_t alive_count);
    const BattleRoyaleHudState &br_hud() const { return br_hud_; }

    const TrailerSlotSync &trailer(uint8_t slot) const { return trailers_[slot % kMaxSlots]; }
    const SlotControlState &slot_state(uint8_t slot) const { return slots_[slot % kMaxSlots]; }
    const std::vector<ChainPairSync> &chain_pairs() const { return chains_; }

private:
    uint32_t event_id_ = 0;
    uint32_t event_type_code_ = 0;
    v3::ModeSyncKind kind_ = v3::ModeSyncKind::Race;
    bool green_flag_ = false;
    uint32_t green_flag_tick_ = 0;
    std::array<TrailerSlotSync, kMaxSlots> trailers_{};
    std::array<SlotControlState, kMaxSlots> slots_{};
    std::vector<ChainPairSync> chains_;
    BattleRoyaleHudState br_hud_{};
};

// Global singleton used by netplay_session / netplay_trace / UI HUDs.
ModeSyncEngine &engine();

// Helper to map native EoD event type code to ModeSyncKind.
v3::ModeSyncKind mode_kind_from_event_type(uint32_t event_type_code);

} // namespace netplay::modes_sync
