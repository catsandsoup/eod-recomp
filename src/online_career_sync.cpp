#include "online_career_sync.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace online_career {

float distance_xz(const Vec3 &a, const Vec3 &b) noexcept {
    const float dx = a.x - b.x;
    const float dz = a.z - b.z;
    return std::sqrt(dx * dx + dz * dz);
}

// ---------------------------------------------------------------------------- SpawnSolidifyState

void SpawnSolidifyState::begin_garage_spawn(GhostPolicy &policy) noexcept {
    crossed_gate1 = false;
    ready_to_solidify = false;
    solidified = false;
    failsafe_triggered = false;
    ready_since_ms = 0;
    policy.add(GhostReason::SpawnGarage);
}

void SpawnSolidifyState::on_cross_gate1(uint64_t now_ms) noexcept {
    if (!crossed_gate1) {
        crossed_gate1 = true;
        ready_to_solidify = true;
        ready_since_ms = now_ms;
    }
}

bool SpawnSolidifyState::tick(uint64_t now_ms, const Vec3 &self_pos,
                              const std::vector<Vec3> &peer_positions,
                              GhostPolicy &policy, Vec3 &out_soft_separation) noexcept {
    out_soft_separation = Vec3{};
    if (solidified || !ready_to_solidify) return false;

    float min_dist = std::numeric_limits<float>::infinity();
    Vec3 nearest{};
    bool has_peer = false;
    for (const auto &p : peer_positions) {
        const float d = distance_xz(self_pos, p);
        if (d < min_dist) {
            min_dist = d;
            nearest = p;
            has_peer = true;
        }
    }

    if (!has_peer || min_dist >= kSolidifyClearanceM) {
        policy.clear(GhostReason::SpawnGarage);
        solidified = true;
        return true;
    }

    if (now_ms >= ready_since_ms && (now_ms - ready_since_ms) >= kSolidifyFailsafeMs) {
        // 10 s soft-separation failsafe: nudge away from nearest overlapping peer and solidify.
        float dx = self_pos.x - nearest.x;
        float dz = self_pos.z - nearest.z;
        const float len = std::sqrt(dx * dx + dz * dz);
        if (len > 1e-4f) {
            dx /= len;
            dz /= len;
        } else {
            dx = 1.0f;
            dz = 0.0f;
        }
        const float push = std::max(0.5f, (kSolidifyClearanceM - min_dist) * 0.5f);
        out_soft_separation = Vec3{dx * push, 0.0f, dz * push};
        policy.clear(GhostReason::SpawnGarage);
        solidified = true;
        failsafe_triggered = true;
        return true;
    }
    return false;
}

bool compute_warp_to_friend_pos(const Vec3 &friend_pos, float friend_yaw_rad,
                                const std::vector<Vec3> &all_peer_positions,
                                Vec3 &out_safe_pos) noexcept {
    constexpr float kRadii[] = {12.0f, 15.0f, 18.0f, 22.0f};
    constexpr float kAngles[] = {3.14159265f, 2.35619449f, -2.35619449f, 1.57079633f,
                                 -1.57079633f, 0.78539816f, -0.78539816f, 0.0f};

    for (float r : kRadii) {
        for (float rel : kAngles) {
            const float a = friend_yaw_rad + rel;
            const Vec3 cand{friend_pos.x + std::sin(a) * r, friend_pos.y, friend_pos.z + std::cos(a) * r};
            if (distance_xz(cand, friend_pos) < kWarpFriendMinDistM) continue;
            bool clear = true;
            for (const auto &p : all_peer_positions) {
                if (distance_xz(cand, p) < kWarpFriendMinDistM) {
                    clear = false;
                    break;
                }
            }
            if (clear) {
                out_safe_pos = cand;
                return true;
            }
        }
    }
    // Deterministic fallback 25 m behind friend.
    const float back = friend_yaw_rad + 3.14159265f;
    out_safe_pos = Vec3{friend_pos.x + std::sin(back) * 25.0f, friend_pos.y, friend_pos.z + std::cos(back) * 25.0f};
    return true;
}

// ---------------------------------------------------------------------------- HomeBaseSyncEngine

void HomeBaseSyncEngine::set_world_epoch(uint16_t epoch) noexcept {
    world_epoch_ = epoch == 0 ? 1u : epoch;
    for (auto &p : peers_) p.active = false;
}

netplay::v3::OnlineHomeBaseSyncPacket HomeBaseSyncEngine::make_packet(
    uint8_t slot, CampaignPhase phase, const GhostPolicy &ghost, NetControlMode control,
    uint32_t tick, const Vec3 &pos, const Vec3 &vel, float yaw, float speed) const noexcept {
    netplay::v3::OnlineHomeBaseSyncPacket pkt{};
    pkt.world_epoch = world_epoch_;
    pkt.peer_slot = slot;
    pkt.phase = static_cast<uint8_t>(phase);
    pkt.ghost_mask = ghost.mask;
    pkt.control_mode = static_cast<uint8_t>(control);
    pkt.tick = tick;
    pkt.pos[0] = pos.x;
    pkt.pos[1] = pos.y;
    pkt.pos[2] = pos.z;
    pkt.vel[0] = vel.x;
    pkt.vel[1] = vel.y;
    pkt.vel[2] = vel.z;
    pkt.yaw = yaw;
    pkt.speed = speed;
    return pkt;
}

bool HomeBaseSyncEngine::on_packet(const netplay::v3::OnlineHomeBaseSyncPacket &pkt,
                                   uint64_t now_ms, uint32_t estimated_one_way_ms) noexcept {
    if (pkt.world_epoch != world_epoch_) {
        ++dropped_stale_epoch_;
        return false;
    }
    if (pkt.peer_slot >= kMaxOnlineSlots) return false;

    PeerKinematics &p = peers_[pkt.peer_slot];
    if (p.active && p.world_epoch == pkt.world_epoch && pkt.tick < p.last_tick) {
        return false;  // Drop out-of-order older tick.
    }

    const float lead_sec = std::min(0.15f, static_cast<float>(estimated_one_way_ms) * 0.001f);
    const Vec3 predicted{
        pkt.pos[0] + pkt.vel[0] * lead_sec,
        pkt.pos[1] + pkt.vel[1] * lead_sec,
        pkt.pos[2] + pkt.vel[2] * lead_sec,
    };

    const bool first_seen = !p.active;
    p.slot = pkt.peer_slot;
    p.world_epoch = pkt.world_epoch;
    p.last_tick = pkt.tick;
    p.last_recv_ms = now_ms;
    p.auth_pos = predicted;
    p.auth_vel = Vec3{pkt.vel[0], pkt.vel[1], pkt.vel[2]};
    p.auth_yaw = pkt.yaw;
    p.ghost.mask = pkt.ghost_mask;
    p.control = static_cast<NetControlMode>(pkt.control_mode);
    p.active = true;

    if (first_seen || distance_xz(p.render_pos, predicted) > 25.0f) {
        p.render_pos = predicted;
        p.render_vel = p.auth_vel;
        p.render_yaw = p.auth_yaw;
    }

    // Mirror into slot registry for collision & decomp checks.
    slot_registry().ghost[pkt.peer_slot] = p.ghost;
    slot_registry().control[pkt.peer_slot] = p.control;

    ++accepted_packets_;
    return true;
}

void HomeBaseSyncEngine::step_render(float dt_sec) noexcept {
    if (dt_sec <= 0.0f) return;
    const float blend = 1.0f - std::exp(-18.0f * dt_sec);
    for (auto &p : peers_) {
        if (!p.active) continue;
        // Dead-reckon authoritative target forward by dt_sec and smoothly converge render_pos.
        p.auth_pos.x += p.auth_vel.x * dt_sec;
        p.auth_pos.y += p.auth_vel.y * dt_sec;
        p.auth_pos.z += p.auth_vel.z * dt_sec;

        p.render_pos.x += p.auth_vel.x * dt_sec;
        p.render_pos.y += p.auth_vel.y * dt_sec;
        p.render_pos.z += p.auth_vel.z * dt_sec;

        p.render_pos.x += (p.auth_pos.x - p.render_pos.x) * blend;
        p.render_pos.y += (p.auth_pos.y - p.render_pos.y) * blend;
        p.render_pos.z += (p.auth_pos.z - p.render_pos.z) * blend;
        p.render_yaw += (p.auth_yaw - p.render_yaw) * blend;
    }
}

const PeerKinematics *HomeBaseSyncEngine::peer(uint8_t slot) const noexcept {
    if (slot >= kMaxOnlineSlots || !peers_[slot].active) return nullptr;
    return &peers_[slot];
}

// ---------------------------------------------------------------------------- CoopRoomSession

bool CoopRoomSession::create_room(const std::string &campaign_id, const std::string &host_player_id,
                                  const std::string &host_gamertag, int32_t host_unlock_rank,
                                  uint32_t protocol_version, uint8_t max_players, uint64_t now_ms) {
    if (campaign_id.empty() || host_player_id.empty() || max_players == 0 || max_players > kMaxOnlineSlots) {
        return false;
    }
    campaign_ = CoopCampaignState{};
    campaign_.campaign_id = campaign_id;
    campaign_.host_player_id = host_player_id;
    campaign_.host_unlock_rank = host_unlock_rank;
    campaign_.world_epoch = 1;
    campaign_.phase = CampaignPhase::HOME_BASE_GHOSTED;

    protocol_version_ = protocol_version;
    max_players_ = max_players;
    next_join_order_ = 1;
    peers_.clear();

    CoopPeer host{};
    host.slot = 0;
    host.join_order = next_join_order_++;
    host.player_id = host_player_id;
    host.gamertag = host_gamertag;
    host.unlock_rank = host_unlock_rank;
    host.is_host = true;
    host.connected = true;
    host.last_heartbeat_ms = now_ms;
    host.ghost.add(GhostReason::SpawnGarage);
    host.control = NetControlMode::Human;
    host.car_spawned = true;
    peers_.push_back(std::move(host));

    slot_registry().ghost[0] = peers_[0].ghost;
    slot_registry().control[0] = peers_[0].control;

    active_ = true;
    return true;
}

uint8_t CoopRoomSession::allocate_slot() const noexcept {
    for (uint8_t s = 0; s < max_players_; ++s) {
        bool used = false;
        for (const auto &p : peers_) {
            if (p.connected && p.slot == s) {
                used = true;
                break;
            }
        }
        if (!used) return s;
    }
    return 0xFFu;
}

JoinOutcome CoopRoomSession::join_room(const std::string &campaign_id, const std::string &player_id,
                                       const std::string &gamertag, int32_t unlock_rank,
                                       uint32_t protocol_version, uint64_t now_ms) {
    JoinOutcome out{};
    if (!active_ || campaign_id != campaign_.campaign_id) {
        out.reject_reason = JoinRejectReason::InvalidRoom;
        out.plain_message = "Room Not Found";
        out.returned_to_hub = true;
        return out;
    }
    if (protocol_version != protocol_version_) {
        out.reject_reason = JoinRejectReason::VersionMismatch;
        out.plain_message = "Version Mismatch";
        out.returned_to_hub = true;
        return out;
    }
    if (connected_count() >= max_players_) {
        out.reject_reason = JoinRejectReason::RoomFull;
        out.plain_message = "Room Full";
        out.returned_to_hub = true;
        return out;
    }

    const uint8_t slot = allocate_slot();
    if (slot == 0xFFu) {
        out.reject_reason = JoinRejectReason::RoomFull;
        out.plain_message = "Room Full";
        out.returned_to_hub = true;
        return out;
    }

    CoopPeer guest{};
    guest.slot = slot;
    guest.join_order = next_join_order_++;
    guest.player_id = player_id;
    guest.gamertag = gamertag;
    guest.unlock_rank = unlock_rank;
    guest.is_host = false;
    guest.connected = true;
    guest.last_heartbeat_ms = now_ms;

    if (campaign_.is_eve_active()) {
        // AC-33: Late-join active Eve enters Spectator without injecting a car mid-heat.
        guest.control = NetControlMode::Spectator;
        guest.ghost.add(GhostReason::Spectator);
        guest.car_spawned = false;
        out.entered_spectator = true;
        out.injected_car_mid_heat = false;
    } else {
        // AC-32: Late-join Home Base spawns ghosted with live peer cars/paints.
        guest.control = NetControlMode::Human;
        guest.ghost.add(GhostReason::SpawnGarage);
        guest.car_spawned = true;
        out.spawned_ghosted = true;
    }

    for (const auto &p : peers_) {
        if (p.connected && p.has_appearance) {
            out.replayed_appearances.push_back(p.appearance);
        }
    }

    slot_registry().ghost[slot] = guest.ghost;
    slot_registry().control[slot] = guest.control;

    peers_.push_back(std::move(guest));

    out.accepted = true;
    out.plain_message = "Joined";
    out.assigned_slot = slot;
    return out;
}

bool CoopRoomSession::commit_appearance(uint8_t slot, const netplay::v3::VehicleAppearancePacket &pkt) {
    for (auto &p : peers_) {
        if (p.connected && p.slot == slot) {
            p.appearance = pkt;
            p.appearance.peer_slot = slot;
            p.appearance.world_epoch = campaign_.world_epoch;
            p.has_appearance = true;
            return true;
        }
    }
    return false;
}

void CoopRoomSession::record_heartbeat(uint8_t slot, uint64_t now_ms) {
    for (auto &p : peers_) {
        if (p.connected && p.slot == slot) {
            p.last_heartbeat_ms = now_ms;
            return;
        }
    }
}

void CoopRoomSession::set_phase(CampaignPhase phase, int32_t active_eve_id) {
    campaign_.phase = phase;
    campaign_.active_eve_id = active_eve_id;
    campaign_.advance_epoch();
}

std::vector<LifecycleEvent> CoopRoomSession::tick(uint64_t now_ms) {
    std::vector<LifecycleEvent> events;
    if (!active_) return events;

    bool host_lost = false;
    uint64_t host_lost_elapsed = 0;

    for (auto &p : peers_) {
        if (!p.connected) continue;
        if (now_ms < p.last_heartbeat_ms) continue;
        const uint64_t silence_ms = now_ms - p.last_heartbeat_ms;
        if (silence_ms >= kGuestDisconnectTimeoutMs) {
            p.connected = false;
            if (p.is_host) {
                host_lost = true;
                host_lost_elapsed = silence_ms;
                p.is_host = false;
            }
            if (campaign_.is_eve_active() && p.car_spawned) {
                // AC-35: Abrupt disconnect in Eve -> AI handoff.
                p.control = NetControlMode::AiHandoff;
                slot_registry().control[p.slot] = NetControlMode::AiHandoff;
                events.push_back(LifecycleEvent{
                    LifecycleEvent::Kind::PeerHandedOffToAi, p.slot, p.player_id, silence_ms});
            } else {
                // AC-35: Abrupt disconnect in Home Base -> clean despawn.
                p.car_spawned = false;
                p.ghost = GhostPolicy{};
                slot_registry().ghost[p.slot] = GhostPolicy{};
                events.push_back(LifecycleEvent{
                    LifecycleEvent::Kind::PeerDespawnedHomeBase, p.slot, p.player_id, silence_ms});
            }
        }
    }

    if (host_lost) {
        // AC-36: Deterministic Succession host migration preserving CoopCampaignID & Eve state.
        CoopPeer *successor = nullptr;
        for (auto &p : peers_) {
            if (!p.connected) continue;
            if (!successor || p.join_order < successor->join_order) {
                successor = &p;
            }
        }
        if (successor) {
            successor->is_host = true;
            campaign_.host_player_id = successor->player_id;
            campaign_.host_unlock_rank = successor->unlock_rank;
            events.push_back(LifecycleEvent{
                LifecycleEvent::Kind::HostMigratedSuccession,
                successor->slot,
                successor->player_id,
                host_lost_elapsed,
            });
        }
    }

    return events;
}

const CoopPeer *CoopRoomSession::find_peer(uint8_t slot) const noexcept {
    for (const auto &p : peers_) {
        if (p.slot == slot) return &p;
    }
    return nullptr;
}

const CoopPeer *CoopRoomSession::find_peer_by_id(const std::string &player_id) const noexcept {
    for (const auto &p : peers_) {
        if (p.player_id == player_id) return &p;
    }
    return nullptr;
}

size_t CoopRoomSession::connected_count() const noexcept {
    size_t n = 0;
    for (const auto &p : peers_) {
        if (p.connected) ++n;
    }
    return n;
}

}  // namespace online_career
