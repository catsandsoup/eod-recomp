// crash_handler.h - automatic crash dump (.dmp on Windows) and text crash report
// generation on unhandled exceptions, fatal signals, and std::terminate.
#pragma once
#include <cstdio>
#include <string>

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
// The game stands still: writes where into `path` (Windows: small dump of every thread; others: the stack of `thread`,
// which a signal interrupts). Not from the thread that stands still.
void crash_handler_watch_this_thread();
void crash_handler_write_freeze(const char *path);
std::string crash_handler_dir();
std::string crash_handler_last_report_path();
std::string crash_handler_last_dump_path();
