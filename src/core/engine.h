// Engine services: the process-wide job system, arenas, cooked-track cache and cooked dir.
// Spec: docs/CPP20_ARCHITECTURE_SPEC.md "Paradigm", "eod_core memory/CPU", "Platform" (frame-1-first boot).
// Invariants:
//  - One Engine per process, created by engine::boot() after the window is up and destroyed by
//    engine::shutdown(); every other call is a no-op (or null) outside that window.
//  - The cook (cooked/ missing or schema changed) and every track acquire run as Foreground jobs,
//    never on the caller (UI/game) thread. Acquires are serialized behind one mutex (TrackCache is
//    single-writer) and wait for the cook; a request arriving mid-cook is acquired when it ends.
//  - active_track() is published with release ordering after the load finished; consumers compare
//    active_generation() to notice a switch. The pointer stays valid until the next acquire that
//    evicts its slot (TrackCache::kSlots LRU), i.e. at least until the next track request.
//  - shutdown() cancels a running cook (staging dir discarded, cooked/ untouched) and joins all jobs.
#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>

#include "core/arena.h"
#include "core/jobs.h"
#include "core/track_world.h"

namespace eod::engine {

struct BootOptions {
    std::filesystem::path disc_root;   // retail disc folder (contains DATA/), read by the cooker only
    std::filesystem::path app_data;    // per-user app data dir; cooked assets go to <app_data>/cooked
    core::LogFn log = nullptr;         // structured log sink (also installed as eod_core's sink)
};

enum class CookState : std::uint8_t { Idle, Checking, Cooking, Ready, Failed, Cancelled };

struct Status {
    CookState state = CookState::Idle;
    float progress = 0;  // 0..1 while Cooking
};

// Starts the services and queues the cooked-asset check (and cook if needed). Call once.
void boot(const BootOptions&);
// Cancels outstanding work, waits for it, then destroys the services.
void shutdown();

Status status();
// Plain-English one-line status for the UI ("Preparing game files... 42%"), or "" when idle/ready.
std::string status_line();
// Retries a failed or cancelled cook on the foreground job queue; returns true if queued.
bool retry_cook();

// Queues an acquire of the cooked world for a track the player picked ("Anoka", "Woodly",
// "ANOKA.TRK", ...). An unknown name is logged and leaves no active world.
void request_track(std::string_view track);
// The same for a track that is not on the disc (a track mod): `trk` is cooked on first use to
// <app_data>/cooked_mods/<stem>-<key>.eodtrack, `key` being the file's content hash.
// A cooked world built by the open-world stitcher: cooked_mods/<stem>-world-<schema>.eodtrack.
void request_world_track(std::string_view stem);
void request_track_path(std::string_view label, const std::filesystem::path& eodtrack_path);
void request_added_track(std::string_view stem, const std::filesystem::path& trk, std::string_view key);
void set_active_event(std::string_view event_name);
std::string active_event();
const core::TrackWorld* active_track();
std::uint64_t active_generation();

// <app_data>/cooked (empty before boot).
const std::filesystem::path& cooked_dir();
// Resolves a player-facing track name to <cooked>/tracks/<STEM>.eodtrack ("" when no such file).
std::filesystem::path cooked_track_path(std::string_view track);

core::JobSystem* jobs();
core::PersistentArena* persistent_arena();
core::FrameArena* frame_arena();

}  // namespace eod::engine
