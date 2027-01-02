// play_stats_watch.cpp - what play_stats.h counts: looks at the game every two seconds, and takes count() calls.
#include "play_stats.h"

#include <cmath>  // before netplay_car.h, which needs it

#include "battle_layout.h"
#include "career_upgrades.h"
#include "crash_report_upload.h"
#include "live_link.h"
#include "mutator_presets.h"
#include "netplay_hooks.h"
#include "netplay_session.h"
#include "session_start.h"
#include "special_events.h"
#include "workshop_service.h"
#include "../runtime/core/config.h"
#include "../runtime/core/crash_context.h"
#include "../runtime/gs/gs.h"
#include "../runtime/mods/mod_library.h"
#include "../runtime/ui/overlay.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <mutex>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__APPLE__)
#include <CoreFoundation/CoreFoundation.h>
#endif
#include "../runtime/core/memory.h"  // last: it defines short macros

namespace play_stats {
namespace {
using Clock = std::chrono::steady_clock;
using Phase = game_frontend::Snapshot::Phase;
constexpr int kYes = 1;  // Config::play_stats

struct Race { std::string kind, track_file; Counts counts; };  // one that began: its counts are complete but for mods

struct Watch {
    std::mutex mu;  // everything the game's threads hand over
    std::vector<std::pair<std::string, long long>> counts;
    std::vector<Race> races;
    Counts garage;
    std::string pad = "keyboard";
    int width = 0, height = 0;
    std::mutex book_mu;  // tick() and save()
    Book book;
    std::string folder;
    int open = -1;       // the choice the book was opened with
    std::atomic<bool> on{false};
};
Watch &w() { static Watch *p = new Watch; return *p; }  // outlives every thread

void take(const std::string &key, int n) {
    Watch &s = w();
    if (!s.on) return;
    std::lock_guard lk(s.mu);
    if (s.counts.size() < 2000) s.counts.emplace_back(key, n);
}
std::string today() {
    const std::time_t t = std::time(nullptr);
    std::tm d{};
#ifdef _WIN32
    gmtime_s(&d, &t);
#else
    gmtime_r(&t, &d);
#endif
    char b[32];
    std::strftime(b, sizeof b, "%Y-%m-%d", &d);
    return b;
}
std::string language() {
    std::string name;
#ifdef _WIN32
    wchar_t v[LOCALE_NAME_MAX_LENGTH] = L"";
    if (GetUserDefaultLocaleName(v, LOCALE_NAME_MAX_LENGTH) > 0) for (int i = 0; v[i] && v[i] < 128; ++i) name += char(v[i]);
#elif defined(__APPLE__)
    if (CFArrayRef all = CFLocaleCopyPreferredLanguages()) {
        char b[32] = "";
        if (CFArrayGetCount(all) > 0 && CFStringGetCString(static_cast<CFStringRef>(CFArrayGetValueAtIndex(all, 0)), b, sizeof b, kCFStringEncodingUTF8)) name = b;
        CFRelease(all);
    }
#else
    if (const char *v = std::getenv("LANG")) name = v;
#endif
    name = name.substr(0, name.find_first_of("-_."));
    return name.size() == 2 || name.size() == 3 ? name : "";
}

// ---- known names only ----------------------------------------------------------------------------------------------
// The disc's own names, or "own": a mod or a home-made mode can carry any text its maker typed.
std::string track_name(const game_frontend::Snapshot &s, const std::string &track) {
    for (size_t i = 0; i < s.retail_tracks.size(); ++i)
        if (s.retail_tracks[i] == track) return i < s.retail_track_notes.size() && !s.retail_track_notes[i].empty() ? "" : track;  // "": a mod, named by tick() if published
    return "own";
}
std::string mode_name(const game_frontend::Snapshot &s, const std::string &event, int preset) {
    if (preset == mutator::PRESET_CUSTOM_JSON) return "own";
    if (preset > 0) {
        for (const auto &m : s.modes) if (m.preset_id == preset && !m.is_custom_json) return m.name;
        return "own";
    }
    const std::string name = special_events::plain_name(event);
    const auto same = [](const std::string &a, const std::string &b) { return a.substr(0, a.find(" (")) == b.substr(0, b.find(" (")); };
    for (size_t t = 0; t < s.retail_track_events.size(); ++t) {
        if (t < s.retail_track_notes.size() && !s.retail_track_notes[t].empty()) continue;
        for (const auto &e : s.retail_track_events[t]) if (same(e, name)) return e.substr(0, e.find(" ("));
    }
    return "own";
}
std::string car_name(uint32_t number, const std::string &model) {
    for (const auto &v : session_catalog::vehicles())
        if (number ? v.number == number : v.name == model) return v.is_modded ? "added car" : v.name;
    return "own";
}

// ---- the game thread -----------------------------------------------------------------------------------------------
enum class Net { Off, Joining, In };
struct Seen {
    Clock::time_point at{};
    uint64_t frames = 0;
    uint32_t race = 0;
    double carry = 0;
    Net net = Net::Off;
    std::string error, still_on;
    double still = 0;       // seconds without any change in a menu
    bool is_public = false, online_race = false, watching = false, first_race_recorded = false;
    int looks = 0;
};
void online(const game_frontend::Snapshot &s, Seen &was, int seconds) {
    const bool joining = s.phase == Phase::Connecting || s.phase == Phase::CheckingCompatibility;
    const bool in = !joining && s.phase != Phase::Offline && s.phase != Phase::Disconnected && s.phase != Phase::Error;
    if (in) {
        const std::string role = s.is_host ? "host:" : "guest:";
        if (was.net == Net::Joining && !s.is_host) take("join:ok", 1);
        if (was.net != Net::In) { take(role + "lobbies", 1); was.is_public = false; }
        was.net = Net::In;
        if (s.public_lobby && !was.is_public) { was.is_public = true; take(role + "public", 1); }
        if (seconds) take("s:online", seconds);
        for (const auto &p : s.players) if (p.is_me && !p.is_host && p.ping_ms && seconds) take("ping:" + ping_class(int(p.ping_ms)), seconds);
        using Stage = game_frontend::Ending::Stage;
        if (was.online_race && (s.ending.stage == Stage::IFinished || s.ending.stage == Stage::Results)) { was.online_race = false; take("done:online", 1); }
    } else if (joining) {
        if (was.net == Net::Off) was.net = Net::Joining;  // from In: the lobby moves to its next host
    } else {
        if (was.net == Net::Joining || (was.net == Net::Off && !s.error.empty() && s.error != was.error)) {
            take("join:" + (s.error.empty() ? "stopped" : join_reason(s.error)), 1);
            take("join:fail_stage", 1);
        }
        was.net = Net::Off;
        was.online_race = false;
    }
    was.error = s.error;
}
void race_began(const game_frontend::Snapshot &s, Seen &was) {
    Race r;
    const bool net = was.net == Net::In;
    const auto &match = session_pending_offline();
    std::string track, mode, car;
    was.online_race = false;
    if (net) {
        if (s.ending.spectator) { take("watched", 1); return; }
        std::string event;
        for (const auto &o : s.options) if (o.id == "mode") event = o.value;
        r.kind = "online";
        track = track_name(s, s.track_pic);
        mode = s.dare ? "Dare" : mode_name(s, event, s.mutator_draft.preset_id);
        car = car_name(s.car_pic, "");
        was.online_race = true;
        ++r.counts["people:" + std::to_string(std::max<size_t>(1, s.players.size()))];
        if (s.evening.running) ++r.counts["eve:online"];
        if (!s.is_host && !s.route.empty()) ++r.counts[s.route.find("relay") != std::string::npos ? "route:relay" : "route:direct"];
    } else if (session_in_career_eve()) {
        r.kind = "career";
        track = "Career";
        const auto *slot = eod::Garage_GetSlot(eod::Garage_GetActiveCarIndex());
        car = slot ? car_name(slot->vehicle_id, "") : "";
    } else if (match.active) {
        r.kind = match.humans > 1 ? "split" : "solo";
        track = match.custom_map_id.empty() ? track_name(s, match.track) : "own";
        mode = match.has_custom_mutator || !match.custom_gametype_id.empty() ? "own" : mode_name(s, match.event, match.gametype_preset);
        car = car_name(match.seat_vehicles[0], match.seat_cars[0]);
        if (match.humans > 1) ++r.counts["seats:" + std::to_string(match.humans)];
    } else return;
    r.track_file = crash_context::track;
    if (!was.first_race_recorded) {
        was.first_race_recorded = true;
        take("ui:first_race_start", 1);
    }
    ++r.counts["race:" + r.kind];
    if (!track.empty()) ++r.counts["track:" + track];
    if (!mode.empty()) ++r.counts["mode:" + mode];
    if (!car.empty()) ++r.counts["car:" + car];
    if (g_ram) ++r.counts["cars:" + cars_class(int(std::min<uint32_t>(ee_r32(0x00494D28u), battle_layout::kMaxCars)))];
    std::lock_guard lk(w().mu);
    if (w().races.size() < 100) w().races.push_back(std::move(r));
}

// ---- the reporter's thread -----------------------------------------------------------------------------------------
std::string stem(const std::string &path) {
    std::string s = path.substr(path.find_last_of("/\\") + 1);
    s = s.substr(0, s.find('.'));
    for (char &c : s) c = char(std::toupper((unsigned char)c));
    return s;
}
bool published(const workshop::Snapshot *shop, const std::string &id) {
    const auto *item = shop ? shop->find(id) : nullptr;
    return item && !item->versions.empty();
}
void take_race(Book &book, const std::string &day, Race r) {
    const auto shop = workshop::service().snapshot();
    const bool own_races = r.kind != "online";
    auto &library = eod::mods::global_library();
    std::string track;
    if (library.is_open()) for (const auto &m : library.list()) {
        if (!m.enabled) continue;
        bool has_track = false, this_track = false;
        for (const auto &f : m.m.files) {
            const bool trk = f.path.size() > 4 && stem(f.path) != "" && (f.path.ends_with(".TRK") || f.path.ends_with(".trk"));
            has_track |= trk;
            this_track |= trk && !r.track_file.empty() && stem(f.path) == stem(r.track_file);
        }
        if (this_track) track = published(shop.get(), m.m.id) ? "mod " + m.m.id.substr(0, 8) : "own";
        const bool used = has_track ? this_track : own_races && library.use_local() && m.m.kind != eod::mods::Kind::Music;
        if (used && published(shop.get(), m.m.id)) ++r.counts["used:" + m.m.id.substr(0, 8)];
    }
    if (r.counts.lower_bound("track:") == r.counts.end() || r.counts.lower_bound("track:")->first.rfind("track:", 0) != 0) ++r.counts["track:" + (track.empty() ? "own" : track)];
    for (const auto &[k, n] : r.counts) book.add(day, k, n);
}
Counts mods_now() {
    Counts out;
    auto &library = eod::mods::global_library();
    if (!library.is_open()) return out;
    const auto shop = workshop::service().snapshot();
    if (!shop || shop->online != workshop::Snapshot::Online::Ready) return out;  // which are published is not known yet
    for (const auto &m : library.list()) {
        const bool known = published(shop.get(), m.m.id);
        ++out[known ? "mods:published" : "mods:own"];
        if (known && m.enabled && out.size() < 45) out["mod:" + m.m.id.substr(0, 8)] = 1;
    }
    return out;
}
}  // namespace

void start() { on_count = take; }

void look() {
    static Seen was;
    Watch &all = w();
    if (!all.on) { was = {}; was.race = races; was.at = Clock::now(); return; }
    const auto at = Clock::now();
    const double passed = std::clamp(std::chrono::duration<double>(at - was.at).count(), 0.0, 5.0);
    const uint64_t frames = gs_drawn_frames();
    const int fps = passed > 0.5 && was.frames && frames >= was.frames ? int(double(frames - was.frames) / passed) : -1;
    was.at = at;
    was.frames = frames;
    was.carry += passed;
    const int seconds = int(was.carry);
    was.carry -= seconds;

    const auto s = netplay::session().snapshot();
    online(s, was, seconds);
    const bool racing = in_race;
    const uint32_t cars = g_ram ? ee_r32(0x00494D28u) : 0;
    if (const uint32_t now = races; now != was.race && (!racing || cars)) { was.race = now; race_began(s, was); }

    std::string screen, picked;
    std::vector<eod::live_link::UiWidgetNode> widgets;
    if (const auto tree = eod::live_link::ui_tree_provider()) tree(screen, widgets);
    for (const auto &x : widgets) if (x.selected) picked = x.id;
    std::string place = "menu";
    if (screen == "world_editor") place = "editor";
    else if (screen.rfind("garage", 0) == 0 || screen == "paint_studio") place = "paint";
    else if (racing) place = s.ending.spectator ? "watch" : "race";
    else if (screen == "unified_menu" && widgets.empty()) place = "shop";  // the Workshop draws itself (overlay_core.cpp)
    else if (was.net == Net::In) place = "lobby";
    else if (cars && screen == "gameplay") place = "roam";
    // A menu left open over lunch is not play.
    const std::string here = screen + "|" + picked;
    was.still = here == was.still_on && (place == "menu" || place == "lobby") ? was.still + passed : 0;
    was.still_on = here;
    if (seconds && was.still < 300) take("s:" + place, seconds);
    if (racing && screen == "gameplay" && fps > 0 && seconds) take("fps:" + fps_class(fps), seconds);

    if (was.looks++ % 15 == 0) {  // twice a minute: what changes slowly
        Counts garage;
        if (s.career.loaded) {
            garage["eves"] = s.career.events_done;
            garage["garage"] = s.career.garage_count;
            for (uint32_t i = 0; i < std::min<uint32_t>(eod::Garage_GetCarCount(), 16); ++i)
                if (const auto *slot = eod::Garage_GetSlot(i)) if (const std::string name = car_name(slot->vehicle_id, ""); name != "own") ++garage["has:" + plain(name, 28)];
        }
        const std::string pad = pad_kind(overlay_platform_device(0, nullptr));
        std::lock_guard lk(all.mu);
        if (!garage.empty()) all.garage = std::move(garage);
        all.pad = pad;
        overlay_platform_display(&all.width, &all.height);
    }
}

void tick(const std::string &folder, const std::string &version, const std::string &os, const std::function<long(const std::string &)> &post) {
    static long long second = 0, next_send = 20, wait = 600;
    static Counts mods;
    Watch &s = w();
    if (!available) return;
    std::unique_lock book(s.book_mu);
    const int want = g_config.play_stats == kYes;
    s.folder = folder;
    if (want != s.open) {  // off: the file and its id go
        s.book.open(folder + "/play_stats.json", want);
        s.open = want;
        s.on = want != 0;
        { std::lock_guard lk(s.mu); s.counts.clear(); s.races.clear(); s.garage.clear(); }
        if (want) take("starts", 1);
    }
    if (!want) return;
    ++second;
    std::vector<std::pair<std::string, long long>> counts;
    std::vector<Race> begun;
    Counts state;
    std::map<std::string, std::string> facts = {{"version", version}, {"os", os}, {"gpu", gpu_name(crash_context::gpu)}};
    {
        std::lock_guard lk(s.mu);
        counts.swap(s.counts);
        begun.swap(s.races);
        state = s.garage;
        facts["pad"] = s.pad;
        facts["screen"] = screen_class(s.width, s.height);
    }
    static const std::string lang = language();
    facts["lang"] = lang;
    s.book.about(facts);
    const std::string day = today();
    for (const auto &[k, n] : counts) s.book.add(day, k, n);
    for (auto &r : begun) take_race(s.book, day, std::move(r));
    if (second % 60 == 30 && !in_race) mods = mods_now();
    state.insert(mods.begin(), mods.end());
    if (!state.empty()) s.book.state(day, state);
    if (second % 15 == 0) s.book.save();
    // Soon after the start what is left of earlier days and sessions, then every hour; never beside a race.
    if (second < next_send || in_race) return;
    next_send = second + (second < 1200 ? 1200 : 3600);
    for (int i = 0; i < 4; ++i) {
        const std::string row = s.book.next(day);
        s.book.save();  // the same part number again after a crash: the server counts it once
        if (row.empty()) break;
        book.unlock();
        const long code = post(row);
        book.lock();
        if (g_config.play_stats != kYes) return;
        const bool ok = code >= 200 && code < 300, never = code == 400 || code == 413 || code == 422;
        std::fprintf(stderr, "[stats] play statistics: answer %ld\n", code);
        s.book.answered(ok || never);
        s.book.save();
        if (!ok && !never) { next_send = second + wait; wait = std::min(wait * 2, 14400ll); break; }
        wait = 600;
    }
}

void save() {
    Watch &s = w();
    if (!s.on) return;
    std::unique_lock book(s.book_mu, std::try_to_lock);
    if (!book) return;
    std::lock_guard lk(s.mu);
    const std::string day = today();
    for (const auto &[k, n] : s.counts) s.book.add(day, k, n);
    s.counts.clear();
    s.book.save();
}

}  // namespace play_stats
