// eod_cooker public API: retail disc (read-only) -> cooked/ (src/assets/cooked_format.h).
#pragma once
#include "assets/cooked_format.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <string_view>

namespace eod::cooker {

// Runs body(i) for i in [0, count) across workers and returns when all are done.
using ParallelFor = std::function<void(std::size_t count, const std::function<void(std::size_t)>&)>;

struct CookOptions {
    std::filesystem::path disc_root;   // contains DATA/ (never written)
    std::filesystem::path cooked_dir;  // replaced atomically via <cooked_dir>.staging
    ParallelFor parallel_for;          // required: the host job system (eod::core::JobSystem::parallel_for)
    const std::atomic<bool>* cancel = nullptr;  // optional: set => stop early, discard staging, error "cancelled"
    std::function<void(float, std::string_view)> progress;  // 0..1, called from one thread at a time
};

struct CookReport {
    bool ok = false;
    std::string error;
    uint32_t tracks = 0, cars = 0, textures = 0;
    double seconds = 0;
    uint64_t bytes_written = 0;
};

CookReport cook_disc(const CookOptions&);

// Cooks one track archive that is not part of the disc (a track mod) to `out`. Written beside it, then renamed.
bool cook_added_track(const std::filesystem::path& disc_root, const std::filesystem::path& trk,
                      const std::filesystem::path& out, std::string& error);

// True when cooked_dir/manifest.bin exists, schema == kAssetSchemaVersion, and all listed files are present.
bool manifest_is_current(const std::filesystem::path& cooked_dir, eod::assets::Manifest* out = nullptr);

}  // namespace eod::cooker
