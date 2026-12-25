#pragma once
// Invite links. A lobby is shared as a web page, kPage#CODE; its button opens eod://join/CODE, which the computer
// hands to the game: as an argument (Windows), as a drop event (Mac), or passed on by a second copy to the running one.
#include <string>

namespace join_link {

inline constexpr const char *kPage = "https://catsandsoup.github.io/eod-mods/join/";

std::string web(const std::string &code);          // what a player pastes into Discord
std::string code_in(const std::string &link);      // the lobby code in an eod: link, empty when it is anything else
bool receive(const std::string &link);             // any thread; true: it was an invite, kept for three minutes
std::string waiting();                             // the code of that invite, empty when there is none
void done();

// Windows: a game that is already running takes the link and this copy closes. Always false elsewhere.
bool hand_over(int argc, char **argv);
// Windows: eod: links open this program. A Mac reads that from the app's Info.plist.
void register_program();

}  // namespace join_link
