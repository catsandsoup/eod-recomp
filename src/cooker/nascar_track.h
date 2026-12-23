// NASCAR: Dirt to Daytona track -> Eve of Destruction track archive. Used once, on the owner's machine, to
// build the shareable track mods; the game only ever sees the finished archive inside an .eodmod.
#pragma once
#include "cooker/retail_formats.h"

#include <functional>
#include <span>
#include <string>
#include <vector>

namespace eod::cooker {

struct SourceMember {  // one file of the source game's "0TSR" v2 archive
    std::string name, fourcc;
    uint32_t version = 0;
    std::span<const uint8_t> data;
};
bool read_source_archive(std::span<const uint8_t> bytes, std::vector<SourceMember> &out, std::string &error);

struct SourceTrackName {  // one row of the source game's tracks.val
    std::string slug;        // "Talladega"
    std::string disc_stem;   // "TALLAD_1"
    std::string mod_stem;    // "NTALLADE": <= 8 characters, never a retail name
    std::string name;        // "Talladega"
    std::string longname;    // "Superspeedway"
    std::string place;       // "Talladega, Alabama"
};
std::vector<SourceTrackName> source_track_names(std::span<const uint8_t> tracks_val);

struct TrackConvertReport {
    uint32_t leaves = 0, statics = 0, display_objects = 0, baked = 0, night_only = 0, lower_detail = 0, markers = 0;
    uint32_t parts = 0, textures = 0, ground_triangles = 0, solids = 0, gate_solids = 0, line_nodes = 0;
    float lap_length = 0, race_line_length = 0, race_line_lap = 0, race_line_speed[2] = {0, 0}, shift[2] = {0, 0}, extent[4] = {0, 0, 0, 0};  // min x, max x, min z, max z after the shift
    float arena[3] = {0, 0, 0}, rover[2] = {0, 0};  // open flat ground: centre x, z, radius; Red Rover field length, width
    bool dirt = false, oval = true, night = false;
    std::vector<std::string> borrowed_textures, blank_textures;
};

struct TrackConvertInput {
    std::span<const uint8_t> source;  // the source .TRK
    const Archive *donor = nullptr;   // retail WELCH.TRK: shared tables the source game has no equivalent for
    SourceTrackName name;
    std::span<const uint8_t> recorded_lap;  // GHOSTCAR.RES "<track>.gcf": the lap the AI drivers follow
    std::function<std::span<const uint8_t>(std::string_view)> find_texture;  // same-named texture elsewhere on the disc
};
bool convert_source_track(const TrackConvertInput &in, std::vector<uint8_t> &trk_out, TrackConvertReport &report,
                          std::string &error);

// Menu picture ("IMAG" member, 512x512, 256 colours) -> RGB PNG of the map + photo area. Empty when unreadable.
std::vector<uint8_t> encode_png_rgb(uint32_t width, uint32_t height, std::span<const uint8_t> rgb);
std::vector<uint8_t> menu_picture_png(std::span<const uint8_t> image);

}  // namespace eod::cooker
