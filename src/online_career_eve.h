#pragma once
// Online Co-op Career Eve Ready-Up Barrier, Paint/Cosmetics Busy-State, Cosmetics Validation,
// Gamertag Sanitization, Proximity Voice & Multi-Channel Chat, and Mid-Eve / Post-Eve Lifecycle
// (Milestone 1.4.3c: AC-41..AC-50, AC-52..AC-56, AC-59, INV-2, INV-3).

#include "netplay_protocol_v3.h"
#include "online_career_state.h"
#include "online_career_sync.h"

#include <array>
#include <atomic>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace online_career {

constexpr uint64_t kEveBarrierTimeoutMs = 30000;
constexpr uint64_t kModalAbortDeadlineMs = 500;
constexpr uint64_t kHomeUiDebounceMs = 350;
constexpr uint64_t kEveLaunchBaseBufferMs = 1500;
constexpr uint64_t kAiHandoffMaxMs = 3000;
constexpr uint64_t kReclaimWindowMs = 60000;
constexpr uint64_t kReclaimShimmerMs = 2000;
constexpr uint64_t kImpactCooldownMs = 150;
constexpr uint64_t kDnfTimeoutMs = 30000;
constexpr uint64_t kFlippedAutoResetMs = 5000;
constexpr float kVoiceProximityMaxDistM = 80.0f;
constexpr uint32_t kMaxBandwidthBytesPerSec = 50000;
constexpr size_t kMaxGamertagChars = 15;

// ---------------------------------------------------------------------------- Gamertag Sanitization (AC-56)

// Sanitizes a player gamertag to printable ASCII, strips '%', trims outer spaces,
// truncates to <= 15 chars (+ '\0'), and falls back to "Driver" if empty.
std::string sanitize_gamertag(std::string_view raw);

// ---------------------------------------------------------------------------- Cosmetics Unlock & Validation (AC-42, Grill #8)

// Default Arcade/Custom-Race vehicle skins unlock at Online Career rank <= 5 (or 1st Eve win).
bool is_arcade_skin_unlocked(const NativeCareerProfile &profile, uint32_t eve_wins = 0) noexcept;

// Roof-mounted Red Siren ("siren" node, purely visual) unlocks at Online Career rank <= 10
// (or Career completion: rank == 0).
bool is_red_siren_unlocked(const NativeCareerProfile &profile, bool career_completed = false) noexcept;

// Server-side validation of cosmetic_flags & arcade_skin_id before equip/broadcast.
// Rejects spoofed locked cosmetics or skins.
bool validate_appearance_equip(const NativeCareerProfile &profile,
                               uint32_t cosmetic_flags,
                               uint16_t arcade_skin_id,
                               uint32_t eve_wins,
                               bool career_completed,
                               std::string &out_reason);

// Cosmetic red siren is purely visual and NEVER triggers Wrangling/Detention/Gauntlet target rules.
constexpr bool red_siren_triggers_target_rules() noexcept { return false; }

// Lightweight 0-allocation visual-only red siren state per participant slot (0..127).
struct CosmeticSirenRegistry {
    std::array<bool, kMaxOnlineSlots> red_siren_visual{};
    void reset() noexcept { red_siren_visual.fill(false); }
    void set(uint32_t slot, bool on) noexcept {
        if (slot < kMaxOnlineSlots) red_siren_visual[slot] = on;
    }
    bool active(uint32_t slot) const noexcept {
        return slot < kMaxOnlineSlots && red_siren_visual[slot];
    }
};

inline CosmeticSirenRegistry &cosmetic_siren_registry() noexcept {
    static CosmeticSirenRegistry reg{};
    return reg;
}

// ---------------------------------------------------------------------------- UiRunLayout (0x00270C10) Abort Hook (INV-2, AC-47)

// Lock-free modal abort request flag checked by UiRunLayout (0x00270C10) / retail modal dialogs
// so BARRIER_CANCELLED closes all peers' yesno.lyt dialogs in <= 500 ms.
inline std::atomic<bool> &ui_layout_abort_flag() noexcept {
    static std::atomic<bool> flag{false};
    return flag;
}

inline void request_ui_layout_abort() noexcept {
    ui_layout_abort_flag().store(true, std::memory_order_release);
}

inline bool consume_ui_layout_abort() noexcept {
    return ui_layout_abort_flag().exchange(false, std::memory_order_acq_rel);
}

// ---------------------------------------------------------------------------- Hybrid Paint Sync & Busy-State Protection (AC-41..AC-45, INV-3)

enum class PeerBusyState : uint8_t {
    HomeBaseFreeRoam    = 0,
    HomeUiOpen          = 1,
    PaintShopClean      = 2,
    PaintShopDirty      = 3,
    AutoShopOrScrapyard = 4,
    ActiveRaceOrLoading = 5,
};

enum class ProposalPromptKind : uint8_t {
    None                     = 0,
    RetailYesNo              = 1,
    PaintThreeWay            = 2,
    AutoReplyBusyInShop      = 3,
    AutoReplyPeerBusyInEvent = 4,
};

enum class PaintThreeWayChoice : uint8_t {
    SaveAndJoin    = 0,
    DiscardAndJoin = 1,
    DeclineStay    = 2,
};

struct BusyStateDecision {
    ProposalPromptKind prompt = ProposalPromptKind::None;
    bool has_immediate_reply = false;
    netplay::v3::EveBarrierAction immediate_reply = netplay::v3::EveBarrierAction::Decline;
    std::string toast_text;
    uint32_t toast_duration_ms = 0;
};

BusyStateDecision evaluate_proposal_busy_state(PeerBusyState state);

class PaintShopSyncGuard {
public:
    void begin_session(uint16_t world_epoch, uint8_t peer_slot,
                       const netplay::v3::VehicleAppearancePacket &last_committed);

    void mark_layer_edited();
    bool in_paint_shop() const noexcept { return in_paint_shop_; }
    bool is_dirty() const noexcept { return dirty_; }
    uint32_t unsaved_layer_count() const noexcept { return unsaved_layers_; }
    bool suppress_upgrader_auto_warp() const noexcept { return suppress_upgrader_auto_warp_; }

    // Simulates abrupt kill / crash mid-Paint-Shop: transmits 0 partial packets (INV-3, AC-44).
    void abort_mid_session() noexcept;

    // Commits edited appearance on Paint Shop exit ONLY (INV-3). Validates cosmetics against profile.
    // Returns true and appends VehicleAppearancePacket to transmitted_packets() if valid.
    bool commit_and_exit(const NativeCareerProfile &profile,
                         uint32_t cosmetic_flags,
                         uint16_t arcade_skin_id,
                         const std::array<uint8_t, 32> &livery_sha256,
                         uint32_t body_rgba,
                         uint32_t trim_rgba,
                         uint32_t wheel_rgba,
                         uint32_t eve_wins,
                         bool career_completed,
                         std::string &out_error);

    void discard_and_exit() noexcept;

    // Incoming Eve proposal while in Paint Shop (AC-41, AC-42).
    ProposalPromptKind on_incoming_proposal(uint32_t proposal_id, uint64_t now_ms) noexcept;
    bool three_way_prompt_open() const noexcept { return three_way_open_; }

    // Resolves the 3-way prompt ("Save & Join" / "Discard & Join" / "Decline").
    // On SaveAndJoin, commits + emits VehicleAppearancePacket BEFORE returning Accept.
    netplay::v3::EveBarrierAction resolve_three_way(PaintThreeWayChoice choice,
                                                    const NativeCareerProfile &profile,
                                                    uint32_t cosmetic_flags,
                                                    uint16_t arcade_skin_id,
                                                    const std::array<uint8_t, 32> &livery_sha256,
                                                    uint32_t body_rgba,
                                                    uint32_t trim_rgba,
                                                    uint32_t wheel_rgba,
                                                    uint32_t eve_wins,
                                                    bool career_completed,
                                                    std::string &out_error);

    // 30 s timeout defaults to DeclineStay, preserving 100% of unsaved layers (AC-41).
    bool tick_timeout(uint64_t now_ms, netplay::v3::EveBarrierAction &out_action) noexcept;

    const netplay::v3::VehicleAppearancePacket &last_committed() const noexcept { return last_committed_; }
    const std::vector<netplay::v3::VehicleAppearancePacket> &transmitted_packets() const noexcept {
        return transmitted_;
    }
    void clear_transmitted() noexcept { transmitted_.clear(); }

private:
    bool in_paint_shop_ = false;
    bool dirty_ = false;
    uint32_t unsaved_layers_ = 0;
    uint16_t world_epoch_ = 1;
    uint8_t peer_slot_ = 0;
    bool suppress_upgrader_auto_warp_ = false;

    bool three_way_open_ = false;
    uint32_t active_proposal_id_ = 0;
    uint64_t prompt_opened_ms_ = 0;

    netplay::v3::VehicleAppearancePacket last_committed_{};
    std::vector<netplay::v3::VehicleAppearancePacket> transmitted_;
};

// Home UI proposal overlay with 350 ms debounce and exact prior-page restoration (AC-43, INV-2).
class HomeUiProposalGuard {
public:
    void set_active_page(std::string page_id) { active_page_ = std::move(page_id); }
    const std::string &active_page() const noexcept { return active_page_; }
    bool prompt_open() const noexcept { return prompt_open_; }

    void open_proposal(uint32_t proposal_id, uint64_t now_ms);

    // Returns false if ignored due to 350 ms debounce window.
    bool submit_choice(bool accept, uint64_t now_ms, netplay::v3::EveBarrierAction &out_action);

    // Aborts modal on BARRIER_CANCELLED / timeout and restores exact prior page in <= 500 ms.
    uint64_t abort_and_restore(uint64_t now_ms) noexcept;

private:
    std::string active_page_;
    std::string saved_prior_page_;
    bool prompt_open_ = false;
    uint32_t proposal_id_ = 0;
    uint64_t opened_ms_ = 0;
};

// ---------------------------------------------------------------------------- Seeded RNG Streams 3, 4, 6 (AC-46)

struct SeededEveRngStreams {
    uint64_t event_seed = 0;
    uint32_t stream3_ai = 0;       // RNG stream 3: AI
    uint32_t stream4_rules = 0;    // RNG stream 4: rules / chickens / setup
    uint32_t stream6_contact = 0;  // RNG stream 6: ground contact

    bool operator==(const SeededEveRngStreams &) const = default;
};

SeededEveRngStreams seed_rng_streams_3_4_6(uint64_t event_seed) noexcept;

// ---------------------------------------------------------------------------- Eve Ready-Up Barrier & Mid/Post-Eve Lifecycle (AC-46..AC-50, AC-52..AC-55)

struct EveProposalResult {
    bool accepted_lock = false;
    netplay::v3::EveBarrierAction reply_action = netplay::v3::EveBarrierAction::Propose;
    uint32_t proposal_id = 0;
    std::string reason;
};

struct EveBarrierLaunchInfo {
    uint32_t proposal_id = 0;
    int32_t eve_id = -1;
    uint16_t world_epoch = 1;
    uint64_t event_seed = 0;
    uint64_t launch_utc_ms = 0;
    bool skip_challenger_drive_to_start = true;
    SeededEveRngStreams rng_streams{};
};

struct EveBarrierTickResult {
    bool launched = false;
    bool cancelled = false;
    EveBarrierLaunchInfo launch{};
    uint64_t modal_close_elapsed_ms = 0;
    std::string cancel_reason;
};

struct MidEvePeerState {
    uint8_t slot = 0;
    std::string player_id;
    std::string gamertag;
    NetControlMode control = NetControlMode::Human;
    GhostPolicy ghost{};
    bool connected = true;
    bool paused_menu_open = false;
    uint64_t disconnected_at_ms = 0;
    uint64_t ai_handoff_elapsed_ms = 0;
    uint64_t reclaim_shimmer_until_ms = 0;
};

struct EveFinishEntry {
    std::string player_id;
    uint8_t place = 1;  // 1 = 1st, 2 = 2nd, ...
    int64_t cash_prize = 0;
    int32_t rank_gain = 0;  // positive gain reduces 0-based rank toward 0 (Champion)
    int32_t rep_gain = 0;
};

class EveBarrierCoordinator {
public:
    using ModalAbortFn = std::function<void(uint32_t proposal_id, uint64_t now_ms)>;

    void set_modal_abort_callback(ModalAbortFn cb) { modal_abort_cb_ = std::move(cb); }

    // Proposes an Eve under a single lock.
    // - Rejects simultaneous second proposal with PROPOSAL_SUPERSEDED (AC-48).
    // - Rejects Eve with eve_required_rank < campaign.host_unlock_rank with EVE_LOCKED (AC-50).
    EveProposalResult propose_eve(CoopCampaignState &campaign,
                                  uint8_t proposer_slot,
                                  int32_t eve_id,
                                  int32_t eve_required_rank,
                                  const std::vector<uint8_t> &connected_slots,
                                  uint64_t now_ms);

    // Records a peer's response (Accept, Decline, BusyInShop, PeerBusyInEvent).
    EveBarrierTickResult on_peer_response(CoopCampaignState &campaign,
                                          uint32_t proposal_id,
                                          uint8_t peer_slot,
                                          netplay::v3::EveBarrierAction action,
                                          uint32_t peer_rtt_ms,
                                          uint64_t now_ms);

    // Handles a peer disconnect mid-barrier (AC-49): cancels if quorum breaks (< 2 peers),
    // or launches immediately if all remaining connected peers have accepted.
    EveBarrierTickResult on_peer_disconnected(CoopCampaignState &campaign,
                                              uint8_t peer_slot,
                                              uint64_t now_ms);

    // Checks 30 s timeout (AC-47, INV-2).
    EveBarrierTickResult tick(CoopCampaignState &campaign, uint64_t now_ms);

    bool barrier_active() const noexcept { return active_; }
    uint32_t active_proposal_id() const noexcept { return active_proposal_id_; }
    uint32_t cancelled_broadcast_count() const noexcept { return cancelled_broadcasts_; }

    // Mid-Eve lifecycle (AC-53, AC-55):
    void init_mid_eve_peers(const std::vector<CoopPeer> &peers);
    bool on_peer_pause_menu(uint8_t slot, bool paused) noexcept;  // Never pauses other peers (AC-55)
    bool any_other_peer_paused_by_local() const noexcept { return false; }
    bool on_peer_quit_mid_eve(uint8_t slot, uint64_t now_ms) noexcept;
    bool on_peer_disconnect_mid_eve(uint8_t slot, uint64_t now_ms) noexcept;
    bool on_peer_reconnect_mid_eve(const std::string &player_id, uint64_t now_ms) noexcept;
    void tick_mid_eve(uint64_t now_ms) noexcept;
    const MidEvePeerState *mid_eve_peer(uint8_t slot) const noexcept;
    const MidEvePeerState *mid_eve_peer_by_id(const std::string &player_id) const noexcept;

    // Post-Eve payouts & return to Home Base (AC-52, AC-54):
    static void award_eve_finish(std::vector<NativeCareerProfile *> &profiles,
                                 const std::vector<EveFinishEntry> &standings);
    static void complete_eve_and_return_home(CoopCampaignState &campaign,
                                             std::vector<CoopPeer> &peers,
                                             bool &out_autosave_triggered);

private:
    EveBarrierTickResult cancel_barrier(CoopCampaignState &campaign, uint64_t now_ms, const std::string &reason);
    EveBarrierTickResult try_launch_if_unanimous(CoopCampaignState &campaign, uint64_t now_ms);

    bool active_ = false;
    uint32_t next_proposal_id_ = 1;
    uint32_t active_proposal_id_ = 0;
    int32_t active_eve_id_ = -1;
    uint64_t started_ms_ = 0;
    uint32_t max_rtt_ms_ = 0;
    std::vector<uint8_t> quorum_slots_;
    std::unordered_set<uint8_t> accepted_slots_;
    uint32_t cancelled_broadcasts_ = 0;
    ModalAbortFn modal_abort_cb_;

    std::vector<MidEvePeerState> mid_eve_peers_;
};

// ---------------------------------------------------------------------------- Co-op Balance Helpers (FR-4.5)

struct LoanerCarOption {
    bool enabled = false;
    uint32_t loaner_vehicle_id = 65;  // Default Top/Hornet
};

// Emergency Tow / Patch (40% hull repair): clamps damage down to at most 0.60f.
bool emergency_tow_and_patch(NativeOwnedCar &car) noexcept;

// Atomic peer cash gift: rejects <= 0 or insufficient funds (never goes negative from gifting).
bool transfer_peer_cash_gift(NativeCareerProfile &from, NativeCareerProfile &to, int64_t amount) noexcept;

// 150 ms impact cooldown + victim-authoritative hull damage sync.
class ImpactCooldownTracker {
public:
    bool try_apply_victim_damage(uint8_t attacker_slot, uint8_t victim_slot,
                                 float victim_auth_damage, uint64_t now_ms,
                                 float &victim_hull_damage);
    void reset() { last_hit_ms_.clear(); }

private:
    std::unordered_map<uint16_t, uint64_t> last_hit_ms_;
};

// 30 s DNF timer + 5 s flipped-car auto-reset.
struct DnfAndFlipTimer {
    bool first_finisher_recorded = false;
    uint64_t first_finish_ms = 0;
    bool flipped = false;
    uint64_t flipped_since_ms = 0;

    void on_first_finisher(uint64_t now_ms) noexcept;
    bool is_dnf_expired(uint64_t now_ms) const noexcept;
    uint64_t dnf_remaining_ms(uint64_t now_ms) const noexcept;

    bool update_flipped(bool is_upside_down, uint64_t now_ms) noexcept;
};

// ---------------------------------------------------------------------------- Proximity Voice & Multi-Channel Chat (AC-59)

enum class ChatChannel : uint8_t {
    Session   = 0,
    Proximity = 1,
    Global    = 2,
};

struct ChatMessage {
    std::string sender_id;
    std::string sender_name;
    ChatChannel channel = ChatChannel::Session;
    std::string text;
    uint64_t timestamp_ms = 0;
};

class CoopVoiceAndChatRouter {
public:
    // Computes 3D voice attenuation gain [0.0..1.0].
    // - Muted speaker -> 0.0f
    // - Active Eve -> 1.0f (Global voice)
    // - Home Base > 80 m -> 0.0f (culled)
    // - Home Base <= 80 m -> smooth distance attenuation
    float compute_voice_gain(const Vec3 &listener_pos, const Vec3 &speaker_pos,
                             bool in_active_eve, const std::string &speaker_id) const noexcept;

    bool should_forward_voice(const Vec3 &listener_pos, const Vec3 &speaker_pos,
                              bool in_active_eve, const std::string &speaker_id) const noexcept;

    void set_peer_muted(const std::string &player_id, bool muted);
    bool is_peer_muted(const std::string &player_id) const;

    // Multi-channel chat with flood rate-limiting (blocks 50 msg/s floods), mute enforcement,
    // and 80 m Home Base proximity filtering on ChatChannel::Proximity.
    bool deliver_chat(const std::string &sender_id,
                      const std::string &sender_name,
                      ChatChannel channel,
                      std::string_view text,
                      const Vec3 &sender_pos,
                      const Vec3 &listener_pos,
                      bool in_active_eve,
                      uint64_t now_ms,
                      ChatMessage &out_msg);

    uint64_t rate_limited_count() const noexcept { return rate_limited_count_; }
    uint64_t muted_dropped_count() const noexcept { return muted_dropped_count_; }

    // Estimates 4P aggregate downstream+upstream bytes/sec (30 Hz transforms + Opus voice).
    static uint32_t estimate_4p_bandwidth_bps(uint32_t active_voice_peers) noexcept;

private:
    struct RateBucket {
        double tokens = 5.0;
        uint64_t last_ms = 0;
    };
    std::unordered_set<std::string> muted_peers_;
    std::unordered_map<std::string, RateBucket> rate_buckets_;
    uint64_t rate_limited_count_ = 0;
    uint64_t muted_dropped_count_ = 0;
};

}  // namespace online_career
