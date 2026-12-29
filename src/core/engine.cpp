// Engine services (see engine.h for the contract).
#include "core/engine.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <memory>
#include <mutex>
#include <system_error>

#include "cooker/cooker.h"
#include "platform/file_io.h"
#include "trace.h"

namespace eod::engine {

namespace fs = std::filesystem;

namespace {

double ms_since(std::uint64_t t0) { return double(platform::monotonic_ns() - t0) / 1e6; }

// UTF-8 bytes of a path (path::string() is the ANSI code page on Windows).
std::string utf8(const fs::path& p) {
    const std::u8string s = p.u8string();
    return std::string(reinterpret_cast<const char*>(s.data()), s.size());
}

struct Engine {
    core::JobSystem jobs;
    core::PersistentArena persistent{std::size_t(256) << 20};
    core::FrameArena frame{std::size_t(64) << 20};
    core::TrackCache tracks;

    fs::path disc_root;
    fs::path cooked;

    core::TaskGroup group;          // every engine job; shutdown() waits on it
    std::atomic<bool> cancel{false};
    std::atomic<CookState> state{CookState::Idle};
    std::atomic<float> progress{0};

    std::mutex pending_mu;          // pending_path + the Ready transition
    fs::path pending_path;
    fs::path pending_source;        // added track: the archive pending_path is cooked from when missing
    std::string current_event;
    std::mutex track_mu;            // TrackCache is single-writer
    std::atomic<const core::TrackWorld*> active{nullptr};
    std::atomic<std::uint64_t> generation{0};
};

std::unique_ptr<Engine> g;  // created and destroyed on the boot thread only
const fs::path kEmptyPath;

// Takes the latest pending request (older ones are superseded) and makes it the active world.
void acquire_pending(Engine& e) {
    EOD_ZONE("eod::engine::acquire_track");
    fs::path path, source;
    {
        std::lock_guard lock(e.pending_mu);
        path.swap(e.pending_path);
        source.swap(e.pending_source);
    }
    if (path.empty() || e.cancel.load(std::memory_order_acquire)) return;
    std::lock_guard lock(e.track_mu);
    const std::uint64_t t0 = platform::monotonic_ns();
    std::string err;
    std::error_code ec;
    if (!source.empty() && !fs::is_regular_file(path, ec) && !cooker::cook_added_track(e.disc_root, source, path, err)) {
        core::log_error("[engine] added track cannot be prepared: %s (%s)", utf8(source).c_str(), err.c_str());
        e.active.store(nullptr, std::memory_order_release);
        e.generation.fetch_add(1, std::memory_order_acq_rel);
        return;
    }
    core::TrackWorld* w = e.tracks.acquire(utf8(path).c_str(), err);
    if (!w) {
        core::log_error("[engine] track load failed: %s (%s)", utf8(path).c_str(), err.c_str());
        return;
    }
    e.active.store(w, std::memory_order_release);
    const std::uint64_t gen = e.generation.fetch_add(1, std::memory_order_acq_rel) + 1;
    core::log_info("[engine] track '%.*s' active (%u objects, %zu collision tris) in %.2f ms, generation %llu",
                   int(w->name().size()), w->name().data(), w->object_count(), w->collision_tris.size(), ms_since(t0),
                   static_cast<unsigned long long>(gen));
}

void run_cook(Engine& e) {
    EOD_ZONE("eod::engine::run_cook");
    const std::uint64_t t0 = platform::monotonic_ns();
    e.state.store(CookState::Checking, std::memory_order_release);
    assets::Manifest man{};
    CookState result = CookState::Ready;
    if (cooker::manifest_is_current(e.cooked, &man)) {
        core::log_info("[engine] cooked assets current (schema %u, %u tracks, %u cars), checked in %.2f ms",
                       man.asset_schema_version, man.track_count, man.car_count, ms_since(t0));
    } else {
        core::log_info("[engine] cooking game files: %s -> %s (%u workers)", utf8(e.disc_root).c_str(),
                       utf8(e.cooked).c_str(), e.jobs.worker_count());
        e.progress.store(0, std::memory_order_relaxed);
        e.state.store(CookState::Cooking, std::memory_order_release);
        cooker::CookOptions opt;
        opt.disc_root = e.disc_root;
        opt.cooked_dir = e.cooked;
        opt.cancel = &e.cancel;
        opt.parallel_for = [&e](std::size_t count, const std::function<void(std::size_t)>& body) {
            e.jobs.parallel_for(count, 1, [&body](std::size_t b, std::size_t end) {
                for (std::size_t i = b; i < end; ++i) body(i);
            });
        };
        opt.progress = [&e](float f, std::string_view) { e.progress.store(f, std::memory_order_relaxed); };
        const cooker::CookReport rep = cooker::cook_disc(opt);
        if (rep.ok) {
            core::log_info("[engine] cooked %u tracks, %u cars, %u textures (%.1f MB) in %.0f ms", rep.tracks, rep.cars,
                           rep.textures, double(rep.bytes_written) / 1e6, ms_since(t0));
        } else if (e.cancel.load(std::memory_order_acquire)) {
            core::log_info("[engine] cook cancelled after %.0f ms (previous cooked files kept)", ms_since(t0));
            result = CookState::Cancelled;
        } else {
            core::log_error("[engine] cook failed after %.0f ms: %s", ms_since(t0), rep.error.c_str());
            result = CookState::Failed;
        }
    }
    {
        std::lock_guard lock(e.pending_mu);
        e.state.store(result, std::memory_order_release);
    }
    if (result == CookState::Ready) acquire_pending(e);
}

std::string lower(std::string_view s) {
    std::string out(s);
    for (char& c : out) c = char(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

fs::path expected_track_path(const Engine& e, std::string_view track) {
    std::string t = lower(track);
    while (!t.empty() && std::isspace(static_cast<unsigned char>(t.back()))) t.pop_back();
    t.erase(0, std::min(t.size(), t.find_first_not_of(" \t")));
    if (const auto slash = t.find_last_of("/\\"); slash != std::string::npos) t.erase(0, slash + 1);
    for (std::string_view ext : {".eodtrack", ".trk"})
        if (t.size() > ext.size() && t.compare(t.size() - ext.size(), ext.size(), ext) == 0) t.resize(t.size() - ext.size());
    // Player-facing names whose disc file stem differs (8.3 names on the retail disc, and the event lists' own names).
    static constexpr struct { std::string_view name, stem; } kAliases[] = {
        {"ashland", "spring_1"},  {"hampton", "bemidji"},      {"home", "homebase"},
        {"woodly", "afton"},      {"springfield", "spring_1"}, {"emptytrack", "emptyt_1"}, {"homeba_1", "homebase"},
        {"dennis_1", "dennison"}, {"hastin_1", "hastings"},    {"mankat_1", "mankato"},    {"bemidj_1", "bemidji"},
    };
    for (const auto& a : kAliases)
        if (t == a.name) t = a.stem;
    if (t.empty()) return {};
    for (char& c : t) c = char(std::toupper(static_cast<unsigned char>(c)));
    return e.cooked / "tracks" / (t + ".eodtrack");
}

}  // namespace

void boot(const BootOptions& opt) {
    if (g) return;
    if (opt.log) core::set_log_sink(opt.log);
    const std::uint64_t t0 = platform::monotonic_ns();
    g = std::make_unique<Engine>();
    g->disc_root = opt.disc_root;
    g->cooked = opt.app_data / "cooked";
    core::log_info("[engine] services up in %.2f ms: %u foreground + %u background workers, cooked dir %s", ms_since(t0),
                   g->jobs.worker_count(), g->jobs.background_count(), utf8(g->cooked).c_str());
    Engine* e = g.get();
    g->jobs.submit([e] { run_cook(*e); }, &g->group);
}

void shutdown() {
    if (!g) return;
    g->cancel.store(true, std::memory_order_release);
    g->jobs.wait(g->group);
    g->active.store(nullptr, std::memory_order_release);
    g.reset();
}

Status status() {
    if (!g) return {};
    return {g->state.load(std::memory_order_acquire), g->progress.load(std::memory_order_relaxed)};
}

std::string status_line() {
    const Status s = status();
    switch (s.state) {
        case CookState::Checking: return "Checking game files...";
        case CookState::Cooking: {
            const int pct = std::clamp(int(s.progress * 100.0f), 0, 99);
            return "Preparing game files... " + std::to_string(pct) + "%";
        }
        case CookState::Failed: return "Could not prepare game files (see log)";
        default: return {};
    }
}

bool retry_cook() {
    if (!g) return false;
    {
        std::lock_guard lock(g->pending_mu);
        const CookState st = g->state.load(std::memory_order_acquire);
        if (st != CookState::Failed && st != CookState::Cancelled) return false;
        g->cancel.store(false, std::memory_order_release);
        g->progress.store(0, std::memory_order_relaxed);
        g->state.store(CookState::Checking, std::memory_order_release);
    }
    core::log_info("[engine] retrying game file preparation");
    Engine* e = g.get();
    g->jobs.submit([e] { run_cook(*e); }, &g->group);
    return true;
}

fs::path cooked_track_path(std::string_view track) {
    if (!g) return {};
    fs::path p = expected_track_path(*g, track);
    if (p.empty()) return {};
    std::error_code ec;
    return fs::is_regular_file(p, ec) ? p : fs::path{};
}

namespace {
void queue_track(std::string_view name, fs::path path, fs::path source) {
    CookState st;
    {
        std::lock_guard lock(g->pending_mu);
        st = g->state.load(std::memory_order_acquire);
        if (st == CookState::Ready && source.empty()) {
            std::error_code ec;
            if (!fs::is_regular_file(path, ec)) {
                // Never leave the previous track's world up under a different track.
                core::log_error("[engine] no cooked track for '%.*s'", int(name.size()), name.data());
                g->active.store(nullptr, std::memory_order_release);
                g->generation.fetch_add(1, std::memory_order_acq_rel);
                return;
            }
        }
        g->pending_path = std::move(path);
        g->pending_source = std::move(source);
    }
    if (st == CookState::Ready) {
        core::log_info("[engine] track '%.*s' requested", int(name.size()), name.data());
        Engine* e = g.get();
        g->jobs.submit([e] { acquire_pending(*e); }, &g->group);
    } else if (st == CookState::Failed || st == CookState::Cancelled) {
        core::log_error("[engine] cooked assets unavailable; '%.*s' queued for retry", int(name.size()), name.data());
    } else {
        core::log_info("[engine] track '%.*s' requested (waiting for the cook)", int(name.size()), name.data());
    }
}
}  // namespace

void request_track(std::string_view track) {
    if (!g || track.empty()) return;
    fs::path path = expected_track_path(*g, track);
    if (!path.empty()) queue_track(track, std::move(path), {});
}

void request_world_track(std::string_view stem) {
    if (!g || stem.empty()) return;
    const std::string file = std::string(stem) + "-world-" + std::to_string(assets::kAssetSchemaVersion) + ".eodtrack";
    queue_track(stem, g->cooked.parent_path() / "cooked_mods" / file, {});
}

void request_track_path(std::string_view label, const fs::path& eodtrack_path) {
    if (!g || eodtrack_path.empty()) return;
    const std::string name = label.empty() ? eodtrack_path.stem().string() : std::string(label);
    queue_track(name, eodtrack_path, {});
}

void request_added_track(std::string_view stem, const fs::path& trk, std::string_view key) {
    if (!g || stem.empty() || trk.empty()) return;
    const std::string file = std::string(stem) + "-" + std::string(key.substr(0, 16)) + "-" +
                             std::to_string(assets::kAssetSchemaVersion) + ".eodtrack";
    queue_track(stem, g->cooked.parent_path() / "cooked_mods" / file, trk);
}

void set_active_event(std::string_view event_name) {
    if (!g) return;
    std::lock_guard lock(g->pending_mu);
    g->current_event.assign(event_name);
}

std::string active_event() {
    if (!g) return {};
    std::lock_guard lock(g->pending_mu);
    return g->current_event;
}

const core::TrackWorld* active_track() { return g ? g->active.load(std::memory_order_acquire) : nullptr; }
std::uint64_t active_generation() { return g ? g->generation.load(std::memory_order_acquire) : 0; }
const fs::path& cooked_dir() { return g ? g->cooked : kEmptyPath; }
core::JobSystem* jobs() { return g ? &g->jobs : nullptr; }
core::PersistentArena* persistent_arena() { return g ? &g->persistent : nullptr; }
core::FrameArena* frame_arena() { return g ? &g->frame : nullptr; }

}  // namespace eod::engine
