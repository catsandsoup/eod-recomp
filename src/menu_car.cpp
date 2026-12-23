#include "menu_car.h"

#include "added_car_files.h"
#include "core/config.h"
#include "core/host_file.h"
#include "core/log.h"
#include "native_garage_scene.h"
#include "paint_uv_domain.h"
#include "platform/platform.h"
#include <chrono>
#include <future>
#include <mutex>
#include <unordered_map>

extern std::string g_game_root;

namespace menu_car {
namespace {
using namespace menu_model;
using eod::cooker::Archive;
namespace scene = native_garage::scene;

std::string g_user, g_disc;  // folders; written before the first load only

// A game file: the player's mods first, then the disc.
std::vector<std::filesystem::path> files(const std::string &name) {
    std::vector<std::filesystem::path> out;
    char found[1024];
    const char *mods = std::getenv("EOD_MOD_DIR");
    if (mods && *mods && platform_find_file(mods, name.c_str(), found, sizeof found)) out.push_back(host_path(found));
    if (platform_find_file(g_disc.c_str(), name.c_str(), found, sizeof found)) out.push_back(host_path(found));
    return out;
}
std::shared_ptr<const Archive> at(const std::filesystem::path &path) {
    auto a = std::make_shared<Archive>();
    std::string error;
    return a->open(path, error) ? a : nullptr;
}
std::shared_ptr<const Archive> open(const std::string &name, bool first_only) {
    for (const auto &path : files(name)) {
        auto a = std::make_shared<Archive>();
        std::string error;
        if (a->open(path, error)) return a;
        if (first_only) break;
    }
    return {};
}
std::shared_ptr<const Archive> shared(const std::string &name) {  // stays open: every car reads these
    static std::unordered_map<std::string, std::shared_ptr<const Archive>> kept;
    auto &a = kept[name];
    if (!a) a = open(name, false);
    return a;
}
// The sharpest version the game ships: a .tm0 is the same picture at twice the size.
std::shared_ptr<const Image> picture(const Archive &a, std::string name) {
    name = scene::lower(name);
    if (const auto dot = name.rfind('.'); dot != name.npos) name.resize(dot);
    for (const char *end : {".tm0", ".tex"}) {
        const auto *member = a.find(name + end);
        eod::cooker::DecodedTexture t;
        std::string error;
        if (member && eod::cooker::decode_texture(a.member_ptr(*member), member->size, t, error))
            if (auto image = make_image(t.width, t.height, std::move(t.rgba))) return image;
    }
    return {};
}

void add(Mesh &mesh, const eod::cooker::DecodedPart &part, Range range, scene::Vec at = {}, bool turned = false) {
    range.first = uint32_t(mesh.vertices.size());
    const float s = turned ? -1.0f : 1.0f;
    for (size_t i = 0; i + 2 < part.indices.size(); i += 3) {
        if (part.indices[i] >= part.vertices.size() || part.indices[i + 1] >= part.vertices.size() || part.indices[i + 2] >= part.vertices.size()) continue;
        for (int k = 0; k < 3; ++k) {
            const auto &v = part.vertices[part.indices[i + k]];
            mesh.vertices.push_back({{at[0] + v.pos[0] * s, at[1] + v.pos[1], at[2] + v.pos[2] * s}, {v.normal[0] * s, v.normal[1], v.normal[2] * s}, {v.uv[0], v.uv[1]}});
        }
    }
    range.count = uint32_t(mesh.vertices.size()) - range.first;
    if (range.count) mesh.ranges.push_back(std::move(range));
}

std::shared_ptr<const Mesh> load_mesh(const std::string &model) {
    const std::string stem = scene::lower(model);
    std::shared_ptr<const Archive> car, wheels;
    if (const auto added = added_car::body(model); !added.empty()) car = at(added);
    if (!car) car = open("DATA/CAR/" + stem + ".CAR", false);
    if (!car && stem.size() > 6) car = open("DATA/CAR/" + stem.substr(0, 6) + "_1.CAR", false);
    if (!car) return {};
    eod::cooker::DecodedModel body;
    // low1 is the whole outside at full detail; low0 is only the driver's view
    if (!scene::load_model(*car, "low1.mod", body) && !scene::load_model(*car, "low0.mod", body)) return {};
    const auto race = shared("DATA/RES/RACE.RES"), hobby = shared("DATA/RES/HOBBYSET.RES");
    std::unordered_map<std::string, std::shared_ptr<const Image>> seen;
    const auto find = [&](const std::string &name) {
        auto [it, fresh] = seen.try_emplace(scene::lower(name));
        if (fresh) for (const auto *a : {car.get(), hobby.get(), race.get(), wheels.get()}) if (a && (it->second = picture(*a, name))) break;
        return it->second;
    };
    auto mesh = std::make_shared<Mesh>();
    for (const auto &part : body.parts) {
        const std::string name = scene::lower(part.texture);
        if (name.empty() || name.find("shad") != name.npos) continue;
        Range r;
        const bool livery = paint_studio::is_car_livery_surface(name);
        if (!livery) r.image = find(name);
        for (int n = 0; n < 3; ++n)
            if (paint_studio::same_texture(name, paint_studio::kInteriorTextures[n])) r.wear = Wear(Interior0 + n);
        if (livery || !r.image) {  // the paint is a file of its own, one per vehicle number
            const uint32_t group = part.group & 0xffff;
            r.wear = group == 12 ? FrontBumper : group == 13 ? RearBumper : group == 20 || group == 21 ? Trim : Body;
            r.material = {};
        }
        add(*mesh, part, std::move(r));
    }
    scene::WheelFit fit;
    if (race && scene::read_wheel_fit(*car, fit))
        for (int axle = 0; axle < 2; ++axle) {
            eod::cooker::DecodedModel wheel;
            const std::string type = axle ? fit.rear_class : fit.front_class;
            if (!scene::load_retail_wheel(*race, type, wheel)) {
                if (!wheels) if (const auto added = added_car::wheels(type); !added.empty()) wheels = at(added);
                if (!wheels || !scene::load_retail_wheel(*wheels, type, wheel)) continue;
            }
            for (int side = -1; side <= 1; side += 2) {
                const scene::Vec hub{side * (axle ? fit.rear_track : fit.front_track) * 0.5f, fit.hub_height(), fit.wheelbase * (axle ? -0.5f : 0.5f)};
                for (const auto &part : wheel.parts) {
                    Range r;
                    r.image = find(part.texture);
                    r.material = {0.85f, 0, 0, 0};
                    for (int n = 0; n < 4; ++n)
                        if ((part.group & 0xffff) == 8 && scene::lower(part.texture) == paint_studio::kTyreTextures[n]) {
                            r.wear = Wear(Rim0 + n);
                            r.material = {0.38f, 0.5f, 0, 0};
                        }
                    add(*mesh, part, std::move(r), hub, side < 0);
                }
            }
        }
    if (mesh->vertices.empty()) return {};
    for (int i = 0; i < 3; ++i) mesh->low[i] = 1e9f, mesh->high[i] = -1e9f;
    for (const auto &v : mesh->vertices)
        for (int i = 0; i < 3; ++i) {
            mesh->low[i] = std::min(mesh->low[i], v.pos[i]);
            mesh->high[i] = std::max(mesh->high[i], v.pos[i]);
        }
    return mesh;
}

std::shared_ptr<const Image> stock_paint(uint32_t number) {
    if (const auto added = added_car::paint(number); !added.empty())
        if (const auto a = at(added)) return picture(*a, std::to_string(number) + ".tex");
    for (const auto &path : files("DATA/RES/CT.RES")) {  // a mod's own list holds only its own cars
        static std::unordered_map<std::string, std::shared_ptr<const Archive>> kept;
        auto &a = kept[path.string()];
        std::string error;
        if (!a) {
            auto fresh = std::make_shared<Archive>();
            if (!fresh->open(path, error)) continue;
            a = fresh;
        }
        if (auto image = picture(*a, std::to_string(number) + ".tex")) return image;
    }
    return {};
}

}  // namespace
void wear(std::array<Coat, WearCount> &coats, paint_studio::Studio::SavedAppearance &&design) {
    const auto put = [&](Wear where, paint_studio::PartImage &from, Material plain) {
        if (from.rgba.empty()) return;
        const auto &m = from.material;
        if (auto image = make_image(from.width, from.height, std::move(from.rgba)))
            coats[where] = {std::move(image), from.pbr ? Material{m.roughness, m.metallic, m.clearcoat, float(m.effect)} : plain};
    };
    put(Body, design.body, {});
    put(FrontBumper, design.bumpers[0], {});
    put(RearBumper, design.bumpers[1], {});
    for (int n = 0; n < 4; ++n) put(Wear(Rim0 + n), design.rims[n], {0.38f, 0.5f, 0, 0});
    for (int n = 0; n < 3; ++n) put(Wear(Interior0 + n), design.interior[n], {0.85f, 0, 0, 0});
}
namespace {
std::shared_ptr<const Car> load(const Want &want) {
    static std::unordered_map<std::string, std::shared_ptr<const Mesh>> meshes;  // one loader at a time
    auto car = std::make_shared<Car>();
    car->want = want;
    auto [it, fresh] = meshes.try_emplace(want.model + added_car::body(want.model).string());  // a mod may be updated
    if (fresh) it->second = load_mesh(want.model);
    car->mesh = it->second;
    if (!car->mesh) {
        LOG(LOG_CORE, "[menu car] no model for %s", want.model.c_str());
        return car;
    }
    const Coat stock{stock_paint(want.number), {}};
    for (int n = Body; n <= Trim; ++n) car->coats[n] = stock;
    paint_studio::Studio::SavedAppearance mine;
    if (want.seat_slot && paint_studio::Studio::saved_appearance(g_user, g_disc, want.number, want.seat_slot, want.model, mine)) {
        wear(car->coats, std::move(mine));
    }
    return car;
}

std::vector<std::shared_ptr<const Car>> g_ready;  // newest last
std::shared_ptr<const Car> g_last;
std::future<std::shared_ptr<const Car>> g_loading;
unsigned g_designs = 0, g_loading_designs = 0;
}  // namespace

std::shared_ptr<const Car> get(const Want &want) {
    if (want.model.empty()) return {};
    if (g_loading.valid() && g_loading.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
        auto car = g_loading.get();
        if (car && g_loading_designs == g_designs) {
            g_ready.push_back(std::move(car));
            if (g_ready.size() > 24) g_ready.erase(g_ready.begin());
        }
    }
    for (auto it = g_ready.begin(); it != g_ready.end(); ++it)
        if ((*it)->want == want) {
            g_last = *it;
            std::rotate(it, it + 1, g_ready.end());
            return g_last;
        }
    if (!g_loading.valid()) {
        if (g_disc.empty()) {
            const auto &studio = paint_studio::Studio::instance();
            g_user = studio.user_data_root();
            g_disc = !g_game_root.empty() ? g_game_root : !g_config.data_dir.empty() ? g_config.data_dir : studio.game_data_root();
        }
        g_loading_designs = g_designs;
        g_loading = std::async(std::launch::async, load, want);
    }
    return g_last;
}

void designs_changed() {
    ++g_designs;
    g_ready.clear();
}
}  // namespace menu_car
