// mmo_entity_pools.cpp - Portable host-backed lifted storage & safe bounds for
// SLUS_209.10's entity, broadphase spatial-hash, and participant-slot ceilings.
//
// Decompiled & wrapped functions (config/hle.txt `wrap` entries):
//   0x001D5590  PhobListInit (117 instrs, 1 callee: MemAlloc 0x0012E7D0)
//   0x001D5768  PhobListShutdown (15 instrs, 1 callee: MemFree 0x0012DC38)
//   0x001D5A28  PhobListRemove (29 instrs, 1 callee: Panic 0x00331DF0)
//   0x001D5AF0  PhobListInsert (27 instrs, 1 callee: Panic 0x00331DF0)
//   0x001D5B60  PhobListGetCell (42 instrs, 0 callees)
//   0x00177288  WorldRegisterParticipantCar (37 instrs, 2 callees: Profiler)
//   0x00179A08  CarGetByParticipantIndex (5 instrs, 0 callees)
//
// See docs/PS2_LIMITS.md and docs/TRACK_D_MULTIPLAYER_MMO_SPEC.md.
#include "mmo_entity_pools.h"
#include "battle_layout.h"

#include "core/diff_harness.h"
#include "core/limit_tracker.h"
#include "ee.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <unordered_map>
#include <vector>

extern "C" {
// ---- Recompiled originals (config/hle.txt `wrap` entries) ----
void f_001D5590_orig(void);
void f_001D5768_orig(void);
void f_001D5A28_orig(void);
void f_001D5AF0_orig(void);
void f_001D5B60_orig(void);
void f_00177288_orig(void);
void f_00179A08_orig(void);

// ---- Guest callees ----
void f_0012E7D0(void);  // MemAlloc(size, name)
void f_0012DC38(void);  // MemFree(ptr)
void f_00331DF0(void);  // Panic(fmt, ...)
void f_00335D08(void);  // ProfilerScopeBegin(tag, 0, 0)
void f_00335D00(void);  // ProfilerScopeEnd(tag, 0, 0)
}

namespace {

// ---- Guest register & memory helpers ----
inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }
inline int8_t lb(uint32_t a) { return static_cast<int8_t>(MEM_LB(a)); }
inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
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

// ---- Verified Guest Addresses & Constants ----
constexpr uint32_t kGlobalWorldProfileTag     = 0x003CDADCu;  // profiler tag handle
constexpr uint32_t kGlobalActiveDynCount      = 0x003CDAE4u;  // int32 active dynamic entity count
constexpr uint32_t kGlobalActiveDynEntities   = 0x003CDBE8u;  // uint32[512] active dynamic entities
constexpr uint32_t kGlobalBroadphaseNodeCap   = 0x003CF134u;  // int32 broadphase node pool count (512 retail)

constexpr uint32_t kGlobalHumanSlotTable      = 0x004473C8u;  // uint32[4] pad -> participant slot
constexpr uint32_t kGlobalParticipantSlots    = battle_layout::kParticipantTable;  // relocated g_ParticipantCarTable (native 0x447458)

constexpr uint32_t kGlobalBroadphaseNodePool  = 0x0048D2B0u;  // uint32* phobnode_pool allocation
constexpr uint32_t kGlobalBroadphaseGridPtr   = 0x0048D2B4u;  // uint32* 100x100 cell head array
constexpr uint32_t kGlobalBroadphaseFreeList  = 0x0048D2B8u;  // uint32* free node linked list head

constexpr uint32_t kStrOutOfNodes             = 0x003FF8E0u;  // "PhobList: out of nodes"
constexpr uint32_t kStrNodePoolTag            = 0x003FF8F8u;  // "phobnode_pool"
constexpr uint32_t kStrGridTag                = 0x003FF908u;  // "phoblist"
constexpr uint32_t kStrRemovingUnknown        = 0x003FF918u;  // "PhobList: removing unknown phob"

constexpr uint32_t kBroadphaseOriginOffsetBits = 0x447A0000u;  // 1000.0f
constexpr uint32_t kBroadphaseInvCellSizeBits  = 0x3D4CCCCDu;  // 0.05f (1 / 20.0f)
constexpr uint32_t kBroadphaseGridBytes        = 0x9C40u;      // 100 * 100 * 4 bytes

constexpr uint32_t kCarControllerTypeOff       = 0x1E0u;       // 0x50 = human controller
constexpr uint32_t kCarHumanPadIndexOff        = 0x250u;       // (0x1E0 + 112) low 2 bits = pad index

// ---- Host-side overflow storage (EE thread owned) ----
int g_lifted_override = -1;  // -1 = auto (env EOD_DIFF), 0 = legacy, 1 = lifted

std::vector<uint32_t> g_active_dyn_overflow;
unsigned g_active_dyn_low_use_ticks = 0;

std::vector<uint32_t> g_participant_overflow;

std::unordered_map<uint32_t, std::vector<uint32_t>> g_broadphase_overflow;
size_t g_broadphase_guest_live = 0;
size_t g_broadphase_overflow_live = 0;
uint32_t g_broadphase_ps2_cap = mmo_pools::kLegacyBroadphaseNodes;

inline int32_t broadphase_point_to_cell(float coord) {
    const float origin = bf(kBroadphaseOriginOffsetBits);
    const float inv_cell = bf(kBroadphaseInvCellSizeBits);
    const float scaled = fmul_ps2(fadd_ps2(coord, origin), inv_cell);
    const int32_t cell = fcvtw_ps2(scaled);
    if (cell < 0) return 0;
    if (cell >= mmo_pools::kBroadphaseGridDim) return mmo_pools::kBroadphaseGridDim - 1;
    return cell;
}

void note_broadphase_use() {
    const uint64_t total = static_cast<uint64_t>(g_broadphase_guest_live + g_broadphase_overflow_live);
    const uint64_t ps2_cap = g_broadphase_ps2_cap ? g_broadphase_ps2_cap : mmo_pools::kLegacyBroadphaseNodes;
    limit_note("broadphase phob nodes (0x48D2B0)", total, mmo_pools::lifted_enabled() ? 0 : ps2_cap, ps2_cap);
}

void note_participant_use() {
    uint64_t used = 0;
    for (uint32_t i = 0; i < mmo_pools::kLegacyParticipantSlots; ++i) {
        if (lwu(kGlobalParticipantSlots + (i << 2)) != 0u) ++used;
    }
    for (uint32_t car : g_participant_overflow) {
        if (car != 0u) ++used;
    }
    limit_note("participant car slots (0x447458)", used,
               mmo_pools::lifted_enabled() ? 0 : mmo_pools::kLegacyParticipantSlots,
               mmo_pools::kLegacyParticipantSlots);
}

// ----------------------------------------------------------------------------
// 0x001D5590  PhobListInit()
// ----------------------------------------------------------------------------
// Allocates *(0x003CF134) 8-byte nodes into *(0x0048D2B0), allocates the
// 100x100 cell-head grid (0x9C40 bytes) into *(0x0048D2B4), and chains all
// nodes onto the free list at *(0x0048D2B8). Resets host overflow buckets.
void decomp_001D5590(void) {
    uint32_t exit_v0 = 0u;
    {
        Frame frame(0x50u);

        const int32_t node_count = lw(kGlobalBroadphaseNodeCap);
        set(4, static_cast<int32_t>(static_cast<uint32_t>(node_count) << 3));
        set(5, static_cast<int32_t>(kStrNodePoolTag));
        call(f_0012E7D0, 0x001D55CCu);
        const uint32_t node_pool = reg(2);

        const uint32_t clear_count = lwu(kGlobalBroadphaseNodeCap);
        for (uint32_t i = 0; i < clear_count; ++i) {
            const uint32_t p = node_pool + (i << 3);
            sw(p + 0u, 0u);
            sw(p + 4u, 0u);
        }
        sw(kGlobalBroadphaseNodePool, node_pool);

        set(4, static_cast<int32_t>(kBroadphaseGridBytes));
        set(5, static_cast<int32_t>(kStrGridTag));
        call(f_0012E7D0, 0x001D5634u);
        const uint32_t grid = reg(2);

        for (uint32_t i = 0; i < mmo_pools::kBroadphaseGridCellCount; ++i) {
            sw(grid + (i << 2), 0u);
        }
        sw(kGlobalBroadphaseGridPtr, grid);
        sw(kGlobalBroadphaseFreeList, 0u);

        const int32_t link_count = lw(kGlobalBroadphaseNodeCap);
        if (link_count <= 0) {
            exit_v0 = static_cast<uint32_t>(link_count);
        } else {
            const uint32_t base = lwu(kGlobalBroadphaseNodePool);
            uint32_t prev = 0u;
            for (int32_t i = 0; i < link_count; ++i) {
                const uint32_t cur = base + static_cast<uint32_t>(i << 3);
                sw(cur + 4u, prev);
                prev = cur;
            }
            sw(kGlobalBroadphaseFreeList, prev);

            // Mirror the original unrolled loop's final $v0 value exactly for EOD_DIFF.
            if (link_count >= 4) {
                exit_v0 = prev;
            } else if (link_count == 3) {
                exit_v0 = 1u;
            } else {
                exit_v0 = 0u;
            }
        }
    }

    if (!diff_in_original_side()) {
        mmo_pools::reset_scene_pools();
        const int32_t cap = lw(kGlobalBroadphaseNodeCap);
        g_broadphase_ps2_cap = (cap > 0) ? static_cast<uint32_t>(cap) : mmo_pools::kLegacyBroadphaseNodes;
    }

    set(2, static_cast<int32_t>(exit_v0));
}

// ----------------------------------------------------------------------------
// 0x001D5768  PhobListShutdown()
// ----------------------------------------------------------------------------
// Frees *(0x0048D2B0) and *(0x0048D2B4) and releases host-side overflow pools.
void decomp_001D5768(void) {
    uint32_t grid_to_free = 0u;
    {
        Frame frame(0x10u);
        const uint32_t node_pool = lwu(kGlobalBroadphaseNodePool);
        if (node_pool != 0u) {
            set(4, static_cast<int32_t>(node_pool));
            call(f_0012DC38, 0x001D5784u);
        }
        grid_to_free = lwu(kGlobalBroadphaseGridPtr);
    }

    if (!diff_in_original_side()) {
        mmo_pools::release_scene_pools();
    }

    if (grid_to_free != 0u) {
        set(4, static_cast<int32_t>(grid_to_free));
        f_0012DC38();
        return;
    }
    set(2, 0x00490000);
}

// ----------------------------------------------------------------------------
// 0x001D5A28  PhobListRemove(uint32_t* cell_head_ptr, uint32_t phob)
// ----------------------------------------------------------------------------
// Unlinks `phob` from `*cell_head_ptr` (returning the guest node to the free
// list at 0x0048D2B8), or from host overflow buckets when lifted mode is active.
void decomp_001D5A28(void) {
    const uint32_t cell_ptr = reg(4);
    const uint32_t phob = reg(5);
    const bool lifted = mmo_pools::lifted_enabled();

    auto try_remove_overflow = [&]() -> bool {
        if (!lifted || g_broadphase_overflow.empty()) return false;
        auto it = g_broadphase_overflow.find(cell_ptr);
        if (it == g_broadphase_overflow.end()) return false;
        auto &vec = it->second;
        auto elem = std::find(vec.begin(), vec.end(), phob);
        if (elem == vec.end()) return false;
        *elem = vec.back();
        vec.pop_back();
        if (g_broadphase_overflow_live > 0) --g_broadphase_overflow_live;
        if (vec.empty()) {
            g_broadphase_overflow.erase(it);
        }
        return true;
    };

    const uint32_t head = (cell_ptr != 0u) ? lwu(cell_ptr) : 0u;
    if (head != 0u) {
        if (lwu(head) == phob) {
            const uint32_t next = lwu(head + 4u);
            const uint32_t free_head = lwu(kGlobalBroadphaseFreeList);
            sw(cell_ptr, next);
            sw(head + 4u, free_head);
            sw(kGlobalBroadphaseFreeList, head);
            if (!diff_in_original_side() && g_broadphase_guest_live > 0) {
                --g_broadphase_guest_live;
            }
            set(2, static_cast<int32_t>(free_head));
            return;
        }

        uint32_t prev = head;
        uint32_t cur = lwu(prev + 4u);
        while (cur != 0u) {
            if (lwu(cur) == phob) {
                const uint32_t next = lwu(cur + 4u);
                const uint32_t free_head = lwu(kGlobalBroadphaseFreeList);
                sw(prev + 4u, next);
                sw(cur + 4u, free_head);
                sw(kGlobalBroadphaseFreeList, cur);
                if (!diff_in_original_side() && g_broadphase_guest_live > 0) {
                    --g_broadphase_guest_live;
                }
                set(2, static_cast<int32_t>(free_head));
                return;
            }
            prev = cur;
            cur = lwu(cur + 4u);
        }
    }

    if (try_remove_overflow()) {
        set(2, static_cast<int32_t>(lwu(kGlobalBroadphaseFreeList)));
        return;
    }

    set(4, static_cast<int32_t>(kStrRemovingUnknown));
    f_00331DF0();
}

// ----------------------------------------------------------------------------
// 0x001D5AF0  PhobListInsert(uint32_t* cell_head_ptr, uint32_t phob)
// ----------------------------------------------------------------------------
// Inserts `phob` at the head of `*cell_head_ptr` using a node from the guest
// free list at 0x0048D2B8. When the guest free list is exhausted and lifted
// mode is active, spills into the host per-cell overflow bucket without panic.
void decomp_001D5AF0(void) {
    const uint32_t cell_ptr = reg(4);
    const uint32_t phob = reg(5);
    const bool lifted = mmo_pools::lifted_enabled();
    uint32_t exit_v0 = 0u;

    {
        Frame frame(0x30u);

        uint32_t node = lwu(kGlobalBroadphaseFreeList);
        if (node != 0u) {
            const uint32_t next_free = lwu(node + 4u);
            sw(kGlobalBroadphaseFreeList, next_free);
            sw(node + 4u, 0u);

            const uint32_t old_head = lwu(cell_ptr);
            sw(node + 0u, phob);
            sw(node + 4u, old_head);
            sw(cell_ptr, node);
            exit_v0 = old_head;

            if (!diff_in_original_side()) {
                ++g_broadphase_guest_live;
                note_broadphase_use();
            }
        } else if (lifted) {
            if (cell_ptr != 0u) {
                g_broadphase_overflow[cell_ptr].push_back(phob);
                ++g_broadphase_overflow_live;
                note_broadphase_use();
                exit_v0 = lwu(cell_ptr);
            }
        } else {
            set(4, static_cast<int32_t>(kStrOutOfNodes));
            call(f_00331DF0, 0x001D5B34u);
            const uint32_t old_head = lwu(cell_ptr);
            sw(0u, phob);
            sw(4u, old_head);
            sw(cell_ptr, 0u);
            exit_v0 = old_head;
        }
    }

    set(2, static_cast<int32_t>(exit_v0));
}

// ----------------------------------------------------------------------------
// 0x001D5B60  PhobListGetCell(const float* pos_vec3)
// ----------------------------------------------------------------------------
// Maps an XZ world position onto the 100x100 spatial hash grid at *(0x0048D2B4)
// (20m cells covering [-1000, +1000)m) and returns the cell-head address.
void decomp_001D5B60(void) {
    const uint32_t pos_ptr = reg(4);
    const float x = bf(lwu(pos_ptr + 0u));
    const int32_t cx = broadphase_point_to_cell(x);

    const float z = bf(lwu(pos_ptr + 8u));
    const int32_t cz = broadphase_point_to_cell(z);

    const uint32_t grid_base = lwu(kGlobalBroadphaseGridPtr);
    if (grid_base == 0u && mmo_pools::lifted_enabled()) {
        set(2, 0);
        return;
    }

    const uint32_t cell_index = static_cast<uint32_t>(cz * mmo_pools::kBroadphaseGridDim + cx);
    const uint32_t cell_addr = grid_base + (cell_index << 2);
    set(2, static_cast<int32_t>(cell_addr));
}

// ----------------------------------------------------------------------------
// 0x00177288  WorldRegisterParticipantCar(uint32_t car, int32_t slot)
// ----------------------------------------------------------------------------
// Registers `car` in participant slot `slot` (guest 0x00447458 for [0..19],
// host overflow for [20..] when lifted) and maps human pad -> slot at 0x004473C8.
void decomp_00177288(void) {
    const uint32_t car = reg(4);
    const int32_t slot = static_cast<int32_t>(reg(5));
    const bool lifted = mmo_pools::lifted_enabled();

    uint32_t exit_v0 = 0x50u;
    {
        Frame frame(0x40u);

        set(4, lw(kGlobalWorldProfileTag));
        set(5, 0);
        set(6, 0);
        call(f_00335D08, 0x001772B8u);

        if (!lifted) {
            sw(kGlobalParticipantSlots + static_cast<uint32_t>(slot << 2), car);
        } else {
            mmo_pools::participant_set(slot, car);
        }

        if (!lifted || car != 0u) {
            if (lw(car + kCarControllerTypeOff) == 0x50) {
                const uint32_t pad = static_cast<uint32_t>(lb(car + kCarHumanPadIndexOff)) & 3u;
                const uint32_t human_slot_addr = kGlobalHumanSlotTable + (pad << 2);
                sw(human_slot_addr, static_cast<uint32_t>(slot));
                exit_v0 = human_slot_addr;
            }
        }
    }

    set(2, static_cast<int32_t>(exit_v0));
    set(4, lw(kGlobalWorldProfileTag));
    set(5, 0);
    set(6, 0);
    f_00335D00();
}

// ----------------------------------------------------------------------------
// 0x00179A08  CarGetByParticipantIndex(int32_t slot)
// ----------------------------------------------------------------------------
// Returns the Car* registered for participant slot `slot`.
void decomp_00179A08(void) {
    const int32_t slot = static_cast<int32_t>(reg(4));
    if (!mmo_pools::lifted_enabled()) {
        set(2, lw(kGlobalParticipantSlots + static_cast<uint32_t>(slot << 2)));
        return;
    }
    set(2, static_cast<int32_t>(mmo_pools::participant_get(slot)));
}

}  // namespace

namespace mmo_pools {

bool lifted_enabled() {
    if (diff_in_original_side()) return false;
    if (g_lifted_override >= 0) return g_lifted_override != 0;
    static const bool diff_off = [] {
        const char *diff = std::getenv("EOD_DIFF");
        return !diff || !*diff;
    }();
    return diff_off;
}

void set_lifted_override_for_test(int mode) {
    g_lifted_override = mode;
}

// ---- Active Dynamic Entity Pool ----
void active_dyn_clear() {
    sw(kGlobalActiveDynCount, 0u);
    if (diff_in_original_side()) return;

    // Release sustained excess capacity once entity count stays low (matching render_queue.cpp).
    if (g_active_dyn_overflow.capacity() > 0 &&
        g_active_dyn_overflow.size() <= g_active_dyn_overflow.capacity() / 4) {
        if (++g_active_dyn_low_use_ticks >= 64u) {
            std::vector<uint32_t>().swap(g_active_dyn_overflow);
            g_active_dyn_low_use_ticks = 0u;
        }
    } else {
        g_active_dyn_low_use_ticks = 0u;
    }
    g_active_dyn_overflow.clear();
}

void active_dyn_push(uint32_t ent) {
    const int32_t idx = lw(kGlobalActiveDynCount);
    if (!lifted_enabled()) {
        sw(kGlobalActiveDynEntities + static_cast<uint32_t>(idx << 2), ent);
        sw(kGlobalActiveDynCount, static_cast<uint32_t>(idx + 1));
        return;
    }

    if (idx < 0) {
        sw(kGlobalActiveDynCount, 0u);
        return;
    }

    const uint32_t uidx = static_cast<uint32_t>(idx);
    if (uidx < kLegacyActiveDynCap) {
        sw(kGlobalActiveDynEntities + (uidx << 2), ent);
    } else {
        const size_t overflow_idx = static_cast<size_t>(uidx - kLegacyActiveDynCap);
        if (overflow_idx == g_active_dyn_overflow.size()) {
            g_active_dyn_overflow.push_back(ent);
        } else if (overflow_idx < g_active_dyn_overflow.size()) {
            g_active_dyn_overflow[overflow_idx] = ent;
        } else {
            g_active_dyn_overflow.resize(overflow_idx + 1u, 0u);
            g_active_dyn_overflow[overflow_idx] = ent;
        }
    }
    sw(kGlobalActiveDynCount, uidx + 1u);
}

int32_t active_dyn_count() {
    const int32_t count = lw(kGlobalActiveDynCount);
    if (!lifted_enabled()) return count;
    return count > 0 ? count : 0;
}

uint32_t active_dyn_get(int32_t index) {
    if (!lifted_enabled()) {
        return lwu(kGlobalActiveDynEntities + static_cast<uint32_t>(index << 2));
    }
    if (index < 0) return 0u;
    const uint32_t uidx = static_cast<uint32_t>(index);
    if (uidx < kLegacyActiveDynCap) {
        return lwu(kGlobalActiveDynEntities + (uidx << 2));
    }
    const size_t overflow_idx = static_cast<size_t>(uidx - kLegacyActiveDynCap);
    return (overflow_idx < g_active_dyn_overflow.size()) ? g_active_dyn_overflow[overflow_idx] : 0u;
}

void active_dyn_note_tick() {
    if (diff_in_original_side()) return;
    const int32_t count = lw(kGlobalActiveDynCount);
    if (count > 0) {
        limit_note("active dynamic entities (0x3CDBE8)", static_cast<uint64_t>(count),
                   lifted_enabled() ? 0 : kLegacyActiveDynCap, kLegacyActiveDynCap);
    }
}

// ---- Participant / Deferred Event Car Slots ----
void participant_set(int32_t slot, uint32_t car) {
    if (slot < 0 || slot >= kMaxSafeParticipantSlot) return;
    const uint32_t uslot = static_cast<uint32_t>(slot);
    if (uslot < kLegacyParticipantSlots) {
        sw(kGlobalParticipantSlots + (uslot << 2), car);
    } else {
        const size_t overflow_idx = static_cast<size_t>(uslot - kLegacyParticipantSlots);
        if (overflow_idx >= g_participant_overflow.size()) {
            g_participant_overflow.resize(overflow_idx + 1u, 0u);
        }
        g_participant_overflow[overflow_idx] = car;
    }
    if (!diff_in_original_side()) {
        note_participant_use();
    }
}

uint32_t participant_get(int32_t slot) {
    if (slot < 0 || slot >= kMaxSafeParticipantSlot) return 0u;
    const uint32_t uslot = static_cast<uint32_t>(slot);
    if (uslot < kLegacyParticipantSlots) {
        return lwu(kGlobalParticipantSlots + (uslot << 2));
    }
    const size_t overflow_idx = static_cast<size_t>(uslot - kLegacyParticipantSlots);
    return (overflow_idx < g_participant_overflow.size()) ? g_participant_overflow[overflow_idx] : 0u;
}

size_t participant_overflow_count() {
    return lifted_enabled() ? g_participant_overflow.size() : 0u;
}

uint32_t participant_overflow_at(size_t overflow_idx) {
    return (lifted_enabled() && overflow_idx < g_participant_overflow.size())
               ? g_participant_overflow[overflow_idx]
               : 0u;
}

// ---- Broadphase Overflow ----
bool broadphase_has_overflow() {
    return lifted_enabled() && g_broadphase_overflow_live > 0u;
}

void broadphase_cell_overflow_snapshot(uint32_t cell_ptr, std::vector<uint32_t> &out) {
    out.clear();
    if (!lifted_enabled() || g_broadphase_overflow_live == 0u) return;
    const auto it = g_broadphase_overflow.find(cell_ptr);
    if (it != g_broadphase_overflow.end() && !it->second.empty()) {
        out.assign(it->second.begin(), it->second.end());
    }
}

// ---- Scene Lifecycle & Diagnostics ----
void reset_scene_pools() {
    g_active_dyn_overflow.clear();
    g_active_dyn_low_use_ticks = 0u;
    g_participant_overflow.clear();
    g_broadphase_overflow.clear();
    g_broadphase_guest_live = 0u;
    g_broadphase_overflow_live = 0u;
}

void release_scene_pools() {
    std::vector<uint32_t>().swap(g_active_dyn_overflow);
    g_active_dyn_low_use_ticks = 0u;
    std::vector<uint32_t>().swap(g_participant_overflow);
    std::unordered_map<uint32_t, std::vector<uint32_t>>().swap(g_broadphase_overflow);
    g_broadphase_guest_live = 0u;
    g_broadphase_overflow_live = 0u;
}

PoolStats stats() {
    PoolStats s{};
    s.active_dyn_overflow_size = g_active_dyn_overflow.size();
    s.active_dyn_overflow_capacity = g_active_dyn_overflow.capacity();
    s.participant_overflow_size = g_participant_overflow.size();
    s.participant_overflow_capacity = g_participant_overflow.capacity();
    s.broadphase_guest_live = g_broadphase_guest_live;
    s.broadphase_overflow_live = g_broadphase_overflow_live;
    s.broadphase_overflow_buckets = g_broadphase_overflow.size();
    return s;
}

}  // namespace mmo_pools

extern "C" {

void f_001D5590(void) { diff_run(0x001D5590u, decomp_001D5590, f_001D5590_orig); }
void f_001D5768(void) { diff_run(0x001D5768u, decomp_001D5768, f_001D5768_orig); }
void f_001D5A28(void) { diff_run(0x001D5A28u, decomp_001D5A28, f_001D5A28_orig); }
void f_001D5AF0(void) { diff_run(0x001D5AF0u, decomp_001D5AF0, f_001D5AF0_orig); }
void f_001D5B60(void) { diff_run(0x001D5B60u, decomp_001D5B60, f_001D5B60_orig); }
void f_00177288(void) { diff_run(0x00177288u, decomp_00177288, f_00177288_orig); }
void f_00179A08(void) { diff_run(0x00179A08u, decomp_00179A08, f_00179A08_orig); }

}  // extern "C"
