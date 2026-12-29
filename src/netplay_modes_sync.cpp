#include "netplay_modes_sync.h"
#include "event_contract.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace netplay::modes_sync {

v3::ModeSyncKind mode_kind_from_event_type(uint32_t event_type_code) {
    const events::Contract *c = events::find(event_type_code);
    if (!c) return v3::ModeSyncKind::Race;
    if (c->rig == events::Rig::Chain) return v3::ModeSyncKind::ChainRace;
    if (c->rig == events::Rig::Trailer) return v3::ModeSyncKind::Trailer;
    switch (c->referee) {
        case events::Referee::Gauntlet: return v3::ModeSyncKind::Gauntlet;
        case events::Referee::Detention: return v3::ModeSyncKind::Detention;
        case events::Referee::Derby: return v3::ModeSyncKind::Derby;
        case events::Referee::Battle: return v3::ModeSyncKind::Battle;
        case events::Referee::Soccer: return v3::ModeSyncKind::Soccer;
        case events::Referee::Capture: return v3::ModeSyncKind::CaptureFlag;
        case events::Referee::Wrangling: return v3::ModeSyncKind::Wrangling;
        case events::Referee::RedRover: return v3::ModeSyncKind::RedRover;
        case events::Referee::King: return v3::ModeSyncKind::KingOfRing;
        case events::Referee::Survival: return v3::ModeSyncKind::SurvivalRing;
        case events::Referee::PointToPoint: return v3::ModeSyncKind::PointToPoint;
        default: return v3::ModeSyncKind::Race;
    }
}

void ModeSyncEngine::reset(uint32_t event_id, v3::ModeSyncKind kind, uint32_t event_type_code) {
    event_id_ = event_id;
    kind_ = kind;
    event_type_code_ = event_type_code;
    green_flag_ = false;
    green_flag_tick_ = 0;
    trailers_ = {};
    slots_ = {};
    chains_.clear();
    br_hud_ = {};
    for (uint8_t i = 0; i < kMaxSlots; ++i) {
        trailers_[i].slot = i;
        trailers_[i].hitch_intact = true;
        trailers_[i].egg_integrity = 1.0f;
        // LOG-006: explicitly zero-init cosmetic prop attachment mask on every round transition.
        slots_[i].prop_attachment_mask = 0;
    }
}

bool ModeSyncEngine::is_trailer_mode() const {
    return kind_ == v3::ModeSyncKind::Trailer ||
           event_type_code_ == 2 || event_type_code_ == 4 || event_type_code_ == 6;
}

void ModeSyncEngine::init_slot(uint8_t slot, bool is_human, bool with_trailer) {
    if (slot >= kMaxSlots) return;
    auto &s = slots_[slot];
    s = {};
    s.is_human = is_human;
    s.prop_attachment_mask = 0; // LOG-006
    auto &t = trailers_[slot];
    t = {};
    t.slot = slot;
    t.has_trailer = with_trailer || is_trailer_mode();
    t.hitch_intact = true;
    t.is_dnf = false;
    t.egg_integrity = 1.0f;
}

void ModeSyncEngine::init_chain_pair(uint8_t slot_a, uint8_t slot_b, float rest_len) {
    if (slot_a >= kMaxSlots || slot_b >= kMaxSlots || slot_a == slot_b) return;
    ChainPairSync pair{};
    pair.slot_a = slot_a;
    pair.slot_b = slot_b;
    pair.rest_length_m = std::clamp(rest_len, 2.0f, 15.0f);
    chains_.push_back(pair);
}

void ModeSyncEngine::on_green_flag(uint32_t tick) {
    if (!green_flag_) {
        green_flag_ = true;
        green_flag_tick_ = tick;
        for (auto &s : slots_) s.green_flag_seen = true;
    }
}

bool ModeSyncEngine::should_block_autopilot(uint8_t slot) const {
    if (slot >= kMaxSlots) return false;
    const auto &s = slots_[slot];
    // LOG-003 / ASSERT-HUMAN-CONTROL: after green flag, never allow AI autopilot
    // to hijack an active, non-wrecked, non-DNF human slot.
    return green_flag_ && s.is_human && !s.totaled && !s.is_dnf;
}

void ModeSyncEngine::update_trailer_hitch(uint8_t slot, bool hitch_intact,
                                          uint32_t tick, uint32_t current_lap) {
    if (slot >= kMaxSlots) return;
    auto &t = trailers_[slot];
    auto &s = slots_[slot];
    if (!t.has_trailer) return;
    if (!t.is_dnf) {
        s.lap = current_lap;
    }
    if (!hitch_intact && t.hitch_intact) {
        t.hitch_intact = false;
        t.is_dnf = true;
        t.detach_tick = tick;
        t.frozen_lap = s.lap;
        s.is_dnf = true;
    }
}

v3::TrailerSyncPacket ModeSyncEngine::build_trailer_packet(uint8_t slot, uint32_t tick) const {
    v3::TrailerSyncPacket pkt{};
    pkt.event_id = event_id_;
    pkt.tick = tick;
    pkt.tow_slot = slot;
    if (slot < kMaxSlots) {
        const auto &t = trailers_[slot];
        pkt.hitch_intact = t.hitch_intact ? 1 : 0;
        pkt.dnf_triggered = t.is_dnf ? 1 : 0;
        for (int i = 0; i < 3; ++i) {
            pkt.pos[i] = t.trailer_pos[i];
            pkt.lin_vel[i] = t.trailer_vel[i];
        }
        for (int i = 0; i < 4; ++i) pkt.quat_xyzw[i] = t.trailer_quat[i];
        pkt.egg_integrity = t.egg_integrity;
    }
    return pkt;
}

void ModeSyncEngine::apply_trailer_packet(const v3::TrailerSyncPacket &pkt) {
    if (pkt.event_id != event_id_ || pkt.tow_slot >= kMaxSlots) return;
    auto &t = trailers_[pkt.tow_slot];
    auto &s = slots_[pkt.tow_slot];
    t.has_trailer = true;
    for (int i = 0; i < 3; ++i) {
        t.trailer_pos[i] = pkt.pos[i];
        t.trailer_vel[i] = pkt.lin_vel[i];
    }
    for (int i = 0; i < 4; ++i) t.trailer_quat[i] = pkt.quat_xyzw[i];
    t.egg_integrity = pkt.egg_integrity;
    if (pkt.hitch_intact == 0 || pkt.dnf_triggered != 0) {
        if (t.hitch_intact) {
            t.detach_tick = pkt.tick;
            t.frozen_lap = s.lap;
        }
        t.hitch_intact = false;
        t.is_dnf = true;
        s.is_dnf = true;
    }
}

void ModeSyncEngine::on_car_wrecked(uint8_t slot, uint32_t tick) {
    if (slot >= kMaxSlots) return;
    slots_[slot].totaled = true;
    if (slots_[slot].damage_stage < 10) slots_[slot].damage_stage = 10;
    slots_[slot].damage = 1.0f;

    // RT-9 Chain Race: if either car wrecks, BOTH are immediately eliminated.
    if (is_chain_mode()) {
        for (auto &pair : chains_) {
            if (pair.slot_a == slot || pair.slot_b == slot) {
                pair.pair_eliminated = true;
                pair.broken = true;
                slots_[pair.slot_a].is_dnf = true;
                slots_[pair.slot_b].is_dnf = true;
                slots_[pair.slot_a].totaled = true;
                slots_[pair.slot_b].totaled = true;
            }
        }
    }
    (void)tick;
}

std::vector<v3::ChainSyncPacket> ModeSyncEngine::build_chain_packets(uint32_t tick) const {
    std::vector<v3::ChainSyncPacket> out;
    out.reserve(chains_.size());
    uint8_t idx = 0;
    for (const auto &pair : chains_) {
        v3::ChainSyncPacket pkt{};
        pkt.event_id = event_id_;
        pkt.tick = tick;
        pkt.pair_index = idx++;
        pkt.slot_a = pair.slot_a;
        pkt.slot_b = pair.slot_b;
        pkt.rest_length = pair.rest_length_m;
        pkt.tension = pair.tension;
        pkt.state_flags = (pair.broken ? 1u : 0u) | (pair.pair_eliminated ? 2u : 0u);
        out.push_back(pkt);
    }
    return out;
}

void ModeSyncEngine::apply_chain_packet(const v3::ChainSyncPacket &pkt) {
    if (pkt.event_id != event_id_ || pkt.slot_a >= kMaxSlots || pkt.slot_b >= kMaxSlots) return;
    const bool broken = (pkt.state_flags & 1u) != 0;
    const bool both_elim = (pkt.state_flags & 2u) != 0;
    ChainPairSync *target = nullptr;
    for (auto &p : chains_) {
        if ((p.slot_a == pkt.slot_a && p.slot_b == pkt.slot_b) ||
            (p.slot_a == pkt.slot_b && p.slot_b == pkt.slot_a)) {
            target = &p;
            break;
        }
    }
    if (!target) {
        chains_.push_back({pkt.slot_a, pkt.slot_b, pkt.rest_length, pkt.tension, broken, both_elim});
        target = &chains_.back();
    } else {
        target->rest_length_m = pkt.rest_length;
        target->tension = pkt.tension;
        target->broken = broken;
        target->pair_eliminated = both_elim;
    }
    if (target->pair_eliminated) {
        slots_[pkt.slot_a].is_dnf = true;
        slots_[pkt.slot_b].is_dnf = true;
        slots_[pkt.slot_a].totaled = true;
        slots_[pkt.slot_b].totaled = true;
    }
}

void ModeSyncEngine::sync_slot_damage(uint8_t slot, float damage, uint32_t damage_stage, bool totaled) {
    if (slot >= kMaxSlots) return;
    auto &s = slots_[slot];
    s.damage = std::clamp(damage, 0.0f, 4.0f);
    s.damage_stage = std::min(damage_stage, 12u);
    if (totaled || s.damage_stage >= 10) {
        on_car_wrecked(slot, 0);
    }
}

void ModeSyncEngine::update_slot_lap(uint8_t slot, uint32_t lap) {
    if (slot >= kMaxSlots) return;
    auto &s = slots_[slot];
    // Freeze lap count once DNF (ASSERT-TRAILER-DNF).
    if (s.is_dnf) return;
    s.lap = lap;
}

void ModeSyncEngine::update_battle_royale_local(uint8_t local_slot, float dist_from_center,
                                                float storm_radius_m, uint8_t alive_count) {
    br_hud_.active = storm_radius_m > 0.5f;
    br_hud_.storm_radius_m = storm_radius_m;
    br_hud_.players_alive = alive_count;
    if (!br_hud_.active || local_slot >= kMaxSlots) {
        br_hud_.local_outside_storm = false;
        br_hud_.warning_banner.clear();
        return;
    }
    const auto &s = slots_[local_slot];
    br_hud_.local_eliminated = s.totaled || s.is_dnf;
    br_hud_.local_outside_storm = dist_from_center > storm_radius_m;
    br_hud_.distance_to_safe_m = std::max(0.0f, dist_from_center - storm_radius_m);

    if (br_hud_.local_eliminated) {
        br_hud_.warning_banner = "ELIMINATED BY STORM — SPECTATING";
    } else if (br_hud_.local_outside_storm) {
        char buf[96];
        std::snprintf(buf, sizeof(buf), "OUTSIDE STORM! GET BACK IN (%.0fm) — TAKING DAMAGE",
                      br_hud_.distance_to_safe_m);
        br_hud_.warning_banner = buf;
    } else {
        br_hud_.warning_banner.clear();
    }
}

ModeSyncEngine &engine() {
    static ModeSyncEngine g;
    return g;
}

} // namespace netplay::modes_sync
