// play_stats.h - play statistics, only after the player said yes (Config::play_stats). One row per player and day:
// counts under short keys such as "track:Anoka", never a name, chat, code, address, path or time of day.
// play_stats.cpp: the file, the row and the words. play_stats_watch.cpp: what is counted; called by the crash
// reporter's hooks and thread (src/crash_report_upload.cpp). Server: tools/crash_server/play_stats.sql.
// Header only for the engine: count("done:solo") from any thread; nothing happens while statistics are off.
#pragma once
#include <atomic>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <string_view>

namespace play_stats {

inline std::atomic<uint32_t> races{0};       // races begun since the start of the game
inline std::atomic<bool> in_race{false};
inline std::atomic<bool> available{false};   // a server is set and this is no test game: the player may be asked
inline void (*on_count)(const std::string &key, int n) = nullptr;
inline void count(const std::string &key, int n = 1) { if (on_count) on_count(key, n); }
inline void race_begins() { races.fetch_add(1, std::memory_order_relaxed); in_race = true; }
inline void race_ended() { in_race = false; }

using Counts = std::map<std::string, long long>;

// The local file. Not thread-safe; the owner is the reporter's thread.
class Book {
  public:
    // Off: the file and the random id in it are deleted, and everything below does nothing.
    void open(const std::string &file, bool on);
    bool on() const { return on_; }
    void add(const std::string &day, const std::string &key, long long n);   // a key that is no plain word is dropped
    void state(const std::string &day, const Counts &now);                   // replaces: garage, mods, Career
    void about(const std::map<std::string, std::string> &facts) { facts_ = facts; }   // version, os, gpu, screen, lang, pad
    std::string next(const std::string &today);   // the next row to send (JSON), the same one until answered(); "" = none
    void answered(bool forget);                   // it arrived, or will never be accepted
    void save();
    static constexpr int kPartsPerDay = 6, kKeepDays = 14, kMostKeys = 140;

  private:
    struct Day { Counts n, state; int part = 0; std::string send; };
    std::map<std::string, Day> days_;
    std::map<std::string, std::string> facts_;
    std::string file_, id_, asked_;
    bool on_ = false, changed_ = false;
};

bool good_key(std::string_view key);
std::string plain(std::string_view text, size_t most);     // letters, digits and simple signs only
std::string gpu_name(const std::string &text);             // the name alone out of crash_context::gpu
std::string pad_kind(const std::string &device);
std::string screen_class(int w, int h);
std::string join_reason(const std::string &error);         // one of a few fixed words
std::string ping_class(int ms);
std::string fps_class(int fps);
std::string cars_class(int cars);

// play_stats_watch.cpp
void start();                                              // hooks count()
void look();                                               // game thread, every two seconds
// The reporter's thread, every second. post: sends one row, answers the HTTP code, 0 = nobody there.
void tick(const std::string &folder, const std::string &version, const std::string &os, const std::function<long(const std::string &)> &post);
void save();                                               // the game closes

}  // namespace play_stats
