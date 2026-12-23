#pragma once
// Events the disc holds but its race lists never offer: the thirty dares (championship Eves, four of them hidden even
// there) and the events that were cut before release.
//  - An event is known by its name everywhere (menus, lobbies, restarts): "Dare 10: Flagpole Race" or "Stunt Man".
//  - select() picks the one whose Eve joins the game's own list at the next Eve load, exactly like an added track
//    (src/mod_tracks.h). A dare uses the disc's own championship Eve, read by the game's own parser.
//  - Progress is honest: a dare is won only by winning it, whatever Unlock All opens. <user data>/saves/dares.json.
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace special_events {
bool known(const std::string &event);
// The name without "Dare 10: ", as pictures, rules and help know it.
std::string plain_name(const std::string &event);
// Guest thread. True when the choice changed, in which case the caller reloads the Eve tables.
bool select(const std::string &event, const std::string &track);
// Eve index of the selected event in the loaded tables, -1 when there is none.
int eve();

struct Restored { const char *name, *type; uint32_t type_id; const char *about; };
// Cut events a disc track has the course for.
std::vector<const Restored *> restored_on(const std::string &track);
const Restored *restored(const std::string &event);
const std::vector<const Restored *> &all_restored();
std::vector<std::string> tracks_of(const std::string &event);  // the disc tracks with a course for a cut event
}  // namespace special_events

namespace dares {
constexpr int kCount = 30, kMain = 26, kCircuits = 6;  // the last circuit holds the four the disc never shows
struct Dare {
    uint8_t id;               // 1..30
    uint8_t circuit, order;   // champion_page and display_order in the disc's event lists
    const char *name, *track, *car;
    uint16_t vehicle;
    uint8_t cars, laps;       // the original grid (you included) and laps; laps 0 = not a lap race
    const char *about;
};
const std::array<Dare, kCount> &all();
const char *circuit_name(int circuit);
const Dare *find(const std::string &event);  // "Dare 10: Flagpole Race"
std::string event_name(const Dare &d);

// How a dare is about to be played. The original settings are the defaults.
struct Setup {
    int humans = 1, ai = -1, laps = -1;
    int drivers = 0;          // -1 easier, 0 original, 1 harder
    std::vector<std::string> cars;  // model of each player on this machine
    bool cheats = false;      // turbo, chickens, invincibility or changed rules
};
std::string easier_because(const Dare &d, const Setup &s);  // "" when a win counts
void set_drivers(int drivers);  // for the next select()

struct Outcome {
    bool ready = false;
    int id = 0;
    int place = 0, cars = 0;          // where the best player here finished, of how many
    int winner = 0;                   // split-screen: the player who won, 1..4
    bool online = false;
    bool won = false, first = false;  // first: it was not won before
    std::string easier;               // why the win did not count
    std::vector<int> opened;          // circuits this win opened
    bool finished_all = false;        // this win completed the five circuits
};
void begin(const std::string &event, const Setup &s);  // the match being started ("" or another event: none)
// The race is over. Online the grid is only known now: it and the cheats then add to what made the dare easier.
struct Finish { int place = 0, cars = 0, player = 0; bool online = false, cheats = false; };
void finish(const Finish &f);
// The dare that has just been played or left, 0 = none; asked once, when the menu is back.
int take_played();
Outcome take_outcome();
Outcome outcome();

bool won(int id);
int won_count();              // of the 26
bool circuit_open(int circuit);
bool open(int id);
const Dare *next();           // the first open dare that is not won
}  // namespace dares

namespace feats {
constexpr int kCount = 8;
constexpr uint32_t kLostPrizeBit = 0x100;  // Precious Cars (one-hit wrecks): a prize on the disc that no feat gives
struct Feat {
    const char *name, *goal, *prize, *prize_about, *where;  // where: "dares", "race", "career"
    uint32_t bits;            // switch of the prize (mutator::FeatBits)
};
const std::array<Feat, kCount> &all();
bool done(int feat);
int done_count();
uint32_t mask();
void record(uint32_t bits);
// 0..1 progress towards a feat that is counted, with its text; {-1, ""} when it is not.
struct Progress { int have = -1, need = 0; };
Progress progress(int feat);
void check();                 // guest thread, race over: the game's own eight tests against the honest record
}  // namespace feats
