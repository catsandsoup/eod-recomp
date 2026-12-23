// mod_worker.h - Background mod jobs (install a package file, uninstall, clean up old versions).
// One thread, started on the first job, sleeping on a condition variable; never polls. Jobs are keyed
// ("install:<path>", "uninstall:<id>", "gc"); enqueueing a key that is queued/running/retrying is a no-op.
// Transient failures (busy/locked files, I/O errors) retry up to kMaxAttempts with backoff 1,2,4,8,16 s + 0-25%
// jitter; bad packages and full disks fail at once. Unfinished jobs persist in <root>/queue.json (atomic write
// on every change) and are re-queued when a Worker for the same library is constructed.
#pragma once

#include "mod_library.h"
#include "mod_package.h"

#include <chrono>
#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <vector>

namespace eod::mods {

struct JobStatus {
    enum State { Queued, Running, Retrying, Done, Failed, Cancelled };
    std::string key, title;
    State state = Queued;
    int attempt = 0;        // attempts started so far
    float progress = 0.f;   // 0..1
    std::string error;
    int retry_in_ms = 0;    // Retrying: time until the next attempt (filled by snapshot())
};

class Worker {
  public:
    using Clock = std::chrono::steady_clock;
    static constexpr int kMaxAttempts = 5;

    struct Hooks {
        std::function<Clock::time_point()> now;                 // default: steady_clock::now
        std::function<void(std::chrono::milliseconds)> sleep;   // default: interruptible condvar wait
        // Runs before the real operation; returning Transient/Permanent/NoSpace fails the attempt with err.
        std::function<Failure(const JobStatus &, std::string &err)> before_op;
    };

    explicit Worker(Library &lib, Hooks hooks = {});
    ~Worker();
    Worker(const Worker &) = delete;
    Worker &operator=(const Worker &) = delete;

    bool install_file(const fs::path &pkg);   // false = duplicate of an unfinished job (no-op)
    // Queues every .eodmod lying in <root>/ or <root>/import/ (at most one look every 2 s; a file that failed is tried
    // again once it changes). An installed file moves to <root>/import/imported/.
    void install_dropped();
    bool uninstall(const std::string &id);
    bool gc();

    std::vector<JobStatus> snapshot() const;
    void cancel(const std::string &key);
    void cancel_all();
    bool retry(const std::string &key);       // Failed/Cancelled -> Queued with a fresh attempt count
    bool idle() const;                        // nothing queued, running or waiting to retry
    void shutdown();                          // stops the thread; unfinished jobs stay in queue.json

  private:
    enum class Type { InstallFile, Uninstall, Gc };
    struct Job {
        Type type;
        std::string arg;  // package path (UTF-8) or mod id
        JobStatus st;
        Clock::time_point ready{};
        bool cancel_requested = false;
    };

    bool enqueue_locked(Type t, std::string arg, std::string key, std::string title);
    void start_locked();
    void run();
    Failure execute(const Job &job, std::string &err);
    void persist_locked();
    void load_queue();
    Clock::time_point now() const;
    void wait_locked(std::unique_lock<std::mutex> &lk, Clock::duration d);

    Library &lib_;
    Hooks hooks_;
    fs::path queue_file_;
    mutable std::mutex mu_;
    std::condition_variable cv_;
    std::deque<Job> jobs_;
    std::thread thread_;
    bool stop_ = false;
    bool wake_ = false;
    Clock::time_point next_look_{};
    std::set<std::string> seen_;   // path|size|time of files already queued
    std::minstd_rand rng_{std::random_device{}()};
};

Worker &global_worker();  // bound to global_library(); the thread starts on the first job

}  // namespace eod::mods
