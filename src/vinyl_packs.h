// vinyl_packs.h - The vinyls the Paint Shop offers: everything in the switched-on
// vinyl packs. A pack is a paint mod (kind "skin") with a VINYLS folder that holds
//   VINYLS/<any name>.eodvinyls      outlines, recolourable (vinyl_library.h write_pack)
//   VINYLS/<category>/<name>.png     a picture; the folder is a category name such as Flames
// Pictures under "Full wraps" and "Bosses" cover the whole car.
#pragma once
#include "vinyl_library.h"

#include <atomic>
#include <mutex>
#include <thread>
#include <unordered_map>

namespace vinyl {

class Packs {
public:
    static Packs &instance();
    ~Packs();
    // The Paint Shop has opened. The first time, it looks for Need for Speed Carbon on
    // this computer and turns what it finds into mods that stay on this computer.
    void open(const std::string &user_data_root);
    void import_from(const Sources &sources);
    void poll();  // main thread, every frame: follows the mod library and takes finished work
    const std::vector<Item> &items() const { return items_; }
    const std::vector<uint32_t> &in(Category c) const { return index_[static_cast<size_t>(c)]; }
    uint32_t revision() const { return revision_; }  // moves when items() changes
    bool importing() const { return importing_; }
    const Item *find(std::string_view id_ending) const;
    bool has_carbon() const { return carbon_; }
    const std::string &message() const { return message_; }
    // Square picture for the menu, made in the background; null until ready.
    std::shared_ptr<const Image> thumbnail(uint32_t item);
    static constexpr uint32_t kThumbnail = 128;

private:
    struct Result { std::vector<Item> items; std::string message; bool carbon = false; };
    void start(Sources sources, bool search);
    void thumbnail_loop();
    std::string root_, message_;
    std::vector<Item> items_;
    std::vector<uint32_t> index_[static_cast<size_t>(Category::Count)];
    uint32_t revision_ = 0;
    uint64_t mods_seen_ = ~0ull;
    bool open_ = false, carbon_ = false;
    std::thread worker_, thumbnails_;
    std::atomic<bool> busy_{false}, importing_{false}, stop_{false};
    std::mutex mutex_;
    std::unique_ptr<Result> result_;
    std::vector<std::pair<std::string, Item>> wanted_;
    std::unordered_map<std::string, std::shared_ptr<const Image>> done_;
};

// A folder laid out as above becomes a mod package with a picture of its vinyls.
bool write_pack_picture(const std::string &png_utf8, const std::vector<Item> &items);

}  // namespace vinyl
