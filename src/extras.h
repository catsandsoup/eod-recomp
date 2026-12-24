// extras.h - the films, prizes and credits of the game's own files, for Settings > Extras.
#pragma once
#include <string>
#include <utility>
#include <vector>

namespace extras {

struct Film { std::string file, title; int rank = 0; bool open = false; };  // rank: opens at this place in Career
struct Prize { std::string name; int points = 0; bool car = false, open = false; };

const std::vector<Film> &films(int career_rank);
const std::vector<Prize> &prizes();
int points();

// The original credits, line by line: the text and whether it is a heading. Empty until the game has read them.
const std::vector<std::pair<std::string, bool>> &credits();

// Films play in the game's own player, at Home only.
void play(const std::string &file);
void stop();
bool playing();
bool working();  // a film or the credits need the game to run on behind the menu

void at_home();  // game thread, each frame while Home waits: does what was asked above

}  // namespace extras
