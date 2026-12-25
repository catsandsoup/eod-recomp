#include "netplay_referee.h"

#include "battle_layout.h"
#include "core/memory.h"
#include "netplay_car.h"

#include <algorithm>
#include <bit>

namespace netplay_referee {
namespace {
constexpr uint32_t kRedRover = 0x08882213, kSoccer = 0x18000215, kSurvival = 0x1800421C, kPushOff = 0x18802220, kKnockOut = 0x18802221,
                   kGauntlet = 0x4214, kPointToPoint = 0x08000217, kWrangle = 0x0880421A, kDetention = 0x09002223,
                   kTrailer = 0x2B02, kCapture = 0x18006222, kDerby = 0x1880221E;
constexpr uint32_t kGauntletSlot = 0x003CD584, kDetentionSlot = 0x003CD8F4, kSoccerBall = 0x003CD5B0;
constexpr uint32_t kSurvivalOver = 4476;

bool fits(uint32_t p, uint32_t bytes) { return p && !(p & 3u) && p < EE_RAM_SIZE - bytes; }
uint32_t referee() {
    const uint32_t m = ee_r32(kMasterPtr);
    return fits(m, 0x9000) ? m : 0;
}
}  // namespace

std::vector<Region> regions(uint32_t type) {
    const uint32_t m = referee();
    std::vector<Region> out;
    if (!m) return out;
    const auto add = [&](uint32_t address, uint32_t bytes) { if (fits(address, bytes)) out.push_back({address, bytes / 4}); };
    const auto table = [&](uint32_t pointer_at, uint32_t count_at, uint32_t row) {
        add(ee_r32(pointer_at), std::min(ee_r32(count_at), battle_layout::kMaxCars) * row);
    };
    // Offset 0 is the object's type. Tables hang off pointers and lie somewhere else on every computer.
    switch (type) {
    case kRedRover:     add(m + 4, battle_layout::kFootballMasterSize - 4); table(m + 8, m + 12, 16); break;
    case kSoccer: {     // two teams of five; the last three words of a player say where its driver is heading: not score
        uint32_t from = m + 4;
        for (uint32_t team = 0; team < 2; ++team) for (uint32_t i = 0; i < 5; ++i) {
            const uint32_t heading = m + 0xC8 + team * 0x6F0 + i * 0x15C + 0x14C;
            add(from, heading - from);
            from = heading + 12;
        }
        add(from, m + 0xEA4 - from);                // then the spot this computer's own picture points at
        add(m + 0xEB0, 0xF18 - 0xEB0);
        break;
    }
    case kSurvival:     add(m + 4, 0x1294 - 4); table(m + 4, m + 8, 12); break;
    case kDerby: case kPushOff: case kKnockOut: add(m + 4, battle_layout::kKillDerbySize - 4); break;
    case kGauntlet:     add(m + 4, 0x14); add(kGauntletSlot, 4); break;
    case kPointToPoint: add(m + 0x6AE4, battle_layout::kP2PSize - 0x6AE4); break;   // before it: the course itself
    case kWrangle:      add(m + 4, battle_layout::kWrangleMasterSize - 4); table(m + 0x1C, m + 0x20, 12); break;
    case kDetention:    add(m + 4, 0x20); table(m + 4, m + 8, 16); break;
    case kTrailer:      add(m + 4, battle_layout::kTrailerMasterSize - 4); break;
    case kCapture:      add(m + 0x8028, 0x20); table(m + 0x802C, m + 0x8030, 12); break;
    default: break;
    }
    return out;
}

std::vector<uint32_t> capture(const std::vector<Region> &where) {
    std::vector<uint32_t> out;
    for (const auto &r : where) for (uint32_t i = 0; i < r.words; ++i) out.push_back(ee_r32(r.address + 4 * i));
    return out;
}

void write(const std::vector<Region> &where, size_t word, uint32_t value) {
    for (const auto &r : where) {
        if (word < r.words) { ee_w32(r.address + 4 * static_cast<uint32_t>(word), value); return; }
        word -= r.words;
    }
}

bool ended(uint32_t type) {
    const uint32_t m = referee();
    if (!m) return false;
    switch (type) {
    case kRedRover:     return ee_r32(m + 20) != 0;
    case kSoccer:       return ee_r32(m + 0xF04) == 7;
    case kSurvival:     return ee_r32(m + kSurvivalOver) != 0;
    case kDerby: case kPushOff: case kKnockOut: return ee_r32(m + battle_layout::kKillDerbyTail + 4) != 0;
    case kGauntlet:     return ee_r32(m + 4) < 2;
    case kPointToPoint: return ee_r32(m + 0x6AE4) != 0;
    case kWrangle:      return ee_r32(m + 20) == 2;
    case kDetention:    return ee_r32(m + 16) != 0;
    case kTrailer:      return ee_r32(m + battle_layout::kTrailerMasterTail + 0x0C) != 0;
    case kCapture:      return ee_r32(m + 0x8028) == 2;
    default:            return false;
    }
}

bool out_of_derby(uint32_t slot) {
    const uint32_t m = referee();
    return m && slot < battle_layout::kRaceMasterSlots && ee_r32(m + 8 + slot * 0x48 + 0x2C) != 0;
}

uint32_t cars_home(uint32_t type) {
    const uint32_t m = type == kPointToPoint ? referee() : 0;
    return m ? ee_r32(m + battle_layout::kP2PTail + 8) : 0;
}

// The ball is a plain body, far smaller than a car: only its place and speeds are at a car's offsets.
bool read_ball(uint32_t type, netplay_car::State &s) {
    const uint32_t b = type == kSoccer ? ee_r32(kSoccerBall) : 0;
    if (!fits(b, 0x1E0)) return false;
    const auto get = [&](uint32_t at, float *to, uint32_t count) { for (uint32_t i = 0; i < count; ++i) to[i] = std::bit_cast<float>(ee_r32(b + at + 4 * i)); };
    get(netplay_car::kPose, s.pose, 12); get(netplay_car::kVel, s.vel, 3); get(netplay_car::kAngVel, s.ang, 3);
    return netplay_car::valid_state(s);
}

void write_ball(const netplay_car::State &s) {
    const uint32_t b = ee_r32(kSoccerBall);
    if (!fits(b, 0x1E0) || !netplay_car::valid_state(s)) return;
    const auto put = [&](uint32_t at, const float *from, uint32_t count) { for (uint32_t i = 0; i < count; ++i) ee_w32(b + at + 4 * i, std::bit_cast<uint32_t>(from[i])); };
    put(netplay_car::kPose, s.pose, 12); put(netplay_car::kVel, s.vel, 3); put(netplay_car::kAngVel, s.ang, 3);
}

}  // namespace netplay_referee
