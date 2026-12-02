// Headless server core & cross-platform online invariant test suite.
// Links ONLY eod_headless_server_core (zero Vulkan/D3D11/SDL/ImGui/audio/EE
// runtime dependencies) to verify headless dedicated-server compilation and
// runtime invariants across Windows, macOS, and Linux.
// Include Winsock/POSIX socket headers before EE register macros (`#define R g_ee.r`).
#include "netplay_relay.h"
#include "core/memory.h"
#include "netplay_car.h"
#include "netplay_event_completion.h"
#include "netplay_invariants.h"
#include "netplay_wire.h"

#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

// Minimal EE RAM stubs required by netplay_car.cpp in headless unit builds.
uint8_t *g_ram = nullptr;
static std::vector<uint8_t> g_test_ram(EE_RAM_SIZE, 0);
extern "C" uint8_t ee_read8_slow(uint32_t a) { return g_ram[a]; }
extern "C" void ee_write8_slow(uint32_t a, uint8_t v) { g_ram[a] = v; }
extern "C" uint16_t ee_read16_slow(uint32_t a) { uint16_t v; std::memcpy(&v, g_ram + a, 2); return v; }
extern "C" void ee_write16_slow(uint32_t a, uint16_t v) { std::memcpy(g_ram + a, &v, 2); }
extern "C" uint32_t ee_read32_slow(uint32_t a) { uint32_t v; std::memcpy(&v, g_ram + a, 4); return v; }
extern "C" void ee_write32_slow(uint32_t a, uint32_t v) { std::memcpy(g_ram + a, &v, 4); }
extern "C" uint64_t ee_read64_slow(uint32_t a) { uint64_t v; std::memcpy(&v, g_ram + a, 8); return v; }
extern "C" void ee_write64_slow(uint32_t a, uint64_t v) { std::memcpy(g_ram + a, &v, 8); }

namespace {

void require(bool ok, const char *msg) {
    if (!ok) {
        std::fprintf(stderr, "[netplay_server_core_test] FAIL: %s\n", msg);
        std::exit(1);
    }
}

struct TestRosterSlot {
    uint32_t driver = 0;
    uint32_t vehicle = 0;
    uint8_t owner = 0xFF;
};

void test_lobby_capacity_invariants() {
    using namespace netplay;
    // Solo host in lobby must never lower capacity below 2 (otherwise no guest can join).
    require(clamp_lobby_capacity(1, 0) == 2u, "solo host floor is 2");
    require(clamp_lobby_capacity(0, 0) == 2u, "zero desired clamps to 2");
    require(clamp_lobby_capacity(-5, 0) == 2u, "negative desired clamps to 2");
    require(clamp_lobby_capacity(2, 0) == 2u, "exact 2 preserved");
    require(clamp_lobby_capacity(16, 0) == 16u, "max 16 preserved");
    require(clamp_lobby_capacity(24, 0) == 16u, "above 16 clamps to 16");

    // With connected guests, floor is 1 + connected_guests.
    require(clamp_lobby_capacity(2, 3) == 4u, "3 guests require capacity >= 4");
    require(clamp_lobby_capacity(10, 3) == 10u, "capacity above connected count preserved");
    require(clamp_lobby_capacity(5, 15) == 16u, "full 16-player lobby clamps to 16");
    require(clamp_lobby_capacity(20, 20) == 16u, "excessive guests still cap at 16");
}

void test_bot_count_and_grid_size_invariants() {
    using namespace netplay;
    // 1v1 human battle always returns -1 (event default).
    require(resolve_event_ai_count(true, 0, 2, 2) == -1, "human battle returns -1");
    require(resolve_event_ai_count(true, 16, 16, 2) == -1, "human battle ignores FILL TO MAX");

    // OFF (0) -> 0 AI bots.
    require(resolve_event_ai_count(false, 0, 16, 4) == 0, "OFF returns 0 bots");

    // Explicit 1..15 clamped to remaining seats (16 - humans).
    require(resolve_event_ai_count(false, 4, 16, 2) == 4, "2 humans + 4 AI fits");
    require(resolve_event_ai_count(false, 15, 16, 4) == 12, "4 humans + 15 AI clamps to 12");
    require(resolve_event_ai_count(false, 8, 16, 16) == 0, "16 humans leaves 0 AI seats");

    // FILL TO MAX (16) respects host lobby_capacity.
    require(resolve_event_ai_count(false, 16, 8, 3) == 5, "FILL TO MAX with cap 8 and 3 humans -> 5 AI");
    require(resolve_event_ai_count(false, 16, 16, 1) == 15, "FILL TO MAX with cap 16 and 1 human -> 15 AI");
    require(resolve_event_ai_count(false, 16, 4, 4) == 0, "FILL TO MAX with full cap 4 -> 0 AI");

    // Wire byte validation for K_START.
    for (uint32_t b = 0; b <= 15; ++b) require(valid_start_ai_byte(b), "0..15 valid start AI byte");
    for (uint32_t b = 16; b <= 253; ++b) require(!valid_start_ai_byte(b), "16..253 invalid start AI byte");
    require(valid_start_ai_byte(0xFEu), "0xFE legacy fallback valid");
    require(valid_start_ai_byte(0xFFu), "0xFF event default valid");

    // Host and guest must compute identical event_ai_count for all valid configs.
    const uint16_t mask_3_guests = (1u << 1) | (1u << 2) | (1u << 3); // 4 humans total
    const int host_fill = resolve_event_ai_count(false, 16, 12, 4);
    const int guest_explicit = resolve_guest_start_ai_count(static_cast<uint32_t>(host_fill), false, 16, 12, mask_3_guests);
    const int guest_legacy = resolve_guest_start_ai_count(0xFEu, false, 16, 12, mask_3_guests);
    require(host_fill == 8 && guest_explicit == 8 && guest_legacy == 8, "host/guest FILL TO MAX parity");
    require(resolve_guest_start_ai_count(0xFFu, true, 0, 2, 1u << 1) == -1, "guest 0xFF -> -1");
    require(resolve_guest_start_ai_count(15u, false, 15, 16, mask_3_guests) == 12, "guest explicit byte clamped to remaining seats");

    // Event grid driver caps: normal/Battle = 16, trailer race (0x800) = 8 drivers (+ 8 trailers = 16 vehicles).
    constexpr uint32_t kNormalRace = 0x00002110u;
    constexpr uint32_t kBattle = 0x18000224u;
    constexpr uint32_t kTrailerRace = 0x00002B02u;
    require(max_drivers_for_event(kNormalRace) == 16u, "normal race cap 16");
    require(max_drivers_for_event(kBattle) == 16u, "battle cap 16");
    require(max_drivers_for_event(kTrailerRace) == 8u, "trailer race driver cap 8");
    require(resolve_grid_driver_count(1, 3, 12, kBattle) == 16u, "1+3+12=16 in battle");
    require(resolve_grid_driver_count(1, 3, 15, kBattle) == 16u, "battle clamped to 16");
    require(resolve_grid_driver_count(1, 3, 10, kTrailerRace) == 8u, "trailer race clamped to 8 drivers");
    require(resolve_grid_driver_count(1, 1, 0, kNormalRace) == 2u, "2 humans 0 AI = 2");
}

void test_roster_validation() {
    using namespace netplay;
    // Empty and oversized rosters rejected.
    std::vector<TestRosterSlot> empty;
    require(!validate_guest_roster(empty, 1), "empty roster rejected");

    std::vector<TestRosterSlot> too_large(17);
    too_large[0].owner = 0;
    too_large[1].owner = 1;
    require(!validate_guest_roster(too_large, 1), ">16 roster rejected");

    // Valid 4-slot mixed human + AI roster.
    std::vector<TestRosterSlot> ok(4);
    ok[0].owner = 0;
    ok[1].owner = 2;
    ok[2].owner = 0xFF;
    ok[3].owner = 0xFF;
    require(validate_guest_roster(ok, 2), "valid mixed roster accepted");
    require(!validate_guest_roster(ok, 3), "roster missing local guest rejected");
    require(!validate_guest_roster(ok, 0), "guest local_id=0 rejected");

    // Duplicate human owner rejected.
    auto dup = ok;
    dup[2].owner = 2;
    require(!validate_guest_roster(dup, 2), "duplicate human owner rejected");

    // Missing host rejected.
    auto no_host = ok;
    no_host[0].owner = 0xFF;
    require(!validate_guest_roster(no_host, 2), "missing host owner 0 rejected");

    // Out-of-range non-AI owner rejected.
    auto bad_owner = ok;
    bad_owner[3].owner = 16;
    require(!validate_guest_roster(bad_owner, 2), "owner >= 16 rejected");
}

void test_deterministic_tick_boundaries() {
    using namespace netplay;
    ServerTickGate gate;
    require(gate.step_allowed(), "offline idle allows steps");
    require(!gate.advance_tick(), "offline idle does not advance online tick");

    gate.begin_event(1);
    require(!gate.step_allowed(), "unbound event blocks simulation steps");
    require(!gate.advance_tick(), "unbound event cannot advance tick");

    gate.mark_bound_and_go();
    require(gate.step_allowed(), "bound + GO allows simulation steps");
    require(gate.tick == 0 && !gate.should_publish_snapshot(), "tick 0 does not publish snapshot");

    // Tick 1: odd -> no 30 Hz snapshot, half-rate parity = 1.
    require(gate.advance_tick() && gate.tick == 1, "tick 1 advances");
    require(!gate.should_publish_snapshot(), "odd tick skips 30 Hz snapshot");
    require(gate.half_rate_parity() == 1u, "odd tick half-rate parity is 1");

    // Tick 2: even -> publishes 30 Hz snapshot, half-rate parity = 0.
    require(gate.advance_tick() && gate.tick == 2, "tick 2 advances");
    require(gate.should_publish_snapshot(), "even tick publishes 30 Hz snapshot");
    require(gate.half_rate_parity() == 0u, "even tick half-rate parity is 0");

    // Showing results immediately closes the step gate and stops tick/snapshot publication.
    gate.show_results();
    require(!gate.step_allowed(), "results screen blocks simulation steps");
    require(!gate.advance_tick() && gate.tick == 2, "results screen stops tick advance");
    require(!gate.should_publish_snapshot(), "results screen stops snapshot publish");

    // Clean rematch reset.
    gate.end_event();
    require(gate.step_allowed() && gate.tick == 0, "end_event resets gate");
    gate.begin_event(2);
    gate.abort();
    gate.mark_bound_and_go();
    require(!gate.step_allowed(), "aborted event cannot become bound/go");
}

void test_headless_tick_scheduler() {
    using namespace netplay;
    HeadlessTickScheduler sched;
    sched.reset();
    require(sched.pump(1000000ull) == 0u, "first pump anchors clock without burst");
    require(sched.pump(1010000ull) == 0u, "10ms < 16.667ms -> 0 steps");
    require(sched.pump(1016667ull) == 1u, "16.667ms -> exactly 1 step");
    require(sched.pump(1050001ull) == 2u, "33.334ms -> exactly 2 steps");

    // Backwards clock jump must never underflow or burst.
    require(sched.pump(1040000ull) == 0u, "backwards clock produces 0 steps");
    require(sched.pump(1056667ull) == 1u, "clock resumes cleanly after backwards jump");

    // Multi-second stall must cap at max_catchup_steps (4) and shed excess backlog.
    require(sched.pump(5056667ull) == HeadlessTickScheduler::kDefaultMaxCatchupSteps, "stall capped at max_catchup_steps");
    require(sched.pump(5056668ull) == 0u, "excess backlog shed after stall");
}

void test_headless_wire_and_relay_smoke() {
    using namespace netplay;
    g_ram = g_test_ram.data();

    // Verify wire car round-trip and Remote timeline inside headless core library.
    netplay_car::State src{};
    src.pose[9] = 12.5f; src.pose[10] = 0.4f; src.pose[11] = -34.25f;
    src.vel[0] = 18.0f; src.vel[2] = -4.0f;
    src.gas = 0.8f; src.gear = 3; src.damage = 0.35f; src.damage_stage = 2; src.warp_gen = 1;

    Writer w;
    put_car(w, 5, 120, src);
    Reader r(w.b.data(), w.b.size());
    uint8_t slot = 0;
    uint32_t tick = 0;
    netplay_car::State dst{};
    require(get_car(r, slot, tick, dst) && r.p == r.e, "headless put_car/get_car round-trip");
    require(slot == 5 && tick == 120 && dst.damage_stage == 2 && dst.warp_gen == 1, "headless car fields preserved");

    netplay_car::Remote remote;
    remote.push(tick, dst);
    require(remote.ready() && !remote.stalled(), "headless Remote timeline ready");
    const auto shown = remote.advance(100, 0.f, 40);
    require(std::fabs(shown.pose[9] - src.pose[9]) < 0.1f, "headless Remote advance matches pose");

    // Verify GarageRelay address tagging compiles and works headlessly on all OSes.
    GarageRelay relay;
    const sockaddr_in relayed_peer = relay.peer(42);
    require(GarageRelay::relayed(relayed_peer), "GarageRelay tags synthetic relayed sockaddr");
}

} // namespace

int main() {
    test_lobby_capacity_invariants();
    test_bot_count_and_grid_size_invariants();
    test_roster_validation();
    test_deterministic_tick_boundaries();
    test_headless_tick_scheduler();
    test_headless_wire_and_relay_smoke();
    std::puts("netplay_server_core_test: all cross-platform lobby/grid/bot/tick/headless invariants PASSED");
    return 0;
}
