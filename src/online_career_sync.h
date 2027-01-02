#pragma once
// Online Co-op Career Home Base sync, composable GhostPolicy / GhostReason, NetControlMode,
// gate1 solidification (>= 8.0 m + 10 s failsafe), "Warp to Friend", and room/session lifecycle
// (AC-31..AC-38, Grill #7).

#include "netplay_protocol_v3.h"
#include "online_career_state.h"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace online_career {

constexpr size_t kMaxOnlineSlots = 128;
constexpr float kSolidifyClearanceM = 8.0f;
constexpr uint64_t kSolidifyFailsafeMs = 10000;
constexpr float kWarpFriendMinDistM = 10.0f;
constexpr uint64_t kGuestDisconnectTimeoutMs = 5000;
constexpr uint64_t kHostSuccessionTimeoutMs = 10000;
constexpr uint32_t kOnlineCareerProtocolVersion = 140;  // v1.4.0

// Composable GhostReason bitmask (Grill #7).
enum class GhostReason : uint32_t {
    None               = 0u,
    SpawnGarage        = 1u << 0,
    ReclaimShimmer     = 1u << 1,
    StationaryRule     = 1u << 2,
    PhotoMode          = 1u << 3,
    Spectator          = 1u << 4,
    PublicHubGhostMode = 1u << 5,
};

struct GhostPolicy {
    uint32_t mask = 0u;
    bool photo_mode_opt_out = false;  // PhotoMode defaults to ghosted unless opted out.

    void add(GhostReason r) noexcept {
        if (r == GhostReason::PhotoMode && photo_mode_opt_out) return;
        mask |= static_cast<uint32_t>(r);
    }
    void clear(GhostReason r) noexcept {
        mask &= ~static_cast<uint32_t>(r);
    }
    bool has(GhostReason r) const noexcept {
        return (mask & static_cast<uint32_t>(r)) != 0u;
    }
    bool is_ghosted() const noexcept {
        return mask != 0u;
    }
    bool should_collide_with(const GhostPolicy &other) const noexcept {
        return !is_ghosted() && !other.is_ghosted();
    }
};

// Dedicated native control mode (mirrored to car + 0x1E0 only for decomp compatibility).
enum class NetControlMode : uint8_t {
    Human     = 0,
    AiHandoff = 1,
    Spectator = 2,
};

inline uint32_t mirror_control_mode_to_car_type(NetControlMode mode) noexcept {
    switch (mode) {
        case NetControlMode::Human:     return 0x50u;  // 'P'
        case NetControlMode::AiHandoff: return 0x41u;  // 'A'
        case NetControlMode::Spectator: return 0x53u;  // 'S'
    }
    return 0x41u;
}

// Fixed-size, 0-allocation global ghost/control registry indexed by participant slot (0..127).
// Inline accessors avoid linker coupling in standalone decomp/physics tests.
struct SlotRuntimeRegistry {
    std::array<GhostPolicy, kMaxOnlineSlots> ghost{};
    std::array<NetControlMode, kMaxOnlineSlots> control{};

    void reset() noexcept {
        for (auto &g : ghost) g = GhostPolicy{};
        for (auto &c : control) c = NetControlMode::Human;
    }
};

inline SlotRuntimeRegistry &slot_registry() noexcept {
    static SlotRuntimeRegistry reg{};
    return reg;
}

inline bool is_slot_ghosted(uint32_t slot) noexcept {
    if (!is_active() || slot >= kMaxOnlineSlots) return false;
    return slot_registry().ghost[slot].is_ghosted();
}

inline bool should_slots_collide(uint32_t slot_a, uint32_t slot_b) noexcept {
    if (!is_active()) return true;
    if (slot_a >= kMaxOnlineSlots || slot_b >= kMaxOnlineSlots) return true;
    return slot_registry().ghost[slot_a].should_collide_with(slot_registry().ghost[slot_b]);
}

// ---------------------------------------------------------------------------- Garage Spawn -> gate1 Solidify (AC-37)

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

float distance_xz(const Vec3 &a, const Vec3 &b) noexcept;

struct SpawnSolidifyState {
    bool crossed_gate1 = false;
    bool ready_to_solidify = false;
    bool solidified = false;
    bool failsafe_triggered = false;
    uint64_t ready_since_ms = 0;

    void begin_garage_spawn(GhostPolicy &policy) noexcept;
    void on_cross_gate1(uint64_t now_ms) noexcept;

    // Evaluates clearance (>= 8.0 m) or 10 s soft-separation failsafe.
    // Returns true on the tick when SpawnGarage is cleared.
    bool tick(uint64_t now_ms, const Vec3 &self_pos, const std::vector<Vec3> &peer_positions,
              GhostPolicy &policy, Vec3 &out_soft_separation) noexcept;
};

// 1-click "Warp to Friend": computes a deterministic safe spawn node >= 10.0 m from the friend
// and all other active peers.
bool compute_warp_to_friend_pos(const Vec3 &friend_pos, float friend_yaw_rad,
                                const std::vector<Vec3> &all_peer_positions,
                                Vec3 &out_safe_pos) noexcept;

// ---------------------------------------------------------------------------- Home Base Sync Engine (AC-38)

struct PeerKinematics {
    uint8_t slot = 0;
    uint16_t world_epoch = 0;
    uint32_t last_tick = 0;
    uint64_t last_recv_ms = 0;
    Vec3 auth_pos{};
    Vec3 auth_vel{};
    float auth_yaw = 0.0f;
    Vec3 render_pos{};
    Vec3 render_vel{};
    float render_yaw = 0.0f;
    GhostPolicy ghost{};
    NetControlMode control = NetControlMode::Human;
    bool active = false;
};

class HomeBaseSyncEngine {
public:
    explicit HomeBaseSyncEngine(uint16_t world_epoch = 1) noexcept : world_epoch_(world_epoch) {}

    void set_world_epoch(uint16_t epoch) noexcept;
    uint16_t world_epoch() const noexcept { return world_epoch_; }

    // Builds an outgoing Home Base sync packet stamped with current world_epoch.
    netplay::v3::OnlineHomeBaseSyncPacket make_packet(uint8_t slot, CampaignPhase phase,
                                                      const GhostPolicy &ghost, NetControlMode control,
                                                      uint32_t tick, const Vec3 &pos, const Vec3 &vel,
                                                      float yaw, float speed) const noexcept;

    // Ingests an incoming packet. Drops mismatched world_epoch (0 stale teleports).
    bool on_packet(const netplay::v3::OnlineHomeBaseSyncPacket &pkt, uint64_t now_ms,
                   uint32_t estimated_one_way_ms = 0) noexcept;

    // Advances 60 FPS dead-reckoning + smooth correction for all active peers.
    void step_render(float dt_sec) noexcept;

    const PeerKinematics *peer(uint8_t slot) const noexcept;
    uint64_t dropped_stale_epoch_count() const noexcept { return dropped_stale_epoch_; }
    uint64_t accepted_packet_count() const noexcept { return accepted_packets_; }

private:
    uint16_t world_epoch_ = 1;
    std::array<PeerKinematics, kMaxOnlineSlots> peers_{};
    uint64_t dropped_stale_epoch_ = 0;
    uint64_t accepted_packets_ = 0;
};

// ---------------------------------------------------------------------------- Room & Session Lifecycle (AC-31..AC-36)

enum class JoinRejectReason : uint8_t {
    None            = 0,
    RoomFull        = 1,
    InvalidRoom     = 2,
    VersionMismatch = 3,
};

struct JoinOutcome {
    bool accepted = false;
    JoinRejectReason reject_reason = JoinRejectReason::None;
    std::string plain_message;
    bool returned_to_hub = false;
    uint8_t assigned_slot = 0xFF;
    bool spawned_ghosted = false;
    bool entered_spectator = false;
    bool injected_car_mid_heat = false;
    std::vector<netplay::v3::VehicleAppearancePacket> replayed_appearances;
};

struct CoopPeer {
    uint8_t slot = 0;
    uint64_t join_order = 0;
    std::string player_id;
    std::string gamertag;
    int32_t unlock_rank = 99;
    bool is_host = false;
    bool connected = false;
    uint64_t last_heartbeat_ms = 0;
    GhostPolicy ghost{};
    NetControlMode control = NetControlMode::Human;
    bool car_spawned = false;
    bool has_appearance = false;
    netplay::v3::VehicleAppearancePacket appearance{};
};

struct LifecycleEvent {
    enum class Kind : uint8_t {
        PeerDespawnedHomeBase,
        PeerHandedOffToAi,
        HostMigratedSuccession,
    };
    Kind kind = Kind::PeerDespawnedHomeBase;
    uint8_t slot = 0;
    std::string player_id;
    uint64_t elapsed_ms = 0;
};

class CoopRoomSession {
public:
    bool create_room(const std::string &campaign_id, const std::string &host_player_id,
                     const std::string &host_gamertag, int32_t host_unlock_rank,
                     uint32_t protocol_version, uint8_t max_players, uint64_t now_ms);

    JoinOutcome join_room(const std::string &campaign_id, const std::string &player_id,
                          const std::string &gamertag, int32_t unlock_rank,
                          uint32_t protocol_version, uint64_t now_ms);

    bool commit_appearance(uint8_t slot, const netplay::v3::VehicleAppearancePacket &pkt);
    void record_heartbeat(uint8_t slot, uint64_t now_ms);
    void set_phase(CampaignPhase phase, int32_t active_eve_id = -1);

    // Checks disconnect timeouts (<= 5 s) and host Succession migration (<= 10 s).
    std::vector<LifecycleEvent> tick(uint64_t now_ms);

    const CoopCampaignState &campaign() const noexcept { return campaign_; }
    const CoopPeer *find_peer(uint8_t slot) const noexcept;
    const CoopPeer *find_peer_by_id(const std::string &player_id) const noexcept;
    size_t connected_count() const noexcept;
    uint8_t max_players() const noexcept { return max_players_; }

private:
    CoopCampaignState campaign_{};
    uint32_t protocol_version_ = kOnlineCareerProtocolVersion;
    uint8_t max_players_ = 8;
    uint64_t next_join_order_ = 1;
    std::vector<CoopPeer> peers_;
    bool active_ = false;

    uint8_t allocate_slot() const noexcept;
};

}  // namespace online_career
