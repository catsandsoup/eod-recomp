// main.cpp - entry point of the native port.
//
// Usage: eod [--data DIR] [--log cats] [--headless] [--frames N]
//            [--screenshot-every N] [--scale N]
//
// DIR is the root of the game disc (the directory that contains
// SLUS_209.10 and DATA/).  Defaults to the executable's directory, then the
// current directory.
#include <chrono>
#include <thread>
#include "../src/agent_mcp.h"
#include "../src/join_link.h"
#include "../src/paint_studio.h"
#include "../src/workshop_service.h"
#include "../src/crash_report_upload.h"
#include "vfs/custom_map.h"
#include "vfs/layered_vfs.h"
#include "mods/mod_library.h"
#include "mods/mod_worker.h"
#include "ui/overlay.h"  // overlay_platform_mods_root
#include "app/online_profile.h"
#include "app/appdata_migration.h"
#include "../src/updater_service.h"
#include "core/r7_audit.h"
#include "core/frame_pacing.h"
#include "core/eod_tracy.h"
#include "core/diff_harness.h"
#include "core/func_census.h"
#include "core/host_file.h"
#include "core/engine.h"  // src/core: job system, arenas, cooked tracks
#include "platform/file_io.h"  // src/platform: app_data_dir
#include <csignal>
#ifdef _WIN32
#include <process.h>
#include "app/windows_disc.h"
#include "app/windows_settings.h"
#else
#include <fcntl.h>
#include <unistd.h>
#endif
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2) || defined(__aarch64__)
#include "sse_compat.h"  // MXCSR on x86, FPCR.FZ on arm64
#define HAVE_SSE 1
#endif

#include "core/config.h"
#include "platform/display_rect.h"
#ifdef __APPLE__
#include "app/macos_app.h"
#endif
#include "core/cpu.h"
#include "core/crash_handler.h"
#include "core/vulkan_recovery.h"
#include "../src/play_stats.h"
#include "core/log.h"
#include "../../src/game_patches.h"
#include "core/memory.h"
#include "core/eodsave.h"
#include "core/ps2mc.h"
#include "gs/gs.h"
#include "hw/hw.h"
#include "hw/ipu.h"
#include "iop/iop.h"
#include "iop/sif.h"
#include "kernel/kernel.h"
#include "platform/platform.h"
#include "render/native_renderer.h"
#include "vu/vif.h"
#include "vu.h"

#ifndef EOD_VERSION
#define EOD_VERSION "dev"
#endif

void vu_init();
int vu_bench(const char *path, int repeat);
void gs_sync();
std::string mc_port_dir(int port);  // iop/mc.cpp

// Ends the program from the EE thread: lets the GS thread finish what it was
// given, then leaves without running static destructors under the threads
// that are still running (the GS thread, sound).
// --save-edit FILE [money=N] [rep=A,B,POINTS] [slotN=VEHICLE] [option=value]...:
// shows or changes values in a save file (memcard/port0/BASLUS-20910DRIVEN/
// BASLUS-20910DRIVEN); "vehicles" lists the vehicle numbers.
static int save_edit(int argc, char **argv) {
    if (argc < 1) {
        fprintf(stderr, "--save-edit: save file expected\n");
        return 1;
    }
    EodSave sv;
    std::string err;
    if (!sv.load(argv[0], err)) {
        fprintf(stderr, "%s\n", err.c_str());
        return 1;
    }
    bool changed = false, looks_changed = false;
    std::vector<std::pair<int, int>> looks = eodsave_parse_looks(g_config.car_looks);
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a == "vehicles") {
            for (const EodVehicle &v : eodsave_vehicles()) printf("%4d  %s\n", v.id, eodsave_vehicle_label(v.id).c_str());
            return 0;
        }
        size_t eq = a.find('=');
        if (eq == std::string::npos) {
            fprintf(stderr, "expected name=value: %s\n", a.c_str());
            return 1;
        }
        std::string k = a.substr(0, eq), v = a.substr(eq + 1);
        if (k == "money") {
            sv.set_money((int32_t)strtol(v.c_str(), nullptr, 10));
        } else if (k == "rep") {
            int ra = 0, rb = 0, rp = 0;
            if (sscanf(v.c_str(), "%d,%d,%d", &ra, &rb, &rp) != 3) {
                fprintf(stderr, "rep=A,B,POINTS expected\n");
                return 1;
            }
            sv.set_reputation(ra, rb, rp);
        } else if (k.size() == 5 && k.compare(0, 4, "slot") == 0 && k[4] >= '1' && k[4] <= '4') {
            std::vector<int> shown;
            for (int s = 0; s < sv.car_count(); s++) shown.push_back(eodsave_slot_shown(sv, s, looks));
            if (k[4] - '1' >= (int)shown.size()) {
                fprintf(stderr, "%s: no car in that slot\n", k.c_str());
                return 1;
            }
            shown[(size_t)(k[4] - '1')] = atoi(v.c_str());
            if (!eodsave_set_slots(sv, shown, looks, err)) {
                fprintf(stderr, "%s: %s\n", k.c_str(), err.c_str());
                return 1;
            }
            looks_changed = true;
        } else {
            size_t idx = sv.options().size();
            for (size_t j = 0; j < sv.options().size(); j++)
                if (sv.options()[j].name == k) {
                    idx = j;  // (names repeat per controller layout: the first one)
                    break;
                }
            if (idx == sv.options().size() || !sv.set_option(idx, v, err)) {
                fprintf(stderr, "%s: %s\n", k.c_str(), idx == sv.options().size() ? "no such setting" : err.c_str());
                return 1;
            }
        }
        changed = true;
    }
    if (changed && !sv.save(argv[0], err)) {
        fprintf(stderr, "%s\n", err.c_str());
        return 1;
    }
    if (looks_changed) {
        g_config.car_looks = eodsave_format_looks(looks);
        if (!config_save(g_config_path)) fprintf(stderr, "can't write %s\n", g_config_path.c_str());
    }
    int32_t ra, rb, rp;
    sv.reputation(ra, rb, rp);
    printf("player %s, checksum %s\n", sv.player_name().c_str(), sv.checksum_ok() ? "ok" : "BAD");
    if (sv.has_career()) {
        printf("money %d\n", sv.money());
        for (int k = 0; k < sv.car_count(); k++) {
            int shown = eodsave_slot_shown(sv, k, looks), car = sv.slot_vehicle(k);
            printf("slot%d %d (%s)", k + 1, shown, eodsave_vehicle_label(shown).c_str());
            if (shown != car) printf(" over career car %d (%s)", car, eodsave_vehicle_label(car).c_str());
            printf("\n");
        }
    }
    if (sv.has_reputation())
        printf("reputation %d x100 + %d x50 + %d = %d\n", ra, rb, rp, EodSave::reputation_total(ra, rb, rp));
    if (!changed)
        for (const EodSaveOption &o : sv.options())
            printf("  %-14s %-20s %s\n", eodsave_group_name(o.group), o.name.c_str(), o.value.c_str());
    return 0;
}

static bool g_game_started = false;

[[noreturn]] void app_exit(int code) {
    crash_reports::closing();
    // Closing the window with the Paint Shop open keeps the unsaved work; the shop offers it next time.
    paint_studio::Studio::instance().keep_unsaved_work();
    // Quit never hangs: a teardown step stuck on a stalled worker (GS drain, engine jobs) ends the process anyway.
    std::thread([code] {
        std::this_thread::sleep_for(std::chrono::seconds(3));
        std::fprintf(stderr, "[core] shutdown took over 3 s; exiting now\n");
        crash_reports::closed(false);
        std::fflush(nullptr);
        _exit(code);
    }).detach();
    gs_shutdown();  // drains and joins the GS worker BEFORE engine::shutdown unmaps TrackWorld
    eod::engine::shutdown();  // cancels a running cook (cooked/ stays intact) and joins engine jobs
    eod::updater::global_service().shutdown();
    if (const char *path = getenv("EOD_DUMP_RAM")) {  // EE main memory at exit (debugging)
        if (FILE *f = host_fopen(path, "wb")) {
            std::vector<uint8_t> buf(32u << 20);
            ee_read_block(0, buf.data(), (uint32_t)buf.size());
            fwrite(buf.data(), 1, buf.size(), f);
            fclose(f);
        }
    }
    platform_shutdown();
    func_census_flush();  // EOD_FUNC_CENSUS (runtime/core/func_census.h)
    diff_report();
    if (g_game_started && code == 0) {
        vu_report_world_strip_transport();
        vu_report_census();
        r7_audit::report();
    }
    eod_profile::report("exit");
    eod_profile::flush_chrome_trace();
    LOG(LOG_CORE, "shutting down cleanly (exit code %d)", code);
    log_close();
    fflush(nullptr);
    crash_reports::closed(true);
    _exit(code);
}

namespace {

uint32_t crc32_buf(const uint8_t *p, size_t n) {
    static uint32_t table[256];
    if (!table[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            table[i] = c;
        }
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; i++) c = table[(c ^ p[i]) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}

bool read_file(const std::string &path, std::vector<uint8_t> &out) {
    FILE *f = host_fopen(path.c_str(), "rb");
    if (!f) return false;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    out.resize((size_t)n);
    size_t got = fread(out.data(), 1, (size_t)n, f);
    fclose(f);
    return got == (size_t)n;
}

// Loads the PT_LOAD segments of the original executable into EE RAM.
uint32_t load_elf(const std::vector<uint8_t> &elf) {
    auto rd32 = [&](size_t o) {
        uint32_t v;
        memcpy(&v, &elf[o], 4);
        return v;
    };
    auto rd16 = [&](size_t o) {
        uint16_t v;
        memcpy(&v, &elf[o], 2);
        return v;
    };
    uint32_t entry = rd32(0x18), phoff = rd32(0x1C);
    uint16_t phentsize = rd16(0x2A), phnum = rd16(0x2C);
    for (int i = 0; i < phnum; i++) {
        size_t ph = phoff + (size_t)i * phentsize;
        if (rd32(ph) != 1) continue;
        uint32_t off = rd32(ph + 4), va = rd32(ph + 8), fsz = rd32(ph + 16), msz = rd32(ph + 20);
        memcpy(g_ram + va, &elf[off], fsz);
        memset(g_ram + va + fsz, 0, msz - fsz);
        LOG(LOG_CORE, "loaded segment %08x-%08x", va, va + msz);
    }
    return entry;
}

std::string dir_of(const char *path) {
    std::string p = path;
    size_t s = p.find_last_of("\\/");
    return s == std::string::npos ? "." : p.substr(0, s);
}

// Standalone ActiveProfile resolution: if EOD_MOD_DIR is not explicitly set and
// EOD_NATIVE_ONLY != "1", read <TDEODRecomp>/profiles/active_profile.txt so mods
// installed from World Studio or Mod Manager automatically load in standalone play.
void apply_active_profile_if_unset(bool headless) {
    if (headless || online_profile::selected_for_session()) return;
    if (const char *cur = getenv("EOD_MOD_DIR"); cur && *cur) return;
    if (const char *native = getenv("EOD_NATIVE_ONLY"); native && native[0] == '1') return;

    const std::string target = online_profile::standalone_overlay();
    if (target.empty()) return;
#ifdef _WIN32
    _putenv_s("EOD_MOD_DIR", target.c_str());
#else
    setenv("EOD_MOD_DIR", target.c_str(), 1);
#endif
    fprintf(stderr, "[profile] Active standalone mod profile: %s\n", target.c_str());
}

// Installed mods (runtime/mods): open the library under the mods root (converts old mods/<name>/ folders once),
// resume unfinished mod jobs, and mount the enabled mods at ActiveProfile below the EOD_MOD_DIR overlay (which
// keeps top priority, as fileio already gives it). Headless runs and EOD_NATIVE_ONLY=1 never touch the mods
// folder (ctests and soaks must not convert or move a user's folders). A broken library only logs.
void open_local_mods(bool headless) {
    if (headless || (getenv("EOD_HEADLESS") && getenv("EOD_HEADLESS")[0] == '1')) return;
    if (const char *native = getenv("EOD_NATIVE_ONLY"); native && native[0] == '1') return;
    const char *overlay = getenv("EOD_MOD_DIR");
    const std::string profile_overlay = overlay ? overlay : "";
    const std::string mods_root = overlay_platform_mods_root();
    std::string err;
    if (!eod::mods::open_global_library(host_path(mods_root), err)) {
        LOG(LOG_CORE, "mods: library unavailable (%s): %s", mods_root.c_str(), err.c_str());
        return;
    }
    if (!err.empty()) LOG(LOG_CORE, "mods: some old mod folders were not converted:\n%s", err.c_str());
    (void)eod::mods::global_worker();  // resumes jobs left in queue.json
    eod::mods::apply_local_mounts(eod::mods::global_library(), profile_overlay);
    overlay_sync_music_packs();
    // From the start, not from the first visit to its page: installed mods update, and lobby guests can use the mod host.
    if (!getenv("EOD_NETPLAY_NO_INTERNET")) workshop::service().start(EOD_VERSION);
    // Relaunched straight into an online session: the host decides mods.
    if (online_profile::selected_for_session()) eod::mods::set_online_session_active(true);
    LOG(LOG_CORE, "mods: %zu installed, %zu mounted locally", eod::mods::global_library().list().size(),
        eod::mods::global_library().local_mount_stack().size());
}

}  // namespace

int g_opt_frames = 0;           // exit after N frames (testing)
namespace frame_pacing {
// VSync on: 60 Hz, presents paced by FIFO. VSync off: decoupled, interpolated presentation capped by
// fps_limit (-1 = refresh - 3 so a G-SYNC/FreeSync display stays in its VRR range; 0 = uncapped).
void apply_config() {
    if (vsync_now()) { global_pacer().configure(60.0, false, true); return; }
    global_pacer().configure(g_config.fps_limit > 0 ? g_config.fps_limit : 0.0);
}

double present_cap_hz() {
    if (g_config.fps_limit >= 0) return g_config.fps_limit;
    const int refresh = platform_display_refresh_hz();  // read once the window exists
    return refresh > 63 ? refresh - 3 : 0.0;  // unknown or 60 Hz display: uncapped
}
}  // namespace frame_pacing

int g_opt_screenshot_every = 0; // dump a screenshot every N frames
std::string g_opt_screenshot_dir = ".";

static void on_signal(int sig) {
    crash_reports::closed(true);  // asked to stop from outside
    log_write(LOG_CORE, "signal %d - state dump:", sig);
    cpu_dump_state();
    _Exit(1);
}

static void dump_ee_state_to_file(FILE *out) {
    if (!out) return;
    static const char *const names[32] = {
        "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3",
        "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
        "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
        "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra",
    };
    for (int i = 0; i < 32; i += 4) {
        std::fprintf(out, "  ");
        for (int j = i; j < i + 4; ++j) {
            std::fprintf(out, "%4s=%016llx ", names[j], (unsigned long long)g_ee.r[j].ud[0]);
        }
        std::fprintf(out, "\n");
    }
    std::fprintf(out, "  HI=%016llx LO=%016llx FCR31=%08x\n",
                 (unsigned long long)g_ee.hi.ud[0], (unsigned long long)g_ee.lo.ud[0],
                 (unsigned)g_ee.fcr31);
}

static void resolve_diagnostics_dirs(const std::string &exe_dir, std::string &log_dir, std::string &crash_dir) {
    namespace fs = std::filesystem;
    fs::path base;
#ifdef _WIN32
    base = windows_support_folder();
    if (base.empty()) base = host_path(exe_dir);
    if (const wchar_t *env_log = _wgetenv(L"EOD_LOG_DIR"); env_log && *env_log)
        log_dir = host_path_utf8(fs::path(env_log));
    else
        log_dir = host_path_utf8(base / "logs");

    if (const wchar_t *env_crash = _wgetenv(L"EOD_CRASH_DIR"); env_crash && *env_crash)
        crash_dir = host_path_utf8(fs::path(env_crash));
    else
        crash_dir = host_path_utf8(base / "crashes");
#else
#ifdef __APPLE__
    const std::string support = mac_app_support();
    base = support.empty() ? host_path(exe_dir) : host_path(support);
#else
    if (const char *env_sup = getenv("EOD_APP_SUPPORT"); env_sup && *env_sup)
        base = host_path(env_sup);
    else
        base = host_path(exe_dir);
#endif
    if (const char *env_log = getenv("EOD_LOG_DIR"); env_log && *env_log)
        log_dir = env_log;
    else
        log_dir = host_path_utf8(base / "logs");

    if (const char *env_crash = getenv("EOD_CRASH_DIR"); env_crash && *env_crash)
        crash_dir = env_crash;
    else
        crash_dir = host_path_utf8(base / "crashes");
#endif
}

#if defined(__APPLE__) || defined(_WIN32)
#include <atomic>
#include "ui/overlay.h"
#include "ui/setup_screen.h"
namespace {
std::string g_setup_config;
bool g_setup_selected_disc = false;
const DiscId kDisc{ee_elf_size, ee_elf_crc32};
std::string install_disc(const std::string &path) {
    const auto progress = [](uint64_t done, uint64_t total, const std::string &) { return setup_screen::job().go_on(done, total); };
#ifdef _WIN32
    std::string root;
    std::string error = windows_copy_disc(path, root, kDisc, progress).message;
    if (error.empty()) {
        Config updated = g_config;
        updated.data_dir = root;
        if (config_save(g_setup_config, updated)) g_config.data_dir = root;
        else error = "The game's settings could not be saved. Check that the disk is not full, then try again.";
    }
#else
    std::string error = mac_app_copy_disc(path, g_setup_config, kDisc, progress);
#endif
    g_setup_selected_disc = error.empty();
    return error;
}
// Where the first start looks for a copy, and where choosing one begins.
setup_screen::Host setup_host(const std::string &exe_dir) {
    namespace fs = std::filesystem;
    setup_screen::Host h;
    std::error_code ec;
    std::vector<std::string> places;
#ifdef _WIN32
    const wchar_t *profile = _wgetenv(L"USERPROFILE");
    const fs::path home = profile ? fs::path(profile) : fs::path();
#else
    const char *profile = getenv("HOME");
    const fs::path home = profile ? fs::path(profile) : fs::path();
#endif
    const auto place = [&](const char *name, const fs::path &p, bool search) {
        h.places.push_back({name, host_path_utf8(p)});
        if (search) places.push_back(host_path_utf8(p));
    };
    if (!home.empty()) {
        place("Downloads", home / "Downloads", true);
#ifdef _WIN32
        place("Desktop", home / "Desktop", true);
        place("Documents", home / "Documents", true);
#else
        place("Desktop", home / "Desktop", false);  // each of these is a question from macOS: only when chosen
        place("Documents", home / "Documents", false);
#endif
        place("Home folder", home, false);
    }
#ifdef _WIN32
    places.push_back(exe_dir);
    const DWORD drives = GetLogicalDrives();
    for (int n = 0; n < 26; ++n) {
        if (!(drives >> n & 1)) continue;
        const std::string root = std::string(1, char('A' + n)) + ":\\";
        const UINT kind = GetDriveTypeA(root.c_str());
        if (kind == DRIVE_REMOVABLE || kind == DRIVE_CDROM) { if (n > 1) place(root.c_str(), host_path(root), true); }
        else if (kind == DRIVE_FIXED || kind == DRIVE_REMOTE) place(root.c_str(), host_path(root), false);
    }
    h.find_now = true;
    h.where = "in Downloads, on the desktop, in Documents and on USB drives";
#else
    (void)exe_dir;
    for (fs::directory_iterator it("/Volumes", ec), end; !ec && it != end; it.increment(ec)) {
        std::error_code e;
        if (it->is_symlink(e)) continue;  // the start-up disk
        place(host_path_utf8(it->path().filename()).c_str(), it->path(), true);
    }
    h.where = "in Downloads and on connected drives";
#endif
    h.find = [places] { return disc_find(places, kDisc); };
    return h;
}
}  // namespace

// The front end alone (no game yet): the first start, or a problem with the game's content. Then the game starts
// again from the beginning. Returns the process exit code.
extern "C" void live_link_pump();  // src/live_link.cpp: the test tools
extern void kernel_count_menu_frame();  // the frame count the test tools press buttons by
static int run_setup_screen(PlatformConfig cfg, const std::string &config_path, const std::string &problem, bool disc,
                            char **argv, const char *test) {
    g_setup_config = config_path;
#ifdef _WIN32
    _putenv_s("EOD_DUMP_RAM", "");  // no game memory exists in this mode
#else
    unsetenv("EOD_DUMP_RAM");
#endif
    if (disc) setup_screen::set_host(setup_host(dir_of(argv[0])));
    int test_frames = 0;
    std::string test_shot;
    if (test && *test) {
        test_frames = atoi(test);
        if (const char *colon = strchr(test, ':')) test_shot = colon + 1;
    }
    platform_configure_display(cfg);
    if (!platform_init(cfg)) return 1;
    gs_init();
    overlay_show_error(disc ? "Bring your game" : "Game content problem", problem, disc, disc ? install_disc : nullptr);
    for (int frame = 0;; ++frame) {
        if (!platform_pump()) app_exit(0);
        live_link_pump();
        kernel_count_menu_frame();
        overlay_frame();
        gs_overlay_redraw();
        platform_sleep_us(16000);
        if (test_frames && frame == test_frames) {
            // the capture waits for a GS vblank, which the redraws of this loop provide
            std::atomic<int> shot{0};
            std::thread t([&] { shot = test_shot.empty() || gs_screenshot(test_shot.c_str()) ? 1 : 2; });
            while (!shot) { gs_overlay_redraw(); platform_sleep_us(16000); }
            t.join();
            fprintf(stderr, "[frontend] setup screen capture %s: %s\n", test_shot.c_str(), shot == 1 ? "ok" : "failed");
            app_exit(0);
        }
        const int r = overlay_error_result();
        if (r == 2) app_exit(0);
        if (r == 1) {
            fflush(nullptr);
            // A replacement chosen here supersedes the unavailable --data or environment path that opened this screen.
            std::vector<std::string> args{argv[0]};
            for (int i = 1; argv[i]; ++i) {
                if (g_setup_selected_disc && !strcmp(argv[i], "--data") && argv[i + 1]) { ++i; continue; }
                args.push_back(argv[i]);
            }
#ifdef _WIN32
            if (g_setup_selected_disc) _putenv_s("EOD_DATA", "");
            std::wstring line;
            for (const auto &arg : args) {  // CommandLineToArgvW's quoting rules
                if (!line.empty()) line += L' ';
                line += L'"';
                size_t slashes = 0;
                for (const wchar_t c : host_path(arg).wstring()) {
                    if (c == L'\\') { ++slashes; continue; }
                    line.append(c == L'"' ? slashes * 2 + 1 : slashes, L'\\');
                    slashes = 0;
                    line += c;
                }
                line.append(slashes * 2, L'\\');
                line += L'"';
            }
            wchar_t exe[32768];
            const DWORD n = GetModuleFileNameW(nullptr, exe, 32768);
            STARTUPINFOW si{};
            si.cb = sizeof si;
            PROCESS_INFORMATION pi{};
            if (n && n < 32768 && CreateProcessW(exe, line.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
                app_exit(0);
            }
            app_exit(1);
#else
            if (g_setup_selected_disc) unsetenv("EOD_DATA");
            std::vector<char *> raw;
            for (auto &arg : args) raw.push_back(arg.data());
            raw.push_back(nullptr);
            for (int fd = 3; fd < 256; ++fd) fcntl(fd, F_SETFD, FD_CLOEXEC);  // sockets and files stay behind
            execv(argv[0], raw.data());
            return 1;
#endif
        }
    }
}
#endif

#ifdef EOD_RIBBON_PARITY_TEST
int test_ribbon_strip(const char *elf);
#endif

int main(int argc, char **argv) {
#ifdef EOD_RIBBON_PARITY_TEST
    if (argc == 3 && std::strcmp(argv[1], "--test-ribbon-strip") == 0)
        return test_ribbon_strip(argv[2]);
#endif
    eod_profile::init();
    eod::appdata::ensure_migrated();
#ifdef _WIN32
    windows_utf8_arguments(argc, argv);
#endif
    if (join_link::hand_over(argc, argv)) return 0;
    online_profile::initialize(argv);
#ifdef __APPLE__
    mac_app_apply_bundle_defaults(); // persisted settings are loaded below
#endif
    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);
#ifdef SIGQUIT
    signal(SIGQUIT, on_signal);
#endif
    PlatformConfig cfg;
    std::string data_dir;
    std::string map_path;
    std::string config_path;
    for (int i = 1; i + 1 < argc; i++)
        if (std::string(argv[i]) == "--config") config_path = argv[i + 1];
    if (config_path.empty()) {
#ifdef _WIN32
        config_path = windows_settings_path(dir_of(argv[0]));
#else
        if (const char *env_cfg = getenv("EOD_CONFIG_PATH"); env_cfg && *env_cfg) config_path = env_cfg;
#ifdef __APPLE__
        else config_path = mac_app_support() + "/eod.ini";
#else
        else config_path = dir_of(argv[0]) + "/eod.ini";
#endif
#endif
    }
    if (agent_mcp::requested(argc, argv)) return agent_mcp::run(argc, argv, config_path);
    if (!getenv("EOD_LIVE_PORT")) join_link::register_program();
    config_load(config_path);
    if (!g_config.resolution_explicit) {
        const DisplayMode native = platform_native_resolution();
        if (native.width >= 320 && native.height >= 240) {
            g_config.width = native.width;
            g_config.height = native.height;
        }
    }
    // Phase 4A: always derive viewport, projection aspect, and internal render target scale
    // from active resolution (zero letterboxing; EOD_RENDER_SCALE env var still allowed for diagnostics).
    g_config.aspect = "display";
    if (!getenv("EOD_RENDER_SCALE")) g_config.render_scale = 0;
    cfg.width = g_config.width;
    cfg.height = g_config.height;
    cfg.fullscreen = g_config.fullscreen;
    cfg.aspect = display_aspect(g_config.aspect, drawable_aspect(cfg.width, cfg.height));
    cfg.smooth = g_config.smooth_display;
    if (!g_config.data_dir.empty()) data_dir = g_config.data_dir;
#ifdef _WIN32
    if (const wchar_t *env_data = _wgetenv(L"EOD_DATA"); env_data && *env_data)
        data_dir = host_path_utf8(std::filesystem::path(env_data));
#endif
    const char *log_spec = getenv("EOD_LOG");
    const char *explicit_log_file = nullptr;
    const char *replay = nullptr;
    const char *vu_bench_file = nullptr;
    const char *import_card = nullptr;
    int repeat = 3;
#ifndef _WIN32
    bool list_pads = false;
    int watch_pads = 0;
#endif
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto next = [&]() -> const char * {
            if (i + 1 >= argc) {
                fprintf(stderr, "missing value for %s\n", a.c_str());
                exit(2);
            }
            return argv[++i];
        };
        if (a == "--data") data_dir = next();
        else if (join_link::receive(a)) {}   // an invite link opened the game
        else if (a == "--map") map_path = next();
        else if (a == "--config") next();
        else if (a == "--renderer") g_config.renderer = next();
        else if (a == "--fullscreen") cfg.fullscreen = true;
        else if (a == "--windowed") cfg.fullscreen = false;
        else if (a == "--log") log_spec = next();
        else if (a == "--log-file") explicit_log_file = next();
        else if (a == "--verbose") g_config.verbose_logging = true;
        else if (a == "--no-verbose") g_config.verbose_logging = false;
        else if (a == "--headless") cfg.headless = true;
        else if (a == "--frames") g_opt_frames = atoi(next());
        else if (a == "--scale") {
            int n = atoi(next());
            cfg.width = 320 * n;
            cfg.height = 240 * n;
        }
        else if (a == "--screenshot-every") g_opt_screenshot_every = atoi(next());
        else if (a == "--screenshot-dir") g_opt_screenshot_dir = next();
        else if (a == "--gs-replay") replay = next();
        else if (a == "--vu-bench") vu_bench_file = next();
        else if (a == "--import-save") import_card = next();
        else if (a == "--save-edit") return save_edit(argc - i - 1, argv + i + 1);
        else if (a == "--repeat") repeat = atoi(next());
#ifndef _WIN32
        else if (a == "--list-pads") list_pads = true;
        else if (a == "--watch") watch_pads = atoi(next());
#endif
        else if (a == "--help" || a == "-h") {
#ifdef _WIN32
            printf("usage: %s [--data DIR] [--config eod.ini] [--map COURSE.eodmap] [--renderer d3d11|software] [--fullscreen|--windowed]\n"
                   "          [--scale N] [--log cats] [--log-file PATH] [--verbose] [--headless] [--frames N]\n"
                   "          [--screenshot-every N] [--screenshot-dir DIR] [--gs-replay FILE [--repeat N]]\n"
                   "          [--vu-bench FILE [--repeat N]] [--import-save PCSX2_CARD.ps2]\n"
                   "          [--save-edit SAVEFILE [money=N] [rep=A,B,POINTS] [option=value]...]\n"
                   "log categories: core kernel thread hw dma gs vif vu sif iop file pad mc snd game diag all\n",
                   argv[0]);
#else
            printf("usage: %s [--data DIR] [--config eod.ini] [--map COURSE.eodmap] [--renderer vulkan|software] [--fullscreen|--windowed]\n"
                   "          [--scale N] [--log cats] [--log-file PATH] [--verbose] [--headless] [--frames N]\n"
                   "          [--screenshot-every N] [--screenshot-dir DIR] [--gs-replay FILE [--repeat N]]\n"
                   "          [--vu-bench FILE [--repeat N]] [--import-save PCSX2_CARD.ps2]\n"
                   "          [--save-edit SAVEFILE [money=N] [rep=A,B,POINTS] [option=value]...]\n"
                   "       %s --list-pads [--watch SECONDS]   (controllers; no game data needed)\n"
                   "log categories: core kernel thread hw dma gs vif vu sif iop file pad mc snd game diag all\n",
                   argv[0], argv[0]);
#endif
            return 0;
        }
    }
    if (!map_path.empty()) {
        std::string error;
        if (!eod::vfs::mount_map(host_path(map_path), eod::vfs::Layer::EphemeralPie, error)) {
            std::fprintf(stderr, "Cannot load custom map: %s\n", error.c_str());
            return 2;
        }
    }
#ifdef EOD_R7_RELEASE
    // SDL must select a Vulkan-capable window even with an older renderer setting.
    g_config.renderer = "vulkan";
#ifdef EOD_PLUME
    g_config.native_renderer = true;
#else
    std::fprintf(stderr, "[native] Plume is required but was not compiled into this build\n");
    return 2;
#endif
#endif
    // EOD_SCREENSHOT_EVERY / EOD_SCREENSHOT_DIR: --screenshot-every / --screenshot-dir for scripted runs.
    if (const char *e = getenv("EOD_SCREENSHOT_EVERY"); e && !g_opt_screenshot_every) g_opt_screenshot_every = atoi(e);
    if (const char *e = getenv("EOD_SCREENSHOT_DIR"); e && *e) g_opt_screenshot_dir = e;
    frame_pacing::apply_config();
    if (frame_pacing::global_pacer().interpolation_enabled()) {
        const double hz = frame_pacing::global_pacer().target_fps();
        if (hz > 0.0)
            std::fprintf(stderr, "[pacing] decoupled presentation active: sim=60Hz target=%.0fHz\n", hz);
        else
            std::fprintf(stderr, "[pacing] decoupled presentation active: sim=60Hz target=uncapped\n");
    }
    std::string log_dir, crash_dir;
    resolve_diagnostics_dirs(dir_of(argv[0]), log_dir, crash_dir);
    if (explicit_log_file && *explicit_log_file) {
        log_set_file(explicit_log_file);
    } else {
        const char *disable_log = getenv("EOD_LOG_FILE_DISABLE");
        if (!disable_log || disable_log[0] != '1') {
            log_open_session(log_dir, 10);
        }
    }
    log_init(log_spec);
    if (g_config.verbose_logging) log_set_verbose(true);
    {
        CrashHandlerConfig ccfg;
        ccfg.crash_dir = crash_dir;
        ccfg.log_path = log_file_path();
        ccfg.app_version = EOD_VERSION;
        ccfg.max_dumps = 10;
        ccfg.ee_state_callback = dump_ee_state_to_file;
        crash_handler_init(ccfg);
        const auto vk_boot = vulkan_recovery::init_for_process(crash_dir, g_config.renderer);
        if (vk_boot.fell_back_to_d3d11) {
            g_config.renderer = vk_boot.effective_renderer;
        }
    }
    log_write_startup_header(g_config, EOD_VERSION, argv[0], config_path.c_str(),
                             data_dir.c_str(), crash_dir.c_str());
    if (!cfg.headless && !replay && !vu_bench_file && !import_card) {
        crash_reports::start(crash_dir, log_file_path(), config_path, EOD_VERSION, argv[0]);
        eod::updater::Config ucfg;
        ucfg.app_data_root = eod::appdata::canonical_app_data_root();
        ucfg.current_version = EOD_VERSION;
        ucfg.live_install_path = eod::updater::resolve_live_install_path(argv[0]);
        ucfg.check_timeout_ms = 5000;
        eod::updater::global_service().initialize(ucfg);
        eod::updater::global_service().start_async_check();
    }
    struct UpdaterShutdownGuard {
        ~UpdaterShutdownGuard() { eod::updater::global_service().shutdown(); }
    } updater_shutdown_guard;
#ifndef _WIN32
    if (list_pads || watch_pads > 0) return platform_list_pads(watch_pads);
#endif
#ifdef __APPLE__
    if (!replay && !vu_bench_file) {
        // Honor an explicit environment path before trying local disc discovery.
        if (data_dir.empty()) {
            const char *env_data = getenv("EOD_DATA");
            if (env_data && env_data[0]) data_dir = env_data;
        }
        bool headless = cfg.headless || (getenv("EOD_HEADLESS") && getenv("EOD_HEADLESS")[0] == '1');
        if (headless && data_dir.empty()) {
            for (const auto &candidate : {dir_of(argv[0]), std::string(".")}) {
                if (disc_check_folder(candidate, {ee_elf_size, ee_elf_crc32}).ok()) { data_dir = candidate; break; }
            }
        }
        // Missing disc or damaged built-in content: the in-game error screen (runtime/ui) with a
        // controller disc chooser replaces the Cocoa dialogs. Headless never opens UI, except the
        // developer capture EOD_SETUP_SCREEN_TEST="frames:screenshot.png" (simulated first run).
        const char *setup_test = getenv("EOD_SETUP_SCREEN_TEST");
        std::string problem;
        bool disc_problem = false;
        if (setup_test && *setup_test) {
            problem = "Eve of Destruction needs the files from your own copy: the North American version, 1.00. You do this once.";
            disc_problem = true;
        } else if (!mac_app_prepare(data_dir, config_path, headless, {ee_elf_size, ee_elf_crc32}, headless ? nullptr : &problem)) {
            if (problem.empty()) return 1;
            disc_problem = true;
        } else {
            apply_active_profile_if_unset(headless);
            if (!online_profile::selected_for_session() && !mac_app_select_mods(headless, headless ? nullptr : &problem)) {
                if (problem.empty()) return 1;
            }
        }
        if (!problem.empty()) {
            if (disc_problem) play_stats::count("boot:iso_missing");
            return run_setup_screen(cfg, config_path, problem, disc_problem, argv, setup_test);
        }
    }
#endif
    platform_configure_display(cfg); // Replay also needs startup aspect, without SDL/device initialization.
    if (replay) { int result = gs_replay(replay, repeat); gs_shutdown(); return result; }
    if (vu_bench_file) {
#ifdef EOD_R7_RELEASE
        fprintf(stderr, "--vu-bench requires the separate reference build\n");
        return 2;
#else
        vu_init();
        return vu_bench(vu_bench_file, repeat);
#endif
    }

#ifdef HAVE_SSE
    // The EE FPU flushes denormals to zero.
    _mm_setcsr(_mm_getcsr() | 0x8040);
#endif

#ifdef _WIN32
    const bool disc_headless = cfg.headless || (getenv("EOD_HEADLESS") && getenv("EOD_HEADLESS")[0] == '1');
    std::string disc_problem;
    if (!windows_prepare_disc(data_dir, dir_of(argv[0]), disc_headless, kDisc, &disc_problem)) {
        if (disc_problem.empty()) return 1;
        play_stats::count("boot:iso_missing");
        return run_setup_screen(cfg, config_path, disc_problem, true, argv, getenv("EOD_SETUP_SCREEN_TEST"));
    }
    if (data_dir != g_config.data_dir) {
        g_config.data_dir = data_dir;
        if (!config_save(config_path)) std::fprintf(stderr, "Could not save the selected disc location.\n");
    }
    apply_active_profile_if_unset(disc_headless);
#elif !defined(__APPLE__)
    const bool disc_headless = cfg.headless || (getenv("EOD_HEADLESS") && getenv("EOD_HEADLESS")[0] == '1');
    apply_active_profile_if_unset(disc_headless);
#endif
    // locate the game data
    std::vector<std::string> roots;
    if (!data_dir.empty()) roots.push_back(data_dir);
    roots.push_back(dir_of(argv[0]));
    roots.push_back(".");
    std::vector<uint8_t> elf;
    std::string root;
    for (auto &r : roots) {
        char path[1024];
        if (platform_find_file(r.c_str(), "SLUS_209.10", path, sizeof path) && read_file(path, elf)) {
            root = r;
            break;
        }
    }
    if (root.empty()) {
        fatal("Could not find SLUS_209.10. Copy the contents of the game disc next to the executable "
              "or pass --data <disc directory>.");
    }
    uint32_t crc = crc32_buf(elf.data(), elf.size());
    if (elf.size() != ee_elf_size || crc != ee_elf_crc32)
        fatal("SLUS_209.10 does not match the executable this port was built from "
              "(crc %08x, expected %08x). Only the NTSC-U v1.00 release is supported.",
              crc, ee_elf_crc32);
    g_game_root = root;
    eod::vfs::global_vfs().mount(eod::vfs::Layer::RetailBase, root, "retail_base");
    play_stats::count("boot:ok");
    eod::updater::global_service().mark_boot_ok();
    crash_flight_record(FlightEventKind::General, 1, "boot:ok");
    // Online paint is checked against the car files in every lobby, not only once a Paint Shop has opened.
    paint_studio::Studio::instance().set_game_data_root(root);
    paint_studio::Studio::instance().set_parallel([](size_t count, const std::function<void(size_t)> &body) {
        const auto run = [&](size_t begin, size_t end) { for (size_t n = begin; n < end; ++n) body(n); };
        if (auto *jobs = eod::engine::jobs()) jobs->parallel_for(count, 1, run);
        else run(0, count);
    });
    LOG(LOG_CORE, "game root: %s", root.c_str());
    if (import_card) {  // copy this game's saves from a PCSX2 memory card into port 0's folder
        std::vector<Ps2McSave> saves;
        std::string err;
        if (!ps2mc_read_saves(import_card, "BASLUS-20910", saves, err)) fatal("%s", err.c_str());
        std::string dir = mc_port_dir(0);
        int n = ps2mc_write_saves(dir, saves, err);
        for (const Ps2McSave &s : saves) printf("imported %s (%zu files) into %s\n", s.dir.c_str(), s.files.size(), dir.c_str());
        if (saves.empty()) printf("no Eve of Destruction saves on %s\n", import_card);
        if (n < (int)saves.size()) fatal("%s", err.c_str());
        return 0;
    }

    open_local_mods(cfg.headless);
    uint32_t entry = 0;
    {
        EOD_ZONE_SCOPED_N("eod.boot_init");
        if (!platform_init(cfg)) fatal("platform initialisation failed");
        // Window is up: engine services start and check/cook game files on worker threads.
        eod::engine::boot({host_path(g_game_root), host_path(eod::platform::app_data_dir()),
                           [](const char *msg) { LOG(LOG_CORE, "%s", msg); }});
        platform_thread_fast();  // the EE runs on this thread
        EOD_THREAD_NAME("EE");
        mem_init();
        cpu_init();
        hw_init();
        vu_init();
        vif_init();
        ipu_init();
        gs_init();
#ifdef EOD_R7_RELEASE
        if (!native::prepare()) {
            std::fprintf(stderr, "[native] Plume is required but could not initialize on the active Vulkan device\n");
            app_exit(2);
        }
#endif
        sif_init();
        kernel_init(argc, argv);
        entry = load_elf(elf);
        eod_profile::mark_boot_init_done();
    }
    LOG(LOG_CORE, "starting at %08x", entry);
#ifndef _WIN32
    void debug_watch_init();
    debug_watch_init();
#endif
    g_game_started = true;
    game_patches_init(g_config);
    kernel_run(entry);
    game_patches_shutdown();
    app_exit(0);
}
