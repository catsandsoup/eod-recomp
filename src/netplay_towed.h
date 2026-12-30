// What hangs behind a car online: the trailer of a trailer race, the second car of a chain race.
// Every computer lets it swing on its own hitch. Its driver's computer (the host for computer drivers) says where it
// hangs, seen from the car that pulls it, so the delay between two computers does not matter. Only the host breaks
// hitches and damages trailers.
#pragma once
#include <cstdint>
#include <map>
#include <vector>

namespace netplay { struct Writer; struct Reader; }

namespace netplay_towed {
constexpr uint32_t kChainRace = 0x8000, kTrailerRace = 0x800;   // flags of the event type
constexpr size_t kRowsPerPage = 36;

struct Link { uint32_t slot = 0, car = 0; };        // the driver's seat and the car behind it
struct Row {
    uint8_t slot = 0, stage = 0;
    bool loose = false;
    float damage = 0;
    float pose[12] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0}, vel[3] = {};   // from the pulling car's seat; in the world once loose
};

// How many of a chain race's cars drive: the others are pulled.
constexpr uint32_t chain_drivers(uint32_t cars) { return (cars + 1) / 2; }
uint32_t towed_by(uint32_t car);                    // also after the hitch broke; 0 when it pulls nothing
bool read(const Link &link, Row &row);
void put(netplay::Writer &w, const Row &row);
bool get(netplay::Reader &r, Row &row);
// A second person in the car behind, in a chain race for pairs. The computer that drives the front car owns the pair: it
// simulates both cars and gets the rear person's pedals over the network. Without fresh pedals the car follows by itself.
struct Pedals { float steer = 0, gas = 0, brake = 0, handbrake = 0; bool reverse = false; };   // steer: 1 full right
inline constexpr uint64_t kPedalsLastUs = 1500000;
void put(netplay::Writer &w, const Pedals &p);
bool get(netplay::Reader &r, Pedals &p);
inline bool (*rear_drives)(uint32_t car) = nullptr; // asked in the pulled car's own step; true: its pedals are set
bool may_break(uint32_t car);                       // asked by the game before a hitch breaks

class Follower {
public:
    void reset() { rows_.clear(); }
    void hear(uint32_t tick, const Row &row);       // tick: the sender's, only to drop late ones
    // Before each world step. `place`: also move it (somebody else drives); `condition`: also take damage and breaks.
    void step(const Link &link, bool place, bool condition);
private:
    struct Entry { Row row; uint32_t tick = 0; int left = 0; bool fresh = false; float move[3] = {}, speed[3] = {}; };
    std::map<uint8_t, Entry> rows_;
};
}  // namespace netplay_towed
