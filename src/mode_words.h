// A mode's rules (match_script.h, as JSON text) as a page of settings: what can be changed, how it reads, one step up or
// down. Pure. The menu shows it; a mode is a GametypeConfig with `match` set, saved and sent to guests like any other.
#pragma once
#include <string>
#include <string_view>
#include <vector>

namespace mode_words {
struct Setting {
    std::string id, name, about, value;
    int part = 0;                  // 0 points and time, 1 drivers, 2 cars, 3 zone
    bool toggle = false;
    float meter = -1;              // 0..1, or less than 0 for none
};
extern const char *const kParts[4];

// The rules to start from for one of the game's events; "" for one whose own judge cannot be replaced (races, goals, flags).
std::string from(std::string_view event);
std::string check(const std::string &rules);                             // what is wrong with them, "" if nothing
std::vector<Setting> settings(const std::string &rules, int who);        // who: a role's number, -1 everybody
bool change(std::string &rules, int &who, std::string_view id, int by);  // false: no such setting, nothing changed
int changed(const std::string &from, const std::string &to);             // how many things differ
}  // namespace mode_words
