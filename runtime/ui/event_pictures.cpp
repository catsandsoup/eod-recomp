#include "event_pictures.h"

#include "menu_pictures.h"
#include "special_events.h"

#include <iterator>

namespace event_pictures {
namespace {
struct Pick { const char *name, *picture; };
// By dare id. The film positions are the disc's own (each starts a key frame).
constexpr const char *kDares[] = {
    "", "menu:dare1", "film:DERBBA@19841038", "menu:dare3", "menu:dare4", "menu:dare5", "menu:dare6", "menu:dare7", "menu:dare8", "menu:dare9", "film:FLAG@11255822",
    "menu:dare11", "film:CHAIN@30588942", "menu:dare13", "menu:dare14", "film:CAMPER@45080590", "film:DERBST@4812814", "film:BUS@27901966", "menu:dare18", "film:FLAG@35954702", "menu:dare20",
    "menu:dare21", "film:BUS@15552526", "menu:dare23", "film:BOAT@52609038", "film:FLAG@18780174", "menu:dare26", "menu:dare27", "menu:dare28", "film:SOCCER@29507598", "menu:dare30"};
constexpr Pick kEvents[] = {
    {"Battle", "menu:battle"}, {"No-Rules Race", "menu:norules"}, {"Figure-8", "menu:figure8"}, {"Figure-8 Jump Race", "menu:figure8jump"}, {"Jump Race", "menu:jump"},
    {"Knock-Out", "menu:knockout"}, {"Last Man Race", "menu:lastman"}, {"Suicide Race", "menu:suicide"}, {"School Bus Race", "film:BUS@59043854"}, {"Trailer Race", "film:CAMPER@34873358"},
    {"Chain Race", "film:CHAIN@32731150"}, {"Whip Around Race", "menu:whip"}, {"Flagpole Race", "film:FLAG@19316750"}, {"Forward-Backward Race", "film:BACKWARD@48304142"},
    {"Stop-and-Go Race", "menu:stopgo"}, {"Shortcut Race", "menu:shortcut"}, {"Point-To-Point Race", "menu:p2p"}, {"Demolition Derby", "film:DERBST@18771982"}, {"Push-Off", "menu:pushoff"},
    {"Red Rover", "menu:redrover"}, {"Survival", "menu:survival"}, {"Gauntlet", "menu:gauntlet"}, {"Detention", "menu:detention"}, {"Wrangling", "menu:wrangling"},
    {"Soccer Match", "film:SOCCER@12324878"}, {"Capture the Flag", "menu:ctf"},
    // the restored ones
    {"Stunt Man", "film:EXTREME@34893838"}, {"Jump Race, Old Course", "menu:oldjump"}, {"Backward Race", "film:BACKWARD@32731150"}, {"Reverse Race", "menu:reverse"},
    {"Figure-8 Trailer Race", "film:CAMPER@46698510"}};
constexpr const char *kParty[] = {"", "", "menu:tips", "menu:infection", "menu:destructionware", "menu:fiesta", "", "", "menu:crownrun", "menu:burnhay"};
constexpr const char *kPartyTracks[] = {"", "", "Kenyon", "Woodly", "Gilroy", "Mankato", "", "", "Gilroy", "Mankato"};

// Until its own photo is in runtime/ui/pictures, an event shows the track instead.
std::string ready(const std::string &picture, const std::string &track) {
    if (!picture.starts_with("menu:") || !menu_pictures::find(std::string_view(picture).substr(5)).empty()) return picture;
    return track.empty() ? "" : "menu:" + track;
}
}  // namespace

std::string dare(int id) { return id > 0 && id < int(std::size(kDares)) ? ready(kDares[id], dares::all()[id - 1].track) : ""; }
std::string event(const std::string &name) {
    for (const Pick &p : kEvents) if (name == p.name) return ready(p.picture, "");
    return {};
}
std::string party(int preset) { return preset > 0 && preset < int(std::size(kParty)) ? ready(kParty[preset], kPartyTracks[preset]) : ""; }
}  // namespace event_pictures
