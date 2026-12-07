// resident_vram.h - R0.2a Resident Native GPU Texture & Shadow GS VRAM Registry.
//
// Eliminates the 4 MB PS2 GS VRAM per-frame paging/swizzle loop when Native Plume
// renders the scene: host->local texture uploads are fingerprinted by linear content
// hash and tracked per 14-bit GS block pointer (dbp) without eagerly swizzling into
// gs::vram[]. Native Plume resolves already-resident GPU textures in O(1) from the
// shadow slot's content hash + CLUT palette hash. Any first-time decode or legacy
// GS reader (CLUT load, local->local transfer, Vulkan GS fallback, display-from-VRAM)
// materializes the exact PS2 swizzled bytes into gs::vram[] on demand.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <unordered_map>

#ifndef XXH_INLINE_ALL
#define XXH_INLINE_ALL
#endif
#include "xxhash.h"

namespace gs {

constexpr uint32_t kShadowBlocks = 16384;   // 4 MiB / 256-byte GS blocks
constexpr uint32_t kShadowPages = 512;      // 4 MiB / 8 KiB GS pages
constexpr uint16_t kShadowNoOwner = 0xFFFF;

struct ShadowUploadMeta {
    uint32_t dbp = 0;
    uint32_t dbw = 0;
    uint32_t dpsm = 0;
    uint32_t w = 0;
    uint32_t h = 0;
    uint32_t byte_size = 0;
};

// Zero-refcount, zero-list-splice linear payload store keyed by 64-bit upload hash.
// During a 16-car race, total unique texture bytes is ~5-15 MB (cap: 128 MB).
// When the cap is reached, ShadowVram materializes all active unmaterialized slots
// before clearing the store, guaranteeing raw pointers in ShadowSlot never dangle.
class ResidentLinearStore {
public:
    explicit ResidentLinearStore(size_t max_bytes = 128ull << 20) : max_bytes_(max_bytes) {
        entries_.reserve(2048);
    }

    struct Buffer {
        std::unique_ptr<uint8_t[]> data;
        uint32_t size = 0;
    };

    const uint8_t *find(uint64_t hash, uint32_t size) {
        const auto it = entries_.find(hash);
        if (it != entries_.end() && it->second.size == size) {
            hits_++;
            return it->second.data.get();
        }
        const auto pit = prev_entries_.find(hash);
        if (pit != prev_entries_.end() && pit->second.size == size) {
            hits_++;
            return pit->second.data.get();
        }
        return nullptr;
    }

    bool would_exceed_budget(uint32_t add_bytes) const {
        return total_bytes_ + add_bytes > max_bytes_ && !entries_.empty();
    }

    const uint8_t *insert(uint64_t hash, const uint8_t *data, uint32_t size) {
        misses_++;
        auto buf = std::make_unique<uint8_t[]>(size);
        std::memcpy(buf.get(), data, size);
        const uint8_t *ptr = buf.get();
        auto &slot = entries_[hash];
        if (slot.data) total_bytes_ -= slot.size;
        slot.data = std::move(buf);
        slot.size = size;
        total_bytes_ += size;
        return ptr;
    }

    // Budget clear: retains one previous generation in prev_entries_ so in-flight
    // async EE->GS upload refs from the prior epoch still resolve safely.
    void rotate_for_budget() {
        prev_entries_ = std::move(entries_);
        entries_.clear();
        total_bytes_ = 0;
        evictions_++;
    }

    void clear() {
        entries_.clear();
        prev_entries_.clear();
        total_bytes_ = 0;
        evictions_++;
    }

    size_t bytes() const { return total_bytes_; }
    size_t size() const { return entries_.size(); }
    uint64_t hits() const { return hits_; }
    uint64_t misses() const { return misses_; }
    uint64_t evictions() const { return evictions_; }

private:
    size_t max_bytes_;
    size_t total_bytes_ = 0;
    std::unordered_map<uint64_t, Buffer> entries_;
    std::unordered_map<uint64_t, Buffer> prev_entries_;
    uint64_t hits_ = 0;
    uint64_t misses_ = 0;
    uint64_t evictions_ = 0;
};

struct ShadowSlot {
    uint64_t upload_hash = 0;
    ShadowUploadMeta meta{};
    uint16_t block_first = 0;
    uint16_t block_count = 0;
    uint32_t vram_clock = 0;
    const uint8_t *linear_bytes = nullptr;
    bool active = false;
    bool materialized = false;
};

struct ShadowVramStats {
    uint64_t uploads_shadowed = 0;
    uint64_t uploads_ref_fast = 0;
    uint64_t linear_store_hits = 0;
    uint64_t materializations = 0;
    uint64_t bytes_skipped = 0;
    uint64_t resident_tex_hits = 0;
    uint64_t resident_tex_misses = 0;
    uint64_t clut_fast_skips = 0;
};

// Computes a deterministic 64-bit content hash for a linear host->local upload.
inline uint64_t hash_linear_upload(const ShadowUploadMeta &meta, const uint8_t *bytes) {
    const uint64_t seed = (uint64_t(meta.dpsm) << 48) ^ (uint64_t(meta.dbw) << 40) ^
                          (uint64_t(meta.w) << 20) ^ uint64_t(meta.h);
    return XXH3_64bits_withSeed(bytes, meta.byte_size, seed ^ 0x523032415652414Dull);
}

// Fast O(1) EE-side content fingerprint for validating cached EE RAM texture addresses.
// Buffers <= 1024 bytes (all CLUTs & small mips) are hashed 100% exhaustively; larger
// textures sample head 64B + tail 64B + 32 strided 8B words across the full buffer.
inline uint64_t fast_upload_fingerprint(const uint8_t *bytes, uint32_t size) {
    if (size <= 1024u) {
        return XXH3_64bits_withSeed(bytes, size, 0x4545465031303234ull);
    }
    uint64_t sample[48];
    std::memcpy(sample, bytes, 64);
    std::memcpy(sample + 8, bytes + size - 64, 64);
    const uint32_t span = size - 8u;
    for (uint32_t i = 0; i < 32; ++i) {
        const uint32_t off = uint32_t((uint64_t(i) * span) / 31u) & ~7u;
        std::memcpy(&sample[16 + i], bytes + off, 8);
    }
    return XXH3_64bits_withSeed(sample, sizeof(sample), uint64_t(size) ^ 0x4545465053545249ull);
}

// Computes an O(1) resident GPU texture cache key from shadow slot upload hashes +
// GS texture format/dimensions/sampling-pitch/CLUT/TEXA state.
inline uint64_t resident_texture_key(const ShadowSlot *const *mips, const uint32_t *mip_tbw,
                                     uint32_t mip_count, uint32_t tpsm, uint32_t tw, uint32_t th,
                                     uint64_t palette_hash, uint32_t texa_bits) {
    uint64_t buf[18];
    uint32_t n = 0;
    buf[n++] = uint64_t(tpsm) | (uint64_t(tw) << 16) | (uint64_t(th) << 32) | (uint64_t(mip_count) << 48);
    buf[n++] = palette_hash;
    buf[n++] = uint64_t(texa_bits);
    for (uint32_t l = 0; l < mip_count && l < 7; ++l) {
        const ShadowSlot *s = mips[l];
        const uint32_t tbw = mip_tbw ? (mip_tbw[l] & 0x3Fu) : 0u;
        buf[n++] = s->upload_hash;
        buf[n++] = uint64_t(s->meta.dpsm) | (uint64_t(s->meta.dbw) << 8) |
                   (uint64_t(s->meta.w) << 16) | (uint64_t(s->meta.h) << 32) |
                   (uint64_t(s->meta.dbp & 31u) << 48) | (uint64_t(tbw) << 56);
    }
    return XXH3_64bits_withSeed(buf, n * sizeof(uint64_t), 0x5245534944454E54ull);
}

class ShadowVram {
public:
    explicit ShadowVram(size_t linear_store_budget = 128ull << 20) : store_(linear_store_budget) {
        block_owner_.fill(kShadowNoOwner);
        page_shadow_count_.fill(0);
    }

    void reset() {
        for (uint32_t i = 0; i < kShadowBlocks; ++i) {
            if (slots_[i].active) {
                slots_[i] = ShadowSlot{};
            }
        }
        block_owner_.fill(kShadowNoOwner);
        page_shadow_count_.fill(0);
        store_.clear();
        stats_ = ShadowVramStats{};
    }

    const ShadowSlot *lookup_slot(uint32_t dbp) const {
        const ShadowSlot &s = slots_[dbp & (kShadowBlocks - 1)];
        return s.active ? &s : nullptr;
    }

    bool page_has_shadow(uint32_t page) const {
        return page_shadow_count_[page & (kShadowPages - 1)] != 0;
    }

    const uint8_t *find_linear(uint64_t upload_hash, uint32_t byte_size) {
        return store_.find(upload_hash, byte_size);
    }

    // Ensures linear bytes are cached in the resident store (used when an eligible upload
    // fell back to non-shadow swizzle so subsequent EE upload refs still find the bytes).
    template <typename MaterializeFn>
    void cache_linear_bytes(uint64_t hash, const uint8_t *bytes, uint32_t byte_size,
                            MaterializeFn &&materialize_fn) {
        if (store_.find(hash, byte_size)) return;
        if (store_.would_exceed_budget(byte_size)) {
            materialize_all(materialize_fn);
            for (uint32_t i = 0; i < kShadowBlocks; ++i) {
                if (slots_[i].active) slots_[i].linear_bytes = nullptr;
            }
            store_.rotate_for_budget();
        }
        store_.insert(hash, bytes, byte_size);
    }

    // Zero-copy, zero-hash fast path when caller already resolved linear pointer.
    template <typename MaterializeFn>
    void record_upload_ref_ptr(const ShadowUploadMeta &meta, uint64_t upload_hash, const uint8_t *linear,
                               uint32_t block_count, uint32_t vram_clock, MaterializeFn &&materialize_fn) {
        bind_slot(meta, upload_hash, linear, block_count, vram_clock, materialize_fn);
        stats_.uploads_shadowed++;
        stats_.uploads_ref_fast++;
        stats_.linear_store_hits++;
        stats_.bytes_skipped += meta.byte_size;
    }

    // Zero-copy, zero-hash fast path when EE already validated upload_hash is resident.
    // Returns false if upload_hash is no longer in the linear store (e.g., after reset).
    template <typename MaterializeFn>
    bool record_upload_ref(const ShadowUploadMeta &meta, uint64_t upload_hash, uint32_t block_count,
                           uint32_t vram_clock, MaterializeFn &&materialize_fn) {
        const uint8_t *linear = store_.find(upload_hash, meta.byte_size);
        if (!linear) return false;
        record_upload_ref_ptr(meta, upload_hash, linear, block_count, vram_clock, materialize_fn);
        return true;
    }

    // Records a complete origin-aligned upload at meta.dbp covering [dbp, dbp + block_count).
    template <typename MaterializeFn>
    uint64_t record_upload(const ShadowUploadMeta &meta, const uint8_t *bytes, uint32_t block_count,
                           uint32_t vram_clock, MaterializeFn &&materialize_fn,
                           uint64_t precomputed_hash = 0) {
        if (block_count == 0 || block_count > kShadowBlocks) return 0;
        const uint64_t hash = precomputed_hash ? precomputed_hash : hash_linear_upload(meta, bytes);
        const uint8_t *linear = store_.find(hash, meta.byte_size);
        const bool store_hit = (linear != nullptr);
        if (!linear) {
            if (store_.would_exceed_budget(meta.byte_size)) {
                materialize_all(materialize_fn);
                // Detach all linear_bytes pointers before rotating store (slots stay active+materialized).
                for (uint32_t i = 0; i < kShadowBlocks; ++i) {
                    if (slots_[i].active) slots_[i].linear_bytes = nullptr;
                }
                store_.rotate_for_budget();
            }
            linear = store_.insert(hash, bytes, meta.byte_size);
        }
        bind_slot(meta, hash, linear, block_count, vram_clock, materialize_fn);
        stats_.uploads_shadowed++;
        if (store_hit) stats_.linear_store_hits++;
        stats_.bytes_skipped += meta.byte_size;
        return hash;
    }

    template <typename MaterializeFn>
    void materialize_slot(uint32_t dbp, MaterializeFn &&materialize_fn) {
        ShadowSlot &s = slots_[dbp & (kShadowBlocks - 1)];
        if (!s.active || s.materialized) return;
        if (s.linear_bytes) {
            materialize_fn(s.meta, s.linear_bytes);
        }
        s.materialized = true;
        stats_.materializations++;
    }

    template <typename MaterializeFn>
    void materialize_pages(uint32_t first, uint32_t count, MaterializeFn &&materialize_fn) {
        const uint32_t limit = count > kShadowPages ? kShadowPages : count;
        for (uint32_t i = 0; i < limit; ++i) {
            const uint32_t p = (first + i) & (kShadowPages - 1);
            if (page_shadow_count_[p] == 0) continue;
            const uint32_t b0 = p << 5;
            for (uint32_t j = 0; j < 32; ++j) {
                const uint16_t owner = block_owner_[b0 + j];
                if (owner != kShadowNoOwner && !slots_[owner].materialized) {
                    materialize_slot(owner, materialize_fn);
                }
            }
        }
    }

    template <typename MaterializeFn>
    void invalidate_pages(uint32_t first, uint32_t count, bool materialize_before_drop,
                          MaterializeFn &&materialize_fn) {
        const uint32_t limit = count > kShadowPages ? kShadowPages : count;
        for (uint32_t i = 0; i < limit; ++i) {
            const uint32_t p = (first + i) & (kShadowPages - 1);
            if (page_shadow_count_[p] == 0) continue;
            const uint32_t b0 = p << 5;
            for (uint32_t j = 0; j < 32; ++j) {
                const uint16_t owner = block_owner_[b0 + j];
                if (owner != kShadowNoOwner) {
                    if (materialize_before_drop && !slots_[owner].materialized) {
                        materialize_slot(owner, materialize_fn);
                    }
                    release_slot_blocks(owner);
                }
            }
        }
    }

    ShadowVramStats &stats() { return stats_; }
    const ShadowVramStats &stats() const { return stats_; }
    const ResidentLinearStore &store() const { return store_; }

private:
    template <typename MaterializeFn>
    void materialize_all(MaterializeFn &&materialize_fn) {
        for (uint32_t i = 0; i < kShadowBlocks; ++i) {
            if (slots_[i].active && !slots_[i].materialized) {
                materialize_slot(i, materialize_fn);
            }
        }
    }

    template <typename MaterializeFn>
    void bind_slot(const ShadowUploadMeta &meta, uint64_t hash, const uint8_t *linear,
                   uint32_t block_count, uint32_t vram_clock, MaterializeFn &&materialize_fn) {
        const uint32_t dbp = meta.dbp & (kShadowBlocks - 1);
        ShadowSlot &slot = slots_[dbp];
        const bool same_span = slot.active && slot.block_first == dbp && slot.block_count == block_count;
        if (!same_span) {
            if (slot.active) release_slot_blocks(dbp);
            for (uint32_t i = 0; i < block_count; ++i) {
                const uint32_t b = (dbp + i) & (kShadowBlocks - 1);
                const uint16_t prev = block_owner_[b];
                if (prev != kShadowNoOwner && prev != dbp) {
                    evict_overlapping_slot(prev, dbp, block_count, materialize_fn);
                }
                if (block_owner_[b] == kShadowNoOwner) {
                    block_owner_[b] = uint16_t(dbp);
                    page_shadow_count_[b >> 5]++;
                }
            }
        }
        slot.upload_hash = hash;
        slot.meta = meta;
        slot.block_first = uint16_t(dbp);
        slot.block_count = uint16_t(block_count);
        slot.vram_clock = vram_clock;
        slot.linear_bytes = linear;
        slot.active = true;
        slot.materialized = false;
    }

    void release_slot_blocks(uint32_t dbp) {
        ShadowSlot &s = slots_[dbp & (kShadowBlocks - 1)];
        if (!s.active) return;
        for (uint32_t i = 0; i < s.block_count; ++i) {
            const uint32_t b = (s.block_first + i) & (kShadowBlocks - 1);
            if (block_owner_[b] == dbp) {
                block_owner_[b] = kShadowNoOwner;
                if (page_shadow_count_[b >> 5] > 0) page_shadow_count_[b >> 5]--;
            }
        }
        s.active = false;
        s.materialized = false;
        s.linear_bytes = nullptr;
    }

    static bool range_contains_all(uint32_t cover_first, uint32_t cover_count,
                                   uint32_t sub_first, uint32_t sub_count) {
        if (cover_count >= kShadowBlocks) return true;
        if (sub_count > cover_count) return false;
        const uint32_t rel = (sub_first - cover_first) & (kShadowBlocks - 1);
        return rel + sub_count <= cover_count;
    }

    template <typename MaterializeFn>
    void evict_overlapping_slot(uint16_t prev, uint32_t new_first, uint32_t new_count,
                                MaterializeFn &&materialize_fn) {
        ShadowSlot &ps = slots_[prev];
        if (!ps.active) return;
        if (!ps.materialized && !range_contains_all(new_first, new_count, ps.block_first, ps.block_count)) {
            materialize_slot(prev, materialize_fn);
        }
        release_slot_blocks(prev);
    }

    std::array<ShadowSlot, kShadowBlocks> slots_{};
    std::array<uint16_t, kShadowBlocks> block_owner_{};
    std::array<uint8_t, kShadowPages> page_shadow_count_{};
    ResidentLinearStore store_;
    ShadowVramStats stats_{};
};

}  // namespace gs
