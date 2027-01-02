#include "vinyl_packs.h"
#include "core/host_file.h"
#include "core/log.h"
#include "mods/mod_library.h"
#include "mods/mod_package.h"
#include "paint_png.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <unordered_set>

namespace vinyl {
namespace fs = std::filesystem;
namespace mods = eod::mods;
namespace {
// Fixed, so importing again renews the same two mods.
constexpr const char *kCarbonMod = "6e66732d636172626f6e2d76696e796c", *kWrapsMod = "6e66732d636172626f6e2d7772617073";

// Artwork centred in a square with its proportions kept.
std::shared_ptr<Image> square_picture(const Item &item, uint32_t side) {
    Image source;
    if (item.art) source = rasterize(*item.art, {}, side);
    else read_picture(item.image, side * 2, source);
    auto out = std::make_shared<Image>(Image{side, side, std::vector<uint8_t>(size_t(side) * side * 4)});
    if (!source.width || !source.height ||
        source.rgba.size() < size_t(source.width) * size_t(source.height) * 4u) return out;
    const float scale = float(std::max(source.width, source.height)) / float(side);
    const float ox = (float(side) - float(source.width) / scale) * .5f, oy = (float(side) - float(source.height) / scale) * .5f;
    const int n = std::max(1, int(scale));
    for (uint32_t y = 0; y < side; ++y) for (uint32_t x = 0; x < side; ++x) {
        if (float(x) < ox || float(y) < oy) continue;
        const int x0 = int((float(x) - ox) * scale), y0 = int((float(y) - oy) * scale);
        float sum[4]{};
        for (int j = 0; j < n; ++j) for (int i = 0; i < n; ++i) {
            if (x0 + i >= int(source.width) || y0 + j >= int(source.height)) continue;
            const uint8_t *p = &source.rgba[(size_t(y0 + j) * source.width + size_t(x0 + i)) * 4];
            for (int c = 0; c < 3; ++c) sum[c] += float(p[c]) * float(p[3]);
            sum[3] += float(p[3]);
        }
        uint8_t *o = &out->rgba[(size_t(y) * side + x) * 4];
        for (int c = 0; c < 3; ++c) o[c] = sum[3] > 0 ? uint8_t(sum[c] / sum[3]) : 0;
        o[3] = uint8_t(sum[3] / float(n * n));
    }
    return out;
}

bool install(const fs::path &folder, const char *id, const char *title, const char *description, const std::vector<Item> &shown, std::string &error) {
    mods::Manifest m;
    m.id = id;
    m.kind = mods::Kind::Skin;
    m.title = title;
    m.author = "Your own copy of Need for Speed Carbon";
    m.description = description;
    m.tags = {"vinyls"};
    // A repeated import has to be newer than the installed one.
    for (const auto &known : mods::global_library().list()) if (known.m.id == m.id) m.version = known.m.version + 1;
    write_pack_picture(host_path_utf8(folder / "preview.png"), shown);
    auto package = folder;
    package += ".eodmod";
    const bool ok = mods::write_package(folder, m, package, error) && mods::global_library().install(package, error);
    std::error_code ec;
    fs::remove(package, ec);
    return ok;
}
}  // namespace

bool write_pack_picture(const std::string &png_utf8, const std::vector<Item> &items) {
    if (items.empty()) return false;
    constexpr uint32_t w = 640, h = 360, cell = 112, columns = 5, rows = 3, gap = 14;
    std::vector<uint8_t> out(size_t(w) * h * 4);
    for (uint32_t y = 0; y < h; ++y) for (uint32_t x = 0; x < w; ++x) {
        const uint8_t shade = uint8_t(58 + 40 * y / h);
        const uint8_t rgba[] = {shade, uint8_t(shade + 3), uint8_t(shade + 8), 255};
        std::copy_n(rgba, 4, &out[(size_t(y) * w + x) * 4]);
    }
    const size_t count = std::min<size_t>(items.size(), columns * rows);
    for (size_t n = 0; n < count; ++n) {
        const auto picture = square_picture(items[n * items.size() / count], cell);
        const uint32_t ox = (w - columns * cell - (columns - 1) * gap) / 2 + uint32_t(n % columns) * (cell + gap), oy = uint32_t(n / columns) * (cell + 4) + 8;
        for (uint32_t y = 0; y < cell; ++y) for (uint32_t x = 0; x < cell; ++x) {
            const uint8_t *p = &picture->rgba[(size_t(y) * cell + x) * 4];
            uint8_t *o = &out[(size_t(oy + y) * w + ox + x) * 4];
            for (int c = 0; c < 3; ++c) o[c] = uint8_t((p[c] * p[3] + o[c] * (255 - p[3])) / 255);
        }
    }
    return paint_png::write_png_rgba(png_utf8, w, h, out.data());
}

Packs &Packs::instance() { static Packs packs; return packs; }
Packs::~Packs() {
    stop_ = true;
    if (worker_.joinable()) worker_.join();
    if (thumbnails_.joinable()) thumbnails_.join();
}

void Packs::open(const std::string &user_data_root) {
    if (open_ && root_ == user_data_root) return;
    open_ = true;
    root_ = user_data_root;
    mods_seen_ = ~0ull;
    // Once only: a player who removes the imported mods does not get them back unasked.
    std::error_code ec;
    // Nor is there anything to look for when both packs are here already.
    const auto have = [list = mods::global_library().list()](const std::string &id) { return std::any_of(list.begin(), list.end(), [&](const auto &mod) { return mod.m.id == id; }); };
    if (!busy_ && !(have(kCarbonMod) && have(kWrapsMod)) && !fs::exists(host_path(root_) / "vinyls_searched", ec)) start({}, true);
}

void Packs::import_from(const Sources &sources) { if (!busy_) start(sources, sources.carbon.empty() && sources.pack.empty()); }

void Packs::start(Sources from, bool search) {
    if (worker_.joinable()) worker_.join();
    const bool import = search || !from.carbon.empty() || !from.pack.empty();
    busy_ = true;
    importing_ = import;
    mods_seen_ = mods::global_library().revision();
    worker_ = std::thread([this, from, search, import, root = host_path(root_)]() mutable {
        auto result = std::make_unique<Result>();
        std::error_code ec;
        size_t added = 0;
        if (import) {
            // Unasked, a pack that is here already stays as it is, switched off or not.
            bool skip_vinyls = false, skip_wraps = false;
            if (search) {
                from = find_sources();
                for (const auto &mod : mods::global_library().list()) skip_vinyls |= mod.m.id == kCarbonMod, skip_wraps |= mod.m.id == kWrapsMod;
            }
            const fs::path staging = root / ("vinyl_import_" + mods::random_hex(6));
            std::string error;
            if (!from.carbon.empty() && !skip_vinyls) {
                const auto items = read_carbon(from.carbon, error);
                const auto folder = staging / "carbon";
                fs::create_directories(folder / "VINYLS", ec);
                if (!items.empty()) {
                    if (!write_pack(host_path_utf8(folder / "VINYLS" / "carbon.eodvinyls"), items)) error = "The vinyls could not be saved";
                    else if (install(folder, kCarbonMod, "Need for Speed Carbon vinyls", "Every vinyl from your own copy of the game. Made on this computer and never uploaded.", items, error)) { added += items.size(); if (!search) mods::global_library().set_enabled(kCarbonMod, true); }
                }
            }
            if (!stop_ && !skip_wraps) {
                // The HD pack holds every wrap the game has, redrawn; without it the game's own serve.
                const auto folder = staging / "wraps";
                bool saved = true;
                const auto keep = [&](const std::string &name, Image &&wrap) {
                    const auto shelf = folder / "VINYLS" / category_name(wrap_category(name));
                    fs::create_directories(shelf, ec);
                    saved = paint_png::write_png_rgba(host_path_utf8(shelf / host_path(name + ".png")), wrap.width, wrap.height, wrap.rgba.data());
                    return saved && !stop_;
                };
                if (!from.pack.empty()) {
                    for (const auto &picture : list_pictures(from.pack))
                        if (Image wrap; read_picture(picture.image, 2048, wrap) && !keep(host_path_utf8(host_path(picture.image).stem()), std::move(wrap))) break;
                } else if (!from.carbon.empty()) read_carbon_wraps(from.carbon, keep);
                const auto wraps = list_pictures(host_path_utf8(folder / "VINYLS"));
                if (!saved) error = "The full-car wraps could not be saved";
                else if (!stop_ && !wraps.empty() && install(folder, kWrapsMod, "Carbon full-car wraps", "Boss, crew and M3 GTR wraps from your own copy of the game. Made on this computer and never uploaded.", wraps, error)) { added += wraps.size(); if (!search) mods::global_library().set_enabled(kWrapsMod, true); }
            }
            fs::remove_all(staging, ec);
            LOG(LOG_CORE, "[vinyls] import from '%s' and '%s': %zu added%s%s", from.carbon.c_str(), from.pack.c_str(), added, error.empty() ? "" : ", ", error.c_str());
            // A search that failed, for want of disk space say, is tried again the next time.
            if (search && !stop_ && error.empty()) mods::write_file_atomic(root / "vinyls_searched", "1", error);
            result->message = added ? "Added " + std::to_string(added) + " vinyls from Need for Speed Carbon" : !error.empty() ? "Carbon vinyls: " + error : search ? "" : "No Carbon vinyls found there";
        }
        std::unordered_set<std::string> ids;
        for (const auto &mod : mods::global_library().list()) {
            if (stop_) break;
            if (!mod.enabled || mod.m.kind != mods::Kind::Skin) continue;
            const auto folder = mod.dir / "content" / "VINYLS";
            if (!fs::is_directory(folder, ec)) continue;
            result->carbon |= mod.m.id == kCarbonMod;
            std::vector<Item> found;
            for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
                std::vector<Item> pack;
                if (it->path().extension() == ".eodvinyls" && read_pack(host_path_utf8(it->path()), pack)) std::move(pack.begin(), pack.end(), std::back_inserter(found));
            }
            auto pictures = list_pictures(host_path_utf8(folder));
            std::move(pictures.begin(), pictures.end(), std::back_inserter(found));
            for (auto &item : found) {
                item.id = mod.m.id.substr(0, 8) + "." + item.id;
                if (ids.insert(item.id).second) result->items.push_back(std::move(item));
            }
        }
        std::lock_guard lock(mutex_);
        result_ = std::move(result);
        importing_ = false;
        busy_ = false;
    });
}

void Packs::poll() {
    if (!open_) return;
    std::unique_ptr<Result> finished;
    { std::lock_guard lock(mutex_); finished = std::move(result_); }
    if (finished) {
        items_ = std::move(finished->items);
        carbon_ = finished->carbon;
        if (!finished->message.empty()) message_ = std::move(finished->message);
        for (auto &list : index_) list.clear();
        for (uint32_t i = 0; i < items_.size(); ++i) index_[size_t(items_[i].category)].push_back(i);
        ++revision_;
    }
    if (!busy_ && mods::global_library().revision() != mods_seen_) start({}, false);
}

const Item *Packs::find(std::string_view id_ending) const {
    for (const auto &item : items_) if (item.id.ends_with(id_ending)) return &item;
    return nullptr;
}

std::shared_ptr<const Image> Packs::thumbnail(uint32_t index) {
    if (index >= items_.size()) return {};
    const auto &item = items_[index];
    std::lock_guard lock(mutex_);
    if (const auto it = done_.find(item.id); it != done_.end()) return it->second;
    done_.emplace(item.id, nullptr);
    wanted_.emplace_back(item.id, item);
    if (!thumbnails_.joinable()) thumbnails_ = std::thread([this] { thumbnail_loop(); });
    return {};
}

void Packs::thumbnail_loop() {
    while (!stop_) {
        std::pair<std::string, Item> next;
        {
            std::lock_guard lock(mutex_);
            if (!wanted_.empty()) { next = std::move(wanted_.back()); wanted_.pop_back(); }  // what is on screen now comes first
        }
        if (next.first.empty()) { std::this_thread::sleep_for(std::chrono::milliseconds(15)); continue; }
        auto picture = square_picture(next.second, kThumbnail);
        std::lock_guard lock(mutex_);
        done_[next.first] = std::move(picture);
    }
}

}  // namespace vinyl
