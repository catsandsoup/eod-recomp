// What every event is: who judges it, how it starts, when a car is out, what ends it and what decides the order.
// One table for the retail list (0x3C3A70, {type, key, name}) and the events cut from it; code asks here instead of
// comparing type codes. The questions at the bottom are answered from the running game, lap races included.
#pragma once

#include <cstddef>
#include <cstdint>
#include <iterator>

namespace events {

// The object 0x1D97B0 builds for the event (pointer 0x3CF194), only when type & 0x600. Lap races have none: the lap
// code (0x1B9650) and the race order (0x1B7560) judge them.
enum class Referee : uint8_t { None, Trailer, RedRover, Gauntlet, Soccer, King, PointToPoint, Wrangling, Survival, Derby,
                               Capture, Detention, Battle, FreeRoam, OldDerby, Jump };
// 0x1D92A8 asks the referee (method +0x64) and falls back to the track's grid.
enum class Start : uint8_t { Grid = 1, Outline /* round the arena */, Line /* side by side across a course */, HeadStart /* the hunted 80 m ahead */,
                             Sides /* the hunted opposite the others */, Teams, Points /* the event's own places */ };
enum class Out : uint8_t { Wrecked = 1, LastOfLap, NoHits /* wrecked, idle or outside the ring */, Home /* home or wrecked */, Scored,
                           Detached /* lost its trailer */, Never /* all in until the end, or back after a respawn */ };
enum class Finish : uint8_t { Laps = 1, LastCar, Hunted /* wrecked or home */, AllHome, Clock, Score, Player };
enum class Order : uint8_t { Track = 1 /* laps, then distance */, Points /* the referee's places */, Sides /* winners and losers */, Alone };
// Who closes the event online: the referee, or the host's own count of cars home, out and alive.
enum class Online : uint8_t { Native, Race, Derby, Battle, LastMan };
enum class Rig : uint8_t { Car, Trailer, Chain };

struct Contract {
    uint32_t type;
    const char *name;
    Referee referee;
    Start start;
    Out out;
    Finish finish;
    Order order;
    Online online;
    Rig rig = Rig::Car;
};

inline constexpr Contract kContracts[] = {
    // Lap races. The first one stands for any type nobody knows.
    {0x00002110, "No-Rules Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x00008125, "Chain Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race, Rig::Chain},
    {0x00003904, "Egg Trailer Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race, Rig::Trailer},
    {0x01002105, "Figure-8", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x01002906, "Figure-8 Trailer Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race, Rig::Trailer},
    {0x00042108, "Forward-Backward Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x02002109, "Backward Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x0001210A, "Suicide Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x0010210B, "Shortcut Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x0002210C, "Flagpole Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x0020210D, "Reverse Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x0000210E, "Jump Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x0100210F, "Figure-8 Jump Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x00402112, "Stop-and-Go Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x00142928, "Everything Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race, Rig::Trailer},   // src/special_events.cpp
    {0x00042119, "Whip Around Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x0000011F, "School Bus Race", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Race},
    {0x00082118, "Last Man Race", Referee::None, Start::Grid, Out::LastOfLap, Finish::LastCar, Order::Track, Online::LastMan},
    {0x00000127, "Eve Win", Referee::None, Start::Grid, Out::Wrecked, Finish::Laps, Order::Track, Online::Native},
    // Judged by a referee.
    {0x00002B02, "Trailer Race", Referee::Trailer, Start::Grid, Out::Detached, Finish::Laps, Order::Points, Online::Race, Rig::Trailer},
    {0x08882213, "Red Rover", Referee::RedRover, Start::Line, Out::NoHits, Finish::LastCar, Order::Points, Online::Native},
    {0x00004214, "Gauntlet", Referee::Gauntlet, Start::HeadStart, Out::Never, Finish::Hunted, Order::Sides, Online::Native},
    {0x18000215, "Soccer Match", Referee::Soccer, Start::Teams, Out::Never, Finish::Clock, Order::Points, Online::Native},
    {0x18800216, "King of the Ring", Referee::King, Start::Grid, Out::Never, Finish::Clock, Order::Points, Online::Native},
    {0x08000217, "Point-To-Point Race", Referee::PointToPoint, Start::Line, Out::Home, Finish::AllHome, Order::Points, Online::Native},
    {0x0880421A, "Wrangling", Referee::Wrangling, Start::Sides, Out::Wrecked, Finish::Clock, Order::Sides, Online::Native},
    {0x1800421C, "Survival", Referee::Survival, Start::Points, Out::Never, Finish::Clock, Order::Sides, Online::Native},
    {0x1880221E, "Demolition Derby", Referee::Derby, Start::Outline, Out::NoHits, Finish::LastCar, Order::Points, Online::Derby},
    {0x18802220, "Push-Off", Referee::Derby, Start::Outline, Out::NoHits, Finish::LastCar, Order::Points, Online::Native},
    {0x18802221, "Knock-Out", Referee::Derby, Start::Outline, Out::NoHits, Finish::LastCar, Order::Points, Online::Native},
    {0x18006222, "Capture the Flag", Referee::Capture, Start::Points, Out::Never, Finish::Score, Order::Points, Online::Native},
    {0x09002223, "Detention", Referee::Detention, Start::Sides, Out::Home, Finish::AllHome, Order::Sides, Online::Native},
    {0x18000224, "Battle", Referee::Battle, Start::Points, Out::Never, Finish::Score, Order::Points, Online::Battle},
    {0x08000226, "Driving Around", Referee::FreeRoam, Start::Points, Out::Never, Finish::Player, Order::Alone, Online::Native},
    // On the disc, not in its list. Stunt Man's score keeper is no referee: 0x3CF1A0, one person alone (0x1D99A8).
    {0x0C00011B, "Stunt Man", Referee::None, Start::Grid, Out::Never, Finish::Clock, Order::Alone, Online::Native},
    {0x00000403, "Jump for Dough", Referee::Jump, Start::Points, Out::Never, Finish::Score, Order::Points, Online::Native},
    {0x0800041D, "Accuracy Jump", Referee::Jump, Start::Points, Out::Never, Finish::Score, Order::Points, Online::Native},
    {0x18882201, "Old Derby", Referee::OldDerby, Start::Outline, Out::NoHits, Finish::LastCar, Order::Points, Online::Native},
    {0x18882207, "Old Derby 2", Referee::OldDerby, Start::Outline, Out::NoHits, Finish::LastCar, Order::Points, Online::Native},
    {0x18882211, "Old Derby 3", Referee::OldDerby, Start::Outline, Out::NoHits, Finish::LastCar, Order::Points, Online::Native},
};

// The event with exactly this type; null for one nobody knows.
constexpr const Contract *find(uint32_t type) {
    for (const Contract &c : kContracts) if (c.type == type) return &c;
    return nullptr;
}
// Always an answer. The low byte numbers the events, the rest are flags: it is enough where only that is known.
constexpr const Contract &of(uint32_t type) {
    if (const Contract *c = find(type)) return *c;
    for (const Contract &c : kContracts) if ((c.type & 0xFFu) == (type & 0xFFu)) return c;
    return kContracts[0];
}

// ---- The running event (src/event_contract.cpp) ----
const Contract &running();
uint32_t referee();                // its object, 0 in a lap race
bool over();                       // the referee has blown the whistle; a lap race has none that could
bool still_in(uint32_t slot);      // before the green light nobody is, with a referee; in a lap race everybody

}  // namespace events
