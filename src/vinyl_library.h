// vinyl_library.h - Vector vinyls for the Paint Shop: artwork, its rasteriser, the
// file vinyl packs keep them in, and the reader for every vinyl of the player's
// own Need for Speed Carbon install. Vinyl packs are mods: see vinyl_packs.h.
#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace vinyl {

// One set of outlines, cubic curves, filled even-odd. Points cover the artwork
// 0..65535 each way. Colours are palette indices, lengths fractions of the height.
struct Shape {
    enum : uint8_t { Fill = 1, Gradient = 2, Stroke = 4, Shadow = 8, InnerShadow = 16, InnerGlow = 32 };
    uint8_t effects = Fill;
    uint8_t fill = 0, fill_end = 0, stroke = 0, shadow = 0, inner = 0, glow = 0;
    float gradient_angle = 0, gradient_from = 0, gradient_to = 1;
    float stroke_width = 0;
    float shadow_x = 0, shadow_y = 0, shadow_blur = 0;
    float inner_x = 0, inner_y = 0, inner_size = 0;
    float glow_size = 0;
    std::vector<uint16_t> points;                    // x, y
    std::vector<std::pair<uint32_t, uint32_t>> paths; // first point, number of curves
};
struct Art {
    float aspect = 1;               // width / height as it should look on the car
    std::vector<uint32_t> palette;  // 0xRRGGBBAA
    uint8_t parts = 0;              // leading palette entries offered to the player
    std::vector<Shape> shapes;
};
struct Image { uint32_t width = 0, height = 0; std::vector<uint8_t> rgba; };

// colours replaces the leading palette entries. The longer side is `side` pixels.
Image rasterize(const Art &art, const std::vector<uint32_t> &colours, uint32_t side);
std::string encode(const Art &art);            // printable, for saved designs
bool decode(std::string_view text, Art &out);  // rejects anything malformed

enum class Category : uint8_t {
    Bosses, Wraps, Stripes, CarStripes, Pinstripes, Flames, Tribal, Racing, Numbers, Shapes, Patterns, Derby,
    Emblems, Flags, TwoTone, Bodies, Crews, CarMakers, Brands, Specials, Count
};
const char *category_name(Category c);

// Lengths are fractions of the car's length; stretched artwork instead spans the
// car's own width and length. u runs across the unfolded car, v from nose to tail.
struct Placement {
    float u = .8f, v = .497f, width = .3f, height = .15f, rotation = -90;
    bool mirror = true, stretch = false, readable = false;
};
// Body width and length as fractions of the unfolded sheet Carbon draws on.
constexpr float kSheetBodyWidth = .45f, kSheetBodyLength = .77f, kSheetCentreV = .497f;  // paint_sheet.h

struct Item {
    std::string id, name;
    Category category = Category::Shapes;
    std::shared_ptr<const Art> art;       // vector vinyls
    std::string image;                    // or a picture on disk
    Placement placement;
};

bool read_dds(const std::string &path_utf8, uint32_t max_side, Image &out);
bool read_picture(const std::string &path_utf8, uint32_t max_side, Image &out);  // .dds or .png
// Every picture below a folder. The folder it lies in names its category, such as Flames.
std::vector<Item> list_pictures(const std::string &folder_utf8);

struct Sources { std::string carbon, pack; };  // game folder, wrap folder
Sources find_sources();
// The game folder or wrap folder a picked file belongs to.
Sources sources_near(const std::string &path_utf8);
// Reads every vinyl of a Carbon install. Empty with a reason on failure.
std::vector<Item> read_carbon(const std::string &game_folder, std::string &error);
// The full-car wraps the game has ready made, those of the bosses and the M3 GTR among them.
using WrapVisit = std::function<bool(const std::string &name, Image &&picture)>;  // false stops
bool read_carbon_wraps(const std::string &game_folder, const WrapVisit &visit);
Category wrap_category(std::string_view name);  // of a Carbon wrap, such as R8_DARIUS
bool write_pack(const std::string &path_utf8, const std::vector<Item> &items);
bool read_pack(const std::string &path_utf8, std::vector<Item> &items);

}  // namespace vinyl
