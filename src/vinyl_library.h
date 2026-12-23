// vinyl_library.h - Vector vinyls for the Paint Shop: artwork, its rasteriser,
// the built-in collection, and the importer that brings in every vinyl from the
// player's own Need for Speed Carbon install and HD vinyl pack.
#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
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
    Wraps, HdWraps, Stripes, CarStripes, Pinstripes, Flames, Tribal, Racing, Numbers, Shapes, Patterns, Derby,
    Emblems, Flags, TwoTone, Bodies, Crews, CarMakers, Brands, Specials, Count
};
const char *category_name(Category c);

// Lengths are fractions of the car's length; stretched artwork instead spans the
// car's own width and length. u runs across the unfolded car, v from nose to tail.
struct Placement {
    float u = .8f, v = .475f, width = .3f, height = .15f, rotation = -90;
    bool mirror = true, stretch = false, readable = false;
};
// Body width and length as fractions of the unfolded sheet Carbon draws on.
constexpr float kSheetBodyWidth = .45f, kSheetBodyLength = .77f, kSheetCentreV = .475f;

struct Item {
    std::string id, name;
    Category category = Category::Shapes;
    bool original = true;                 // made for this game, not imported
    std::shared_ptr<const Art> art;       // vector vinyls
    std::string image;                    // or a picture on disk
    Placement placement;
};
void add_builtin(std::vector<Item> &out);

bool read_dds(const std::string &path_utf8, uint32_t max_side, Image &out);

struct Sources { std::string carbon, pack; };  // game folder, wrap folder
Sources find_sources();
// The game folder or wrap folder a picked file belongs to.
Sources sources_near(const std::string &path_utf8);
// Reads every vinyl of a Carbon install. Empty with a reason on failure.
std::vector<Item> read_carbon(const std::string &game_folder, std::string &error);
bool write_pack(const std::string &path_utf8, const std::vector<Item> &items);
bool read_pack(const std::string &path_utf8, std::vector<Item> &items);

class Library {
public:
    static Library &instance();
    ~Library();
    // Loads what is already imported, then looks for Carbon in the background.
    void open(const std::string &user_data_root);
    void import_from(const Sources &sources);
    void poll();  // main thread: takes finished imports
    const std::vector<Item> &items() const { return items_; }
    uint32_t revision() const { return revision_; }
    const std::vector<uint32_t> &in(Category c) const { return index_[static_cast<size_t>(c)]; }
    bool importing() const { return worker_running_; }
    bool has_carbon() const { return carbon_; }
    bool has_wraps() const { return wraps_; }
    const std::string &message() const { return message_; }
    // Square picture for the menu, made in the background; null until ready.
    std::shared_ptr<const Image> thumbnail(uint32_t item);
    static constexpr uint32_t kThumbnail = 128;

private:
    void rebuild(std::vector<Item> carbon, std::vector<Item> wraps);
    void thumbnail_loop();
    std::string root_, message_, pending_message_;
    std::vector<Item> items_, pending_carbon_, pending_wraps_;
    std::vector<uint32_t> index_[static_cast<size_t>(Category::Count)];
    uint32_t revision_ = 0;
    bool open_ = false, carbon_ = false, wraps_ = false, pending_ = false;
    std::thread worker_, thumbnails_;
    std::atomic<bool> worker_running_{false}, stop_{false};
    std::mutex mutex_;
    std::vector<std::pair<std::string, Item>> wanted_;
    std::unordered_map<std::string, std::shared_ptr<const Image>> done_;
};

}  // namespace vinyl
