// ui_preview.h - pictures for the online lobby, decoded at runtime from the player's own disc
// (nothing is stored or committed):
//   tracks: the Eve loading-screen art in DATA/RES/UIBIG.RES (l-<track>.img: 512x512, 8-bit; the
//           lower part is the map with the track's photo and name label),
//   cars:   the car-select portraits in DATA/RES/UICAR.RES (uicar_<vehicle number>.tm0).
//           Native special vehicles without art and unverified custom portrait identities
//           return an empty Pic; flat livery/HUD swatches are never shown as portraits.
#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "ui_art.h"

namespace ui_preview {
struct Pic {
    uint32_t tex = 0;
    float u0 = 0, v0 = 0, u1 = 1, v1 = 1;
    float aspect = 1;   // width / height of the visible part
    bool ok() const { return tex != 0; }
};
void init(const std::string &game_root, ui_art::AddTexture add);
// One track's art ("l-dundas.img") without the tip on top: 512 wide. Only the picture loader's thread calls it.
bool track_art(const std::string &file, int &w, int &h, std::vector<uint8_t> &rgba);
// Where a track added by a mod keeps its picture (PNG path, "" for the disc's tracks).
void set_added_track_pictures(std::string (*path_of)(const std::string &name));
std::string added_track_picture(const std::string &name);  // that path, "" for the disc's tracks
Pic car(uint32_t vehicle_number);
// A PNG on disk (mod preview.png), decoded and uploaded once per path; empty Pic when the file is missing, not
// an 8-bit/16-bit non-interlaced PNG, larger than 2048x2048, or no texture uploader was given to init().
Pic file(const std::string &png_path);
// PNG -> RGBA8 (R,G,B,A bytes per uint32). Exposed for tests/tools; false on anything unsupported.
bool decode_png(const std::vector<uint8_t> &png, int &w, int &h, std::vector<uint32_t> &rgba);
}
