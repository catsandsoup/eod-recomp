#include "core/jobs.h"
#include "trace.h"

#include <cstdio>

#if defined(__x86_64__) || defined(_M_X64)
#include <immintrin.h>
#endif

namespace eod::core {

namespace {
thread_local int tl_worker = -1;
thread_local std::uint32_t tl_rng = 0x9E3779B9u;

inline void cpu_relax() {
#if defined(__x86_64__) || defined(_M_X64)
    _mm_pause();
#elif defined(__aarch64__)
    __asm__ __volatile__("yield");
#endif
}

inline std::uint32_t next_rand() {
    std::uint32_t x = tl_rng;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return tl_rng = x;
}

constexpr int kSpinRounds = 64;
}  // namespace

// ------------------------------------------------------------------ MpmcQueue
namespace detail {
MpmcQueue::MpmcQueue(std::uint32_t capacity_pow2) : cells_(new Cell[capacity_pow2]), mask_(capacity_pow2 - 1) {
    for (std::size_t i = 0; i < capacity_pow2; ++i) cells_[i].seq.store(i, std::memory_order_relaxed);
    enq_.value.store(0, std::memory_order_relaxed);
    deq_.value.store(0, std::memory_order_relaxed);
}

bool MpmcQueue::push(std::uint32_t v) {
    std::size_t pos = enq_.value.load(std::memory_order_relaxed);
    Cell* c;
    for (;;) {
        c = &cells_[pos & mask_];
        const std::size_t seq = c->seq.load(std::memory_order_acquire);
        const std::intptr_t diff = std::intptr_t(seq) - std::intptr_t(pos);
        if (diff == 0) {
            if (enq_.value.compare_exchange_weak(pos, pos + 1, std::memory_order_relaxed)) break;
        } else if (diff < 0) {
            return false;
        } else {
            pos = enq_.value.load(std::memory_order_relaxed);
        }
    }
    c->value = v;
    c->seq.store(pos + 1, std::memory_order_release);
    return true;
}

bool MpmcQueue::pop(std::uint32_t& v) {
    std::size_t pos = deq_.value.load(std::memory_order_relaxed);
    Cell* c;
    for (;;) {
        c = &cells_[pos & mask_];
        const std::size_t seq = c->seq.load(std::memory_order_acquire);
        const std::intptr_t diff = std::intptr_t(seq) - std::intptr_t(pos + 1);
        if (diff == 0) {
            if (deq_.value.compare_exchange_weak(pos, pos + 1, std::memory_order_relaxed)) break;
        } else if (diff < 0) {
            return false;
        } else {
            pos = deq_.value.load(std::memory_order_relaxed);
        }
    }
    v = c->value;
    c->seq.store(pos + mask_ + 1, std::memory_order_release);
    return true;
}

// ------------------------------------------------------------------ WsDeque
WsDeque::WsDeque(std::uint32_t capacity_pow2)
    : buf_(new std::atomic<std::uint32_t>[capacity_pow2]), mask_(std::int64_t(capacity_pow2) - 1) {
    top_.value.store(0, std::memory_order_relaxed);
    bottom_.value.store(0, std::memory_order_relaxed);
}

bool WsDeque::push(std::uint32_t v) {
    const std::int64_t b = bottom_.value.load(std::memory_order_relaxed);
    const std::int64_t t = top_.value.load(std::memory_order_acquire);
    if (b - t > mask_) return false;
    buf_[b & mask_].store(v, std::memory_order_relaxed);
    std::atomic_thread_fence(std::memory_order_release);
    bottom_.value.store(b + 1, std::memory_order_relaxed);
    return true;
}

std::uint32_t WsDeque::pop() {
    const std::int64_t b = bottom_.value.load(std::memory_order_relaxed) - 1;
    bottom_.value.store(b, std::memory_order_relaxed);
    std::atomic_thread_fence(std::memory_order_seq_cst);
    std::int64_t t = top_.value.load(std::memory_order_relaxed);
    if (t > b) {
        bottom_.value.store(b + 1, std::memory_order_relaxed);
        return kEmpty;
    }
    std::uint32_t v = buf_[b & mask_].load(std::memory_order_relaxed);
    if (t == b) {
        if (!top_.value.compare_exchange_strong(t, t + 1, std::memory_order_seq_cst, std::memory_order_relaxed))
            v = kEmpty;
        bottom_.value.store(b + 1, std::memory_order_relaxed);
    }
    return v;
}

std::uint32_t WsDeque::steal() {
    std::int64_t t = top_.value.load(std::memory_order_acquire);
    std::atomic_thread_fence(std::memory_order_seq_cst);
    const std::int64_t b = bottom_.value.load(std::memory_order_acquire);
    if (t >= b) return kEmpty;
    const std::uint32_t v = buf_[t & mask_].load(std::memory_order_relaxed);
    if (!top_.value.compare_exchange_strong(t, t + 1, std::memory_order_seq_cst, std::memory_order_relaxed))
        return kEmpty;
    return v;
}
}  // namespace detail

// ------------------------------------------------------------------ JobSystem
JobSystem::JobSystem(unsigned foreground_workers, unsigned background_workers)
    : fg_count_(foreground_workers), bg_count_(background_workers), jobs_(new Job[kJobCapacity]) {
    for (std::uint32_t i = 0; i < kJobCapacity; ++i) free_.push(i);
    workers_.reset(new Worker[fg_count_ ? fg_count_ : 1]);
    bg_threads_.reset(new std::thread[bg_count_ ? bg_count_ : 1]);
    for (unsigned i = 0; i < fg_count_; ++i) workers_[i].thread = std::thread([this, i] { foreground_main(i); });
    for (unsigned i = 0; i < bg_count_; ++i) bg_threads_[i] = std::thread([this, i] { background_main(i); });
}

JobSystem::~JobSystem() {
    stop_.store(true, std::memory_order_seq_cst);
    fg_epoch_.value.fetch_add(1, std::memory_order_seq_cst);
    fg_epoch_.value.notify_all();
    bg_epoch_.value.fetch_add(1, std::memory_order_seq_cst);
    bg_epoch_.value.notify_all();
    for (unsigned i = 0; i < fg_count_; ++i) workers_[i].thread.join();
    for (unsigned i = 0; i < bg_count_; ++i) bg_threads_[i].join();
    // Drain anything left so captured state is destroyed (jobs are not run after shutdown).
    std::uint32_t idx;
    auto drop = [&](std::uint32_t j) {
        jobs_[j].destroy(&jobs_[j]);
        if (jobs_[j].group) finish_group(jobs_[j].group);
    };
    while (inject_.pop(idx)) drop(idx);
    while (background_.pop(idx)) drop(idx);
    for (unsigned i = 0; i < fg_count_; ++i)
        while ((idx = workers_[i].deque.steal()) != detail::WsDeque::kEmpty) drop(idx);
}

int JobSystem::current_worker() { return tl_worker; }

bool JobSystem::enqueue(std::uint32_t idx, Priority prio) {
    if (prio == Priority::Background && bg_count_ != 0) return background_.push(idx);
    if (tl_worker >= 0 && unsigned(tl_worker) < fg_count_ && workers_[tl_worker].deque.push(idx)) return true;
    return inject_.push(idx);
}

void JobSystem::wake(Priority prio) {
    auto& epoch = (prio == Priority::Background && bg_count_ != 0) ? bg_epoch_.value : fg_epoch_.value;
    auto& sleepers = (prio == Priority::Background && bg_count_ != 0) ? bg_sleepers_.value : fg_sleepers_.value;
    epoch.fetch_add(1, std::memory_order_seq_cst);
    if (sleepers.load(std::memory_order_seq_cst) != 0) epoch.notify_all();
}

void JobSystem::finish_group(TaskGroup* g) {
    if (g->pending_.fetch_sub(1, std::memory_order_acq_rel) == 1) g->pending_.notify_all();
}

void JobSystem::run_job(std::uint32_t idx) {
    Job& j = jobs_[idx];
    j.invoke(&j);
    j.destroy(&j);
    TaskGroup* g = j.group;
    free_.push(idx);
    if (g) finish_group(g);
}

std::uint32_t JobSystem::find_foreground_work(int self) {
    std::uint32_t idx;
    if (self >= 0) {
        idx = workers_[self].deque.pop();
        if (idx != detail::WsDeque::kEmpty) return idx;
    }
    if (inject_.pop(idx)) return idx;
    if (fg_count_ == 0) return detail::WsDeque::kEmpty;
    const unsigned start = next_rand() % fg_count_;
    for (unsigned k = 0; k < fg_count_; ++k) {
        const unsigned v = (start + k) % fg_count_;
        if (int(v) == self) continue;
        idx = workers_[v].deque.steal();
        if (idx != detail::WsDeque::kEmpty) return idx;
    }
    return detail::WsDeque::kEmpty;
}

void JobSystem::wait(TaskGroup& group) {
    const int self = tl_worker;
    int idle = 0;
    for (;;) {
        const std::uint32_t pending = group.pending_.load(std::memory_order_acquire);
        if (pending == 0) return;
        const std::uint32_t idx = find_foreground_work(self);
        if (idx != detail::WsDeque::kEmpty) {
            run_job(idx);
            idle = 0;
            continue;
        }
        if (++idle < kSpinRounds) {
            cpu_relax();
            continue;
        }
        // Nothing stealable: the remaining jobs are running elsewhere. Block until the count moves.
        group.pending_.wait(pending, std::memory_order_acquire);
        idle = 0;
    }
}

void JobSystem::foreground_main(unsigned index) {
    tl_worker = int(index);
    tl_rng = 0x9E3779B9u * (index + 1);
    char name[16];
    std::snprintf(name, sizeof name, "eod-job-%u", index);
    platform::set_current_thread_name(name);
    EOD_THREAD_NAME(name);
    platform::set_current_thread_qos(Priority::Foreground);
    int idle = 0;
    while (!stop_.load(std::memory_order_acquire)) {
        std::uint32_t idx = find_foreground_work(int(index));
        if (idx != detail::WsDeque::kEmpty) {
            run_job(idx);
            idle = 0;
            continue;
        }
        if (++idle < kSpinRounds) {
            cpu_relax();
            continue;
        }
        const std::uint32_t e = fg_epoch_.value.load(std::memory_order_seq_cst);
        idx = find_foreground_work(int(index));
        if (idx != detail::WsDeque::kEmpty) {
            run_job(idx);
            idle = 0;
            continue;
        }
        fg_sleepers_.value.fetch_add(1, std::memory_order_seq_cst);
        if (!stop_.load(std::memory_order_seq_cst)) fg_epoch_.value.wait(e, std::memory_order_seq_cst);
        fg_sleepers_.value.fetch_sub(1, std::memory_order_seq_cst);
        idle = 0;
    }
}

void JobSystem::background_main(unsigned index) {
    char name[16];
    std::snprintf(name, sizeof name, "eod-bg-%u", index);
    platform::set_current_thread_name(name);
    EOD_THREAD_NAME(name);
    platform::set_current_thread_qos(Priority::Background);
    while (!stop_.load(std::memory_order_acquire)) {
        std::uint32_t idx;
        if (background_.pop(idx)) {
            run_job(idx);
            continue;
        }
        const std::uint32_t e = bg_epoch_.value.load(std::memory_order_seq_cst);
        if (background_.pop(idx)) {
            run_job(idx);
            continue;
        }
        bg_sleepers_.value.fetch_add(1, std::memory_order_seq_cst);
        if (!stop_.load(std::memory_order_seq_cst)) bg_epoch_.value.wait(e, std::memory_order_seq_cst);
        bg_sleepers_.value.fetch_sub(1, std::memory_order_seq_cst);
    }
}

}  // namespace eod::core
