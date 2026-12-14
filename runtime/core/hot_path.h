// Hot-path discipline shared by game, cooker and editor (docs/CPP20_ARCHITECTURE_SPEC.md "eod_core memory/CPU").
#pragma once
#include <cstddef>
#include <cstdint>

namespace eod::core {

// False-sharing unit: Apple Silicon / arm64 pairs 128-byte lines; x86_64 uses 64.
#if defined(__aarch64__) || defined(_M_ARM64)
inline constexpr std::size_t kCacheLine = 128;
#else
inline constexpr std::size_t kCacheLine = 64;
#endif

// Wrap every per-thread queue, counter and job-local accumulator in this.
template <class T>
struct alignas(kCacheLine) CachePadded {
    T value{};
};
static_assert(alignof(CachePadded<std::uint32_t>) == kCacheLine);
static_assert(sizeof(CachePadded<std::uint32_t>) % kCacheLine == 0);

}  // namespace eod::core
