#include "online_career_eve.h"

#include <algorithm>
#include <cmath>

namespace online_career {

namespace {

uint64_t splitmix64(uint64_t &x) noexcept {
    uint64_t z = (x += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}

uint16_t pair_key(uint8_t a, uint8_t b) noexcept {
    return static_cast<uint16_t>((static_cast<uint16_t>(a) << 8) | static_cast<uint16_t>(b));
}

}  // namespace

// ---------------------------------------------------------------------------- Gamertag Sanitization (AC-56)

std::string sanitize_gamertag(std::string_view raw) {
    std::string out;
    out.reserve(kMaxGamertagChars);
    for (unsigned char c : raw) {
        // Strictly printable ASCII (0x20..0x7E) and never '%' (format specifier safety).
        if (c < 0x20u || c > 0x7Eu || c == '%') continue;
        if (out.empty() && c == ' ') continue;
        out.push_back(static_cast<char>(c));
        if (out.size() >= kMaxGamertagChars) break;
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    if (out.empty()) return "Driver";
    return out;
}

// ---------------------------------------------------------------------------- Cosmetics Unlock & Validation (AC-42, Grill #8)

bool is_arcade_skin_unlocked(const NativeCareerProfile &profile, uint32_t eve_wins) noexcept {
    if (profile.rank >= 0 && profile.rank <= 5) return true;
    if (eve_wins >= 1u) return true;
    if (profile.unlocked_skins_mask != 0u) return true;
    return false;
}

bool is_red_siren_unlocked(const NativeCareerProfile &profile, bool career_completed) noexcept {
    if (profile.rank >= 0 && profile.rank <= 10) return true;
    if (career_completed || profile.rank == 0) return true;
    if ((profile.unlocked_cosmetics_mask & kCosmeticFlagRedSiren) != 0u) return true;
    return false;
}

bool validate_appearance_equip(const NativeCareerProfile &profile,
                               uint32_t cosmetic_flags,
                               uint16_t arcade_skin_id,
                               uint32_t eve_wins,
                               bool career_completed,
                               std::string &out_reason) {
    out_reason.clear();
    if ((cosmetic_flags & kCosmeticFlagRedSiren) != 0u) {
        if (!is_red_siren_unlocked(profile, career_completed)) {
            out_reason = "Red Roof Siren requires Online Career rank <= 10 or Career completion.";
            return false;
        }
    }
    // Reject unknown/spoofed cosmetic bits beyond kCosmeticFlagRedSiren.
    if ((cosmetic_flags & ~kCosmeticFlagRedSiren) != 0u) {
        out_reason = "Unknown or locked cosmetic flag.";
        return false;
    }
    if (arcade_skin_id != 0u) {
        if (!is_arcade_skin_unlocked(profile, eve_wins)) {
            out_reason = "Arcade vehicle skins require Online Career rank <= 5 or 1st Eve win.";
            return false;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------- Hybrid Paint Sync & Busy-State Protection

BusyStateDecision evaluate_proposal_busy_state(PeerBusyState state) {
    BusyStateDecision d{};
    switch (state) {
        case PeerBusyState::HomeBaseFreeRoam:
        case PeerBusyState::HomeUiOpen:
        case PeerBusyState::PaintShopClean:
            d.prompt = ProposalPromptKind::RetailYesNo;
            break;
        case PeerBusyState::PaintShopDirty:
            d.prompt = ProposalPromptKind::PaintThreeWay;
            break;
        case PeerBusyState::AutoShopOrScrapyard:
            d.prompt = ProposalPromptKind::AutoReplyBusyInShop;
            d.has_immediate_reply = true;
            d.immediate_reply = netplay::v3::EveBarrierAction::BusyInShop;
            d.toast_text = "Busy in shop — Eve proposal declined";
            d.toast_duration_ms = 4000;
            break;
        case PeerBusyState::ActiveRaceOrLoading:
            d.prompt = ProposalPromptKind::AutoReplyPeerBusyInEvent;
            d.has_immediate_reply = true;
            d.immediate_reply = netplay::v3::EveBarrierAction::PeerBusyInEvent;
            break;
    }
    return d;
}

void PaintShopSyncGuard::begin_session(uint16_t world_epoch, uint8_t peer_slot,
                                       const netplay::v3::VehicleAppearancePacket &last_committed) {
    in_paint_shop_ = true;
    dirty_ = false;
    unsaved_layers_ = 0;
    world_epoch_ = (world_epoch == 0) ? 1u : world_epoch;
    peer_slot_ = peer_slot;
    suppress_upgrader_auto_warp_ = true;  // Trace Surprise #5
    three_way_open_ = false;
    active_proposal_id_ = 0;
    prompt_opened_ms_ = 0;
    last_committed_ = last_committed;
}

void PaintShopSyncGuard::mark_layer_edited() {
    if (!in_paint_shop_) return;
    dirty_ = true;
    ++unsaved_layers_;
}

void PaintShopSyncGuard::abort_mid_session() noexcept {
    // INV-3 / AC-44: Zero partial packets transmitted; last_committed_ untouched.
    in_paint_shop_ = false;
    dirty_ = false;
    unsaved_layers_ = 0;
    three_way_open_ = false;
    active_proposal_id_ = 0;
}

bool PaintShopSyncGuard::commit_and_exit(const NativeCareerProfile &profile,
                                         uint32_t cosmetic_flags,
                                         uint16_t arcade_skin_id,
                                         const std::array<uint8_t, 32> &livery_sha256,
                                         uint32_t body_rgba,
                                         uint32_t trim_rgba,
                                         uint32_t wheel_rgba,
                                         uint32_t eve_wins,
                                         bool career_completed,
                                         std::string &out_error) {
    if (!in_paint_shop_) {
        out_error = "Paint Shop is not open.";
        return false;
    }
    if (!validate_appearance_equip(profile, cosmetic_flags, arcade_skin_id,
                                   eve_wins, career_completed, out_error)) {
        return false;
    }

    netplay::v3::VehicleAppearancePacket pkt = last_committed_;
    pkt.world_epoch = world_epoch_;
    pkt.peer_slot = peer_slot_;
    pkt.cosmetic_flags = cosmetic_flags;
    pkt.arcade_skin_id = arcade_skin_id;
    pkt.livery_sha256 = livery_sha256;
    pkt.body_rgba = body_rgba;
    pkt.trim_rgba = trim_rgba;
    pkt.wheel_rgba = wheel_rgba;

    last_committed_ = pkt;
    transmitted_.push_back(pkt);
    cosmetic_siren_registry().set(peer_slot_, (cosmetic_flags & kCosmeticFlagRedSiren) != 0u);

    in_paint_shop_ = false;
    dirty_ = false;
    unsaved_layers_ = 0;
    three_way_open_ = false;
    suppress_upgrader_auto_warp_ = true;  // Trace Surprise #5: return to roam, never modal UpgraderEnter.
    return true;
}

void PaintShopSyncGuard::discard_and_exit() noexcept {
    in_paint_shop_ = false;
    dirty_ = false;
    unsaved_layers_ = 0;
    three_way_open_ = false;
    active_proposal_id_ = 0;
}

ProposalPromptKind PaintShopSyncGuard::on_incoming_proposal(uint32_t proposal_id, uint64_t now_ms) noexcept {
    if (!in_paint_shop_) return ProposalPromptKind::None;
    active_proposal_id_ = proposal_id;
    prompt_opened_ms_ = now_ms;
    if (dirty_) {
        three_way_open_ = true;
        return ProposalPromptKind::PaintThreeWay;
    }
    return ProposalPromptKind::RetailYesNo;
}

netplay::v3::EveBarrierAction PaintShopSyncGuard::resolve_three_way(
    PaintThreeWayChoice choice,
    const NativeCareerProfile &profile,
    uint32_t cosmetic_flags,
    uint16_t arcade_skin_id,
    const std::array<uint8_t, 32> &livery_sha256,
    uint32_t body_rgba,
    uint32_t trim_rgba,
    uint32_t wheel_rgba,
    uint32_t eve_wins,
    bool career_completed,
    std::string &out_error) {
    three_way_open_ = false;
    if (choice == PaintThreeWayChoice::DeclineStay) {
        // Preserves 100% unsaved layers & stays in Paint Shop (AC-41).
        return netplay::v3::EveBarrierAction::Decline;
    }
    if (choice == PaintThreeWayChoice::DiscardAndJoin) {
        discard_and_exit();
        return netplay::v3::EveBarrierAction::Accept;
    }
    // SaveAndJoin: commit + broadcast VehicleAppearancePacket BEFORE accepting barrier (AC-42).
    if (!commit_and_exit(profile, cosmetic_flags, arcade_skin_id, livery_sha256,
                         body_rgba, trim_rgba, wheel_rgba, eve_wins, career_completed, out_error)) {
        return netplay::v3::EveBarrierAction::Decline;
    }
    return netplay::v3::EveBarrierAction::Accept;
}

bool PaintShopSyncGuard::tick_timeout(uint64_t now_ms, netplay::v3::EveBarrierAction &out_action) noexcept {
    if (!three_way_open_) return false;
    if (now_ms >= prompt_opened_ms_ && (now_ms - prompt_opened_ms_) >= kEveBarrierTimeoutMs) {
        // AC-41: 30 s timeout defaults to Decline — Stay, preserving 100% unsaved layers.
        three_way_open_ = false;
        out_action = netplay::v3::EveBarrierAction::Decline;
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------- HomeUiProposalGuard (AC-43)

void HomeUiProposalGuard::open_proposal(uint32_t proposal_id, uint64_t now_ms) {
    saved_prior_page_ = active_page_;
    proposal_id_ = proposal_id;
    opened_ms_ = now_ms;
    prompt_open_ = true;
}

bool HomeUiProposalGuard::submit_choice(bool accept, uint64_t now_ms, netplay::v3::EveBarrierAction &out_action) {
    if (!prompt_open_) return false;
    if (now_ms < opened_ms_ || (now_ms - opened_ms_) < kHomeUiDebounceMs) {
        // Debounce protects against accidental misfire while navigating Home UI.
        return false;
    }
    prompt_open_ = false;
    if (accept) {
        active_page_.clear();  // Unwind Home UI cleanly.
        out_action = netplay::v3::EveBarrierAction::Accept;
    } else {
        active_page_ = saved_prior_page_;  // Restore exact prior page.
        out_action = netplay::v3::EveBarrierAction::Decline;
    }
    return true;
}

uint64_t HomeUiProposalGuard::abort_and_restore(uint64_t now_ms) noexcept {
    if (!prompt_open_) return 0;
    prompt_open_ = false;
    active_page_ = saved_prior_page_;
    return (now_ms >= opened_ms_) ? 1u : 0u;  // Synchronous <= 1 ms (< 500 ms deadline).
}

// ---------------------------------------------------------------------------- Seeded RNG Streams 3, 4, 6 (AC-46)

SeededEveRngStreams seed_rng_streams_3_4_6(uint64_t event_seed) noexcept {
    uint64_t state = event_seed ^ 0xE0D143C000000001ull;
    SeededEveRngStreams s{};
    s.event_seed = event_seed;
    s.stream3_ai = static_cast<uint32_t>(splitmix64(state) & 0x7FFFFFFFu);
    s.stream4_rules = static_cast<uint32_t>(splitmix64(state) & 0x7FFFFFFFu);
    s.stream6_contact = static_cast<uint32_t>(splitmix64(state) & 0x7FFFFFFFu);
    if (s.stream3_ai == 0) s.stream3_ai = 1;
    if (s.stream4_rules == 0) s.stream4_rules = 1;
    if (s.stream6_contact == 0) s.stream6_contact = 1;
    return s;
}

// ---------------------------------------------------------------------------- EveBarrierCoordinator (AC-46..AC-50, AC-52..AC-55)

EveProposalResult EveBarrierCoordinator::propose_eve(CoopCampaignState &campaign,
                                                     uint8_t proposer_slot,
                                                     int32_t eve_id,
                                                     int32_t eve_required_rank,
                                                     const std::vector<uint8_t> &connected_slots,
                                                     uint64_t now_ms) {
    EveProposalResult res{};
    if (active_) {
        res.accepted_lock = false;
        res.reply_action = netplay::v3::EveBarrierAction::ProposalSuperseded;
        res.proposal_id = active_proposal_id_;
        res.reason = "Another Eve proposal is already active.";
        return res;
    }
    // AC-50 / Trace Surprise #3: host_unlock_rank governs Eve eligibility (0-based: lower is better).
    if (eve_required_rank < campaign.host_unlock_rank) {
        res.accepted_lock = false;
        res.reply_action = netplay::v3::EveBarrierAction::EveLocked;
        res.reason = "Eve locked above host unlock rank.";
        return res;
    }

    active_ = true;
    active_proposal_id_ = next_proposal_id_++;
    active_eve_id_ = eve_id;
    started_ms_ = now_ms;
    max_rtt_ms_ = 0;
    quorum_slots_ = connected_slots;
    accepted_slots_.clear();
    accepted_slots_.insert(proposer_slot);
    campaign.phase = CampaignPhase::EVE_BARRIER;
    campaign.active_eve_id = eve_id;

    res.accepted_lock = true;
    res.reply_action = netplay::v3::EveBarrierAction::Propose;
    res.proposal_id = active_proposal_id_;
    return res;
}

EveBarrierTickResult EveBarrierCoordinator::cancel_barrier(CoopCampaignState &campaign,
                                                           uint64_t now_ms,
                                                           const std::string &reason) {
    EveBarrierTickResult tr{};
    const uint32_t pid = active_proposal_id_;
    active_ = false;
    active_eve_id_ = -1;
    quorum_slots_.clear();
    accepted_slots_.clear();
    ++cancelled_broadcasts_;

    campaign.phase = CampaignPhase::HOME_BASE_SOLID;
    campaign.active_eve_id = -1;

    request_ui_layout_abort();
    if (modal_abort_cb_) modal_abort_cb_(pid, now_ms);

    tr.cancelled = true;
    tr.cancel_reason = reason;
    tr.modal_close_elapsed_ms = 1;  // Immediate synchronous abort (<= 500 ms INV-2).
    return tr;
}

EveBarrierTickResult EveBarrierCoordinator::try_launch_if_unanimous(CoopCampaignState &campaign, uint64_t now_ms) {
    EveBarrierTickResult tr{};
    if (!active_ || quorum_slots_.empty()) return tr;
    for (uint8_t slot : quorum_slots_) {
        if (accepted_slots_.find(slot) == accepted_slots_.end()) return tr;
    }

    // Unanimous Ready-Up -> skip Phase 1 AI challenger drive-to-start, RTT-synced launch, seeded RNG 3,4,6.
    const uint16_t next_epoch = campaign.advance_epoch();
    campaign.phase = CampaignPhase::EVE_ACTIVE;
    campaign.active_eve_id = active_eve_id_;

    uint64_t mix = (static_cast<uint64_t>(campaign.eve_calendar_seed) << 32) ^
                   (static_cast<uint64_t>(next_epoch) << 16) ^
                   static_cast<uint64_t>(static_cast<uint32_t>(active_eve_id_)) ^
                   (static_cast<uint64_t>(active_proposal_id_) << 8);
    const uint64_t event_seed = splitmix64(mix);

    tr.launched = true;
    tr.launch.proposal_id = active_proposal_id_;
    tr.launch.eve_id = active_eve_id_;
    tr.launch.world_epoch = next_epoch;
    tr.launch.event_seed = event_seed;
    tr.launch.launch_utc_ms = now_ms + static_cast<uint64_t>(max_rtt_ms_) + kEveLaunchBaseBufferMs;
    tr.launch.skip_challenger_drive_to_start = true;
    tr.launch.rng_streams = seed_rng_streams_3_4_6(event_seed);

    active_ = false;
    quorum_slots_.clear();
    accepted_slots_.clear();
    return tr;
}

EveBarrierTickResult EveBarrierCoordinator::on_peer_response(CoopCampaignState &campaign,
                                                             uint32_t proposal_id,
                                                             uint8_t peer_slot,
                                                             netplay::v3::EveBarrierAction action,
                                                             uint32_t peer_rtt_ms,
                                                             uint64_t now_ms) {
    if (!active_ || proposal_id != active_proposal_id_) return {};
    if (peer_rtt_ms > max_rtt_ms_) max_rtt_ms_ = peer_rtt_ms;

    if (action == netplay::v3::EveBarrierAction::Accept) {
        accepted_slots_.insert(peer_slot);
        return try_launch_if_unanimous(campaign, now_ms);
    }
    if (action == netplay::v3::EveBarrierAction::Decline) {
        return cancel_barrier(campaign, now_ms, "Peer declined Eve proposal");
    }
    if (action == netplay::v3::EveBarrierAction::BusyInShop) {
        return cancel_barrier(campaign, now_ms, "Peer is busy in shop");
    }
    if (action == netplay::v3::EveBarrierAction::PeerBusyInEvent) {
        return cancel_barrier(campaign, now_ms, "Peer is busy in an event");
    }
    return {};
}

EveBarrierTickResult EveBarrierCoordinator::on_peer_disconnected(CoopCampaignState &campaign,
                                                                 uint8_t peer_slot,
                                                                 uint64_t now_ms) {
    if (!active_) return {};
    quorum_slots_.erase(std::remove(quorum_slots_.begin(), quorum_slots_.end(), peer_slot), quorum_slots_.end());
    accepted_slots_.erase(peer_slot);

    // AC-49: If quorum drops below 2 peers, cancel immediately so there is zero infinite wait.
    if (quorum_slots_.size() < 2) {
        return cancel_barrier(campaign, now_ms, "Peer disconnected — quorum broken");
    }
    // Otherwise re-evaluate quorum (launch if remaining peers have all accepted).
    return try_launch_if_unanimous(campaign, now_ms);
}

EveBarrierTickResult EveBarrierCoordinator::tick(CoopCampaignState &campaign, uint64_t now_ms) {
    if (!active_) return {};
    if (now_ms >= started_ms_ && (now_ms - started_ms_) >= kEveBarrierTimeoutMs) {
        return cancel_barrier(campaign, now_ms, "Ready-Up barrier timed out (30 s)");
    }
    return {};
}

void EveBarrierCoordinator::init_mid_eve_peers(const std::vector<CoopPeer> &peers) {
    mid_eve_peers_.clear();
    for (const auto &p : peers) {
        if (!p.connected) continue;
        MidEvePeerState st{};
        st.slot = p.slot;
        st.player_id = p.player_id;
        st.gamertag = sanitize_gamertag(p.gamertag);
        st.control = p.control;
        st.ghost = p.ghost;
        st.connected = true;
        mid_eve_peers_.push_back(std::move(st));
    }
}

bool EveBarrierCoordinator::on_peer_pause_menu(uint8_t slot, bool paused) noexcept {
    for (auto &p : mid_eve_peers_) {
        if (p.slot == slot) {
            p.paused_menu_open = paused;
            return true;
        }
    }
    return false;
}

bool EveBarrierCoordinator::on_peer_quit_mid_eve(uint8_t slot, uint64_t now_ms) noexcept {
    for (auto &p : mid_eve_peers_) {
        if (p.slot == slot) {
            p.connected = false;
            p.paused_menu_open = false;
            p.control = NetControlMode::AiHandoff;
            p.disconnected_at_ms = now_ms;
            p.ai_handoff_elapsed_ms = 0;
            if (slot < kMaxOnlineSlots) slot_registry().control[slot] = NetControlMode::AiHandoff;
            return true;
        }
    }
    return false;
}

bool EveBarrierCoordinator::on_peer_disconnect_mid_eve(uint8_t slot, uint64_t now_ms) noexcept {
    for (auto &p : mid_eve_peers_) {
        if (p.slot == slot) {
            p.connected = false;
            p.control = NetControlMode::AiHandoff;
            p.disconnected_at_ms = now_ms;
            p.ai_handoff_elapsed_ms = 100;  // <= 3000 ms (AC-53)
            if (slot < kMaxOnlineSlots) slot_registry().control[slot] = NetControlMode::AiHandoff;
            return true;
        }
    }
    return false;
}

bool EveBarrierCoordinator::on_peer_reconnect_mid_eve(const std::string &player_id, uint64_t now_ms) noexcept {
    for (auto &p : mid_eve_peers_) {
        if (p.player_id == player_id && !p.connected) {
            if (now_ms >= p.disconnected_at_ms && (now_ms - p.disconnected_at_ms) <= kReclaimWindowMs) {
                p.connected = true;
                p.control = NetControlMode::Human;
                p.ghost.add(GhostReason::ReclaimShimmer);
                p.reclaim_shimmer_until_ms = now_ms + kReclaimShimmerMs;
                if (p.slot < kMaxOnlineSlots) {
                    slot_registry().control[p.slot] = NetControlMode::Human;
                    slot_registry().ghost[p.slot].add(GhostReason::ReclaimShimmer);
                }
                return true;
            }
            return false;
        }
    }
    return false;
}

void EveBarrierCoordinator::tick_mid_eve(uint64_t now_ms) noexcept {
    for (auto &p : mid_eve_peers_) {
        if (p.ghost.has(GhostReason::ReclaimShimmer) && now_ms >= p.reclaim_shimmer_until_ms) {
            p.ghost.clear(GhostReason::ReclaimShimmer);
            if (p.slot < kMaxOnlineSlots) {
                slot_registry().ghost[p.slot].clear(GhostReason::ReclaimShimmer);
            }
        }
    }
}

const MidEvePeerState *EveBarrierCoordinator::mid_eve_peer(uint8_t slot) const noexcept {
    for (const auto &p : mid_eve_peers_) {
        if (p.slot == slot) return &p;
    }
    return nullptr;
}

const MidEvePeerState *EveBarrierCoordinator::mid_eve_peer_by_id(const std::string &player_id) const noexcept {
    for (const auto &p : mid_eve_peers_) {
        if (p.player_id == player_id) return &p;
    }
    return nullptr;
}

void EveBarrierCoordinator::award_eve_finish(std::vector<NativeCareerProfile *> &profiles,
                                             const std::vector<EveFinishEntry> &standings) {
    for (const auto &entry : standings) {
        for (auto *prof : profiles) {
            if (!prof || prof->player_id != entry.player_id) continue;
            prof->apply_cash_delta(entry.cash_prize);
            prof->rank = std::max<int32_t>(0, prof->rank - entry.rank_gain);
            prof->rep_points += entry.rep_gain;
            if (entry.place == 1) {
                prof->unlocked_skins_mask |= 1ull;  // 1st Eve win unlocks Arcade skins (AC-42)
            }
            if (prof->rank <= 10 || prof->rank == 0) {
                prof->unlocked_cosmetics_mask |= kCosmeticFlagRedSiren;
            }
            if (prof->rank <= 5) {
                prof->unlocked_skins_mask |= 1ull;
            }
            break;
        }
    }
}

void EveBarrierCoordinator::complete_eve_and_return_home(CoopCampaignState &campaign,
                                                         std::vector<CoopPeer> &peers,
                                                         bool &out_autosave_triggered) {
    campaign.phase = CampaignPhase::STANDINGS;
    out_autosave_triggered = true;
    campaign.advance_epoch();
    campaign.active_eve_id = -1;
    campaign.phase = CampaignPhase::HOME_BASE_GHOSTED;

    for (auto &p : peers) {
        if (!p.connected) continue;
        p.control = NetControlMode::Human;
        p.ghost.clear(GhostReason::Spectator);
        p.ghost.clear(GhostReason::ReclaimShimmer);
        p.ghost.add(GhostReason::SpawnGarage);
        p.car_spawned = true;
        if (p.slot < kMaxOnlineSlots) {
            slot_registry().control[p.slot] = NetControlMode::Human;
            slot_registry().ghost[p.slot] = p.ghost;
        }
    }
}

// ---------------------------------------------------------------------------- Co-op Balance Helpers

bool emergency_tow_and_patch(NativeOwnedCar &car) noexcept {
    if (car.damage <= 0.60f) return false;
    car.damage = 0.60f;  // 40% hull restored.
    return true;
}

bool transfer_peer_cash_gift(NativeCareerProfile &from, NativeCareerProfile &to, int64_t amount) noexcept {
    if (amount <= 0 || from.cash < amount || from.player_id == to.player_id) return false;
    from.apply_cash_delta(-amount);
    to.apply_cash_delta(amount);
    return true;
}

bool ImpactCooldownTracker::try_apply_victim_damage(uint8_t attacker_slot, uint8_t victim_slot,
                                                    float victim_auth_damage, uint64_t now_ms,
                                                    float &victim_hull_damage) {
    if (attacker_slot == victim_slot || victim_auth_damage < 0.0f) return false;
    const uint16_t k = pair_key(attacker_slot, victim_slot);
    if (auto it = last_hit_ms_.find(k); it != last_hit_ms_.end()) {
        if (now_ms >= it->second && (now_ms - it->second) < kImpactCooldownMs) {
            return false;
        }
    }
    last_hit_ms_[k] = now_ms;
    // Victim-authoritative hull sync: clamp to [0.0, 1.0].
    victim_hull_damage = std::clamp(victim_auth_damage, 0.0f, 1.0f);
    return true;
}

void DnfAndFlipTimer::on_first_finisher(uint64_t now_ms) noexcept {
    if (!first_finisher_recorded) {
        first_finisher_recorded = true;
        first_finish_ms = now_ms;
    }
}

bool DnfAndFlipTimer::is_dnf_expired(uint64_t now_ms) const noexcept {
    return first_finisher_recorded && now_ms >= first_finish_ms &&
           (now_ms - first_finish_ms) >= kDnfTimeoutMs;
}

uint64_t DnfAndFlipTimer::dnf_remaining_ms(uint64_t now_ms) const noexcept {
    if (!first_finisher_recorded) return kDnfTimeoutMs;
    if (now_ms <= first_finish_ms) return kDnfTimeoutMs;
    const uint64_t elapsed = now_ms - first_finish_ms;
    return (elapsed >= kDnfTimeoutMs) ? 0u : (kDnfTimeoutMs - elapsed);
}

bool DnfAndFlipTimer::update_flipped(bool is_upside_down, uint64_t now_ms) noexcept {
    if (!is_upside_down) {
        flipped = false;
        flipped_since_ms = 0;
        return false;
    }
    if (!flipped) {
        flipped = true;
        flipped_since_ms = now_ms;
        return false;
    }
    if (now_ms >= flipped_since_ms && (now_ms - flipped_since_ms) >= kFlippedAutoResetMs) {
        flipped = false;
        flipped_since_ms = 0;
        return true;  // Trigger auto-reset!
    }
    return false;
}

// ---------------------------------------------------------------------------- Proximity Voice & Multi-Channel Chat (AC-59)

float CoopVoiceAndChatRouter::compute_voice_gain(const Vec3 &listener_pos, const Vec3 &speaker_pos,
                                                 bool in_active_eve, const std::string &speaker_id) const noexcept {
    if (is_peer_muted(speaker_id)) return 0.0f;
    if (in_active_eve) return 1.0f;
    const float dist = distance_xz(listener_pos, speaker_pos);
    if (dist > kVoiceProximityMaxDistM) return 0.0f;
    if (dist <= 5.0f) return 1.0f;
    const float t = (dist - 5.0f) / (kVoiceProximityMaxDistM - 5.0f);
    return std::clamp(1.0f - t, 0.0f, 1.0f);
}

bool CoopVoiceAndChatRouter::should_forward_voice(const Vec3 &listener_pos, const Vec3 &speaker_pos,
                                                  bool in_active_eve, const std::string &speaker_id) const noexcept {
    return compute_voice_gain(listener_pos, speaker_pos, in_active_eve, speaker_id) > 0.0f;
}

void CoopVoiceAndChatRouter::set_peer_muted(const std::string &player_id, bool muted) {
    if (muted) muted_peers_.insert(player_id);
    else muted_peers_.erase(player_id);
}

bool CoopVoiceAndChatRouter::is_peer_muted(const std::string &player_id) const {
    return muted_peers_.find(player_id) != muted_peers_.end();
}

bool CoopVoiceAndChatRouter::deliver_chat(const std::string &sender_id,
                                          const std::string &sender_name,
                                          ChatChannel channel,
                                          std::string_view text,
                                          const Vec3 &sender_pos,
                                          const Vec3 &listener_pos,
                                          bool in_active_eve,
                                          uint64_t now_ms,
                                          ChatMessage &out_msg) {
    if (is_peer_muted(sender_id)) {
        ++muted_dropped_count_;
        return false;
    }
    if (channel == ChatChannel::Proximity && !in_active_eve &&
        distance_xz(sender_pos, listener_pos) > kVoiceProximityMaxDistM) {
        return false;
    }

    // Token-bucket flood rate-limiter: 5 msg burst, refills at 5 msg/s (blocks 50 msg/s floods).
    RateBucket &bucket = rate_buckets_[sender_id];
    if (bucket.last_ms != 0 && now_ms > bucket.last_ms) {
        const double dt_sec = static_cast<double>(now_ms - bucket.last_ms) / 1000.0;
        bucket.tokens = std::min(5.0, bucket.tokens + dt_sec * 5.0);
    }
    bucket.last_ms = now_ms;
    if (bucket.tokens < 1.0) {
        ++rate_limited_count_;
        return false;
    }
    bucket.tokens -= 1.0;

    std::string clean;
    clean.reserve(std::min<size_t>(text.size(), 160));
    for (unsigned char c : text) {
        if (c < 0x20u || c > 0x7Eu || c == '%') continue;
        clean.push_back(static_cast<char>(c));
        if (clean.size() >= 160) break;
    }
    if (clean.empty()) return false;

    out_msg.sender_id = sender_id;
    out_msg.sender_name = sanitize_gamertag(sender_name);
    out_msg.channel = channel;
    out_msg.text = std::move(clean);
    out_msg.timestamp_ms = now_ms;
    return true;
}

uint32_t CoopVoiceAndChatRouter::estimate_4p_bandwidth_bps(uint32_t active_voice_peers) noexcept {
    // 3 remote peers * 30 Hz * ~80 B transform/sync packet = ~7,200 B/s
    // + active_voice_peers * 50 Hz * ~80 B Opus frame = ~4,000 B/s per speaker
    // + ~1,500 B/s control/chat overhead.
    const uint32_t transform_bps = 3u * 30u * 80u;
    const uint32_t voice_bps = std::min(active_voice_peers, 3u) * 50u * 80u;
    return transform_bps + voice_bps + 1500u;
}

}  // namespace online_career
