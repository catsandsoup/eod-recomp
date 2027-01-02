// crash_handler.h - automatic crash dump (.dmp on Windows) and text crash report
// generation on unhandled exceptions, fatal signals, and std::terminate.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>

enum class FlightEventKind : uint8_t {
    General = 0,
    OnlineState = 1,
    ScreenId = 2,
    PacketHeader = 3,
    CareerHook = 4,
    EveHook = 5,
    PaintHook = 6,
};

struct CrashHandlerConfig {
    std::string crash_dir;
    std::string log_path;
    std::string app_version;
    int max_dumps = 10;
    // Optional callback invoked during crash reporting to append EE CPU state.
    void (*ee_state_callback)(FILE *out) = nullptr;
};

void crash_handler_init(const CrashHandlerConfig &cfg);
void crash_handler_shutdown();
// Lock-free, zero-allocation 64 KB flight recorder ring buffer (last 500 events).
void crash_flight_record(FlightEventKind kind, uint32_t code, const char *detail);
void crash_flight_reset();
size_t crash_flight_count();
// Flushes crash_summary.json, flight_recorder.log (up to 500 events), and crash_stacktrace.txt
// into <base_dir>/crash_YYYYMMDD_HHMMSS/ using strictly zero heap allocations.
bool crash_flight_flush_bundle(const char *base_dir, const char *reason, int sig, void *fault_addr,
                               char *out_dir = nullptr, size_t out_dir_cap = 0);
// The game stands still: writes where into `path` (Windows: small dump of every thread; others: the stack of `thread`,
// which a signal interrupts). Not from the thread that stands still.
void crash_handler_watch_this_thread();
void crash_handler_write_freeze(const char *path);
std::string crash_handler_dir();
std::string crash_handler_last_report_path();
std::string crash_handler_last_dump_path();
