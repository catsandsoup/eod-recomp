#pragma once
// R0.2b: Static Mega-VBO + Merged Index Draw Batcher.
// Pure, deterministic draw-order-preserving batching for Plume flush() and flush_shadows().
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace native::batch {

struct BatchItemMeta {
    uint32_t item_index = 0;       // index into g_r.pending / shadow_pending
    uint64_t pipe_id = 0;          // pipeline key + modern fast_variant + material
    uintptr_t tex_set = 0;         // RenderDescriptorSet* (texture + sampler)
    uintptr_t scene_input = 0;     // RenderDescriptorSet* (modern scene input, 0 in Classic)
    uint32_t mega_page = ~0u;      // StaticMegaVB page index (~0u = not in MegaVB)
    int32_t sc[4] = {0, 0, 0, 0};  // exact scissor rect (scaled pixels)
    uint32_t pc_words[32] = {};    // exact 128-byte PushConstants payload
    uint32_t first_instance = 0;   // K_STATIC_QUEUE projection instance index
    uint64_t key_hash = 0;         // 64-bit hash of the exact BatchKey
    bool batch_eligible = false;   // eligible for MegaVB + merged IB batching
    bool static_queue = false;     // K_STATIC_QUEUE active
    bool opaque_reorderable = false; // opaque + depth_test + depth_write + !second + WORLD/QUEUE
    bool is_second = false;        // AFAIL pass 2 (it.second)
};

struct BatchRun {
    uint32_t first_meta = 0;       // start offset in the reordered BatchItemMeta array
    uint32_t count = 1;            // number of items coalesced into this single GPU draw
    bool merged = false;           // true when count > 1 (uses MegaVB + FrameBatchIB)
};

inline uint64_t mix64(uint64_t x) noexcept {
    x ^= x >> 30;
    x *= 0xBF58476D1CE4E5B9ull;
    x ^= x >> 27;
    x *= 0x94D049BB133111EBull;
    return x ^ (x >> 31);
}

inline uint64_t compute_batch_key_hash(const BatchItemMeta &m) noexcept {
    uint64_t h = mix64(m.pipe_id ^ 0x9E3779B97F4A7C15ull);
    h = mix64(h ^ static_cast<uint64_t>(m.tex_set));
    h = mix64(h ^ static_cast<uint64_t>(m.scene_input));
    h = mix64(h ^ (static_cast<uint64_t>(m.mega_page) << 1) ^ (m.static_queue ? 1ull : 0ull));
    uint64_t sc01 = (static_cast<uint64_t>(static_cast<uint32_t>(m.sc[0])) << 32) |
                    static_cast<uint32_t>(m.sc[1]);
    uint64_t sc23 = (static_cast<uint64_t>(static_cast<uint32_t>(m.sc[2])) << 32) |
                    static_cast<uint32_t>(m.sc[3]);
    h = mix64(h ^ sc01);
    h = mix64(h ^ sc23);
    for (int i = 0; i < 32; i += 2) {
        uint64_t w = (static_cast<uint64_t>(m.pc_words[i]) << 32) | m.pc_words[i + 1];
        h = mix64(h ^ w);
    }
    return h;
}

inline bool same_batch_key(const BatchItemMeta &a, const BatchItemMeta &b) noexcept {
    if (a.key_hash != b.key_hash) return false;
    if (a.pipe_id != b.pipe_id || a.tex_set != b.tex_set || a.scene_input != b.scene_input ||
        a.mega_page != b.mega_page || a.static_queue != b.static_queue)
        return false;
    if (a.sc[0] != b.sc[0] || a.sc[1] != b.sc[1] || a.sc[2] != b.sc[2] || a.sc[3] != b.sc[3])
        return false;
    return std::memcmp(a.pc_words, b.pc_words, sizeof(a.pc_words)) == 0;
}

// Reusable scratch workspace to avoid per-flush heap allocations.
struct BatchScratch {
    std::vector<BatchItemMeta> tmp;
    std::vector<uint32_t> group_rep;    // representative index in segment for each unique BatchKey
    std::vector<uint32_t> group_count;  // item count per unique BatchKey
    std::vector<uint32_t> group_offset; // write cursor per unique BatchKey
    std::vector<uint32_t> item_group;   // assigned group id per item in segment
    std::vector<uint32_t> hash_head;    // open-addressed hash table -> group index + 1 (0 = empty)
    std::vector<uint32_t> hash_next;    // chaining next group index + 1
};

// Reorders only mathematically order-independent opaque segments and AFAIL (P, S) runs,
// then coalesces adjacent identical-key batch-eligible items into BatchRuns.
inline void build_draw_batches(std::vector<BatchItemMeta> &items,
                               std::vector<BatchRun> &out_runs,
                               BatchScratch &scratch) {
    out_runs.clear();
    const size_t n = items.size();
    if (n == 0) return;

    // Pass 1: Stable grouping within each maximal contiguous opaque_reorderable segment.
    for (size_t s = 0; s < n;) {
        if (!items[s].opaque_reorderable) {
            ++s;
            continue;
        }
        size_t e = s + 1;
        while (e < n && items[e].opaque_reorderable) ++e;
        const size_t seg_len = e - s;
        if (seg_len >= 3) {
            scratch.group_rep.clear();
            scratch.group_count.clear();
            scratch.item_group.resize(seg_len);
            scratch.hash_next.clear();

            size_t table_size = 16;
            while (table_size < seg_len * 2) table_size <<= 1;
            const size_t table_mask = table_size - 1;
            scratch.hash_head.assign(table_size, 0u);

            for (size_t i = 0; i < seg_len; ++i) {
                const BatchItemMeta &cur = items[s + i];
                const size_t bucket = static_cast<size_t>(cur.key_hash) & table_mask;
                uint32_t g = scratch.hash_head[bucket];
                uint32_t found = ~0u;
                while (g != 0) {
                    const uint32_t gi = g - 1;
                    if (same_batch_key(items[s + scratch.group_rep[gi]], cur)) {
                        found = gi;
                        break;
                    }
                    g = scratch.hash_next[gi];
                }
                if (found == ~0u) {
                    found = static_cast<uint32_t>(scratch.group_rep.size());
                    scratch.group_rep.push_back(static_cast<uint32_t>(i));
                    scratch.group_count.push_back(1u);
                    scratch.hash_next.push_back(scratch.hash_head[bucket]);
                    scratch.hash_head[bucket] = found + 1;
                } else {
                    scratch.group_count[found]++;
                }
                scratch.item_group[i] = found;
            }

            // Only copy/reorder if grouping actually merges at least one non-adjacent pair.
            if (scratch.group_rep.size() < seg_len) {
                const size_t ng = scratch.group_count.size();
                scratch.group_offset.resize(ng);
                uint32_t running = 0;
                for (size_t g = 0; g < ng; ++g) {
                    scratch.group_offset[g] = running;
                    running += scratch.group_count[g];
                }
                scratch.tmp.resize(seg_len);
                for (size_t i = 0; i < seg_len; ++i) {
                    const uint32_t dst = scratch.group_offset[scratch.item_group[i]]++;
                    scratch.tmp[dst] = items[s + i];
                }
                for (size_t i = 0; i < seg_len; ++i) items[s + i] = scratch.tmp[i];
            }
        }
        s = e;
    }

    // Pass 2: De-interleave contiguous AFAIL (Primary, Secondary) runs with identical
    // primary key and identical secondary key: [P0,S0,P1,S1,...] -> [P0,P1,...,S0,S1,...].
    for (size_t i = 0; i + 3 < n;) {
        if (items[i].batch_eligible && !items[i].is_second &&
            items[i + 1].batch_eligible && items[i + 1].is_second) {
            size_t pairs = 1;
            while (i + pairs * 2 + 1 < n) {
                const BatchItemMeta &p = items[i + pairs * 2];
                const BatchItemMeta &s = items[i + pairs * 2 + 1];
                if (!p.batch_eligible || p.is_second || !s.batch_eligible || !s.is_second) break;
                if (!same_batch_key(items[i], p) || !same_batch_key(items[i + 1], s)) break;
                ++pairs;
            }
            if (pairs >= 2) {
                scratch.tmp.resize(pairs * 2);
                for (size_t k = 0; k < pairs; ++k) {
                    scratch.tmp[k] = items[i + k * 2];
                    scratch.tmp[pairs + k] = items[i + k * 2 + 1];
                }
                for (size_t k = 0; k < pairs * 2; ++k) items[i + k] = scratch.tmp[k];
                i += pairs * 2;
                continue;
            }
        }
        ++i;
    }

    // Pass 3: Coalesce adjacent batch-eligible items with identical BatchKey into BatchRuns.
    out_runs.reserve(n);
    for (size_t i = 0; i < n;) {
        if (!items[i].batch_eligible) {
            out_runs.push_back(BatchRun{static_cast<uint32_t>(i), 1u, false});
            ++i;
            continue;
        }
        size_t j = i + 1;
        while (j < n && items[j].batch_eligible && same_batch_key(items[i], items[j])) ++j;
        const uint32_t count = static_cast<uint32_t>(j - i);
        out_runs.push_back(BatchRun{static_cast<uint32_t>(i), count, count > 1u});
        i = j;
    }
}

}  // namespace native::batch
