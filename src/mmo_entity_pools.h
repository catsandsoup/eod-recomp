// mmo_entity_pools.h - Portable host-backed lifted storage & safe bounds for
// SLUS_209.10's entity, broadphase spatial-hash, and participant-slot ceilings:
//
//   1. Active dynamic entity scratch array (0x003CDBE8 / count 0x003CDAE4):
//      PS2 fixed 512-entry array sitting immediately before the Contact Record
//      Pool (0x003CE3E8). Lifted mode keeps slots [0..511] in guest RAM and
//      spills [512..] into a dynamically growing host vector.
//   2. Participant / deferred-event car slot table (0x00447458):
//      PS2 fixed 20-slot array sitting immediately before 0x004474A8. Lifted
//      mode preserves guest slots [0..19] and stores slots [20..] in a
//      dynamically growing host vector, drained by TrackRaceMidStep (0x001793B8)
//      and resolved by CarGetByParticipantIndex (0x00179A08) /
//      WorldRegisterParticipantCar (0x00177288).
//   3. Broadphase spatial-hash node pool (0x0048D2B0 / grid 0x0048D2B4 /
//      free list 0x0048D2B8, cap *(0x003CF134) = 512):
//      PS2 panics ("PhobList: out of nodes") on the 513th registered phob.
//      Lifted mode uses the guest pool first and spills overflow entities into
//      per-cell host buckets, iterated safely by DynamicEntitiesPhysicsStep
//      (0x00177CA0) and ChickenExplosionApplyShockwave (0x0017DA58).
//
// When EOD_DIFF is active (or inside diff_in_original_side()), lifted storage is
// automatically disabled so every wrapped function preserves bit-exact PS2
// guest RAM, registers, stack frames, and $v0 (0 EOD_DIFF mismatches).
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace mmo_pools {

// Verified PS2 guest constants for this limit family.
inline constexpr uint32_t kLegacyActiveDynCap      = 512u;        // 0x003CDBE8..0x003CE3E4 (0x800 bytes)
inline constexpr uint32_t kLegacyParticipantSlots  = 130u;        // guest table battle_layout::kParticipantTable (kParticipantWords)
inline constexpr uint32_t kLegacyBroadphaseNodes   = 512u;        // *(0x003CF134) retail default
inline constexpr int32_t  kBroadphaseGridDim       = 100;         // 100x100 grid (20m cells over [-1000, +1000)m)
inline constexpr uint32_t kBroadphaseGridCellCount = 10000u;      // 100 * 100 cells (0x9C40 bytes)
inline constexpr int32_t  kMaxSafeParticipantSlot  = 4096;        // sanity upper bound against corrupt indices

struct PoolStats {
    size_t active_dyn_overflow_size = 0;
    size_t active_dyn_overflow_capacity = 0;
    size_t participant_overflow_size = 0;
    size_t participant_overflow_capacity = 0;
    size_t broadphase_guest_live = 0;
    size_t broadphase_overflow_live = 0;
    size_t broadphase_overflow_buckets = 0;
};

// True when host-backed lifted storage is active (disabled during EOD_DIFF and
// diff_in_original_side() so differential comparisons observe pure PS2 state).
bool lifted_enabled();

// Test-only override: -1 = auto (env EOD_DIFF), 0 = force legacy PS2, 1 = force lifted.
void set_lifted_override_for_test(int mode);

// ---- 1. Active Dynamic Entity Pool (0x003CDAE4 / 0x003CDBE8) ----
void active_dyn_clear();
void active_dyn_push(uint32_t ent);
int32_t active_dyn_count();
uint32_t active_dyn_get(int32_t index);
void active_dyn_note_tick();

// ---- 2. Participant / Deferred Event Car Slots (0x00447458) ----
void participant_set(int32_t slot, uint32_t car);
uint32_t participant_get(int32_t slot);
size_t participant_overflow_count();
uint32_t participant_overflow_at(size_t overflow_idx);

// ---- 3. Broadphase Spatial-Hash Overflow (0x0048D2B0 / 0x0048D2B4 / 0x0048D2B8) ----
bool broadphase_has_overflow();
void broadphase_cell_overflow_snapshot(uint32_t cell_ptr, std::vector<uint32_t> &out);

// ---- Scene lifecycle & diagnostics ----
void reset_scene_pools();
void release_scene_pools();
PoolStats stats();

}  // namespace mmo_pools

#ifdef __cplusplus
extern "C" {
#endif

// Decompiled diff_run-wrapped PS2 broadphase & participant-slot owners.
void f_001D5590(void);  // PhobListInit
void f_001D5768(void);  // PhobListShutdown
void f_001D5A28(void);  // PhobListRemove
void f_001D5AF0(void);  // PhobListInsert
void f_001D5B60(void);  // PhobListGetCell
void f_00177288(void);  // WorldRegisterParticipantCar
void f_00179A08(void);  // CarGetByParticipantIndex

#ifdef __cplusplus
}
#endif
