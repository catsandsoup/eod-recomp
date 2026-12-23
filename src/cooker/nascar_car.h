// NASCAR: Dirt to Daytona cars -> Eve of Destruction car packages. Used once, on the owner's machine, to build the
// shareable car mods; the game only ever sees finished files inside an .eodmod (src/mod_cars.h reads them).
// One pack per series: DATA/CAR/<CHASSIS>.CAR per body plus DATA/RES/N?.RES with everything the bodies share
// (wheels, sounds and the list stay in memory during a race; paints and portraits are read when needed):
//   mod_cars.val       series, per-track gears, bodies and drivers
//   <number>.tm0/.tex  paint, full and half size    <number>.pic  menu portrait: "PIC8", u16 w, h, 256 RGBA, indices
//   n*.mod/.tex/.val   wheels                       ns*.ens/.sfx  engine sound profiles and samples
#pragma once
#include "cooker/retail_formats.h"

#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace eod::cooker {

struct CarPack {
    struct File { std::string path; std::vector<uint8_t> data; };
    std::string slug, title, description;
    std::vector<File> files;
    std::vector<uint8_t> preview_png;
    std::string report;  // one line per body
};
using ParallelFor = std::function<void(std::size_t, const std::function<void(std::size_t)> &)>;
bool convert_source_cars(const std::filesystem::path &nascar_root, const std::filesystem::path &game_root,
                         const ParallelFor &parallel_for, std::vector<CarPack> &out, std::string &error);

}  // namespace eod::cooker
