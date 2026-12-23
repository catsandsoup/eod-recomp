// mcp_server.cpp - `eod_kit_cli mcp`: Model Context Protocol server (JSON-RPC 2.0, one message per line on stdio) for
// building, packaging and test-flying mods and online play with the real game.
//  - A "flight" is one running copy of the game with its own profile folder (settings, saves, liveries, mods), its own
//    live-link port and no contact with the internet relay or LAN unless asked. The user's profile is never opened.
//  - Inputs go through virtual controllers (EOD_VIRTUAL_PADS), the same path as a real pad. With ai_drives (default)
//    every player seat is raced by the event's own AI driver.
//  - Every flight is stopped when the server's input closes.
#include "mcp_server.h"

#include "../../runtime/core/host_file.h"
#include "../editor/third_party/nlohmann/json.hpp"
#include "cooker/cooker.h"
#include "cooker/nascar_track.h"
#include "cooker/surface_check.h"
#include "core/jobs.h"
#include "mods/mod_package.h"
#include "paint_png.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <regex>
#include <stdexcept>
#include <thread>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#else
#include <arpa/inet.h>
#include <csignal>
#include <fcntl.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif

namespace {
namespace fs = std::filesystem;
using Json = nlohmann::ordered_json;
using Clock = std::chrono::steady_clock;
using Env = std::map<std::string, std::string>;

[[noreturn]] void fail(const std::string &why) { throw std::runtime_error(why); }
void sleep_ms(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
double seconds_since(Clock::time_point t) { return std::chrono::duration<double>(Clock::now() - t).count(); }

// ---------------------------------------------------------------- one child process
class Process {
public:
    ~Process() { stop(); }
    bool start(const fs::path &exe, const Env &env, const fs::path &log) {
#ifdef _WIN32
        std::map<std::wstring, std::wstring> all;
        if (wchar_t *block = GetEnvironmentStringsW()) {
            for (const wchar_t *p = block; *p; p += wcslen(p) + 1) {
                const std::wstring kv = p;
                if (const size_t eq = kv.find(L'=', 1); eq != std::wstring::npos) all[kv.substr(0, eq)] = kv.substr(eq + 1);
            }
            FreeEnvironmentStringsW(block);
        }
        for (const auto &[k, v] : env) all[host_path(k).wstring()] = host_path(v).wstring();
        std::wstring block;
        for (const auto &[k, v] : all) { block += k + L"=" + v; block.push_back(0); }
        block.push_back(0);
        SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, TRUE};
        HANDLE out = CreateFileW(log.c_str(), GENERIC_WRITE, FILE_SHARE_READ, &sa, CREATE_ALWAYS, 0, nullptr);
        STARTUPINFOW si{};
        si.cb = sizeof si;
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdOutput = si.hStdError = out;
        PROCESS_INFORMATION pi{};
        std::wstring cmd = L"\"" + exe.wstring() + L"\"";
        const bool ok = CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, TRUE, CREATE_UNICODE_ENVIRONMENT, block.data(),
                                       exe.parent_path().c_str(), &si, &pi);
        if (out != INVALID_HANDLE_VALUE) CloseHandle(out);
        if (!ok) return false;
        CloseHandle(pi.hThread);
        handle_ = pi.hProcess;
        return true;
#else
        std::map<std::string, std::string> all;
        for (char **e = environ; *e; ++e) {
            const std::string kv = *e;
            const size_t eq = kv.find('=');
            if (eq != std::string::npos && !kv.starts_with("EOD_")) all[kv.substr(0, eq)] = kv.substr(eq + 1);
        }
        for (const auto &[k, v] : env) all[k] = v;
        std::vector<std::string> text;
        for (const auto &[k, v] : all) text.push_back(k + "=" + v);
        std::vector<char *> envp;
        for (auto &t : text) envp.push_back(t.data());
        envp.push_back(nullptr);
        std::string path = exe.string();
        char *argv[] = {path.data(), nullptr};
        posix_spawn_file_actions_t io;
        posix_spawn_file_actions_init(&io);
        posix_spawn_file_actions_addopen(&io, 0, "/dev/null", O_RDONLY, 0);
        posix_spawn_file_actions_addopen(&io, 1, log.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
        posix_spawn_file_actions_adddup2(&io, 1, 2);
        const int rc = posix_spawn(&pid_, path.c_str(), &io, nullptr, argv, envp.data());
        posix_spawn_file_actions_destroy(&io);
        if (rc) pid_ = -1;
        return rc == 0;
#endif
    }
    bool alive() {
#ifdef _WIN32
        if (!handle_) return false;
        DWORD code = 0;
        if (WaitForSingleObject(handle_, 0) == WAIT_TIMEOUT) return true;
        GetExitCodeProcess(handle_, &code);
        exit_ = int(code);
        CloseHandle(handle_);
        handle_ = nullptr;
        return false;
#else
        if (pid_ <= 0) return false;
        int st = 0;
        if (waitpid(pid_, &st, WNOHANG) != pid_) return true;
        exit_ = WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
        pid_ = -1;
        return false;
#endif
    }
    void stop() {
        for (int i = 0; i < 60 && alive(); ++i) {
#ifdef _WIN32
            if (i == 0) TerminateProcess(handle_, 0);
#else
            kill(pid_, i < 40 ? SIGTERM : SIGKILL);
#endif
            sleep_ms(50);
        }
    }
    int exit_code() const { return exit_; }

private:
#ifdef _WIN32
    HANDLE handle_ = nullptr;
#else
    pid_t pid_ = -1;
#endif
    int exit_ = -1;
};

// ---------------------------------------------------------------- live link client (src/live_link.cpp framing)
#ifdef _WIN32
using Sock = SOCKET;
void close_sock(Sock s) { closesocket(s); }
#else
using Sock = int;
constexpr Sock INVALID_SOCKET = -1;
void close_sock(Sock s) { ::close(s); }
#endif

class Link {
public:
    explicit Link(uint16_t port) : port_(port) {}
    ~Link() { drop(); }
    Json call(Json req) {
        std::string body = req.dump(), head(4, 0);
        for (int i = 0; i < 4; ++i) head[size_t(i)] = char(body.size() >> (8 * i));
        for (int attempt = 0; attempt < 2; ++attempt) {
            if (s_ == INVALID_SOCKET && !open()) break;
            char len[4];
            if (send_all(head + body) && recv_all(len, 4)) {
                uint32_t n = 0;
                for (int i = 0; i < 4; ++i) n |= uint32_t(uint8_t(len[i])) << (8 * i);
                std::string text(std::min(n, 64u << 20), 0);
                if (recv_all(text.data(), text.size())) {
                    Json r = Json::parse(text, nullptr, false);
                    if (!r.is_discarded()) return r;
                }
            }
            drop();
        }
        return {{"ok", false}, {"error", "the game did not answer on its live port"}};
    }

private:
    bool open() {
        s_ = ::socket(AF_INET, SOCK_STREAM, 0);
        if (s_ == INVALID_SOCKET) return false;
#ifdef _WIN32
        DWORD t = 10000;
#else
        timeval t{10, 0};
#endif
        setsockopt(s_, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char *>(&t), sizeof t);
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = htons(port_);
        a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        if (::connect(s_, reinterpret_cast<sockaddr *>(&a), sizeof a) == 0) return true;
        drop();
        return false;
    }
    bool send_all(const std::string &b) {
        for (size_t at = 0; at < b.size();) {
            const auto n = ::send(s_, b.data() + at, int(b.size() - at), 0);
            if (n <= 0) return false;
            at += size_t(n);
        }
        return true;
    }
    bool recv_all(char *p, size_t n) {
        while (n) {
            const auto got = ::recv(s_, p, int(std::min<size_t>(n, 1u << 20)), 0);
            if (got <= 0) return false;
            p += got;
            n -= size_t(got);
        }
        return true;
    }
    void drop() {
        if (s_ != INVALID_SOCKET) close_sock(s_);
        s_ = INVALID_SOCKET;
    }
    uint16_t port_;
    Sock s_ = INVALID_SOCKET;
};

// ---------------------------------------------------------------- flights
struct Flight {
    fs::path dir;
    uint16_t port = 0;
    Process game;
    std::unique_ptr<Link> link;
    fs::path log() const { return dir / "game.log"; }
};

std::map<std::string, std::unique_ptr<Flight>> g_flights;
fs::path g_self;

std::string env_or(const char *name, const std::string &other) {
    const char *v = std::getenv(name);
    return v && *v ? v : other;
}
fs::path workspace() { return host_path(env_or("EOD_KIT_WORKSPACE", host_path_utf8(fs::temp_directory_path() / "eod-test-flights"))); }
fs::path game_exe() {
#ifdef _WIN32
    const char *name = "eod.exe";
#else
    const char *name = "eod";
#endif
    return host_path(env_or("EOD_GAME_EXECUTABLE", host_path_utf8(g_self.parent_path().parent_path().parent_path() / name)));
}
fs::path disc() {
    const std::string home = env_or("HOME", "");
    const std::string d = env_or("EOD_DISC", home.empty() ? "" : home + "/Library/Application Support/TDEODRecomp/disc");
    if (d.empty() || !fs::is_directory(host_path(d) / "DATA")) fail("EOD_DISC is not a folder with the game's DATA");
    return host_path(d);
}
bool safe_name(const std::string &n) {
    return !n.empty() && n.size() <= 40 && std::all_of(n.begin(), n.end(), [](unsigned char c) { return std::isalnum(c) || c == '-' || c == '_'; });
}
template <class T> T arg(const Json &a, const char *key, T other) {
    const auto it = a.find(key);
    if (it == a.end() || it->is_null()) return other;
    try { return it->get<T>(); } catch (const std::exception &) { fail(std::string(key) + " has the wrong type"); }
}
Flight &flight(const Json &a, bool must_run = true) {
    const auto it = g_flights.find(arg<std::string>(a, "flight", "main"));
    if (it == g_flights.end()) fail("no such flight; start one with flight_start");
    if (must_run && !it->second->game.alive())
        fail("the game has closed (exit code " + std::to_string(it->second->game.exit_code()) + "); see flight_log");
    return *it->second;
}
Json ask(Flight &f, Json req) {
    Json r = f.link->call(std::move(req));
    if (!r.value("ok", false)) fail(r.value("error", "the game refused the request"));
    return r;
}
std::vector<std::string> log_lines(const Flight &f, const std::string &pattern, size_t last) {
    const std::regex rx(pattern, std::regex::icase | std::regex::ECMAScript);
    std::ifstream in(f.log());
    std::vector<std::string> out;
    for (std::string l; std::getline(in, l);) if (std::regex_search(l, rx)) out.push_back(l.substr(0, 400));
    if (out.size() > last) out.erase(out.begin(), out.end() - std::ptrdiff_t(last));
    return out;
}
constexpr const char *kBad = "FATAL|unmapped|signal [0-9]+ -|Can't load|not found \\(is the game|\\[SESSION\\] (no|unknown)";

Json ui(Flight &f) {
    const Json r = ask(f, {{"cmd", "ui.tree"}});
    Json out = {{"screen", r.value("screen", "")}, {"widgets", Json::array()}};
    for (const auto &w : r["widgets"]) {
        std::string t = w.value("id", "") + " | " + w.value("label", "");
        if (w.value("selected", false)) { t += " | SELECTED"; out["selected"] = w.value("id", ""); }
        if (!w.value("enabled", true)) t += " | disabled";
        out["widgets"].push_back(t);
    }
    return out;
}

// The game prepares the disc's assets once per profile. Copies share the result through hard links: the game only ever
// replaces these files, never writes into them, so a flight cannot change the installed game's set.
void share_prepared_assets(const fs::path &from, const fs::path &to) {
    std::error_code ec;
    if (!eod::cooker::manifest_is_current(from) || eod::cooker::manifest_is_current(to)) return;
    const fs::path part = to.parent_path() / (to.filename().string() + ".part");
    fs::remove_all(part, ec);
    fs::create_directories(part, ec);
    fs::copy(from, part, fs::copy_options::recursive | fs::copy_options::create_hard_links, ec);
    if (ec) { fs::remove_all(part, ec); return; }
    fs::remove_all(to, ec);
    fs::rename(part, to, ec);
}

Json flight_start(const Json &a) {
    const std::string name = arg<std::string>(a, "flight", "main");
    if (!safe_name(name)) fail("flight: letters, digits, - and _ only");
    if (auto it = g_flights.find(name); it != g_flights.end()) {
        if (it->second->game.alive()) fail("that flight is already running; flight_stop it first");
        g_flights.erase(it);
    }
    if (!fs::is_regular_file(game_exe())) fail("game executable not found: " + host_path_utf8(game_exe()));
    auto f = std::make_unique<Flight>();
    f->dir = workspace() / name;
    if (arg(a, "fresh_profile", true)) for (const char *d : {"mods", "saves", "liveries", "memcard", "cooked_mods"}) fs::remove_all(f->dir / d);
    fs::create_directories(f->dir / "mods");
    fs::create_directories(f->dir / "shots");
    if (std::error_code ec; fs::is_symlink(f->dir / "cooked", ec)) fs::remove(f->dir / "cooked", ec);
    for (const fs::path &made : {disc().parent_path() / "cooked", workspace() / ".cooked"}) share_prepared_assets(made, f->dir / "cooked");
    for (const auto &m : arg(a, "mods", std::vector<std::string>{})) {
        const fs::path src = host_path(m);
        if (src.extension() != ".eodmod" || !fs::is_regular_file(src)) fail("not an .eodmod file: " + m);
        fs::copy_file(src, f->dir / "mods" / src.filename(), fs::copy_options::overwrite_existing);
    }
    {
        std::ofstream ini(f->dir / "eod.ini");
        const bool full = arg(a, "fullscreen", false);
        ini << "[Video]\nSettingsVersion=2\nDetail=maximum\nDrawDistance=8\nFullscreen=" << (full ? 1 : 0) << "\nWidth=" << arg(a, "width", 1280)
            << "\nHeight=" << arg(a, "height", 720) << "\nVSync=0\nFpsLimit=" << arg(a, "fps_limit", 0)
            << "\nAspectRatio=display\nRenderScale=0\nFrameSkip=1\nNativeRenderer=1\nModernRenderer=0\nSplitScreenParity=1\n"
               "[Accessibility]\nFirstRunDone=1\n[Audio]\nEnabled="
            << (arg(a, "sound", false) ? 1 : 0) << "\nVolume=15\nMenuMusicVolume=0\n";
        if (const auto extra = arg<std::string>(a, "ini", ""); !extra.empty()) ini << extra << "\n";
    }
    static uint16_t next_port = uint16_t(std::atoi(env_or("EOD_FLIGHT_PORT", "47801").c_str()));
    f->port = next_port++;
    const std::string dir = host_path_utf8(f->dir);
    Env env = {{"EOD_APP_SUPPORT", dir}, {"EOD_USER_DATA_DIR", dir}, {"EOD_MEMCARD", dir + "/memcard"}, {"EOD_CONFIG_PATH", dir + "/eod.ini"},
               {"EOD_LOG_DIR", dir + "/logs"}, {"EOD_CRASH_DIR", dir + "/crashes"}, {"EOD_DATA", host_path_utf8(disc())},
               {"EOD_LIVE_PORT", std::to_string(f->port)}, {"EOD_VIRTUAL_PADS", std::to_string(std::clamp(arg(a, "pads", 1), 0, 4))},
               {"EOD_AI_AUTODRIVE", arg(a, "ai_drives", true) ? "1" : "0"},
               {"EOD_NETPLAY_NO_INTERNET", "1"}, {"EOD_NETPLAY_NO_LAN", "1"}, {"EOD_NETPLAY_NO_MAPPING", "1"}, {"EOD_NETPLAY_RELAY", ""},
               {"EOD_NETPLAY_TEST_EPHEMERAL_PORT", "1"}};
    if (const auto it = a.find("race"); it != a.end() && it->is_object()) {
        std::string s;
        for (const auto &[k, v] : it->items()) {
            if (k.find_first_of(";=") != std::string::npos) fail("race: bad key");
            s += (s.empty() ? "" : ";") + k + "=" + (v.is_string() ? v.get<std::string>() : v.dump());
        }
        env["EOD_DIRECT_START"] = s;
        // Mods dropped in the folder install a moment after the menu opens; a direct start needs them before that.
        if (fs::exists(f->dir / "mods") && !arg(a, "mods", std::vector<std::string>{}).empty()) {
            Env first = env;
            first.erase("EOD_DIRECT_START");
            first["EOD_HEADLESS"] = "0";
            Process p;
            if (!p.start(game_exe(), first, f->dir / "install.log")) fail("could not start the game");
            const auto t0 = Clock::now();
            const auto pending = [&] {
                for (const auto &e : fs::directory_iterator(f->dir / "mods")) if (e.path().extension() == ".eodmod") return true;
                return false;
            };
            while (p.alive() && pending() && seconds_since(t0) < 60) sleep_ms(100);
            sleep_ms(300);
            p.stop();
            if (pending()) fail("a mod did not install; see " + dir + "/install.log");
        }
    }
    if (!f->game.start(game_exe(), env, f->log())) fail("could not start the game");
    f->link = std::make_unique<Link>(f->port);
    const auto t0 = Clock::now();
    Json hello;
    while (f->game.alive() && seconds_since(t0) < arg(a, "timeout_s", 60)) {
        hello = f->link->call({{"cmd", "hello"}});
        if (hello.value("ok", false)) break;
        sleep_ms(150);
    }
    const bool up = hello.value("ok", false);
    Json out = {{"flight", name}, {"running", f->game.alive()}, {"ready_s", seconds_since(t0)}, {"profile", dir}, {"port", f->port}};
    if (!up) out["problems"] = log_lines(*f, kBad, 10);
    share_prepared_assets(f->dir / "cooked", workspace() / ".cooked");
    g_flights[name] = std::move(f);
    if (!up) fail(out.dump());
    return out;
}

Json flight_stop(const Json &a) {
    const std::string name = arg<std::string>(a, "flight", "");
    Json out = Json::array();
    for (auto it = g_flights.begin(); it != g_flights.end();) {
        if (!name.empty() && it->first != name) { ++it; continue; }
        const bool was = it->second->game.alive();
        it->second->game.stop();
        out.push_back({{"flight", it->first}, {"was_running", was}, {"exit_code", it->second->game.exit_code()}, {"problems", log_lines(*it->second, kBad, 10)}});
        it = g_flights.erase(it);
    }
    return out;
}

Json flight_press(const Json &a) {
    Flight &f = flight(a);
    const int gap = std::clamp(arg(a, "gap_ms", 180), 40, 5000);
    for (const auto &b : arg(a, "buttons", std::vector<std::string>{})) {
        ask(f, {{"cmd", "input.tap"}, {"button", b}, {"frames", arg(a, "frames", 4)}});
        sleep_ms(gap);
    }
    if (const auto t = arg<std::string>(a, "text", ""); !t.empty()) { ask(f, {{"cmd", "ui.text"}, {"text", t}}); sleep_ms(gap); }
    return ui(f);
}

Json flight_state(const Json &a) {
    Flight &f = flight(a);
    Json w = ask(f, {{"cmd", "world.full_state"}});
    w.erase("ok");
    w["problems"] = log_lines(f, kBad, 10);
    return w;
}

// ---------------------------------------------------------------- race measurement
struct Line {
    struct Node { double x, z, at; };
    std::vector<Node> n;
    double length = 0;
    // Nearest point of the closed line: metres from the start and sideways distance.
    std::pair<double, double> locate(double x, double z) const {
        double best = 1e30, at = 0;
        for (size_t i = 0; i < n.size(); ++i) {
            const Node &p = n[i], &q = n[(i + 1) % n.size()];
            const double dx = q.x - p.x, dz = q.z - p.z, l2 = dx * dx + dz * dz;
            const double t = l2 > 0 ? std::clamp(((x - p.x) * dx + (z - p.z) * dz) / l2, 0.0, 1.0) : 0;
            const double d = std::hypot(x - p.x - t * dx, z - p.z - t * dz);
            if (d < best) { best = d; at = p.at + t * std::sqrt(l2); }
        }
        return {at, best};
    }
};

Json flight_measure(const Json &a) {
    Flight &f = flight(a);
    const double wait = std::clamp(arg(a, "wait_for_cars_s", 30.0), 0.0, 120.0), seconds = std::clamp(arg(a, "seconds", 45.0), 1.0, 900.0);
    auto t0 = Clock::now();
    Json s, raw_lines;
    std::optional<Clock::time_point> cars_at;
    while (true) {
        s = ask(f, {{"cmd", "race.cars"}});
        if (!s["cars"].empty() && s.value("race_tick", 0u) > 0u) {
            if (!cars_at) cars_at = Clock::now();
            // The AI's line is loaded a little after the cars; events without one (Battle, derby) go on after 6 s.
            if (raw_lines = ask(f, {{"cmd", "race.line"}})["lines"]; !raw_lines.empty() || seconds_since(*cars_at) > 6) break;
        }
        if (seconds_since(t0) > wait) fail("no race is running");
        sleep_ms(200);
    }
    std::vector<Line> lines;
    for (const auto &l : raw_lines) {
        Line o;
        for (const auto &n : l["nodes"]) o.n.push_back({n[0], n[1], 0});
        if (o.n.size() < 3) continue;
        for (size_t i = 0; i < o.n.size(); ++i) {
            const auto &p = o.n[i], &q = o.n[(i + 1) % o.n.size()];
            o.n[i].at = o.length;
            o.length += std::hypot(q.x - p.x, q.z - p.z);
        }
        lines.push_back(std::move(o));
    }
    struct Car { bool seen = false, wrecked = false; double progress = 0, last = 0, top = 0, y0 = 0, low = 0, still = 0, longest_still = 0, upside = 0, damage = 0; std::vector<double> off; };
    std::map<int, Car> cars;
    const uint32_t v0 = s.value("vblank", 0u);
    uint32_t v1 = v0;
    t0 = Clock::now();
    double prev = 0;
    size_t samples = 0;
    std::vector<double> fps;
    bool ended = false;
    while (seconds_since(t0) < seconds) {
        s = f.game.alive() ? f.link->call({{"cmd", "race.cars"}}) : Json{{"ok", false}};
        if (!s.value("ok", false) || s["cars"].empty()) { ended = true; break; }
        const double now = seconds_since(t0), dt = now - prev;
        prev = now;
        v1 = s.value("vblank", v1);
        for (const auto &c : s["cars"]) {
            Car &k = cars[c[0].get<int>()];
            const double x = c[1], y = c[2], z = c[3], speed = std::hypot(c[4].get<double>(), c[5].get<double>(), c[6].get<double>());
            std::pair<double, double> at{0, 1e30};
            for (const Line &l : lines) if (const auto p = l.locate(x, z); p.second < at.second) { at = {p.first / l.length, p.second}; }
            if (!k.seen) { k.seen = true; k.last = at.first; k.y0 = k.low = y; }
            double step = at.first - k.last;
            step -= std::round(step);
            k.progress += step;
            k.last = at.first;
            k.top = std::max(k.top, speed);
            k.low = std::min(k.low, y);
            k.still = speed < 1.5 ? k.still + dt : 0;
            k.longest_still = std::max(k.longest_still, k.still);
            if (c[7].get<double>() < 0) k.upside += dt;
            k.damage = c[8];
            k.wrecked = c[9];
            if (!lines.empty()) k.off.push_back(at.second);
        }
        if (++samples % 8 == 0) if (const Json w = f.link->call({{"cmd", "world.full_state"}}); w.value("fps", 0.0) > 0) fps.push_back(w["fps"]);
        sleep_ms(200);
    }
    const double took = std::max(prev, 0.001), stuck_limit = arg(a, "stuck_s", 8.0);
    const auto pct = [](std::vector<double> v, double q) {
        if (v.empty()) return 0.0;
        std::sort(v.begin(), v.end());
        return v[size_t(q * double(v.size() - 1))];
    };
    const auto r2 = [](double v) { return std::round(v * 100) / 100; };
    Json table = Json::array(), stuck = Json::array(), fell = Json::array(), backwards = Json::array();
    std::vector<double> laps, all_off;
    for (auto &[slot, k] : cars) {
        table.push_back({slot, r2(k.progress), r2(pct(k.off, .5)), r2(pct(k.off, .95)), r2(k.top), r2(k.longest_still), r2(k.damage), k.wrecked});
        laps.push_back(k.progress);
        all_off.insert(all_off.end(), k.off.begin(), k.off.end());
        if (k.longest_still > stuck_limit) stuck.push_back(slot);
        if (k.y0 - k.low > 40) fell.push_back(slot);
        if (k.progress < -0.05) backwards.push_back(slot);
    }
    std::vector<double> lap_m;
    for (const Line &l : lines) lap_m.push_back(r2(l.length));
    Json out = {{"cars", cars.size()}, {"measured_s", r2(took)}, {"race_ended_early", ended}, {"game_speed", r2((v1 - v0) / 60.0 / took)},
                {"fps_median", r2(pct(fps, .5))}, {"fps_low", r2(pct(fps, 0))}, {"lines", lines.size()}, {"line_length_m", lap_m},
                {"laps_median", r2(pct(laps, .5))}, {"laps_least", r2(pct(laps, 0))}, {"laps_most", r2(pct(laps, 1))},
                {"metres_off_line_median", r2(pct(all_off, .5))}, {"metres_off_line_p95", r2(pct(all_off, .95))},
                {"stuck", stuck}, {"fell_through", fell}, {"went_backwards", backwards}, {"problems", log_lines(f, kBad, 10)}};
    if (arg(a, "per_car", false)) {
        out["columns"] = {"slot", "laps", "off_line_median", "off_line_p95", "top_speed_mps", "longest_stop_s", "damage", "wrecked"};
        out["table"] = std::move(table);
    }
    return out;
}

// ---------------------------------------------------------------- pictures
std::string base64(const std::vector<uint8_t> &b) {
    static const char *k = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string o;
    for (size_t i = 0; i < b.size(); i += 3) {
        const uint32_t v = uint32_t(b[i]) << 16 | (i + 1 < b.size() ? uint32_t(b[i + 1]) << 8 : 0) | (i + 2 < b.size() ? b[i + 2] : 0);
        o += k[v >> 18];
        o += k[v >> 12 & 63];
        o += i + 1 < b.size() ? k[v >> 6 & 63] : '=';
        o += i + 2 < b.size() ? k[v & 63] : '=';
    }
    return o;
}

Json flight_screenshot(const Json &a) {
    Flight &f = flight(a);
    static int serial = 0;
    const std::string file = arg<std::string>(a, "name", "shot" + std::to_string(++serial));
    if (!safe_name(file)) fail("name: letters, digits, - and _ only");
    const fs::path path = f.dir / "shots" / (file + ".png");
    ask(f, {{"cmd", "screenshot"}, {"path", host_path_utf8(path)}});
    uint32_t w = 0, h = 0;
    std::vector<uint8_t> px;
    for (int i = 0; i < 40 && !paint_png::read_png_rgba(host_path_utf8(path), w, h, px); ++i) sleep_ms(50);
    if (!w || !h) fail("the picture was not written");
    Json out = {{"path", host_path_utf8(path)}, {"width", w}, {"height", h}};
    if (!arg(a, "inline", true)) return out;
    const uint32_t step = std::max(1u, (w + 639) / 640), ow = w / step, oh = h / step;
    std::vector<uint8_t> small(size_t(ow) * oh * 3);
    for (uint32_t y = 0; y < oh; ++y)
        for (uint32_t x = 0; x < ow; ++x)
            for (uint32_t c = 0; c < 3; ++c) {
                uint32_t sum = 0;
                for (uint32_t j = 0; j < step; ++j) for (uint32_t i = 0; i < step; ++i) sum += px[(size_t(y * step + j) * w + x * step + i) * 4 + c];
                small[(size_t(y) * ow + x) * 3 + c] = uint8_t(sum / (step * step));
            }
    return {{"content", {{{"type", "image"}, {"data", base64(eod::cooker::encode_png_rgb(ow, oh, small))}, {"mimeType", "image/png"}},
                         {{"type", "text"}, {"text", out.dump()}}}}};
}

// ---------------------------------------------------------------- packages
Json describe(const eod::mods::Manifest &m) {
    Json files = Json::array();
    uint64_t total = 0;
    for (const auto &x : m.files) { total += x.size; if (files.size() < 50) files.push_back(x.path + " (" + std::to_string(x.size) + ")"); }
    return {{"id", m.id}, {"version", m.version}, {"kind", eod::mods::kind_name(m.kind)}, {"title", m.title}, {"author", m.author},
            {"description", m.description}, {"tags", m.tags}, {"has_preview", m.has_preview}, {"file_count", m.files.size()}, {"bytes", total}, {"files", files}};
}

Json mod_check(const Json &a) {
    const fs::path pkg = host_path(arg<std::string>(a, "path", "")), work = workspace() / ".check" / eod::mods::random_hex(6);
    std::string err;
    if (!eod::mods::extract_package(pkg, work, err)) fail("damaged package: " + err);
    struct Clean { fs::path p; ~Clean() { std::error_code ec; fs::remove_all(p, ec); } } clean{work};
    eod::mods::Manifest m;
    if (!eod::mods::read_manifest(pkg, m, err)) fail(err);
    Json out = describe(m);
    out["sha256"] = eod::mods::sha256_file(pkg, err);
    out["package_bytes"] = fs::file_size(pkg);
    Json notes = Json::array();
    if (!m.has_preview) notes.push_back("no preview.png: the menu will show no picture");
    if (fs::file_size(pkg) > 16u << 20) notes.push_back("over 16 MB: too large to send through the online relay");
    for (const auto &x : m.files) {
        std::string p = x.path;
        for (char &c : p) c = char(std::tolower(static_cast<unsigned char>(c)));
        if (!p.starts_with("data/tracks/") || !p.ends_with(".trk")) continue;
        std::string why;
        const bool ok = eod::cooker::cook_added_track(disc(), work / "content" / host_path(x.path), work / "check.eodtrack", why);
        notes.push_back(x.path + (ok ? ": loads" : ": DOES NOT LOAD: " + why));
        if (!ok) out["broken"] = true;
    }
    out["notes"] = notes;
    return out;
}

// Text report on a track's surfaces, so geometry and texture faults need no screenshots.
Json surface_report(const fs::path &eodtrack, size_t limit) {
    std::ifstream in(eodtrack, std::ios::binary);
    const std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(in), {}};
    eod::cooker::SurfaceReport r;
    std::string err;
    if (!eod::cooker::check_track_file(bytes, r, err)) return {{"error", err}};
    std::map<std::string, std::pair<size_t, double>> totals;
    Json lines = Json::array();
    for (const auto &i : r.issues) {
        auto &t = totals[i.kind];
        ++t.first; t.second += i.area;
        if (t.first > limit) continue;
        char line[320];
        std::snprintf(line, sizeof line, "%s: %s%s%s %.1f m2, %u triangles, worst at [%.1f, %.1f, %.1f]", i.kind.c_str(), i.surface.empty() ? "(untextured)" : i.surface.c_str(),
                      i.against.empty() ? "" : " with ", i.against.c_str(), i.area, i.triangles, i.at[0], i.at[1], i.at[2]);
        lines.push_back(line);
    }
    Json sum = Json::object();
    for (const auto &[k, t] : totals) sum[k] = std::to_string(t.first) + " surfaces, " + std::to_string(int64_t(std::llround(t.second))) + " m2";
    return {{"triangles", r.triangles}, {"separated_m2", std::llround(r.layered_area)}, {"totals", sum}, {"issues", lines}};
}

Json track_check(const Json &a) {
    const fs::path path = host_path(arg<std::string>(a, "path", ""));
    const size_t limit = size_t(std::max(0, arg(a, "limit", 8)));
    std::vector<fs::path> files;
    auto wanted = [](const fs::path &p) {
        std::string e = p.extension().string();
        for (char &c : e) c = char(std::tolower(static_cast<unsigned char>(c)));
        return e == ".eodmod" || e == ".trk" || e == ".eodtrack";
    };
    if (fs::is_directory(path)) {
        for (const auto &e : fs::directory_iterator(path)) if (e.is_regular_file() && wanted(e.path())) files.push_back(e.path());
        std::sort(files.begin(), files.end());
    } else if (fs::is_regular_file(path) && wanted(path)) files.push_back(path);
    if (files.empty()) fail("path must be an .eodmod, .trk or .eodtrack, or a folder of them");
    const fs::path work = workspace() / ".check" / eod::mods::random_hex(6);
    struct Clean { fs::path p; ~Clean() { std::error_code ec; fs::remove_all(p, ec); } } clean{work};
    std::vector<Json> out(files.size());
    eod::core::JobSystem jobs;
    jobs.parallel_for(files.size(), 1, [&](size_t b, size_t e) {
        for (size_t i = b; i < e; ++i) {
            try {
                const fs::path dir = work / std::to_string(i);
                fs::create_directories(dir);
                std::vector<fs::path> tracks;
                std::string err;
                if (files[i].extension() == ".eodmod") {
                    if (!eod::mods::extract_package(files[i], dir / "mod", err)) fail("damaged package: " + err);
                    for (const auto &x : fs::recursive_directory_iterator(dir / "mod")) if (x.is_regular_file() && wanted(x.path())) tracks.push_back(x.path());
                    if (tracks.empty()) fail("no track in this package");
                } else tracks.push_back(files[i]);
                out[i] = Json::object({{"file", host_path_utf8(files[i].filename())}});
                for (const auto &t : tracks) {
                    fs::path cooked = t;
                    if (t.extension() != ".eodtrack") {
                        cooked = dir / "check.eodtrack";
                        if (!eod::cooker::cook_added_track(disc(), t, cooked, err)) fail("does not load: " + err);
                    }
                    out[i].update(surface_report(cooked, limit));
                }
            } catch (const std::exception &x) { out[i] = {{"file", host_path_utf8(files[i].filename())}, {"error", x.what()}}; }
        }
    });
    Json all = Json::array();
    for (auto &x : out) all.push_back(std::move(x));
    return all;
}

Json mod_pack(const Json &a) {
    const fs::path src = host_path(arg<std::string>(a, "folder", "")), out = host_path(arg<std::string>(a, "out", ""));
    if (!fs::is_directory(src)) fail("folder does not exist");
    if (out.extension() != ".eodmod") fail("out must end in .eodmod");
    if (fs::exists(out) && !arg(a, "overwrite", false)) fail("out already exists; pass overwrite: true to replace it");
    eod::mods::Manifest m;
    m.id = arg<std::string>(a, "id", eod::mods::random_hex(16));
    m.version = arg(a, "version", 1u);
    const auto kind = eod::mods::parse_kind(arg<std::string>(a, "kind", ""));
    if (!kind) fail("kind: track, car, skin, mode, gameplay, texture, music, audio or interface");
    m.kind = *kind;
    m.title = arg<std::string>(a, "title", "");
    m.author = arg<std::string>(a, "author", "");
    m.description = arg<std::string>(a, "description", "");
    m.tags = arg(a, "tags", std::vector<std::string>{});
    std::string err;
    if (!eod::mods::write_package(src, m, out, err)) fail(err);
    return mod_check({{"path", host_path_utf8(out)}});
}

// ---------------------------------------------------------------- tool table
struct Tool {
    const char *name, *description;
    const char *properties;  // JSON object of argument schemas
    std::vector<std::string> required;
    Json (*run)(const Json &);
};

#define FLIGHT R"("flight":{"type":"string","description":"flight name, default main"})"
const std::vector<Tool> &tools() {
    static const std::vector<Tool> t = {
        {"mod_pack", "Package a folder (DATA/..., optional preview.png) as an .eodmod and check it.",
         R"({"folder":{"type":"string"},"out":{"type":"string"},"kind":{"type":"string"},"title":{"type":"string"},"author":{"type":"string"},"description":{"type":"string"},"tags":{"type":"array","items":{"type":"string"}},"id":{"type":"string","description":"keep the same id for a new version"},"version":{"type":"integer"},"overwrite":{"type":"boolean"}})",
         {"folder", "out", "kind", "title"}, mod_pack},
        {"mod_check", "Verify an .eodmod: every file's hash, whether its tracks load, picture, and size limits for online play.",
         R"({"path":{"type":"string"}})", {"path"}, mod_check},
        {"track_check",
         "Text report on a track's surfaces, no screenshots needed: z-fighting (which textures, where, how much), missing textures, smeared or very coarse texture mapping, broken vertices. "
         "path is one .eodmod, .trk or .eodtrack, or a folder of them.",
         R"({"path":{"type":"string"},"limit":{"type":"integer","description":"lines per kind of problem, default 8"}})", {"path"}, track_check},
        {"nascar_tracks", "Convert every NASCAR: Dirt to Daytona track (disc folder) into one .eodmod each.",
         R"({"nascar_disc":{"type":"string"},"out":{"type":"string"}})", {"nascar_disc", "out"},
         [](const Json &a) -> Json {
             std::string report;
             const int rc = nascar_tracks(host_path(arg<std::string>(a, "nascar_disc", "")), disc(), host_path(arg<std::string>(a, "out", "")), report);
             if (rc) fail(report);
             return report;
         }},
        {"flight_start",
         "Start a separate copy of the game with its own profile and the given mods. race starts straight in an event: {mode:action, track, event, car, ai, laps, humans}. "
         "Leave race out to begin at the menu. ai_drives (default true) has the event's own AI race every player seat. Copies cannot reach the internet or LAN.",
         "{" FLIGHT R"(,"mods":{"type":"array","items":{"type":"string"},"description":".eodmod files"},"race":{"type":"object"},"ai_drives":{"type":"boolean"},"pads":{"type":"integer","minimum":0,"maximum":4,"description":"virtual controllers, default 1"},"width":{"type":"integer"},"height":{"type":"integer"},"fullscreen":{"type":"boolean"},"sound":{"type":"boolean"},"fps_limit":{"type":"integer"},"fresh_profile":{"type":"boolean"},"ini":{"type":"string","description":"extra eod.ini text"},"timeout_s":{"type":"integer"}})",
         {}, flight_start},
        {"flight_stop", "Stop one flight, or all of them, and list the problems in its log.", "{" FLIGHT "}", {}, flight_stop},
        {"flight_ui", "Current menu screen: every control, which one is selected, which are disabled.", "{" FLIGHT "}", {}, [](const Json &a) { return ui(flight(a)); }},
        {"flight_press",
         "Press controller buttons in order, then return the menu. pad_up/down/left/right/a/b/x/y/lb/rb/lt/rt/start/select, pad_ls_up...; p2.pad_a for controller 2. text types into a selected text box.",
         "{" FLIGHT R"(,"buttons":{"type":"array","items":{"type":"string"}},"text":{"type":"string"},"frames":{"type":"integer"},"gap_ms":{"type":"integer"}})", {}, flight_press},
        {"flight_state", "Screen, map, player car, fps and problems.", "{" FLIGHT "}", {}, flight_state},
        {"flight_measure",
         "Watch the running race: laps, distance from the racing line, stuck, fallen or reversed cars, game speed and fps. per_car adds one row per car.",
         "{" FLIGHT R"(,"seconds":{"type":"number"},"wait_for_cars_s":{"type":"number"},"stuck_s":{"type":"number"},"per_car":{"type":"boolean"}})", {}, flight_measure},
        {"flight_screenshot", "Picture of the game window (scaled down inline; full size on disk).",
         "{" FLIGHT R"(,"name":{"type":"string"},"inline":{"type":"boolean"}})", {}, flight_screenshot},
        {"flight_log", "Lines of the game log matching a regular expression.",
         "{" FLIGHT R"(,"match":{"type":"string"},"lines":{"type":"integer"}})", {},
         [](const Json &a) -> Json { return log_lines(flight(a, false), arg<std::string>(a, "match", "."), size_t(std::clamp(arg(a, "lines", 60), 1, 500))); }},
    };
    return t;
}
#undef FLIGHT

Json handle(const Json &m) {
    const std::string method = m.value("method", "");
    if (method == "initialize")
        return {{"protocolVersion", m.contains("params") ? m["params"].value("protocolVersion", "2025-06-18") : "2025-06-18"},
                {"capabilities", {{"tools", Json::object()}}},
                {"serverInfo", {{"name", "eod-kit"}, {"version", "1"}}},
                {"instructions", "Pack a mod with mod_pack, then flight_start with it, drive the menus with flight_press, judge races with flight_measure and flight_screenshot, and flight_stop. Two flights at once test online play."}};
    if (method == "ping") return Json::object();
    if (method == "tools/list") {
        Json list = Json::array();
        for (const Tool &t : tools())
            list.push_back({{"name", t.name}, {"description", t.description},
                            {"inputSchema", {{"type", "object"}, {"properties", Json::parse(t.properties)}, {"required", t.required}, {"additionalProperties", false}}}});
        return {{"tools", list}};
    }
    if (method == "tools/call") {
        const Json p = m.value("params", Json::object()), a = p.value("arguments", Json::object());
        const std::string name = p.value("name", "");
        for (const Tool &t : tools()) {
            if (name != t.name) continue;
            try {
                const Json known = Json::parse(t.properties);
                for (const auto &[k, v] : a.items()) if (!known.contains(k)) fail("unknown argument: " + k);
                for (const auto &r : t.required) if (!a.contains(r)) fail("missing argument: " + r);
                Json r = t.run(a);
                if (r.is_object() && r.contains("content")) return r;
                return {{"content", {{{"type", "text"}, {"text", r.is_string() ? r.get<std::string>() : r.dump(1)}}}}};
            } catch (const std::exception &e) {
                return {{"content", {{{"type", "text"}, {"text", std::string("error: ") + e.what()}}}}, {"isError", true}};
            }
        }
        throw std::invalid_argument("unknown tool: " + name);
    }
    throw std::invalid_argument("unknown method: " + method);
}
}  // namespace

int mcp_server(const std::filesystem::path &self) {
    g_self = fs::absolute(self);
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#else
    std::signal(SIGPIPE, SIG_IGN);
#endif
    for (std::string line; std::getline(std::cin, line);) {
        const Json m = Json::parse(line, nullptr, false);
        if (m.is_discarded() || !m.is_object()) continue;
        if (!m.contains("id")) continue;  // notification
        Json out = {{"jsonrpc", "2.0"}, {"id", m["id"]}};
        try {
            out["result"] = handle(m);
        } catch (const std::exception &e) {
            out["error"] = {{"code", -32601}, {"message", e.what()}};
        }
        std::cout << out.dump(-1, ' ', false, Json::error_handler_t::replace) << "\n" << std::flush;
    }
    g_flights.clear();
    return 0;
}
