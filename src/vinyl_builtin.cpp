// Vinyls made for this game, so the Paint Shop has artwork without any import.
#include "vinyl_library.h"
#include <algorithm>
#include <cmath>

namespace vinyl {
namespace {
struct Vec { float x, y; };
void polygon(Shape &s, const std::vector<Vec> &p) {
    const auto put = [&](Vec v) { for (float f : {v.x, v.y}) s.points.push_back(uint16_t(std::clamp(f, 0.f, 1.f) * 65535.f + .5f)); };
    s.paths.emplace_back(uint32_t(s.points.size() / 2), uint32_t(p.size()));
    put(p[0]);
    for (size_t i = 0; i < p.size(); ++i) {
        const Vec a = p[i], b = p[(i + 1) % p.size()];
        put({a.x + (b.x - a.x) / 3, a.y + (b.y - a.y) / 3});
        put({a.x + (b.x - a.x) * 2 / 3, a.y + (b.y - a.y) * 2 / 3});
        put(b);
    }
}
std::vector<Vec> spokes(int points, float inner, float turn = -90) {
    std::vector<Vec> out;
    for (int i = 0; i < points * 2; ++i) {
        const float a = (turn + 180.f * i / points) * 3.14159265f / 180, r = i % 2 ? inner : .5f;
        out.push_back({.5f + r * std::cos(a), .5f + r * std::sin(a)});
    }
    return out;
}
std::vector<Vec> box(float x0, float y0, float x1, float y1) { return {{x0, y0}, {x1, y0}, {x1, y1}, {x0, y1}}; }
}  // namespace

void add_builtin(std::vector<Item> &out) {
    const auto add = [&](const char *id, const char *name, Category category, float aspect, Placement place, const std::vector<std::vector<Vec>> &paths) {
        Art art;
        art.aspect = aspect; art.palette = {0xFFFFFFFFu}; art.parts = 1;
        art.shapes.emplace_back();
        for (const auto &p : paths) polygon(art.shapes[0], p);
        Item item;
        item.id = std::string("eod.") + id; item.name = name; item.category = category;
        item.art = std::make_shared<const Art>(std::move(art)); item.placement = place;
        out.push_back(std::move(item));
    };
    const auto side = [](float w, float h) { Placement p; p.width = w; p.height = h; return p; };
    const Placement top{.5f, .475f, .12f, 1.f, 0, false, false, false};
    add("twin_stripes", "Twin racing stripes", Category::Stripes, .12f, top, {box(0, 0, .42f, 1), box(.58f, 0, 1, 1)});
    add("wide_stripe", "Wide stripe", Category::Stripes, .12f, top, {box(0, 0, 1, 1)});
    add("side_sweep", "Side sweep", Category::Stripes, 7, side(.7f, .1f), {{{0, .7f}, {1, 0}, {.96f, .35f}, {0, 1}}});
    add("pinline", "Twin pinstripe", Category::Pinstripes, 20, side(.8f, .04f), {box(0, 0, 1, .2f), box(0, .8f, 1, 1)});
    add("circle", "Circle", Category::Shapes, 1, side(.12f, .12f), {spokes(32, .5f)});
    add("ring", "Ring", Category::Shapes, 1, side(.12f, .12f), {spokes(32, .5f), [] { auto r = spokes(32, .5f); for (auto &p : r) p = {.5f + (p.x - .5f) * .75f, .5f + (p.y - .5f) * .75f}; return r; }()});
    add("star", "Star", Category::Shapes, 1, side(.12f, .12f), {spokes(5, .191f)});
    add("burst", "Burst", Category::Shapes, 1, side(.12f, .12f), {spokes(16, .34f)});
    add("arrow", "Arrow", Category::Shapes, 2, side(.18f, .09f), {{{0, .3f}, {.6f, .3f}, {.6f, 0}, {1, .5f}, {.6f, 1}, {.6f, .7f}, {0, .7f}}});
    add("bolt", "Lightning bolt", Category::Shapes, 2, side(.24f, .12f), {{{0, .55f}, {.55f, 0}, {.48f, .4f}, {1, .3f}, {.4f, 1}, {.5f, .6f}}});
    std::vector<std::vector<Vec>> checks, hazard;
    for (int y = 0; y < 3; ++y) for (int x = y % 2; x < 12; x += 2) checks.push_back(box(x / 12.f, y / 3.f, (x + 1) / 12.f, (y + 1) / 3.f));
    for (int i = 0; i < 8; ++i) hazard.push_back({{(i + .5f) / 8.5f, 0}, {(i + 1.f) / 8.5f, 0}, {(i + .5f) / 8.5f, 1}, {i / 8.5f, 1}});
    add("checkers", "Checkered strip", Category::Racing, 4, side(.5f, .125f), checks);
    add("hazard", "Hazard stripes", Category::Derby, 7, side(.6f, .086f), hazard);
}
}  // namespace vinyl
