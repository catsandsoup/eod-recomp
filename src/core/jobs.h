// eod_core work-stealing job system. Spec: docs/CPP20_ARCHITECTURE_SPEC.md "eod_core memory/CPU".
//
// Layout: N = max(2, hardware_concurrency-1) Foreground workers (QoS user-initiated -> P-cores),
// each owning a Chase-Lev deque inside CachePadded; plus a separate Background lane of 2 threads
// (QoS background -> E-cores) fed by one bounded MPMC queue. The two sets never steal from each
// other: QoS is a per-thread property, and flipping it per job would be a syscall per job plus a
// priority-inversion risk (frame work stuck on an E-core behind an autosave).
//
// Zero heap on the hot path: jobs live in a fixed slab (kJobCapacity) handed out by a lock-free
// free list; callables are stored inline (<= kInlineBytes). When the slab or a deque is full, the
// job runs inline on the submitting thread (counted in inline_fallbacks()).
#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <thread>
#include <type_traits>
#include <utility>

#include "core/hot_path.h"
#include "platform/file_io.h"

namespace eod::core {

using platform::Priority;

// Cooperative cancellation flag shared between a requester and long-running jobs.
class CancelToken {
public:
    void cancel() { flag_.store(true, std::memory_order_release); }
    void reset() { flag_.store(false, std::memory_order_release); }
    bool cancelled() const { return flag_.load(std::memory_order_acquire); }

private:
    std::atomic<bool> flag_{false};
};

// Monotonic generation IDs: tag async results with next(); drop results whose tag !is_current().
class Generation {
public:
    std::uint64_t next() { return value_.fetch_add(1, std::memory_order_acq_rel) + 1; }
    std::uint64_t current() const { return value_.load(std::memory_order_acquire); }
    bool is_current(std::uint64_t g) const { return g == current(); }

private:
    std::atomic<std::uint64_t> value_{0};
};

// Counts outstanding jobs; JobSystem::wait() helps run work until it reaches zero.
class TaskGroup {
public:
    TaskGroup() = default;
    TaskGroup(const TaskGroup&) = delete;
    TaskGroup& operator=(const TaskGroup&) = delete;
    bool done() const { return pending_.load(std::memory_order_acquire) == 0; }

private:
    friend class JobSystem;
    std::atomic<std::uint32_t> pending_{0};
};

namespace detail {
// Bounded MPMC queue of uint32 (Vyukov). Capacity fixed at construction.
class MpmcQueue {
public:
    explicit MpmcQueue(std::uint32_t capacity_pow2);
    bool push(std::uint32_t v);
    bool pop(std::uint32_t& v);

private:
    struct Cell {
        std::atomic<std::size_t> seq;
        std::uint32_t value;
    };
    std::unique_ptr<Cell[]> cells_;
    std::size_t mask_;
    CachePadded<std::atomic<std::size_t>> enq_;
    CachePadded<std::atomic<std::size_t>> deq_;
};

// Chase-Lev work-stealing deque of uint32 (Le, Pop, Cohen, Zappa Nardelli 2013), fixed capacity.
class WsDeque {
public:
    static constexpr std::uint32_t kEmpty = 0xFFFFFFFFu;
    explicit WsDeque(std::uint32_t capacity_pow2);
    bool push(std::uint32_t v);  // owner only
    std::uint32_t pop();         // owner only
    std::uint32_t steal();       // any thread; kEmpty on empty or lost race

private:
    CachePadded<std::atomic<std::int64_t>> top_;
    CachePadded<std::atomic<std::int64_t>> bottom_;
    std::unique_ptr<std::atomic<std::uint32_t>[]> buf_;
    std::int64_t mask_;
};
}  // namespace detail

class JobSystem {
public:
    static constexpr std::size_t kInlineBytes = 96;
    static constexpr std::uint32_t kJobCapacity = 1u << 13;
    static constexpr std::uint32_t kDequeCapacity = 1u << 12;

    static unsigned default_worker_count() {
        const unsigned hc = std::thread::hardware_concurrency();
        return hc > 3 ? hc - 1 : 2;  // std::max(2u, hc - 1) without unsigned wrap at hc == 0
    }

    explicit JobSystem(unsigned foreground_workers = default_worker_count(), unsigned background_workers = 2);
    ~JobSystem();
    JobSystem(const JobSystem&) = delete;
    JobSystem& operator=(const JobSystem&) = delete;

    unsigned worker_count() const { return fg_count_; }
    unsigned background_count() const { return bg_count_; }
    static int current_worker();  // foreground worker index on this thread, else -1
    std::uint64_t inline_fallbacks() const { return inline_fallbacks_.load(std::memory_order_relaxed); }

    // Queue `f()` (signature void()). `group` (optional) must outlive the job.
    template <class F>
    void submit(F&& f, TaskGroup* group = nullptr, Priority prio = Priority::Foreground) {
        submit_no_wake(std::forward<F>(f), group, prio);
        wake(prio);
    }

    // Run until `group` is done; the caller executes queued foreground jobs meanwhile.
    void wait(TaskGroup& group);

    // fn(begin, end) over [0, count) in chunks of `grain`, dynamically balanced; the caller helps.
    template <class F>
    void parallel_for(std::size_t count, std::size_t grain, F&& fn) {
        if (count == 0) return;
        if (grain == 0) grain = 1;
        const std::size_t chunks = (count + grain - 1) / grain;
        if (chunks == 1 || fg_count_ == 0) {
            fn(std::size_t(0), count);
            return;
        }
        struct alignas(kCacheLine) Cursor {
            std::atomic<std::size_t> next{0};
        } cursor;
        auto body = [&cursor, &fn, count, grain] {
            for (;;) {
                const std::size_t b = cursor.next.fetch_add(grain, std::memory_order_relaxed);
                if (b >= count) return;
                fn(b, b + grain < count ? b + grain : count);
            }
        };
        TaskGroup group;
        const std::size_t helpers = chunks - 1 < fg_count_ ? chunks - 1 : fg_count_;
        for (std::size_t i = 0; i < helpers; ++i) submit_no_wake(body, &group, Priority::Foreground);
        wake(Priority::Foreground);
        body();
        wait(group);
    }

private:
    struct alignas(kCacheLine) Job {
        void (*invoke)(Job*);
        void (*destroy)(Job*);
        TaskGroup* group;
        alignas(std::max_align_t) unsigned char storage[kInlineBytes];
    };

    template <class F>
    void submit_no_wake(F&& f, TaskGroup* group, Priority prio) {
        using Fn = std::decay_t<F>;
        static_assert(sizeof(Fn) <= kInlineBytes, "job callable too large for inline storage; capture by pointer");
        static_assert(alignof(Fn) <= alignof(std::max_align_t));
        if (group) group->pending_.fetch_add(1, std::memory_order_relaxed);
        std::uint32_t idx;
        if (!free_.pop(idx)) {
            run_inline_fallback(std::forward<F>(f), group);
            return;
        }
        Job& j = jobs_[idx];
        ::new (static_cast<void*>(j.storage)) Fn(std::forward<F>(f));
        j.invoke = [](Job* jb) { (*std::launder(reinterpret_cast<Fn*>(jb->storage)))(); };
        j.destroy = [](Job* jb) { std::launder(reinterpret_cast<Fn*>(jb->storage))->~Fn(); };
        j.group = group;
        if (!enqueue(idx, prio)) {
            // Queue full: execute here (same observable semantics, no allocation).
            run_job(idx);
            inline_fallbacks_.fetch_add(1, std::memory_order_relaxed);
        }
    }

    template <class F>
    void run_inline_fallback(F&& f, TaskGroup* group) {
        inline_fallbacks_.fetch_add(1, std::memory_order_relaxed);
        f();
        if (group) finish_group(group);
    }

    bool enqueue(std::uint32_t idx, Priority prio);
    void wake(Priority prio);
    void run_job(std::uint32_t idx);
    static void finish_group(TaskGroup* g);
    std::uint32_t find_foreground_work(int self);
    void foreground_main(unsigned index);
    void background_main(unsigned index);

    struct alignas(kCacheLine) Worker {
        detail::WsDeque deque{kDequeCapacity};
        std::thread thread;
    };

    unsigned fg_count_ = 0, bg_count_ = 0;
    std::unique_ptr<Job[]> jobs_;
    detail::MpmcQueue free_{kJobCapacity};
    detail::MpmcQueue inject_{kJobCapacity};
    detail::MpmcQueue background_{kJobCapacity};
    std::unique_ptr<Worker[]> workers_;
    std::unique_ptr<std::thread[]> bg_threads_;
    CachePadded<std::atomic<std::uint32_t>> fg_epoch_, bg_epoch_;
    CachePadded<std::atomic<std::uint32_t>> fg_sleepers_, bg_sleepers_;
    std::atomic<bool> stop_{false};
    std::atomic<std::uint64_t> inline_fallbacks_{0};
};

}  // namespace eod::core
