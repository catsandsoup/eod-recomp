#pragma once
// Netplay Wave 3 Frozen Protocol Dictionary (Phase 1.5 Lock).
// Owned solely by integrator; read-only for all Phase 2 workers.
//
// Design rules:
//   - Packet IDs occupy 0x40..0x5B, strictly non-overlapping with netplay_wire.h (1..38).
//   - Fixed-layout numeric structs enforce ABI stability via static_assert(sizeof/offsetof).
//   - All wire serialization is explicit big-endian via netplay::Writer / netplay::Reader
//     with strict bounds, finiteness, and trailing-byte checks (RT-21 crash-proof fallback).
//   - Zero graphics, audio, SDL, ImGui, or OS socket dependencies (NFR-5 headless core).

#include "netplay_wire.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <type_traits>
#include <vector>

namespace netplay::v3 {

constexpr uint32_t kProtocolV3Revision = 1;
constexpr uint8_t kV3KindMin = 0x40;
constexpr uint8_t kV3KindMax = 0x5F;

constexpr uint32_t kMaxModChunkBytes = 1024;
constexpr uint32_t kMaxManifestItems = 32;
constexpr uint32_t kMaxBoneDentDeltas = 64;
constexpr uint32_t kMaxRoomCodeLen = 5;
constexpr uint32_t kMaxPresetNameLen = 48;
constexpr uint32_t kMaxModIdLen = 64;
constexpr uint32_t kMaxModVersionLen = 24;
constexpr uint32_t kMaxReasonLen = 160;
constexpr uint8_t kNoSlot = 0xFF;

// Non-overlapping Wave 3 packet IDs (netplay_wire.h occupies 1..38 / 0x01..0x26).
enum KindV3 : uint8_t {
    // Mod & Preset Streaming (0x40..0x47)
    K_MOD_MANIFEST       = 0x40,
    K_MOD_OFFER          = 0x41,
    K_MOD_REQUEST        = 0x42,
    K_MOD_CHUNK          = 0x43,
    K_MOD_STATUS         = 0x44,
    K_PRESET_SYNC        = 0x45,
    K_PRESET_ACK         = 0x46,
    K_CONTENT_FALLBACK   = 0x47,

    // Bilateral Vehicle Impacts, Damage, Credits & Chicken/Swap Sync (0x48..0x4C)
    K_IMPACT_BILATERAL   = 0x48,
    K_DAMAGE_SYNC        = 0x49,
    K_KILL_CREDIT        = 0x4A,
    K_CHICKEN_RECONCILE  = 0x4B,
    K_CAR_SWAP_SYNC      = 0x4C,

    // Trailer, Chain, Asymmetric Roles, Mode Objectives & Fiesta/Traits (0x4D..0x53)
    K_TRAILER_STATE      = 0x4D,
    K_CHAIN_STATE        = 0x4E,
    K_ROLE_ASSIGN        = 0x4F,
    K_MODE_OBJECTIVE     = 0x50,
    K_RACE_PROGRESS      = 0x51,
    K_FIESTA_MODIFIER    = 0x52,
    K_LIVE_TRAITS        = 0x53,

    // Lobby v3, 2P Split-Screen Online, Lockstep Event Phases & Scoreboard (0x54..0x5B)
    K_LOBBY_V3           = 0x54,
    K_SPLIT_JOIN_P2      = 0x55,
    K_SPLIT_JOIN_P2_ACK  = 0x56,
    K_EVENT_PHASE        = 0x57,
    K_EVENT_PHASE_ACK    = 0x58,
    K_SCOREBOARD_V3      = 0x59,
    K_SPECTATE_SYNC      = 0x5A,
    K_SESSION_ABORT      = 0x5B,

    // Online Co-op Career Home Base, Appearance & Eve Barrier (0x5C..0x5F)
    K_ONLINE_HOMEBASE_SYNC = 0x5C,
    K_VEHICLE_APPEARANCE   = 0x5D,
    K_EVE_PROPOSAL         = 0x5E,
    K_EVE_BARRIER          = 0x5F,
};

constexpr std::array<uint8_t, 32> kAllKindV3 = {
    K_MOD_MANIFEST, K_MOD_OFFER, K_MOD_REQUEST, K_MOD_CHUNK, K_MOD_STATUS,
    K_PRESET_SYNC, K_PRESET_ACK, K_CONTENT_FALLBACK,
    K_IMPACT_BILATERAL, K_DAMAGE_SYNC, K_KILL_CREDIT, K_CHICKEN_RECONCILE, K_CAR_SWAP_SYNC,
    K_TRAILER_STATE, K_CHAIN_STATE, K_ROLE_ASSIGN, K_MODE_OBJECTIVE, K_RACE_PROGRESS,
    K_FIESTA_MODIFIER, K_LIVE_TRAITS,
    K_LOBBY_V3, K_SPLIT_JOIN_P2, K_SPLIT_JOIN_P2_ACK, K_EVENT_PHASE, K_EVENT_PHASE_ACK,
    K_SCOREBOARD_V3, K_SPECTATE_SYNC, K_SESSION_ABORT,
    K_ONLINE_HOMEBASE_SYNC, K_VEHICLE_APPEARANCE, K_EVE_PROPOSAL, K_EVE_BARRIER,
};

constexpr bool validate_v3_kinds() {
    if (kV3KindMin <= netplay::K_MUTATOR_TRIGGER) return false;
    bool seen[256] = {};
    for (uint8_t id : kAllKindV3) {
        if (id < kV3KindMin || id > kV3KindMax) return false;
        if (seen[id]) return false;
        seen[id] = true;
    }
    return kAllKindV3.size() == (kV3KindMax - kV3KindMin + 1);
}
static_assert(validate_v3_kinds(), "Wave 3 packet IDs must be unique, contiguous, and >= 0x40");

// ---------------------------------------------------------------------------- Domain Enums

enum class ModBundleKind : uint8_t {
    Map = 1,
    Car = 2,
    Gametype = 3,
    Preset = 4,
    AssetPack = 5,
};

enum class ModTransferState : uint8_t {
    Idle = 0,
    Downloading = 1,
    Complete = 2,
    Skipped = 3,
    Kicked = 4,
    Error = 5,
};

enum class ImpactCause : uint8_t {
    Collision = 1,
    Chicken = 2,
    RingOut = 3,
    TrailerDNF = 4,
    ChainLink = 5,
    Afk = 6,
    Environment = 7,
};

enum class ChickenReconcileAction : uint8_t {
    Launch = 1,
    Detonate = 2,
    Shockwave = 3,
    Cancel = 4,
};

enum class SelectionPolicy : uint8_t {
    VanillaDefault = 0,
    HostPick = 1,
    Random = 2,
    Rotate = 3,
};

enum class ModeSyncKind : uint8_t {
    Race = 1,
    ChainRace = 2,
    Trailer = 3,
    Gauntlet = 4,
    Detention = 5,
    Derby = 6,
    Battle = 7,
    Soccer = 8,
    CaptureFlag = 9,
    Wrangling = 10,
    RedRover = 11,
    KingOfRing = 12,
    SurvivalRing = 13,
    PointToPoint = 14,
    Stunt = 15,
    BattleRoyale = 16,
    Infection = 17,
    Fiesta = 18,
};

enum class FiestaModifierId : uint8_t {
    None = 0,
    LowGravity = 1,
    MoonBounce = 2,
    TurboOverload = 3,
    MegaChickens = 4,
    SlipperyIce = 5,
    GiantKnockback = 6,
    CarSwap = 7,
};

enum class EventPhaseV3 : uint8_t {
    Lobby = 0,
    Countdown = 1,
    Loading = 2,
    GridLock = 3,
    Active = 4,
    FinishCountdown = 5,
    Scoreboard = 6,
    BetweenEve = 7,
    AbortToLobby = 8,
};

enum class SpectateReason : uint8_t {
    None = 0,
    Wrecked = 1,
    LateJoin = 2,
    TrailerDNF = 3,
    ChainEliminated = 4,
};

// ---------------------------------------------------------------------------- Fixed-Layout Frozen Structs

struct LiveTraitsWire {
    float gravity_scale        = 1.0f; // [0.10, 4.00]
    float mass_scale           = 1.0f; // [0.25, 5.00]
    float grip_scale           = 1.0f; // [0.20, 3.00]
    float torque_scale         = 1.0f; // [0.25, 3.00]
    float top_speed_scale      = 1.0f; // [0.40, 3.00]
    float damage_taken_scale   = 1.0f; // [0.00, 5.00]
    float chicken_force_scale  = 1.0f; // [0.25, 8.00]
    float chicken_radius_scale = 1.0f; // [0.25, 4.00]
    float chicken_reload_sec   = 3.0f; // [0.25, 10.00]
    float ring_shrink_scale    = 1.0f; // [0.25, 4.00]
    float infection_speed_boost = 1.12f; // [1.00, 2.00]

    bool valid() const {
        auto ok = [](float v, float lo, float hi) { return std::isfinite(v) && v >= lo && v <= hi; };
        return ok(gravity_scale, 0.10f, 4.00f) &&
               ok(mass_scale, 0.25f, 5.00f) &&
               ok(grip_scale, 0.20f, 3.00f) &&
               ok(torque_scale, 0.25f, 3.00f) &&
               ok(top_speed_scale, 0.40f, 3.00f) &&
               ok(damage_taken_scale, 0.00f, 5.00f) &&
               ok(chicken_force_scale, 0.25f, 8.00f) &&
               ok(chicken_radius_scale, 0.25f, 4.00f) &&
               ok(chicken_reload_sec, 0.25f, 10.00f) &&
               ok(ring_shrink_scale, 0.25f, 4.00f) &&
               ok(infection_speed_boost, 1.00f, 2.00f);
    }
};
static_assert(std::is_trivially_copyable_v<LiveTraitsWire>);
static_assert(sizeof(LiveTraitsWire) == 44);
static_assert(offsetof(LiveTraitsWire, gravity_scale) == 0);
static_assert(offsetof(LiveTraitsWire, infection_speed_boost) == 40);

struct ModChunkHeader {
    uint32_t offer_id    = 0;
    uint32_t chunk_index = 0;
    uint16_t data_len    = 0;
    uint16_t flags       = 0;
    uint32_t crc32       = 0;
};
static_assert(std::is_trivially_copyable_v<ModChunkHeader>);
static_assert(sizeof(ModChunkHeader) == 16);
static_assert(offsetof(ModChunkHeader, offer_id) == 0);
static_assert(offsetof(ModChunkHeader, chunk_index) == 4);
static_assert(offsetof(ModChunkHeader, data_len) == 8);
static_assert(offsetof(ModChunkHeader, flags) == 10);
static_assert(offsetof(ModChunkHeader, crc32) == 12);

struct BilateralImpactPacket {
    uint32_t event_id      = 0;
    uint32_t tick          = 0;
    uint8_t attacker_slot  = 0;
    uint8_t victim_slot    = 0;
    uint8_t hit_zone       = 0;
    uint8_t smoke_stage    = 0;
    uint8_t totaled_state  = 0;
    uint8_t wheel_mask     = 0;
    uint16_t panel_mask    = 0;
    float impulse[3]       = {};
    float attacker_vel[3]  = {};
    float victim_vel[3]    = {};
    float contact_point[3] = {};
    float damage_delta     = 0.0f;
    uint32_t credit_flags  = 0;
};
static_assert(std::is_trivially_copyable_v<BilateralImpactPacket>);
static_assert(sizeof(BilateralImpactPacket) == 72);
static_assert(offsetof(BilateralImpactPacket, event_id) == 0);
static_assert(offsetof(BilateralImpactPacket, attacker_slot) == 8);
static_assert(offsetof(BilateralImpactPacket, panel_mask) == 14);
static_assert(offsetof(BilateralImpactPacket, impulse) == 16);
static_assert(offsetof(BilateralImpactPacket, contact_point) == 52);
static_assert(offsetof(BilateralImpactPacket, credit_flags) == 68);

struct ChickenReconcilePacket {
    uint32_t shot_id     = 0;
    uint32_t tick        = 0;
    uint8_t shooter_slot = 0;
    uint8_t target_slot  = kNoSlot;
    uint8_t action       = static_cast<uint8_t>(ChickenReconcileAction::Launch);
    uint8_t flags        = 0;
    float pos[3]         = {};
    float vel[3]         = {};
    float impulse[3]     = {};
    float blast_radius   = 0.0f;
    float damage_delta   = 0.0f;
};
static_assert(std::is_trivially_copyable_v<ChickenReconcilePacket>);
static_assert(sizeof(ChickenReconcilePacket) == 56);
static_assert(offsetof(ChickenReconcilePacket, shot_id) == 0);
static_assert(offsetof(ChickenReconcilePacket, shooter_slot) == 8);
static_assert(offsetof(ChickenReconcilePacket, pos) == 12);
static_assert(offsetof(ChickenReconcilePacket, impulse) == 36);
static_assert(offsetof(ChickenReconcilePacket, damage_delta) == 52);

struct TrailerSyncPacket {
    uint32_t event_id     = 0;
    uint32_t tick         = 0;
    uint8_t tow_slot      = 0;
    uint8_t hitch_intact  = 1;
    uint8_t dnf_triggered = 0;
    uint8_t reserved      = 0;
    float egg_integrity   = 1.0f;
    float pos[3]          = {};
    float quat_xyzw[4]    = {0.0f, 0.0f, 0.0f, 1.0f};
    float lin_vel[3]      = {};
    float ang_vel[3]      = {};
};
static_assert(std::is_trivially_copyable_v<TrailerSyncPacket>);
static_assert(sizeof(TrailerSyncPacket) == 68);
static_assert(offsetof(TrailerSyncPacket, tow_slot) == 8);
static_assert(offsetof(TrailerSyncPacket, egg_integrity) == 12);
static_assert(offsetof(TrailerSyncPacket, pos) == 16);
static_assert(offsetof(TrailerSyncPacket, quat_xyzw) == 28);
static_assert(offsetof(TrailerSyncPacket, ang_vel) == 56);

struct ChainSyncPacket {
    uint32_t event_id   = 0;
    uint32_t tick       = 0;
    uint8_t pair_index  = 0;
    uint8_t slot_a      = 0;
    uint8_t slot_b      = 0;
    uint8_t state_flags = 0; // bit0=broken, bit1=both_eliminated
    float rest_length   = 6.5f;
    float tension       = 0.0f;
    uint32_t reserved   = 0;
};
static_assert(std::is_trivially_copyable_v<ChainSyncPacket>);
static_assert(sizeof(ChainSyncPacket) == 24);
static_assert(offsetof(ChainSyncPacket, pair_index) == 8);
static_assert(offsetof(ChainSyncPacket, rest_length) == 12);
static_assert(offsetof(ChainSyncPacket, tension) == 16);

struct ModeObjectivePacket {
    uint32_t event_id        = 0;
    uint32_t tick            = 0;
    uint8_t mode_kind        = static_cast<uint8_t>(ModeSyncKind::Race);
    uint8_t wave_or_round    = 0;
    uint8_t carrier_slot     = kNoSlot;
    uint8_t flags            = 0; // bit0=ring_active
    netplay::SlotMask alive_mask;      // one bit per grid slot (kMaxCars), wire: put_slot_mask
    netplay::SlotMask infected_mask;
    netplay::SlotMask eliminated_mask;
    uint16_t team_score_a    = 0;
    uint16_t team_score_b    = 0;
    uint16_t immunity_ms     = 0;
    uint32_t timer_ms        = 0;
    float ring_radius        = 0.0f;
    float ring_center[3]     = {};
    float ball_pos[3]        = {};
    float ball_vel[3]        = {};
};
static_assert(std::is_trivially_copyable_v<ModeObjectivePacket>);
static_assert(offsetof(ModeObjectivePacket, mode_kind) == 8);

struct LobbySlotWire {
    uint8_t slot_index      = 0;
    uint8_t peer_id         = 0;
    uint8_t local_pad_index = 0; // 0 = P1, 1 = P2 local split-screen
    uint8_t flags           = 0; // bit0=ready, bit1=is_ai, bit2=downloading, bit3=has_error
    uint32_t car_id         = 0;
    uint8_t download_pct    = 100;
    uint8_t role_id         = 0;
    uint16_t ping_ms        = 0;
    char name[20]           = {};
};
static_assert(std::is_trivially_copyable_v<LobbySlotWire>);
static_assert(sizeof(LobbySlotWire) == 32);
static_assert(offsetof(LobbySlotWire, car_id) == 4);
static_assert(offsetof(LobbySlotWire, download_pct) == 8);
static_assert(offsetof(LobbySlotWire, name) == 12);

struct SplitJoinP2Packet {
    uint8_t peer_id       = 0;
    uint8_t join          = 1; // 1 = join as P2, 0 = leave P2
    uint8_t assigned_slot = kNoSlot;
    uint8_t status        = 0; // 0 = ok, nonzero = rejected
    uint32_t p2_car_id    = 0;
    char p2_name[20]      = {};
};
static_assert(std::is_trivially_copyable_v<SplitJoinP2Packet>);
static_assert(sizeof(SplitJoinP2Packet) == 28);
static_assert(offsetof(SplitJoinP2Packet, p2_car_id) == 4);
static_assert(offsetof(SplitJoinP2Packet, p2_name) == 8);

struct EventPhasePacket {
    uint32_t event_id          = 0;
    uint32_t event_type        = 0;
    uint32_t seed              = 0;
    uint8_t phase              = static_cast<uint8_t>(EventPhaseV3::Lobby);
    uint8_t eve_index          = 0;
    uint8_t eve_total          = 1;
    uint8_t flags              = 0; // bit0=auto_repair_applied, bit1=sp_slowmo_stripped
    uint16_t auto_continue_sec = 15;
    uint16_t countdown_ms      = 0;
    char track_id[12]          = {};
};
static_assert(std::is_trivially_copyable_v<EventPhasePacket>);
static_assert(sizeof(EventPhasePacket) == 32);
static_assert(offsetof(EventPhasePacket, phase) == 12);
static_assert(offsetof(EventPhasePacket, auto_continue_sec) == 16);
static_assert(offsetof(EventPhasePacket, track_id) == 20);

struct ScoreboardRowWire {
    uint8_t slot              = 0;
    uint8_t finish_order      = 0;
    uint8_t finish_state      = 0;
    uint8_t pad               = 0;
    uint16_t wrecks_kills     = 0;
    uint16_t round_points     = 0;
    uint32_t eve_total_points = 0;
    float biggest_hit         = 0.0f;
    char name[24]             = {};
};
static_assert(std::is_trivially_copyable_v<ScoreboardRowWire>);
static_assert(sizeof(ScoreboardRowWire) == 40);
static_assert(offsetof(ScoreboardRowWire, wrecks_kills) == 4);
static_assert(offsetof(ScoreboardRowWire, eve_total_points) == 8);
static_assert(offsetof(ScoreboardRowWire, biggest_hit) == 12);
static_assert(offsetof(ScoreboardRowWire, name) == 16);

struct FiestaModifierPacket {
    uint32_t event_id          = 0;
    uint32_t tick              = 0;
    uint8_t modifier_id        = 0;
    uint8_t swap_cars          = 0;
    uint16_t flags             = 0;
    uint16_t countdown_ms      = 30000;
    uint16_t next_countdown_ms = 30000;
    LiveTraitsWire traits{};
};
static_assert(std::is_trivially_copyable_v<FiestaModifierPacket>);
static_assert(sizeof(FiestaModifierPacket) == 60);
static_assert(offsetof(FiestaModifierPacket, modifier_id) == 8);
static_assert(offsetof(FiestaModifierPacket, traits) == 16);

// ---------------------------------------------------------------------------- Structured Payloads

struct ModManifestItem {
    ModBundleKind kind = ModBundleKind::Map;
    std::array<uint8_t, 32> sha256{};
    uint32_t byte_size = 0;
    std::string id;
    std::string version;
    std::string title;
    std::string author;
};

struct ModManifestMessage {
    uint32_t manifest_id = 0;
    bool replace_session_only = true;
    std::vector<ModManifestItem> items;
};

struct ModOfferMessage {
    uint32_t offer_id = 0;
    ModBundleKind kind = ModBundleKind::Map;
    std::array<uint8_t, 32> sha256{};
    uint32_t total_bytes = 0;
    uint16_t chunk_size = kMaxModChunkBytes;
    uint32_t total_chunks = 0;
    std::string id;
    std::string version;
    std::string title;
    std::string author;
};

struct ModRequestMessage {
    uint32_t offer_id = 0;
    uint32_t first_chunk = 0;
    uint32_t missing_mask = 0;
};

struct ModChunkMessage {
    ModChunkHeader header{};
    std::vector<uint8_t> data;
};

struct ModStatusMessage {
    uint8_t slot = 0;
    uint32_t offer_id = 0;
    ModTransferState state = ModTransferState::Idle;
    uint32_t received_bytes = 0;
    uint32_t total_bytes = 0;
    uint16_t reason_code = 0;
    std::string message;
};

struct CustomPresetMessage {
    uint32_t preset_id = 0;
    uint8_t mode_base = 0;
    uint32_t rule_flags = 0;
    uint32_t feat_bits = 0;
    uint16_t round_time_sec = 180;
    uint16_t finish_countdown_sec = 30;
    uint16_t respawn_ghost_ms = 2500;
    uint16_t fiesta_interval_sec = 30;
    bool allow_midrace_car_swap = false;
    LiveTraitsWire traits{};
    std::string name;
    std::string author;
};

struct PresetAckMessage {
    uint32_t preset_id = 0;
    uint8_t slot = 0;
    uint8_t status = 0; // 0 = accepted, nonzero = rejected
};

struct ContentFallbackMessage {
    uint16_t code = 0;
    bool fatal_to_lobby = true;
    std::string reason;
};

struct BoneDentDelta {
    uint8_t bone_index = 0;
    uint8_t quant_depth = 0;
};

struct DamageSyncMessage {
    uint8_t slot = 0;
    uint32_t tick = 0;
    float damage = 0.0f;
    uint8_t smoke_stage = 0;
    uint8_t totaled_state = 0;
    uint16_t panel_mask = 0;
    uint8_t wheel_mask = 0;
    uint8_t impaired_flags = 0;
    std::vector<BoneDentDelta> bones;
};

struct KillCreditMessage {
    uint32_t event_id = 0;
    uint32_t tick = 0;
    uint8_t attacker_slot = kNoSlot;
    uint8_t victim_slot = 0;
    ImpactCause cause = ImpactCause::Collision;
    int32_t points = 0;
};

struct CarSwapSyncMessage {
    uint8_t slot = 0;
    uint32_t tick = 0;
    uint32_t car_chassis_id = 0;
    uint8_t warp_gen = 0;
    uint16_t ghost_ms = 2500;
    float pose[12] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0};
    float vel[3] = {};
};

struct RoleAssignMessage {
    uint32_t event_id = 0;
    uint16_t round_index = 0;
    ModeSyncKind mode_kind = ModeSyncKind::Race;
    SelectionPolicy policy = SelectionPolicy::VanillaDefault;
    std::array<uint8_t, netplay::kMaxPlayers> slot_roles{};
    netplay::SlotMask primary_role_mask; // Hearse(s) in Gauntlet, Bus(es) in Detention, Quarry in Wrangling
};

struct RaceProgressRow {
    uint8_t slot = 0;
    uint16_t lap = 0;
    uint16_t checkpoint = 0;
    int8_t dir_sign = 1;
    uint8_t flagpole_bits = 0;
    uint16_t stop_dwell_ms = 0;
    uint8_t finished_rank = 0;
};

struct RaceProgressMessage {
    uint32_t event_id = 0;
    uint32_t tick = 0;
    std::vector<RaceProgressRow> rows;
};

struct LiveTraitsMessage {
    uint32_t generation = 0;
    uint32_t rule_flags = 0;
    uint32_t feat_bits = 0;
    LiveTraitsWire traits{};
};

struct LobbyV3Message {
    std::string room_code;
    bool public_listed = false;
    uint8_t eve_total_events = 1;
    uint8_t eve_current_index = 0;
    uint8_t start_countdown_sec = 0;
    uint16_t finish_countdown_sec = 30;
    bool classic_ps2_menus_allowed = false;
    std::vector<LobbySlotWire> slots;
};

struct EventPhaseAckMessage {
    uint32_t event_id = 0;
    EventPhaseV3 phase = EventPhaseV3::Lobby;
    uint8_t local_p1_slot = kNoSlot;
    uint8_t local_p2_slot = kNoSlot;
};

struct ScoreboardV3Message {
    uint32_t event_id = 0;
    uint8_t eve_index = 0;
    uint8_t eve_total = 1;
    uint16_t auto_continue_sec = 15;
    std::vector<ScoreboardRowWire> rows;
};

struct SpectateSyncMessage {
    uint8_t slot = 0;
    uint8_t target_slot = kNoSlot;
    SpectateReason reason = SpectateReason::None;
};

struct SessionAbortMessage {
    uint16_t code = 0;
    std::string reason;
};

// ---------------------------------------------------------------------------- Validation & Wire Helpers

namespace detail {

inline bool finite_f32(float v, float abs_limit) {
    return std::isfinite(v) && std::abs(v) <= abs_limit;
}

inline bool finite_vec3(const float v[3], float abs_limit) {
    return finite_f32(v[0], abs_limit) && finite_f32(v[1], abs_limit) && finite_f32(v[2], abs_limit);
}

inline bool valid_slot(uint8_t slot) { return slot < netplay::kMaxPlayers; }

inline bool valid_slot_or_none(uint8_t slot) { return slot < netplay::kMaxPlayers || slot == kNoSlot; }

template <size_t N>
inline void copy_fixed_str(char (&dst)[N], const std::string &src) {
    std::memset(dst, 0, N);
    const size_t n = std::min(src.size(), N - 1);
    std::memcpy(dst, src.data(), n);
}

template <size_t N>
inline std::string fixed_to_str(const char (&src)[N]) {
    size_t len = 0;
    while (len < N && src[len] != '\0') ++len;
    return std::string(src, len);
}

inline void put_traits(Writer &w, const LiveTraitsWire &t) {
    w.f32(t.gravity_scale);
    w.f32(t.mass_scale);
    w.f32(t.grip_scale);
    w.f32(t.torque_scale);
    w.f32(t.top_speed_scale);
    w.f32(t.damage_taken_scale);
    w.f32(t.chicken_force_scale);
    w.f32(t.chicken_radius_scale);
    w.f32(t.chicken_reload_sec);
    w.f32(t.ring_shrink_scale);
    w.f32(t.infection_speed_boost);
}

inline bool get_traits(Reader &r, LiveTraitsWire &t) {
    t.gravity_scale = r.f32();
    t.mass_scale = r.f32();
    t.grip_scale = r.f32();
    t.torque_scale = r.f32();
    t.top_speed_scale = r.f32();
    t.damage_taken_scale = r.f32();
    t.chicken_force_scale = r.f32();
    t.chicken_radius_scale = r.f32();
    t.chicken_reload_sec = r.f32();
    t.ring_shrink_scale = r.f32();
    t.infection_speed_boost = r.f32();
    return r.ok && t.valid();
}

} // namespace detail

// ---------------------------------------------------------------------------- Big-Endian Codecs

inline void put_mod_manifest(Writer &w, const ModManifestMessage &m) {
    w.u32(m.manifest_id);
    w.u8(m.replace_session_only ? 1 : 0);
    const size_t n = std::min<size_t>(m.items.size(), kMaxManifestItems);
    w.u8(static_cast<uint32_t>(n));
    for (size_t i = 0; i < n; ++i) {
        const auto &it = m.items[i];
        w.u8(static_cast<uint8_t>(it.kind));
        w.b.insert(w.b.end(), it.sha256.begin(), it.sha256.end());
        w.u32(it.byte_size);
        w.str(it.id, kMaxModIdLen);
        w.str(it.version, kMaxModVersionLen);
        w.str(it.title, kMaxPresetNameLen);
        w.str(it.author, kMaxPresetNameLen);
    }
}

inline bool get_mod_manifest(Reader &r, ModManifestMessage &out) {
    ModManifestMessage m;
    m.manifest_id = r.u32();
    const uint32_t rep = r.u8();
    const uint32_t count = r.u8();
    if (!r.ok || rep > 1 || count > kMaxManifestItems) return false;
    m.replace_session_only = rep != 0;
    m.items.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        ModManifestItem it;
        const uint32_t kind = r.u8();
        if (kind < static_cast<uint32_t>(ModBundleKind::Map) ||
            kind > static_cast<uint32_t>(ModBundleKind::AssetPack)) return false;
        it.kind = static_cast<ModBundleKind>(kind);
        if (static_cast<size_t>(r.e - r.p) < 32) return false;
        std::memcpy(it.sha256.data(), r.p, 32);
        r.p += 32;
        it.byte_size = r.u32();
        it.id = r.str();
        it.version = r.str();
        it.title = r.str();
        it.author = r.str();
        if (!r.ok || it.id.empty() || it.id.size() > kMaxModIdLen ||
            it.version.size() > kMaxModVersionLen || it.title.size() > kMaxPresetNameLen ||
            it.author.size() > kMaxPresetNameLen || it.byte_size == 0) return false;
        m.items.push_back(std::move(it));
    }
    if (!r.ok || r.p != r.e) return false;
    out = std::move(m);
    return true;
}

inline void put_mod_offer(Writer &w, const ModOfferMessage &m) {
    w.u32(m.offer_id);
    w.u8(static_cast<uint8_t>(m.kind));
    w.b.insert(w.b.end(), m.sha256.begin(), m.sha256.end());
    w.u32(m.total_bytes);
    w.u16(m.chunk_size);
    w.u32(m.total_chunks);
    w.str(m.id, kMaxModIdLen);
    w.str(m.version, kMaxModVersionLen);
    w.str(m.title, kMaxPresetNameLen);
    w.str(m.author, kMaxPresetNameLen);
}

inline bool get_mod_offer(Reader &r, ModOfferMessage &out) {
    ModOfferMessage m;
    m.offer_id = r.u32();
    const uint32_t kind = r.u8();
    if (!r.ok || !m.offer_id || kind < static_cast<uint32_t>(ModBundleKind::Map) ||
        kind > static_cast<uint32_t>(ModBundleKind::AssetPack) ||
        static_cast<size_t>(r.e - r.p) < 32) return false;
    m.kind = static_cast<ModBundleKind>(kind);
    std::memcpy(m.sha256.data(), r.p, 32);
    r.p += 32;
    m.total_bytes = r.u32();
    m.chunk_size = static_cast<uint16_t>(r.u16());
    m.total_chunks = r.u32();
    m.id = r.str();
    m.version = r.str();
    m.title = r.str();
    m.author = r.str();
    if (!r.ok || r.p != r.e || !m.total_bytes || !m.chunk_size || m.chunk_size > kMaxModChunkBytes ||
        !m.total_chunks || m.id.empty() || m.id.size() > kMaxModIdLen ||
        m.version.size() > kMaxModVersionLen || m.title.size() > kMaxPresetNameLen ||
        m.author.size() > kMaxPresetNameLen) return false;
    out = std::move(m);
    return true;
}

inline void put_mod_request(Writer &w, const ModRequestMessage &m) {
    w.u32(m.offer_id);
    w.u32(m.first_chunk);
    w.u32(m.missing_mask);
}

inline bool get_mod_request(Reader &r, ModRequestMessage &out) {
    ModRequestMessage m;
    m.offer_id = r.u32();
    m.first_chunk = r.u32();
    m.missing_mask = r.u32();
    if (!r.ok || r.p != r.e || !m.offer_id) return false;
    out = m;
    return true;
}

inline void put_mod_chunk(Writer &w, const ModChunkMessage &m) {
    const uint16_t len = static_cast<uint16_t>(std::min<size_t>(m.data.size(), kMaxModChunkBytes));
    w.u32(m.header.offer_id);
    w.u32(m.header.chunk_index);
    w.u16(len);
    w.u16(m.header.flags);
    w.u32(m.header.crc32);
    w.b.insert(w.b.end(), m.data.begin(), m.data.begin() + len);
}

inline bool get_mod_chunk(Reader &r, ModChunkMessage &out) {
    ModChunkMessage m;
    m.header.offer_id = r.u32();
    m.header.chunk_index = r.u32();
    m.header.data_len = static_cast<uint16_t>(r.u16());
    m.header.flags = static_cast<uint16_t>(r.u16());
    m.header.crc32 = r.u32();
    if (!r.ok || !m.header.offer_id || m.header.data_len == 0 || m.header.data_len > kMaxModChunkBytes)
        return false;
    if (static_cast<size_t>(r.e - r.p) != m.header.data_len) return false;
    m.data.assign(r.p, r.e);
    r.p = r.e;
    out = std::move(m);
    return true;
}

inline void put_mod_status(Writer &w, const ModStatusMessage &m) {
    w.u8(m.slot);
    w.u32(m.offer_id);
    w.u8(static_cast<uint8_t>(m.state));
    w.u32(m.received_bytes);
    w.u32(m.total_bytes);
    w.u16(m.reason_code);
    w.str(m.message, kMaxReasonLen);
}

inline bool get_mod_status(Reader &r, ModStatusMessage &out) {
    ModStatusMessage m;
    m.slot = static_cast<uint8_t>(r.u8());
    m.offer_id = r.u32();
    const uint32_t st = r.u8();
    m.received_bytes = r.u32();
    m.total_bytes = r.u32();
    m.reason_code = static_cast<uint16_t>(r.u16());
    m.message = r.str();
    if (!r.ok || r.p != r.e || !detail::valid_slot(m.slot) ||
        st > static_cast<uint32_t>(ModTransferState::Error) || m.message.size() > kMaxReasonLen)
        return false;
    m.state = static_cast<ModTransferState>(st);
    out = std::move(m);
    return true;
}

inline void put_custom_preset(Writer &w, const CustomPresetMessage &m) {
    w.u32(m.preset_id);
    w.u8(m.mode_base);
    w.u32(m.rule_flags);
    w.u32(m.feat_bits);
    w.u16(m.round_time_sec);
    w.u16(m.finish_countdown_sec);
    w.u16(m.respawn_ghost_ms);
    w.u16(m.fiesta_interval_sec);
    w.u8(m.allow_midrace_car_swap ? 1 : 0);
    detail::put_traits(w, m.traits);
    w.str(m.name, kMaxPresetNameLen);
    w.str(m.author, kMaxPresetNameLen);
}

inline bool get_custom_preset(Reader &r, CustomPresetMessage &out) {
    CustomPresetMessage m;
    m.preset_id = r.u32();
    m.mode_base = static_cast<uint8_t>(r.u8());
    m.rule_flags = r.u32();
    m.feat_bits = r.u32();
    m.round_time_sec = static_cast<uint16_t>(r.u16());
    m.finish_countdown_sec = static_cast<uint16_t>(r.u16());
    m.respawn_ghost_ms = static_cast<uint16_t>(r.u16());
    m.fiesta_interval_sec = static_cast<uint16_t>(r.u16());
    const uint32_t swap = r.u8();
    if (!detail::get_traits(r, m.traits)) return false;
    m.name = r.str();
    m.author = r.str();
    if (!r.ok || r.p != r.e || !m.preset_id || swap > 1 || m.name.empty() ||
        m.name.size() > kMaxPresetNameLen || m.author.size() > kMaxPresetNameLen)
        return false;
    m.allow_midrace_car_swap = swap != 0;
    out = std::move(m);
    return true;
}

inline void put_preset_ack(Writer &w, const PresetAckMessage &m) {
    w.u32(m.preset_id);
    w.u8(m.slot);
    w.u8(m.status);
}

inline bool get_preset_ack(Reader &r, PresetAckMessage &out) {
    PresetAckMessage m;
    m.preset_id = r.u32();
    m.slot = static_cast<uint8_t>(r.u8());
    m.status = static_cast<uint8_t>(r.u8());
    if (!r.ok || r.p != r.e || !m.preset_id || !detail::valid_slot(m.slot)) return false;
    out = m;
    return true;
}

inline void put_content_fallback(Writer &w, const ContentFallbackMessage &m) {
    w.u16(m.code);
    w.u8(m.fatal_to_lobby ? 1 : 0);
    w.str(m.reason, kMaxReasonLen);
}

inline bool get_content_fallback(Reader &r, ContentFallbackMessage &out) {
    ContentFallbackMessage m;
    m.code = static_cast<uint16_t>(r.u16());
    const uint32_t fatal = r.u8();
    m.reason = r.str();
    if (!r.ok || r.p != r.e || fatal > 1 || m.reason.empty() || m.reason.size() > kMaxReasonLen)
        return false;
    m.fatal_to_lobby = fatal != 0;
    out = std::move(m);
    return true;
}

inline void put_bilateral_impact(Writer &w, const BilateralImpactPacket &p) {
    w.u32(p.event_id);
    w.u32(p.tick);
    w.u8(p.attacker_slot);
    w.u8(p.victim_slot);
    w.u8(p.hit_zone);
    w.u8(p.smoke_stage);
    w.u8(p.totaled_state);
    w.u8(p.wheel_mask);
    w.u16(p.panel_mask);
    for (float v : p.impulse) w.f32(v);
    for (float v : p.attacker_vel) w.f32(v);
    for (float v : p.victim_vel) w.f32(v);
    for (float v : p.contact_point) w.f32(v);
    w.f32(p.damage_delta);
    w.u32(p.credit_flags);
}

inline bool get_bilateral_impact(Reader &r, BilateralImpactPacket &out) {
    BilateralImpactPacket p;
    p.event_id = r.u32();
    p.tick = r.u32();
    p.attacker_slot = static_cast<uint8_t>(r.u8());
    p.victim_slot = static_cast<uint8_t>(r.u8());
    p.hit_zone = static_cast<uint8_t>(r.u8());
    p.smoke_stage = static_cast<uint8_t>(r.u8());
    p.totaled_state = static_cast<uint8_t>(r.u8());
    p.wheel_mask = static_cast<uint8_t>(r.u8());
    p.panel_mask = static_cast<uint16_t>(r.u16());
    for (float &v : p.impulse) v = r.f32();
    for (float &v : p.attacker_vel) v = r.f32();
    for (float &v : p.victim_vel) v = r.f32();
    for (float &v : p.contact_point) v = r.f32();
    p.damage_delta = r.f32();
    p.credit_flags = r.u32();
    if (!r.ok || r.p != r.e || !detail::valid_slot_or_none(p.attacker_slot) ||
        !detail::valid_slot(p.victim_slot) || p.smoke_stage > 4 || p.totaled_state > 12 ||
        !detail::finite_vec3(p.impulse, 500000.f) || !detail::finite_vec3(p.attacker_vel, 2000.f) ||
        !detail::finite_vec3(p.victim_vel, 2000.f) || !detail::finite_vec3(p.contact_point, 100000.f) ||
        !detail::finite_f32(p.damage_delta, 10.f) || p.damage_delta < 0.f)
        return false;
    out = p;
    return true;
}

inline void put_damage_sync(Writer &w, const DamageSyncMessage &m) {
    w.u8(m.slot);
    w.u32(m.tick);
    w.f32(m.damage);
    w.u8(m.smoke_stage);
    w.u8(m.totaled_state);
    w.u16(m.panel_mask);
    w.u8(m.wheel_mask);
    w.u8(m.impaired_flags);
    const size_t n = std::min<size_t>(m.bones.size(), kMaxBoneDentDeltas);
    w.u8(static_cast<uint32_t>(n));
    for (size_t i = 0; i < n; ++i) {
        w.u8(m.bones[i].bone_index);
        w.u8(m.bones[i].quant_depth);
    }
}

inline bool get_damage_sync(Reader &r, DamageSyncMessage &out) {
    DamageSyncMessage m;
    m.slot = static_cast<uint8_t>(r.u8());
    m.tick = r.u32();
    m.damage = r.f32();
    m.smoke_stage = static_cast<uint8_t>(r.u8());
    m.totaled_state = static_cast<uint8_t>(r.u8());
    m.panel_mask = static_cast<uint16_t>(r.u16());
    m.wheel_mask = static_cast<uint8_t>(r.u8());
    m.impaired_flags = static_cast<uint8_t>(r.u8());
    const uint32_t count = r.u8();
    if (!r.ok || !detail::valid_slot(m.slot) || !detail::finite_f32(m.damage, 4.0f) ||
        m.damage < 0.f || m.smoke_stage > 4 || m.totaled_state > 12 || count > kMaxBoneDentDeltas)
        return false;
    m.bones.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        BoneDentDelta b;
        b.bone_index = static_cast<uint8_t>(r.u8());
        b.quant_depth = static_cast<uint8_t>(r.u8());
        if (b.bone_index >= 160) return false;
        m.bones.push_back(b);
    }
    if (!r.ok || r.p != r.e) return false;
    out = std::move(m);
    return true;
}

inline void put_kill_credit(Writer &w, const KillCreditMessage &m) {
    w.u32(m.event_id);
    w.u32(m.tick);
    w.u8(m.attacker_slot);
    w.u8(m.victim_slot);
    w.u8(static_cast<uint8_t>(m.cause));
    w.u32(static_cast<uint32_t>(m.points));
}

inline bool get_kill_credit(Reader &r, KillCreditMessage &out) {
    KillCreditMessage m;
    m.event_id = r.u32();
    m.tick = r.u32();
    m.attacker_slot = static_cast<uint8_t>(r.u8());
    m.victim_slot = static_cast<uint8_t>(r.u8());
    const uint32_t cause = r.u8();
    m.points = static_cast<int32_t>(r.u32());
    if (!r.ok || r.p != r.e || !detail::valid_slot_or_none(m.attacker_slot) ||
        !detail::valid_slot(m.victim_slot) || cause < static_cast<uint32_t>(ImpactCause::Collision) ||
        cause > static_cast<uint32_t>(ImpactCause::Environment))
        return false;
    m.cause = static_cast<ImpactCause>(cause);
    out = m;
    return true;
}

inline void put_chicken_reconcile(Writer &w, const ChickenReconcilePacket &p) {
    w.u32(p.shot_id);
    w.u32(p.tick);
    w.u8(p.shooter_slot);
    w.u8(p.target_slot);
    w.u8(p.action);
    w.u8(p.flags);
    for (float v : p.pos) w.f32(v);
    for (float v : p.vel) w.f32(v);
    for (float v : p.impulse) w.f32(v);
    w.f32(p.blast_radius);
    w.f32(p.damage_delta);
}

inline bool get_chicken_reconcile(Reader &r, ChickenReconcilePacket &out) {
    ChickenReconcilePacket p;
    p.shot_id = r.u32();
    p.tick = r.u32();
    p.shooter_slot = static_cast<uint8_t>(r.u8());
    p.target_slot = static_cast<uint8_t>(r.u8());
    p.action = static_cast<uint8_t>(r.u8());
    p.flags = static_cast<uint8_t>(r.u8());
    for (float &v : p.pos) v = r.f32();
    for (float &v : p.vel) v = r.f32();
    for (float &v : p.impulse) v = r.f32();
    p.blast_radius = r.f32();
    p.damage_delta = r.f32();
    if (!r.ok || r.p != r.e || !p.shot_id || !detail::valid_slot(p.shooter_slot) ||
        !detail::valid_slot_or_none(p.target_slot) ||
        p.action < static_cast<uint8_t>(ChickenReconcileAction::Launch) ||
        p.action > static_cast<uint8_t>(ChickenReconcileAction::Cancel) ||
        !detail::finite_vec3(p.pos, 100000.f) || !detail::finite_vec3(p.vel, 2000.f) ||
        !detail::finite_vec3(p.impulse, 500000.f) || !detail::finite_f32(p.blast_radius, 200.f) ||
        p.blast_radius < 0.f || !detail::finite_f32(p.damage_delta, 10.f) || p.damage_delta < 0.f)
        return false;
    out = p;
    return true;
}

inline void put_car_swap_sync(Writer &w, const CarSwapSyncMessage &m) {
    w.u8(m.slot);
    w.u32(m.tick);
    w.u32(m.car_chassis_id);
    w.u8(m.warp_gen);
    w.u16(m.ghost_ms);
    for (float v : m.pose) w.f32(v);
    for (float v : m.vel) w.f32(v);
}

inline bool get_car_swap_sync(Reader &r, CarSwapSyncMessage &out) {
    CarSwapSyncMessage m;
    m.slot = static_cast<uint8_t>(r.u8());
    m.tick = r.u32();
    m.car_chassis_id = r.u32();
    m.warp_gen = static_cast<uint8_t>(r.u8());
    m.ghost_ms = static_cast<uint16_t>(r.u16());
    for (float &v : m.pose) v = r.f32();
    for (float &v : m.vel) v = r.f32();
    if (!r.ok || r.p != r.e || !detail::valid_slot(m.slot)) return false;
    for (int i = 0; i < 9; ++i)
        if (!detail::finite_f32(m.pose[i], 2.0f)) return false;
    for (int i = 9; i < 12; ++i)
        if (!detail::finite_f32(m.pose[i], 100000.f)) return false;
    if (!detail::finite_vec3(m.vel, 2000.f)) return false;
    out = m;
    return true;
}

inline void put_trailer_state(Writer &w, const TrailerSyncPacket &p) {
    w.u32(p.event_id);
    w.u32(p.tick);
    w.u8(p.tow_slot);
    w.u8(p.hitch_intact);
    w.u8(p.dnf_triggered);
    w.u8(p.reserved);
    w.f32(p.egg_integrity);
    for (float v : p.pos) w.f32(v);
    for (float v : p.quat_xyzw) w.f32(v);
    for (float v : p.lin_vel) w.f32(v);
    for (float v : p.ang_vel) w.f32(v);
}

inline bool get_trailer_state(Reader &r, TrailerSyncPacket &out) {
    TrailerSyncPacket p;
    p.event_id = r.u32();
    p.tick = r.u32();
    p.tow_slot = static_cast<uint8_t>(r.u8());
    p.hitch_intact = static_cast<uint8_t>(r.u8());
    p.dnf_triggered = static_cast<uint8_t>(r.u8());
    p.reserved = static_cast<uint8_t>(r.u8());
    p.egg_integrity = r.f32();
    for (float &v : p.pos) v = r.f32();
    for (float &v : p.quat_xyzw) v = r.f32();
    for (float &v : p.lin_vel) v = r.f32();
    for (float &v : p.ang_vel) v = r.f32();
    float q2 = 0.f;
    for (float v : p.quat_xyzw) {
        if (!detail::finite_f32(v, 2.0f)) return false;
        q2 += v * v;
    }
    if (!r.ok || r.p != r.e || !detail::valid_slot(p.tow_slot) || p.hitch_intact > 1 ||
        p.dnf_triggered > 1 || !detail::finite_f32(p.egg_integrity, 2.0f) || p.egg_integrity < 0.f ||
        q2 < 0.25f || !detail::finite_vec3(p.pos, 100000.f) ||
        !detail::finite_vec3(p.lin_vel, 2000.f) || !detail::finite_vec3(p.ang_vel, 200.f))
        return false;
    out = p;
    return true;
}

inline void put_chain_state(Writer &w, const ChainSyncPacket &p) {
    w.u32(p.event_id);
    w.u32(p.tick);
    w.u8(p.pair_index);
    w.u8(p.slot_a);
    w.u8(p.slot_b);
    w.u8(p.state_flags);
    w.f32(p.rest_length);
    w.f32(p.tension);
    w.u32(p.reserved);
}

inline bool get_chain_state(Reader &r, ChainSyncPacket &out) {
    ChainSyncPacket p;
    p.event_id = r.u32();
    p.tick = r.u32();
    p.pair_index = static_cast<uint8_t>(r.u8());
    p.slot_a = static_cast<uint8_t>(r.u8());
    p.slot_b = static_cast<uint8_t>(r.u8());
    p.state_flags = static_cast<uint8_t>(r.u8());
    p.rest_length = r.f32();
    p.tension = r.f32();
    p.reserved = r.u32();
    if (!r.ok || r.p != r.e || p.pair_index >= netplay::kMaxPlayers / 2 ||
        !detail::valid_slot(p.slot_a) || !detail::valid_slot(p.slot_b) || p.slot_a == p.slot_b ||
        !detail::finite_f32(p.rest_length, 100.f) || p.rest_length <= 0.f ||
        !detail::finite_f32(p.tension, 1000000.f) || p.tension < 0.f)
        return false;
    out = p;
    return true;
}

inline void put_role_assign(Writer &w, const RoleAssignMessage &m) {
    w.u32(m.event_id);
    w.u16(m.round_index);
    w.u8(static_cast<uint8_t>(m.mode_kind));
    w.u8(static_cast<uint8_t>(m.policy));
    for (uint8_t role : m.slot_roles) w.u8(role);
    netplay::put_slot_mask(w, m.primary_role_mask);
}

inline bool get_role_assign(Reader &r, RoleAssignMessage &out) {
    RoleAssignMessage m;
    m.event_id = r.u32();
    m.round_index = static_cast<uint16_t>(r.u16());
    const uint32_t mk = r.u8();
    const uint32_t pol = r.u8();
    for (uint8_t &role : m.slot_roles) role = static_cast<uint8_t>(r.u8());
    const bool mask_ok = netplay::get_slot_mask(r, m.primary_role_mask);
    if (!mask_ok || !r.ok || r.p != r.e || mk < static_cast<uint32_t>(ModeSyncKind::Race) ||
        mk > static_cast<uint32_t>(ModeSyncKind::Fiesta) ||
        pol > static_cast<uint32_t>(SelectionPolicy::Rotate))
        return false;
    m.mode_kind = static_cast<ModeSyncKind>(mk);
    m.policy = static_cast<SelectionPolicy>(pol);
    out = m;
    return true;
}

inline void put_mode_objective(Writer &w, const ModeObjectivePacket &p) {
    w.u32(p.event_id);
    w.u32(p.tick);
    w.u8(p.mode_kind);
    w.u8(p.wave_or_round);
    w.u8(p.carrier_slot);
    w.u8(p.flags);
    netplay::put_slot_mask(w, p.alive_mask);
    netplay::put_slot_mask(w, p.infected_mask);
    netplay::put_slot_mask(w, p.eliminated_mask);
    w.u16(p.team_score_a);
    w.u16(p.team_score_b);
    w.u16(p.immunity_ms);
    w.u32(p.timer_ms);
    w.f32(p.ring_radius);
    for (float v : p.ring_center) w.f32(v);
    for (float v : p.ball_pos) w.f32(v);
    for (float v : p.ball_vel) w.f32(v);
}

inline bool get_mode_objective(Reader &r, ModeObjectivePacket &out) {
    ModeObjectivePacket p;
    p.event_id = r.u32();
    p.tick = r.u32();
    p.mode_kind = static_cast<uint8_t>(r.u8());
    p.wave_or_round = static_cast<uint8_t>(r.u8());
    p.carrier_slot = static_cast<uint8_t>(r.u8());
    p.flags = static_cast<uint8_t>(r.u8());
    bool masks_ok = netplay::get_slot_mask(r, p.alive_mask);
    masks_ok = netplay::get_slot_mask(r, p.infected_mask) && masks_ok;
    masks_ok = netplay::get_slot_mask(r, p.eliminated_mask) && masks_ok;
    p.team_score_a = static_cast<uint16_t>(r.u16());
    p.team_score_b = static_cast<uint16_t>(r.u16());
    p.immunity_ms = static_cast<uint16_t>(r.u16());
    p.timer_ms = r.u32();
    p.ring_radius = r.f32();
    for (float &v : p.ring_center) v = r.f32();
    for (float &v : p.ball_pos) v = r.f32();
    for (float &v : p.ball_vel) v = r.f32();
    if (!masks_ok || !r.ok || r.p != r.e || p.mode_kind < static_cast<uint8_t>(ModeSyncKind::Race) ||
        p.mode_kind > static_cast<uint8_t>(ModeSyncKind::Fiesta) ||
        !detail::valid_slot_or_none(p.carrier_slot) ||
        !detail::finite_f32(p.ring_radius, 100000.f) || p.ring_radius < 0.f ||
        !detail::finite_vec3(p.ring_center, 100000.f) ||
        !detail::finite_vec3(p.ball_pos, 100000.f) ||
        !detail::finite_vec3(p.ball_vel, 2000.f))
        return false;
    out = p;
    return true;
}

inline void put_race_progress(Writer &w, const RaceProgressMessage &m) {
    w.u32(m.event_id);
    w.u32(m.tick);
    const size_t n = std::min<size_t>(m.rows.size(), netplay::kMaxPlayers);
    w.u8(static_cast<uint32_t>(n));
    for (size_t i = 0; i < n; ++i) {
        const auto &row = m.rows[i];
        w.u8(row.slot);
        w.u16(row.lap);
        w.u16(row.checkpoint);
        w.u8(static_cast<uint8_t>(row.dir_sign));
        w.u8(row.flagpole_bits);
        w.u16(row.stop_dwell_ms);
        w.u8(row.finished_rank);
    }
}

inline bool get_race_progress(Reader &r, RaceProgressMessage &out) {
    RaceProgressMessage m;
    m.event_id = r.u32();
    m.tick = r.u32();
    const uint32_t count = r.u8();
    if (!r.ok || count > netplay::kMaxPlayers) return false;
    netplay::SlotMask seen;
    m.rows.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        RaceProgressRow row;
        row.slot = static_cast<uint8_t>(r.u8());
        row.lap = static_cast<uint16_t>(r.u16());
        row.checkpoint = static_cast<uint16_t>(r.u16());
        row.dir_sign = static_cast<int8_t>(r.u8());
        row.flagpole_bits = static_cast<uint8_t>(r.u8());
        row.stop_dwell_ms = static_cast<uint16_t>(r.u16());
        row.finished_rank = static_cast<uint8_t>(r.u8());
        if (!detail::valid_slot(row.slot) || seen[row.slot] ||
            (row.dir_sign != 1 && row.dir_sign != -1) || row.finished_rank > netplay::kMaxPlayers)
            return false;
        seen[row.slot] = true;
        m.rows.push_back(row);
    }
    if (!r.ok || r.p != r.e) return false;
    out = std::move(m);
    return true;
}

inline void put_fiesta_modifier(Writer &w, const FiestaModifierPacket &p) {
    w.u32(p.event_id);
    w.u32(p.tick);
    w.u8(p.modifier_id);
    w.u8(p.swap_cars);
    w.u16(p.flags);
    w.u16(p.countdown_ms);
    w.u16(p.next_countdown_ms);
    detail::put_traits(w, p.traits);
}

inline bool get_fiesta_modifier(Reader &r, FiestaModifierPacket &out) {
    FiestaModifierPacket p;
    p.event_id = r.u32();
    p.tick = r.u32();
    p.modifier_id = static_cast<uint8_t>(r.u8());
    p.swap_cars = static_cast<uint8_t>(r.u8());
    p.flags = static_cast<uint16_t>(r.u16());
    p.countdown_ms = static_cast<uint16_t>(r.u16());
    p.next_countdown_ms = static_cast<uint16_t>(r.u16());
    if (!detail::get_traits(r, p.traits) || !r.ok || r.p != r.e ||
        p.modifier_id > static_cast<uint8_t>(FiestaModifierId::CarSwap) || p.swap_cars > 1)
        return false;
    out = p;
    return true;
}

inline void put_live_traits(Writer &w, const LiveTraitsMessage &m) {
    w.u32(m.generation);
    w.u32(m.rule_flags);
    w.u32(m.feat_bits);
    detail::put_traits(w, m.traits);
}

inline bool get_live_traits(Reader &r, LiveTraitsMessage &out) {
    LiveTraitsMessage m;
    m.generation = r.u32();
    m.rule_flags = r.u32();
    m.feat_bits = r.u32();
    if (!detail::get_traits(r, m.traits) || !r.ok || r.p != r.e) return false;
    out = m;
    return true;
}

inline void put_lobby_v3(Writer &w, const LobbyV3Message &m) {
    w.str(m.room_code, kMaxRoomCodeLen);
    w.u8(m.public_listed ? 1 : 0);
    w.u8(m.eve_total_events);
    w.u8(m.eve_current_index);
    w.u8(m.start_countdown_sec);
    w.u16(m.finish_countdown_sec);
    w.u8(m.classic_ps2_menus_allowed ? 1 : 0);
    const size_t n = std::min<size_t>(m.slots.size(), netplay::kMaxPlayers);
    w.u8(static_cast<uint32_t>(n));
    for (size_t i = 0; i < n; ++i) {
        const auto &s = m.slots[i];
        w.u8(s.slot_index);
        w.u8(s.peer_id);
        w.u8(s.local_pad_index);
        w.u8(s.flags);
        w.u32(s.car_id);
        w.u8(s.download_pct);
        w.u8(s.role_id);
        w.u16(s.ping_ms);
        w.str(detail::fixed_to_str(s.name), 19);
    }
}

inline bool get_lobby_v3(Reader &r, LobbyV3Message &out) {
    LobbyV3Message m;
    m.room_code = r.str();
    const uint32_t pub = r.u8();
    m.eve_total_events = static_cast<uint8_t>(r.u8());
    m.eve_current_index = static_cast<uint8_t>(r.u8());
    m.start_countdown_sec = static_cast<uint8_t>(r.u8());
    m.finish_countdown_sec = static_cast<uint16_t>(r.u16());
    const uint32_t classic = r.u8();
    const uint32_t count = r.u8();
    if (!r.ok || m.room_code.size() > kMaxRoomCodeLen || pub > 1 || classic > 1 ||
        m.eve_total_events == 0 || m.eve_current_index >= m.eve_total_events ||
        count > netplay::kMaxPlayers)
        return false;
    m.public_listed = pub != 0;
    m.classic_ps2_menus_allowed = classic != 0;
    netplay::SlotMask seen;
    m.slots.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        LobbySlotWire s;
        s.slot_index = static_cast<uint8_t>(r.u8());
        s.peer_id = static_cast<uint8_t>(r.u8());
        s.local_pad_index = static_cast<uint8_t>(r.u8());
        s.flags = static_cast<uint8_t>(r.u8());
        s.car_id = r.u32();
        s.download_pct = static_cast<uint8_t>(r.u8());
        s.role_id = static_cast<uint8_t>(r.u8());
        s.ping_ms = static_cast<uint16_t>(r.u16());
        const std::string name = r.str();
        if (!detail::valid_slot(s.slot_index) || seen[s.slot_index] ||
            s.local_pad_index > 1 || s.download_pct > 100 || name.empty() || name.size() > 19)
            return false;
        seen[s.slot_index] = true;
        detail::copy_fixed_str(s.name, name);
        m.slots.push_back(s);
    }
    if (!r.ok || r.p != r.e) return false;
    out = std::move(m);
    return true;
}

inline void put_split_join_p2(Writer &w, const SplitJoinP2Packet &p) {
    w.u8(p.peer_id);
    w.u8(p.join);
    w.u8(p.assigned_slot);
    w.u8(p.status);
    w.u32(p.p2_car_id);
    w.str(detail::fixed_to_str(p.p2_name), 19);
}

inline bool get_split_join_p2(Reader &r, SplitJoinP2Packet &out) {
    SplitJoinP2Packet p;
    p.peer_id = static_cast<uint8_t>(r.u8());
    p.join = static_cast<uint8_t>(r.u8());
    p.assigned_slot = static_cast<uint8_t>(r.u8());
    p.status = static_cast<uint8_t>(r.u8());
    p.p2_car_id = r.u32();
    const std::string name = r.str();
    if (!r.ok || r.p != r.e || p.join > 1 || !detail::valid_slot_or_none(p.assigned_slot) ||
        name.size() > 19 || (p.join && name.empty()))
        return false;
    detail::copy_fixed_str(p.p2_name, name);
    out = p;
    return true;
}

inline void put_event_phase(Writer &w, const EventPhasePacket &p) {
    w.u32(p.event_id);
    w.u32(p.event_type);
    w.u32(p.seed);
    w.u8(p.phase);
    w.u8(p.eve_index);
    w.u8(p.eve_total);
    w.u8(p.flags);
    w.u16(p.auto_continue_sec);
    w.u16(p.countdown_ms);
    w.str(detail::fixed_to_str(p.track_id), 11);
}

inline bool get_event_phase(Reader &r, EventPhasePacket &out) {
    EventPhasePacket p;
    p.event_id = r.u32();
    p.event_type = r.u32();
    p.seed = r.u32();
    p.phase = static_cast<uint8_t>(r.u8());
    p.eve_index = static_cast<uint8_t>(r.u8());
    p.eve_total = static_cast<uint8_t>(r.u8());
    p.flags = static_cast<uint8_t>(r.u8());
    p.auto_continue_sec = static_cast<uint16_t>(r.u16());
    p.countdown_ms = static_cast<uint16_t>(r.u16());
    const std::string track = r.str();
    if (!r.ok || r.p != r.e || p.phase > static_cast<uint8_t>(EventPhaseV3::AbortToLobby) ||
        p.eve_total == 0 || p.eve_index >= p.eve_total || track.size() > 11)
        return false;
    detail::copy_fixed_str(p.track_id, track);
    out = p;
    return true;
}

inline void put_event_phase_ack(Writer &w, const EventPhaseAckMessage &m) {
    w.u32(m.event_id);
    w.u8(static_cast<uint8_t>(m.phase));
    w.u8(m.local_p1_slot);
    w.u8(m.local_p2_slot);
}

inline bool get_event_phase_ack(Reader &r, EventPhaseAckMessage &out) {
    EventPhaseAckMessage m;
    m.event_id = r.u32();
    const uint32_t ph = r.u8();
    m.local_p1_slot = static_cast<uint8_t>(r.u8());
    m.local_p2_slot = static_cast<uint8_t>(r.u8());
    if (!r.ok || r.p != r.e || ph > static_cast<uint32_t>(EventPhaseV3::AbortToLobby) ||
        !detail::valid_slot_or_none(m.local_p1_slot) ||
        !detail::valid_slot_or_none(m.local_p2_slot))
        return false;
    m.phase = static_cast<EventPhaseV3>(ph);
    out = m;
    return true;
}

inline void put_scoreboard_v3(Writer &w, const ScoreboardV3Message &m) {
    w.u32(m.event_id);
    w.u8(m.eve_index);
    w.u8(m.eve_total);
    w.u16(m.auto_continue_sec);
    const size_t n = std::min<size_t>(m.rows.size(), netplay::kMaxPlayers);
    w.u8(static_cast<uint32_t>(n));
    for (size_t i = 0; i < n; ++i) {
        const auto &row = m.rows[i];
        w.u8(row.slot);
        w.u8(row.finish_order);
        w.u8(row.finish_state);
        w.u16(row.wrecks_kills);
        w.u16(row.round_points);
        w.u32(row.eve_total_points);
        w.f32(row.biggest_hit);
        w.str(detail::fixed_to_str(row.name), 23);
    }
}

inline bool get_scoreboard_v3(Reader &r, ScoreboardV3Message &out) {
    ScoreboardV3Message m;
    m.event_id = r.u32();
    m.eve_index = static_cast<uint8_t>(r.u8());
    m.eve_total = static_cast<uint8_t>(r.u8());
    m.auto_continue_sec = static_cast<uint16_t>(r.u16());
    const uint32_t count = r.u8();
    if (!r.ok || !m.eve_total || m.eve_index >= m.eve_total || count == 0 ||
        count > netplay::kMaxPlayers)
        return false;
    netplay::SlotMask seen;
    m.rows.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        ScoreboardRowWire row;
        row.slot = static_cast<uint8_t>(r.u8());
        row.finish_order = static_cast<uint8_t>(r.u8());
        row.finish_state = static_cast<uint8_t>(r.u8());
        row.wrecks_kills = static_cast<uint16_t>(r.u16());
        row.round_points = static_cast<uint16_t>(r.u16());
        row.eve_total_points = r.u32();
        row.biggest_hit = r.f32();
        const std::string name = r.str();
        if (!detail::valid_slot(row.slot) || seen[row.slot] ||
            row.finish_order > netplay::kMaxPlayers ||
            !detail::finite_f32(row.biggest_hit, 1000000.f) || row.biggest_hit < 0.f ||
            name.empty() || name.size() > 23)
            return false;
        seen[row.slot] = true;
        detail::copy_fixed_str(row.name, name);
        m.rows.push_back(row);
    }
    if (!r.ok || r.p != r.e) return false;
    out = std::move(m);
    return true;
}

inline void put_spectate_sync(Writer &w, const SpectateSyncMessage &m) {
    w.u8(m.slot);
    w.u8(m.target_slot);
    w.u8(static_cast<uint8_t>(m.reason));
}

inline bool get_spectate_sync(Reader &r, SpectateSyncMessage &out) {
    SpectateSyncMessage m;
    m.slot = static_cast<uint8_t>(r.u8());
    m.target_slot = static_cast<uint8_t>(r.u8());
    const uint32_t reason = r.u8();
    if (!r.ok || r.p != r.e || !detail::valid_slot(m.slot) ||
        !detail::valid_slot_or_none(m.target_slot) ||
        reason > static_cast<uint32_t>(SpectateReason::ChainEliminated))
        return false;
    m.reason = static_cast<SpectateReason>(reason);
    out = m;
    return true;
}

inline void put_session_abort(Writer &w, const SessionAbortMessage &m) {
    w.u16(m.code);
    w.str(m.reason, kMaxReasonLen);
}

inline bool get_session_abort(Reader &r, SessionAbortMessage &out) {
    SessionAbortMessage m;
    m.code = static_cast<uint16_t>(r.u16());
    m.reason = r.str();
    if (!r.ok || r.p != r.e || m.reason.empty() || m.reason.size() > kMaxReasonLen) return false;
    out = std::move(m);
    return true;
}

// ---------------------------------------------------------------------------- Online Co-op Career Packets (0x5C..0x5F)

struct OnlineHomeBaseSyncPacket {
    uint16_t world_epoch = 0;
    uint8_t peer_slot = 0;
    uint8_t phase = 0;
    uint32_t ghost_mask = 0;
    uint8_t control_mode = 0;
    uint32_t tick = 0;
    float pos[3] = {0.0f, 0.0f, 0.0f};
    float vel[3] = {0.0f, 0.0f, 0.0f};
    float yaw = 0.0f;
    float speed = 0.0f;
};

struct VehicleAppearancePacket {
    uint16_t world_epoch = 0;
    uint8_t peer_slot = 0;
    uint32_t vehicle_id = 0;
    uint32_t cosmetic_flags = 0;
    uint16_t arcade_skin_id = 0;
    std::array<uint8_t, 32> livery_sha256{};
    uint32_t body_rgba = 0;
    uint32_t trim_rgba = 0;
    uint32_t wheel_rgba = 0;
};

enum class EveBarrierAction : uint8_t {
    Propose             = 0,
    Accept              = 1,
    Decline             = 2,
    BusyInShop          = 3,
    PeerBusyInEvent     = 4,
    ProposalSuperseded  = 5,
    BarrierCancelled    = 6,
    EveLocked           = 7,
    Launch              = 8,
};

struct EveBarrierPacket {
    uint32_t proposal_id = 0;
    uint16_t world_epoch = 0;
    int32_t eve_id = 0;
    uint64_t event_seed = 0;
    uint64_t launch_utc_ms = 0;
    EveBarrierAction action = EveBarrierAction::Propose;
};

inline void put_online_homebase_sync(Writer &w, const OnlineHomeBaseSyncPacket &m) {
    w.u16(m.world_epoch);
    w.u8(m.peer_slot);
    w.u8(m.phase);
    w.u32(m.ghost_mask);
    w.u8(m.control_mode);
    w.u32(m.tick);
    for (int i = 0; i < 3; ++i) w.f32(m.pos[i]);
    for (int i = 0; i < 3; ++i) w.f32(m.vel[i]);
    w.f32(m.yaw);
    w.f32(m.speed);
}

inline bool get_online_homebase_sync(Reader &r, OnlineHomeBaseSyncPacket &out) {
    OnlineHomeBaseSyncPacket m;
    m.world_epoch = static_cast<uint16_t>(r.u16());
    m.peer_slot = static_cast<uint8_t>(r.u8());
    m.phase = static_cast<uint8_t>(r.u8());
    m.ghost_mask = r.u32();
    m.control_mode = static_cast<uint8_t>(r.u8());
    m.tick = r.u32();
    for (int i = 0; i < 3; ++i) m.pos[i] = r.f32();
    for (int i = 0; i < 3; ++i) m.vel[i] = r.f32();
    m.yaw = r.f32();
    m.speed = r.f32();
    if (!r.ok || r.p != r.e || m.world_epoch == 0 || !detail::valid_slot(m.peer_slot) ||
        m.phase > 4 || m.control_mode > 2) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        if (!detail::finite_f32(m.pos[i], 100000.f) || !detail::finite_f32(m.vel[i], 500.f)) return false;
    }
    if (!detail::finite_f32(m.yaw, 100.f) || !detail::finite_f32(m.speed, 500.f)) return false;
    out = m;
    return true;
}

inline void put_vehicle_appearance(Writer &w, const VehicleAppearancePacket &m) {
    w.u16(m.world_epoch);
    w.u8(m.peer_slot);
    w.u32(m.vehicle_id);
    w.u32(m.cosmetic_flags);
    w.u16(m.arcade_skin_id);
    for (uint8_t b : m.livery_sha256) w.u8(b);
    w.u32(m.body_rgba);
    w.u32(m.trim_rgba);
    w.u32(m.wheel_rgba);
}

inline bool get_vehicle_appearance(Reader &r, VehicleAppearancePacket &out) {
    VehicleAppearancePacket m;
    m.world_epoch = static_cast<uint16_t>(r.u16());
    m.peer_slot = static_cast<uint8_t>(r.u8());
    m.vehicle_id = r.u32();
    m.cosmetic_flags = r.u32();
    m.arcade_skin_id = static_cast<uint16_t>(r.u16());
    for (uint8_t &b : m.livery_sha256) b = static_cast<uint8_t>(r.u8());
    m.body_rgba = r.u32();
    m.trim_rgba = r.u32();
    m.wheel_rgba = r.u32();
    if (!r.ok || r.p != r.e || m.world_epoch == 0 || !detail::valid_slot(m.peer_slot)) return false;
    out = m;
    return true;
}

inline void put_eve_barrier(Writer &w, const EveBarrierPacket &m) {
    w.u32(m.proposal_id);
    w.u16(m.world_epoch);
    w.u32(static_cast<uint32_t>(m.eve_id));
    w.u32(static_cast<uint32_t>(m.event_seed >> 32));
    w.u32(static_cast<uint32_t>(m.event_seed & 0xFFFFFFFFu));
    w.u32(static_cast<uint32_t>(m.launch_utc_ms >> 32));
    w.u32(static_cast<uint32_t>(m.launch_utc_ms & 0xFFFFFFFFu));
    w.u8(static_cast<uint8_t>(m.action));
}

inline bool get_eve_barrier(Reader &r, EveBarrierPacket &out) {
    EveBarrierPacket m;
    m.proposal_id = r.u32();
    m.world_epoch = static_cast<uint16_t>(r.u16());
    m.eve_id = static_cast<int32_t>(r.u32());
    const uint64_t seed_hi = r.u32();
    const uint64_t seed_lo = r.u32();
    m.event_seed = (seed_hi << 32) | seed_lo;
    const uint64_t launch_hi = r.u32();
    const uint64_t launch_lo = r.u32();
    m.launch_utc_ms = (launch_hi << 32) | launch_lo;
    const uint32_t action = r.u8();
    if (!r.ok || r.p != r.e || m.world_epoch == 0 ||
        action > static_cast<uint32_t>(EveBarrierAction::Launch)) {
        return false;
    }
    m.action = static_cast<EveBarrierAction>(action);
    out = m;
    return true;
}

} // namespace netplay::v3
