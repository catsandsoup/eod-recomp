// Native fixed-element pools (SLUS_209.10 0x12F690 init, 0x12FBE0 alloc, 0x12FBC0 free, 0x12FB58 reset,
// 0x12F718 destroy) as readable C++, without their capacity cap: an empty pool grows by another block of
// its native element count instead of Panic("out of memory in pool(%s)"). Native blocks keep their
// order and contents; extra blocks come from the same guest heap allocator (0x12E9B0) and are released
// with the pool. Pools sized for twenty cars (MotiveTG/ParkerTG, AI tactics) carry any grid this way.
//
// Pool object: +0x0 enabled, +0x4 storage is external, +0x8 name, +0xC storage, +0x10 free list
// (first word of a free element = next), +0x14 element size, +0x18 element count, +0x1C live count,
// +0x20 vtable.
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/log.h"
#include "core/memory.h"

#include <cstdio>
#include <unordered_map>
#include <vector>

extern "C" {
void f_0012E9B0(void);  // MemAllocNamed(name, bytes) -> block
void f_0012DB78(void);  // MemFree(block)
void f_0012FBE0_orig(void);
void f_0012FB58_orig(void);
void f_0012F718_orig(void);
void f_0012F690_orig(void);
}

namespace {
constexpr uint32_t kEnabled = 0x0, kName = 0x8, kFree = 0x10, kElemSize = 0x14, kElemCount = 0x18,
                   kLive = 0x1C;

std::unordered_map<uint32_t, std::vector<uint32_t>> g_extra;  // pool -> extra blocks (guest addresses)

// Threads elements [block, block + count * size) onto the pool's free list.
void thread_block(uint32_t pool, uint32_t block, uint32_t count, uint32_t size) {
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t e = block + i * size;
        ee_w32(e, i + 1 < count ? e + size : ee_r32(pool + kFree));
    }
    ee_w32(pool + kFree, block);
}

bool grow(uint32_t pool) {
    const uint32_t size = ee_r32(pool + kElemSize), count = ee_r32(pool + kElemCount);
    if (!size || !count || size > 0x100000 || count > 0x100000) return false;
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = ee_r32(pool + kName);
    g_ee.r[5].ud[0] = count * size;
    f_0012E9B0();
    const uint32_t block = g_ee.r[2].uw[0];
    g_ee = saved;
    if (!block) return false;
    auto &blocks = g_extra[pool];
    blocks.push_back(block);
    thread_block(pool, block, count, size);
    LOG_V("pool %08X: +%u elements of 0x%X (block %zu)", pool, count, size, blocks.size());
    fprintf(stderr, "[probe] grow pool %08x block %08x\n", pool, block);
    return true;
}

// 0x12FBE0: pop the free list; Panic when empty (native) -> grow here.
void decomp_0012FBE0(void) {
    const uint32_t pool = arg_u32(0);
    uint32_t e = ee_r32(pool + kFree);
    if (!e) {
        if (!ee_r32(pool + kEnabled)) { ret_s32(0); return; }
        if (diff_in_original_side() || !grow(pool)) {
            f_0012FBE0_orig();  // native Panic path (heap exhausted)
            return;
        }
        e = ee_r32(pool + kFree);
    }
    ee_w32(pool + kFree, ee_r32(e));
    ee_w32(pool + kLive, ee_r32(pool + kLive) + 1);
    ret_s32(static_cast<int32_t>(e));
}
} // namespace

extern "C" void f_0012FBE0(void) { diff_run(0x0012FBE0u, decomp_0012FBE0, f_0012FBE0_orig); }

// 0x12FB58 reset: native rebuild of the first block, then the extra blocks follow it.
extern "C" void f_0012FB58(void) {
    const uint32_t pool = arg_u32(0);
    f_0012FB58_orig();
    auto it = g_extra.find(pool);
    if (it == g_extra.end()) return;
    const uint32_t size = ee_r32(pool + kElemSize), count = ee_r32(pool + kElemCount);
    for (uint32_t block : it->second) thread_block(pool, block, count, size);
}

// 0x12F718 destroy: release the extra blocks with the pool.
extern "C" void f_0012F718(void) {
    const uint32_t pool = arg_u32(0);
    auto it = g_extra.find(pool);
    if (it != g_extra.end()) {
        const EEState saved = g_ee;
        for (uint32_t block : it->second) {
            g_ee.r[4].ud[0] = block;
            f_0012DB78();
        }
        g_ee = saved;
        g_extra.erase(it);
    }
    f_0012F718_orig();
}

// 0x12F690 init: a pool object constructed at a reused address starts with no extra blocks.
extern "C" void f_0012F690(void) {
    g_extra.erase(arg_u32(0));
    f_0012F690_orig();
}
