// mod_worker.cpp - Background mod job queue (see mod_worker.h).
#include "mod_worker.h"

#include "../../tools/editor/third_party/nlohmann/json.hpp"

#include <algorithm>

namespace eod::mods {
namespace {

using Json = nlohmann::json;

std::string u8(const fs::path &p) {
    const auto s = p.u8string();
    return std::string(s.begin(), s.end());
}
fs::path from_u8(const std::string &s) { return fs::path(std::u8string(s.begin(), s.end())); }

bool unfinished(JobStatus::State s) {
    return s == JobStatus::Queued || s == JobStatus::Running || s == JobStatus::Retrying;
}

const char *type_name(int t) {
    static const char *names[] = {"install_file", "uninstall", "gc"};
    return names[t];
}

}  // namespace

Worker::Worker(Library &lib, Hooks hooks) : lib_(lib), hooks_(std::move(hooks)) {
    const fs::path root = lib_.root();
    if (!root.empty()) queue_file_ = root / "queue.json";
    load_queue();
}

Worker::~Worker() { shutdown(); }

Worker::Clock::time_point Worker::now() const { return hooks_.now ? hooks_.now() : Clock::now(); }

void Worker::load_queue() {
    std::string text, err;
    if (queue_file_.empty() || !read_small_file(queue_file_, text, 16u << 20, err)) return;
    const Json j = Json::parse(text, nullptr, false);
    if (!j.is_array()) return;
    std::lock_guard lk(mu_);
    for (const auto &e : j) {
        if (!e.is_object() || !e.contains("type") || !e["type"].is_string() || !e.contains("key") ||
            !e["key"].is_string() || !e.contains("arg") || !e["arg"].is_string())
            continue;
        const std::string type = e["type"].get<std::string>();
        Job job{};
        if (type == "install_file") job.type = Type::InstallFile;
        else if (type == "uninstall") job.type = Type::Uninstall;
        else if (type == "gc") job.type = Type::Gc;
        else continue;
        job.arg = e["arg"].get<std::string>();
        job.st.key = e["key"].get<std::string>();
        job.st.title = e.value("title", std::string{});
        job.st.attempt = std::clamp(e.value("attempt", 0), 0, kMaxAttempts - 1);
        if (std::any_of(jobs_.begin(), jobs_.end(), [&](const Job &o) { return o.st.key == job.st.key; })) continue;
        jobs_.push_back(std::move(job));
    }
    if (!jobs_.empty()) start_locked();
}

void Worker::persist_locked() {
    if (queue_file_.empty()) return;
    Json j = Json::array();
    for (const Job &job : jobs_)
        if (unfinished(job.st.state))
            j.push_back({{"type", type_name(static_cast<int>(job.type))},
                         {"arg", job.arg},
                         {"key", job.st.key},
                         {"title", job.st.title},
                         {"attempt", job.st.attempt}});
    std::string err;
    write_file_atomic(queue_file_, j.dump(1) + "\n", err);
}

void Worker::start_locked() {
    if (!stop_ && !thread_.joinable()) thread_ = std::thread([this] { run(); });
}

bool Worker::enqueue_locked(Type t, std::string arg, std::string key, std::string title) {
    for (auto it = jobs_.begin(); it != jobs_.end(); ++it) {
        if (it->st.key != key) continue;
        if (unfinished(it->st.state)) return false;
        jobs_.erase(it);
        break;
    }
    Job job{};
    job.type = t;
    job.arg = std::move(arg);
    job.st.key = std::move(key);
    job.st.title = std::move(title);
    jobs_.push_back(std::move(job));
    persist_locked();
    start_locked();
    wake_ = true;
    cv_.notify_all();
    return true;
}

bool Worker::install_file(const fs::path &pkg) {
    const std::string path = u8(pkg);
    std::lock_guard lk(mu_);
    return enqueue_locked(Type::InstallFile, path, "install:" + path, u8(pkg.filename()));
}

void Worker::install_dropped() {
    const fs::path root = lib_.root();
    std::vector<fs::path> found;
    {
        std::lock_guard lk(mu_);
        if (root.empty() || now() < next_look_) return;
        next_look_ = now() + std::chrono::seconds(2);
        for (const fs::path &dir : {root, root / "import"}) {
            std::error_code ec;
            for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
                std::error_code e2;
                if (it->path().extension() != ".eodmod" || !it->is_regular_file(e2)) continue;
                const auto size = it->file_size(e2);
                const auto time = it->last_write_time(e2).time_since_epoch().count();
                if (seen_.insert(u8(it->path()) + "|" + std::to_string(size) + "|" + std::to_string(static_cast<long long>(time))).second)
                    found.push_back(it->path());
            }
        }
    }
    for (const auto &p : found) install_file(p);
}

bool Worker::uninstall(const std::string &id) {
    std::string title = id;
    for (const auto &m : lib_.list())
        if (m.m.id == id) title = m.m.title;
    std::lock_guard lk(mu_);
    return enqueue_locked(Type::Uninstall, id, "uninstall:" + id, title);
}

bool Worker::gc() {
    std::lock_guard lk(mu_);
    return enqueue_locked(Type::Gc, {}, "gc", "Clean up old mod versions");
}

std::vector<JobStatus> Worker::snapshot() const {
    std::lock_guard lk(mu_);
    std::vector<JobStatus> out;
    out.reserve(jobs_.size());
    const Clock::time_point t = now();
    for (const Job &j : jobs_) {
        out.push_back(j.st);
        if (j.st.state == JobStatus::Retrying && j.ready > t)
            out.back().retry_in_ms = (int)std::chrono::duration_cast<std::chrono::milliseconds>(j.ready - t).count();
    }
    return out;
}

void Worker::cancel(const std::string &key) {
    std::lock_guard lk(mu_);
    for (Job &j : jobs_) {
        if (j.st.key != key) continue;
        if (j.st.state == JobStatus::Running) j.cancel_requested = true;
        else if (unfinished(j.st.state)) j.st.state = JobStatus::Cancelled;
    }
    persist_locked();
    wake_ = true;
    cv_.notify_all();
}

void Worker::cancel_all() {
    std::lock_guard lk(mu_);
    for (Job &j : jobs_) {
        if (j.st.state == JobStatus::Running) j.cancel_requested = true;
        else if (unfinished(j.st.state)) j.st.state = JobStatus::Cancelled;
    }
    persist_locked();
    wake_ = true;
    cv_.notify_all();
}

bool Worker::retry(const std::string &key) {
    std::lock_guard lk(mu_);
    for (Job &j : jobs_) {
        if (j.st.key != key || (j.st.state != JobStatus::Failed && j.st.state != JobStatus::Cancelled)) continue;
        j.st = JobStatus{j.st.key, j.st.title};
        j.ready = {};
        j.cancel_requested = false;
        persist_locked();
        start_locked();
        wake_ = true;
        cv_.notify_all();
        return true;
    }
    return false;
}

bool Worker::idle() const {
    std::lock_guard lk(mu_);
    return std::none_of(jobs_.begin(), jobs_.end(), [](const Job &j) { return unfinished(j.st.state); });
}

void Worker::shutdown() {
    {
        std::lock_guard lk(mu_);
        stop_ = true;
        cv_.notify_all();
    }
    if (thread_.joinable()) thread_.join();
}

void Worker::wait_locked(std::unique_lock<std::mutex> &lk, Clock::duration d) {
    if (hooks_.sleep) {
        lk.unlock();
        hooks_.sleep(std::chrono::ceil<std::chrono::milliseconds>(d));
        lk.lock();
        return;
    }
    cv_.wait_for(lk, d, [&] { return stop_ || wake_; });
    wake_ = false;
}

Failure Worker::execute(const Job &job, std::string &err) {
    note_failure(Failure::None);
    if (hooks_.before_op) {
        const Failure f = hooks_.before_op(job.st, err);
        if (f != Failure::None) return f;
    }
    bool ok = true;
    switch (job.type) {
    case Type::InstallFile: ok = lib_.install(from_u8(job.arg), err); break;
    case Type::Uninstall: ok = lib_.uninstall(job.arg, err); break;
    case Type::Gc: lib_.gc(); break;
    }
    if (ok && job.type == Type::InstallFile) {
        const fs::path pkg = from_u8(job.arg), root = lib_.root();
        if (pkg.parent_path() == root || pkg.parent_path() == root / "import") {
            std::error_code ec;
            fs::create_directories(root / "import" / "imported", ec);
            fs::rename(pkg, root / "import" / "imported" / pkg.filename(), ec);
        }
    }
    if (ok) return Failure::None;
    const Failure f = last_failure();
    return f == Failure::None ? Failure::Permanent : f;
}

void Worker::run() {
    std::unique_lock lk(mu_);
    while (!stop_) {
        const auto t = now();
        auto earliest = Clock::time_point::max();
        std::string key;
        for (const Job &j : jobs_) {
            if (j.st.state != JobStatus::Queued && j.st.state != JobStatus::Retrying) continue;
            if (j.ready <= t) { key = j.st.key; break; }
            earliest = std::min(earliest, j.ready);
        }
        if (key.empty()) {
            if (earliest == Clock::time_point::max()) {
                cv_.wait(lk, [&] { return stop_ || wake_; });
                wake_ = false;
            } else {
                wait_locked(lk, earliest - t);
            }
            continue;
        }
        auto find = [&]() -> Job * {
            for (Job &j : jobs_) if (j.st.key == key) return &j;
            return nullptr;
        };
        Job *job = find();
        job->st.state = JobStatus::Running;
        job->st.attempt++;
        job->st.progress = 0.f;
        persist_locked();
        const Job copy = *job;
        lk.unlock();
        std::string err;
        const Failure f = execute(copy, err);
        lk.lock();
        job = find();
        if (!job) continue;
        job->st.error = err;
        if (f == Failure::None) {
            job->st.state = JobStatus::Done;
            job->st.progress = 1.f;
            job->st.error.clear();
        } else if (job->cancel_requested) {
            job->st.state = JobStatus::Cancelled;
        } else if (f == Failure::Transient && job->st.attempt < kMaxAttempts) {
            const auto base = std::chrono::milliseconds(1000ll << (job->st.attempt - 1));
            std::uniform_int_distribution<long long> jitter(0, base.count() / 4);
            job->st.state = JobStatus::Retrying;
            job->ready = now() + base + std::chrono::milliseconds(jitter(rng_));
        } else {
            job->st.state = JobStatus::Failed;
        }
        persist_locked();
    }
}

Worker &global_worker() {
    static Worker worker(global_library());
    return worker;
}

}  // namespace eod::mods
