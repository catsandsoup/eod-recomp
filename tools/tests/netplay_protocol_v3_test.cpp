#ifdef NDEBUG
#undef NDEBUG
#endif

#include "netplay_protocol_v3.h"

#include <cassert>
#include <cmath>
#include <cstring>
#include <limits>
#include <set>

using namespace netplay;
using namespace netplay::v3;

namespace {

template <typename T, typename PutFn, typename GetFn>
void roundtrip_ok(const T &in, PutFn put_fn, GetFn get_fn, T &out) {
    Writer w;
    put_fn(w, in);
    assert(!w.b.empty());

    Reader r(w.b.data(), w.b.size());
    assert(get_fn(r, out));

    // Truncation must fail cleanly.
    if (w.b.size() > 1) {
        Reader r_trunc(w.b.data(), w.b.size() - 1);
        T bad{};
        assert(!get_fn(r_trunc, bad));
    }

    // Trailing garbage must fail cleanly.
    std::vector<uint8_t> trailing = w.b;
    trailing.push_back(0xAA);
    Reader r_trail(trailing.data(), trailing.size());
    T bad_trail{};
    assert(!get_fn(r_trail, bad_trail));
}

void test_packet_id_uniqueness_and_non_overlap() {
    std::set<uint8_t> v2_ids = {
        K_JOIN, K_WELCOME, K_REFUSE, K_HEARTBEAT, K_LOBBY, K_START, K_TRACK, K_ROSTER, K_GO, K_END,
        K_LEAVE, K_SNAP, K_BEACON, K_KICK, K_PUNCH, K_PROBE, K_PROBE_REPLY, K_VOICE, K_GRID,
        K_GRID_ACK, K_FINISH_STATE, K_FINISH_COUNTDOWN, K_EVENT_RESULTS, K_RESULT_CLOCK,
        K_IMPACT_STATE, K_BATTLE_STATE, K_BATTLE_RESPAWN, K_DAMAGE_DETAIL, K_DAMAGE_DETAIL_ACK,
        K_CHICKEN, K_CHICKEN_ACK, K_MAP_REQUEST, K_MAP_CHUNK, K_MUTATOR_CONFIG,
        K_MUTATOR_CONFIG_ACK, K_MUTATOR_ROUND, K_MUTATOR_ROUND_ACK, K_MUTATOR_TRIGGER,
    };
    std::set<uint8_t> v3_ids;
    for (uint8_t id : kAllKindV3) {
        assert(id >= 0x40);
        assert(v2_ids.find(id) == v2_ids.end());
        assert(v3_ids.insert(id).second);
    }
    assert(v3_ids.size() == kAllKindV3.size());
    assert(v3_ids.size() == 32);
}

void test_mod_and_preset_streaming() {
    ModManifestMessage man;
    man.manifest_id = 0x11223344u;
    man.replace_session_only = true;
    ModManifestItem item;
    item.kind = ModBundleKind::Map;
    item.sha256.fill(0xAB);
    item.byte_size = 524288;
    item.id = "sydney-thunder-bowl";
    item.version = "1.2.0";
    item.title = "Sydney Thunder Bowl";
    item.author = "Monty";
    man.items.push_back(item);

    ModManifestMessage man_out;
    roundtrip_ok(man, put_mod_manifest, get_mod_manifest, man_out);
    assert(man_out.manifest_id == man.manifest_id);
    assert(man_out.replace_session_only);
    assert(man_out.items.size() == 1);
    assert(man_out.items[0].id == item.id);
    assert(man_out.items[0].sha256 == item.sha256);

    ModOfferMessage offer;
    offer.offer_id = 77;
    offer.kind = ModBundleKind::Preset;
    offer.sha256.fill(0x5C);
    offer.total_bytes = 2048;
    offer.chunk_size = kMaxModChunkBytes;
    offer.total_chunks = 2;
    offer.id = "halo-fiesta";
    offer.version = "2.0.1";
    offer.title = "Halo Fiesta";
    offer.author = "Host";
    ModOfferMessage offer_out;
    roundtrip_ok(offer, put_mod_offer, get_mod_offer, offer_out);
    assert(offer_out.offer_id == 77 && offer_out.total_chunks == 2 && offer_out.title == "Halo Fiesta");

    ModRequestMessage req{77, 0, 0x00000003u}, req_out{};
    roundtrip_ok(req, put_mod_request, get_mod_request, req_out);
    assert(req_out.offer_id == 77 && req_out.missing_mask == 3u);

    ModChunkMessage chunk;
    chunk.header = {77, 1, 4, 0, 0xDEADBEEFu};
    chunk.data = {0x10, 0x20, 0x30, 0x40};
    ModChunkMessage chunk_out;
    roundtrip_ok(chunk, put_mod_chunk, get_mod_chunk, chunk_out);
    assert(chunk_out.header.offer_id == 77 && chunk_out.header.crc32 == 0xDEADBEEFu && chunk_out.data == chunk.data);

    // Oversized chunk len in wire header must reject cleanly.
    Writer bad_chunk;
    bad_chunk.u32(77); bad_chunk.u32(0); bad_chunk.u16(kMaxModChunkBytes + 1); bad_chunk.u16(0); bad_chunk.u32(0);
    Reader r_bad_chunk(bad_chunk.b.data(), bad_chunk.b.size());
    assert(!get_mod_chunk(r_bad_chunk, chunk_out));

    ModStatusMessage st{2, 77, ModTransferState::Downloading, 1024, 2048, 0, "Downloading 50%"}, st_out{};
    roundtrip_ok(st, put_mod_status, get_mod_status, st_out);
    assert(st_out.slot == 2 && st_out.state == ModTransferState::Downloading && st_out.message == "Downloading 50%");

    CustomPresetMessage preset;
    preset.preset_id = 9001;
    preset.mode_base = static_cast<uint8_t>(ModeSyncKind::Fiesta);
    preset.rule_flags = 0x20000000u;
    preset.feat_bits = 0x0000000Au;
    preset.round_time_sec = 240;
    preset.finish_countdown_sec = 30;
    preset.respawn_ghost_ms = 2500;
    preset.fiesta_interval_sec = 30;
    preset.allow_midrace_car_swap = true;
    preset.traits.gravity_scale = 0.45f;
    preset.traits.top_speed_scale = 1.65f;
    preset.traits.chicken_force_scale = 2.5f;
    preset.name = "Moon Chaos";
    preset.author = "Coach";
    CustomPresetMessage preset_out;
    roundtrip_ok(preset, put_custom_preset, get_custom_preset, preset_out);
    assert(preset_out.preset_id == 9001 && preset_out.allow_midrace_car_swap);
    assert(std::abs(preset_out.traits.gravity_scale - 0.45f) < 1e-6f);

    PresetAckMessage pack{9001, 3, 0}, pack_out{};
    roundtrip_ok(pack, put_preset_ack, get_preset_ack, pack_out);
    assert(pack_out.preset_id == 9001 && pack_out.slot == 3);

    ContentFallbackMessage fb{404, true, "Missing or corrupt custom map; returned safely to lobby."}, fb_out{};
    roundtrip_ok(fb, put_content_fallback, get_content_fallback, fb_out);
    assert(fb_out.fatal_to_lobby && fb_out.reason == fb.reason);
}

void test_bilateral_impacts_and_chicken_reconcile() {
    BilateralImpactPacket imp{};
    imp.event_id = 12;
    imp.tick = 4321;
    imp.attacker_slot = 0;
    imp.victim_slot = 5;
    imp.hit_zone = 2;
    imp.smoke_stage = 3;
    imp.totaled_state = 10;
    imp.wheel_mask = 0x0F;
    imp.panel_mask = 0x00AA;
    imp.impulse[0] = 4500.f; imp.impulse[1] = 120.f; imp.impulse[2] = -900.f;
    imp.attacker_vel[0] = 28.f;
    imp.victim_vel[0] = 19.f;
    imp.contact_point[0] = 102.5f; imp.contact_point[1] = 1.2f; imp.contact_point[2] = -44.f;
    imp.damage_delta = 0.35f;
    imp.credit_flags = 0x01;

    BilateralImpactPacket imp_out{};
    roundtrip_ok(imp, put_bilateral_impact, get_bilateral_impact, imp_out);
    assert(imp_out.victim_slot == 5 && imp_out.smoke_stage == 3 && imp_out.panel_mask == 0x00AA);
    assert(std::abs(imp_out.impulse[0] - 4500.f) < 1e-4f);

    // NaN impulse must fail validation cleanly.
    BilateralImpactPacket bad_imp = imp;
    bad_imp.impulse[0] = std::numeric_limits<float>::quiet_NaN();
    Writer w_bad;
    put_bilateral_impact(w_bad, bad_imp);
    Reader r_bad(w_bad.b.data(), w_bad.b.size());
    assert(!get_bilateral_impact(r_bad, imp_out));

    DamageSyncMessage dmg;
    dmg.slot = 4;
    dmg.tick = 999;
    dmg.damage = 1.75f;
    dmg.smoke_stage = 2;
    dmg.totaled_state = 0;
    dmg.panel_mask = 0x0055;
    dmg.wheel_mask = 0x07;
    dmg.impaired_flags = 0x03;
    dmg.bones = {{12, 180}, {44, 95}};
    DamageSyncMessage dmg_out;
    roundtrip_ok(dmg, put_damage_sync, get_damage_sync, dmg_out);
    assert(dmg_out.bones.size() == 2 && dmg_out.bones[1].bone_index == 44 && dmg_out.bones[1].quant_depth == 95);

    KillCreditMessage kc{12, 4322, 0, 5, ImpactCause::Collision, 250}, kc_out{};
    roundtrip_ok(kc, put_kill_credit, get_kill_credit, kc_out);
    assert(kc_out.cause == ImpactCause::Collision && kc_out.points == 250);

    ChickenReconcilePacket chk{};
    chk.shot_id = 88;
    chk.tick = 555;
    chk.shooter_slot = 1;
    chk.target_slot = 4;
    chk.action = static_cast<uint8_t>(ChickenReconcileAction::Shockwave);
    chk.pos[0] = 10.f; chk.pos[1] = 2.f; chk.pos[2] = -30.f;
    chk.vel[2] = 65.f;
    chk.impulse[1] = 18000.f;
    chk.blast_radius = 12.5f;
    chk.damage_delta = 0.8f;
    ChickenReconcilePacket chk_out{};
    roundtrip_ok(chk, put_chicken_reconcile, get_chicken_reconcile, chk_out);
    assert(chk_out.shot_id == 88 && chk_out.target_slot == 4 && std::abs(chk_out.blast_radius - 12.5f) < 1e-5f);

    CarSwapSyncMessage swap;
    swap.slot = 2;
    swap.tick = 700;
    swap.car_chassis_id = 17;
    swap.warp_gen = 3;
    swap.ghost_ms = 2500;
    swap.pose[9] = 15.f; swap.pose[10] = 1.f; swap.pose[11] = -22.f;
    swap.vel[2] = 22.f;
    CarSwapSyncMessage swap_out;
    roundtrip_ok(swap, put_car_swap_sync, get_car_swap_sync, swap_out);
    assert(swap_out.car_chassis_id == 17 && swap_out.ghost_ms == 2500);
}

void test_trailer_chain_and_modes() {
    TrailerSyncPacket tr{};
    tr.event_id = 31;
    tr.tick = 1200;
    tr.tow_slot = 1;
    tr.hitch_intact = 1;
    tr.dnf_triggered = 0;
    tr.egg_integrity = 0.85f;
    tr.pos[0] = 40.f; tr.pos[1] = 0.5f; tr.pos[2] = -12.f;
    tr.quat_xyzw[3] = 1.0f;
    tr.lin_vel[2] = 24.f;
    TrailerSyncPacket tr_out{};
    roundtrip_ok(tr, put_trailer_state, get_trailer_state, tr_out);
    assert(tr_out.hitch_intact == 1 && std::abs(tr_out.egg_integrity - 0.85f) < 1e-6f);

    ChainSyncPacket ch{31, 1201, 0, 2, 3, 0x01, 6.5f, 1420.f, 0}, ch_out{};
    roundtrip_ok(ch, put_chain_state, get_chain_state, ch_out);
    assert(ch_out.slot_a == 2 && ch_out.slot_b == 3 && (ch_out.state_flags & 0x01) != 0);

    RoleAssignMessage roles;
    roles.event_id = 31;
    roles.round_index = 2;
    roles.mode_kind = ModeSyncKind::Gauntlet;
    roles.policy = SelectionPolicy::Rotate;
    roles.slot_roles[0] = 3; // Juggernaut / Hearse
    roles.slot_roles[4] = 3; // Multi-Hearse
    roles.primary_role_mask = (1u << 0) | (1u << 4);
    RoleAssignMessage roles_out;
    roundtrip_ok(roles, put_role_assign, get_role_assign, roles_out);
    assert(roles_out.mode_kind == ModeSyncKind::Gauntlet && roles_out.primary_role_mask == 0x0011);

    ModeObjectivePacket obj{};
    obj.event_id = 31;
    obj.tick = 1500;
    obj.mode_kind = static_cast<uint8_t>(ModeSyncKind::BattleRoyale);
    obj.flags = 0x01;
    obj.alive_mask = 0x00FF;
    obj.infected_mask = 0x0002;
    obj.eliminated_mask = 0xFF00;
    obj.team_score_a = 3;
    obj.team_score_b = 2;
    obj.immunity_ms = 1500;
    obj.timer_ms = 90000;
    obj.ring_radius = 48.5f;
    obj.ring_center[0] = 12.f; obj.ring_center[2] = -18.f;
    ModeObjectivePacket obj_out{};
    roundtrip_ok(obj, put_mode_objective, get_mode_objective, obj_out);
    assert(obj_out.alive_mask == 0x00FF && std::abs(obj_out.ring_radius - 48.5f) < 1e-5f);

    // Wide grids (protocol 16): masks and per-slot tables reach battle_layout::kMaxCars.
    for (int n : {17, 32, 64, netplay::kMaxPlayers}) {
        ModeObjectivePacket wide = obj;
        wide.alive_mask.reset();
        for (int i = 0; i < n; ++i) wide.alive_mask[i] = true;
        wide.eliminated_mask.reset();
        wide.eliminated_mask[n - 1] = true;
        wide.carrier_slot = static_cast<uint8_t>(n - 1);
        ModeObjectivePacket wide_out{};
        roundtrip_ok(wide, put_mode_objective, get_mode_objective, wide_out);
        assert(wide_out.alive_mask.count() == size_t(n) && wide_out.eliminated_mask[n - 1] && wide_out.carrier_slot == n - 1);

        RoleAssignMessage wr = roles;
        wr.slot_roles[n - 1] = 3;
        wr.primary_role_mask[n - 1] = true;
        RoleAssignMessage wr_out;
        roundtrip_ok(wr, put_role_assign, get_role_assign, wr_out);
        assert(wr_out.primary_role_mask[n - 1] && wr_out.slot_roles[n - 1] == 3);

        RaceProgressMessage wp;
        wp.event_id = 32;
        for (int i = 0; i < n; ++i) wp.rows.push_back({static_cast<uint8_t>(i), 1, 0, 1, 0, 0, static_cast<uint8_t>(i + 1)});
        RaceProgressMessage wp_out;
        roundtrip_ok(wp, put_race_progress, get_race_progress, wp_out);
        assert(wp_out.rows.size() == size_t(n) && wp_out.rows.back().finished_rank == n);
    }

    RaceProgressMessage rp;
    rp.event_id = 31;
    rp.tick = 1505;
    rp.rows.push_back({0, 2, 14, 1, 0x03, 0, 0});
    rp.rows.push_back({1, 3, 0, -1, 0x00, 1200, 1});
    RaceProgressMessage rp_out;
    roundtrip_ok(rp, put_race_progress, get_race_progress, rp_out);
    assert(rp_out.rows.size() == 2 && rp_out.rows[1].dir_sign == -1 && rp_out.rows[1].finished_rank == 1);

    FiestaModifierPacket fiesta{};
    fiesta.event_id = 31;
    fiesta.tick = 1800;
    fiesta.modifier_id = static_cast<uint8_t>(FiestaModifierId::SlipperyIce);
    fiesta.swap_cars = 1;
    fiesta.countdown_ms = 10000;
    fiesta.next_countdown_ms = 30000;
    fiesta.traits.grip_scale = 0.25f;
    FiestaModifierPacket fiesta_out{};
    roundtrip_ok(fiesta, put_fiesta_modifier, get_fiesta_modifier, fiesta_out);
    assert(fiesta_out.swap_cars == 1 && std::abs(fiesta_out.traits.grip_scale - 0.25f) < 1e-6f);

    LiveTraitsMessage lt{};
    lt.generation = 5;
    lt.rule_flags = 0x20000000u;
    lt.feat_bits = 0x00000002u;
    lt.traits.gravity_scale = 0.5f;
    lt.traits.infection_speed_boost = 1.25f;
    LiveTraitsMessage lt_out{};
    roundtrip_ok(lt, put_live_traits, get_live_traits, lt_out);
    assert(lt_out.generation == 5 && std::abs(lt_out.traits.infection_speed_boost - 1.25f) < 1e-6f);
}

void test_lobby_splitscreen_and_lifecycle() {
    LobbyV3Message lob;
    lob.room_code = "K7QD2";
    lob.public_listed = true;
    lob.eve_total_events = 4;
    lob.eve_current_index = 1;
    lob.start_countdown_sec = 5;
    lob.finish_countdown_sec = 30;
    lob.classic_ps2_menus_allowed = false;

    LobbySlotWire s0{};
    s0.slot_index = 0; s0.peer_id = 1; s0.local_pad_index = 0; s0.flags = 0x01;
    s0.car_id = 4; s0.download_pct = 100; s0.ping_ms = 18;
    detail::copy_fixed_str(s0.name, "MontyP1");

    LobbySlotWire s1{};
    s1.slot_index = 1; s1.peer_id = 1; s1.local_pad_index = 1; s1.flags = 0x01;
    s1.car_id = 9; s1.download_pct = 100; s1.ping_ms = 18;
    detail::copy_fixed_str(s1.name, "CouchP2");

    lob.slots = {s0, s1};
    LobbyV3Message lob_out;
    roundtrip_ok(lob, put_lobby_v3, get_lobby_v3, lob_out);
    assert(lob_out.room_code == "K7QD2" && lob_out.slots.size() == 2);
    assert(lob_out.slots[1].peer_id == 1 && lob_out.slots[1].local_pad_index == 1);
    assert(detail::fixed_to_str(lob_out.slots[1].name) == "CouchP2");

    SplitJoinP2Packet p2{};
    p2.peer_id = 2; p2.join = 1; p2.assigned_slot = 5; p2.status = 0; p2.p2_car_id = 14;
    detail::copy_fixed_str(p2.p2_name, "FriendP2");
    SplitJoinP2Packet p2_out{};
    roundtrip_ok(p2, put_split_join_p2, get_split_join_p2, p2_out);
    assert(p2_out.assigned_slot == 5 && detail::fixed_to_str(p2_out.p2_name) == "FriendP2");

    EventPhasePacket ep{};
    ep.event_id = 42; ep.event_type = 0x00002110u; ep.seed = 0xCAFEBABEu;
    ep.phase = static_cast<uint8_t>(EventPhaseV3::BetweenEve);
    ep.eve_index = 1; ep.eve_total = 4; ep.flags = 0x03;
    ep.auto_continue_sec = 15; ep.countdown_ms = 5000;
    detail::copy_fixed_str(ep.track_id, "FAIR_01");
    EventPhasePacket ep_out{};
    roundtrip_ok(ep, put_event_phase, get_event_phase, ep_out);
    assert(ep_out.phase == static_cast<uint8_t>(EventPhaseV3::BetweenEve));
    assert(detail::fixed_to_str(ep_out.track_id) == "FAIR_01");

    EventPhaseAckMessage ack{42, EventPhaseV3::GridLock, 0, 1}, ack_out{};
    roundtrip_ok(ack, put_event_phase_ack, get_event_phase_ack, ack_out);
    assert(ack_out.local_p1_slot == 0 && ack_out.local_p2_slot == 1);

    ScoreboardV3Message sb;
    sb.event_id = 42; sb.eve_index = 1; sb.eve_total = 4; sb.auto_continue_sec = 15;
    ScoreboardRowWire r0{};
    r0.slot = 0; r0.finish_order = 1; r0.finish_state = 1;
    r0.wrecks_kills = 4; r0.round_points = 100; r0.eve_total_points = 280; r0.biggest_hit = 842.5f;
    detail::copy_fixed_str(r0.name, "MontyP1");
    sb.rows.push_back(r0);
    ScoreboardV3Message sb_out;
    roundtrip_ok(sb, put_scoreboard_v3, get_scoreboard_v3, sb_out);
    assert(sb_out.rows.size() == 1 && sb_out.rows[0].eve_total_points == 280);

    SpectateSyncMessage sp{3, 0, SpectateReason::LateJoin}, sp_out{};
    roundtrip_ok(sp, put_spectate_sync, get_spectate_sync, sp_out);
    assert(sp_out.target_slot == 0 && sp_out.reason == SpectateReason::LateJoin);

    SessionAbortMessage ab{1, "Host disconnected"}, ab_out{};
    roundtrip_ok(ab, put_session_abort, get_session_abort, ab_out);
    assert(ab_out.code == 1 && ab_out.reason == "Host disconnected");
}

} // namespace

int main() {
    test_packet_id_uniqueness_and_non_overlap();
    test_mod_and_preset_streaming();
    test_bilateral_impacts_and_chicken_reconcile();
    test_trailer_chain_and_modes();
    test_lobby_splitscreen_and_lifecycle();
    return 0;
}
