#pragma once
// Cars added by mods: DATA/CAR/<CHASSIS>.CAR bodies the disc does not have plus one DATA/RES/<XX>.RES per mod with their
// paints, wheels, engine sounds and "mod_cars.val" (series, gears, cars, drivers; written by src/cooker/nascar_car.cpp).
// They race, sound, dent and are painted like the disc's own cars; no disc file or disc car changes.
//  - sync() follows the mod library while the game runs. Any thread may read list(), an immutable snapshot.
//  - apply() puts the cars behind the disc's in the guest's vehicle, driver and stats tables. Guest thread, menus only.
//  - The AI field follows the player's car: same series by default (assign_field).
#include <array>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace mod_cars {
struct Car {
    std::string chassis, name;  // "CupFord", "Cup Ford"
    int speed = 5, handling = 5, durability = 5;
    std::filesystem::path file;
};
struct Driver {
    uint32_t number = 0;        // vehicle and driver number, the same on every machine
    std::string name, chassis, display_number;
    uint32_t color = 0xFFFFFFFF, rank = 50;
};
struct Series {
    std::string id, name, surface;      // "cup", "NASCAR Cup", "tarmac"
    std::string mod_id, package_sha256;
    std::string archive_name;           // "NC.RES"
    std::filesystem::path archive;
    std::string wheels;                 // "ncu"
    std::vector<Car> cars;
    std::vector<Driver> drivers;
    std::map<std::string, std::array<float, 5>> gears;  // by track archive stem: four ratios and the final drive
};

bool sync();  // rescans when the library changed; true when the list changed
const std::vector<Series> &list();
const Series *series_of(uint32_t vehicle_number);
const Driver *driver(uint32_t vehicle_number);
const Car *car(const std::string &chassis, const Series **series = nullptr);
const std::array<float, 5> *gears(const std::string &series, const std::string &track_stem);  // or its short dirt oval set

void apply();                                      // guest thread
uint32_t disc_vehicle_count();                     // vehicles in the guest table that came from the disc
uint32_t disc_drivers();                          // rows of the driver table that came from the disc, 0 = all of them
void assign_field(uint32_t description);           // guest thread, before 0x1116E0 resolves the records
int disc_row(const std::string &disc_path);        // like mod_tracks::disc_row
}  // namespace mod_cars

void mod_cars_draw_roster(void (*native)(void));   // runs a native roster draw over the right cars
