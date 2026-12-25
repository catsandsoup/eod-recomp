#include "menu_car.h"

#include "added_car_files.h"
#include "core/config.h"
#include "core/host_file.h"
#include "core/log.h"
#include "native_garage_scene.h"
#include "paint_uv_domain.h"
#include "platform/platform.h"
#include <algorithm>
#include <chrono>
#include <cmath>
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
        const bool finish = from.finish.size() == from.rgba.size();
        if (auto image = make_image(from.width, from.height, std::move(from.rgba)))
            coats[where] = {std::move(image), from.pbr ? Material{m.roughness, m.metallic, m.clearcoat, float(m.effect)} : plain, finish ? make_image(from.width, from.height, std::move(from.finish)) : nullptr};
    };
    put(Body, design.body, {});
    put(FrontBumper, design.bumpers[0], {});
    put(RearBumper, design.bumpers[1], {});
    for (int n = 0; n < 4; ++n) put(Wear(Rim0 + n), design.rims[n], {0.38f, 0.5f, 0, 0});
    for (int n = 0; n < 3; ++n) put(Wear(Interior0 + n), design.interior[n], {0.85f, 0, 0, 0});
}
namespace {
std::shared_ptr<const Car> load(const Want &want) {
    static std::mutex one;
    const std::lock_guard only(one);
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
    constexpr uint32_t kCareerCars = 800;  // races list the Career's cars from here up (paint_studio.cpp)
    if (want.sent.bytes ? paint_studio::Studio::sent_appearance(*want.sent.bytes, want.sent.width, want.sent.height, g_disc, mine)
        : want.garage >= 0 ? paint_studio::Studio::saved_appearance(g_user, g_disc, want.number >= kCareerCars ? want.number - kCareerCars : want.number, want.garage, want.model, mine)
                         : want.seat_slot && paint_studio::Studio::saved_appearance(g_user, g_disc, want.number, want.seat_slot, want.model, mine)) {
        wear(car->coats, std::move(mine));
    }
    return car;
}

// The lights of runtime/render/menu_model.hlsl without shadows and mirrors, which a tile is too small to show.
std::shared_ptr<const Image> draw_portrait(const Car &car) {
    constexpr int kW = 520, kH = 300, kFine = 2, w = kW * kFine, h = kH * kFine;
    if (!car.mesh) return {};
    View v;
    v.mesh = car.mesh;
    v.w = w;
    v.h = h;
    orbit(v, 0.62f, 0.14f, 1.32f);
    struct Dot { float c[3]{}, a = 0, z = 1e9f; };
    std::vector<Dot> dots(size_t(w) * h);
    const auto dot = [](const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
    const auto unit = [&](std::array<float, 3> a) { const float l = std::sqrt(std::max(1e-9f, dot(a.data(), a.data()))); return std::array<float, 3>{a[0] / l, a[1] / l, a[2] / l}; };
    const auto key = unit({-0.42f, 0.86f, 0.46f}), rim = unit({0.55f, 0.42f, -0.72f});
    for (const bool clear : {false, true})
        for (const Range &r : car.mesh->ranges) {
            const Coat &coat = car.coats[r.wear];
            const Image *t = coat.image ? coat.image.get() : r.image.get();
            const float metal = coat.image ? coat.material.metallic : r.material.metallic;
            // the size of picture that suits a tile, so fine lettering does not sparkle
            uint32_t tw = t ? t->w : 1, th = t ? t->h : 1;
            const uint8_t *texels = t ? t->rgba.data() : nullptr;
            while (texels && tw > 512 && th > 1) { texels += size_t(tw) * th * 4; tw /= 2; th /= 2; }
            for (uint32_t i = r.first; i + 2 < r.first + r.count; i += 3) {
                const Vertex *p[3] = {&car.mesh->vertices[i], &car.mesh->vertices[i + 1], &car.mesh->vertices[i + 2]};
                float x[3], y[3], q[3];
                bool behind = false;
                for (int k = 0; k < 3; ++k) {
                    const float d[3] = {p[k]->pos[0] - v.eye[0], p[k]->pos[1] - v.eye[1], p[k]->pos[2] - v.eye[2]}, z = dot(d, v.forward);
                    behind |= z < 0.05f;
                    q[k] = 1 / z;
                    x[k] = (0.5f + 0.5f * dot(d, v.right) * q[k] / v.tan_x) * w;
                    y[k] = (0.5f - 0.5f * dot(d, v.up) * q[k] / v.tan_y) * h;
                }
                const float area = (x[1] - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (y[1] - y[0]);
                if (behind || std::fabs(area) < 1e-6f) continue;
                const int x0 = std::max(0, int(std::min({x[0], x[1], x[2]}))), x1 = std::min(w - 1, int(std::max({x[0], x[1], x[2]})) + 1);
                const int y0 = std::max(0, int(std::min({y[0], y[1], y[2]}))), y1 = std::min(h - 1, int(std::max({y[0], y[1], y[2]})) + 1);
                for (int py = y0; py <= y1; ++py)
                    for (int px = x0; px <= x1; ++px) {
                        const float fx = float(px) + 0.5f, fy = float(py) + 0.5f;
                        float b[3] = {((x[1] - fx) * (y[2] - fy) - (x[2] - fx) * (y[1] - fy)) / area, ((x[2] - fx) * (y[0] - fy) - (x[0] - fx) * (y[2] - fy)) / area, 0};
                        b[2] = 1 - b[0] - b[1];
                        if (b[0] < 0 || b[1] < 0 || b[2] < 0) continue;
                        Dot &out = dots[size_t(py) * w + px];
                        const float z = 1 / (b[0] * q[0] + b[1] * q[1] + b[2] * q[2]);
                        if (z >= out.z) continue;
                        const auto at = [&](auto get) { return (b[0] * q[0] * get(*p[0]) + b[1] * q[1] * get(*p[1]) + b[2] * q[2] * get(*p[2])) * z; };
                        float rgb[3] = {0.3f, 0.3f, 0.3f}, a = 1;
                        if (texels) {
                            const float u = at([](const Vertex &o) { return o.uv[0]; }), s = at([](const Vertex &o) { return o.uv[1]; });
                            const uint32_t tx = std::min(tw - 1, uint32_t((u - std::floor(u)) * float(tw))), ty = std::min(th - 1, uint32_t((s - std::floor(s)) * float(th)));
                            const uint8_t *c = texels + (size_t(ty) * tw + tx) * 4;
                            for (int k = 0; k < 3; ++k) rgb[k] = std::pow(float(c[k]) / 255, 2.2f);
                            a = float(c[3]) / 255;
                        }
                        if (clear ? a < 0.03f || a >= 0.98f : a < 0.98f) continue;
                        auto n = unit({at([](const Vertex &o) { return o.normal[0]; }), at([](const Vertex &o) { return o.normal[1]; }), at([](const Vertex &o) { return o.normal[2]; })});
                        const auto to_eye = unit({v.eye[0] - at([](const Vertex &o) { return o.pos[0]; }), v.eye[1] - at([](const Vertex &o) { return o.pos[1]; }), v.eye[2] - at([](const Vertex &o) { return o.pos[2]; })});
                        if (dot(n.data(), to_eye.data()) < 0) n = {-n[0], -n[1], -n[2]};
                        const auto half = unit({to_eye[0] + key[0], to_eye[1] + key[1], to_eye[2] + key[2]});
                        const float nv = dot(n.data(), to_eye.data()), warm = std::max(0.0f, dot(n.data(), key.data())), cool = std::max(0.0f, dot(n.data(), rim.data())), up = n[1] * 0.5f + 0.5f;
                        const float shine = std::pow(std::max(0.0f, dot(n.data(), half.data())), 60.0f) * 0.35f + 0.25f * std::pow(1 - std::min(1.0f, nv), 5.0f);
                        static constexpr float kSky[3] = {0.42f, 0.43f, 0.46f}, kLow[3] = {0.11f, 0.12f, 0.15f}, kWarm[3] = {2.05f, 1.95f, 1.80f}, kCool[3] = {0.42f, 0.55f, 0.80f};
                        for (int k = 0; k < 3; ++k) {
                            const float light = kLow[k] + (kSky[k] - kLow[k]) * up + 0.34f * nv + kWarm[k] * warm + kCool[k] * cool;
                            const float c = std::pow(1 - std::exp(-1.35f * (rgb[k] * (1 - metal * 0.5f) * light + shine)), 1 / 2.2f);
                            out.c[k] = clear ? out.c[k] * (1 - a) + c * a : c;
                        }
                        out.a = clear ? out.a + (1 - out.a) * a : 1;
                        if (!clear) out.z = z;
                    }
            }
        }
    std::vector<uint8_t> rgba(size_t(kW) * kH * 4);
    for (int y = 0; y < kH; ++y)
        for (int x = 0; x < kW; ++x) {
            float c[3]{}, a = 0;
            for (int j = 0; j < kFine; ++j) for (int i = 0; i < kFine; ++i) {
                const Dot &d = dots[size_t(y * kFine + j) * w + size_t(x * kFine + i)];
                for (int k = 0; k < 3; ++k) c[k] += d.c[k];
                a += d.a;
            }
            uint8_t *o = &rgba[(size_t(y) * kW + x) * 4];
            for (int k = 0; k < 3; ++k) o[k] = uint8_t(std::clamp(a > 0 ? c[k] / a : 0.0f, 0.0f, 1.0f) * 255 + 0.5f);
            o[3] = uint8_t(a / (kFine * kFine) * 255 + 0.5f);
        }
    return make_image(kW, kH, std::move(rgba));
}

std::vector<std::shared_ptr<const Car>> g_ready;  // newest last
std::shared_ptr<const Car> g_last;
std::future<std::shared_ptr<const Car>> g_loading;
unsigned g_designs = 0, g_loading_designs = 0;

struct Portrait { Want want; unsigned designs = 0; std::shared_ptr<const Image> image; };
std::vector<Portrait> g_portraits;
std::future<Portrait> g_painter;

void find_folders() {
    if (!g_disc.empty()) return;
    const auto &studio = paint_studio::Studio::instance();
    g_user = studio.user_data_root();
    g_disc = !g_game_root.empty() ? g_game_root : !g_config.data_dir.empty() ? g_config.data_dir : studio.game_data_root();
}
}  // namespace

std::shared_ptr<const Image> portrait(const Want &want) {
    if (want.model.empty()) return {};
    const auto of = [](const Want &w) { return std::find_if(g_portraits.begin(), g_portraits.end(), [&](const Portrait &p) { return p.want == w; }); };
    if (g_painter.valid() && g_painter.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
        Portrait made = g_painter.get();
        if (const auto old = of(made.want); old != g_portraits.end()) *old = std::move(made);
        else g_portraits.push_back(std::move(made));
        // Other players' paint is large and never comes back once they change it.
        const auto sent = [](const Portrait &p) { return p.want.sent.bytes != nullptr; };
        if (std::count_if(g_portraits.begin(), g_portraits.end(), sent) > 16) g_portraits.erase(std::find_if(g_portraits.begin(), g_portraits.end(), sent));
    }
    const auto it = of(want);
    if ((it == g_portraits.end() || it->designs != g_designs) && !g_painter.valid()) {
        find_folders();
        g_painter = std::async(std::launch::async, [want, designs = g_designs] {
            const auto car = load(want);
            return Portrait{want, designs, car ? draw_portrait(*car) : nullptr};
        });
    }
    return it == g_portraits.end() ? nullptr : it->image;  // a design changed: the old picture stands until the new one is there
}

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
        find_folders();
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
