// career_saves.h - several Careers side by side. The one being played is always saves/profile.json (native_save.h); the
// others wait in saves/careers/<id>.json. Changing Career swaps only what belongs to it: options, points and prizes stay.
#pragma once
#include <string>
#include <vector>

namespace career_saves {

struct Save {
    std::string id, name;
    bool current = false;
    bool fresh = false;  // nothing saved yet: driving it starts a new Career
    int rank = 100, money = 0, cars = 0, eves = 0;
    long long played = 0;  // seconds since 1970, 0 = never
};

// Every Career, oldest first. Read again when a file changed; cheap to call each frame.
const std::vector<Save> &list();
const Save &current();
int money();  // of the Career being played, this moment
int rank();   // the same, 1 = best
int shown_rank(const Save &save);  // as the dial in the town shows it once that save is played

// Only while no Career is being driven (the game's memory is loaded again). False: nothing changed, `why` says it plainly.
bool load(const std::string &id, std::string &why);
bool start_new(std::string &why);
bool copy(const std::string &id, std::string &why);
bool rename(const std::string &id, const std::string &name, std::string &why);
bool remove(const std::string &id, std::string &why);  // never the only one

// Every pump of the menus: in the town, saves by itself soon after money, cars, parts, rank or Eves changed.
void autosave_tick();

}  // namespace career_saves
