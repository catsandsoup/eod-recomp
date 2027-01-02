#include "netplay_safety.h"
#include <cstdio>

namespace netplay::safety {

PacketAuditResult validate_v3_packet(uint8_t kind, const uint8_t *data, size_t len) {
    PacketAuditResult res{};
    res.kind = kind;
    if (kind < v3::kV3KindMin || kind > v3::kV3KindMax) {
        res.plain_reason = "Ignored unrecognized online packet.";
        return res;
    }
    if (!data && len > 0) {
        res.plain_reason = "Received null online packet buffer.";
        return res;
    }
    if (len > 4096) {
        res.plain_reason = "Dropped oversized online packet (>4 KB).";
        return res;
    }

    Reader r{data, len};
    bool decoded = false;
    switch (kind) {
        case v3::K_MOD_MANIFEST:     { v3::ModManifestMessage p{}; decoded = v3::get_mod_manifest(r, p); break; }
        case v3::K_MOD_OFFER:        { v3::ModOfferMessage p{}; decoded = v3::get_mod_offer(r, p); break; }
        case v3::K_MOD_REQUEST:      { v3::ModRequestMessage p{}; decoded = v3::get_mod_request(r, p); break; }
        case v3::K_MOD_CHUNK:        { v3::ModChunkMessage p{}; decoded = v3::get_mod_chunk(r, p); break; }
        case v3::K_MOD_STATUS:       { v3::ModStatusMessage p{}; decoded = v3::get_mod_status(r, p); break; }
        case v3::K_PRESET_SYNC:      { v3::CustomPresetMessage p{}; decoded = v3::get_custom_preset(r, p); break; }
        case v3::K_PRESET_ACK:       { v3::PresetAckMessage p{}; decoded = v3::get_preset_ack(r, p); break; }
        case v3::K_CONTENT_FALLBACK: { v3::ContentFallbackMessage p{}; decoded = v3::get_content_fallback(r, p); break; }
        case v3::K_IMPACT_BILATERAL: { v3::BilateralImpactPacket p{}; decoded = v3::get_bilateral_impact(r, p); break; }
        case v3::K_DAMAGE_SYNC:      { v3::DamageSyncMessage p{}; decoded = v3::get_damage_sync(r, p); break; }
        case v3::K_KILL_CREDIT:      { v3::KillCreditMessage p{}; decoded = v3::get_kill_credit(r, p); break; }
        case v3::K_CHICKEN_RECONCILE:{ v3::ChickenReconcilePacket p{}; decoded = v3::get_chicken_reconcile(r, p); break; }
        case v3::K_CAR_SWAP_SYNC:    { v3::CarSwapSyncMessage p{}; decoded = v3::get_car_swap_sync(r, p); break; }
        case v3::K_TRAILER_STATE:    { v3::TrailerSyncPacket p{}; decoded = v3::get_trailer_state(r, p); break; }
        case v3::K_CHAIN_STATE:      { v3::ChainSyncPacket p{}; decoded = v3::get_chain_state(r, p); break; }
        case v3::K_ROLE_ASSIGN:      { v3::RoleAssignMessage p{}; decoded = v3::get_role_assign(r, p); break; }
        case v3::K_MODE_OBJECTIVE:   { v3::ModeObjectivePacket p{}; decoded = v3::get_mode_objective(r, p); break; }
        case v3::K_RACE_PROGRESS:    { v3::RaceProgressMessage p{}; decoded = v3::get_race_progress(r, p); break; }
        case v3::K_FIESTA_MODIFIER:  { v3::FiestaModifierPacket p{}; decoded = v3::get_fiesta_modifier(r, p); break; }
        case v3::K_LIVE_TRAITS:      { v3::LiveTraitsMessage p{}; decoded = v3::get_live_traits(r, p); break; }
        case v3::K_LOBBY_V3:         { v3::LobbyV3Message p{}; decoded = v3::get_lobby_v3(r, p); break; }
        case v3::K_SPLIT_JOIN_P2:    { v3::SplitJoinP2Packet p{}; decoded = v3::get_split_join_p2(r, p); break; }
        case v3::K_SPLIT_JOIN_P2_ACK:{ v3::SplitJoinP2Packet p{}; decoded = v3::get_split_join_p2(r, p); break; }
        case v3::K_EVENT_PHASE:      { v3::EventPhasePacket p{}; decoded = v3::get_event_phase(r, p); break; }
        case v3::K_EVENT_PHASE_ACK:  { v3::EventPhaseAckMessage p{}; decoded = v3::get_event_phase_ack(r, p); break; }
        case v3::K_SCOREBOARD_V3:    { v3::ScoreboardV3Message p{}; decoded = v3::get_scoreboard_v3(r, p); break; }
        case v3::K_SPECTATE_SYNC:    { v3::SpectateSyncMessage p{}; decoded = v3::get_spectate_sync(r, p); break; }
        case v3::K_SESSION_ABORT:    { v3::SessionAbortMessage p{}; decoded = v3::get_session_abort(r, p); break; }
        case v3::K_ONLINE_HOMEBASE_SYNC: { v3::OnlineHomeBaseSyncPacket p{}; decoded = v3::get_online_homebase_sync(r, p); break; }
        case v3::K_VEHICLE_APPEARANCE:   { v3::VehicleAppearancePacket p{}; decoded = v3::get_vehicle_appearance(r, p); break; }
        case v3::K_EVE_PROPOSAL:
        case v3::K_EVE_BARRIER:          { v3::EveBarrierPacket p{}; decoded = v3::get_eve_barrier(r, p); break; }
        default:
            decoded = false;
            break;
    }

    res.ok = decoded;
    if (!decoded) {
        char buf[128];
        std::snprintf(buf, sizeof(buf),
                      "Malformed online packet (0x%02X, %zu bytes) rejected safely.",
                      static_cast<unsigned>(kind), len);
        res.plain_reason = buf;
    }
    return res;
}

std::string format_bug_report(const std::string &version,
                              const std::string &event_name,
                              const std::string &track_name,
                              uint32_t rtt_ms,
                              const std::string &last_error) {
    char buf[512];
    std::snprintf(buf, sizeof(buf),
                  "EOD-RECOMP %s | event=%s | track=%s | rtt=%ums | err=%s",
                  version.c_str(),
                  event_name.empty() ? "none" : event_name.c_str(),
                  track_name.empty() ? "none" : track_name.c_str(),
                  rtt_ms,
                  last_error.empty() ? "none" : last_error.c_str());
    return buf;
}

void ReplayRecorder::push(const ReplayFrame &f) {
    if (frames_.size() >= kMaxFrames) frames_.pop_front();
    frames_.push_back(f);
}

} // namespace netplay::safety
