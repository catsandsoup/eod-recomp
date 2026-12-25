#pragma once
// What an online lobby does between races: the waiting race a host drives until enough people are there, the countdown
// to the real one, and an online Eve (several events, points, votes, a champion). The host decides, every player
// receives State. No sockets, no game memory and no clock of its own: the session (netplay_session.cpp) gives Facts and
// carries out the answer. Times are microseconds of the host's clock.
#include "match_rules.h"
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace netplay::eve {
constexpr size_t kMostEvents = 7, kMostChoices = 3, kMostRows = 160;
constexpr int kLeastPeople = 2, kMostPeople = 16;
constexpr uint8_t kNoVote = 255;
constexpr uint64_t kSecond = 1000000;
constexpr uint64_t kJoinedUs = 30 * kSecond, kBetweenUs = 40 * kSecond, kReadyUs = 8 * kSecond, kGiveUpUs = 90 * kSecond;

struct Event {
    std::string track, contest;
    uint8_t preset = 0, ai = 0;
    match_rules::Rules rules{};
    bool operator==(const Event &) const = default;
};
struct Row {
    std::string name;
    bool person = false;
    uint16_t points = 0;
    uint8_t last = 0, wins = 0;     // last: points from the event before
};
struct Finish { std::string name; bool person = false; int place = 0, points = 0; };   // place 0: did not count
enum class Stage : uint8_t {
    Lobby,       // nothing is planned
    Waiting,     // a waiting race runs: it counts for nothing
    Countdown,   // the next race starts by itself
    Starting,    // the race before is closing, the next one follows at once
    Racing,      // a race that counts
    Over         // the Eve has its champion
};
struct State {
    Stage stage = Stage::Lobby;
    bool running = false;           // an Eve is on
    bool held = false;              // the host stopped the countdown
    bool auto_start = false, vote = true;
    uint8_t start_at = kLeastPeople, next = 0;
    uint32_t deadline_ms = 0;       // host clock, 0 = no countdown
    std::vector<Event> plan, choices;
    std::vector<uint8_t> votes;     // one count per choice
    std::string title;              // what the host calls the lobby
    std::vector<Row> table;         // best first
    std::vector<std::string> drivers;   // the computer drivers keep their names for the whole Eve, in grid order
    bool operator==(const State &) const;
};
std::vector<uint8_t> encode(const State &s);
bool decode(const uint8_t *data, size_t size, State &out);   // false: damaged or out of range, out is untouched

// Rides in packets of a bounded size: serial u32, page u8, pages u8, bytes.
constexpr size_t kPageBytes = 1100;
struct Pages {   // the receiving side
    uint32_t serial = 0;
    std::vector<std::vector<uint8_t>> parts;
    bool take(uint32_t from_serial, uint8_t page, uint8_t pages, const uint8_t *data, size_t size, std::vector<uint8_t> &whole);
};

struct Facts {
    uint64_t now = 0;
    int people = 1;                 // everyone in the lobby whose game can race, the host included
    int here = 0;                   // everyone in the lobby, also who is still downloading or on the way back; 0: as people
    int fresh = 0;                  // of those, how many are not in the race that runs now
    bool in_event = false;          // a race is starting, running or closing
    bool results = false;           // its results are on screen
    bool everyone_ready = false;    // every guest pressed Ready (and there is one)
    bool can_start = false;
};
enum class Do : uint8_t { Nothing, StartWaiting, StartReal, EndWaiting };

class Host {
public:
    State state;
    // Other events to vote for besides the planned one. Set by the session, which knows the tracks.
    std::function<std::vector<Event>(const Event &planned, size_t count)> others;

    Do step(const Facts &f);
    bool wait();                                    // the host wants to drive until people come. Again: stop wanting it
    bool waits() const { return waits_; }
    void started(bool real);                        // the session carried out a start, whoever asked for it
    void finished(const std::vector<Finish> &rows); // results of the race that runs now
    void ended(uint64_t now);                       // that race is gone; without finished() before, it was stopped
    bool waiting_race() const { return racing_ && !real_; }

    bool begin(uint64_t now);                       // starts the Eve that is planned
    void again();                                   // the same Eve from the start, not started yet
    void cancel();                                  // no Eve any more; the plan stays
    void skip(uint64_t now);                        // the next event does not happen
    void hold(uint64_t now);
    void replace(const Event &now_picked);          // the host changed the next race by hand
    void touched(uint64_t now);                     // the host is changing the race: not now
    void vote(uint32_t voter, uint8_t choice);      // kNoVote takes it back
    void forget(uint32_t voter);
    const Event *chosen() const;                    // what the next start plays, nullptr = whatever the lobby shows
    void adopt(const State &from, uint64_t now);    // this player took the lobby over from its old host

private:
    void offer();
    void countdown(uint64_t now, uint64_t length);
    void rank();
    std::vector<std::pair<uint32_t, uint8_t>> ballots_;
    uint64_t deadline_ = 0, give_up_ = 0, busy_until_ = 0;
    bool waits_ = false, racing_ = false, real_ = false, scored_ = false, came_ = false;
    Do then_ = Do::Nothing;                         // follows as soon as the lobby can start
};
}  // namespace netplay::eve
