// results_screen.h - the Unified UI end-of-event results view (every car, 1..battle_layout::kMaxCars).
// Replaces the retail post-race screen ("You Finished Nth In The Event / Continue / View Replay"), whose
// awards record holds 20 finishers (eve_info 0x1314, clamps 0x200B8C / 0x200CE0 / 0x201BB8).
// Data: race_results::collect() (src/race_results.h) fills RaceResults from the game's own results struct.
// Drawn by frontend_draw::draw_results from overlay_frame (runtime/ui/overlay_core.cpp) while active().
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
};

enum class Kind : uint8_t { Race, Arena };  // Race: times and laps; Arena: derby/battle/special events (place only)

struct RaceResults {
    std::string track, event;
    Kind kind = Kind::Race;
    int laps_total = 0;
    bool aborted = false;      // quit mid-event: standings at the moment of quitting
    std::vector<Entry> entries;  // sorted by place
};

enum class Choice : uint8_t { None, Continue, Restart };

// Opens the results view over everything (game, hub). Thread-safe; replaces any open results.
void show(const RaceResults &results);
void hide();
bool active();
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

// "1st", "2nd", "23rd", "111th", "128th".
std::string ordinal(int n);

}  // namespace unified_results
