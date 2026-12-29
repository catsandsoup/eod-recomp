// tools/tests/mmo_pool_limits_test.cpp - Dual-mode verification for the Wave 2
// entity / broadphase / participant-slot PS2 pool-limit family:
//
//   mode "diff"   (EOD_DIFF=all):
//     Bit-exact differential verification against real recompiled PS2 originals
//     (rec_019.c, rec_020.c, rec_035.c) for:
//       0x001D5590 PhobListInit
//       0x001D5768 PhobListShutdown
//       0x001D5B60 PhobListGetCell
//       0x001D5AF0 PhobListInsert
//       0x001D5A28 PhobListRemove
//       0x001D57A8 BroadphaseQueryCells
//       0x00177288 WorldRegisterParticipantCar
//       0x00179A08 CarGetByParticipantIndex
//       0x00177CA0 DynamicEntitiesPhysicsStep
//       0x00178258 DynamicEntitiesPostStep
//       0x001793B8 TrackRaceMidStep
//       0x00177718 WorldStepTick
//
//   mode "stress" (EOD_DIFF= unset, lifted host storage active):
//     1. 64 participant cars (>20 PS2 cap): registration, lookup, out-of-range
//        safety, TrackRaceMidStep draining all 64 slots, zero corruption of
//        adjacent guest globals at 0x004474A8+.
//     2. 640 active dynamic entities (>512 PS2 cap): full WorldStepTick ->
//        DynamicEntitiesPhysicsStep -> DynamicEntitiesPostStep pipeline, zero
//        corruption of Contact Record Pool globals at 0x003CE3E8..0x003CE3F4.
//     3. 664 broadphase entities (>512 PS2 node cap): zero "out of nodes"
//        panics, dense cluster dynamic pair deduplication across guest+host
//        nodes, mid-iteration mutation safety, NaN/Inf/extreme coordinate
//        clamping, clean removal of guest & overflow entities (including when
//        guest cell head becomes 0 while host overflow remains).
//     4. Multi-scene PhobListInit / PhobListShutdown lifecycle: balanced guest
//        heap allocations (0 leaks, 0 double-frees) and complete host overflow
//        memory reclamation at scene teardown.
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/memory.h"
#include "decomp_mmo_broadphase_scol.h"
#include "decomp_mmo_sim.h"
#include "decomp_online_sim.h"
#include "ee.h"
#include "mmo_entity_pools.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

EEState g_ee{};
VUState g_vu0{};
uint8_t *g_ram = nullptr;
uint8_t g_scratchpad[0x4000] = {};
volatile int g_ee_irq_pending = 0;
int g_ee_irq_hold = 0;

static uint8_t s_vu0_mem[0x4000] = {};
static int s_failures = 0;

uint64_t platform_time_us() { return 123456ull; }

// ---- Guest memory layout for test fixtures ----
static constexpr uint32_t kGuestWorkBytes         = 0x01000000u;  // 16 MB low work area
static constexpr uint32_t kGuestStackTop          = EE_RAM_SIZE - 0x10000u;
static constexpr uint32_t kGuestHeapCursorAddr    = 0x00500000u;  // stored in guest RAM for diff snapshot parity
static constexpr uint32_t kGuestHeapArenaBase     = 0x00510000u;
static constexpr uint32_t kGuestWorldEntityArr    = 0x00600000u;  // up to 4096 entity pointers
static constexpr uint32_t kGuestEntityPoolBase    = 0x00620000u;  // stride 0x280 per entity
static constexpr uint32_t kGuestEntityStride      = 0x280u;
static constexpr uint32_t kGuestColliderPoolBase  = 0x00780000u;  // stride 0x40 per collider
static constexpr uint32_t kGuestColliderStride    = 0x40u;
static constexpr uint32_t kGuestVtableEnt         = 0x00508000u;
static constexpr uint32_t kGuestVtableCol         = 0x00508100u;
static constexpr uint32_t kGuestQuadtreeBase      = 0x00508200u;
static constexpr uint32_t kGuestQuadtreeNodes     = 0x00508300u;
static constexpr uint32_t kGuestQuadtreeIndices   = 0x00508400u;
static constexpr uint32_t kGuestQuadtreeProps     = 0x00508500u;
static constexpr uint32_t kGuestScratchOut        = 0x00509000u;

// Fake EE virtual function addresses handled by ee_call()
static constexpr uint32_t kFnEntIsDynamic         = 0x00F00004u;
static constexpr uint32_t kFnEntPreTick           = 0x00F00008u;
static constexpr uint32_t kFnEntPostPhysics       = 0x00F0000Cu;
static constexpr uint32_t kFnEntPostFinalize      = 0x00F00010u;
static constexpr uint32_t kFnColPreStep           = 0x00F00014u;
static constexpr uint32_t kFnColCollideWith       = 0x00F00018u;

// Guest globals of interest
static constexpr uint32_t kGlobalActiveDynCount   = 0x003CDAE4u;
static constexpr uint32_t kGlobalActiveDynArr     = 0x003CDBE8u;
static constexpr uint32_t kGlobalContactCap       = 0x003CE3E8u;
static constexpr uint32_t kGlobalContactUsed      = 0x003CE3ECu;
static constexpr uint32_t kGlobalContactPtr       = 0x003CE3F0u;
static constexpr uint32_t kGlobalBroadphaseCap    = 0x003CF134u;
static constexpr uint32_t kGlobalStaticQtMain     = 0x004473FCu;
static constexpr uint32_t kGlobalStaticQtAux      = 0x00447400u;
static constexpr uint32_t kGlobalWorldEntArrPtr   = 0x00447404u;
static constexpr uint32_t kGlobalWorldEntCount    = 0x00447408u;
static constexpr uint32_t kGlobalDeferredPending  = 0x0044743Cu;
static constexpr uint32_t kGlobalParticipantSlots = 0x00447458u;
static constexpr uint32_t kGlobalAfterPartSlots   = 0x004474A8u;
static constexpr uint32_t kGlobalBroadphasePool   = 0x0048D2B0u;
static constexpr uint32_t kGlobalBroadphaseGrid   = 0x0048D2B4u;
static constexpr uint32_t kGlobalBroadphaseFree   = 0x0048D2B8u;

// Stress tracking counters (not active during diff checks)
static bool s_track_stress = false;
static int s_panic_count = 0;
static std::unordered_map<uint32_t, uint32_t> s_live_allocs;
static int s_alloc_errors = 0;
static std::set<uint32_t> s_post_physics_seen;
static std::set<uint32_t> s_post_finalize_seen;
static std::set<uint32_t> s_col_prestep_seen;
static std::set<uint32_t> s_deferred_slot_seen;
static std::set<std::pair<uint32_t, uint32_t>> s_collision_pairs;
static int s_duplicate_pairs = 0;
static bool s_mutate_cell_during_collide = false;
static uint32_t s_mutate_target_cell = 0u;
static uint32_t s_mutate_target_ent = 0u;

static void check(bool cond, const char *msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        ++s_failures;
    }
}

static inline uint32_t fb(float v) {
    FReg f;
    f.f = v;
    return f.u;
}

static void reset_guest_ram(uint32_t broadphase_node_cap = 512u) {
    std::memset(g_ram, 0, kGuestWorkBytes);
    std::memset(g_ram + kGuestStackTop - 0x40000u, 0, 0x50000u);
    std::memset(&g_ee, 0, sizeof(g_ee));
    g_ee.r[29].sd[0] = static_cast<int32_t>(kGuestStackTop);
    g_vu0.mem = s_vu0_mem;
    g_vu0.mem_mask = sizeof(s_vu0_mem) - 1u;
    MEM_SW(kGuestHeapCursorAddr, kGuestHeapArenaBase);
    MEM_SW(kGlobalBroadphaseCap, broadphase_node_cap);

    // Populate entity & collider vtables.
    MEM_SW(kGuestVtableEnt + 0x1Cu, kFnEntPostPhysics);
    MEM_SW(kGuestVtableEnt + 0x20u, kFnEntPostFinalize);
    MEM_SW(kGuestVtableEnt + 0x3Cu, kFnEntIsDynamic);
    MEM_SW(kGuestVtableEnt + 0x40u, kFnEntPreTick);

    MEM_SW(kGuestVtableCol + 0x0Cu, kFnColPreStep);
    MEM_SW(kGuestVtableCol + 0x14u, kFnColCollideWith);

    // Populate a valid empty static quadtree at kGuestQuadtreeBase.
    MEM_SW(kGuestQuadtreeBase + 0x08u, kGuestQuadtreeProps);
    MEM_SW(kGuestQuadtreeBase + 0x0Cu, kGuestQuadtreeIndices);
    MEM_SW(kGuestQuadtreeBase + 0x10u, kGuestQuadtreeNodes);
    // Root node: start=0, end=0, child_base=0 (empty leaf).
    MEM_SH(kGuestQuadtreeNodes + 0u, 0u);
    MEM_SH(kGuestQuadtreeNodes + 2u, 0u);
    MEM_SH(kGuestQuadtreeNodes + 4u, 0u);
    MEM_SW(kGlobalStaticQtMain, kGuestQuadtreeBase);
    MEM_SW(kGlobalStaticQtAux, 0u);

    s_panic_count = 0;
    s_live_allocs.clear();
    s_alloc_errors = 0;
}

static uint32_t create_test_entity(uint32_t idx, float x, float y, float z, bool is_human = false, uint8_t pad = 0) {
    const uint32_t ent = kGuestEntityPoolBase + idx * kGuestEntityStride;
    const uint32_t col = kGuestColliderPoolBase + idx * kGuestColliderStride;

    // 1 inline collider at ent+0x10, count=1 at ent+0x20
    MEM_SW(ent + 0x10u, col);
    MEM_SW(ent + 0x20u, 1u);

    // Identity 3x3 orientation at ent+0x64
    MEM_SW(ent + 0x64u, fb(1.0f));
    MEM_SW(ent + 0x74u, fb(1.0f));
    MEM_SW(ent + 0x84u, fb(1.0f));

    // World position at ent+0x88
    MEM_SW(ent + 0x88u, fb(x));
    MEM_SW(ent + 0x8Cu, fb(y));
    MEM_SW(ent + 0x90u, fb(z));

    // Entity vtable at ent+0x98
    MEM_SW(ent + 0x98u, kGuestVtableEnt);

    // Controller type at ent+0x1E0 (0x50 human, 0x51 AI) & pad at ent+0x250
    MEM_SW(ent + 0x1E0u, is_human ? 0x50u : 0x51u);
    MEM_SB(ent + 0x250u, pad);

    // Collider stores owner entity at +0x00 and vtable at +0x1C
    MEM_SW(col + 0x00u, ent);
    MEM_SW(col + 0x1Cu, kGuestVtableCol);
    return ent;
}

extern "C" {

void ee_service_interrupts(void) {}
uint8_t ee_read8_slow(uint32_t) { return 0; }
uint16_t ee_read16_slow(uint32_t) { return 0; }
uint32_t ee_read32_slow(uint32_t) { return 0; }
uint64_t ee_read64_slow(uint32_t) { return 0; }
void ee_read128_slow(uint32_t, R128 *out) { if (out) std::memset(out, 0, sizeof(*out)); }
void ee_write8_slow(uint32_t, uint8_t) {}
void ee_write16_slow(uint32_t, uint16_t) {}
void ee_write32_slow(uint32_t, uint32_t) {}
void ee_write64_slow(uint32_t, uint64_t) {}
void ee_write128_slow(uint32_t, const R128 *) {}
void ee_jump(uint32_t) { std::abort(); }

void ee_call(uint32_t fn) {
    const uint32_t a0 = g_ee.r[4].uw[0];
    const uint32_t a1 = g_ee.r[5].uw[0];
    switch (fn) {
    case kFnEntIsDynamic:
    case kFnEntPreTick:
        g_ee.r[2].sd[0] = 1;
        return;
    case kFnEntPostPhysics:
        if (s_track_stress) s_post_physics_seen.insert(a0);
        g_ee.r[2].sd[0] = 0;
        return;
    case kFnEntPostFinalize:
        if (s_track_stress) s_post_finalize_seen.insert(a0);
        g_ee.r[2].sd[0] = 0;
        return;
    case kFnColPreStep:
        if (s_track_stress) s_col_prestep_seen.insert(a0);
        g_ee.r[2].sd[0] = 0;
        return;
    case kFnColCollideWith:
        if (s_track_stress) {
            const uint32_t lo = (a0 < a1) ? a0 : a1;
            const uint32_t hi = (a0 < a1) ? a1 : a0;
            if (!s_collision_pairs.insert({lo, hi}).second) {
                ++s_duplicate_pairs;
            }
            // Exercise mid-iteration broadphase removal to prove snapshot safety.
            if (s_mutate_cell_during_collide && s_mutate_target_ent != 0u) {
                s_mutate_cell_during_collide = false;
                const EEState saved = g_ee;
                g_ee.r[4].sd[0] = static_cast<int32_t>(s_mutate_target_cell);
                g_ee.r[5].sd[0] = static_cast<int32_t>(s_mutate_target_ent);
                f_001D5A28();
                g_ee = saved;
            }
        }
        g_ee.r[2].sd[0] = 0;
        return;
    default:
        std::fprintf(stderr, "Unexpected ee_call(0x%08X)\n", fn);
        std::abort();
    }
}

// Guest heap allocator stub (cursor stored in guest RAM so diff_run snapshots it).
void f_0012E7D0(void) {
    const uint32_t size = g_ee.r[4].uw[0];
    const uint32_t aligned = (size + 15u) & ~15u;
    const uint32_t cur = MEM_LW(kGuestHeapCursorAddr);
    const uint32_t next = cur + (aligned ? aligned : 16u);
    if (next >= kGuestWorldEntityArr) {
        g_ee.r[2].sd[0] = 0;
        return;
    }
    MEM_SW(kGuestHeapCursorAddr, next);
    if (s_track_stress && !diff_in_original_side()) {
        s_live_allocs[cur] = size;
    }
    g_ee.r[2].sd[0] = static_cast<int32_t>(cur);
}

void f_0012DC38(void) {
    const uint32_t ptr = g_ee.r[4].uw[0];
    if (s_track_stress && !diff_in_original_side() && ptr != 0u) {
        auto it = s_live_allocs.find(ptr);
        if (it == s_live_allocs.end()) {
            ++s_alloc_errors;
        } else {
            s_live_allocs.erase(it);
        }
    }
    g_ee.r[2].sd[0] = 0;
}

void f_00331DF0(void) {
    ++s_panic_count;
    g_ee.r[2].sd[0] = 0;
}

// Profiler & misc simulation stubs (retail ProfilerScopeEnd 0x00335D00 is a no-op preserving $v0)
void f_00335D08(void) {}
void f_00335D00(void) {}
void f_003A5FD0(void) {
    const uint32_t dst = g_ee.r[4].uw[0];
    const uint8_t val = static_cast<uint8_t>(g_ee.r[5].uw[0] & 0xFFu);
    const uint32_t len = g_ee.r[6].uw[0];
    if (dst + len <= EE_RAM_SIZE) std::memset(g_ram + dst, val, len);
    g_ee.r[2].sd[0] = static_cast<int32_t>(dst);
}

void f_00175958(void) { g_ee.r[2].sd[0] = 0; }
void f_0021F140(void) { g_ee.r[2].sd[0] = 0; }
void f_002CE130(void) { g_ee.r[2].sd[0] = 0; }
void f_001B5840(void) { g_ee.r[2].sd[0] = 0; }
void f_00173120(void) { g_ee.r[2].sd[0] = 0; }
void f_00202FB0(void) { g_ee.r[2].sd[0] = 0; }
void f_00268CD0(void) { g_ee.r[2].sd[0] = 0; }
void f_001DA9F0(void) { g_ee.r[2].sd[0] = 0; }
void f_001F0D78(void) { g_ee.r[2].sd[0] = 0; }
void f_001DA720(void) { g_ee.r[2].sd[0] = 0; }
void f_001E8AD8(void) { g_ee.r[2].sd[0] = 0; }
void f_001380B0(void) { g_ee.r[2].sd[0] = 0; }
void f_00138170(void) { g_ee.r[2].sd[0] = 0; }
void f_00180A00(void) { g_ee.r[2].sd[0] = 0; }
void f_001B6070(void) { g_ee.r[2].sd[0] = 0; }
void f_002CE128(void) { g_ee.r[2].sd[0] = 0; }
void f_00176698(void) { g_ee.r[2].sd[0] = 0; }
void f_0012D6A0(void) { g_ee.r[2].sd[0] = 0; }
void f_00203238(void) { g_ee.r[2].sd[0] = 0; }
void f_00203248(void) { g_ee.r[2].sd[0] = 0; }
void f_001918D0(void) { g_ee.r[2].sd[0] = 0; }
void f_00333398(void) { g_ee.r[2].sd[0] = 0; }
void f_00176710(void) { g_ee.r[2].sd[0] = 0; }
void f_00165EF0(void) { g_ee.r[2].sd[0] = 0; }

// Callees of decomp_mmo_broadphase_scol.cpp
void f_001AD270(void) { g_ee.r[2].sd[0] = 0; }
void f_001BE9D0(void) { g_ee.r[2].sd[0] = 0; }
void f_001BFC98(void) { g_ee.fpr[0].f = 0.0f; }
void f_001BFCE8(void) { g_ee.r[2].sd[0] = 0; }
void f_001BFE08(void) { g_ee.r[2].sd[0] = 0; }
void f_001BFE30(void) { g_ee.r[2].sd[0] = 0; }
void f_001BFF18(void) { g_ee.r[2].sd[0] = 1; }
void f_001BFFD0(void) { g_ee.r[2].sd[0] = 0; }
void f_001C05F0(void) { g_ee.r[2].sd[0] = 0; }
void f_00128ED0(void) {
    if (s_track_stress) {
        // ProcessDeferredEventSlot passes car + 0x2B4 in $a0
        s_deferred_slot_seen.insert(g_ee.r[4].uw[0] - 0x2B4u);
    }
    g_ee.r[2].sd[0] = 0;
}
void f_00189F50(void) { g_ee.r[2].sd[0] = 0; }
void f_0018D878(void) { g_ee.r[2].sd[0] = 0; }
void f_001DA388(void) { g_ee.r[2].sd[0] = 0; }
void f_002DD5B8(void) { g_ee.r[2].sd[0] = 0; }
void f_00331E48(void) { g_ee.r[2].sd[0] = 0; }
void f_00227768(void) { g_ee.r[2].sd[0] = -1; }
void f_00227AE0(void) { g_ee.fpr[0].f = 0.0f; }

// Stubs for unused _orig symbols in linked TUs not generated by --only
void f_00190A38_orig(void) { std::abort(); }
void f_00191548_orig(void) { std::abort(); }
void f_00165E10_orig(void) { std::abort(); }
void f_001ADDD0_orig(void) { g_ee.r[2].sd[0] = 0; }
void f_001BF3F8_orig(void) {}
void f_001BEF40_orig(void) { std::abort(); }
void f_001BFA30_orig(void) { g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(0x004853E0u)); }
void f_00227878_orig(void) { std::abort(); }
void f_00227950_orig(void) { std::abort(); }
void f_00227A18_orig(void) { std::abort(); }
void f_00227830_orig(void) { std::abort(); }
void f_00217240_orig(void) { std::abort(); }
void f_00217220_orig(void) { std::abort(); }

// Bridge f_00177718 -> eod_online_sim_00177718 (normally provided by netplay_trace.cpp)
void f_00177718(void) { eod_online_sim_00177718(); }

}  // extern "C"

// ============================================================================
// Mode 1: Differential verification against real PS2 recompiled originals
// ============================================================================
static void run_diff_mode() {
    s_track_stress = false;
    mmo_pools::set_lifted_override_for_test(-1);  // auto -> disabled when EOD_DIFF=all

    // Verify 0x001D5590 across multiple pool counts (including retail 512 and small edge counts 1, 2, 3, 4)
    for (uint32_t cap : {1u, 2u, 3u, 4u, 16u, 512u}) {
        reset_guest_ram(cap);
        f_001D5590();
        check(MEM_LW(kGlobalBroadphasePool) != 0u, "diff: PhobListInit allocated node pool");
        check(MEM_LW(kGlobalBroadphaseGrid) != 0u, "diff: PhobListInit allocated 100x100 grid");
        check(MEM_LW(kGlobalBroadphaseFree) != 0u, "diff: PhobListInit built free list");
        f_001D5768();
    }

    // Retail 12-car scene diff test: init, register, get cell, insert, query, physics step, post step, remove, shutdown
    reset_guest_ram(512u);
    f_001D5590();

    constexpr uint32_t kRetailCars = 12u;
    MEM_SW(kGlobalWorldEntArrPtr, kGuestWorldEntityArr);
    MEM_SW(kGlobalWorldEntCount, kRetailCars);

    std::vector<uint32_t> cars;
    std::vector<uint32_t> cells;
    for (uint32_t i = 0; i < kRetailCars; ++i) {
        const float x = -15.0f + static_cast<float>(i % 4) * 8.0f;
        const float z = -10.0f + static_cast<float>(i / 4) * 8.0f;
        const uint32_t car = create_test_entity(i, x, 0.0f, z, i == 0, static_cast<uint8_t>(i & 3));
        cars.push_back(car);
        MEM_SW(kGuestWorldEntityArr + i * 4u, car);

        // Register participant car (0x00177288)
        g_ee.r[4].sd[0] = static_cast<int32_t>(car);
        g_ee.r[5].sd[0] = static_cast<int32_t>(i);
        f_00177288();

        // Lookup participant car (0x00179A08)
        g_ee.r[4].sd[0] = static_cast<int32_t>(i);
        f_00179A08();
        check(g_ee.r[2].uw[0] == car, "diff: CarGetByParticipantIndex matches registered car");

        // Resolve broadphase cell (0x001D5B60) and insert (0x001D5AF0)
        g_ee.r[4].sd[0] = static_cast<int32_t>(car + 0x88u);
        f_001D5B60();
        const uint32_t cell = g_ee.r[2].uw[0];
        cells.push_back(cell);

        g_ee.r[4].sd[0] = static_cast<int32_t>(cell);
        g_ee.r[5].sd[0] = static_cast<int32_t>(car);
        f_001D5AF0();

        // Query broadphase neighborhood (0x001D57A8)
        g_ee.r[4].sd[0] = static_cast<int32_t>(kGuestScratchOut);
        g_ee.r[5].sd[0] = static_cast<int32_t>(kGuestScratchOut + 0x10u);
        g_ee.r[6].sd[0] = static_cast<int32_t>(car + 0x88u);
        f_001D57A8();
        const int32_t cnt = static_cast<int32_t>(MEM_LW(kGuestScratchOut + 0x10u));
        check(cnt >= 1 && cnt <= 4, "diff: BroadphaseQueryCells count in [1..4]");
    }

    // Run full WorldStepTick (0x00177718) -> exercises WorldStepTick + TrackRaceMidStep +
    // DynamicEntitiesPhysicsStep + BroadphaseQueryCells + DynamicEntitiesPostStep under EOD_DIFF!
    MEM_SW(kGlobalDeferredPending, 1u);
    f_00177718();
    check(MEM_LW(kGlobalDeferredPending) == 0u, "diff: WorldStepTick/TrackRaceMidStep cleared pending flag");
    check(MEM_LW(kGlobalActiveDynCount) == kRetailCars, "diff: WorldStepTick built all 12 active dynamic entities");

    // Remove all cars from broadphase in mixed order (head + middle + tail)
    for (int i = static_cast<int>(kRetailCars) - 1; i >= 0; --i) {
        g_ee.r[4].sd[0] = static_cast<int32_t>(cells[static_cast<size_t>(i)]);
        g_ee.r[5].sd[0] = static_cast<int32_t>(cars[static_cast<size_t>(i)]);
        f_001D5A28();
    }

    // Shutdown broadphase (0x001D5768)
    f_001D5768();

    diff_report();
    std::printf("[mmo_pool_limits_test] diff mode complete (failures=%d)\n", s_failures);
}

// ============================================================================
// Mode 2: High-density >20-car & >512-entity stress verification
// ============================================================================
static void run_stress_mode() {
    s_track_stress = true;
    mmo_pools::set_lifted_override_for_test(1);
    check(mmo_pools::lifted_enabled(), "stress: lifted_enabled() must be true");

    // ---- Stress 1: 64 participant cars (>20 PS2 limit) + guard sentinels ----
    reset_guest_ram(512u);
    f_001D5590();

    // Paint sentinel words immediately after the 20-slot guest table (0x004474A8..0x00447560)
    constexpr uint32_t kSentinel = 0xDEADC0DEu;
    for (uint32_t off = 0u; off < 64u; ++off) {
        MEM_SW(kGlobalAfterPartSlots + off * 4u, kSentinel ^ off);
    }

    constexpr uint32_t kNumCars = 64u;
    std::vector<uint32_t> car_ptrs;
    car_ptrs.reserve(kNumCars);
    for (uint32_t i = 0; i < kNumCars; ++i) {
        const float x = -100.0f + static_cast<float>(i % 8) * 25.0f;
        const float z = -100.0f + static_cast<float>(i / 8) * 25.0f;
        const uint32_t car = create_test_entity(i, x, 0.0f, z, i < 4, static_cast<uint8_t>(i & 3));
        car_ptrs.push_back(car);

        g_ee.r[4].sd[0] = static_cast<int32_t>(car);
        g_ee.r[5].sd[0] = static_cast<int32_t>(i);
        f_00177288();
    }

    // Verify zero corruption of adjacent guest RAM after 0x004474A4
    for (uint32_t off = 0u; off < 64u; ++off) {
        check(MEM_LW(kGlobalAfterPartSlots + off * 4u) == (kSentinel ^ off),
              "stress1: adjacent guest RAM past 20-slot participant table untouched");
    }

    // Verify all 64 slots resolve accurately, and out-of-range slots return 0 safely
    for (uint32_t i = 0; i < kNumCars; ++i) {
        g_ee.r[4].sd[0] = static_cast<int32_t>(i);
        f_00179A08();
        check(g_ee.r[2].uw[0] == car_ptrs[i], "stress1: CarGetByParticipantIndex resolves 64-car slot");
    }
    for (int32_t bad_slot : {-1, -999, 64, 128, 99999}) {
        g_ee.r[4].sd[0] = bad_slot;
        f_00179A08();
        check(g_ee.r[2].uw[0] == 0u, "stress1: out-of-range participant lookup returns 0 safely");
    }

    // Verify TrackRaceMidStep (0x001793B8) drains ALL 64 participant car slots
    s_deferred_slot_seen.clear();
    MEM_SW(kGlobalDeferredPending, 1u);
    f_001793B8();
    check(s_deferred_slot_seen.size() == kNumCars, "stress1: TrackRaceMidStep drained all 64 car slots");
    for (uint32_t car : car_ptrs) {
        check(s_deferred_slot_seen.count(car) == 1u, "stress1: every car slot [0..63] processed");
    }

    // ---- Stress 2 & 3: 640 dynamic entities (>512 active-dyn & >512 broadphase node caps) ----
    // Paint Contact Record Pool globals (0x003CE3E8..0x003CE3F4) immediately after 0x003CDBE8[512]
    constexpr uint32_t kContactCapSentinel  = 0x00000200u;
    constexpr uint32_t kContactUsedSentinel = 0x00000042u;
    constexpr uint32_t kContactPtrSentinel  = 0x0055AA10u;
    MEM_SW(kGlobalContactCap,  kContactCapSentinel);
    MEM_SW(kGlobalContactUsed, kContactUsedSentinel);
    MEM_SW(kGlobalContactPtr,  kContactPtrSentinel);

    constexpr uint32_t kTotalEntities = 640u;  // 64 cars + 576 dynamic props/debris
    MEM_SW(kGlobalWorldEntArrPtr, kGuestWorldEntityArr);
    MEM_SW(kGlobalWorldEntCount, kTotalEntities);

    std::vector<uint32_t> all_ents;
    std::vector<uint32_t> all_cells;
    all_ents.reserve(kTotalEntities);
    all_cells.reserve(kTotalEntities);

    for (uint32_t i = 0; i < kTotalEntities; ++i) {
        // Place entities 0..15 AND entities 512..527 into the EXACT SAME dense demolition cluster at (10, 0, 10)
        // so guest-node entities (0..15) collide with host-overflow entities (512..527)!
        float x = 0.0f;
        float z = 0.0f;
        if (i < 16u || (i >= 512u && i < 528u)) {
            x = 10.0f + static_cast<float>(i & 3u) * 0.5f;
            z = 10.0f + static_cast<float>((i >> 2) & 3u) * 0.5f;
        } else {
            // Spread remaining entities across distinct cells so they don't blow up O(N^2) test runtime
            const uint32_t cell_i = (i * 7u) % 2500u;
            x = -900.0f + static_cast<float>(cell_i % 50u) * 35.0f;
            z = -900.0f + static_cast<float>(cell_i / 50u) * 35.0f;
        }
        const uint32_t ent = (i < kNumCars) ? car_ptrs[i] : create_test_entity(i, x, 0.0f, z);
        if (i < kNumCars) {
            MEM_SW(ent + 0x88u, fb(x));
            MEM_SW(ent + 0x90u, fb(z));
        }
        all_ents.push_back(ent);
        MEM_SW(kGuestWorldEntityArr + i * 4u, ent);

        // Register in broadphase spatial hash grid
        g_ee.r[4].sd[0] = static_cast<int32_t>(ent + 0x88u);
        f_001D5B60();
        const uint32_t cell = g_ee.r[2].uw[0];
        check(cell != 0u, "stress3: PhobListGetCell returned valid cell");
        all_cells.push_back(cell);

        g_ee.r[4].sd[0] = static_cast<int32_t>(cell);
        g_ee.r[5].sd[0] = static_cast<int32_t>(ent);
        f_001D5AF0();
    }

    check(s_panic_count == 0, "stress3: inserting 640 entities (>512 PS2 cap) triggered 0 panics");
    const mmo_pools::PoolStats st_mid = mmo_pools::stats();
    check(st_mid.broadphase_guest_live == 512u, "stress3: guest broadphase pool filled cleanly to 512");
    check(st_mid.broadphase_overflow_live == (kTotalEntities - 512u),
          "stress3: remaining 128 entities spilled cleanly to host broadphase overflow");

    // Run full WorldStepTick (0x00177718) -> builds 640 active dynamic entities -> runs
    // DynamicEntitiesPhysicsStep (0x00177CA0) + DynamicEntitiesPostStep (0x00178258)
    s_post_physics_seen.clear();
    s_post_finalize_seen.clear();
    s_col_prestep_seen.clear();
    s_collision_pairs.clear();
    s_duplicate_pairs = 0;

    // Also test mid-iteration broadphase removal safety during collision traversal!
    s_mutate_cell_during_collide = true;
    s_mutate_target_cell = all_cells[527];
    s_mutate_target_ent = all_ents[527];

    f_00177718();

    // Contact Record Pool metadata right after 0x003CDBE8[512] MUST be intact!
    check(MEM_LW(kGlobalContactCap) == kContactCapSentinel,
          "stress2: ContactPool capacity (0x003CE3E8) untouched after 640 active entities");
    check(MEM_LW(kGlobalContactPtr) == kContactPtrSentinel,
          "stress2: ContactPool pointer (0x003CE3F0) untouched after 640 active entities");
    check(mmo_pools::active_dyn_count() == static_cast<int32_t>(kTotalEntities),
          "stress2: active_dyn_count equals 640");
    check(s_col_prestep_seen.size() == kTotalEntities,
          "stress2: all 640 entities ran Collider::PreStep");
    check(s_post_physics_seen.size() == kTotalEntities,
          "stress2: all 640 entities ran PostPhysicsUpdate");
    check(s_post_finalize_seen.size() == kTotalEntities,
          "stress2: all 640 entities ran PostStepFinalize");

    // Verify guest-vs-overflow collision pairs in the (10, 10) dense cluster were detected & deduplicated!
    const uint32_t col_guest0 = MEM_LW(all_ents[0] + 0x10u);
    const uint32_t col_over0  = MEM_LW(all_ents[512] + 0x10u);
    const uint32_t col_over1  = MEM_LW(all_ents[513] + 0x10u);
    check(s_collision_pairs.count({col_guest0, col_over0}) == 1u,
          "stress3: guest-node entity collided with host-overflow entity");
    check(s_collision_pairs.count({col_over0, col_over1}) == 1u,
          "stress3: host-overflow entity collided with host-overflow entity");
    check(s_duplicate_pairs == 0,
          "stress3: dynamic pair deduplication produced 0 duplicate collisions");

    // Re-insert entity 527 (which was removed mid-iteration) so removal sweep below removes all 640 cleanly
    g_ee.r[4].sd[0] = static_cast<int32_t>(all_cells[527]);
    g_ee.r[5].sd[0] = static_cast<int32_t>(all_ents[527]);
    f_001D5AF0();

    // Remove ALL guest entities [0..511] FIRST so cell heads become NULL while host overflow [512..639]
    // still holds entities, then remove [512..639] -> proves null-cell-head overflow removal safety!
    for (uint32_t i = 0; i < kTotalEntities; ++i) {
        g_ee.r[4].sd[0] = static_cast<int32_t>(all_cells[i]);
        g_ee.r[5].sd[0] = static_cast<int32_t>(all_ents[i]);
        f_001D5A28();
    }
    check(s_panic_count == 0, "stress3: removing all 640 entities (guest-first then overflow) caused 0 panics");
    const mmo_pools::PoolStats st_empty = mmo_pools::stats();
    check(st_empty.broadphase_guest_live == 0u, "stress3: guest live count returned to 0");
    check(st_empty.broadphase_overflow_live == 0u, "stress3: overflow live count returned to 0");
    check(st_empty.broadphase_overflow_buckets == 0u, "stress3: empty overflow buckets erased");

    // ---- Stress 4: Extreme / NaN / Inf coordinates & null-grid bounds safety ----
    const float bad_coords[] = {
        -1e9f, 1e9f,
        std::numeric_limits<float>::quiet_NaN(),
        std::numeric_limits<float>::infinity(),
        -std::numeric_limits<float>::infinity(),
    };
    const uint32_t grid_base = MEM_LW(kGlobalBroadphaseGrid);
    const uint32_t grid_end = grid_base + mmo_pools::kBroadphaseGridCellCount * 4u;
    for (float c : bad_coords) {
        MEM_SW(kGuestScratchOut + 0x40u, fb(c));
        MEM_SW(kGuestScratchOut + 0x44u, 0u);
        MEM_SW(kGuestScratchOut + 0x48u, fb(c));
        g_ee.r[4].sd[0] = static_cast<int32_t>(kGuestScratchOut + 0x40u);
        f_001D5B60();
        const uint32_t cell = g_ee.r[2].uw[0];
        check(cell >= grid_base && cell < grid_end, "stress4: PhobListGetCell clamped extreme/NaN coord in bounds");

        g_ee.r[4].sd[0] = static_cast<int32_t>(kGuestScratchOut);
        g_ee.r[5].sd[0] = static_cast<int32_t>(kGuestScratchOut + 0x10u);
        g_ee.r[6].sd[0] = static_cast<int32_t>(kGuestScratchOut + 0x40u);
        f_001D57A8();
        const int32_t cnt = static_cast<int32_t>(MEM_LW(kGuestScratchOut + 0x10u));
        check(cnt >= 1 && cnt <= 4, "stress4: BroadphaseQueryCells clamped extreme/NaN coord");
        for (int32_t ci = 0; ci < cnt; ++ci) {
            const uint32_t qc = MEM_LW(kGuestScratchOut + static_cast<uint32_t>(ci) * 4u);
            check(qc >= grid_base && qc < grid_end, "stress4: BroadphaseQueryCells cell ptr in bounds");
        }
    }

    // ---- Stress 5: Scene teardown & multi-scene memory reclamation + balanced heap ----
    f_001D5768();
    check(s_live_allocs.empty() && s_alloc_errors == 0,
          "stress5: guest heap allocations balanced (0 leaks, 0 double-frees)");

    const mmo_pools::PoolStats st_released = mmo_pools::stats();
    check(st_released.active_dyn_overflow_size == 0u && st_released.active_dyn_overflow_capacity == 0u,
          "stress5: active_dyn host overflow released on scene teardown");
    check(st_released.participant_overflow_size == 0u && st_released.participant_overflow_capacity == 0u,
          "stress5: participant host overflow released on scene teardown");
    check(st_released.broadphase_overflow_live == 0u && st_released.broadphase_overflow_buckets == 0u,
          "stress5: broadphase host overflow released on scene teardown");

    // Null-grid guard check after shutdown
    MEM_SW(kGlobalBroadphaseGrid, 0u);
    g_ee.r[4].sd[0] = static_cast<int32_t>(kGuestScratchOut + 0x40u);
    f_001D5B60();
    check(g_ee.r[2].uw[0] == 0u, "stress5: PhobListGetCell returns 0 safely when grid is null");

    g_ee.r[4].sd[0] = static_cast<int32_t>(kGuestScratchOut);
    g_ee.r[5].sd[0] = static_cast<int32_t>(kGuestScratchOut + 0x10u);
    g_ee.r[6].sd[0] = static_cast<int32_t>(kGuestScratchOut + 0x40u);
    f_001D57A8();
    check(MEM_LW(kGuestScratchOut + 0x10u) == 0u, "stress5: BroadphaseQueryCells sets count=0 when grid is null");

    std::printf("[mmo_pool_limits_test] stress mode complete: 64 cars, %u dynamic entities, %zu collision pairs, 0 panics, 0 heap errors (failures=%d)\n",
                kTotalEntities, s_collision_pairs.size(), s_failures);
}

int main(int argc, char **argv) {
    if (argc != 2 || (std::strcmp(argv[1], "diff") != 0 && std::strcmp(argv[1], "stress") != 0)) {
        std::fprintf(stderr, "Usage: %s <diff|stress>\n", argv[0]);
        return 2;
    }

    std::vector<uint8_t> memory(EE_RAM_SIZE, 0u);
    g_ram = memory.data();

    if (std::strcmp(argv[1], "diff") == 0) {
        run_diff_mode();
    } else {
        run_stress_mode();
    }

    return s_failures == 0 ? 0 : 1;
}
