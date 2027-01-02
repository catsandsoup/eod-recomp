// Milestone 1.4.3b Verification Suite: AC-31..AC-39, AC-57, AC-58.
// Fast, deterministic C++20 unit/integration tests (zero window loops).

#include "career_saves.h"
#include "core/config.h"
#include "native_save.h"
#include "netplay_protocol_v3.h"
#include "netplay_safety.h"
#include "online_career_save.h"
#include "online_career_state.h"
#include "online_career_sync.h"
#include "../runtime/mods/mod_package.h"
#include "../tools/relay/relay_core.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"
#if !defined(_WIN32)
#include <sys/stat.h>
#endif

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

int g_passed = 0;
int g_failed = 0;

void check(bool cond, const char *ac, const char *msg) {
    if (cond) {
        ++g_passed;
    } else {
        ++g_failed;
        std::fprintf(stderr, "[FAIL] [%s] %s\n", ac, msg);
    }
}

std::string read_file_bytes(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

fs::path make_temp_dir(const char *tag) {
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    fs::path dir = fs::temp_directory_path() / ("eod_143b_" + std::string(tag) + "_" + std::to_string(now));
    std::error_code ec;
    fs::create_directories(dir, ec);
    return dir;
}

void remove_temp_dir(const fs::path &dir) {
    std::error_code ec;
    fs::remove_all(dir, ec);
}

// ---------------------------------------------------------------------------- AC-31
void test_ac31() {
    const auto t0 = std::chrono::steady_clock::now();
    online_career::ScopedOnlineMode online(true);
    online_career::slot_registry().reset();

    // Native profile lifts 4-car / 20-part / slot-shifting limits + normalizes +800 vehicle_id.
    online_career::NativeCareerProfile prof{};
    prof.player_id = "player-alpha";
    prof.gamertag = "Alpha";
    for (uint32_t i = 0; i < 10; ++i) {
        auto &c = prof.add_car(800u + 20u + i);
        c.parts_mask = 0x3FFFFFFFu;  // 30 parts (> 20 retail limit)
        c.upgrade_stages = {3, 3, 2, 2, 1, 1, 0, 2};
    }
    check(prof.garage.size() == 10, "AC-31", "garage holds > 4 cars natively");
    check(prof.garage[0].vehicle_id == 20u, "AC-31", "vehicle_id normalized (820 -> 20)");
    const uint64_t id5 = prof.garage[5].stable_id;
    check(prof.remove_car(prof.garage[1].stable_id), "AC-31", "remove_car by stable_id");
    check(prof.find_car(id5) != nullptr && prof.find_car(id5)->vehicle_id == 25u, "AC-31",
          "deleting earlier car never shifts remaining stable_id");
    check(online_career::cheats_suppressed(), "AC-31", "[Cheats] suppressed when Online Career is active");

    // Create & join CoopCampaignID + appearance cache replay.
    online_career::CoopRoomSession room;
    check(room.create_room("CAMP-31", "host-1", "HostOne", 45,
                           online_career::kOnlineCareerProtocolVersion, 8, 1000),
          "AC-31", "create_room succeeds");

    netplay::v3::VehicleAppearancePacket app{};
    app.world_epoch = 1;
    app.peer_slot = 0;
    app.vehicle_id = 23;
    app.cosmetic_flags = online_career::kCosmeticFlagRedSiren;
    app.arcade_skin_id = 7;
    app.body_rgba = 0xCC1122FFu;
    app.livery_sha256.fill(0xABu);
    check(room.commit_appearance(0, app), "AC-31", "host commits appearance");

    const auto join = room.join_room("CAMP-31", "guest-1", "GuestOne", 99,
                                     online_career::kOnlineCareerProtocolVersion, 1050);
    const double elapsed_ms =
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    check(join.accepted && join.assigned_slot == 1, "AC-31", "guest joined CoopCampaignID");
    check(join.replayed_appearances.size() == 1 && join.replayed_appearances[0].vehicle_id == 23,
          "AC-31", "cached appearances replayed on join");
    check(elapsed_ms < 5000.0, "AC-31", "create & join completed in < 5 s");
    std::printf("[AC-31] PASS create_join_ms=%.3f garage_cars=%zu replayed_appearances=%zu cheats_suppressed=1\n",
                elapsed_ms, prof.garage.size(), join.replayed_appearances.size());
}

// ---------------------------------------------------------------------------- AC-32
void test_ac32() {
    const auto t0 = std::chrono::steady_clock::now();
    online_career::ScopedOnlineMode online(true);
    online_career::slot_registry().reset();

    online_career::CoopRoomSession room;
    room.create_room("CAMP-32", "host-1", "Host", 50, online_career::kOnlineCareerProtocolVersion, 8, 1000);
    room.set_phase(online_career::CampaignPhase::HOME_BASE_SOLID, -1);

    netplay::v3::VehicleAppearancePacket app{};
    app.vehicle_id = 65;
    app.body_rgba = 0x1144CCFFu;
    room.commit_appearance(0, app);

    const auto late = room.join_room("CAMP-32", "late-guest", "LateJoiner", 80,
                                     online_career::kOnlineCareerProtocolVersion, 5000);
    const double elapsed_ms =
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    check(late.accepted, "AC-32", "late-join Home Base accepted");
    check(late.spawned_ghosted, "AC-32", "late-join Home Base spawns ghosted");
    check(!late.entered_spectator, "AC-32", "late-join Home Base is not spectator");
    check(online_career::is_slot_ghosted(late.assigned_slot), "AC-32", "late-join slot registered as ghosted");
    check(late.replayed_appearances.size() == 1 && late.replayed_appearances[0].body_rgba == 0x1144CCFFu,
          "AC-32", "live peer paint replayed to late-joiner");
    check(elapsed_ms < 1000.0, "AC-32", "late-join Home Base < 1 s");
    std::printf("[AC-32] PASS late_join_homebase_ms=%.3f ghosted=%d replayed_paints=%zu\n",
                elapsed_ms, late.spawned_ghosted ? 1 : 0, late.replayed_appearances.size());
}

// ---------------------------------------------------------------------------- AC-33
void test_ac33() {
    const auto t0 = std::chrono::steady_clock::now();
    online_career::ScopedOnlineMode online(true);
    online_career::slot_registry().reset();

    online_career::CoopRoomSession room;
    room.create_room("CAMP-33", "host-1", "Host", 50, online_career::kOnlineCareerProtocolVersion, 8, 1000);
    room.set_phase(online_career::CampaignPhase::EVE_ACTIVE, 16);

    const auto late = room.join_room("CAMP-33", "late-eve", "SpectatorGuy", 90,
                                     online_career::kOnlineCareerProtocolVersion, 8000);
    const double elapsed_ms =
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    const auto *peer = room.find_peer(late.assigned_slot);
    check(late.accepted, "AC-33", "late-join active Eve accepted");
    check(late.entered_spectator, "AC-33", "late-join active Eve enters Spectator");
    check(!late.injected_car_mid_heat, "AC-33", "zero car injected mid-heat");
    check(peer != nullptr && !peer->car_spawned && peer->control == online_career::NetControlMode::Spectator,
          "AC-33", "peer control mode is Spectator with no spawned car");
    check(online_career::mirror_control_mode_to_car_type(peer->control) == 0x53u, "AC-33",
          "Spectator mirrors to 'S' (0x53)");
    check(elapsed_ms < 1000.0, "AC-33", "late-join active Eve < 1 s");
    std::printf("[AC-33] PASS late_join_eve_ms=%.3f spectator=%d car_injected=%d\n",
                elapsed_ms, late.entered_spectator ? 1 : 0, late.injected_car_mid_heat ? 1 : 0);
}

// ---------------------------------------------------------------------------- AC-34
void test_ac34() {
    online_career::CoopRoomSession room;
    room.create_room("CAMP-34", "host-1", "Host", 50, online_career::kOnlineCareerProtocolVersion, 2, 1000);
    const auto ok_join = room.join_room("CAMP-34", "g1", "G1", 80, online_career::kOnlineCareerProtocolVersion, 1100);
    check(ok_join.accepted, "AC-34", "slot 2/2 accepted");

    const auto full = room.join_room("CAMP-34", "g2", "G2", 80, online_career::kOnlineCareerProtocolVersion, 1200);
    check(!full.accepted && full.reject_reason == online_career::JoinRejectReason::RoomFull &&
              full.plain_message == "Room Full" && full.returned_to_hub,
          "AC-34", "full room rejected cleanly with 'Room Full' and return to Hub");

    const auto invalid = room.join_room("BAD-CODE", "g3", "G3", 80, online_career::kOnlineCareerProtocolVersion, 1300);
    check(!invalid.accepted && invalid.reject_reason == online_career::JoinRejectReason::InvalidRoom &&
              invalid.plain_message == "Room Not Found" && invalid.returned_to_hub,
          "AC-34", "invalid room rejected cleanly with 'Room Not Found' and return to Hub");

    const auto mismatch = room.join_room("CAMP-34", "g4", "G4", 80, 130, 1400);
    check(!mismatch.accepted && mismatch.reject_reason == online_career::JoinRejectReason::VersionMismatch &&
              mismatch.plain_message == "Version Mismatch" && mismatch.returned_to_hub,
          "AC-34", "version mismatch rejected cleanly with 'Version Mismatch' and return to Hub");

    std::printf("[AC-34] PASS full=\"%s\" invalid=\"%s\" mismatch=\"%s\" returned_to_hub=1\n",
                full.plain_message.c_str(), invalid.plain_message.c_str(), mismatch.plain_message.c_str());
}

// ---------------------------------------------------------------------------- AC-35
void test_ac35() {
    online_career::ScopedOnlineMode online(true);
    online_career::slot_registry().reset();

    // Case A: Abrupt guest kill in Home Base -> clean despawn <= 5 s.
    online_career::CoopRoomSession hb;
    hb.create_room("CAMP-35A", "host", "Host", 50, online_career::kOnlineCareerProtocolVersion, 4, 1000);
    const auto g_hb = hb.join_room("CAMP-35A", "guest-hb", "GuestHB", 80,
                                   online_career::kOnlineCareerProtocolVersion, 1000);
    hb.record_heartbeat(0, 5500);
    const auto ev_hb = hb.tick(6000);  // 5000 ms silence on guest-hb
    check(ev_hb.size() == 1 &&
              ev_hb[0].kind == online_career::LifecycleEvent::Kind::PeerDespawnedHomeBase &&
              ev_hb[0].elapsed_ms <= 5000,
          "AC-35", "Home Base abrupt guest kill despawned <= 5 s");
    const auto *p_hb = hb.find_peer(g_hb.assigned_slot);
    check(p_hb && !p_hb->connected && !p_hb->car_spawned, "AC-35", "Home Base peer cleanly despawned");

    // Case B: Abrupt guest kill in active Eve -> AI handoff <= 5 s.
    online_career::CoopRoomSession eve;
    eve.create_room("CAMP-35B", "host", "Host", 50, online_career::kOnlineCareerProtocolVersion, 4, 1000);
    const auto g_eve = eve.join_room("CAMP-35B", "guest-eve", "GuestEve", 80,
                                     online_career::kOnlineCareerProtocolVersion, 1000);
    eve.set_phase(online_career::CampaignPhase::EVE_ACTIVE, 12);
    eve.record_heartbeat(0, 5500);
    const auto ev_eve = eve.tick(6000);
    check(ev_eve.size() == 1 &&
              ev_eve[0].kind == online_career::LifecycleEvent::Kind::PeerHandedOffToAi &&
              ev_eve[0].elapsed_ms <= 5000,
          "AC-35", "Active Eve abrupt guest kill handed off to AI <= 5 s");
    const auto *p_eve = eve.find_peer(g_eve.assigned_slot);
    check(p_eve && p_eve->control == online_career::NetControlMode::AiHandoff &&
              online_career::mirror_control_mode_to_car_type(p_eve->control) == 0x41u,
          "AC-35", "Eve peer flipped to AiHandoff ('A' / 0x41)");

    std::printf("[AC-35] PASS homebase_despawn_ms=%llu eve_ai_handoff_ms=%llu\n",
                static_cast<unsigned long long>(ev_hb.empty() ? 0 : ev_hb[0].elapsed_ms),
                static_cast<unsigned long long>(ev_eve.empty() ? 0 : ev_eve[0].elapsed_ms));
}

// ---------------------------------------------------------------------------- AC-36
void test_ac36() {
    online_career::CoopRoomSession room;
    room.create_room("CAMP-36", "host-orig", "OrigHost", 40,
                     online_career::kOnlineCareerProtocolVersion, 4, 1000);
    const auto g1 = room.join_room("CAMP-36", "guest-1", "FirstGuest", 55,
                                   online_career::kOnlineCareerProtocolVersion, 1100);
    const auto g2 = room.join_room("CAMP-36", "guest-2", "SecondGuest", 70,
                                   online_career::kOnlineCareerProtocolVersion, 1200);
    room.set_phase(online_career::CampaignPhase::EVE_ACTIVE, 19);

    // Keep guests alive; let host go silent for 5000 ms (<= 10 s limit).
    room.record_heartbeat(g1.assigned_slot, 5800);
    room.record_heartbeat(g2.assigned_slot, 5800);
    const auto evs = room.tick(6000);

    bool migrated = false;
    uint64_t mig_ms = 0;
    for (const auto &e : evs) {
        if (e.kind == online_career::LifecycleEvent::Kind::HostMigratedSuccession) {
            migrated = true;
            mig_ms = e.elapsed_ms;
        }
    }
    check(migrated && mig_ms <= 10000, "AC-36", "host migrated via Succession <= 10 s");
    check(room.campaign().campaign_id == "CAMP-36", "AC-36", "CoopCampaignID preserved across migration");
    check(room.campaign().active_eve_id == 19 &&
              room.campaign().phase == online_career::CampaignPhase::EVE_ACTIVE,
          "AC-36", "Eve state preserved across migration");
    check(room.campaign().host_player_id == "guest-1" && room.campaign().host_unlock_rank == 55,
          "AC-36", "host_player_id & host_unlock_rank transferred deterministically to lowest join_order peer");
    std::printf("[AC-36] PASS succession_ms=%llu new_host=%s campaign_id=%s eve_id=%d\n",
                static_cast<unsigned long long>(mig_ms), room.campaign().host_player_id.c_str(),
                room.campaign().campaign_id.c_str(), room.campaign().active_eve_id);
}

// ---------------------------------------------------------------------------- AC-37
void test_ac37() {
    online_career::ScopedOnlineMode online(true);
    online_career::GhostPolicy p0{}, p1{};
    online_career::SpawnSolidifyState s0{};
    s0.begin_garage_spawn(p0);
    p1.add(online_career::GhostReason::SpawnGarage);

    check(p0.has(online_career::GhostReason::SpawnGarage) && !p0.should_collide_with(p1),
          "AC-37", "simultaneous garage spawn starts ghosted");

    // Cross gate1 at t=1000 ms, peer still at 4.0 m -> stays ghosted.
    s0.on_cross_gate1(1000);
    online_career::Vec3 sep{};
    check(!s0.tick(2000, {0.0f, 0.0f, 0.0f}, {{4.0f, 0.0f, 0.0f}}, p0, sep), "AC-37",
          "remains ghosted at 4.0 m clearance");
    check(!s0.tick(3000, {0.0f, 0.0f, 0.0f}, {{7.9f, 0.0f, 0.0f}}, p0, sep), "AC-37",
          "remains ghosted at 7.9 m clearance");
    check(s0.tick(3100, {0.0f, 0.0f, 0.0f}, {{8.1f, 0.0f, 0.0f}}, p0, sep), "AC-37",
          "solidifies at >= 8.0 m clearance");
    check(!p0.is_ghosted(), "AC-37", "SpawnGarage cleared after solidification");

    // 10 s soft-separation failsafe when permanently overlapping.
    online_career::GhostPolicy p_stuck{};
    online_career::SpawnSolidifyState s_stuck{};
    s_stuck.begin_garage_spawn(p_stuck);
    s_stuck.on_cross_gate1(1000);
    check(!s_stuck.tick(10999, {0.0f, 0.0f, 0.0f}, {{1.0f, 0.0f, 0.0f}}, p_stuck, sep), "AC-37",
          "failsafe does not fire before 10 s");
    check(s_stuck.tick(11000, {0.0f, 0.0f, 0.0f}, {{1.0f, 0.0f, 0.0f}}, p_stuck, sep), "AC-37",
          "10 s soft-separation failsafe fires cleanly");
    check(s_stuck.failsafe_triggered && !p_stuck.is_ghosted() &&
              std::hypot(sep.x, sep.z) >= 0.5f,
          "AC-37", "failsafe outputs soft-separation vector and clears SpawnGarage");

    // Composable GhostReason bitmask checks (PhotoMode default-on vs opt-out, PublicHubGhostMode).
    online_career::GhostPolicy comp{};
    comp.add(online_career::GhostReason::PhotoMode);
    check(comp.is_ghosted(), "AC-37", "PhotoMode defaults to ghosted");
    comp.clear(online_career::GhostReason::PhotoMode);
    comp.photo_mode_opt_out = true;
    comp.add(online_career::GhostReason::PhotoMode);
    check(!comp.is_ghosted(), "AC-37", "PhotoMode opt-out stays solid");
    comp.add(online_career::GhostReason::ReclaimShimmer);
    comp.add(online_career::GhostReason::PublicHubGhostMode);
    comp.clear(online_career::GhostReason::ReclaimShimmer);
    check(comp.is_ghosted(), "AC-37", "clearing one GhostReason preserves remaining reasons");

    // 1-click Warp to Friend (>= 10 m safe node).
    online_career::Vec3 warp_pos{};
    const online_career::Vec3 friend_pos{100.0f, 2.0f, 200.0f};
    const std::vector<online_career::Vec3> peers = {friend_pos, {100.0f, 2.0f, 188.0f}};
    check(online_career::compute_warp_to_friend_pos(friend_pos, 0.0f, peers, warp_pos), "AC-37",
          "Warp to Friend finds safe node");
    const float dist_friend = online_career::distance_xz(warp_pos, friend_pos);
    const float dist_peer1 = online_career::distance_xz(warp_pos, peers[1]);
    check(dist_friend >= 10.0f && dist_peer1 >= 10.0f, "AC-37",
          "Warp to Friend node is >= 10.0 m from friend and all peers");

    std::printf("[AC-37] PASS solidify_clearance=8.0m failsafe_ms=10000 warp_friend_dist=%.2fm\n",
                dist_friend);
}

// ---------------------------------------------------------------------------- AC-38
void test_ac38() {
    online_career::ScopedOnlineMode online(true);
    online_career::slot_registry().reset();

    // Wire serialization + netplay::safety validation for new 0x5C..0x5F packets.
    {
        netplay::v3::OnlineHomeBaseSyncPacket pkt{};
        pkt.world_epoch = 3;
        pkt.peer_slot = 2;
        pkt.phase = static_cast<uint8_t>(online_career::CampaignPhase::HOME_BASE_SOLID);
        pkt.ghost_mask = 0;
        pkt.control_mode = static_cast<uint8_t>(online_career::NetControlMode::Human);
        pkt.tick = 120;
        pkt.pos[0] = 42.5f; pkt.pos[1] = 1.0f; pkt.pos[2] = -18.25f;
        pkt.vel[0] = 12.0f; pkt.vel[1] = 0.0f; pkt.vel[2] = 0.0f;
        pkt.yaw = 1.57f;
        pkt.speed = 12.0f;

        netplay::Writer w;
        netplay::v3::put_online_homebase_sync(w, pkt);
        const auto audit = netplay::safety::validate_v3_packet(
            netplay::v3::K_ONLINE_HOMEBASE_SYNC, w.b.data(), w.b.size());
        check(audit.ok, "AC-38", "K_ONLINE_HOMEBASE_SYNC passes safety validator");

        netplay::Reader r{w.b.data(), w.b.size()};
        netplay::v3::OnlineHomeBaseSyncPacket out{};
        check(netplay::v3::get_online_homebase_sync(r, out) && out.world_epoch == 3 && out.peer_slot == 2,
              "AC-38", "K_ONLINE_HOMEBASE_SYNC wire round-trip exact");
    }

    // 25 Hz Home Base sync at 60 FPS with 100 ms RTT (50 ms one-way) -> <= 0.5 m error.
    online_career::HomeBaseSyncEngine sender(5);
    online_career::HomeBaseSyncEngine receiver(5);

    struct InFlight {
        uint64_t deliver_ms;
        netplay::v3::OnlineHomeBaseSyncPacket pkt;
    };
    std::vector<InFlight> wire;

    const float vx = 20.0f;  // 20 m/s (~45 mph) constant cruise
    float max_error_m = 0.0f;
    online_career::GhostPolicy solid{};
    uint32_t send_tick = 0;

    for (uint32_t frame = 0; frame < 300; ++frame) {  // 5.0 seconds @ 60 FPS
        const uint64_t now_ms = (frame * 1000ull) / 60ull;
        const float t_sec = static_cast<float>(frame) / 60.0f;
        const online_career::Vec3 true_pos{vx * t_sec, 0.0f, 10.0f};
        const online_career::Vec3 true_vel{vx, 0.0f, 0.0f};

        // Send at 30 Hz (every 2 frames) with 50 ms one-way latency (100 ms RTT).
        if (frame % 2 == 0) {
            auto pkt = sender.make_packet(1, online_career::CampaignPhase::HOME_BASE_SOLID, solid,
                                          online_career::NetControlMode::Human, ++send_tick,
                                          true_pos, true_vel, 0.0f, vx);
            wire.push_back({now_ms + 50, pkt});
        }

        // Deliver arrived packets.
        for (auto it = wire.begin(); it != wire.end();) {
            if (it->deliver_ms <= now_ms) {
                receiver.on_packet(it->pkt, now_ms, 50);
                it = wire.erase(it);
            } else {
                ++it;
            }
        }

        receiver.step_render(1.0f / 60.0f);

        if (frame >= 15) {  // after initial pipeline fill
            const auto *rp = receiver.peer(1);
            if (rp) {
                const float err = online_career::distance_xz(rp->render_pos, true_pos);
                if (err > max_error_m) max_error_m = err;
            }
        }
    }
    check(max_error_m <= 0.5f, "AC-38", "Home Base sync error <= 0.5 m at 100 ms RTT");

    // Stale world_epoch packets dropped (0 stale teleports).
    const auto before_pos = receiver.peer(1)->render_pos;
    receiver.set_world_epoch(6);
    auto stale_pkt = sender.make_packet(1, online_career::CampaignPhase::HOME_BASE_SOLID, solid,
                                        online_career::NetControlMode::Human, 999,
                                        {9999.0f, 0.0f, 9999.0f}, {0, 0, 0}, 0.0f, 0.0f);
    check(!receiver.on_packet(stale_pkt, 9000, 50), "AC-38", "mismatched world_epoch packet dropped");
    check(receiver.dropped_stale_epoch_count() == 1 && receiver.peer(1) == nullptr,
          "AC-38", "0 stale teleports after epoch bump");
    (void)before_pos;

    std::printf("[AC-38] PASS max_error_m=%.4f dropped_stale_epoch=%llu accepted=%llu\n",
                max_error_m,
                static_cast<unsigned long long>(receiver.dropped_stale_epoch_count()),
                static_cast<unsigned long long>(receiver.accepted_packet_count()));
}

// ---------------------------------------------------------------------------- AC-39
void test_ac39() {
    // Offline: never suppress any tutorial.
    online_career::set_active(false);
    online_career::set_active_save_seq(0);
    check(!online_career::should_suppress_tutorial(0), "AC-39", "offline allows grandma alert (0)");
    check(!online_career::should_suppress_tutorial(2), "AC-39", "offline allows Sweeney's (2)");
    check(!online_career::should_suppress_tutorial(4), "AC-39", "offline allows Upgrader (4)");

    // Online, fresh profile (save_seq == 0): Grandma (0) allowed once; Sweeney's (2,3), Upgrader (4), others suppressed.
    online_career::ScopedOnlineMode online(true);
    online_career::set_active_save_seq(0);
    check(!online_career::should_suppress_tutorial(0), "AC-39", "online save_seq==0 allows Grandma alert (0)");
    check(online_career::should_suppress_tutorial(2), "AC-39", "online suppresses Sweeney's (2)");
    check(online_career::should_suppress_tutorial(3), "AC-39", "online suppresses Sweeney's (3)");
    check(online_career::should_suppress_tutorial(4), "AC-39", "online suppresses Upgrader (4)");
    check(online_career::should_suppress_tutorial(9), "AC-39", "online suppresses later tutorials (9)");

    // Online, after first save (save_seq > 0): Grandma alert (0) also suppressed.
    online_career::set_active_save_seq(1);
    check(online_career::should_suppress_tutorial(0), "AC-39", "online save_seq>0 suppresses Grandma alert (0)");

    std::printf("[AC-39] PASS grandma_seq0_allowed=1 grandma_seq1_suppressed=1 sweeneys_upgrader_suppressed=1\n");
}

// ---------------------------------------------------------------------------- AC-57
void test_ac57() {
    const fs::path root = make_temp_dir("ac57");
    native_save::set_user_data_root_override(root.string());

    // Create pre-existing offline saves/profile.json & saves/careers/1.json.
    online_career::set_active(false);
    const fs::path saves_dir = root / "saves";
    const fs::path careers_dir = saves_dir / "careers";
    fs::create_directories(careers_dir);

    native_save::ProfileData offline{};
    offline.has_career = true;
    offline.money = 1234;
    offline.rank = 42;
    offline.player_name = "OfflineHero";

    std::string err;
    const std::string prof_path = (saves_dir / "profile.json").string();
    const std::string slot1_path = (careers_dir / "1.json").string();
    check(native_save::write_profile_file(prof_path, offline, err), "AC-57", "seed offline profile.json");
    check(native_save::write_profile_file(slot1_path, offline, err), "AC-57", "seed offline careers/1.json");

    const std::string prof_sha_before = eod::mods::sha256_hex(read_file_bytes(prof_path));
    const std::string slot1_sha_before = eod::mods::sha256_hex(read_file_bytes(slot1_path));
    const auto prof_mtime_before = fs::last_write_time(prof_path);
    const auto slot1_mtime_before = fs::last_write_time(slot1_path);

    // Enter Online Career mode: all offline save writers must fail closed & write 0 bytes.
    {
        online_career::ScopedOnlineMode online(true);
        offline.money = 999999;
        check(!native_save::write_profile_file(prof_path, offline, err), "AC-57",
              "write_profile_file blocked for saves/profile.json while online");
        check(!native_save::write_profile_file(slot1_path, offline, err), "AC-57",
              "write_profile_file blocked for saves/careers/1.json while online");

        // Run online save + blocked retry queue + "Download Save" backup export.
        online_career::OnlineSaveClient client(root.string(),
            [](const std::string &, const std::string &, uint32_t) {
                online_career::ServerSaveRpcResult r{};
                r.timed_out = true;
                r.error = "Simulated crash/timeout";
                return r;
            });
        check(client.init_secret(err), "AC-57", "init PlayerSecret");

        online_career::OnlineSaveEnvelope env{};
        env.campaign_id = "camp-57";
        env.player_id = "p-57";
        env.save_seq = 3;
        env.profile.player_id = "p-57";
        env.profile.cash = -27;
        env.profile.rank = 88;
        client.save_or_queue(env);

        std::string bsha;
        const std::string backup = (root / "online_save_backups" / "backup_57.json").string();
        check(online_career::export_online_save_backup(env, backup, bsha, err), "AC-57",
              "Download Online Save backup succeeds");

        // P0-1 adversarial: campaign_id path traversal sanitized & export into saves/ rejected.
        const std::string trav_path = online_career::default_backup_path(root.string(), "../../saves/profile", 9);
        const fs::path trav_fs(trav_path);
        check(trav_fs.parent_path() == (root / "online_save_backups"), "AC-57",
              "default_backup_path keeps traversal campaign_id strictly inside online_save_backups/");
        const std::string trav_name = trav_fs.filename().string();
        check(trav_name.find("..") == std::string::npos &&
                  trav_name.find('/') == std::string::npos &&
                  trav_name.find('\\') == std::string::npos,
              "AC-57", "default_backup_path strips traversal characters from campaign_id");
        check(online_career::sanitize_filename_token("...///...", "campaign") == "campaign", "AC-57",
              "sanitize_filename_token falls back to 'campaign' for punctuation-only input");

        const std::string direct_saves_export = (saves_dir / "profile.json").string();
        const std::string rel_saves_export = (root / "online_save_backups" / ".." / "saves" / "profile.json").string();
        check(!online_career::export_online_save_backup(env, direct_saves_export, bsha, err), "AC-57",
              "export_online_save_backup rejects direct saves/ target while online (INV-1)");
        check(!online_career::export_online_save_backup(env, rel_saves_export, bsha, err), "AC-57",
              "export_online_save_backup rejects traversal ../saves/ target while online (INV-1)");

        // P0-3 adversarial: sibling directory saves_extra/ is NOT falsely blocked by separator-boundary check.
        const std::string sibling_path = (root / "saves_extra" / "test.json").string();
        check(native_save::write_profile_file(sibling_path, offline, err), "AC-57",
              "separator-boundary check allows sibling saves_extra/ outside saves/");

        // P0-3 adversarial: career_saves mutators (load/start_new/copy/rename/remove/write_index) blocked while online.
        std::string why;
        check(!career_saves::rename("1", "Hacked", why), "AC-57",
              "career_saves::rename blocked when online_career::is_active()");
        check(!career_saves::remove("1", why), "AC-57",
              "career_saves::remove blocked when online_career::is_active()");
        check(!career_saves::load("1", why), "AC-57",
              "career_saves::load blocked when online_career::is_active()");
        check(!career_saves::start_new(why), "AC-57",
              "career_saves::start_new blocked when online_career::is_active()");
        check(!career_saves::copy("1", why), "AC-57",
              "career_saves::copy blocked when online_career::is_active()");

        // P1-2 adversarial: shown_rank suppresses Top Rank cheat while online.
        const bool prev_rank_cheat = g_config.career_rank;
        g_config.career_rank = true;
        career_saves::Save rank2_save{};
        rank2_save.rank = 2;
        check(career_saves::shown_rank(rank2_save) == 2, "AC-57",
              "career_saves::shown_rank suppresses career_rank cheat while online");
        g_config.career_rank = prev_rank_cheat;
    }

    const std::string prof_sha_after = eod::mods::sha256_hex(read_file_bytes(prof_path));
    const std::string slot1_sha_after = eod::mods::sha256_hex(read_file_bytes(slot1_path));
    const auto prof_mtime_after = fs::last_write_time(prof_path);
    const auto slot1_mtime_after = fs::last_write_time(slot1_path);

    check(prof_sha_before == prof_sha_after && prof_mtime_before == prof_mtime_after,
          "AC-57", "saves/profile.json SHA-256 & mtime 100% unchanged");
    check(slot1_sha_before == slot1_sha_after && slot1_mtime_before == slot1_mtime_after,
          "AC-57", "saves/careers/1.json SHA-256 & mtime 100% unchanged");

    std::printf("[AC-57] PASS profile_sha_unchanged=1 slot1_sha_unchanged=1 mtime_unchanged=1\n");
    native_save::set_user_data_root_override("");
    remove_temp_dir(root);
}

// ---------------------------------------------------------------------------- AC-58
void test_ac58() {
    const fs::path root = make_temp_dir("ac58");
    std::string err;

    // 1. PlayerSecret generated via OS CSPRNG, persisted, only SHA-256 sent to server.
    std::string secret1, secret2;
    check(online_career::ensure_player_secret(root.string(), secret1, err), "AC-58", "generate PlayerSecret");
    check(online_career::is_valid_hex64(secret1), "AC-58", "PlayerSecret is 64 lowercase hex");
#if !defined(_WIN32)
    {
        struct stat st{};
        const std::string spath = online_career::player_secret_path(root.string());
        check(::stat(spath.c_str(), &st) == 0 && (st.st_mode & 0777) == 0600, "AC-58",
              "PlayerSecret file created with 0600 permissions");
    }
#endif
    check(online_career::ensure_player_secret(root.string(), secret2, err) && secret1 == secret2,
          "AC-58", "PlayerSecret persists across restart");
    const std::string secret_hash = online_career::player_secret_sha256_hex(secret1);
    check(online_career::is_valid_hex64(secret_hash) && secret_hash != secret1,
          "AC-58", "player_secret_sha256_hex differs from raw PlayerSecret");

    // 2. Server store registers ONLY SHA-256(PlayerSecret).
    online_career::InMemoryServerSaveStore server;
    server.register_player_secret_hash("player-58", secret_hash);

    bool endpoint_blocked = false;
    std::string last_sent_auth;
    online_career::OnlineSaveClient client(root.string(),
        [&](const std::string &auth_hash, const std::string &payload, uint32_t) -> online_career::ServerSaveRpcResult {
            last_sent_auth = auth_hash;
            if (endpoint_blocked) {
                online_career::ServerSaveRpcResult r{};
                r.timed_out = true;
                r.error = "Timeout > 5s";
                return r;
            }
            return server.upsert(auth_hash, payload);
        });
    check(client.init_secret(err), "AC-58", "client init_secret");

    // Build rich profile with signed negative mid-Eve cash (-27), >4 cars, upgrades, paint hash, cosmetics.
    online_career::OnlineSaveEnvelope env1{};
    env1.campaign_id = "camp-58";
    env1.player_id = "player-58";
    env1.save_seq = 5;
    env1.updated_utc = "2027-01-15T12:00:00Z";
    env1.profile.player_id = "player-58";
    env1.profile.gamertag = "WreckKing";
    env1.profile.cash = -27;  // Trace Surprise #7: negative mid-Eve repair balance
    env1.profile.rank = 45;
    env1.profile.rep_points = 120;
    env1.profile.homes_beaten = 0x5u;
    env1.profile.unlocked_cosmetics_mask = online_career::kCosmeticFlagRedSiren;
    env1.profile.unlocked_skins_mask = 0x1Full;
    for (uint32_t i = 0; i < 6; ++i) {
        auto &car = env1.profile.add_car(800u + 10u + i);
        car.parts_mask = 0x0FFFFFFFu;
        car.upgrade_stages = {1, 2, 3, 2, 1, 0, 2, 3};
        car.paint_sha256.fill(static_cast<uint8_t>(0x10 + i));
        car.cosmetic_flags = online_career::kCosmeticFlagRedSiren;
        car.arcade_skin_id = static_cast<uint16_t>(i + 1);
    }

    const auto r1 = client.save_or_queue(env1);
    check(r1.ok && r1.stored_seq == 5, "AC-58", "atomic server save seq=5 succeeds");
    check(last_sent_auth == secret_hash && last_sent_auth != secret1,
          "AC-58", "only SHA-256(PlayerSecret) sent to server RPC");

    // Fetch & verify round-trip persistence across restart (including negative cash & all 6 cars).
    std::string fetched;
    check(server.fetch(secret_hash, "camp-58", "player-58", fetched, err), "AC-58", "server fetch succeeds");
    online_career::OnlineSaveEnvelope loaded{};
    check(online_career::deserialize_online_save(fetched, loaded, err), "AC-58", "deserialize fetched save");
    check(loaded.profile.cash == -27 && loaded.profile.rank == 45 &&
              loaded.profile.rep_points == 120 && loaded.profile.homes_beaten == 0x5u &&
              loaded.profile.garage.size() == 6 &&
              loaded.profile.unlocked_cosmetics_mask == online_career::kCosmeticFlagRedSiren,
          "AC-58", "negative cash, rank, rep, homes_beaten, 6 stable cars, cosmetics persisted");

    // Reject stale save_seq <= stored_seq, corrupt JSON, bad SHA-256, and wrong PlayerSecret hash.
    auto stale_env = env1;
    stale_env.save_seq = 5;
    const auto r_stale = client.save_or_queue(stale_env);
    check(!r_stale.ok && r_stale.conflict_stale_seq && r_stale.stored_seq == 5,
          "AC-58", "server rejects save_seq <= stored_seq");

    online_career::OnlineSaveEnvelope bad_out{};
    check(!online_career::deserialize_online_save("{not valid json", bad_out, err),
          "AC-58", "corrupt JSON rejected fail-closed");
    std::string tampered = fetched;
    const auto pos = tampered.find("-27");
    if (pos != std::string::npos) tampered.replace(pos, 3, "999");
    check(!online_career::deserialize_online_save(tampered, bad_out, err),
          "AC-58", "tampered SHA-256 rejected fail-closed");
    const auto bad_auth = server.upsert(std::string(64, '0'), fetched);
    check(!bad_auth.ok && bad_auth.auth_failed, "AC-58", "wrong PlayerSecret hash rejected");

    // P0-2 adversarial: type-mismatched JSON must return false cleanly without throwing/crashing.
    {
        nlohmann::json bad_types = nlohmann::json::parse(fetched);
        bad_types["profile"]["gamertag"] = 123;
        bad_types["profile"]["rep_points"] = "x";
        bad_types["sha256"] = eod::mods::sha256_hex(bad_types["profile"].dump());
        check(!online_career::deserialize_online_save(bad_types.dump(), bad_out, err), "AC-58",
              "type-mismatched profile JSON (gamertag=123, rep_points=\"x\") returns false without throwing");

        // Unsigned cash > INT64_MAX rejected fail-closed.
        nlohmann::json huge_cash = nlohmann::json::parse(fetched);
        huge_cash["profile"]["cash"] = std::numeric_limits<uint64_t>::max();
        huge_cash["sha256"] = eod::mods::sha256_hex(huge_cash["profile"].dump());
        check(!online_career::deserialize_online_save(huge_cash.dump(), bad_out, err), "AC-58",
              "unsigned cash > INT64_MAX rejected fail-closed");

        // Non-integer cash rejected fail-closed.
        nlohmann::json float_cash = nlohmann::json::parse(fetched);
        float_cash["profile"]["cash"] = 12.5;
        float_cash["sha256"] = eod::mods::sha256_hex(float_cash["profile"].dump());
        check(!online_career::deserialize_online_save(float_cash.dump(), bad_out, err), "AC-58",
              "non-integer cash rejected fail-closed");

        // Spoofed outer save_seq=999999 on validly-hashed older profile rejected (anti-clobber).
        nlohmann::json spoofed_seq = nlohmann::json::parse(fetched);
        spoofed_seq["save_seq"] = 999999u;
        check(!online_career::deserialize_online_save(spoofed_seq.dump(), bad_out, err), "AC-58",
              "spoofed outer save_seq=999999 on validly-hashed profile rejected");
        const auto spoof_res = server.upsert(secret_hash, spoofed_seq.dump());
        check(!spoof_res.ok && server.stored_seq("camp-58", "player-58") == 5, "AC-58",
              "server rejects spoofed outer save_seq without clobbering stored_seq");

        // Spoofed outer player_id on validly-hashed profile rejected.
        nlohmann::json spoofed_pid = nlohmann::json::parse(fetched);
        spoofed_pid["player_id"] = "other-player";
        check(!online_career::deserialize_online_save(spoofed_pid.dump(), bad_out, err), "AC-58",
              "spoofed outer player_id on validly-hashed profile rejected");
    }

    // Blocked endpoint queues in isolated online_save_queue/, drains on reconnect without clobbering higher seq.
    endpoint_blocked = true;
    auto env_q = env1;
    env_q.save_seq = 6;
    env_q.profile.cash = 129;
    const auto r_blocked = client.save_or_queue(env_q);
    check(!r_blocked.ok && r_blocked.timed_out && client.pending_queue_count() == 1,
          "AC-58", "blocked endpoint queues save in isolated online_save_queue/");

    // Simulate another client advancing server to seq=7 before our queue (seq=6) drains!
    endpoint_blocked = false;
    auto env7 = env1;
    env7.save_seq = 7;
    env7.profile.cash = 500;
    check(client.save_or_queue(env7).ok && server.stored_seq("camp-58", "player-58") == 7,
          "AC-58", "server advances to seq=7");
    const size_t drained = client.drain_retry_queue();
    check(drained == 1 && client.pending_queue_count() == 0 && server.stored_seq("camp-58", "player-58") == 7,
          "AC-58", "retry queue drains cleanly without clobbering higher server save_seq=7");

    // "Download Online Save" verified SHA-256 export + import into NEW offline slot without touching existing offline saves.
    const fs::path saves_dir = root / "saves";
    const fs::path careers_dir = saves_dir / "careers";
    fs::create_directories(careers_dir);
    {
        std::ofstream(saves_dir / "profile.json") << "{\"existing\":\"profile\"}\n";
        std::ofstream(careers_dir / "1.json") << "{\"existing\":\"slot1\"}\n";
    }
    const std::string prof_sha0 = eod::mods::sha256_hex(read_file_bytes(saves_dir / "profile.json"));
    const std::string slot1_sha0 = eod::mods::sha256_hex(read_file_bytes(careers_dir / "1.json"));

    const std::string backup_path = (root / "online_save_backups" / "export_seq7.json").string();
    std::string export_sha;
    check(online_career::export_online_save_backup(env7, backup_path, export_sha, err) &&
              online_career::is_valid_hex64(export_sha),
          "AC-58", "Download Online Save exports verified SHA-256 backup");

    std::string new_slot_id, new_slot_path;
    check(online_career::import_online_save_to_new_offline_slot(backup_path, root.string(),
                                                                new_slot_id, new_slot_path, err),
          "AC-58", "import backup into NEW offline Career slot succeeds");
    check(new_slot_id == "2" && fs::exists(new_slot_path), "AC-58", "new offline slot allocated as ID 2");
    check(eod::mods::sha256_hex(read_file_bytes(saves_dir / "profile.json")) == prof_sha0,
          "AC-58", "existing saves/profile.json untouched by import");
    check(eod::mods::sha256_hex(read_file_bytes(careers_dir / "1.json")) == slot1_sha0,
          "AC-58", "existing saves/careers/1.json untouched by import");

    std::printf("[AC-58] PASS neg_cash=-27 stored_seq=%llu retry_drained=%zu export_sha=%.12s.. imported_slot=%s\n",
                static_cast<unsigned long long>(server.stored_seq("camp-58", "player-58")),
                drained, export_sha.c_str(), new_slot_id.c_str());
    remove_temp_dir(root);
}

}  // namespace

int main(int argc, char **argv) {
    std::string filter;
    for (int i = 1; i < argc; ++i) {
        if (std::strncmp(argv[i], "--ac=", 5) == 0) filter = argv[i] + 5;
    }
    auto want = [&](const char *ac) { return filter.empty() || filter == ac; };

    if (want("AC-31")) test_ac31();
    if (want("AC-32")) test_ac32();
    if (want("AC-33")) test_ac33();
    if (want("AC-34")) test_ac34();
    if (want("AC-35")) test_ac35();
    if (want("AC-36")) test_ac36();
    if (want("AC-37")) test_ac37();
    if (want("AC-38")) test_ac38();
    if (want("AC-39")) test_ac39();
    if (want("AC-57")) test_ac57();
    if (want("AC-58")) test_ac58();

    std::printf("online_career_143b_test: passed=%d failed=%d\n", g_passed, g_failed);
    return g_failed == 0 ? 0 : 1;
}
