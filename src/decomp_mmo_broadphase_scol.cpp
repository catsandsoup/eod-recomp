// decomp_mmo_broadphase_scol.cpp - Behaviorally exact C++ decompilation of
// SLUS_209.10's MMO spatial broadphase, SCOL static/dynamic terrain sampling,
// post-physics contact flush, deferred event slot processor, and snapshot/replay
// pipeline:
//
//   0x001D57A8  BroadphaseQueryCells (154 lines, 0 callees)
//               100x100 spatial-hash grid (20m cells covering [-1000, +1000)m)
//               returning 1, 2, or 4 cell head pointers within +/-6.0m of XZ.
//   0x001ADDD0  PostPhysicsContactFlush (4 lines, 1 callee: 0x001AD270)
//               Tail-call thunk into the contact solver flush pass.
//   0x001BF3F8  SnapshotCaptureEntities (6 lines, 0 callees)
//               Stripped retail stub (reserves/releases 0x2210-byte stack frame).
//   0x001BEF40  ReplayApplyEntities (194 lines, 9 direct callees + virtual calls)
//               Interpolates two 0x2200-byte replay snapshots across active
//               dynamic entities, replays discrete snapshot events (0..15),
//               and signals end-of-replay via 0x00176710.
//   0x001BFA30  IsReplayOrOverrideActive (6 lines, 0 callees)
//               Returns g_ReplayOrOverrideActive (0x004853E0).
//   0x00189E80  ProcessDeferredEventSlot (51 lines, 6 direct callees + virtual)
//               Updates car deferred collision/damage state and triggers
//               driver notification / wreck follow-up (0x00189F50).
//   0x00227950  ScolQueryStaticGround (52 lines, 2 callees: 0x00227768, 0x00227AE0)
//               Static SCOL track terrain sampler: locates cached/new sector
//               polygon, evaluates ground height Y, and outputs normal & material.
//   0x00227830  ScolGetSectorDynamicMask (11 lines, 0 callees)
//               Returns the 16-bit dynamic overlay bitmask (+0x1E) for a SCOL
//               sector record (32-byte stride at scol+0x04).
//   0x00217240  QueryDynamicOverlayGround (83 lines, 0 direct callees + virtual)
//               Tests up to 16 dynamic collision overlays (bridges/ramps at
//               0x00496228) selected by bitmask via vtable+0x10.
//   0x00217220  GetGlobalDynamicCollisionMask (6 lines, 0 callees)
//               Returns g_GlobalDynamicCollisionMask (0x003D1C70).
//
// Every replacement mirrors exact PS2 EE FPU ops (fadd_ps2, fsub_ps2, fmul_ps2,
// fcvtw_ps2), guest call order, return addresses ($ra), stack frames, and $v0
// exit values so EOD_DIFF proves 0 mismatches against the recompiled originals.
//
// Full ledger, struct maps & STAR handoff: docs/DECOMP_MMO_BROADPHASE_SCOL.md.
#include "decomp_mmo_broadphase_scol.h"

#include "core/diff_harness.h"
#include "ee.h"
#include "mmo_entity_pools.h"
#include "vfs/custom_map.h"

#include <bit>
#include <cstdint>

extern "C" {
// ---- Recompiled originals (config/hle.txt `wrap` entries) ----
void f_001D57A8_orig(void);
void f_001ADDD0_orig(void);
void f_001BF3F8_orig(void);
void f_001BEF40_orig(void);
void f_001BFA30_orig(void);
void f_00189E80_orig(void);
void f_00227878_orig(void);
void f_00227950_orig(void);
void f_00227A18_orig(void);
void f_00227830_orig(void);
void f_00217240_orig(void);
void f_00217220_orig(void);

// ---- Guest callees (invoked via public symbols so hooks/traces/nested diffs apply) ----
// PostPhysicsContactFlush (0x001ADDD0):
void f_001AD270(void);  // ContactSolverFlush()

// ReplayApplyEntities (0x001BEF40):
void f_00176710(void);  // ReplaySignalEnd()
void f_001BE9D0(void);  // ReplayApplyHeader(snap_a, snap_b, f12=interp_t)
void f_001BFC98(void);  // ReplayComputeInterpAlpha(replay, clock) -> $f0
void f_001BFCE8(void);  // ReplayFindFrameIndex(replay, clock) -> idx
void f_001BFE08(void);  // ReplayGetNextEntry(replay, idx) -> entry*
void f_001BFE30(void);  // ReplayGetEntry(replay, idx) -> entry*
void f_001BFF18(void);  // ReplayIsAtEnd(replay, clock) -> bool
void f_001BFFD0(void);  // ReplayHasValidRange(replay) -> bool
void f_001C05F0(void);  // ReplayRingPrevIndex(ring, tail) -> idx

// ProcessDeferredEventSlot (0x00189E80):
void f_00128ED0(void);  // CarStateSubUpdate(car+0x2B4, car[+0x24C])
void f_00189F50(void);  // CarDeferredEventFinalize(car)
void f_0018D878(void);  // CarApplyDeferredDamage(car, car+0x14A8)
void f_001DA388(void);  // CarSyncDeferredSlot(car_id, car+0x2B4)
void f_002DD5B8(void);  // DeferredObjCollect(obj_300, car+0x14A8)
void f_00331E48(void);  // DebugPrintf(fmt, ...)

// ScolQueryStaticGround (0x00227950):
void f_00227768(void);  // ScolFindPolygonAtXZ(xz_ptr, hint_poly) -> int16 poly_idx
void f_00227AE0(void);  // ScolEvalPlaneHeight(xz_ptr, plane_ptr) -> float y in $f0
}

namespace {

// ---- Guest register & memory helpers ----
inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }
inline int8_t lb(uint32_t a) { return static_cast<int8_t>(MEM_LB(a)); }
inline int16_t lh(uint32_t a) { return static_cast<int16_t>(MEM_LH(a)); }
inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
inline void sh(uint32_t a, uint16_t v) { MEM_SH(a, v); }
inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }
inline float bf(uint32_t u) {
    FReg f;
    f.u = u;
    return f.f;
}
inline void call(void (*fn)(void), uint32_t ra) {
    g_ee.r[31].ud[0] = ra;
    fn();
}
inline void call_at(uint32_t fn, uint32_t ra) {
    g_ee.r[31].ud[0] = ra;
    ee_call(fn);
}

struct Frame {
    uint32_t caller_sp;
    uint64_t ra;
    explicit Frame(uint32_t size) : caller_sp(reg(29)), ra(reg64(31)) {
        set(29, static_cast<int32_t>(caller_sp - size));
    }
    ~Frame() {
        set(29, static_cast<int32_t>(caller_sp));
        set64(31, ra);
    }
};

// ---- Verified Guest Addresses & Struct Offsets ----

// 100x100 spatial-hash broadphase grid (20m cells over [-1000, +1000)m)
constexpr uint32_t kGlobalBroadphaseGridPtr    = 0x0048D2B4u;  // uint32* 100x100 cell head array
constexpr uint32_t kBroadphaseHalfExtentBits   = 0x40C00000u;  // 6.0f query half-extent
constexpr uint32_t kBroadphaseOriginOffsetBits = 0x447A0000u;  // 1000.0f world origin shift
constexpr uint32_t kBroadphaseInvCellSizeBits  = 0x3D4CCCCDu;  // 0.05f (1 / 20.0f)
constexpr int32_t  kBroadphaseGridDim          = 100;
constexpr int32_t  kBroadphaseGridMaxCell      = 99;

// Replay & snapshot stream globals
constexpr uint32_t kGlobalReplayClockTicks     = 0x003CDA8Cu;  // int32 replay playback tick
constexpr uint32_t kGlobalReplayStreamPtr      = 0x003CE930u;  // ReplayStream* active replay buffer
constexpr uint32_t kGlobalLastAppliedSnapPtr   = 0x004853C8u;  // uint32 last applied snap A address
constexpr uint32_t kGlobalReplayOrOverride     = 0x004853E0u;  // int32 nonzero when replay/override active
constexpr uint32_t kGlobalReplayEventContext   = 0x004853E4u;  // uint32 context arg for replay events
constexpr uint32_t kGlobalReplayEventHandlers  = 0x004855F0u;  // uint32[16] event callback table
constexpr uint32_t kReplaySnapshotBufBytes     = 0x2200u;      // 8704 bytes per unpacked snapshot
constexpr uint32_t kReplaySnapshotHeaderBytes  = 0x0Cu;        // 12-byte snapshot header
constexpr uint32_t kReplayRingEntryStride      = 0x0Cu;        // 12 bytes per ring index entry

// ReplayStream & ring offsets
constexpr uint32_t kReplayCountLimitOff        = 0x00u;        // uint32 active entry count
constexpr uint32_t kReplayStorageOff           = 0x04u;        // storage/ring subobject (+0x04)
constexpr uint32_t kReplayRingEntriesOff       = 0x18u;        // (+24) entry array base
constexpr uint32_t kReplayRingCapacityOff      = 0x1Cu;        // (+28) ring capacity
constexpr uint32_t kReplayRingHeadOff          = 0x20u;        // (+32) ring head index
constexpr uint32_t kReplayRingTailOff          = 0x24u;        // (+36) ring tail index
constexpr uint32_t kReplayStorageVtLockOff     = 0x0Cu;        // vtable+0x0C: LockBuffer(storage, id, 0x2200)
constexpr uint32_t kReplayStorageVtUnlockOff   = 0x14u;        // vtable+0x14: UnlockBuffer(storage, id)
constexpr uint32_t kReplayEntryIdOff           = 0x08u;        // (+8) buffer id inside ring entry

// Entity vtable offsets used by ReplayApplyEntities
constexpr uint32_t kEntityVtablePtrOff         = 0x98u;        // (+152) entity vtable
constexpr uint32_t kEntityVtApplySnapshotOff   = 0x2Cu;        // (+44) ApplyReplaySnapshot(ent, a, b, &szA, &szB, f12=t)
constexpr uint32_t kEntityVtIsDynamicOff       = 0x3Cu;        // (+60) bool IsActiveDynamic(ent)

// Deferred event slot (car) offsets used by ProcessDeferredEventSlot
constexpr uint32_t kCarSlotIdOff               = 0x1DCu;       // (+476) car slot/index
constexpr uint32_t kCarStateArgOff             = 0x24Cu;       // (+588) passed to 0x00128ED0
constexpr uint32_t kCarDriverPtrOff            = 0x260u;       // (+608) driver controller pointer
constexpr uint32_t kCarSubStateOff             = 0x2B4u;       // (+692) sub-state struct
constexpr uint32_t kCarDeferredObjOff          = 0x300u;       // (+768) optional deferred object pointer
constexpr uint32_t kCarDeferredDamageBufOff    = 0x14A8u;      // (+5288) deferred damage scratch struct
constexpr uint32_t kCarDeferredStateOff        = 0x1740u;      // (+5952) state threshold (< 9)
constexpr uint32_t kDriverVtNotifyOff          = 0x38u;        // (+56) driver vtable notify
constexpr uint32_t kDriverVtCheckOff           = 0x3Cu;        // (+60) driver vtable guard check
constexpr uint32_t kDeferredDebugFmtStr        = 0x003F9F20u;  // 0x00400000 - 0x60E0

// SCOL static terrain & dynamic overlay globals
constexpr uint32_t kGlobalDynamicColMask       = 0x003D1C70u;  // 0x003D0000 + 7280
constexpr uint32_t kGlobalScolDataPtr          = 0x003D2098u;  // 0x003D0000 + 8344
constexpr uint32_t kGlobalDynamicOverlays      = 0x00496228u;  // uint32[16] dynamic ground overlay objects

constexpr uint32_t kScolSectorsArrayOff        = 0x04u;        // 32-byte sector records
constexpr uint32_t kScolPlanesArrayOff         = 0x08u;        // 20-byte plane records
constexpr uint32_t kScolSectorDynamicMaskOff   = 0x1Eu;        // (+30) int16 dynamic overlay bitmask
constexpr uint32_t kScolPlaneStride            = 0x14u;        // 20 bytes per plane (nx,ny,nz,d,mat)
constexpr uint32_t kScolPlaneSurfaceTypeOff    = 0x10u;        // (+16) int16 surface/material ID
constexpr uint32_t kOverlayVtQueryGroundOff    = 0x10u;        // (+16) QueryGround(obj, pos, norm, mat)

// Clamp a world coordinate shifted by (+/-6.0f + origin) * inv_cell to [0, 99]
// using exact PS2 single-precision arithmetic. On open-world / Forge-scale maps,
// dynamically scale origin and cell size from the loaded map's actual XZ extent
// so ANY map size (10 km, 25 km, 100 km) works natively while preserving
// byte-exact retail parity when no open-world map is active.
inline int32_t broadphase_coord_to_cell(float coord, bool is_max, float dynamic_origin) {
    const float half = bf(kBroadphaseHalfExtentBits);
    const bool scaled_world = (dynamic_origin > 1000.0f);
    const float origin = scaled_world ? dynamic_origin : bf(kBroadphaseOriginOffsetBits);
    const float inv_cell = scaled_world ? (float(kBroadphaseGridDim) / (2.0f * dynamic_origin))
                                        : bf(kBroadphaseInvCellSizeBits);
    const float shifted = is_max ? fadd_ps2(coord, half) : fsub_ps2(coord, half);
    const float scaled = fmul_ps2(fadd_ps2(shifted, origin), inv_cell);
    int32_t cell = fcvtw_ps2(scaled);
    if (cell < 0) {
        return 0;
    }
    if (cell >= kBroadphaseGridDim) {
        return kBroadphaseGridMaxCell;
    }
    return cell;
}

// ----------------------------------------------------------------------------
// 0x001D57A8  BroadphaseQueryCells(uint32_t* out_cells, int32_t* out_count,
//                                  const float* pos_vec3)
// ----------------------------------------------------------------------------
// Maps an XZ position with +/-6.0m half-extent onto the 100x100 spatial hash
// grid at *(0x0048D2B4) (20m cells covering [-1000, +1000)m, or 100m cells
// covering [-5000, +5000)m on open-world maps) and writes 1, 2, or 4 distinct
// cell-head addresses into out_cells[0..3].
void decomp_001D57A8(void) {
    const uint32_t out_cells = reg(4);
    const uint32_t out_count = reg(5);
    const uint32_t pos_ptr = reg(6);
    const auto cmap = eod::vfs::active_map();
    const bool open_world = cmap && !cmap->visual_track.empty();
    const float dynamic_origin = open_world ? std::max(5000.0f, cmap->collision.world_extent() + 1000.0f) : 1000.0f;

    const float x = bf(lwu(pos_ptr));
    const int32_t x_min = broadphase_coord_to_cell(x, false, dynamic_origin);
    const int32_t x_max = broadphase_coord_to_cell(x, true, dynamic_origin);

    const float z = bf(lwu(pos_ptr + 8u));
    const int32_t z_min = broadphase_coord_to_cell(z, false, dynamic_origin);
    const int32_t z_max = broadphase_coord_to_cell(z, true, dynamic_origin);

    const uint32_t grid_base = lwu(kGlobalBroadphaseGridPtr);
    if (grid_base == 0u && mmo_pools::lifted_enabled()) {
        sw(out_count, 0u);
        set(2, 0);
        return;
    }
    const uint32_t row_min = static_cast<uint32_t>(z_min * kBroadphaseGridDim);
    const uint32_t row_max = static_cast<uint32_t>(z_max * kBroadphaseGridDim);

    uint32_t exit_v0 = 0u;
    if (x_min != x_max) {
        if (z_min != z_max) {
            sw(out_count, 4u);
            const uint32_t c0 = grid_base + ((static_cast<uint32_t>(x_min) + row_min) << 2);
            const uint32_t c1 = grid_base + ((static_cast<uint32_t>(x_max) + row_min) << 2);
            const uint32_t c2 = grid_base + ((static_cast<uint32_t>(x_min) + row_max) << 2);
            const uint32_t c3 = grid_base + ((static_cast<uint32_t>(x_max) + row_max) << 2);
            sw(out_cells + 0u, c0);
            sw(out_cells + 12u, c3);
            sw(out_cells + 4u, c1);
            sw(out_cells + 8u, c2);
            exit_v0 = c2;
        } else {
            sw(out_count, 2u);
            const uint32_t c0 = grid_base + ((static_cast<uint32_t>(x_min) + row_min) << 2);
            const uint32_t c1 = grid_base + ((static_cast<uint32_t>(x_max) + row_min) << 2);
            sw(out_cells + 0u, c0);
            sw(out_cells + 4u, c1);
            exit_v0 = c1;
        }
    } else if (z_min != z_max) {
        sw(out_count, 2u);
        const uint32_t c0 = grid_base + ((row_min + static_cast<uint32_t>(x_min)) << 2);
        const uint32_t c1 = grid_base + ((row_max + static_cast<uint32_t>(x_min)) << 2);
        sw(out_cells + 0u, c0);
        sw(out_cells + 4u, c1);
        exit_v0 = c1;
    } else {
        sw(out_count, 1u);
        const uint32_t c0 = grid_base + ((row_min + static_cast<uint32_t>(x_min)) << 2);
        sw(out_cells + 0u, c0);
        exit_v0 = c0;
    }

    set(2, static_cast<int32_t>(exit_v0));
}

// ----------------------------------------------------------------------------
// 0x001ADDD0  PostPhysicsContactFlush()
// ----------------------------------------------------------------------------
// Tail-call thunk into the contact solver flush routine at 0x001AD270.
void decomp_001ADDD0(void) {
    f_001AD270();
}

// ----------------------------------------------------------------------------
// 0x001BF3F8  SnapshotCaptureEntities(uint32_t* entities, int32_t count)
// ----------------------------------------------------------------------------
// Compiled-out / stripped stub in retail SLUS_209.10: reserves and immediately
// releases a 0x2210-byte stack frame without touching state or $v0.
void decomp_001BF3F8(void) {
    Frame frame(0x2210u);
}

// ----------------------------------------------------------------------------
// 0x001BEF40  ReplayApplyEntities(uint32_t* entity_array, int32_t entity_count)
// ----------------------------------------------------------------------------
// Samples the active replay stream at g_ReplayStreamPtr (0x003CE930) for the
// current replay clock g_ReplayClockTicks (0x003CDA8C), interpolates dynamic
// entities between snapshot A and B, dispatches discrete snapshot events (0..15)
// once per snapshot A, unlocks both snapshot buffers, and ends replay when the
// clock reaches or passes the final ring timestamp.
void decomp_001BEF40(void) {
    const uint32_t entity_array = reg(4);
    const int32_t entity_count = static_cast<int32_t>(reg(5));
    uint64_t exit_v0 = reg64(2);

    {
        Frame frame(0xB0u);
        const uint32_t sp = reg(29);
        sw(sp + 12u, entity_array);

        uint32_t replay = lwu(kGlobalReplayStreamPtr);
        if (replay != 0u) {
            const uint32_t ring = replay + kReplayStorageOff;
            const uint64_t head = static_cast<uint64_t>(static_cast<int64_t>(lw(ring + kReplayRingHeadOff)));
            const uint64_t tail = static_cast<uint64_t>(static_cast<int64_t>(lw(ring + kReplayRingTailOff)));
            uint32_t queued = 0u;
            if (head < tail) {
                queued = static_cast<uint32_t>(tail - head);
            } else {
                queued = lwu(ring + kReplayRingCapacityOff) - static_cast<uint32_t>(head) +
                         static_cast<uint32_t>(tail);
            }

            bool has_data = false;
            if (queued != 0u) {
                const uint64_t limit = static_cast<uint64_t>(static_cast<int64_t>(lw(replay + kReplayCountLimitOff)));
                has_data = (0ull < limit);
                exit_v0 = limit;
            } else {
                exit_v0 = 0ull;
            }

            if (has_data) {
                replay = lwu(kGlobalReplayStreamPtr);
                const uint32_t clock = lwu(kGlobalReplayClockTicks);

                set(4, static_cast<int32_t>(replay));
                call(f_001BFFD0, 0x001BEFD8u);

                uint32_t snap_a = 0u;
                uint32_t snap_b = 0u;
                bool have_pair = false;

                if (reg(2) != 0u) {
                    set(4, static_cast<int32_t>(replay));
                    set(5, static_cast<int32_t>(clock));
                    call(f_001BFCE8, 0x001BEFF0u);
                    const uint32_t idx_a = reg(2);

                    set(4, static_cast<int32_t>(replay));
                    set(5, static_cast<int32_t>(idx_a));
                    call(f_001BFE30, 0x001BF000u);
                    const uint32_t entry_a = reg(2);

                    {
                        const uint32_t storage = lwu(replay + kReplayStorageOff);
                        const uint32_t vt = lwu(storage);
                        const uint32_t fn_lock = lwu(vt + kReplayStorageVtLockOff);
                        set(4, static_cast<int32_t>(storage));
                        set(5, static_cast<int32_t>(lwu(entry_a + kReplayEntryIdOff)));
                        set(6, static_cast<int32_t>(kReplaySnapshotBufBytes));
                        set(2, static_cast<int32_t>(fn_lock));
                        call_at(fn_lock, 0x001BF018u);
                        snap_a = reg(2);
                    }

                    set(4, static_cast<int32_t>(replay));
                    set(5, static_cast<int32_t>(clock));
                    call(f_001BFF18, 0x001BF028u);
                    if (reg(2) != 0u) {
                        snap_b = snap_a;
                    } else {
                        set(4, static_cast<int32_t>(replay));
                        set(5, static_cast<int32_t>(idx_a));
                        call(f_001BFE08, 0x001BF040u);
                        const uint32_t entry_b = reg(2);

                        const uint32_t storage = lwu(replay + kReplayStorageOff);
                        const uint32_t vt = lwu(storage);
                        const uint32_t fn_lock = lwu(vt + kReplayStorageVtLockOff);
                        set(4, static_cast<int32_t>(storage));
                        set(5, static_cast<int32_t>(lwu(entry_b + kReplayEntryIdOff)));
                        set(6, static_cast<int32_t>(kReplaySnapshotBufBytes));
                        set(2, static_cast<int32_t>(fn_lock));
                        call_at(fn_lock, 0x001BF058u);
                        snap_b = reg(2);
                    }

                    set(4, static_cast<int32_t>(replay));
                    set(5, static_cast<int32_t>(clock));
                    call(f_001BFC98, 0x001BF068u);
                    sw(sp + 0u, g_ee.fpr[0].u);
                    have_pair = true;
                }

                if (have_pair) {
                    const uint32_t snap_a_base = snap_a;
                    g_ee.fpr[12].u = lwu(sp + 0u);
                    set(4, static_cast<int32_t>(snap_a_base));
                    set(5, static_cast<int32_t>(snap_b));
                    call(f_001BE9D0, 0x001BF088u);

                    uint32_t cur_a = snap_a_base + kReplaySnapshotHeaderBytes;
                    uint32_t cur_b = snap_b + kReplaySnapshotHeaderBytes;

                    for (int32_t i = 0; i < entity_count; ++i) {
                        const uint32_t arr = lwu(sp + 12u);
                        const uint32_t ent = lwu(arr + static_cast<uint32_t>(i << 2));
                        if (ent == 0u) {
                            continue;
                        }

                        const uint32_t vt = lwu(ent + kEntityVtablePtrOff);
                        const uint32_t fn_is_dyn = lwu(vt + kEntityVtIsDynamicOff);
                        set(4, static_cast<int32_t>(ent));
                        set(2, static_cast<int32_t>(fn_is_dyn));
                        call_at(fn_is_dyn, 0x001BF0C4u);

                        if (reg(2) != 0u) {
                            const uint32_t vt2 = lwu(ent + kEntityVtablePtrOff);
                            const uint32_t fn_apply = lwu(vt2 + kEntityVtApplySnapshotOff);
                            g_ee.fpr[12].u = lwu(sp + 0u);
                            sw(sp + 8u, 0xFFFFFFFFu);
                            sw(sp + 4u, 0xFFFFFFFFu);
                            set(4, static_cast<int32_t>(ent));
                            set(5, static_cast<int32_t>(cur_a));
                            set(6, static_cast<int32_t>(cur_b));
                            set(7, static_cast<int32_t>(sp | 4u));
                            set(8, static_cast<int32_t>(sp | 8u));
                            set(2, static_cast<int32_t>(vt2));
                            set(9, static_cast<int32_t>(fn_apply));
                            call_at(fn_apply, 0x001BF0F8u);

                            cur_a += lwu(sp + 4u);
                            cur_b += lwu(sp + 8u);
                        }
                    }

                    // Dispatch discrete replay events stored after entity payloads in snap A
                    // (only once when advancing onto a new snap_a_base).
                    if (lwu(kGlobalLastAppliedSnapPtr) != snap_a_base) {
                        for (;;) {
                            const int8_t ev_type = lb(cur_a);
                            if (static_cast<uint64_t>(static_cast<int64_t>(ev_type)) >= 16ull) {
                                break;
                            }
                            const uint32_t handler =
                                lwu(kGlobalReplayEventHandlers + (static_cast<uint32_t>(ev_type) << 2));
                            if (handler == 0u) {
                                break;
                            }
                            set(4, static_cast<int32_t>(cur_a + 1u));
                            set(5, static_cast<int32_t>(lwu(kGlobalReplayEventContext)));
                            set(2, static_cast<int32_t>(handler));
                            call_at(handler, 0x001BF16Cu);
                            cur_a += reg(2) + 1u;
                        }
                    }

                    replay = lwu(kGlobalReplayStreamPtr);
                    sw(kGlobalLastAppliedSnapPtr, snap_a_base);

                    set(4, static_cast<int32_t>(replay));
                    set(5, static_cast<int32_t>(lwu(kGlobalReplayClockTicks)));
                    call(f_001BFCE8, 0x001BF18Cu);
                    const uint32_t idx_unlock = reg(2);

                    set(4, static_cast<int32_t>(replay));
                    set(5, static_cast<int32_t>(idx_unlock));
                    call(f_001BFE30, 0x001BF19Cu);
                    {
                        const uint32_t entry_a = reg(2);
                        const uint32_t storage = lwu(replay + kReplayStorageOff);
                        const uint32_t vt = lwu(storage);
                        const uint32_t fn_unlock = lwu(vt + kReplayStorageVtUnlockOff);
                        set(4, static_cast<int32_t>(storage));
                        set(5, static_cast<int32_t>(lwu(entry_a + kReplayEntryIdOff)));
                        set(2, static_cast<int32_t>(fn_unlock));
                        call_at(fn_unlock, 0x001BF1B4u);
                    }

                    set(4, static_cast<int32_t>(replay));
                    set(5, static_cast<int32_t>(idx_unlock));
                    call(f_001BFE08, 0x001BF1C0u);
                    {
                        const uint32_t entry_b = reg(2);
                        const uint32_t storage = lwu(replay + kReplayStorageOff);
                        const uint32_t vt = lwu(storage);
                        const uint32_t fn_unlock = lwu(vt + kReplayStorageVtUnlockOff);
                        set(4, static_cast<int32_t>(storage));
                        set(5, static_cast<int32_t>(lwu(entry_b + kReplayEntryIdOff)));
                        set(2, static_cast<int32_t>(fn_unlock));
                        call_at(fn_unlock, 0x001BF1D8u);
                    }
                }

                // End-of-replay timestamp check.
                replay = lwu(kGlobalReplayStreamPtr);
                const int32_t clock_now = lw(kGlobalReplayClockTicks);
                const uint32_t ring_end = replay + kReplayStorageOff;

                set(4, static_cast<int32_t>(ring_end));
                set(5, static_cast<int32_t>(lwu(ring_end + kReplayRingTailOff)));
                call(f_001C05F0, 0x001BF1F0u);
                const uint32_t last_idx = reg(2);

                const uint32_t entries_base = lwu(ring_end + kReplayRingEntriesOff);
                const int32_t last_ts = lw(entries_base + last_idx * kReplayRingEntryStride);
                if (!(clock_now < last_ts)) {
                    call(f_00176710, 0x001BF21Cu);
                    exit_v0 = reg64(2);
                } else {
                    exit_v0 = static_cast<uint64_t>(static_cast<int64_t>(last_ts));
                }
            }
        }
    }

    set64(2, exit_v0);
}

// ----------------------------------------------------------------------------
// 0x001BFA30  IsReplayOrOverrideActive()
// ----------------------------------------------------------------------------
// Returns the global replay/override flag at 0x004853E0.
void decomp_001BFA30(void) {
    set(2, lw(kGlobalReplayOrOverride));
}

// ----------------------------------------------------------------------------
// 0x00189E80  ProcessDeferredEventSlot(uint32_t car)
// ----------------------------------------------------------------------------
// Processes one queued car slot from TrackRaceMidStep (0x001793B8): updates
// sub-state (+0x2B4), syncs deferred slot, applies deferred damage if +0x300
// is non-null, and if state (+0x1740) < 9 and driver->vtable[+0x3C]() passes,
// logs via DebugPrintf, notifies driver->vtable[+0x38](), and tail-calls
// 0x00189F50(car).
void decomp_00189E80(void) {
    const uint32_t car = reg(4);
    uint64_t exit_v0 = 0u;
    bool tail_call = false;

    {
        Frame frame(0x30u);

        const uint32_t sub_2b4 = car + kCarSubStateOff;
        set(4, static_cast<int32_t>(sub_2b4));
        set(5, lw(car + kCarStateArgOff));
        call(f_00128ED0, 0x00189EA4u);

        set(4, lw(car + kCarSlotIdOff));
        set(5, static_cast<int32_t>(sub_2b4));
        call(f_001DA388, 0x00189EB0u);

        const uint32_t obj_300 = lwu(car + kCarDeferredObjOff);
        if (obj_300 == 0u) {
            exit_v0 = reg64(2);
        } else {
            const uint32_t dmg_buf = car + kCarDeferredDamageBufOff;
            set(4, static_cast<int32_t>(obj_300));
            set(5, static_cast<int32_t>(dmg_buf));
            call(f_002DD5B8, 0x00189EC4u);

            set(4, static_cast<int32_t>(car));
            set(5, static_cast<int32_t>(dmg_buf));
            call(f_0018D878, 0x00189ED0u);

            if (lw(car + kCarDeferredStateOff) < 9) {
                const uint32_t driver = lwu(car + kCarDriverPtrOff);
                const uint32_t vt = lwu(driver);
                const uint32_t fn_check = lwu(vt + kDriverVtCheckOff);
                set(4, static_cast<int32_t>(driver));
                set(2, static_cast<int32_t>(fn_check));
                call_at(fn_check, 0x00189EF4u);

                if (reg(2) != 0u) {
                    set(4, static_cast<int32_t>(kDeferredDebugFmtStr));
                    set(5, lw(car + kCarSlotIdOff));
                    call(f_00331E48, 0x00189F0Cu);

                    const uint32_t driver2 = lwu(car + kCarDriverPtrOff);
                    const uint32_t vt2 = lwu(driver2);
                    const uint32_t fn_notify = lwu(vt2 + kDriverVtNotifyOff);
                    set(4, static_cast<int32_t>(driver2));
                    set(2, static_cast<int32_t>(fn_notify));
                    call_at(fn_notify, 0x00189F20u);

                    tail_call = true;
                }
            }
        }
    }

    if (tail_call) {
        set(4, static_cast<int32_t>(car));
        f_00189F50();
        return;
    }

    set64(2, exit_v0);
}

// ----------------------------------------------------------------------------
// 0x00227950  ScolQueryStaticGround(float* pos_vec3, float* out_normal,
//                                   int32_t* out_surface_type,
//                                   int16_t* io_sector_id)
// ----------------------------------------------------------------------------
// Queries the static SCOL terrain mesh at (pos_vec3[0], pos_vec3[2]) using the
// cached sector/polygon hint in *io_sector_id. Updates *io_sector_id in place;
// on hit, writes evaluated ground Y into pos_vec3[1], surface normal into
// out_normal[0..2], material ID into *out_surface_type, and returns 1 (else 0).
void decomp_00227950(void) {
    const uint32_t pos_vec3 = reg(4);
    const uint32_t out_normal = reg(5);
    const uint32_t out_surface = reg(6);
    const uint32_t io_sector_id = reg(7);
    if (auto cmap = eod::vfs::active_map(); cmap && !cmap->visual_track.empty()) {
        const float x = bf(lwu(pos_vec3 + 0u));
        const float y = bf(lwu(pos_vec3 + 4u));
        const float z = bf(lwu(pos_vec3 + 8u));
        eod::physics::MapContact contact{};
        bool hit_ground = false;
        if (std::isfinite(y) && std::fabs(y) < 1000.0f) {
            hit_ground = cmap->collision.ground({x, y + 8.0f, z}, y - 200.0f, contact);
        }
        if (!hit_ground) {
            hit_ground = cmap->collision.ground({x, 500.0f, z}, -500.0f, contact);
        }
        if (hit_ground) {
            sw(pos_vec3 + 4u, std::bit_cast<uint32_t>(contact.point[1]));
            if (out_normal) {
                sw(out_normal + 0u, std::bit_cast<uint32_t>(contact.normal[0]));
                sw(out_normal + 4u, std::bit_cast<uint32_t>(contact.normal[1]));
                sw(out_normal + 8u, std::bit_cast<uint32_t>(contact.normal[2]));
            }
            if (out_surface) sw(out_surface, contact.surface);
            if (io_sector_id) sh(io_sector_id, 0u);
            set(2, 1);
            return;
        }
        if (io_sector_id) sh(io_sector_id, static_cast<uint16_t>(-1));
        set(2, 0);
        return;
    }
    int32_t hit = 0;

    {
        Frame frame(0x60u);
        const uint32_t sp = reg(29);

        sw(sp + 0u, lwu(pos_vec3 + 0u));
        sw(sp + 4u, lwu(pos_vec3 + 8u));

        set(4, static_cast<int32_t>(sp));
        set(5, static_cast<int32_t>(lh(io_sector_id)));
        call(f_00227768, 0x00227994u);

        const int16_t poly_idx = static_cast<int16_t>(reg(2));
        sh(io_sector_id, static_cast<uint16_t>(poly_idx));

        if (poly_idx != -1) {
            const uint32_t scol = lwu(kGlobalScolDataPtr);
            const uint32_t planes_base = lwu(scol + kScolPlanesArrayOff);
            const uint32_t plane =
                planes_base + static_cast<uint32_t>(static_cast<int32_t>(poly_idx) * static_cast<int32_t>(kScolPlaneStride));

            set(4, static_cast<int32_t>(sp));
            set(5, static_cast<int32_t>(plane));
            call(f_00227AE0, 0x002279D0u);

            sw(pos_vec3 + 4u, g_ee.fpr[0].u);
            sw(out_normal + 0u, lwu(plane + 0u));
            sw(out_normal + 8u, lwu(plane + 8u));
            sw(out_normal + 4u, lwu(plane + 4u));
            sw(out_surface, static_cast<uint32_t>(static_cast<int32_t>(lh(plane + kScolPlaneSurfaceTypeOff))));
            hit = 1;
        }
    }

    set(2, hit);
}

// ----------------------------------------------------------------------------
// 0x00227830  ScolGetSectorDynamicMask(const int16_t* sector_id_ptr)
// ----------------------------------------------------------------------------
// Returns the 16-bit dynamic collision overlay bitmask (+0x1E) stored inside
// the 32-byte SCOL sector record for *sector_id_ptr.
void decomp_00227830(void) {
    if (auto cmap = eod::vfs::active_map(); cmap && !cmap->visual_track.empty()) {
        set(2, 0);
        return;
    }
    const int32_t sector_id = static_cast<int32_t>(lh(reg(4)));
    const uint32_t scol = lwu(kGlobalScolDataPtr);
    const uint32_t sectors_base = lwu(scol + kScolSectorsArrayOff);
    const uint32_t sector_addr = sectors_base + static_cast<uint32_t>(sector_id << 5);
    set(2, static_cast<int32_t>(lh(sector_addr + kScolSectorDynamicMaskOff)));
}

// ----------------------------------------------------------------------------
// 0x00217240  QueryDynamicOverlayGround(uint32_t mask, float* pos_vec3,
//                                       float* out_normal,
//                                       int32_t* out_surface_type)
// ----------------------------------------------------------------------------
// Iterates set bits in `mask` across up to 16 registered dynamic collision
// overlays (bridges/ramps at 0x00496228), invoking vtable+0x10 on each non-null
// overlay until one returns non-zero (returns 1 on first hit, else 0).
void decomp_00217240(void) {
    uint32_t mask = reg(4);
    const uint32_t pos_vec3 = reg(5);
    const uint32_t out_normal = reg(6);
    const uint32_t out_surface = reg(7);
    int32_t hit = 0;

    {
        Frame frame(0x70u);

        static constexpr uint32_t kOverlayCallRa[4] = {
            0x002172B0u, 0x002172ECu, 0x00217328u, 0x00217364u
        };

        for (uint32_t slot = 0u; slot < 16u && mask != 0u; ++slot) {
            if ((mask & 1u) != 0u) {
                const uint32_t obj = lwu(kGlobalDynamicOverlays + (slot << 2));
                if (obj != 0u) {
                    const uint32_t vt = lwu(obj);
                    const uint32_t fn = lwu(vt + kOverlayVtQueryGroundOff);
                    set(4, static_cast<int32_t>(obj));
                    set(5, static_cast<int32_t>(pos_vec3));
                    set(6, static_cast<int32_t>(out_normal));
                    set(7, static_cast<int32_t>(out_surface));
                    set(2, static_cast<int32_t>(fn));
                    call_at(fn, kOverlayCallRa[slot & 3u]);
                    if (reg(2) != 0u) {
                        hit = 1;
                        break;
                    }
                }
            }
            mask >>= 1;
        }
    }

    set(2, hit);
}

// ----------------------------------------------------------------------------
// 0x00217220  GetGlobalDynamicCollisionMask()
// ----------------------------------------------------------------------------
// Returns the global dynamic collision overlay bitmask at 0x003D1C70.
void decomp_00217220(void) {
    set(2, lw(kGlobalDynamicColMask));
}

}  // namespace

extern "C" {

void f_001D57A8(void) { diff_run(0x001D57A8u, decomp_001D57A8, f_001D57A8_orig); }
void f_001ADDD0(void) { diff_run(0x001ADDD0u, decomp_001ADDD0, f_001ADDD0_orig); }
void f_001BF3F8(void) { diff_run(0x001BF3F8u, decomp_001BF3F8, f_001BF3F8_orig); }
void f_001BEF40(void) { diff_run(0x001BEF40u, decomp_001BEF40, f_001BEF40_orig); }
void f_001BFA30(void) { diff_run(0x001BFA30u, decomp_001BFA30, f_001BFA30_orig); }
void f_00189E80(void) { diff_run(0x00189E80u, decomp_00189E80, f_00189E80_orig); }
void f_00227878(void) {
    if (auto cmap = eod::vfs::active_map(); cmap && !cmap->visual_track.empty()) {
        decomp_00227950();
        return;
    }
    f_00227878_orig();
}
void f_00227950(void) { diff_run(0x00227950u, decomp_00227950, f_00227950_orig); }
void f_00227A18(void) {
    if (auto cmap = eod::vfs::active_map(); cmap && !cmap->visual_track.empty()) {
        const uint32_t xz_ptr = reg(4);
        const uint32_t io_sector_id = reg(5);
        const float x = bf(lwu(xz_ptr + 0u));
        const float z = bf(lwu(xz_ptr + 4u));
        eod::physics::MapContact contact{};
        if (cmap->collision.ground({x, 500.0f, z}, -500.0f, contact)) {
            if (io_sector_id) sh(io_sector_id, 0u);
            g_ee.fpr[0].f = contact.point[1];
            return;
        }
        if (io_sector_id) sh(io_sector_id, static_cast<uint16_t>(-1));
        g_ee.fpr[0].u = 0u;
        return;
    }
    f_00227A18_orig();
}
void f_00227830(void) { diff_run(0x00227830u, decomp_00227830, f_00227830_orig); }
void f_00217240(void) { diff_run(0x00217240u, decomp_00217240, f_00217240_orig); }
void f_00217220(void) { diff_run(0x00217220u, decomp_00217220, f_00217220_orig); }

}  // extern "C"
