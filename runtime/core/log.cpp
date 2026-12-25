#include "log.h"
#include "crash_context.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <process.h>
#include <windows.h>
#else
#include <sys/utsname.h>
#include <unistd.h>
#endif

#include "config.h"
#include "host_file.h"
#include "../platform/platform.h"

bool g_log_enabled[LOG_CAT_COUNT];

namespace {

const char *const k_names[LOG_CAT_COUNT] = {
    "core", "kernel", "thread", "hw", "dma", "gs", "vif", "vu",
    "sif", "iop", "file", "pad", "mc", "snd", "game", "gsxfer", "diag",
};

std::mutex g_log_mutex;
FILE *g_log_file = nullptr;
bool g_log_owned = false;
bool g_log_mirror_stderr = false;
std::string g_log_path;
std::string g_log_dir;

bool g_log_base_enabled[LOG_CAT_COUNT];
std::atomic<bool> g_log_verbose{false};

// EOD_LOG_FROM=<vblank>: the categories given with --log start at that vblank.
bool g_log_saved[LOG_CAT_COUNT];
long long g_log_from = -1;

// Verbose frame pacing summary state.
uint64_t g_verbose_last_frame = 0;
std::chrono::steady_clock::time_point g_verbose_last_time{};

int current_pid() {
#ifdef _WIN32
    return _getpid();
#else
    return (int)getpid();
#endif
}

unsigned long current_tid() {
#ifdef _WIN32
    return (unsigned long)GetCurrentThreadId();
#else
    return (unsigned long)std::hash<std::thread::id>{}(std::this_thread::get_id());
#endif
}

void format_local_timestamp(char *out, size_t cap, bool for_filename) {
    using namespace std::chrono;
    const auto now = system_clock::now();
    const auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
    const std::time_t tt = system_clock::to_time_t(now);
    std::tm tm_val{};
#ifdef _WIN32
    localtime_s(&tm_val, &tt);
#else
    localtime_r(&tt, &tm_val);
#endif
    if (for_filename) {
        std::snprintf(out, cap, "%04d%02d%02d_%02d%02d%02d",
                      tm_val.tm_year + 1900, tm_val.tm_mon + 1, tm_val.tm_mday,
                      tm_val.tm_hour, tm_val.tm_min, tm_val.tm_sec);
    } else {
        std::snprintf(out, cap, "%04d-%02d-%02d %02d:%02d:%02d.%03d",
                      tm_val.tm_year + 1900, tm_val.tm_mon + 1, tm_val.tm_mday,
                      tm_val.tm_hour, tm_val.tm_min, tm_val.tm_sec, (int)ms.count());
    }
}

void close_owned_locked() {
    if (g_log_owned && g_log_file && g_log_file != stderr && g_log_file != stdout) {
        std::fflush(g_log_file);
        std::fclose(g_log_file);
    }
    g_log_file = nullptr;
    g_log_owned = false;
    g_log_mirror_stderr = false;
}

void apply_verbose_categories_locked(bool enabled) {
    if (enabled) {
        g_log_enabled[LOG_CORE] = true;
        g_log_enabled[LOG_GAME] = true;
        g_log_enabled[LOG_DIAG] = true;
        g_log_enabled[LOG_GS] = true;
        g_log_enabled[LOG_SND] = true;
        g_log_enabled[LOG_FILE] = true;
        g_log_enabled[LOG_PAD] = true;
        g_log_enabled[LOG_MC] = true;
        g_log_enabled[LOG_HW] = true;
    } else {
        for (int i = 0; i < LOG_CAT_COUNT; i++) g_log_enabled[i] = g_log_base_enabled[i];
    }
}

void write_line_locked(LogCat cat, const char *msg) {
    if (!g_log_file) g_log_file = stderr;
    char ts[32];
    format_local_timestamp(ts, sizeof ts, false);
    const char *cat_name = (cat >= 0 && cat < LOG_CAT_COUNT) ? k_names[cat] : "core";
    const unsigned long tid = current_tid();
    std::fprintf(g_log_file, "[%s] [T:%lx] [%s] %s\n", ts, tid, cat_name, msg);
    std::fflush(g_log_file);
    if (g_log_mirror_stderr && g_log_file != stderr) {
        std::fprintf(stderr, "[%s] [%s] %s\n", ts, cat_name, msg);
        std::fflush(stderr);
    }
}

void rotate_session_logs(const std::filesystem::path &dir, int max_files) {
    if (max_files <= 0) return;
    namespace fs = std::filesystem;
    std::error_code ec;
    std::vector<fs::path> logs;
    for (const auto &entry : fs::directory_iterator(dir, ec)) {
        if (ec) break;
        if (!entry.is_regular_file(ec)) continue;
        const std::string name = host_path_utf8(entry.path().filename());
        if (name.rfind("eod_", 0) == 0 && name.size() > 8 && name.substr(name.size() - 4) == ".log") {
            logs.push_back(entry.path());
        }
    }
    const size_t keep_existing = (size_t)(max_files - 1);
    if (logs.size() <= keep_existing) return;
    // Filenames contain YYYYMMDD_HHMMSS_PID; descending lexicographic order puts newest first.
    std::sort(logs.begin(), logs.end(), [](const fs::path &a, const fs::path &b) {
        return host_path_utf8(a.filename()) > host_path_utf8(b.filename());
    });
    for (size_t i = keep_existing; i < logs.size(); ++i) {
        fs::remove(logs[i], ec);
    }
}

std::string platform_os_summary() {
#ifdef _WIN32
    SYSTEM_INFO si{};
    GetNativeSystemInfo(&si);
    const char *arch = "unknown";
    switch (si.wProcessorArchitecture) {
    case PROCESSOR_ARCHITECTURE_AMD64: arch = "x86_64"; break;
    case PROCESSOR_ARCHITECTURE_ARM64: arch = "arm64"; break;
    case PROCESSOR_ARCHITECTURE_INTEL: arch = "x86"; break;
    default: break;
    }
    char buf[128];
    std::snprintf(buf, sizeof buf, "Windows (%s, %lu logical CPUs)", arch, (unsigned long)si.dwNumberOfProcessors);
    return buf;
#else
    struct utsname u{};
    const long cpus = sysconf(_SC_NPROCESSORS_ONLN);
    if (uname(&u) == 0) {
        char buf[256];
        std::snprintf(buf, sizeof buf, "%s %s (%s, %ld logical CPUs)", u.sysname, u.release, u.machine, cpus);
        return buf;
    }
    return "POSIX";
#endif
}

}  // namespace

void log_frame(uint64_t frame) {
    if (g_log_from >= 0 && (long long)frame == g_log_from) {
        std::lock_guard<std::mutex> lk(g_log_mutex);
        for (int i = 0; i < LOG_CAT_COUNT; i++) {
            g_log_base_enabled[i] = g_log_saved[i];
            g_log_enabled[i] = g_log_saved[i];
        }
        if (g_log_verbose.load(std::memory_order_relaxed)) {
            apply_verbose_categories_locked(true);
        }
        g_log_from = -1;
    }
    if (g_log_verbose.load(std::memory_order_relaxed)) {
        const auto now = std::chrono::steady_clock::now();
        bool emit = false;
        uint64_t df = 0;
        double sec = 0.0;
        {
            std::lock_guard<std::mutex> lk(g_log_mutex);
            if (g_verbose_last_frame == 0) {
                g_verbose_last_frame = frame;
                g_verbose_last_time = now;
            } else if (frame >= g_verbose_last_frame + 300) {
                sec = std::chrono::duration<double>(now - g_verbose_last_time).count();
                df = frame - g_verbose_last_frame;
                g_verbose_last_frame = frame;
                g_verbose_last_time = now;
                emit = true;
            }
        }
        if (emit) {
            const double fps = sec > 0.0 ? (double)df / sec : 0.0;
            const double avg_ms = df > 0 ? (sec * 1000.0) / (double)df : 0.0;
            log_write(LOG_DIAG, "frame=%llu delta=%llu elapsed=%.2fs avg_fps=%.1f avg_frame_ms=%.2f",
                      (unsigned long long)frame, (unsigned long long)df, sec, fps, avg_ms);
        }
    }
}

void log_set_file(const char *path) {
    if (!path || !*path) return;
    FILE *f = host_fopen(path, "w");
    if (!f) return;
    std::lock_guard<std::mutex> lk(g_log_mutex);
    close_owned_locked();
    g_log_file = f;
    g_log_owned = true;
    g_log_mirror_stderr = false;
    g_log_path = path;
    try {
        const auto parent = host_path(path).parent_path();
        if (!parent.empty()) g_log_dir = host_path_utf8(parent);
    } catch (...) {
    }
}

std::string log_open_session(const std::string &log_dir, int max_files) {
    if (log_dir.empty()) return {};
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::path dir;
    try {
        dir = host_path(log_dir);
    } catch (...) {
        return {};
    }
    fs::create_directories(dir, ec);
    if (ec) return {};

    rotate_session_logs(dir, max_files);

    char ts[32];
    format_local_timestamp(ts, sizeof ts, true);
    const int pid = current_pid();

    fs::path chosen;
    for (int seq = 0; seq < 1000; ++seq) {
        char fname[96];
        if (seq == 0)
            std::snprintf(fname, sizeof fname, "eod_%s_%d.log", ts, pid);
        else
            std::snprintf(fname, sizeof fname, "eod_%s_%d_%03d.log", ts, pid, seq);
        fs::path cand = dir / host_path(fname);
        if (!fs::exists(cand, ec)) {
            chosen = cand;
            break;
        }
    }
    if (chosen.empty()) return {};

    const std::string path_str = host_path_utf8(chosen);
    FILE *f = host_fopen(path_str.c_str(), "w");
    if (!f) return {};

    std::lock_guard<std::mutex> lk(g_log_mutex);
    close_owned_locked();
    g_log_file = f;
    g_log_owned = true;
    g_log_mirror_stderr = true;
    g_log_path = path_str;
    g_log_dir = host_path_utf8(dir);
    return g_log_path;
}

void log_close() {
    std::lock_guard<std::mutex> lk(g_log_mutex);
    close_owned_locked();
    g_log_path.clear();
}

std::string log_file_path() {
    std::lock_guard<std::mutex> lk(g_log_mutex);
    return g_log_path;
}

std::string log_dir_path() {
    std::lock_guard<std::mutex> lk(g_log_mutex);
    return g_log_dir;
}

void log_set_verbose(bool enabled) {
    std::lock_guard<std::mutex> lk(g_log_mutex);
    const bool prev = g_log_verbose.load(std::memory_order_relaxed);
    if (prev == enabled) return;
    if (enabled) {
        for (int i = 0; i < LOG_CAT_COUNT; i++) g_log_base_enabled[i] = g_log_enabled[i];
        apply_verbose_categories_locked(true);
        g_log_verbose.store(true, std::memory_order_relaxed);
        g_verbose_last_frame = 0;
        write_line_locked(LOG_CORE, "verbose logging enabled (emitting detailed runtime diagnostics)");
    } else {
        write_line_locked(LOG_CORE, "verbose logging disabled");
        g_log_verbose.store(false, std::memory_order_relaxed);
        apply_verbose_categories_locked(false);
    }
}

bool log_is_verbose() {
    return g_log_verbose.load(std::memory_order_relaxed);
}

void log_init(const char *spec) {
    std::lock_guard<std::mutex> lk(g_log_mutex);
    g_log_base_enabled[LOG_CORE] = true;
    g_log_base_enabled[LOG_GAME] = true;
    g_log_enabled[LOG_CORE] = true;
    g_log_enabled[LOG_GAME] = true;
    if (!g_log_file) g_log_file = stderr;
    if (spec && *spec) {
        char buf[512];
        std::snprintf(buf, sizeof buf, "%s", spec);
        for (char *tok = std::strtok(buf, ","); tok; tok = std::strtok(nullptr, ",")) {
            bool on = true;
            if (*tok == '-') {
                on = false;
                tok++;
            }
            if (!std::strcmp(tok, "all")) {  // the verbose categories have to be named
                for (int i = 0; i < LOG_CAT_COUNT; i++)
                    if (i != LOG_GSXFER && i != LOG_DIAG) g_log_base_enabled[i] = g_log_enabled[i] = on;
                continue;
            }
            for (int i = 0; i < LOG_CAT_COUNT; i++)
                if (!std::strcmp(tok, k_names[i])) g_log_base_enabled[i] = g_log_enabled[i] = on;
        }
        if (const char *f = std::getenv("EOD_LOG_FROM")) {
            g_log_from = std::atoll(f);
            for (int i = 0; i < LOG_CAT_COUNT; i++) {
                g_log_saved[i] = g_log_base_enabled[i];
                if (i != LOG_CORE && i != LOG_GAME) g_log_base_enabled[i] = g_log_enabled[i] = false;
            }
        }
    }
    if (g_log_verbose.load(std::memory_order_relaxed)) {
        apply_verbose_categories_locked(true);
    }
}

void log_write_startup_header(const Config &cfg, const char *version, const char *exe_path,
                              const char *config_path, const char *data_dir, const char *crash_dir) {
    const std::string os = platform_os_summary();
    const char *ver = (version && *version) ? version : "unknown";
    const char *look = cfg.remaster_engine ? "Remaster" : (cfg.plume_modern ? "Modern" : "Classic");

    std::string build_flags;
#ifdef EOD_PLUME
    build_flags += "Plume ";
#endif
#ifdef EOD_VULKAN
    build_flags += "Vulkan ";
#endif
#ifdef EOD_R7_RELEASE
    build_flags += "R7Release ";
#endif
#ifdef EOD_SDL3
    build_flags += "SDL3 ";
#endif
    if (build_flags.empty()) build_flags = "default";

    log_write(LOG_CORE, "====================================================================");
    log_write(LOG_CORE, "Test Drive: Eve of Destruction Recomp v%s (pid=%d)", ver, current_pid());
    log_write(LOG_CORE, "OS: %s | Build: %s", os.c_str(), build_flags.c_str());
    log_write(LOG_CORE, "Executable: %s", (exe_path && *exe_path) ? exe_path : "(unknown)");
    log_write(LOG_CORE, "Config: %s", (config_path && *config_path) ? config_path : "(none)");
    log_write(LOG_CORE, "DataDir: %s", (data_dir && *data_dir) ? data_dir : "(auto)");
    const std::string active_log = log_file_path();
    log_write(LOG_CORE, "LogFile: %s", active_log.empty() ? "(stderr)" : active_log.c_str());
    log_write(LOG_CORE, "CrashDir: %s", (crash_dir && *crash_dir) ? crash_dir : "(disabled)");
    log_write(LOG_CORE, "Video: renderer=%s native=%d look=%s %dx%d fullscreen=%d vsync=%d scale=%d aspect=%s detail=%s draw_dist=%.1f",
              cfg.renderer.c_str(), cfg.native_renderer ? 1 : 0, look, cfg.width, cfg.height,
              cfg.fullscreen ? 1 : 0, cfg.vsync ? 1 : 0, cfg.render_scale, cfg.aspect.c_str(),
              cfg.detail.c_str(), (double)cfg.draw_distance);
    log_write(LOG_CORE, "Audio: enabled=%d volume=%d%% menu_music=%d%% music=%d%% engine=%d%% sfx=%d%% announcer=%d%% voice=%d%%",
              cfg.audio ? 1 : 0, cfg.volume, cfg.menu_music_volume, cfg.music_volume,
              cfg.engine_volume, cfg.sfx_volume, cfg.announcer_volume, cfg.voice_volume);
    log_write(LOG_CORE, "System: fast_boot=%d skip_intros=%d skip_memcard=%d verbose=%d",
              cfg.fast_boot ? 1 : 0, cfg.skip_intros ? 1 : 0,
              cfg.skip_memcard ? 1 : 0, log_is_verbose() ? 1 : 0);

    static const char *const kEnvKeys[] = {
        "EOD_DATA", "EOD_MOD_DIR", "EOD_LOOK", "EOD_LOG", "EOD_VERBOSE",
        "EOD_HEADLESS", "EOD_APP_SUPPORT", "EOD_LOG_DIR", "EOD_CRASH_DIR", "EOD_NATIVE_ONLY"
    };
    std::string env_line;
    for (const char *k : kEnvKeys) {
        std::string val;
#ifdef _WIN32
        std::wstring wk(k, k + std::strlen(k));
        if (const wchar_t *wv = _wgetenv(wk.c_str()); wv && *wv) {
            val = host_path_utf8(std::filesystem::path(wv));
        }
#else
        if (const char *v = std::getenv(k); v && *v) val = v;
#endif
        if (!val.empty()) {
            if (!env_line.empty()) env_line += " ";
            env_line += k;
            env_line += "=";
            env_line += val;
        }
    }
    log_write(LOG_CORE, "Env: %s", env_line.empty() ? "(none)" : env_line.c_str());

    if (!cfg.mods.empty()) {
        std::string mods_line;
        for (const auto &m : cfg.mods) {
            if (!mods_line.empty()) mods_line += ", ";
            mods_line += m.first;
            mods_line += m.second ? "=on" : "=off";
        }
        log_write(LOG_CORE, "Mods: %s", mods_line.c_str());
    }
    log_write(LOG_CORE, "====================================================================");
}

void log_write(LogCat cat, const char *fmt, ...) {
    char buf[2048];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    size_t n = std::strlen(buf);
    while (n && (buf[n - 1] == '\n')) buf[--n] = 0;

    std::lock_guard<std::mutex> lk(g_log_mutex);
    write_line_locked(cat, buf);
}

void fatal(const char *fmt, ...) {
    char buf[2048];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    {
        std::lock_guard<std::mutex> lk(g_log_mutex);
        if (g_log_file && g_log_file != stderr) {
            write_line_locked(LOG_CORE, (std::string("FATAL: ") + buf).c_str());
        } else {
            std::fprintf(stderr, "FATAL: %s\n", buf);
            std::fflush(stderr);
        }
    }
    if (crash_context::on_fatal) crash_context::on_fatal(buf);
    platform_fatal_message(buf);
#if defined(_WIN32) && defined(EOD_R7_RELEASE)
    // The player already acknowledged the fatal dialog. Avoid a second CRT crash dialog.
    _Exit(3);
#else
    // headless (automated) runs exit with no abort dialog or error-reporting window
    const char *h = std::getenv("EOD_HEADLESS");
    if (h && h[0] == '1') _Exit(3);
    std::abort();
#endif
}
