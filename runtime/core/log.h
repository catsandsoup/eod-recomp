// log.h - thread-safe structured logging facility for the runtime.
#pragma once
#include <cstdarg>
#include <cstdint>
#include <string>

struct Config;

enum LogCat {
    LOG_CORE,
    LOG_KERNEL,
    LOG_THREAD,
    LOG_HW,
    LOG_DMA,
    LOG_GS,
    LOG_VIF,
    LOG_VU,
    LOG_SIF,
    LOG_IOP,
    LOG_FILE,
    LOG_PAD,
    LOG_MC,
    LOG_SND,
    LOG_GAME,
    LOG_GSXFER,  // every GS transfer (verbose: not part of "all")
    LOG_DIAG,    // verbose runtime diagnostics (enabled in Verbose Mode)
    LOG_CAT_COUNT
};

extern bool g_log_enabled[LOG_CAT_COUNT];

void log_init(const char *spec);  // e.g. "kernel,sif,file" or "all"
void log_set_file(const char *path);

// Opens a rotated timestamped session log in log_dir (keeping at most max_files logs).
// Mirrors log writes to stderr as well as the session file. Returns the opened path, or "".
std::string log_open_session(const std::string &log_dir, int max_files = 10);
void log_close();
std::string log_file_path();
std::string log_dir_path();

// Toggle verbose runtime diagnostics live. Restores baseline categories when disabled.
void log_set_verbose(bool enabled);
bool log_is_verbose();

// Writes a structured startup header (version, OS, build flags, config, env, mods).
void log_write_startup_header(const Config &cfg, const char *version, const char *exe_path,
                              const char *config_path, const char *data_dir, const char *crash_dir);

void log_frame(uint64_t frame);  // per vblank (EOD_LOG_FROM + verbose pacing diagnostics)
void log_write(LogCat cat, const char *fmt, ...)
#if defined(__GNUC__)
    __attribute__((format(printf, 2, 3)))
#endif
    ;
[[noreturn]] void fatal(const char *fmt, ...)
#if defined(__GNUC__)
    __attribute__((format(printf, 1, 2)))
#endif
    ;

#define LOG(cat, ...)                                        \
    do {                                                     \
        if (g_log_enabled[cat]) log_write(cat, __VA_ARGS__); \
    } while (0)

#define LOG_V(...)                                              \
    do {                                                        \
        if (log_is_verbose()) log_write(LOG_DIAG, __VA_ARGS__); \
    } while (0)

#define WARN(...) log_write(LOG_CORE, __VA_ARGS__)
