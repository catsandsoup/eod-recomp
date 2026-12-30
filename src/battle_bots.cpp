// Native Battle participant and weapon construction bridges. These hooks run
// during session creation; they do not advance physics, weapons or the clock.
#include "battle_bots.h"
#include "decomp_battle_ai.h"
#include "decomp_battle_roster.h"
#include "vfs/custom_map.h"
#include "netplay_hooks.h"
#include "netplay_invariants.h"
#include "mutator_hooks.h"
#include "mutator_presets.h"
#include "battle_driver.h"
#include "battle_events.h"
#include "battle_layout.h"
#include "eve_tracker.h"
#include "grid_spawn.h"
#include "mod_cars.h"
#include "event_contract.h"
#include "field_plan.h"
#include "ring_spawn.h"
#include "match_rules.h"
#include "session_start.h"
#include "special_chassis.h"
#include "visual_car_list.h"

#include "core/config.h"
#include "core/cpu.h"
#include "core/memory.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <array>
#include <vector>
#include <cmath>
#include <cstring>
#include <string>

extern "C" {
void f_00167C70_orig(void);
void f_00167A88_orig(void);
void f_001673B8_orig(void);
void port_0012AEF0(void);
void f_0017DE78(void);
void f_00227EE8(void);
void f_002CE180(void);
}

namespace {
constexpr uint32_t kBattle = 0x18000224;
constexpr uint32_t kEvent = 0x003CF19C;
constexpr uint32_t kHumanCount = 0x00439858;
constexpr uint32_t kWeaponCount = battle_layout::kWeaponRegistryCount;
constexpr uint32_t kWeaponScenes = battle_layout::kWeaponObjs;
constexpr uint32_t kWorldCount = 0x00495CAC;
constexpr uint32_t kWorldVisibleCount = 0x00495CB0;
constexpr uint32_t kWorldObjects = 0x00495CB4;
constexpr uint32_t kWorldVisibleObjects = 0x00495CB8;
bool ai_slots[battle_layout::kCapacity] = {};
uint32_t battle_description = 0; // session description of the Battle world built last
bool drawing_message = false;     // inside the native kill-message draw (0x166B50)

bool ram_object(uint32_t address, uint32_t size) {
    return address && !(address & 3) && size <= EE_RAM_SIZE && address <= EE_RAM_SIZE - size;
}

bool world_has_weapon_capacity() {
    // 20E360 allocates each object pointer array with 0x12C0 bytes (1200
    // entries); 2110D8 appends without checking capacity. Weapon registry is
    // relocated to battle_layout::kWeaponRegistry (kMaxCars x 12).
    return ee_r32(kWeaponCount) < battle_layout::kMaxCars &&
           ee_r32(kWorldCount) < 1200 && ee_r32(kWorldVisibleCount) < 1200 &&
           ram_object(ee_r32(kWorldObjects), 0x12C0) &&
           ram_object(ee_r32(kWorldVisibleObjects), 0x12C0);
}
} // namespace

bool any_ai_slot() {
    for (bool b : ai_slots) if (b) return true;
    return false;
}

bool battle_bots_is_ai_slot(uint32_t slot) {
    // Ownership is established at world construction. The settings UI promises
    // changes on the next event; disabling live must not strand latched inputs.
    return slot < battle_layout::kCapacity && ee_r32(kEvent) == kBattle &&
           ai_slots[slot] &&
           !(netplay_hooks::chicken_player_slot && netplay_hooks::chicken_player_slot(slot));
}

extern "C" void f_0012C158(void) {
    const uint32_t contest = arg_u32(0);
    const uint32_t contest_id = ram_object(contest, 4) ? ee_r32(contest) : 0xFFFFFFFFu;
    const uint32_t target = session_single_event_contest();
    if (target != 0xFFFFFFFFu && contest_id != target) {
        ret_s32(0);
        return;
    }
    const uint32_t humans = ee_r32(kHumanCount);
    const uint32_t event_type = ram_object(contest, 0x14) ? ee_r32(contest + 8) : 0;
    const bool battle = humans >= 1 && humans <= 4 && event_type == kBattle;
    const bool soccer_event = events::of(event_type).referee == events::Referee::Soccer;
    uint32_t max_drivers = netplay::max_drivers_for_event(
        event_type, battle_layout::kMaxCars);
    if (soccer_event) {
        max_drivers &= ~1u;   // two equal teams
    }
    // "Battle (4 AI)" / "Battle (8 AI)": the humans plus that many AI, within the
    // ten cars native 0x12C158 already allows two humans. Their participant
    // records fit the enlarged BattleMaster (battle_layout.h).
    const uint32_t ai = battle ? battle_events_ai_for_contest(contest) : 0;
    const bool fill = !ai && battle && g_config.battle_bots;
    const int override_ai = session_ai_override();
    const bool online = netplay_hooks::event_active && netplay_hooks::event_active();
    eod_battle_0012C158();
    // On open-world maps offline, automatically spawn 36 living-world AI cars (24 highway traffic/racing packs
    // + 12 Layer A venue race pool cars) unless an explicit positive ai= override or EOD_OPEN_WORLD_AI=0 is set.
    const auto cmap = eod::vfs::active_map();
    if (!online && battle && cmap && !cmap->visual_track.empty() && humans >= 1 && humans <= 4) {
        const char* env_ai = std::getenv("EOD_OPEN_WORLD_AI");
        const int want_ai = env_ai ? std::atoi(env_ai) : (override_ai > 0 ? override_ai : (g_config.offline_ai_bots > 0 ? g_config.offline_ai_bots : 36));
        if (want_ai > 0) {
            ret_s32(static_cast<int32_t>(std::min(humans + static_cast<uint32_t>(want_ai), max_drivers)));
            return;
        }
    }
    // Explicit EOD_DIRECT_START ai=<0..127|255> override: works on Battle AND any Race/Derby/Gauntlet
    // template so "Force Free Roam" (ai=0) spawns only the player car on that exact map variation,
    // ai=1..127 spawns the requested AI count, and ai=255 (fill-to-max) fills the grid with 2-slot
    // headroom for Pace/Ghost cars.
    if (override_ai >= 0 && humans >= 1 && humans <= 4) {
        const uint32_t remote = netplay_hooks::remote_humans ? netplay_hooks::remote_humans() : 0;
        uint32_t total = 0;
        if (override_ai == 255) {
            const uint32_t fill_cap = netplay::max_drivers_for_event(
                event_type, battle_layout::kMaxCars - 2u);
            total = std::max(std::min(humans + remote, max_drivers), std::min(fill_cap, max_drivers));
        } else {
            total = std::min(
                netplay::resolve_grid_driver_count(
                    humans, remote, override_ai, event_type, battle_layout::kMaxCars),
                max_drivers);
        }
        // The referee deals out pairs: an odd last car, a player in split-screen, would be in no team.
        if (soccer_event && !online) total += total & 1u;
        ret_s32(static_cast<int32_t>(total));
        return;
    }
    if (!online && g_config.offline_ai_bots > 0 && humans >= 1 && humans <= 4) {
        uint32_t total = 0;
        if (g_config.offline_ai_bots == 255) {
            const uint32_t fill_cap = netplay::max_drivers_for_event(
                event_type, battle_layout::kMaxCars - 2u);
            total = std::max(std::min(humans, max_drivers), std::min(fill_cap, max_drivers));
        } else {
            total = std::min(humans + static_cast<uint32_t>(g_config.offline_ai_bots), max_drivers);
        }
        if (soccer_event) total += total & 1u;
        ret_s32(static_cast<int32_t>(total));
        return;
    }
    // This is before 12AEF0 fills the DAVMap and 111E10/1116E0 resolve
    // driver/vehicle IDs and Human/AI types. Do not append blank car records.
    // Variant 1 is "Battle (1v1)": the humans only, never AI.
    if (ai) {
        // online: remote players are extra cars in the same world (puppets driven by their owners)
        const uint32_t remote = netplay_hooks::remote_humans ? netplay_hooks::remote_humans() : 0;
        ret_s32(static_cast<int32_t>(std::min(humans + remote + (ai == 1 ? 0 : ai), max_drivers)));
    }
    else if (fill) ret_s32(4);
}

extern "C" void f_0020FD48(void) {
    const uint32_t description = arg_u32(0);
    std::fill(std::begin(ai_slots), std::end(ai_slots), false);
    battle_description = description;
    battle_driver_reset();
    grid_spawn_reset();
    eod_battle_0020FD48();
    if (!ram_object(description, battle_layout::setup_off(0x9A8))) return;
    const bool battle = ee_r32(description + battle_layout::setup_off(0x9A4)) == kBattle;
    const uint32_t count = ee_r32(description + battle_layout::setup_off(0x98C));
    const bool online = netplay_hooks::event_active && netplay_hooks::event_active();
    // Run offline mutator construction BEFORE want_weapons evaluation so custom JSON
    // and launch-scoped PendingOfflineMatch modes set mutator_hooks::suppress_weapons in time.
    if (!online && mutator_hooks::on_offline_world_construct) {
        mutator_hooks::on_offline_world_construct(description);
    }
    const bool offline_suppress_weapons = !online && battle && !mutator_hooks::active && g_config.offline_gametype > 0 &&
        !mutator::preset_uses_weapons(static_cast<uint8_t>(
            std::clamp(g_config.offline_gametype, 0, static_cast<int>(mutator::preset_count()) - 1)));
    const bool want_weapons = !mutator_hooks::suppress_weapons && !offline_suppress_weapons;
    const bool online_weapons = online && want_weapons && (battle || netplay_hooks::rule(netplay_hooks::Chickens, false));
    const bool battle_ai = battle && count <= battle_layout::kCapacity &&
        (g_config.battle_bots || (!online && g_config.offline_ai_bots > 0) || count > 4 || session_ai_override() > 0 || online);
    // Trailer rows have no launchers. Visual car and weapon scene tables hold kCapacity slots.
    if (count && count <= battle_layout::kCapacity && (battle_ai || online_weapons)) {
        // Keep the original function's complete return context. Constructor calls
        // use its restored stack and preserve their native memory side effects.
        const EEState saved = g_ee;
        f_002CE180(); // same native suppression gate used at 210010
        const bool suppressed = g_ee.r[2].uw[0] != 0;
        g_ee = saved;
        // 227EE8 creates the scene now, but 213578/1758B8 queues physical creation.
        // Registry count may not grow until after this bridge returns, so each
        // queued constructor must reserve one of its kCapacity entries here.
        uint32_t reserved_weapon_count = ee_r32(kWeaponCount);
        uint32_t scenes = 0;
        for (uint32_t slot = 0; slot < battle_layout::kCapacity; ++slot)
            if (ee_r32(kWeaponScenes + 4 * slot)) ++scenes;
        reserved_weapon_count = std::max(reserved_weapon_count, scenes);
        for (uint32_t slot = 0; slot < count; ++slot) {
            const uint32_t record = description + 0x2C + slot * 0x78;
            if (ee_r32(record) != 0x51) continue;
            if (battle_ai) ai_slots[slot] = true;
            if (!want_weapons) continue;
            // A remote human uses an AI-type car on this machine; the original
            // constructor skips it even when Chicken Fight is enabled.
            if (!battle_ai && !(netplay_hooks::chicken_player_slot && netplay_hooks::chicken_player_slot(slot))) continue;
            if (suppressed || reserved_weapon_count >= battle_layout::kCapacity ||
                !ram_object(eod_visual_car_slot_read(kVisualCarSlots + 4 * slot), 0x654) ||
                ee_r32(kWeaponScenes + 4 * slot) || !world_has_weapon_capacity()) continue;

            g_ee.r[4].ud[0] = slot;
            g_ee.r[5].ud[0] = 0;
            f_0017DE78();
            const bool has_weapon = g_ee.r[2].uw[0] != 0;
            g_ee = saved;
            if (has_weapon) continue;

            // 210028 calls this for Human records only. Its native factory derives
            // launch offsets from the car model, creates the scene, and queues
            // physical weapon initialization with the proper owner ID.
            g_ee.r[4].ud[0] = slot;
            g_ee.r[5].ud[0] = 0x51;
            g_ee.r[6].ud[0] = record + 0x44;
            f_00227EE8();
            g_ee = saved;
            reserved_weapon_count = std::max(reserved_weapon_count + 1, ee_r32(kWeaponCount));
        }
    }
}

// Kill messages ("You killed %s.", "You were killed by %s.", ...). The native
// draw (0x166B50) names the other car with 0x119428(slot), which indexes the
// four 18-byte profile names at 0x437F9C by participant slot. That is right
// for humans in a native Battle, but an AI slot would show a profile name
// (slots 0-3) or whatever follows the table (slots 4 and up: "Basher", "A").
// While a Battle that has AI is drawing a message, a slot is named from its
// session description record (+4: the driver name 0x1116E0 resolved, the same
// native driver names the races show). Everything else keeps the native lookup.
extern "C" void f_00166B50(void) {
    drawing_message = true;
    eod_battle_00166B50();
    drawing_message = false;
}

extern "C" void f_00119428(void) {
    const uint32_t slot = arg_u32(0);
    if (drawing_message && any_ai_slot() && ee_r32(kEvent) == kBattle && slot < battle_layout::kCapacity &&
        ram_object(battle_description, battle_layout::setup_off(0x9A8)) && ee_r32(battle_description + battle_layout::setup_off(0x9A4)) == kBattle &&
        slot < ee_r32(battle_description + battle_layout::setup_off(0x98C))) {
        const uint32_t name = battle_description + 0x2C + slot * 0x78 + 4;
        if (ee_r8(name)) {
            static const bool trace = std::getenv("EOD_BATTLE_TRACE") != nullptr;
            if (trace) {
                char text[0x41] = {};
                for (uint32_t i = 0; i < 0x40 && ee_r8(name + i); ++i) text[i] = static_cast<char>(ee_r8(name + i));
                std::fprintf(stderr, "[BATTLE_MESSAGE] slot %u named '%s'\n", slot, text);
            }
            ret_s32(static_cast<int32_t>(name));
            return;
        }
    }
    eod_battle_00119428();
}

namespace {
void write_map_pose(uint32_t out, const eod::vfs::MapSpawn &spawn) {
    using Point = eod::vfs::MapPoint;
    const Point &up = spawn.normal;
    const double yaw = spawn.heading * (3.141592653589793 / 180.);
    auto cross = [](const Point &a, const Point &b) -> Point {
        return {a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0]};
    };
    Point right = cross(up, {float(std::sin(yaw)), 0, float(std::cos(yaw))});
    float length = std::hypot(right[0], right[1], right[2]);
    if (length < .00001f) {
        right = cross(up, {0, 1, 0});
        length = std::hypot(right[0], right[1], right[2]);
    }
    for (float &v : right) v /= length;
    const Point forward = cross(right, up);
    // The native transform adds 0.376m of clearance along the surface normal.
    Point position = spawn.position;
    for (size_t i = 0; i < 3; ++i) position[i] += .376f * up[i];
    for (const Point &row : {right, up, forward, position}) {
        for (float v : row) {
            uint32_t bits;
            std::memcpy(&bits, &v, 4);
            ee_w32(out, bits);
            out += 4;
        }
    }
    for (unsigned i = 0; i < 0x14; i += 4) ee_w32(out + i, 0);
}
}

// These are the three BattleMaster methods that construct and consume the
// fixed-size guest records. Map spawns live in the host-side, immutable mount.
extern "C" void f_00167A88(void) {
    auto map = eod::vfs::active_map();
    if (!map || !map->replace_retail_spawns) { eod_battle_00167A88(); return; }
    uint32_t master = arg_u32(0);
    ee_w32(master + battle_layout::kRespawnCount, 0);
    ee_w32(master + battle_layout::kSpawnIndex, 0);
}

// The original picks one of at most 16 return spots by the average distance to everybody. With a full grid somebody may
// still stand on it: then the spot with the most room is used, and when all of them are taken, where cars started counts too.
static void take_free_return_spot(uint32_t master, uint32_t returning) {
    constexpr uint32_t kFirst = 0x10, kStride = 0x44, kPosition = 0x24;
    constexpr float kClear = 7.0f * 7.0f;   // a bus and a car, end to end
    const uint32_t spots = std::min<uint32_t>(ee_r32(master + battle_layout::kRespawnCount), 16), count = std::min<uint32_t>(ee_r32(master + battle_layout::kCount), battle_layout::kCapacity);
    const auto place = [](uint32_t a) { const uint32_t x = ee_r32(a), z = ee_r32(a + 8); return ring_spawn::Point{std::bit_cast<float>(x), std::bit_cast<float>(z)}; };
    std::vector<ring_spawn::Point> cars, places;
    for (uint32_t slot = 0; slot < count; ++slot) {
        const uint32_t car = slot == returning ? 0 : ee_r32(battle_layout::kParticipantTable + 4 * slot);
        if (car && !(car & 3u) && car <= EE_RAM_SIZE - 0x1C34) cars.push_back(place(car + 0x88));
    }
    const uint32_t chosen = g_ee.r[2].uw[0];
    if (chosen < master + kFirst || chosen >= master + kFirst + spots * kStride) return;
    if (ring_spawn::roomiest(std::vector{place(chosen + kPosition)}, cars).clear2 >= kClear) return;
    for (uint32_t i = 0; i < spots; ++i) places.push_back(place(master + kFirst + i * kStride + kPosition));
    ring_spawn::Roomiest best = ring_spawn::roomiest(places, cars);
    if (best.clear2 < kClear) {
        std::vector<std::array<float, 12>> started;
        places.clear();
        for (uint32_t slot = 0; slot < count; ++slot)
            if (float pose[12]; grid_spawn_pose(slot, pose)) started.push_back(std::to_array(pose)), places.push_back({pose[9], pose[11]});
        if (const ring_spawn::Roomiest other = ring_spawn::roomiest(places, cars); other.clear2 > best.clear2) {
            const uint32_t out = battle_layout::kScratch + 0x100;   // read before anything else runs
            for (uint32_t i = 0; i < kStride / 4; ++i) ee_w32(out + 4 * i, i < 12 ? std::bit_cast<uint32_t>(started[static_cast<size_t>(other.place)][i]) : 0);
            g_ee.r[2].sd[0] = static_cast<int32_t>(out);
            std::fprintf(stderr, "[battle] all %u return spots are taken: car %u comes back where car %d started, %.1f m from the next car\n", spots, returning, other.place, std::sqrt(other.clear2));
            return;
        }
    }
    g_ee.r[2].sd[0] = static_cast<int32_t>(master + kFirst + static_cast<uint32_t>(best.place) * kStride);
}

extern "C" void f_001673B8(void) {
    auto map = eod::vfs::active_map();
    if (!map || !map->replace_retail_spawns) {
        const uint32_t master = arg_u32(0), returning = arg_u32(1);
        eod_battle_001673B8();
        take_free_return_spot(master, returning);
        return;
    }
    const auto &poses = map->battle_respawns.empty() ? map->grid_starts : map->battle_respawns;
    uint32_t master = arg_u32(0);
    uint32_t sequence = ee_r32(master + battle_layout::kSpawnIndex);
    ee_w32(master + battle_layout::kSpawnIndex, sequence + 1);
    // The caller consumes this guest pointer synchronously.
    uint32_t out = battle_layout::kScratch + 0x100;
    write_map_pose(out, poses[(uint64_t(sequence) + arg_u32(1)) % poses.size()]);
    g_ee.r[2].ud[0] = out;
}

// Initial Battle placement (vtable +0x64): native places car i on respawn record (rotation + i) % count;
// a mounted creator map places it on its own start poses. Cars past the record count land on an
// earlier car's record and are moved by the shared start-grid expansion (src/grid_spawn.cpp, 0x1D92A8).
extern "C" void f_00167C70(void) {
    const uint32_t out = arg_u32(1), index = arg_u32(2);
    auto map = eod::vfs::active_map();
    if (map && map->replace_retail_spawns && ram_object(out, 0x48)) {
        const auto &poses = map->grid_starts.empty() ? map->battle_respawns : map->grid_starts;
        write_map_pose(out, poses[index % poses.size()]);
        ee_w32(out + 0x44, 2);
        g_ee.r[2].ud[0] = 1;
        return;
    }
    eod_battle_00167C70();
}

// Capture the flag starts everybody in one line, 8 m apart: 128 cars would reach half a kilometre each way. The line ends
// after 20; the rest name a place on it again, so the start grid finds them ground near it (src/grid_spawn.cpp).
extern "C" void port_00165230(void);
extern "C" void f_00165230(void) {
    if (const uint32_t car = arg_u32(2); car >= 20 && car < battle_layout::kMaxCars) g_ee.r[6].ud[0] = car % 20;
    port_00165230();
}

namespace {
// Native vehicle/driver tables (0x12A508 / 0x12A560): 0x54-byte records.
// Vehicle: +4 number, +8 chassis name[32], +0x40 class (0 compact, 1 midsize,
// 2 muscle, 3 special). Driver: +4 number, +8 name.
constexpr uint32_t kVehicleTable = 0x003CBEE4, kVehicleCount = 0x00439704;
constexpr uint32_t kDriverTable = 0x003CBEE0, kDriverCount = 0x00439700;
constexpr uint32_t kRecordStride = 0x54;
constexpr uint32_t kHumanTable = 0x00439708; // humans' chosen vehicle numbers at +4, count 0x439858
constexpr uint32_t kMaxDistinctChassis = 6; // native races load up to eight
uint32_t mix_seed = 0x2545F491;

uint32_t next_random() { mix_seed = mix_seed * 1664525u + 1013904223u; return mix_seed >> 8; }

bool same_text(uint32_t a, uint32_t b, uint32_t size) {
    for (uint32_t i = 0; i < size; ++i) {
        const uint8_t x = ee_r8(a + i), y = ee_r8(b + i);
        if (x != y) return false;
        if (!x) return true;
    }
    return true;
}
} // namespace

uint32_t world_seat_chassis(uint32_t seat) {
    if (!ram_object(battle_description, battle_layout::setup_off(0x9A8)) || seat >= ee_r32(battle_description + battle_layout::setup_off(0x98C))) return 0;
    const uint32_t number = ee_r32(battle_description + 0x2C + seat * 0x78 + 0x6C), vehicles = ee_r32(kVehicleTable), n = ee_r32(kVehicleCount);
    if (n > 4096 || !ram_object(vehicles, n * kRecordStride)) return 0;
    for (uint32_t i = 0; i < n; ++i) if (ee_r32(vehicles + i * kRecordStride + 4) == number) return vehicles + i * kRecordStride + 8;
    return 0;
}

// Mixed classes for an added Battle (N AI) contest. Native 0x12AEF0 picks the
// event's drivers from the Eve's DAVMap, whose drivers all match the Eve's
// class, and 0x1116E0 then resolves each description record from its driver
// number (+0x68) and vehicle number (+0x6C): names, chassis, paint and the
// Human/AI type (0x12A220 matches the humans' numbers). Native events keep
// exactly that. For a Battle variant only, each AI record's numbers are set,
// just before 0x1116E0 runs, to another native driver with that driver's own
// vehicle (the same number in both native tables), drawn in turn from every
// class. Humans, record order and count, the DAVMap and every native event are
// untouched; each vehicle keeps its own physics and damage.
void battle_bots_mix_classes(uint32_t description) {
    if (!ram_object(description, battle_layout::setup_off(0x9A8))) return;
    const uint32_t count = ee_r32(description + battle_layout::setup_off(0x98C));
    const uint32_t vehicles = ee_r32(kVehicleTable), vehicle_count = ee_r32(kVehicleCount);
    const uint32_t drivers = ee_r32(kDriverTable), driver_count = ee_r32(kDriverCount);
    const uint32_t humans = ee_r32(kHumanCount);
    if (!count || count > battle_layout::kCapacity || humans > 4 || !vehicle_count || vehicle_count > 4096 ||
        !driver_count || driver_count > 4096 || !ram_object(vehicles, vehicle_count * kRecordStride) ||
        !ram_object(drivers, driver_count * kRecordStride)) return;
    std::vector<uint32_t> used, human_numbers;
    std::vector<uint32_t> chassis; // vehicle records whose chassis is already in this event
    uint32_t human_class = 1;
    auto vehicle_for = [&](uint32_t number) -> uint32_t {
        for (uint32_t i = 0; i < vehicle_count; ++i)
            if (ee_r32(vehicles + i * kRecordStride + 4) == number) return vehicles + i * kRecordStride;
        return 0;
    };
    auto note_chassis = [&](uint32_t vehicle) {
        for (uint32_t c : chassis) if (same_text(c + 8, vehicle + 8, 32)) return;
        chassis.push_back(vehicle);
    };
    for (uint32_t i = 0; i < humans; ++i) {
        const uint32_t number = ee_r32(kHumanTable + i * kRecordStride + 4);
        human_numbers.push_back(number);
        used.push_back(number);
        if (const uint32_t v = vehicle_for(number)) { human_class = ee_r32(v + 0x40) & 3; note_chassis(v); }
    }
    // Candidate pairs per class: a vehicle with a driver of the same number.
    std::array<std::vector<uint32_t>, 4> pool;
    for (uint32_t i = 0; i < vehicle_count; ++i) {
        const uint32_t v = vehicles + i * kRecordStride, number = ee_r32(v + 4), cls = ee_r32(v + 0x40);
        if (cls > 3 || !ee_r8(v + 8)) continue;
        for (uint32_t j = 0; j < driver_count; ++j) {
            const uint32_t d = drivers + j * kRecordStride;
            if (ee_r32(d + 4) == number && ee_r8(d + 8)) { pool[cls].push_back(v); break; }
        }
    }
    for (auto &candidates : pool)
        for (size_t i = candidates.size(); i > 1; --i) std::swap(candidates[i - 1], candidates[next_random() % i]);
    uint32_t turn = human_class + 1;
    for (uint32_t slot = 0; slot < count; ++slot) {
        const uint32_t record = description + 0x2C + slot * 0x78;
        if (std::find(human_numbers.begin(), human_numbers.end(), ee_r32(record + 0x68)) != human_numbers.end()) continue;
        uint32_t chosen = 0;
        for (uint32_t attempt = 0; attempt < 4 && !chosen; ++attempt) {
            for (const uint32_t v : pool[(turn + attempt) & 3]) {
                if (std::find(used.begin(), used.end(), ee_r32(v + 4)) != used.end()) continue;
                bool known = false;
                for (uint32_t c : chassis) known = known || same_text(c + 8, v + 8, 32);
                if (!known && chassis.size() >= kMaxDistinctChassis) continue;
                chosen = v;
                break;
            }
        }
        ++turn;
        if (!chosen) { used.push_back(ee_r32(record + 0x68)); continue; } // keep the native pick
        used.push_back(ee_r32(chosen + 4));
        note_chassis(chosen);
        ee_w32(record + 0x68, ee_r32(chosen + 4));
        ee_w32(record + 0x6C, ee_r32(chosen + 4));
    }
}

namespace {
uint32_t pending_mix = 0;
bool pending_field = false;
uint32_t davmap_contest = 0xFFFFFFFFu;  // contest of the roster 0x12AEF0 is building
}

// 0x12AEF0's 128-car fallback (tools/recomp.py inject 0x12B68C) skips chassis reserved for the humans.
extern "C" int eod_davmap_human_special(uint32_t chassis) {
    const uint32_t cp = davmap_contest < battle_layout::kContestCapacity
        ? battle_layout::kContestTable + davmap_contest * battle_layout::kContestStride : 0;
    return cp && ram_object(cp, 0x14) && special_chassis::drives(ee_r32(cp + 8), chassis);
}

extern "C" void f_0012AEF0(void) {
    const uint32_t contest = arg_u32(1);
    davmap_contest = contest;
    mod_cars_draw_roster(port_0012AEF0);
    pending_field = true;
    davmap_contest = 0xFFFFFFFFu;
    mix_seed ^= ee_r32(0x003CDACC) ^ (contest * 0x9E3779B9u);
    // The description for this roster is resolved next (0x112D48 -> 0x111E10 ->
    // 0x1116E0); any other roster build cancels a pending mix.
    const uint32_t cp = contest < battle_layout::kContestCapacity
        ? battle_layout::kContestTable + contest * battle_layout::kContestStride : 0;
    const uint32_t variant = cp ? battle_events_ai_for_contest(cp) : 0;
    const bool is_battle_cp = cp && ram_object(cp, 0x14) && ee_r32(cp + 8) == kBattle;
    const bool online = netplay_hooks::event_active && netplay_hooks::event_active();
    pending_mix = (variant > 1 || (is_battle_cp && (session_ai_override() > 0 || (!online && g_config.offline_ai_bots > 0)))) ? 1 : 0;
}

namespace {
// A grid past the roster repeats driver numbers (0x12AEF0's fill), so the field would show the same driver twice.
// Every repeat (driver number d, occurrence k >= 1 in participant order; the Eve standings key d | k << 10,
// src/eve_tracker.cpp) gets its own name: a first name and a last name from the retail driver table (0x3CBEE0, +8),
// combined, never a retail driver's full name and never another repeat's. The name is a pure function of (d, k) and
// the retail table: the same entrant keeps it for every event of an Eve, on every machine.
struct FieldNames {
    std::vector<std::string> first, last;
    std::vector<bool> taken;              // [first + last * first.size()]: a retail full name or handed out
    size_t free = 0;                      // combinations left
    std::vector<int> ids;                 // retail driver numbers, table order
    std::vector<std::vector<std::string>> by_occurrence;  // [k - 1][driver index]
    bool built = false;
};
FieldNames g_field_names;

std::string driver_text(uint32_t addr, uint32_t size) {
    std::string out;
    for (uint32_t i = 0; i < size; ++i) { const char c = static_cast<char>(ee_r8(addr + i)); if (!c) break; out += c; }
    return out;
}

void field_names_build() {
    FieldNames &f = g_field_names;
    const uint32_t table = ee_r32(kDriverTable);
    const uint32_t disc = mod_cars::disc_drivers();   // not those of installed mods: every computer must make the same names
    const int32_t count = static_cast<int32_t>(disc ? disc : ee_r32(kDriverCount));
    if (f.built || !ram_object(table, 1) || count <= 0) return;
    auto add = [](std::vector<std::string> &v, const std::string &x) { if (!x.empty() && std::find(v.begin(), v.end(), x) == v.end()) v.push_back(x); };
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t rec = table + static_cast<uint32_t>(i) * kRecordStride;
        const std::string name = driver_text(rec + 8, 64);
        f.ids.push_back(static_cast<int32_t>(ee_r32(rec + 4)));
        const size_t sp = name.find(' ');
        if (sp == std::string::npos) continue;  // one-word names (nicknames) belong to their driver alone
        add(f.first, name.substr(0, sp));
        add(f.last, name.substr(sp + 1));
    }
    f.built = !f.first.empty() && !f.last.empty();
    f.taken.assign(f.first.size() * f.last.size(), false);
    for (int32_t i = 0; f.built && i < count; ++i) {
        const std::string name = driver_text(table + static_cast<uint32_t>(i) * kRecordStride + 8, 64);
        const size_t sp = name.find(' ');  // a first name holds no space, so one combination spells each full name
        if (sp == std::string::npos) continue;
        const auto a = std::find(f.first.begin(), f.first.end(), name.substr(0, sp));
        const auto b = std::find(f.last.begin(), f.last.end(), name.substr(sp + 1));
        if (a != f.first.end() && b != f.last.end())
            f.taken[static_cast<size_t>(a - f.first.begin()) + static_cast<size_t>(b - f.last.begin()) * f.first.size()] = true;
    }
    f.free = static_cast<size_t>(std::count(f.taken.begin(), f.taken.end(), false));
}

// Occurrence k (>= 1) of driver number id; empty when the table has no such driver.
std::string field_name(int id, int k) {
    FieldNames &f = g_field_names;
    field_names_build();
    if (!f.built || k < 1) return {};
    const auto at = std::find(f.ids.begin(), f.ids.end(), id);
    if (at == f.ids.end()) return {};
    const size_t combos = f.first.size() * f.last.size();
    while (static_cast<int>(f.by_occurrence.size()) < k) {  // canonical order: occurrence, then table order
        const uint32_t occ = static_cast<uint32_t>(f.by_occurrence.size()) + 1;
        std::vector<std::string> row;
        for (size_t d = 0; d < f.ids.size(); ++d) {
            const uint32_t h = (static_cast<uint32_t>(f.ids[d]) * 2654435761u) ^ (occ * 40503u + 0x9E3779B9u);
            std::string name;
            if (f.free) {
                size_t c = h % combos;
                while (f.taken[c]) c = c + 1 < combos ? c + 1 : 0;
                f.taken[c] = true;
                --f.free;
                name = f.first[c % f.first.size()] + " " + f.last[c / f.first.size()];
            }
            if (name.empty())  // every combination used (a table of very few drivers): number the generation
                name = f.first[h % f.first.size()] + " " + f.last[(h >> 8) % f.last.size()] + " " + std::to_string(occ + 1);
            row.push_back(std::move(name));
        }
        f.by_occurrence.push_back(std::move(row));
    }
    return f.by_occurrence[static_cast<size_t>(k) - 1][static_cast<size_t>(at - f.ids.begin())];
}

// An Eve draws its field once: the AI driver numbers its first event's roster (0x12AEF0's DAVMap fill) handed out, in
// participant order, are given to every later event of that Eve before 0x1116E0 resolves the records, so each event
// races the same entrants (driver number + occurrence = Eve standings key) whatever DAVMap picked for its contest.
// The humans (0x439708 table, +4 number) and records that are not retail drivers (ghost -20, special roles) keep theirs.
struct EveField { uint32_t tracker = 0; std::vector<int32_t> ids; };
EveField g_eve_field;

bool retail_ai_driver(int32_t id) {
    const uint32_t humans = ee_r32(0x00439858);
    for (uint32_t i = 0; i < humans && i < 8; ++i)
        if (static_cast<int32_t>(ee_r32(kHumanTable + i * kRecordStride + 4)) == id) return false;
    const uint32_t table = ee_r32(kDriverTable);
    const int32_t count = static_cast<int32_t>(ee_r32(kDriverCount));
    for (int32_t i = 0; i < count && ram_object(table, 1); ++i)
        if (static_cast<int32_t>(ee_r32(table + static_cast<uint32_t>(i) * kRecordStride + 4)) == id) return true;
    return false;
}

void keep_eve_field(uint32_t description) {
    using namespace decomp_battle;
    const uint32_t t = eve_tracker::active();
    if (!t || !ram_object(description, battle_layout::setup_off(0x9A8))) return;
    const uint32_t records = description + kDescOffRecords;
    const int32_t n = std::min<int32_t>(static_cast<int32_t>(ee_r32(description + kDescOffCarCount)), static_cast<int32_t>(battle_layout::kSetupCapacity));
    EveField &f = g_eve_field;
    const bool first = eve_tracker::first_event(t) || f.tracker != t;
    if (first) { f.tracker = t; f.ids.clear(); }
    size_t k = 0;
    int changed = 0;
    for (int32_t i = 0; i < n; ++i) {
        const uint32_t at = records + static_cast<uint32_t>(i) * kCarRecordStride + kCarOffDriverId;
        const int32_t id = static_cast<int32_t>(ee_r32(at));
        if (!retail_ai_driver(id)) continue;
        if (k < f.ids.size()) {
            if (f.ids[k] != id) { ee_w32(at, static_cast<uint32_t>(f.ids[k])); ++changed; }
        } else {
            f.ids.push_back(id);  // first event, or a later event with more cars: the field grows once
        }
        ++k;
    }
    if (!first && changed) std::fprintf(stderr, "[roster] Eve field kept: %d of %zu AI drivers restored\n", changed, k);
}

// After 0x1116E0 resolved the records: name every repeated AI driver (+0x04 name[64], +0x68 driver number).
void name_repeated_drivers(uint32_t description) {
    using namespace decomp_battle;
    if (!ram_object(description, battle_layout::setup_off(0x9A8))) return;
    const uint32_t records = description + kDescOffRecords;
    const int32_t n = std::min<int32_t>(static_cast<int32_t>(ee_r32(description + kDescOffCarCount)), static_cast<int32_t>(battle_layout::kSetupCapacity));
    int renamed = 0;
    for (int32_t i = 0; i < n; ++i) {
        const uint32_t rec = records + static_cast<uint32_t>(i) * kCarRecordStride;
        if (ee_r32(rec + kCarOffType) != kCarTypeAi) continue;
        const int32_t id = static_cast<int32_t>(ee_r32(rec + kCarOffDriverId));
        int k = 0;
        for (int32_t j = 0; j < i; ++j) k += static_cast<int32_t>(ee_r32(records + static_cast<uint32_t>(j) * kCarRecordStride + kCarOffDriverId)) == id;
        if (!k) continue;
        const std::string name = field_name(id, k);
        if (name.empty()) continue;
        for (uint32_t c = 0; c < 63; ++c) ee_w8(rec + kCarOffDriverName + c, c < name.size() ? static_cast<uint8_t>(name[c]) : 0);
        ee_w8(rec + kCarOffDriverName + 63, 0);
        ++renamed;
    }
    if (renamed) std::fprintf(stderr, "[roster] %d repeated drivers named (field of %d)\n", renamed, n);
}

// Gauntlet and Detention with several targets, or without people: the game gives the hearse / bus to humans only, so
// computer drivers take the wheel of the missing ones. The event then picks its targets by the car they sit in
// (choose_targets, src/decomp_asymmetric_events.cpp). Online the host's grid already carries them.
// With a side or a hunted car chosen in the setup (match_rules::Rules) the seats decide, not the cars: every computer
// works the same ones out, and the host's grid says who drives what. The other computer drivers take the model chosen
// for them, in any event.
void seat_drivers(uint32_t description) {
    using namespace decomp_battle;
    std::vector<bool> &hunted_seats = field_plan::seats();
    hunted_seats.clear();
    if (!ram_object(description, battle_layout::setup_off(0x9A8))) return;
    const match_rules::Rules &rules = match_rules::active();
    const uint32_t type = ee_r32(description + battle_layout::setup_off(0x9A4));
    const bool online = netplay_hooks::event_active && netplay_hooks::event_active();
    const bool sides = type == special_chassis::kGauntlet || type == special_chassis::kDetention;
    const int n = std::min<int>(static_cast<int>(ee_r32(description + kDescOffCarCount)), static_cast<int>(battle_layout::kSetupCapacity));
    const auto car = [&](int i) { return description + kDescOffRecords + static_cast<uint32_t>(i) * kCarRecordStride + 0x6Cu; };
    const auto driver = [&](int i) { return ee_r32(description + kDescOffRecords + static_cast<uint32_t>(i) * kCarRecordStride + kCarOffDriverId); };
    int first = -1;
    const auto plays = [&](int i) {
        if (online && netplay_hooks::player_seat) return netplay_hooks::player_seat(static_cast<uint32_t>(i));
        for (uint32_t h = 0; h < ee_r32(kHumanCount) && h < 8; ++h)
            if (ee_r32(kHumanTable + h * kRecordStride + 4) == driver(i)) return true;
        return false;
    };
    const auto ghost = [&](int i) { return static_cast<int32_t>(driver(i)) < 0; };
    if (online && netplay_hooks::host_seat) first = netplay_hooks::host_seat();
    else for (int i = 0; i < n && first < 0; ++i) if (plays(i)) first = i;

    if (sides && n > 1 && (rules.role || rules.hunted_car || rules.other_car))
        hunted_seats = field_plan::hunted_seats(n, match_rules::target_count(n, 1), !rules.role && !online && ee_r32(kHumanCount) > 1 ? field_plan::kHunted : rules.role, first, plays);
    if (online && !(netplay_hooks::is_host && netplay_hooks::is_host())) return;   // the grid has the cars

    // The paints of a model, one after the other.
    const auto paints_of = [](int number) {
        for (const auto &v : session_catalog::vehicles())
            if (static_cast<int>(v.number) == number) {
                auto all = session_catalog::paints(v.name);
                return all.empty() ? std::vector<uint32_t>{v.number} : all;
            }
        return std::vector<uint32_t>{};
    };
    const std::vector<uint32_t> hunted_paints = paints_of(rules.hunted_car), other_paints = paints_of(rules.other_car);
    size_t a = 0, b = 0;
    if (!hunted_seats.empty()) {
        uint32_t usual = 0;
        special_chassis::vehicle(type, usual);
        for (int i = 0; i < n; ++i) {
            if (ghost(i) && !plays(i)) continue;
            const uint32_t before = ee_r32(car(i));
            if (hunted_seats[static_cast<size_t>(i)]) ee_w32(car(i), !hunted_paints.empty() ? hunted_paints[a++ % hunted_paints.size()] : usual ? usual : before);
            else if (plays(i)) ee_w32(car(i), driver(i));      // a person's number is that of their own car
            else if (!other_paints.empty()) ee_w32(car(i), other_paints[b++ % other_paints.size()]);
        }
        std::fprintf(stderr, "[roster] %d of %d seats are hunted\n", static_cast<int>(std::count(hunted_seats.begin(), hunted_seats.end(), true)), n);
        return;
    }
    for (int i = 0; i < n && !other_paints.empty(); ++i)
        if (!plays(i) && !ghost(i)) ee_w32(car(i), other_paints[b++ % other_paints.size()]);
    uint32_t hunted = 0;
    if (!sides || !special_chassis::vehicle(type, hunted)) return;
    int missing = n > 1 ? match_rules::target_count(n, 1) : 0;
    for (int i = 0; i < n; ++i) missing -= special_chassis::drives(type, ee_r32(car(i)));
    for (int i = 0; i < n && missing > 0; ++i) {
        if (plays(i) || ghost(i) || special_chassis::drives(type, ee_r32(car(i)))) continue;
        ee_w32(car(i), hunted);
        std::fprintf(stderr, "[roster] computer driver in seat %d takes the hunted car %u\n", i, hunted);
        --missing;
    }
}
}  // namespace

extern "C" void f_001116E0(void) {
    const uint32_t description = arg_u32(0);
    if (pending_mix) {
        pending_mix = 0;
        const EEState saved = g_ee;
        battle_bots_mix_classes(description);
        g_ee = saved;
        static const bool trace = std::getenv("EOD_BATTLE_TRACE") != nullptr;
        if (trace && ram_object(description, battle_layout::setup_off(0x9A8))) {
            std::fprintf(stderr, "[BATTLE_ROSTER] mixed:");
            for (uint32_t i = 0; i < ee_r32(description + battle_layout::setup_off(0x98C)) && i < battle_layout::kCapacity; ++i)
                std::fprintf(stderr, " %u", ee_r32(description + 0x2C + i * 0x78 + 0x68));
            std::fprintf(stderr, "\n");
        }
    }
    if (std::exchange(pending_field, false)) mod_cars::assign_field(description);
    if (netplay_hooks::event_active && netplay_hooks::event_active()) netplay_hooks::roster_pre(description);
    keep_eve_field(description);
    seat_drivers(description);
    eod_battle_001116E0();
    name_repeated_drivers(description);
    if (netplay_hooks::event_active && netplay_hooks::event_active()) netplay_hooks::roster_post(description);
}
