// flight_recorder_test.cpp - AC-06: Proves 64 KB zero-alloc lock-free ring buffer flushes
// crash_summary.json, flight_recorder.log (500 events), and crash_stacktrace.txt with 0 heap allocations.
#include "core/crash_handler.h"

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <new>
#include <string>
#include <vector>

static std::atomic<bool> g_track_allocs{false};
static std::atomic<uint64_t> g_alloc_count{0};

void *operator new(std::size_t sz) {
    if (g_track_allocs.load(std::memory_order_relaxed)) {
        g_alloc_count.fetch_add(1, std::memory_order_relaxed);
    }
    void *p = std::malloc(sz ? sz : 1);
    if (!p) throw std::bad_alloc();
    return p;
}
void operator delete(void *p) noexcept { std::free(p); }
void operator delete(void *p, std::size_t) noexcept { std::free(p); }

static int g_pass = 0, g_fail = 0;
#define CHECK(cond) do { \
    if (cond) { ++g_pass; } \
    else { \
        std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        ++g_fail; \
    } \
} while (0)

int main() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / "eod_flight_recorder_test";
    std::error_code ec;
    fs::remove_all(base, ec);
    fs::create_directories(base, ec);

    // Create a sentinel offline save file to confirm 0 partial save writes during crash flush.
    const fs::path save_sentinel = base / "profile.json";
    {
        std::ofstream sf(save_sentinel, std::ios::binary);
        sf << "{\"offline_save\":\"intact\"}";
    }
    const auto save_size_before = fs::file_size(save_sentinel);

    CrashHandlerConfig cfg;
    cfg.crash_dir = base.string();
    cfg.log_path = (base / "session.log").string();
    cfg.app_version = "1.4.0-test";
    crash_handler_init(cfg);
    crash_flight_reset();

    // Enable zero-allocation tracking across 600 ring-buffer writes (wrapping 512 slots) AND bundle flush!
    const std::string base_str = base.string();
    char bundle_dir[1024] = {};

    g_alloc_count.store(0, std::memory_order_release);
    g_track_allocs.store(true, std::memory_order_release);

    for (uint32_t i = 1; i <= 600; ++i) {
        const auto kind = static_cast<FlightEventKind>(i % 7);
        crash_flight_record(kind, i, "event_detail_payload");
    }
    const bool flushed = crash_flight_flush_bundle(
        base_str.c_str(), "Forced AC-06 test crash", 11, reinterpret_cast<void *>(0xDEADBEEF),
        bundle_dir, sizeof(bundle_dir));

    g_track_allocs.store(false, std::memory_order_release);
    const uint64_t allocs = g_alloc_count.load(std::memory_order_acquire);

    CHECK(flushed);
    CHECK(allocs == 0);
    CHECK(crash_flight_count() == 500);

    const fs::path bdir(bundle_dir);
    const fs::path summary_path = bdir / "crash_summary.json";
    const fs::path log_path = bdir / "flight_recorder.log";
    const fs::path stack_path = bdir / "crash_stacktrace.txt";

    CHECK(fs::exists(summary_path));
    CHECK(fs::exists(log_path));
    CHECK(fs::exists(stack_path));

    // Count lines in flight_recorder.log -> must be exactly 500 (#101 through #600 in chronological order)
    {
        std::ifstream lf(log_path);
        std::vector<std::string> lines;
        std::string line;
        while (std::getline(lf, line)) lines.push_back(line);
        CHECK(lines.size() == 500);
        if (!lines.empty()) {
            CHECK(lines.front().rfind("#101 ", 0) == 0);
            CHECK(lines.back().rfind("#600 ", 0) == 0);
        }
    }

    // Verify crash_summary.json contains expected fields
    {
        std::ifstream sf(summary_path);
        std::string content((std::istreambuf_iterator<char>(sf)), std::istreambuf_iterator<char>());
        CHECK(content.find("\"version\": \"1.4.0-test\"") != std::string::npos);
        CHECK(content.find("\"flight_events\": 500") != std::string::npos);
        CHECK(content.find("\"reason\": \"Forced AC-06 test crash\"") != std::string::npos);
    }

    // Verify sentinel offline save untouched
    CHECK(fs::file_size(save_sentinel) == save_size_before);

    crash_handler_shutdown();
    fs::remove_all(base, ec);
    std::printf("[flight_recorder_test] passed=%d failed=%d heap_allocs=%llu\n",
                g_pass, g_fail, (unsigned long long)allocs);
    return g_fail ? 1 : 0;
}
