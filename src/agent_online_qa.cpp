// agent_online_qa.cpp - see agent_online_qa.h. The race is set up and watched as a player would; every judgement is made
// from what each game shows on its own computer, so a fault only one player sees is found.
#include "agent_online_qa.h"
#include "battle_layout.h"
#include "netplay_trace.h"
#include "core/host_file.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <deque>
#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <random>
#include <regex>
#include <set>
#include <stdexcept>
#include <thread>

namespace agent_online_qa {
namespace {
namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;
[[noreturn]] void fail(const std::string &m) { throw std::runtime_error(m); }
void rest(double seconds) { std::this_thread::sleep_for(std::chrono::duration<double>(seconds)); }
double since(Clock::time_point t) { return std::chrono::duration<double>(Clock::now() - t).count(); }
double r1(double v) { return std::round(v * 10) / 10; }
std::string lower(std::string s) { for (char &c : s) c = char(std::tolower(static_cast<unsigned char>(c))); return s; }
std::string num(double v) { char b[32]; std::snprintf(b, sizeof b, "%g", r1(v)); return b; }
double middle(std::vector<double> v, double part = .5) {
    if (v.empty()) return 0;
    std::sort(v.begin(), v.end());
    return v[std::min(v.size() - 1, size_t(double(v.size()) * part))];
}

// ---- limits ------------------------------------------------------------------------------------
// The game counts a car as failing when it hops over 3 cm or 2 degrees or freezes for a step (src/motion_watch.h). On a
// connection worse than people play on, a rare small hop is allowed; a visible one never is.
struct Limits {
    double hop_cm = 3, turn_deg = 2, speed_off = 8;   // percent, mean over a race: people notice a speed change of 5 to 10 %
    double fps = 55, slow_steps = .95, late_share = .02;
    double agree_s = 3;                  // how long two screens may differ before a player notices
    double sideways_share = 1, off_path_m = .6;   // percent of the time a car slides as its owner's does not; metres beside its way, 95 of 100 steps
    double rest_m = 1;                   // a car that stands still stands in the same place for everyone
};
Limits limits_for(const Line &line) {
    Limits l;
    const double ping = line.ping_ms();
    if (ping > 150 || line.loss_percent > 2 || line.hiccup_ms > 0) { l.hop_cm = 15; l.turn_deg = 8; l.speed_off = 15; l.sideways_share = 4; l.off_path_m = 1.5; }
    l.agree_s += 2 * ping / 1000;
    return l;
}

// ---- the lobby ---------------------------------------------------------------------------------
Json ui(Host &h, const std::string &game) { return h.call("game_ui", {{"game", game}})["widgets"]; }
const Json *widget(const Json &list, const std::string &id) { for (const auto &w : list) if (w.value("id", "") == id) return &w; return nullptr; }
Json state(Host &h, const std::string &game) { return h.call("online_state", {{"game", game}, {"full", true}}); }
void click(Host &h, const std::string &game, const std::string &id) {
    h.call("game_wait", {{"game", game}, {"widget", id}, {"timeout_s", 15}});
    h.call("game_click", {{"game", game}, {"widget", id}});
}
void key(Host &h, const std::string &game, const char *k) { h.call("game_key", {{"game", game}, {"key", k}}); }

void race_tab(Host &h) {
    for (int n = 0; n < 6; ++n) {
        if (widget(ui(h, "host"), "track")) return;
        key(h, "host", "q");
        rest(.6);
    }
    fail("The host is not in a lobby (no Race tab). Call online_start first.");
}

// Opens a scrolling page and returns every entry in it, or presses the one asked for.
std::vector<std::string> page(Host &h, const char *opener, const std::vector<std::string> &kinds, const std::string &wanted) {
    click(h, "host", opener);
    rest(1);
    for (Json was; ;) {   // to the top, however long the list is
        h.call("game_scroll", {{"game", "host"}, {"notches", 40}, {"x", 400}, {"y", 500}});
        rest(.3);
        Json now = Json::array();
        for (const auto &w : ui(h, "host")) now.push_back(w.value("id", ""));
        if (now == was) break;
        was = std::move(now);
    }
    std::vector<std::string> seen;
    for (int still = 0; still < 3;) {
        rest(.25);
        const size_t before = seen.size();
        for (const auto &w : ui(h, "host")) {
            const std::string id = w.value("id", "");
            const auto kind = std::find_if(kinds.begin(), kinds.end(), [&](const std::string &k) { return id.rfind(k, 0) == 0; });
            if (kind == kinds.end() || std::find(seen.begin(), seen.end(), id) != seen.end()) continue;
            const std::string name = lower(id.substr(kind->size())), want = lower(wanted);
            if (!wanted.empty() && (name == want || lower(id) == want || lower(w.value("label", "")) == want)) {
                h.call("game_click", {{"game", "host"}, {"widget", id}});
                rest(1);
                return {id};
            }
            seen.push_back(id);
        }
        still = seen.size() == before ? still + 1 : 0;
        h.call("game_scroll", {{"game", "host"}, {"notches", -3}, {"x", 400}, {"y", 500}});
    }
    key(h, "host", "escape");
    rest(.6);
    if (!wanted.empty()) fail("There is no " + std::string(opener) + " called \"" + wanted + "\". There are: " + Json(seen).dump());
    return seen;
}

void choose_option(Host &h, const char *opener, const std::string &label) {
    click(h, "host", opener);
    rest(.6);
    Json offered = Json::array();
    for (const auto &w : ui(h, "host")) {
        if (w.value("id", "").rfind("option:", 0) != 0) continue;
        if (lower(w.value("label", "")) == lower(label)) {
            h.call("game_click", {{"game", "host"}, {"widget", w["id"]}});
            rest(.6);
            return;
        }
        offered.push_back(w.value("label", ""));
    }
    key(h, "host", "escape");
    fail(std::string(opener) + " cannot be " + label + ". Offered: " + offered.dump());
}

std::vector<std::string> players_running(Host &h) {
    std::vector<std::string> out;
    for (const char *game : {"host", "guest", "guest2", "guest3"})
        try { h.call("online_state", {{"game", game}}); out.push_back(game); } catch (const std::exception &) {}
    return out;
}

Json until(Host &h, const std::string &game, const std::string &what, double seconds, const std::function<bool(const Json &)> &there) {
    const auto t0 = Clock::now();
    for (;;) {
        Json s = state(h, game);
        if (there(s)) return s;
        if (since(t0) > seconds) fail(game + ": " + what + " did not happen in " + num(seconds) + " s. It is at: " + s.value("phase", "") + " " + s.value("error", "") + " " + s.value("status", ""));
        rest(.25);
    }
}

void start(Host &h) {
    const auto games = players_running(h);
    for (const auto &game : games) if (game != "host" && !state(h, game).value("ready", false)) { key(h, game, "s"); rest(.4); }
    if (games.size() > 1) until(h, "host", "everyone being ready", 20, [](const Json &s) { return s.value("can_start", false); });
    key(h, "host", "s");
    for (const auto &game : games) until(h, game, "the race starting", 60, [](const Json &s) { return s.value("phase", "") == "racing"; });
}

// ---- watching a race ---------------------------------------------------------------------------
struct Row { int place = 0, laps = 0; std::string status, name; double time = 0; bool person = false; };
struct Sample {
    double t = 0;
    uint32_t tick = 0;
    std::map<int, Row> order;
    struct Car { double x, y, z, speed; bool wrecked; };
    std::map<int, Car> cars;
};
struct Player {
    std::string game;
    bool late = false, gone = false, finished = false;
    std::deque<Sample> past;
    Sample final;
    std::vector<double> fps;
    Json last, last_results;
    int silent = 0;
};
// ---- the cars' ways ------------------------------------------------------------------------------
// Every game wrote where each car was on every step (motion_watch::PathStep). The owner's file is the truth about a car:
// a car watched elsewhere may be late, but it drives the same way, pointing the same way, and touches the same cars.
constexpr double kSideways = 8;          // degrees between nose and travel that the owner's car did not have there
constexpr float kTouchHard = 1500.f;     // about 1 m/s for one car
constexpr float kClose = 50.f;           // metres from the watcher's own car
struct Paths {
    using Step = motion_watch::PathStep;
    std::map<int, std::vector<Step>> cars;
    int own = -1;                        // of a guest: the car driven there
    explicit Paths(const fs::path &file) {
        std::ifstream in(file, std::ios::binary);
        for (Step s; in.read(reinterpret_cast<char *>(&s), sizeof s);) cars[s.slot].push_back(s);
        int mine = 0;
        for (const auto &[slot, steps] : cars) if (!steps.back().remote) { own = slot; ++mine; }
        if (mine != 1) own = -1;
    }
    bool drives(int slot) const { const auto it = cars.find(slot); return it != cars.end() && !it->second.back().remote; }
    static long at(const std::vector<Step> &v, int64_t tick) {
        const auto it = std::lower_bound(v.begin(), v.end(), tick, [](const Step &s, int64_t t) { return int64_t(s.tick) < t; });
        return it != v.end() && int64_t(it->tick) == tick ? long(it - v.begin()) : -1;
    }
    static double nose(const Step &s) { return std::atan2(2 * (s.quat[0] * s.quat[2] - s.quat[3] * s.quat[1]), 1 - 2 * (s.quat[0] * s.quat[0] + s.quat[1] * s.quat[1])); }
    static double up(const Step &s) { return 1 - 2 * (s.quat[0] * s.quat[0] + s.quat[2] * s.quat[2]); }
    // Angle from travel to nose, over five steps; nothing for a car that stands, tumbles or was put somewhere.
    static std::optional<double> slide(const std::vector<Step> &v, long n) {
        if (n < 2 || n + 2 >= long(v.size()) || v[size_t(n + 2)].tick - v[size_t(n - 2)].tick != 4 || up(v[size_t(n)]) < .8) return {};
        const Step &a = v[size_t(n - 2)], &b = v[size_t(n + 2)];
        const double x = b.pos[0] - a.pos[0], z = b.pos[2] - a.pos[2], way = std::hypot(x, z);
        if (way < 8 * 4 / 60. || way > 8) return {};
        return std::remainder(nose(v[size_t(n)]) - std::atan2(x, z), 6.283185307179586);
    }
    // The hardest change of speed in one step: what a crash did to this car.
    double jolt(int slot, int64_t from, int64_t to) const {
        const auto it = cars.find(slot);
        double most = 0;
        if (it != cars.end()) for (size_t n = 1; n < it->second.size() && it->second[n].tick <= to; ++n) {
            const Step &a = it->second[n - 1], &b = it->second[n];
            if (b.tick >= from && b.tick == a.tick + 1) most = std::max(most, double(std::hypot(b.vel[0] - a.vel[0], b.vel[1] - a.vel[1], b.vel[2] - a.vel[2])));
        }
        return most;
    }
    // Ticks at which two cars touched, a new one after half a second without.
    std::vector<uint32_t> touches(int a, int b, float least) const {
        std::vector<uint32_t> out;
        uint32_t last = 0;
        const auto it = cars.find(a), other = cars.find(b);
        std::vector<uint32_t> all;
        if (it != cars.end()) for (const Step &s : it->second) if (s.hit_by == b && s.impulse >= least) all.push_back(s.tick);
        if (other != cars.end()) for (const Step &s : other->second) if (s.hit_by == a && s.impulse >= least) all.push_back(s.tick);
        std::sort(all.begin(), all.end());
        for (const uint32_t t : all) { if (out.empty() || t > last + 30) out.push_back(t); last = t; }
        return out;
    }
};
// A late watcher counts his steps from another moment: move them onto the owner's, where the same places come at the same time.
int64_t match_clock(Paths &here, const Paths &owner) {
    std::vector<std::pair<int, const Paths::Step *>> marks;   // moving cars, spread over the race
    for (const auto &[slot, steps] : here.cars) if (owner.cars.count(slot))
        for (size_t n = 300; n < steps.size(); n += 997) if (std::hypot(steps[n].vel[0], steps[n].vel[2]) > 5) marks.push_back({slot, &steps[n]});
    if (marks.size() < 20) return 0;
    int64_t best = 0;
    double least = 1e18;
    for (int64_t by = -1800; by <= 1800; ++by) {
        std::vector<double> off;
        for (const auto &[slot, s] : marks) {
            const auto &truth = owner.cars.at(slot);
            const long n = Paths::at(truth, int64_t(s->tick) + by);
            off.push_back(n < 0 ? 1e3 : std::hypot(truth[size_t(n)].pos[0] - s->pos[0], truth[size_t(n)].pos[2] - s->pos[2]));
        }
        if (const double mid = middle(std::move(off)); mid < least) { least = mid; best = by; }
    }
    for (auto &[slot, steps] : here.cars) for (auto &s : steps) s.tick = uint32_t(std::max<int64_t>(0, int64_t(s.tick) + best));
    return best;
}
struct Watched {   // one distance class of one watcher
    std::vector<double> slide, off, turned, behind, error;
    double worst = 0; int worst_slot = -1; uint32_t worst_tick = 0;
    Json tell() const {
        const auto over = double(std::count_if(slide.begin(), slide.end(), [](double v) { return v > kSideways; }));
        return {{"steps", slide.size()}, {"sideways_share_pct", slide.empty() ? 0 : std::round(1000 * over / double(slide.size())) / 10}, {"sideways_p95_deg", r1(middle(slide, .95))}, {"sideways_p99_deg", r1(middle(slide, .99))}, {"sideways_worst_deg", r1(worst)},
                {"off_path_p50_m", std::round(middle(off) * 100) / 100}, {"off_path_p95_m", std::round(middle(off, .95) * 100) / 100}, {"heading_off_p95_deg", r1(middle(turned, .95))},
                {"behind_p50_steps", r1(middle(behind))}, {"apart_now_p50_m", std::round(middle(error) * 100) / 100}, {"apart_now_p95_m", std::round(middle(error, .95) * 100) / 100}};
    }
};
void watch_car(const Paths &here, const Paths &owner, int slot, Watched &close, Watched &far) {
    const auto &shown = here.cars.at(slot), &truth = owner.cars.at(slot);
    const auto mine = here.cars.find(here.own);
    for (long n = 2; n + 2 < long(shown.size()); ++n) {
        const auto &s = shown[size_t(n)];
        const auto slide = Paths::slide(shown, n);
        const long same = Paths::at(truth, s.tick);
        if (!slide || same < 0 || truth[size_t(same)].stage >= 10) continue;
        long best = -1;   // where on its way the owner's car came closest to this place
        double least = 1e9;
        for (long k = std::max(0l, same - 45); k <= std::min(long(truth.size()) - 1, same + 15); ++k) {
            const double d = std::hypot(truth[size_t(k)].pos[0] - s.pos[0], truth[size_t(k)].pos[2] - s.pos[2]);
            if (d < least) { least = d; best = k; }
        }
        if (least > 15) continue;   // put somewhere else a moment ago
        double odd = 1e9;
        for (long k = best - 6; k <= best + 6; ++k) if (const auto real = k >= 0 && k < long(truth.size()) ? Paths::slide(truth, k) : std::nullopt) odd = std::min(odd, std::fabs(std::remainder(*slide - *real, 6.283185307179586)) * 57.29578);
        if (odd > 1e8) continue;
        bool near = false;
        if (mine != here.cars.end()) if (const long m = Paths::at(mine->second, s.tick); m >= 0) near = std::hypot(mine->second[size_t(m)].pos[0] - s.pos[0], mine->second[size_t(m)].pos[2] - s.pos[2]) < kClose;
        Watched &w = near ? close : far;
        const auto &t = truth[size_t(same)];
        w.slide.push_back(odd); w.off.push_back(least); w.behind.push_back(double(same - best));
        w.turned.push_back(std::fabs(std::remainder(Paths::nose(s) - Paths::nose(truth[size_t(best)]), 6.283185307179586)) * 57.29578);
        w.error.push_back(std::hypot(t.pos[0] - s.pos[0], t.pos[2] - s.pos[2]));
        if (odd > w.worst) { w.worst = odd; w.worst_slot = slot; w.worst_tick = s.tick; }
    }
}

struct Differ { double began = 0, longest = 0; uint32_t tick = 0; std::string here, there; };

std::map<int, Row> order_of(const Json &s) {
    std::map<int, Row> out;
    if (s.contains("standings")) for (const auto &r : s["standings"]) out[r[0]] = {r[1], r[2], r[3], r[4], r[5], r[6]};
    return out;
}

class Run {
public:
    Run(const Json &args, Host &host) : a(args), h(host), line(line_of(args)), limit(limits_for(line)) {}
    Json go() {
        report = {{"ok", false}, {"done", false}, {"connection", describe(line)}};
        const auto t0 = began = Clock::now();
        try {
            set_up();
            race();
        } catch (const std::exception &e) {
            problem(std::string(racing ? "The run stopped: " : "The race could not be set up: ") + e.what());
            for (auto &p : players) crash(p);
        }
        judge();
        close();
        report["seconds"] = std::round(since(t0));
        report["stage"] = "over";
        report["ok"] = problems.empty();
        report["done"] = true;
        save();
        return report;
    }

private:
    void problem(const std::string &text) { if (std::find(problems.begin(), problems.end(), text) == problems.end()) problems.push_back(text); }
    void note(const std::string &text) { if (std::find(notes.begin(), notes.end(), text) == notes.end()) notes.push_back(text); }
    void save() { report["problems"] = problems; report["notes"] = notes; h.save(report); }
    void stage(const std::string &text) { report["stage"] = text; report["seconds"] = std::round(since(began)); save(); }
    std::string who(int slot) const {
        for (const auto &p : players) for (const auto *order : {&p.final.order, p.past.empty() ? &p.final.order : &p.past.back().order})
            if (const auto it = order->find(slot); it != order->end()) return it->second.name + " (car " + std::to_string(slot) + ")";
        return "car " + std::to_string(slot);
    }

    void set_up() {
        const int count = std::clamp(a.value("players", 2), 2, 4);
        stage("starting " + std::to_string(count) + " games");
        Json start = {{"guests", count - 1}, {"ai_drives", true}};
        for (const char *k : {"connection", "delay_ms", "jitter_ms", "loss_percent", "hiccup_ms"}) if (a.contains(k)) start[k] = a[k];
        code = h.call("online_start", start)["code"];
        for (int n = 0; n < count; ++n) add(n == 0 ? "host" : n == 1 ? "guest" : "guest" + std::to_string(n), false);
        stage("choosing the race");
        Json race = {{"start", true}};
        for (const char *k : {"track", "mode", "cars", "laps"}) if (a.contains(k)) race[k] = a[k];
        report["race"] = set_race(race, h);
        racing = true;
    }
    void add(const std::string &game, bool late) { Player p; p.game = game; p.late = late; players.push_back(std::move(p)); report["folders"][game] = h.folder(game); }

    // Another session may start games under the same names, which closes ours: those are not ours to touch.
    bool ours(const Player &p) { return h.folder(p.game) == report["folders"].value(p.game, ""); }
    void close() {
        if (a.value("keep_open", false)) return;
        try {
            if (std::all_of(players.begin(), players.end(), [&](const Player &p) { return ours(p); })) h.call("online_stop", Json::object());
            else for (const auto &p : players) if (ours(p)) h.call("game_stop", {{"game", p.game}});
        } catch (const std::exception &e) { note(e.what()); }
    }

    // A game that has gone: say so, with its crash report.
    void crash(Player &p) {
        if (p.gone) return;
        if (!ours(p)) { p.gone = true; problem("Test fault: another session started a game called " + p.game + " and so closed this run's"); return; }
        try { state(h, p.game); return; } catch (const std::exception &e) {
            p.gone = true;
            std::string text = p.game + ": " + e.what();
            std::error_code ec;
            fs::path newest;
            for (const auto &f : fs::directory_iterator(host_path(h.folder(p.game)) / "data" / "crashes", ec))
                if (f.path().extension() == ".txt" && (newest.empty() || f.path().filename() > newest.filename())) newest = f.path();
            if (!newest.empty()) { text += " Crash report: " + host_path_utf8(newest); report["crash_reports"].push_back(host_path_utf8(newest)); }
            problem(text);
        }
    }

    bool look(Player &p) {
        if (p.gone) return false;
        if (!ours(p)) { crash(p); return false; }
        try {
            Json s = state(h, p.game);
            const Json cars = h.call("game_command", {{"game", p.game}, {"request", {{"cmd", "race.cars"}}}});
            const Json world = h.call("game_command", {{"game", p.game}, {"request", {{"cmd", "world.full_state"}}}});
            p.silent = 0;
            Sample now;
            now.t = since(began);
            now.tick = cars.value("race_tick", 0u);
            now.order = order_of(s);
            for (const auto &c : cars["cars"]) now.cars[c[0]] = {c[1], c[2], c[3], std::hypot(c[4].get<double>(), c[5].get<double>(), c[6].get<double>()), c[9]};
            const std::string phase = s.value("phase", "");
            if (phase == "racing" && world.value("fps", 0.0) > 0) p.fps.push_back(world["fps"]);
            if (s.value("standings_official", false)) { p.final = now; p.finished = true; p.last_results = s.value("results", Json::array()); }
            if (phase == "disconnected" || phase == "error" || phase == "offline") problem(p.game + " lost the lobby: " + phase + " " + s.value("error", "") + " at tick " + std::to_string(now.tick));
            p.last = std::move(s);
            p.past.push_back(std::move(now));
            while (p.past.size() > 40) p.past.pop_front();
            return true;
        } catch (const std::exception &e) {
            if (++p.silent >= 3 || std::string(e.what()).find("exited") != std::string::npos) crash(p);
            return false;
        }
    }

    // What two screens show, and for how long they differed.
    void differ(const Player &p, const char *what, int slot, bool same, const std::string &here, const std::string &there) {
        const auto key = std::make_tuple(p.game, std::string(what), slot);
        if (same) { open.erase(key); return; }
        const double t = p.past.back().t;
        const auto [it, fresh] = open.try_emplace(key, Differ{t, 0, p.past.back().tick, here, there});
        it->second.longest = t - it->second.began;
        it->second.here = here; it->second.there = there;
        if (it->second.longest > limit.agree_s) {
            Differ &worst = differences[key];
            if (it->second.longest > worst.longest) worst = it->second;
        }
    }
    void compare(const Player &host, const Player &p) {
        if (host.past.empty() || p.past.empty() || p.last.value("phase", "") != "racing" || host.last.value("phase", "") != "racing") { open.clear(); return; }
        const Sample &g = p.past.back(), &latest = host.past.back();
        const bool race = p.last.value("standings_kind", "") == "race";
        if (race) for (const auto &[slot, row] : g.order) {
            int low = 999, high = 0;
            bool laps = false, status = false, known = false;
            for (const auto &s : host.past) {
                if (s.t < g.t - 3) continue;
                const auto it = s.order.find(slot);
                if (it == s.order.end()) continue;
                known = true;
                low = std::min(low, it->second.place); high = std::max(high, it->second.place);
                laps |= it->second.laps == row.laps;
                status |= it->second.status == row.status;
            }
            if (!known) continue;
            const Row &truth = latest.order.count(slot) ? latest.order.at(slot) : row;
            differ(p, "place", slot, row.place >= low - 1 && row.place <= high + 1, std::to_string(row.place), std::to_string(truth.place));
            differ(p, "laps", slot, laps, std::to_string(row.laps), std::to_string(truth.laps));
            differ(p, "state", slot, status, row.status, truth.status);
        }
        for (const auto &[slot, car] : g.cars) {
            const auto it = latest.cars.find(slot);
            if (it == latest.cars.end()) continue;
            differ(p, "wrecked", slot, car.wrecked == it->second.wrecked, car.wrecked ? "wrecked" : "running", it->second.wrecked ? "wrecked" : "running");
            const double apart = std::hypot(car.x - it->second.x, car.y - it->second.y, car.z - it->second.z);
            const bool standing = car.speed < .3 && it->second.speed < .3;
            differ(p, "resting place", slot, !standing || apart < limit.rest_m, num(apart) + " m away", "0 m");
        }
        ++compared;
    }

    Json watching(Player &p) { return p.gone ? Json() : state(h, p.game).value("watching", Json()); }
    // Presses each of the watching controls once; every one must do something.
    void try_watching(Player &p) {
        Json steps = Json::array();
        const auto press = [&](const char *name, const char *button, const std::function<bool(const Json &, const Json &)> &good) {
            const Json before = watching(p);
            h.call("game_pad", {{"game", p.game}, {"steps", {{{"buttons", {button}}, {"frames", 3}}, {{"frames", 6}}}}});
            Json after;
            bool ok = false;
            for (int n = 0; n < 8 && !ok; ++n) { rest(.15); after = watching(p); ok = after.is_object() && good(before, after); }
            if (!after.is_object()) return;   // the race ended under it
            steps.push_back({{"control", name}, {"ok", ok}, {"slot", after["slot"]}, {"camera", after["camera"]}});
            if (!ok && after.value("still_racing", 0) > 1) problem(p.game + ": watching, " + name + " did nothing (car " + after["slot"].dump() + ", camera " + after["camera"].dump() + ")");
        };
        const auto other_car = [](const Json &b, const Json &c) { return b.is_object() && b["slot"] != c["slot"]; };
        const auto other_view = [](const Json &b, const Json &c) { return b.is_object() && b["camera"] != c["camera"]; };
        press("next car (a)", "a", other_car);
        press("camera (x)", "x", other_view);
        press("car before (lb)", "lb", other_car);
        press("free camera (y)", "y", other_view);
        press("back to a car (a)", "a", other_view);
        report["watching"][p.game] = steps;
    }

    void wreck(Player &p) {   // his car gets no further than its next knocks
        const Json cars = h.call("game_command", {{"game", p.game}, {"request", {{"cmd", "race.cars"}}}})["cars"];
        for (const auto &c : cars) if (c[12].get<bool>() && !c[13].get<bool>() && !c[9].get<bool>()) {
            const uint32_t car = h.call("game_command", {{"game", p.game}, {"request", {{"cmd", "peek"}, {"addr", battle_layout::kParticipantTable + 4 * c[0].get<uint32_t>()}, {"count", 1}}}})["values"][0];
            if (car) h.call("game_command", {{"game", p.game}, {"request", {{"cmd", "poke"}, {"addr", car + 0x1BECu}, {"type", "f32"}, {"values", {.995}}}}});
        }
    }

    void race() {
        const bool finish = a.value("until", a.contains("seconds") ? "seconds" : "finish") == "finish";
        const double most = std::clamp(a.value("seconds", finish ? 480.0 : 60.0), 10.0, 1800.0);
        bool late = a.value("late_watcher", false), wrecking = a.value("wreck", false);
        const auto t0 = Clock::now();
        double saved = -10, wreck_from = 0;
        int late_at = -1;
        while (since(t0) < most) {
            for (auto &p : players) look(p);
            Player &host = players[0];
            if (host.gone || std::count_if(players.begin(), players.end(), [](const Player &p) { return !p.gone; }) < 2) break;
            for (size_t n = 1; n < players.size(); ++n) if (!players[n].gone && !(players[n].late && late_at < 0)) compare(host, players[n]);
            const double t = since(t0);
            if (t - saved > 4) { saved = t; stage("racing, " + num(std::round(t)) + " s"); }
            // Over once every table is in and the lobby is back.
            if (std::all_of(players.begin(), players.end(), [](const Player &p) { return p.gone || (p.finished && p.last.value("phase", "") == "lobby"); })) { ended = true; break; }
            if (host.finished && host.last.value("phase", "") == "lobby") {
                if (back == 0) back = t;
                if (t - back > 25) { for (const auto &p : players) if (!p.gone && p.last.value("phase", "") != "lobby") problem(p.game + " was not back in the lobby 25 s after the host: " + p.last.value("phase", "")); ended = true; break; }
            }
            if (late && t > 6 && host.last.value("phase", "") == "racing") {
                late = false;
                const std::string game = "guest" + std::to_string(players.size());
                stage("a late watcher joins");
                try {
                    h.call("online_join", {{"game", game}, {"code", code}, {"ai_drives", true}});
                    add(game, true);
                    const auto asked = Clock::now();
                    until(h, game, "being allowed to watch", 15, [](const Json &s) { return s.value("can_watch", false); });
                    click(h, game, "watch");
                    until(h, game, "seeing the race after pressing Watch", 60, [](const Json &s) { return s.contains("watching") && s["watching"].value("spectator", false) && s.value("phase", "") == "racing"; });
                    report["late_watcher"] = {{"game", game}, {"seconds_to_see_it", r1(since(asked))}};
                    late_at = int(players.size()) - 1;
                    rest(3);
                    try_watching(players.back());
                } catch (const std::exception &e) {
                    if (state(h, "host").value("phase", "") != "racing") note("The race ended before the late watcher saw it: choose a longer one.");
                    else problem("Late watcher: " + std::string(e.what()));
                    if (!players.back().late) add(game, true);
                    crash(players.back());
                }
            }
            if (wrecking && t > 8) {
                Player &p = players[1];
                if (!wreck_from) wreck_from = t;
                if (p.gone || p.last.value("phase", "") != "racing") { wrecking = false; note("The race ended before " + p.game + " was wrecked."); }
                else if (p.last.contains("watching")) {
                    wrecking = false;
                    report["wreck"] = {{"game", p.game}, {"after_s", r1(t - wreck_from)}};
                    rest(1);
                    try_watching(p);
                } else if (t - wreck_from > 90) { wrecking = false; note(p.game + " could not be wrecked in 90 s: nothing hit it. Choose a derby."); }
                else wreck(p);
            }
            rest(.3);
        }
        if (finish && !ended) note("The race was not over after " + num(since(t0)) + " s, so results were not compared. Give seconds more, or choose a derby or fewer laps.");
        if (!finish) note("Stopped after " + num(since(t0)) + " s as asked: results were not compared.");
    }

    void judge() {
        // What each game measured on every world step, 10 s at a time.
        static const std::regex motion(R"(tick=(\d+) (?:host|guest) cars=(\d+) failing=(\d+) \| hop worst ([\d.]+) cm \(slot (\d+) tick (\d+)\) over limit (\d+) \| turn worst ([\d.]+) deg over limit (\d+) \| frozen (\d+) placed (\d+) \| speed off mean ([\d.]+)% worst ([\d.]+)% over limit (\d+) of (\d+) \| steps (\d+) late (\d+) doubled (\d+) skipped (\d+) worst ([\d.]+) ms \| ping ([\d.]+) ms arrival jitter ([\d.]+) steps shown behind ([\d.]+) steps clock gap (-?[\d.]+))");
        for (auto &p : players) {
            Json out = {{"windows", 0}};
            double hop = 0, turn = 0, steps = 0, late = 0, surges = 0, off = 0, samples = 0, worst_step = 0;
            int hop_slot = -1, bad = 0, frozen = 0, doubled = 0, skipped = 0, windows = 0, placed = 0;
            uint32_t hop_tick = 0, bad_tick = 0, frozen_tick = 0;
            std::vector<double> ping, jitter, behind, gap;
            std::ifstream in(host_path(h.folder(p.game)) / "console.log");
            for (std::string text; std::getline(in, text);) {
                std::smatch m;
                if (text.rfind("[motion]", 0) != 0 || !std::regex_search(text, m, motion)) continue;
                const auto v = [&](int n) { return std::stod(m[size_t(n)].str()); };
                ++windows;
                const bool visible = v(4) > limit.hop_cm || v(8) > limit.turn_deg;
                if (visible) { ++bad; if (!bad_tick) bad_tick = uint32_t(v(1)); }
                if (v(4) > hop) { hop = v(4); hop_slot = int(v(5)); hop_tick = uint32_t(v(6)); }
                turn = std::max(turn, v(8));
                if (v(10) > 0 && !frozen) frozen_tick = uint32_t(v(1));
                frozen += int(v(10)); placed += int(v(11)); surges += v(14); samples += v(15); off += v(12) * v(15);
                steps += v(16); late += v(17); doubled += int(v(18)); skipped += int(v(19)); worst_step = std::max(worst_step, v(20));
                ping.push_back(v(21)); jitter.push_back(v(22)); behind.push_back(v(23)); gap.push_back(std::abs(v(24)));
            }
            const double fps = middle(p.fps), fps_low = middle(p.fps, .05), ping_mid = middle(ping);
            out = {{"windows_10s", windows}, {"windows_over_limit", bad}, {"worst_hop_cm", r1(hop)}, {"worst_turn_deg", r1(turn)}, {"frozen", frozen}, {"placed", placed},
                   {"speed_off_mean_pct", samples ? r1(off / samples) : 0}, {"speed_off_share_pct", samples ? r1(100 * surges / samples) : 0}, {"late_steps", late}, {"doubled_steps", doubled}, {"skipped_steps", skipped}, {"worst_step_ms", worst_step},
                   {"ping_ms", r1(ping_mid)}, {"arrival_jitter_steps", r1(middle(jitter))}, {"shown_behind_steps", r1(middle(behind))}, {"clock_gap_steps", r1(middle(gap))},
                   {"fps", r1(fps)}, {"fps_low", r1(fps_low)}};
            if (hop_slot >= 0) out["worst_hop_at"] = who(hop_slot) + ", tick " + std::to_string(hop_tick);
            report["players"][p.game] = out;
            if (bad) problem(p.game + " saw cars jump or twist in " + std::to_string(bad) + " of " + std::to_string(windows) + " ten-second windows, first in the one ending at tick " + std::to_string(bad_tick) +
                             ": worst " + num(hop) + " cm by " + who(hop_slot) + " at tick " + std::to_string(hop_tick) + " (limit " + num(limit.hop_cm) + "), " + num(turn) + " degrees (limit " + num(limit.turn_deg) + ")");
            if (frozen) (limit.hop_cm > 10 ? notes : problems).push_back(p.game + " saw cars stand still for 4 steps or more while they had speed, " + std::to_string(frozen) + " times, first in the window ending at tick " + std::to_string(frozen_tick));
            if (samples >= 20 && off / samples > limit.speed_off) problem(p.game + " saw cars move " + num(off / samples) + "% faster or slower than they drove (limit " + num(limit.speed_off) + "%)");
            if (steps && late / steps > limit.late_share) problem(p.game + " stuttered: " + num(late) + " of " + num(steps) + " world steps came late, worst " + num(worst_step) + " ms");
            if (doubled || skipped) (doubled + skipped > steps * .002 ? problems : notes).push_back(p.game + ": world steps doubled " + std::to_string(doubled) + ", skipped " + std::to_string(skipped) + " of " + num(steps));
            if (p.fps.size() > 10 && fps < limit.fps) problem(p.game + " ran at " + num(fps) + " frames a second (limit " + num(limit.fps) + "). Several games share this computer: compare with a run on connection none");
            if (racing && !p.gone && !windows && !p.late) note(p.game + " wrote no [motion] lines: the race was shorter than 10 s");
            if (!line.name.empty() && !ping.empty() && line.ping_ms() > 30 && ping_mid < line.ping_ms() * .6) problem("Test fault: " + p.game + " measured ping " + num(ping_mid) + " ms, the connection should give " + num(line.ping_ms()) + ". The bad connection was not in use");
        }
        ways();
        // Screens that differed while racing, longest first.
        std::vector<std::pair<std::tuple<std::string, std::string, int>, Differ>> worst(differences.begin(), differences.end());
        std::stable_sort(worst.begin(), worst.end(), [](const auto &x, const auto &y) { return x.second.longest > y.second.longest; });
        std::map<std::pair<std::string, std::string>, int> count;
        Json list = Json::array();
        for (const auto &[key, d] : worst) {
            const auto &[game, what, slot] = key;
            if (++count[{game, what}] <= 4) list.push_back({{"player", game}, {"what", what}, {"car", who(slot)}, {"sees", d.here}, {"host_sees", d.there}, {"seconds", r1(d.longest)}, {"tick", d.tick}});
            if (count[{game, what}] == 1) problem(game + " and the host disagreed about \"" + what + "\" of " + who(slot) + " for " + num(d.longest) + " s from tick " + std::to_string(d.tick) + ": " + d.here + " against " + d.there);
        }
        Json counts = Json::object();
        for (const auto &[key, n] : count) counts[key.first][key.second] = n;
        if (racing) report["while_racing"] = {{"comparisons", compared}, {"cars_that_differed", counts}, {"longest", list}};
        results();
    }

    void ways() {
        std::map<std::string, Paths> files;
        std::error_code ec;
        for (const auto &p : players) {
            const fs::path file = host_path(h.folder(p.game)) / "data" / "race_paths.bin";
            if (fs::exists(file, ec)) files.emplace(p.game, Paths(file));
        }
        for (auto &[game, here] : files) if (game != "host" && here.own < 0 && files.count("host")) report["players"][game]["clock_moved_steps"] = match_clock(here, files.at("host"));
        for (const auto &[game, here] : files) {
            Watched close, far;
            int touched = 0, alone = 0, unfelt = 0;
            Json only = Json::array(), lost = Json::array();
            for (const auto &[slot, steps] : here.cars) {
                if (here.drives(slot)) continue;
                const auto owner = std::find_if(files.begin(), files.end(), [&](const auto &f) { return f.second.drives(slot); });
                if (owner == files.end()) continue;
                watch_car(here, owner->second, slot, close, far);
                // Hits between a car driven here and this one: its owner's game must have them too.
                for (const auto &[mine, unused] : here.cars) if (here.drives(mine)) {
                    const auto there = owner->second.touches(mine, slot, 0);
                    for (const uint32_t t : here.touches(mine, slot, kTouchHard)) {
                        ++touched;
                        if (std::any_of(there.begin(), there.end(), [&](uint32_t u) { return u + 60 > t && u < t + 60; })) continue;
                        ++alone;
                        // The host's answer to a crash reaches a driver without a touch of its own. A crash nobody told the other driver of is a fault.
                        if (owner->second.jolt(slot, int64_t(t) - 40, int64_t(t) + 40) < .3 * here.jolt(slot, t, int64_t(t) + 3)) {
                            ++unfelt;
                            if (lost.size() < 6) lost.push_back({{"tick", t}, {"cars", {mine, slot}}});
                        }
                        if (only.size() < 6) only.push_back({{"tick", t}, {"cars", {mine, slot}}});
                    }
                }
            }
            Json out = {{"far", far.tell()}, {"hard_hits", touched}, {"hits_only_here", alone}, {"only_here", only}, {"hits_the_other_never_felt", unfelt}, {"never_felt", lost}};
            if (!close.slide.empty()) out["close"] = close.tell();
            report["players"][game]["ways"] = out;
            if (unfelt > std::max(1., touched * .02)) problem(game + " saw " + std::to_string(unfelt) + " of " + std::to_string(touched) + " hard crashes that did nothing to the other car in its driver's game");
            for (const auto &[what, w] : {std::pair{"close to him", &close}, std::pair{"far away", &far}}) {
                if (w->slide.size() < 600) continue;
                const double share = 100. * double(std::count_if(w->slide.begin(), w->slide.end(), [](double v) { return v > kSideways; })) / double(w->slide.size());
                if (share > limit.sideways_share) problem(game + " saw cars " + what + " drive sideways " + num(share) + "% of the time (limit " + num(limit.sideways_share) + "%): worst " + num(w->worst) + " degrees off its travel, " + who(w->worst_slot) + " at tick " + std::to_string(w->worst_tick));
                if (const double off = middle(w->off, .95); off > limit.off_path_m) problem(game + " saw cars " + what + " " + num(off) + " m beside the way their owner drove (limit " + num(limit.off_path_m) + " m, 95 of 100 steps)");
            }
        }
    }

    void results() {
        if (!ended && !players.empty() && !players[0].finished) return;
        Json out = Json::object();
        const Player &host = players[0];
        if (!host.finished) { problem("The host never showed a results table"); return; }
        out["rows"] = host.final.order.size();
        for (const auto &[slot, row] : host.final.order) if (row.place == 1) out["winner"] = row.name;
        Json rows = Json::array();
        int total = 0;
        for (size_t n = 1; n < players.size(); ++n) {
            const Player &p = players[n];
            if (p.gone) continue;
            if (!p.finished) { problem(p.game + " never showed a results table"); continue; }
            int here = 0;
            const auto row = [&](int slot, const std::string &what, const std::string &mine, const std::string &theirs) {
                ++total;
                if (rows.size() < 12) rows.push_back({{"player", p.game}, {"car", who(slot)}, {"what", what}, {"shows", mine}, {"host_shows", theirs}});
                if (!here++) problem("Results differ: " + p.game + " shows " + what + " " + mine + " for " + who(slot) + ", the host shows " + theirs);
            };
            for (const auto &[slot, r] : host.final.order) {
                const auto it = p.final.order.find(slot);
                if (it == p.final.order.end()) { row(slot, "no row", "nothing", "place " + std::to_string(r.place)); continue; }
                const Row &g = it->second;
                if (g.place != r.place) row(slot, "place", std::to_string(g.place), std::to_string(r.place));
                if (g.name != r.name) row(slot, "name", g.name, r.name);
                if (g.laps != r.laps) row(slot, "laps", std::to_string(g.laps), std::to_string(r.laps));
                if (g.status != r.status) row(slot, "state", g.status, r.status);
                if (std::abs(g.time - r.time) > .011) row(slot, "time", std::to_string(g.time), std::to_string(r.time));
            }
            if (p.final.order.size() > host.final.order.size()) row(-1, "rows", std::to_string(p.final.order.size()), std::to_string(host.final.order.size()));
            if (p.last_results != host.last_results) { ++total; problem(p.game + ": the list the host sent differs from the one shown to the host"); }
        }
        out["equal"] = total == 0;
        out["different_values"] = total;
        out["differences"] = rows;
        report["results"] = out;
    }

    const Json &a;
    Host &h;
    Line line;
    Limits limit;
    Clock::time_point began;
    std::string code;
    std::vector<Player> players;
    std::vector<std::string> problems, notes;
    std::map<std::tuple<std::string, std::string, int>, Differ> open, differences;
    Json report;
    double back = 0;
    int compared = 0;
    bool racing = false, ended = false;
};

// ---- another race every time -------------------------------------------------------------------
fs::path history_file() { return fs::temp_directory_path() / "eod-agent" / "qa" / "history.json"; }
Json history() {
    std::ifstream in(history_file());
    Json j = Json::parse(in, nullptr, false);
    return j.is_array() ? j : Json::array();
}
int used(const Json &past, const char *what, const Json &value) {   // how long ago: larger is longer
    int ago = 0;
    for (auto it = past.rbegin(); it != past.rend(); ++it, ++ago) if ((*it)[what] == value) return ago;
    return 1000;
}
template <class T> T least_used(const std::vector<T> &all, const char *what) {
    static std::mt19937 dice(std::random_device{}());
    const Json past = history();
    std::vector<T> best;
    int age = -1;
    for (const auto &v : all) {
        const int ago = used(past, what, Json(v));
        if (ago > age) { best.clear(); age = ago; }
        if (ago == age) best.push_back(v);
    }
    return best[std::uniform_int_distribution<size_t>(0, best.size() - 1)(dice)];
}
}  // namespace

Json set_race(const Json &a, Host &h) {
    race_tab(h);
    std::string track = a.value("track", ""), mode = a.value("mode", "");
    int cars = a.value("cars", 0);
    const auto after = [](const std::string &id) { return id.substr(id.find(':') + 1); };
    if (track.empty()) {
        std::vector<std::string> names;
        for (const auto &id : page(h, "track", {"track:"}, "")) names.push_back(after(id));
        if (names.empty()) fail("The track page is empty");
        track = least_used(names, "track");
    }
    page(h, "track", {"track:", "cmap:"}, track);
    race_tab(h);
    const auto here = state(h, "host").value("modes_here", std::vector<std::string>{});
    if (mode.empty()) {
        // Events that end by themselves with computer drivers.
        std::vector<std::string> names;
        for (const auto &m : here) if (m.find("Battle") == std::string::npos && m.find("Dare") == std::string::npos) names.push_back(m);
        if (names.empty()) fail("No mode to choose on " + track + ": name one");
        mode = least_used(names, "mode");
    } else if (mode.find(':') == std::string::npos && !here.empty()) {
        const auto it = std::find_if(here.begin(), here.end(), [&](const std::string &m) { return lower(m) == lower(mode) || (lower(mode) == "battle" && m.rfind("Battle", 0) == 0); });
        static const char *const party[] = {"tips", "infection", "destructionware", "fiesta roulette"};
        const bool is_party = std::any_of(std::begin(party), std::end(party), [&](const char *p) { return lower(mode).find(p) != std::string::npos; });
        if (it == here.end() && !is_party) fail("\"" + mode + "\" is not a mode of " + track + ". It has: " + Json(here).dump());
    }
    page(h, "mode", {"retail:", "preset:", "custom:"}, mode);
    race_tab(h);
    if (!cars) cars = least_used(std::vector<int>{24, 32, 48, 64, 80}, "cars");
    choose_option(h, "ai_bots", std::to_string(cars));
    if (a.contains("laps") && widget(ui(h, "host"), "laps")) {
        const std::string laps = std::to_string(a["laps"].get<int>());
        choose_option(h, "laps", laps);
    }
    const Json s = state(h, "host");
    Json out = {{"track", s["rules"].value("track", s.value("track", ""))}, {"mode", s["rules"].value("mode", "")}, {"cars", s["cars"]}, {"laps", s["rules"].value("laps", "")}, {"players", s["players"].size()}};
    if (lower(s.value("track", "")) != lower(after(track)) && track.find("cmap:") == std::string::npos) fail("The lobby went to " + out.dump() + " instead of " + track + ", " + mode);
    Json past = history();
    past.push_back({{"track", track}, {"mode", mode}, {"cars", cars}});
    if (past.size() > 60) past.erase(past.begin(), past.end() - 60);
    std::error_code ec;
    fs::create_directories(history_file().parent_path(), ec);
    std::ofstream(history_file()) << past.dump();
    if (a.value("start", false)) start(h);
    return out;
}

Json run(const Json &args, Host &host) { return Run(args, host).go(); }

Json brief(Json s) {
    if (!s.contains("standings")) return s;
    Json rows = Json::array();
    for (const auto &r : s["standings"]) if (rows.size() < 5 || r[6].get<bool>()) rows.push_back(r);
    s["standings"] = std::move(rows);
    return s;
}
}  // namespace agent_online_qa
