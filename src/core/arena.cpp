#include "core/arena.h"

#include <cstdarg>
#include <cstdio>

#include "platform/file_io.h"

namespace eod::core {

namespace {
std::atomic<LogFn> g_log{nullptr};
constexpr std::size_t kCommitChunk = std::size_t(2) << 20;  // commit granularity (2 MiB)

std::size_t round_up(std::size_t v, std::size_t a) { return (v + a - 1) / a * a; }

// FNV-1a 64.
std::uint64_t hash_str(std::string_view s) {
    std::uint64_t h = 0xcbf29ce484222325ull;
    for (unsigned char c : s) h = (h ^ c) * 0x100000001b3ull;
    return h | 1;  // 0 marks an empty slot
}
}  // namespace

void set_log_sink(LogFn fn) { g_log.store(fn, std::memory_order_release); }

namespace {
void vlog(const char* fmt, va_list ap) {
    char buf[512];
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    if (LogFn fn = g_log.load(std::memory_order_acquire)) fn(buf);
    else std::fprintf(stderr, "[eod_core] %s\n", buf);
}
}  // namespace

void log_error(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vlog(fmt, ap);
    va_end(ap);
}

void log_info(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vlog(fmt, ap);
    va_end(ap);
}

// ------------------------------------------------------------------ Arena
Arena::Arena(const char* name, std::size_t reserve_bytes) : name_(name) {
    reserved_ = round_up(reserve_bytes, kCommitChunk);
    base_ = static_cast<std::byte*>(platform::vm_reserve(reserved_));
    if (!base_) {
        log_error("arena '%s': failed to reserve %zu bytes", name_, reserved_);
        reserved_ = 0;
    }
}

Arena::~Arena() {
    if (base_) platform::vm_release(base_, reserved_);
}

bool Arena::ensure_committed(std::size_t end) {
    if (end <= committed_.load(std::memory_order_acquire)) return true;
    std::lock_guard lk(commit_mu_);
    const std::size_t have = committed_.load(std::memory_order_relaxed);
    if (end <= have) return true;
    std::size_t want = round_up(end, kCommitChunk);
    if (want > reserved_) want = reserved_;
    if (!platform::vm_commit(base_ + have, want - have)) return false;
    committed_.store(want, std::memory_order_release);
    return true;
}

void* Arena::alloc_bytes(std::size_t bytes, std::size_t align) {
    auto& off = offset_.value;
    std::size_t cur = off.load(std::memory_order_relaxed);
    std::size_t start, end;
    do {
        start = round_up(reinterpret_cast<std::uintptr_t>(base_) + cur, align) - reinterpret_cast<std::uintptr_t>(base_);
        end = start + bytes;
        if (end > reserved_ || end < start) {
            const std::uint64_t n = overflows_.fetch_add(1, std::memory_order_relaxed) + 1;
            if ((n & (n - 1)) == 0)  // log 1st, 2nd, 4th, 8th ... to keep the hot path quiet
                log_error("arena '%s' overflow #%llu: request %zu B, used %zu of %zu B", name_,
                          static_cast<unsigned long long>(n), bytes, cur, reserved_);
            return nullptr;
        }
    } while (!off.compare_exchange_weak(cur, end, std::memory_order_acq_rel, std::memory_order_relaxed));
    if (!ensure_committed(end)) {
        overflows_.fetch_add(1, std::memory_order_relaxed);
        log_error("arena '%s': commit of %zu B failed", name_, end);
        return nullptr;
    }
    std::size_t hw = high_water_.load(std::memory_order_relaxed);
    while (end > hw && !high_water_.compare_exchange_weak(hw, end, std::memory_order_relaxed)) {}
    return base_ + start;
}

void Arena::shrink_bytes(std::byte* p, std::size_t old_bytes, std::size_t new_bytes) {
    if (new_bytes >= old_bytes || !p) return;
    std::size_t expected = std::size_t(p - base_) + old_bytes;
    offset_.value.compare_exchange_strong(expected, std::size_t(p - base_) + new_bytes, std::memory_order_acq_rel);
}

void Arena::rewind(Marker m) {
    offset_.value.store(m, std::memory_order_release);
}

void Arena::trim(std::size_t keep_bytes) {
    std::lock_guard lk(commit_mu_);
    const std::size_t keep = round_up(keep_bytes > used() ? keep_bytes : used(), kCommitChunk);
    const std::size_t have = committed_.load(std::memory_order_relaxed);
    if (keep >= have) return;
    platform::vm_decommit(base_ + keep, have - keep);
    committed_.store(keep, std::memory_order_release);
}

// ------------------------------------------------------------------ StringInterner
StringInterner::StringInterner(Arena& arena, std::uint32_t capacity_pow2) : arena_(arena) {
    table_ = arena_.alloc_zeroed<Entry>(capacity_pow2);
}

std::string_view StringInterner::intern(std::string_view s) {
    if (table_.empty()) return {};
    const std::uint64_t h = hash_str(s);
    const std::size_t mask = table_.size() - 1;
    std::lock_guard lk(mu_);
    for (std::size_t i = h & mask, probes = 0; probes < table_.size(); i = (i + 1) & mask, ++probes) {
        Entry& e = table_[i];
        if (e.hash == 0) {
            if ((count_ + 1) * 4 > table_.size() * 3) {
                log_error("string interner full (%u entries)", count_);
                return {};
            }
            auto mem = arena_.alloc<char>(s.size() + 1);
            if (mem.empty()) return {};
            std::memcpy(mem.data(), s.data(), s.size());
            mem[s.size()] = 0;
            e = {h, mem.data(), std::uint32_t(s.size())};
            ++count_;
            return {e.str, e.len};
        }
        if (e.hash == h && e.len == s.size() && std::memcmp(e.str, s.data(), s.size()) == 0) return {e.str, e.len};
    }
    return {};
}

}  // namespace eod::core
