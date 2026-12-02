// Headless C++17 test for Phase 2 w3b-modes-trailers-chains:
// Trailer hitch->DNF + lap freeze, Chain pair elimination, GREEN->HUMAN control lock,
// Battle Royale storm warning/elimination (LOG-001), and prop attachment reset (LOG-006).
#include "../../src/netplay_modes_sync.h"

#include <cassert>
#include <cstdio>

using namespace netplay::modes_sync;

int main() {
    ModeSyncEngine host, guest;

    // 1. Trailer Race (mode 2): hitch intact through soak, then detach -> immediate DNF + lap freeze.
    host.reset(10, netplay::v3::ModeSyncKind::Trailer, 2);
    guest.reset(10, netplay::v3::ModeSyncKind::Trailer, 2);
    host.init_slot(0, true, true);
    host.init_slot(1, true, true);
    guest.init_slot(0, true, true);
    guest.init_slot(1, true, true);
    assert(host.slot_state(0).prop_attachment_mask == 0); // LOG-006

    host.on_green_flag(60);
    guest.on_green_flag(60);
    assert(host.should_block_autopilot(0)); // LOG-003 / ASSERT-HUMAN-CONTROL
    assert(guest.should_block_autopilot(1));

    host.update_slot_lap(1, 2);
    host.update_trailer_hitch(1, false, 210, 2);
    assert(!host.trailer(1).hitch_intact);
    assert(host.slot_state(1).is_dnf);
    host.update_slot_lap(1, 3); // must freeze at 2!
    assert(host.slot_state(1).lap == 2);

    const auto pkt = host.build_trailer_packet(1, 210);
    guest.apply_trailer_packet(pkt);
    assert(!guest.trailer(1).hitch_intact);
    assert(guest.slot_state(1).is_dnf);

    // 2. Chain Race (mode 37): either car wrecked -> BOTH eliminated.
    host.reset(11, netplay::v3::ModeSyncKind::ChainRace, 37);
    guest.reset(11, netplay::v3::ModeSyncKind::ChainRace, 37);
    host.init_slot(0, true, false);
    host.init_slot(1, true, false);
    host.init_chain_pair(0, 1, 6.5f);
    host.on_car_wrecked(0, 300);
    assert(host.slot_state(0).is_dnf && host.slot_state(1).is_dnf);
    for (const auto &cp : host.build_chain_packets(300)) guest.apply_chain_packet(cp);
    assert(guest.slot_state(0).is_dnf && guest.slot_state(1).is_dnf);

    // 3. Battle Royale (LOG-001): outside-storm HUD warning + elimination banner.
    host.reset(12, netplay::v3::ModeSyncKind::BattleRoyale, 36);
    host.init_slot(0, true, false);
    host.update_battle_royale_local(0, 65.0f, 40.0f, 5);
    assert(host.br_hud().local_outside_storm);
    assert(host.br_hud().warning_banner.find("OUTSIDE STORM") != std::string::npos);
    host.sync_slot_damage(0, 1.0f, 10, true);
    host.update_battle_royale_local(0, 65.0f, 40.0f, 4);
    assert(host.br_hud().local_eliminated);
    assert(host.br_hud().warning_banner.find("ELIMINATED") != std::string::npos);

    std::puts("PASS netplay_modes_sync_test");
    return 0;
}
