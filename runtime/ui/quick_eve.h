// quick_eve.h - an Eve of Destruction outside Career: several events on one track, one after the other, with points for
// every finishing place. The pages are in race_screens.cpp; Quick Race (play_ui.cpp) starts one. UI thread only.
#pragma once
#include <string>
#include <vector>

#include "results_screen.h"

namespace quick_eve {

constexpr int kMostEvents = 7;
enum class Stage { None, Build, Between, Racing };  // Build: putting your own together

struct Night {  // one event that is over
    std::string event;
    int place = 0, points = 0;  // place 0: skipped
};
struct Eve {
    std::string track;
    std::vector<std::string> events;
    std::vector<Night> nights;                  // the first player's, as many as are over
    float best_lap = -1;                        // the first player's, seconds
    std::vector<unified_results::Entry> table;  // eve_place, eve_points; place = points from the last event
};

Stage stage();
inline bool showing() { return stage() == Stage::Build || stage() == Stage::Between; }  // its page stands where Quick Race does
const Eve &now();
bool over();        // every event is done

void build();       // opens "My own Eve"
void begin(std::string track, std::vector<std::string> events);
void again();       // the same Eve from the start
void racing();      // the next event was started
void not_started(); // it could not start: back to the page before it
void took(const unified_results::RaceResults &r);  // that event is over
void same_names(unified_results::RaceResults &r);  // the game picks new names for every race: an Eve keeps those of its first
void skip();        // the player gets nothing for it, the others race on
void leave();

int points_for(int place);
// `count` different events out of `offered`, in a mixed order; repeats only when the track has fewer.
std::vector<std::string> mix(std::vector<std::string> offered, int count);
std::vector<std::string> split(const std::string &kept);  // Config::own_eve: "One|Two|Three"
std::string join(const std::vector<std::string> &events);

}  // namespace quick_eve
