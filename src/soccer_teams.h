// Where a soccer player's seat is, for teams of any size, and where a team lines up.
// The original referee (0x14B1F0) keeps two teams of five seats inside itself and a list of 20 places. Those stay where
// they are; the players past the fifth and a longer list live in the same block, after its end.
#pragma once

#include <cstdint>
#include <vector>

namespace soccer_teams {
constexpr int32_t kInside = 5, kMostPerTeam = 64;
constexpr int32_t kReferee = 0xF18, kFirstSeat = 0xC4, kTeam = 0x6F0, kSeat = 0x15C, kTeamGoals = 0x7B0;
// Inside a seat: +0 driver record, +4 car, +8 start pose (0x44 bytes, -1 at +0x48 while unset), +0x14C goals.
constexpr int32_t kStart = 8, kGoals = 0x14C;

constexpr int32_t seat(int32_t referee, int32_t team, int32_t i) {
    return i < kInside ? referee + kFirstSeat + team * kTeam + i * kSeat : referee + kReferee + ((i - kInside) * 2 + team) * kSeat;
}
// The place of each car, by car.
constexpr int32_t places(int32_t referee, int32_t per_team) {
    return per_team * 2 <= 20 ? referee + 0xEB4 : referee + kReferee + (kMostPerTeam - kInside) * 2 * kSeat;
}
constexpr int32_t bytes(int32_t per_team) {
    return per_team <= kInside ? kReferee : kReferee + (kMostPerTeam - kInside) * 2 * kSeat + kMostPerTeam * 2 * 4;
}
// What a player beyond the fifth does: the five jobs of the original, again and again.
constexpr int32_t job(int32_t i) { return i % kInside; }

struct Spot { float out, side; };   // metres from the own goal towards the other, and across
// Places for `want` more players behind and beside the five of the original (rows 8 m deep, 4 m apart sideways).
// fits(out, side) says whether the field is there. Fewer than `want` come back when the half is full.
template <class Fits>
std::vector<Spot> line_up(int want, float half, Fits fits) {
    constexpr float kDeep = 6.5f, kAside = 4.0f;
    static constexpr Spot kOriginal[] = {{4, 0}, {8, 4}, {8, -4}, {12, 4}, {12, -4}};
    std::vector<Spot> spots;
    for (float out = 4; out + 3 < half && static_cast<int>(spots.size()) < want; out += kDeep) {
        for (int step = 0; step < 64 && static_cast<int>(spots.size()) < want; ++step) {
            const float side = static_cast<float>((step + 1) / 2) * (step & 1 ? kAside : -kAside);
            bool free = fits(out, side);
            for (const Spot &o : kOriginal) free = free && !((o.out - out < kDeep && out - o.out < kDeep) && (o.side - side < kAside - 0.1f && side - o.side < kAside - 0.1f));
            if (free) spots.push_back({out, side});
        }
    }
    return spots;
}
}  // namespace soccer_teams
