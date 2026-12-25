// observability_test.cpp - automated tests for Phase 0:
//   0.1 Default persistent session logging, rotation, timestamps, thread safety, startup header
//   0.2 Automatic crash dumps (.dmp on Windows + .txt report with backtrace & EE state) via real subprocess crashes
//   0.3 Verbose mode persistence (eod.ini), env override (EOD_VERBOSE), and live runtime toggling
#include "../runtime/core/host_file.h"
#include "core/config.h"
#include "core/crash_handler.h"
#include "core/log.h"
#include "../src/crash_report_upload.h"
#include "../src/play_stats.h"

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shellapi.h>
#else
#include <sys/wait.h>
#include <unistd.h>
#endif

// Stub required by log.cpp::fatal() when linking without platform_*.cpp.
void platform_fatal_message(const char *) {}

namespace fs = std::filesystem;

static int g_failures = 0;
#define CHECK(cond)                                                                         \
    do {                                                                                    \
        if (!(cond)) {                                                                      \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);            \
            ++g_failures;                                                                   \
        }                                                                                   \
    } while (0)

static std::string read_all(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// Nothing that names a player, a computer or a lobby leaves in a crash report; what explains the crash stays.
static void test_personal_data_removed() {
    const std::string out = crash_reports::without_personal_data(
        "SessionLog: /Users/jsmith/Library/x.log\nMinidump: C:\\Users\\John Smith\\AppData\\eod.dmp\nC:/Users/jsmith/eod\n"
        "peer 203.0.113.77:27015 via 2001:db8:0:1:2:3:4:5 and fe80::1c2a\nJoining Garage Code K7QD2\nlobby_name=x code=ZZ9QX token: abc.def-123\n"
        "driver=\"Speedy Pete\" car=\"Hearse\" laps=3\n[chat] Speedy: meet me at 5\nmail bob@example.org\n"
        "Smithy-PC joined, SPEEDKING won\n[2026-12-25 16:30:59] [core] ok\n#01 eod.exe+0x1234\n5 eod 0x01 _ZN8netplay7Session4tickEv + 12\n",
        {"Smithy-PC", "SpeedKing", "", "a.b"});
    for (const char *gone : {"jsmith", "John Smith", "203.0.113", "2001:db8", "1c2a", "K7QD2", "ZZ9QX", "abc.def", "Pete", "meet me", "bob@", "Smithy", "SPEEDKING"}) {
        if (out.find(gone) != out.npos) { std::fprintf(stderr, "still there: %s\n%s\n", gone, out.c_str()); ++g_failures; }
    }
    for (const char *kept : {"Library/x.log", "AppData\\eod.dmp", "car=\"Hearse\" laps=3", "[2026-12-25 16:30:59]", "eod.exe+0x1234", "_ZN8netplay7Session4tickEv + 12"}) {
        if (out.find(kept) == out.npos) { std::fprintf(stderr, "lost: %s\n%s\n", kept, out.c_str()); ++g_failures; }
    }
}

// Play statistics: no file and no row before a yes, only plain words in a row, each part once, all gone after a no.
static void test_play_stats() {
    const fs::path file = fs::temp_directory_path() / "eod_play_stats_test.json";
    std::error_code ec;
    fs::remove(file, ec);
    const std::string path = file.string(), day = "2026-12-25", later = "2026-12-26";
    play_stats::Book book;
    book.open(path, false);
    book.add(day, "race:solo", 1);
    book.save();
    CHECK(book.next(day).empty() && !fs::exists(file));

    book.open(path, true);
    book.about({{"version", "1.2"}, {"os", "windows"}, {"gpu", play_stats::gpu_name("NVIDIA GeForce RTX 3060 | 10DE 0x1234 | driver x")}, {"screen", play_stats::screen_class(1920, 1080)}, {"nickname", "Speedy Pete"}});
    for (const char *k : {"track:Anoka", "mode:No-Rules Race", "car:Hearse"}) book.add(day, k, 2);
    for (const char *k : {"track:C:\\Users\\pete", "chat:hi@example.org", "Pete", "track:one\ntwo", "car:a name that is far too long to be one of the game", "x:\"quoted\""}) book.add(day, k, 1);
    book.state(day, {{"eves", 12}, {"has:Hearse", 1}, {"mail:a@b.c", 1}});
    const std::string row = book.next(day);
    for (const char *kept : {"\"track:Anoka\":2", "\"mode:No-Rules Race\":2", "\"eves\":12", "\"day\":\"2026-12-25\"", "\"part\":1", "NVIDIA GeForce RTX 3060\"", "1080p"}) CHECK(row.find(kept) != row.npos);
    for (const char *gone : {"Users", "example", "Pete", "two", "far too", "quoted", "a@b", "nickname", "driver"}) CHECK(row.find(gone) == row.npos);
    CHECK(row.size() < 600);
    // Nobody answered: the same part again, also after a restart; what comes later is the next part.
    book.answered(false);
    book.add(day, "race:solo", 1);
    book.save();
    play_stats::Book again;
    again.open(path, true);
    CHECK(again.next(later) == row);
    again.answered(true);
    const std::string second = again.next(later);
    CHECK(second.find("\"part\":2") != second.npos && second.find("Anoka") == second.npos && second.find("race:solo") != second.npos);
    again.answered(true);
    CHECK(again.next(later).empty());
    // Whatever a message of a failed join holds, only a fixed word leaves.
    CHECK(play_stats::join_reason("The host has a different game version. Host runs 1.1") == "version");
    CHECK(play_stats::join_reason("Lobby not found. Check the Garage Code, then try again.") == "not found");
    CHECK(play_stats::join_reason("Pete's secret lobby") == "other");
    again.open(path, false);
    CHECK(!fs::exists(file) && again.next(later).empty());
}

static void fake_ee_state_dump(FILE *out) {
    std::fprintf(out, "  zero=0000000000000000 ra=0000000000123456 sp=0000000001ffff00\n");
}

static int run_crash_child(const std::string &mode, const std::string &crash_dir, const std::string &log_path) {
    log_set_file(log_path.c_str());
    log_init(nullptr);
    log_write(LOG_CORE, "child process starting crash mode=%s", mode.c_str());

    CrashHandlerConfig ccfg;
    ccfg.crash_dir = crash_dir;
    ccfg.log_path = log_path;
    ccfg.app_version = "1.1.3-test";
    ccfg.max_dumps = 10;
    ccfg.ee_state_callback = fake_ee_state_dump;
    crash_handler_init(ccfg);

    if (mode == "seh") {
        volatile int *p = nullptr;
        *p = 0xDEADBEEF;
        return 0;
    }
    if (mode == "abort") {
        std::abort();
    }
    if (mode == "terminate") {
        std::terminate();
    }
    return 0;
}

static int spawn_self(const char *exe, const char *flag, const std::string &crash_dir, const std::string &log_path) {
#ifdef _WIN32
    std::string cmd = "\"";
    cmd += exe;
    cmd += "\" ";
    cmd += flag;
    cmd += " \"";
    cmd += crash_dir;
    cmd += "\" \"";
    cmd += log_path;
    cmd += "\"";

    std::wstring wcmd;
    int len = MultiByteToWideChar(CP_UTF8, 0, cmd.c_str(), -1, nullptr, 0);
    wcmd.resize((size_t)len);
    MultiByteToWideChar(CP_UTF8, 0, cmd.c_str(), -1, wcmd.data(), len);

    STARTUPINFOW si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(nullptr, wcmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        return -1;
    }
    const DWORD wait_rc = WaitForSingleObject(pi.hProcess, 15000);
    DWORD exit_code = 0;
    if (wait_rc == WAIT_OBJECT_0) {
        GetExitCodeProcess(pi.hProcess, &exit_code);
    } else {
        TerminateProcess(pi.hProcess, 99);
        exit_code = 99;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return (int)exit_code;
#else
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        execl(exe, exe, flag, crash_dir.c_str(), log_path.c_str(), (char *)nullptr);
        _exit(127);
    }
    int status = 0;
    if (waitpid(pid, &status, 0) < 0) return -1;
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    if (WIFSIGNALED(status)) return 128 + WTERMSIG(status);
    return -1;
#endif
}

static std::vector<fs::path> list_ext(const fs::path &dir, const std::string &ext) {
    std::vector<fs::path> out;
    std::error_code ec;
    for (const auto &e : fs::directory_iterator(dir, ec)) {
        if (e.is_regular_file(ec) && host_path_utf8(e.path().extension()) == ext) {
            out.push_back(e.path());
        }
    }
    return out;
}

static void test_persistent_logging_and_rotation(const fs::path &root) {
    const fs::path log_dir = root / "logs";

    // Edge case: empty path returns empty cleanly.
    CHECK(log_open_session("", 3).empty());

    // Open 5 sessions with max_files = 3 -> rotation keeps at most 3 logs.
    std::string last_path;
    for (int i = 0; i < 5; ++i) {
        last_path = log_open_session(host_path_utf8(log_dir), 3);
        CHECK(!last_path.empty());
        log_init(nullptr);
        log_write(LOG_CORE, "session #%d started", i);
        if (i < 4) log_close();
    }
    const auto logs = list_ext(log_dir, ".log");
    CHECK(logs.size() == 3);
    CHECK(log_file_path() == last_path);
    CHECK(!log_dir_path().empty());

    // Startup header with config, env, and mods.
    Config cfg;
    cfg.renderer = "vulkan";
    cfg.width = 1920;
    cfg.height = 1080;
    cfg.mods.push_back({"TestModA", true});
    cfg.mods.push_back({"TestModB", false});
    log_write_startup_header(cfg, "1.1.3-test", "eod.exe", "eod.ini", "C:/disc", host_path_utf8(root / "crashes").c_str());

    // Thread-safe concurrent writes: 4 threads x 50 messages = 200 messages.
    std::vector<std::thread> workers;
    for (int t = 0; t < 4; ++t) {
        workers.emplace_back([t] {
            for (int k = 0; k < 50; ++k) {
                log_write(LOG_CORE, "thread_msg t=%d k=%d", t, k);
            }
        });
    }
    for (auto &w : workers) w.join();

    log_close();

    const std::string content = read_all(host_path(last_path));
    CHECK(content.find("Test Drive: Eve of Destruction Recomp v1.1.3-test") != std::string::npos);
    CHECK(content.find("Video: renderer=vulkan") != std::string::npos);
    CHECK(content.find("1920x1080") != std::string::npos);
    CHECK(content.find("Mods: TestModA=on, TestModB=off") != std::string::npos);
    // Structured timestamp format check: [YYYY-MM-DD HH:MM:SS.mmm]
    CHECK(content.find("[20") != std::string::npos);
    CHECK(content.find("[core] session #4 started") != std::string::npos);

    int found_thread_msgs = 0;
    for (int t = 0; t < 4; ++t) {
        for (int k = 0; k < 50; ++k) {
            char needle[64];
            std::snprintf(needle, sizeof needle, "thread_msg t=%d k=%d", t, k);
            if (content.find(needle) != std::string::npos) ++found_thread_msgs;
        }
    }
    CHECK(found_thread_msgs == 200);
}

static void test_verbose_mode(const fs::path &root) {
    // 1. Persistence in eod.ini
    const fs::path ini = root / "verbose_test.ini";
    Config save_cfg;
    save_cfg.verbose_logging = true;
    CHECK(config_save(host_path_utf8(ini), save_cfg));

    Config loaded;
    CHECK(config_load(host_path_utf8(ini), loaded));
    CHECK(loaded.verbose_logging == true);

    save_cfg.verbose_logging = false;
    CHECK(config_save(host_path_utf8(ini), save_cfg));
    Config loaded_off;
    CHECK(config_load(host_path_utf8(ini), loaded_off));
    CHECK(loaded_off.verbose_logging == false);

    // 2. The settings file is the only source: EOD_VERBOSE=1 stopped overriding it on 2026-12-13
#ifdef _WIN32
    _putenv_s("EOD_VERBOSE", "1");
#else
    setenv("EOD_VERBOSE", "1", 1);
#endif
    Config env_cfg;
    CHECK(config_load(host_path_utf8(ini), env_cfg));
    CHECK(env_cfg.verbose_logging == false);
#ifdef _WIN32
    _putenv_s("EOD_VERBOSE", "");
#else
    unsetenv("EOD_VERBOSE");
#endif

    // 3. Live runtime toggle changes active verbosity and restores baseline on OFF
    const fs::path vlog = root / "verbose_runtime.log";
    log_set_file(host_path_utf8(vlog).c_str());
    log_init(nullptr);
    log_set_verbose(false);
    CHECK(!log_is_verbose());
    CHECK(!g_log_enabled[LOG_DIAG]);
    CHECK(!g_log_enabled[LOG_GS]);

    LOG_V("marker_before_verbose_off");
    log_set_verbose(true);
    CHECK(log_is_verbose());
    CHECK(g_log_enabled[LOG_DIAG]);
    CHECK(g_log_enabled[LOG_GS]);
    LOG_V("marker_during_verbose_on");
    log_frame(1);
    log_frame(301);

    log_set_verbose(false);
    CHECK(!log_is_verbose());
    CHECK(!g_log_enabled[LOG_DIAG]);
    CHECK(!g_log_enabled[LOG_GS]);
    LOG_V("marker_after_verbose_off");

    log_close();

    const std::string content = read_all(vlog);
    CHECK(content.find("marker_before_verbose_off") == std::string::npos);
    CHECK(content.find("verbose logging enabled") != std::string::npos);
    CHECK(content.find("marker_during_verbose_on") != std::string::npos);
    CHECK(content.find("frame=301") != std::string::npos);
    CHECK(content.find("verbose logging disabled") != std::string::npos);
    CHECK(content.find("marker_after_verbose_off") == std::string::npos);
}

static void test_crash_dump_mode(const char *exe, const fs::path &root, const char *mode_name,
                                 const char *flag, const char *expected_text) {
    const fs::path crash_dir = root / (std::string("crash_") + mode_name);
    const fs::path log_path = root / (std::string("crash_") + mode_name + ".log");
    fs::create_directories(crash_dir);

    const int rc = spawn_self(exe, flag, host_path_utf8(crash_dir), host_path_utf8(log_path));
    CHECK(rc != 0);

    const auto txts = list_ext(crash_dir, ".txt");
    CHECK(txts.size() == 1);
    if (!txts.empty()) {
        const std::string report = read_all(txts[0]);
        CHECK(report.find("Test Drive: Eve of Destruction Recomp Crash Report") != std::string::npos);
        CHECK(report.find("1.1.3-test") != std::string::npos);
        CHECK(report.find(expected_text) != std::string::npos);
        CHECK(report.find("Native Stack Backtrace") != std::string::npos);
        CHECK(report.find("EE CPU State") != std::string::npos);
        CHECK(report.find("ra=0000000000123456") != std::string::npos);
        CHECK(report.find(host_path_utf8(log_path.filename())) != std::string::npos);
#ifdef _WIN32
        CHECK(report.find("FaultAddress:  0x0000000000000000") == std::string::npos);
#endif
    }

#ifdef _WIN32
    const auto dmps = list_ext(crash_dir, ".dmp");
    CHECK(dmps.size() == 1);
    if (!dmps.empty()) {
        std::error_code ec;
        const auto sz = fs::file_size(dmps[0], ec);
        CHECK(!ec && sz > 1024);
        std::ifstream f(dmps[0], std::ios::binary);
        char magic[4] = {};
        f.read(magic, 4);
        CHECK(std::memcmp(magic, "MDMP", 4) == 0);
    }
#endif
}

static void test_crash_rotation(const fs::path &root) {
    const fs::path crash_dir = root / "crash_rotate";
    fs::create_directories(crash_dir);
    for (int i = 0; i < 5; ++i) {
        char name[64];
        std::snprintf(name, sizeof name, "crash_2026010%d_120000_100.txt", i + 1);
        std::ofstream(crash_dir / name) << "old report " << i;
        std::snprintf(name, sizeof name, "crash_2026010%d_120000_100.dmp", i + 1);
        std::ofstream(crash_dir / name) << "old dump " << i;
    }
    CrashHandlerConfig ccfg;
    ccfg.crash_dir = host_path_utf8(crash_dir);
    ccfg.max_dumps = 2;
    crash_handler_init(ccfg);
    crash_handler_shutdown();

    CHECK(list_ext(crash_dir, ".txt").size() == 2);
    CHECK(list_ext(crash_dir, ".dmp").size() == 2);
}

static void test_unicode_and_invalid_utf8(const char *exe, const fs::path &root) {
    // 1. Malformed UTF-8 must fail gracefully without throwing an uncaught exception.
    const std::string bad_utf8 = "bad_\xFF\xFE_path";
    CHECK(log_open_session(bad_utf8, 3).empty());
    {
        CrashHandlerConfig ccfg;
        ccfg.crash_dir = bad_utf8;
        ccfg.max_dumps = 2;
        crash_handler_init(ccfg);
        crash_handler_shutdown();
    }

    // 2. Non-ASCII Unicode path: "café_テスト" for both persistent logging and SEH crash dump.
    const fs::path uni_root = root / host_path("uni_caf\xC3\xA9_\xE3\x83\x86\xE3\x82\xB9\xE3\x83\x88");
    const fs::path uni_logs = uni_root / "logs";
    const std::string lp = log_open_session(host_path_utf8(uni_logs), 3);
    CHECK(!lp.empty());
    log_write(LOG_CORE, "unicode_log_marker");
    log_close();
    CHECK(read_all(host_path(lp)).find("unicode_log_marker") != std::string::npos);

#ifdef _WIN32
    test_crash_dump_mode(exe, uni_root, "seh_unicode", "--trigger-seh-crash", "EXCEPTION_ACCESS_VIOLATION");
#else
    test_crash_dump_mode(exe, uni_root, "seh_unicode", "--trigger-seh-crash", "SIGSEGV");
#endif
}

int main(int argc, char **argv) {
    std::vector<std::string> utf8_args;
#ifdef _WIN32
    {
        int wargc = 0;
        if (LPWSTR *wargv = CommandLineToArgvW(GetCommandLineW(), &wargc)) {
            for (int i = 0; i < wargc; ++i) {
                utf8_args.push_back(host_path_utf8(fs::path(wargv[i])));
            }
            LocalFree(wargv);
        }
    }
#endif
    if (utf8_args.empty()) {
        for (int i = 0; i < argc; ++i) utf8_args.emplace_back(argv[i]);
    }
    if (utf8_args.size() == 4) {
        if (utf8_args[1] == "--trigger-seh-crash")
            return run_crash_child("seh", utf8_args[2], utf8_args[3]);
        if (utf8_args[1] == "--trigger-abort-crash")
            return run_crash_child("abort", utf8_args[2], utf8_args[3]);
        if (utf8_args[1] == "--trigger-terminate-crash")
            return run_crash_child("terminate", utf8_args[2], utf8_args[3]);
    }

    const fs::path root = fs::temp_directory_path() / "eod_observability_test";
    std::error_code ec;
    fs::remove_all(root, ec);
    fs::create_directories(root, ec);

    test_persistent_logging_and_rotation(root);
    test_verbose_mode(root);
    test_crash_rotation(root);
    test_play_stats();
    test_personal_data_removed();
#ifdef _WIN32
    test_crash_dump_mode(utf8_args[0].c_str(), root, "seh", "--trigger-seh-crash", "EXCEPTION_ACCESS_VIOLATION");
#else
    test_crash_dump_mode(utf8_args[0].c_str(), root, "seh", "--trigger-seh-crash", "SIGSEGV");
#endif
    test_crash_dump_mode(utf8_args[0].c_str(), root, "abort", "--trigger-abort-crash", "Fatal signal");
    test_crash_dump_mode(utf8_args[0].c_str(), root, "terminate", "--trigger-terminate-crash", "std::terminate");
    test_unicode_and_invalid_utf8(utf8_args[0].c_str(), root);

    fs::remove_all(root, ec);

    if (g_failures) {
        std::fprintf(stderr, "observability_test: %d failure(s)\n", g_failures);
        return 1;
    }
    std::printf("observability_test: all checks passed\n");
    return 0;
}
