// results_screen.h - the Unified UI end-of-event results view (every car, 1..battle_layout::kMaxCars).
// Replaces the retail post-race screen ("You Finished Nth In The Event / Continue / View Replay"), whose
// awards record holds 20 finishers (eve_info 0x1314, clamps 0x200B8C / 0x200CE0 / 0x201BB8).
// Data: race_results::collect() (src/race_results.h) fills RaceResults from the game's own results struct.
// Shown by race_screens.cpp while active().
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace frontend { struct Input; }

namespace unified_results {

enum class Status : uint8_t {
    Finished,    // crossed the line / completed the event
    Running,     // still racing when the event ended (did not finish)
    Wrecked,     // totalled or knocked out
    Quit,        // the event was abandoned before it ended
};

struct Entry {
    int place = 0;            // 1-based; equal places are ties (derby survival time)
    int slot = -1;            // grid slot 0..kMaxCars-1
    std::string driver, car;  // CarMgr::info names (+0xB8 / +0xF8)
    bool human = false;       // any human (local or remote)
    bool local = false;       // a player on this machine
    Status status = Status::Finished;
    float time_s = -1.0f;     // finish time (race classes), < 0 none
    float best_lap_s = -1.0f; // best lap (race classes), < 0 none
    int laps = -1;            // laps completed (race classes), < 0 none
    int flags = -1;           // Capture the Flag: flags brought home, < 0 other events
    int team = -1;            // Soccer: 0 or 1, < 0 other events
    int eve_place = 0;        // Career Eve standing after this event (0 none)
    int eve_points = -1;      // Career Eve points after this event (< 0 none)
};

// Events of two sides (Soccer, Gauntlet, Detention, Wrangling, Survival) and events in which nobody was better.
enum class Verdict : uint8_t { None, Won, Lost, Draw };  // for the first player of this machine
enum class Kind : uint8_t { Race, Arena };  // Race: times and laps; Arena: derby/battle/special events (place only)

struct RaceResults {
    std::string track, event;
    Kind kind = Kind::Race;
    int laps_total = 0;
    bool aborted = false;      // quit mid-event: standings at the moment of quitting
    std::vector<Entry> entries;  // sorted by place
    Verdict verdict = Verdict::None;
    int goals = -1, goals_against = -1;  // Soccer, < 0 other events
    // Career Eve event (src/session_start.cpp career hooks): the game waits for the choice. Accept = next event
    // (Continue after the last), Reset = quit the Eve (not after the last).
    int eve_event = 0, eve_events = 0;  // "EVENT k OF n"; 0 = not an Eve event
    bool eve_final = false;             // the Eve is complete
};

enum class Choice : uint8_t { None, Continue, Restart, Replay };

// Opens the results view over everything (game, hub). Thread-safe; replaces any open results.
void show(const RaceResults &results);
void hide();
bool active();
// The open view belongs to a waiting game loop (Career Eve): the overlay does not act on its choice.
bool game_owned();
void answer(Choice c);  // from the results page: closes the view
// "Watch the replay": src/race_replay.cpp plays it on the game thread, the results page draws over it.
struct Replay {
    enum class Command : uint8_t { None, PlayPause, Restart, NextCar, CarBefore, Camera, Stop };
    bool on = false, playing = false;
    int camera = 0;   // 0..4
    int slot = -1;    // the car being watched
    float at = 0;     // 0..1
};
Replay replay();
void replay_do(Replay::Command c);   // menu
void replay_begin();                 // game thread, as the next three
Replay::Command replay_take();
void replay_say(const Replay &now);
void replay_end();
// The page may offer the replay: the game waits at the end of the race, which is still loaded.
void allow_replay(bool on);
bool replay_allowed();
// The player's decision (Accept = Continue, Reset = Restart), consumed once. Lifecycle polls this after show().
Choice take_choice();

// Overlay side (runtime/ui/overlay_core.cpp): input and a snapshot to draw.
void update(const frontend::Input &in);
struct View {
    RaceResults results;
    int scroll = 0;     // first visible entry
    int focus = 0;      // highlighted entry
};
bool view(View &out);   // false when not active
void set_scroll(int first_visible, int visible_rows);

// Career Choose Eve (replaces the retail Eve list 0x3712D0, its Enter/Back screen 0x372000 and its "Drive which
// car?" screen 0x36C0E8, opened by the Choose Eve area 0x3711E8; src/hle_career.cpp): the game loop opens a pick
// and waits; the Unified UI CAREER tab lists the options. Answer: an option id, or -1 (back; also when the menu
// closes).
struct PickOption {
    int id = -1;                  // Eve index (0x3C4D08 + eve * 0x84) or garage slot
    std::string name, value, help;
    std::string track;            // its picture ("" none)
    uint32_t car = 0;             // its portrait (vehicle number)
    bool now = false;             // the one being driven
};
struct PickScreen {
    std::string title, note;      // note: shown when there is nothing to choose
    bool cars = false;            // garage cars, not Eves
    std::vector<PickOption> options;
    int start = 0;  // the option highlighted first
};
void eve_pick_open(const PickScreen &screen);  // game thread
bool eve_pick_active();
bool eve_pick_take_open();       // overlay: true once after eve_pick_open (opens the menu on the CAREER tab)
PickScreen eve_pick_screen();
void eve_pick_answer(int id);    // overlay: closes the pick
bool eve_pick_take(int &id);     // game thread: true once answered
// Answered, and the page still stands while the game runs on to its next choice (or closes the menu).
bool eve_pick_closing();
void eve_pick_closed();

// "1st", "2nd", "23rd", "111th", "128th".
std::string ordinal(int n);

}  // namespace unified_results
