// eod_core memory: reserved-slab bump arenas + string interner.
// Spec: docs/CPP20_ARCHITECTURE_SPEC.md "eod_core memory/CPU".
// Invariants:
//  - Each arena reserves its full capacity of address space once and commits pages on demand;
//    no allocation ever falls back to the heap. Overflow logs once, bumps overflow_count(),
//    and returns an empty span / nullptr (callers treat it as a hard error).
//  - reset() is O(1): rewinds the bump offset and keeps committed pages warm.
//  - alloc is thread-safe (lock-free CAS bump; the rare page commit takes a mutex).
//    reset()/rewind() must not race with alloc.
//  - Only implicit-lifetime / trivially destructible types: reset never runs destructors.
#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <span>
#include <string_view>
#include <type_traits>

#include "core/hot_path.h"

namespace eod::core {

// Log sink for core diagnostics (default: stderr). Not for hot-path use except overflow reports.
using LogFn = void (*)(const char* msg);
void set_log_sink(LogFn fn);
void log_error(const char* fmt, ...);
void log_info(const char* fmt, ...);

class Arena {
public:
    Arena(const char* name, std::size_t reserve_bytes);
    ~Arena();
    Arena(const Arena&) = delete;
    Arena& operator=(const Arena&) = delete;

    void* alloc_bytes(std::size_t bytes, std::size_t align);

    template <class T>
    std::span<T> alloc(std::size_t n) {
        static_assert(std::is_trivially_destructible_v<T>, "arena memory is reclaimed without destructors");
        void* p = alloc_bytes(n * sizeof(T), alignof(T));
        if (!p) return {};
        return {std::uninitialized_default_construct_n(static_cast<T*>(p), n) - n, n};
    }
    template <class T>
    std::span<T> alloc_zeroed(std::size_t n) {
        auto s = alloc<T>(n);
        if (!s.empty()) std::memset(static_cast<void*>(s.data()), 0, s.size_bytes());
        return s;
    }
    template <class T>
    std::span<T> copy(std::span<const T> src) {
        auto s = alloc<T>(src.size());
        if (!s.empty() || src.empty()) std::memcpy(static_cast<void*>(s.data()), src.data(), src.size_bytes());
        return s;
    }

    // Give back the tail of the most recent allocation (no-op if another allocation followed).
    template <class T>
    std::span<T> shrink_last(std::span<T> s, std::size_t new_count) {
        shrink_bytes(reinterpret_cast<std::byte*>(s.data()), s.size_bytes(), new_count * sizeof(T));
        return s.first(new_count < s.size() ? new_count : s.size());
    }

    using Marker = std::size_t;
    Marker mark() const { return offset_.value.load(std::memory_order_relaxed); }
    void rewind(Marker m);
    void reset() { rewind(0); }
    // Return committed pages beyond `keep_bytes` to the OS (unload path, not per frame).
    void trim(std::size_t keep_bytes = 0);

    const char* name() const { return name_; }
    std::size_t used() const { return offset_.value.load(std::memory_order_relaxed); }
    std::size_t committed() const { return committed_.load(std::memory_order_relaxed); }
    std::size_t capacity() const { return reserved_; }
    std::size_t high_water() const { return high_water_.load(std::memory_order_relaxed); }
    std::uint64_t overflow_count() const { return overflows_.load(std::memory_order_relaxed); }
    bool owns(const void* p) const {
        return p >= base_ && p < static_cast<const std::byte*>(static_cast<const void*>(base_)) + reserved_;
    }

private:
    void shrink_bytes(std::byte* p, std::size_t old_bytes, std::size_t new_bytes);
    bool ensure_committed(std::size_t end);

    const char* name_;
    std::byte* base_ = nullptr;
    std::size_t reserved_ = 0;
    CachePadded<std::atomic<std::size_t>> offset_;  // bump cursor, own cache line
    std::atomic<std::size_t> committed_{0};
    std::atomic<std::size_t> high_water_{0};
    std::atomic<std::uint64_t> overflows_{0};
    std::mutex commit_mu_;
};

// Interned, NUL-terminated strings with stable addresses for the process lifetime (or until the
// owning arena resets). Fixed-capacity open-addressing table, allocated once on the arena.
class StringInterner {
public:
    StringInterner(Arena& arena, std::uint32_t capacity_pow2 = 1u << 16);
    // Returns a view into arena memory (data()[size()] == 0); empty view on overflow.
    std::string_view intern(std::string_view s);
    std::uint32_t size() const { return count_; }

private:
    struct Entry {
        std::uint64_t hash;
        const char* str;
        std::uint32_t len;
    };
    Arena& arena_;
    std::span<Entry> table_;
    std::uint32_t count_ = 0;
    std::mutex mu_;
};

// Registries, interned strings, manifest. Lives for the process.
class PersistentArena : public Arena {
public:
    explicit PersistentArena(std::size_t reserve_bytes = std::size_t(1) << 30)
        : Arena("persistent", reserve_bytes), strings(*this) {}
    StringInterner strings;
};

// One contiguous slab per loaded track; reset() on unload/eviction is O(1).
class TrackArena : public Arena {
public:
    explicit TrackArena(std::size_t reserve_bytes = std::size_t(1) << 30) : Arena("track", reserve_bytes) {}
};

// Per-frame scratch (cull lists, ray hits, UI strings, overlay verts). Double-buffered:
// begin_frame() flips, so the previous frame's allocations stay valid while it is rendered.
class FrameArena {
public:
    explicit FrameArena(std::size_t reserve_bytes_each = std::size_t(256) << 20)
        : a_("frame0", reserve_bytes_each), b_("frame1", reserve_bytes_each) {}
    void begin_frame() {
        flip_ ^= 1u;
        current().reset();
        ++frame_;
    }
    Arena& current() { return flip_ ? b_ : a_; }
    Arena& previous() { return flip_ ? a_ : b_; }
    std::uint64_t frame_index() const { return frame_; }
    template <class T>
    std::span<T> alloc(std::size_t n) { return current().alloc<T>(n); }

private:
    Arena a_, b_;
    std::uint32_t flip_ = 0;
    std::uint64_t frame_ = 0;
};

}  // namespace eod::core
