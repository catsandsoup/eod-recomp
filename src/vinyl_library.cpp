#include "vinyl_library.h"
#include "core/host_file.h"
#include "paint_png.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <unordered_map>
#include <unordered_set>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace vinyl {
namespace {
namespace fs = std::filesystem;

constexpr size_t kMaxShapes = 4096, kMaxPoints = 1u << 20, kMaxPalette = 255;
constexpr float kPi = 3.14159265358979f;

float channel(uint32_t rgba, int i) { return float((rgba >> (24 - 8 * i)) & 255u) / 255.f; }

// ---- rasteriser ------------------------------------------------------------
struct Vec { float x, y; };
using Lines = std::vector<std::vector<Vec>>;

Lines flatten(const Shape &shape, float w, float h) {
    Lines out;
    const auto at = [&](size_t i) { return Vec{shape.points[i * 2] / 65535.f * w, shape.points[i * 2 + 1] / 65535.f * h}; };
    for (const auto &[first, curves] : shape.paths) {
        std::vector<Vec> line{at(first)};
        for (uint32_t k = 0; k < curves; ++k) {
            const Vec a = at(first + 3 * k), b = at(first + 3 * k + 1), c = at(first + 3 * k + 2), d = at(first + 3 * k + 3);
            const float length = std::hypot(b.x - a.x, b.y - a.y) + std::hypot(c.x - b.x, c.y - b.y) + std::hypot(d.x - c.x, d.y - c.y);
            const float chord = std::hypot(d.x - a.x, d.y - a.y);
            const int steps = length - chord < .05f ? 1 : std::clamp(int(std::sqrt(length) * 1.6f), 3, 32);
            for (int i = 1; i <= steps; ++i) {
                const float t = float(i) / steps, u = 1 - t;
                line.push_back({u * u * u * a.x + 3 * u * u * t * b.x + 3 * u * t * t * c.x + t * t * t * d.x,
                                u * u * u * a.y + 3 * u * u * t * b.y + 3 * u * t * t * c.y + t * t * t * d.y});
            }
        }
        out.push_back(std::move(line));
    }
    return out;
}

using Mask = std::vector<float>;

Mask fill_mask(const Lines &lines, int w, int h) {
    constexpr int sub = 4;
    Mask mask(size_t(w) * h, 0.f);
    std::vector<std::vector<float>> crossings(size_t(h) * sub);
    const auto edge = [&](Vec a, Vec b) {
        if (a.y > b.y) std::swap(a, b);
        const int from = std::max(0, int(std::ceil(a.y * sub - .5f))), to = std::min(h * sub - 1, int(std::ceil(b.y * sub - .5f)) - 1);
        for (int i = from; i <= to; ++i) crossings[size_t(i)].push_back(a.x + (b.x - a.x) * ((i + .5f) / sub - a.y) / (b.y - a.y));
    };
    for (const auto &line : lines) {
        for (size_t i = 1; i < line.size(); ++i) edge(line[i - 1], line[i]);
        if (line.size() > 2) edge(line.back(), line.front());
    }
    for (int i = 0; i < h * sub; ++i) {
        auto &xs = crossings[size_t(i)];
        std::sort(xs.begin(), xs.end());
        float *row = mask.data() + size_t(i / sub) * w;
        for (size_t k = 1; k < xs.size(); k += 2) {
            const float a = std::clamp(xs[k - 1], 0.f, float(w)), b = std::clamp(xs[k], 0.f, float(w));
            if (b <= a) continue;
            const int x0 = int(a), x1 = std::min(w - 1, int(b));
            if (x0 == x1) { row[x0] += (b - a) / sub; continue; }
            row[std::min(x0, w - 1)] += (float(x0 + 1) - a) / sub;
            for (int x = x0 + 1; x < x1; ++x) row[x] += 1.f / sub;
            row[x1] += (b - float(x1)) / sub;
        }
    }
    for (float &v : mask) v = std::min(v, 1.f);
    return mask;
}

Mask stroke_mask(const Lines &lines, int w, int h, float radius) {
    Mask mask(size_t(w) * h, 0.f);
    const float visible = std::max(radius, .5f), strength = std::min(1.f, radius / visible);
    const auto segment = [&](Vec a, Vec b) {
        const float reach = visible + 1.f;
        const int x0 = std::max(0, int(std::floor(std::min(a.x, b.x) - reach))), x1 = std::min(w - 1, int(std::ceil(std::max(a.x, b.x) + reach)));
        const int y0 = std::max(0, int(std::floor(std::min(a.y, b.y) - reach))), y1 = std::min(h - 1, int(std::ceil(std::max(a.y, b.y) + reach)));
        const float dx = b.x - a.x, dy = b.y - a.y, len = dx * dx + dy * dy;
        for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
            const float px = x + .5f - a.x, py = y + .5f - a.y;
            const float t = len > 1e-9f ? std::clamp((px * dx + py * dy) / len, 0.f, 1.f) : 0.f;
            const float cover = std::clamp(visible + .5f - std::hypot(px - t * dx, py - t * dy), 0.f, 1.f) * strength;
            float &v = mask[size_t(y) * w + x];
            v = std::max(v, cover);
        }
    };
    for (const auto &line : lines) {
        for (size_t i = 1; i < line.size(); ++i) segment(line[i - 1], line[i]);
        if (line.size() > 2) segment(line.back(), line.front());
    }
    return mask;
}

void blur(Mask &mask, int w, int h, float radius, float outside) {
    const int r = int(std::lround(radius * .5f));
    if (r < 1) return;
    Mask line(size_t(std::max(w, h)));
    const auto pass = [&](float *data, int n, int stride) {
        float sum = 0;
        const auto at = [&](int i) { return i < 0 || i >= n ? outside : data[size_t(i) * stride]; };
        for (int i = -r; i <= r; ++i) sum += at(i);
        for (int i = 0; i < n; ++i) { line[size_t(i)] = sum / float(2 * r + 1); sum += at(i + r + 1) - at(i - r); }
        for (int i = 0; i < n; ++i) data[size_t(i) * stride] = line[size_t(i)];
    };
    for (int k = 0; k < 3; ++k) {
        for (int y = 0; y < h; ++y) pass(mask.data() + size_t(y) * w, w, 1);
        for (int x = 0; x < w; ++x) pass(mask.data() + x, h, w);
    }
}

float shifted(const Mask &mask, int w, int h, int x, int y, float dx, float dy, float outside) {
    const int sx = x - int(std::lround(dx)), sy = y - int(std::lround(dy));
    return sx < 0 || sy < 0 || sx >= w || sy >= h ? outside : mask[size_t(sy) * w + sx];
}

// ---- compact storage -------------------------------------------------------
struct Writer {
    std::string bytes;
    template <class T> void put(T v) { bytes.append(reinterpret_cast<const char *>(&v), sizeof v); }
    void text(const std::string &s) { put(uint32_t(s.size())); bytes += s; }
};
struct Reader {
    std::string_view bytes;
    size_t at = 0;
    bool ok = true;
    template <class T> T get() {
        T v{};
        if (!ok || bytes.size() - at < sizeof v) { ok = false; return v; }
        std::memcpy(&v, bytes.data() + at, sizeof v);
        at += sizeof v;
        return v;
    }
    std::string text(size_t limit) {
        const auto n = get<uint32_t>();
        if (!ok || n > limit || bytes.size() - at < n) { ok = false; return {}; }
        std::string s(bytes.substr(at, n));
        at += n;
        return s;
    }
};

void put_art(Writer &out, const Art &art) {
    out.put(uint8_t(1));
    out.put(art.aspect);
    out.put(art.parts);
    out.put(uint8_t(art.palette.size()));
    for (uint32_t c : art.palette) out.put(c);
    out.put(uint16_t(art.shapes.size()));
    for (const auto &s : art.shapes) {
        out.put(s.effects);
        for (uint8_t c : {s.fill, s.fill_end, s.stroke, s.shadow, s.inner, s.glow}) out.put(c);
        if (s.effects & Shape::Gradient) for (float f : {s.gradient_angle, s.gradient_from, s.gradient_to}) out.put(f);
        if (s.effects & Shape::Stroke) out.put(s.stroke_width);
        if (s.effects & Shape::Shadow) for (float f : {s.shadow_x, s.shadow_y, s.shadow_blur}) out.put(f);
        if (s.effects & Shape::InnerShadow) for (float f : {s.inner_x, s.inner_y, s.inner_size}) out.put(f);
        if (s.effects & Shape::InnerGlow) out.put(s.glow_size);
        out.put(uint32_t(s.points.size()));
        out.bytes.append(reinterpret_cast<const char *>(s.points.data()), s.points.size() * 2);
        out.put(uint32_t(s.paths.size()));
        for (const auto &[first, curves] : s.paths) { out.put(first); out.put(curves); }
    }
}

bool get_art(Reader &in, Art &art) {
    art = {};
    if (in.get<uint8_t>() != 1) return false;
    art.aspect = in.get<float>();
    art.parts = in.get<uint8_t>();
    const size_t colours = in.get<uint8_t>();
    for (size_t i = 0; in.ok && i < colours; ++i) art.palette.push_back(in.get<uint32_t>());
    const size_t shapes = in.get<uint16_t>();
    if (!in.ok || !colours || !shapes || shapes > kMaxShapes || art.parts > colours ||
        !std::isfinite(art.aspect) || art.aspect < .01f || art.aspect > 100.f) return false;
    const auto length = [&](float low, float high) {
        const float v = in.get<float>();
        if (!std::isfinite(v) || v < low || v > high) in.ok = false;
        return v;
    };
    size_t total = 0;
    for (size_t n = 0; n < shapes; ++n) {
        Shape s;
        s.effects = in.get<uint8_t>();
        for (uint8_t *c : {&s.fill, &s.fill_end, &s.stroke, &s.shadow, &s.inner, &s.glow}) if ((*c = in.get<uint8_t>()) >= colours) return false;
        if (s.effects & ~63u) return false;
        if (s.effects & Shape::Gradient) { s.gradient_angle = length(-3600, 3600); s.gradient_from = length(-8, 8); s.gradient_to = length(-8, 8); }
        if (s.effects & Shape::Stroke) s.stroke_width = length(0, 1);
        if (s.effects & Shape::Shadow) { s.shadow_x = length(-1, 1); s.shadow_y = length(-1, 1); s.shadow_blur = length(0, 1); }
        if (s.effects & Shape::InnerShadow) { s.inner_x = length(-1, 1); s.inner_y = length(-1, 1); s.inner_size = length(0, 1); }
        if (s.effects & Shape::InnerGlow) s.glow_size = length(0, 1);
        const size_t points = in.get<uint32_t>();
        total += points;
        if (!in.ok || points % 2 || total > kMaxPoints * 2 || in.bytes.size() - in.at < points * 2) return false;
        s.points.resize(points);
        if (points) std::memcpy(s.points.data(), in.bytes.data() + in.at, points * 2);
        in.at += points * 2;
        const size_t paths = in.get<uint32_t>();
        if (!in.ok || paths > points || in.bytes.size() - in.at < paths * 8) return false;
        for (size_t i = 0; i < paths; ++i) {
            const auto first = in.get<uint32_t>(), curves = in.get<uint32_t>();
            if (uint64_t(first) + 3ull * curves + 1 > points / 2) return false;
            s.paths.emplace_back(first, curves);
        }
        art.shapes.push_back(std::move(s));
    }
    return in.ok;
}

constexpr char kDigits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

bool read_file(const fs::path &path, std::string &out, uintmax_t limit) {
    std::error_code ec;
    const auto size = fs::file_size(path, ec);
    if (ec || size > limit) return false;
    FILE *f = host_fopen(host_path_utf8(path).c_str(), "rb");
    if (!f) return false;
    out.resize(size_t(size));
    const bool ok = std::fread(out.data(), 1, out.size(), f) == out.size();
    std::fclose(f);
    return ok;
}

// ---- Carbon ----------------------------------------------------------------
std::string title_case(std::string_view raw) {
    std::string out;
    bool start = true;
    for (char c : raw) {
        if (c == '_') { out += ' '; start = true; continue; }
        out += start ? char(std::toupper(static_cast<unsigned char>(c))) : char(std::tolower(static_cast<unsigned char>(c)));
        start = false;
    }
    return out;
}

struct Family { std::string_view prefix; Category category; std::string_view label; };
constexpr Family kFamilies[] = {
    {"FLAMEBODY", Category::Bodies, "Flame body "}, {"STRIPEBODY", Category::Bodies, "Stripe body "},
    {"TRIBALBODY", Category::Bodies, "Tribal body "}, {"BASICBODY", Category::Bodies, "Body "},
    {"FLAME", Category::Flames, "Flame "}, {"STRIPE", Category::Stripes, "Stripe "}, {"TRIBAL", Category::Tribal, "Tribal "},
    {"NUMBER", Category::Numbers, "Number "}, {"PRIMITIVE", Category::Shapes, "Shape "}, {"RACEFLAG", Category::Racing, "Race flag "},
    {"2T_", Category::TwoTone, ""}, {"NF_", Category::Flags, ""}, {"MANUFACTURER_", Category::CarMakers, ""},
    {"AFTERMARKET_", Category::Brands, ""}, {"ST_", Category::CarStripes, ""}, {"CUSTOM_", Category::CarStripes, "Custom "},
    {"CAMOUFLAGE", Category::Patterns, "Camouflage "}, {"PINSTRIPE", Category::Pinstripes, "Pinstripe "},
    {"LOGO_", Category::Emblems, ""}, {"BOSS_", Category::Crews, ""}, {"RED_", Category::Crews, ""},
    {"REWARD_", Category::Emblems, "Reward "}, {"VIRUS_", Category::Specials, ""}, {"DEMO_", Category::Specials, "Demo "},
    {"SE_", Category::Patterns, ""}, {"DSL_", Category::Specials, "DSL "}, {"GI_", Category::Specials, "GI "},
    {"HERO", Category::Specials, ""}, {"CARRERA_AD", Category::Specials, ""}, {"COVER_", Category::Specials, "Cover "},
    {"RX8_", Category::Specials, ""}, {"EA_", Category::Specials, "EA "}, {"THE_SIMS", Category::Specials, ""},
    {"PHARRELL", Category::Specials, ""}, {"LESAMURAI", Category::Specials, ""},
};

void name_item(const std::string &raw, Item &item) {
    item.category = Category::Crews;  // the rest are crew members' own cars
    std::string_view rest = raw, label;
    for (const auto &f : kFamilies) if (raw.starts_with(f.prefix)) {
        item.category = f.category; label = f.label; rest = std::string_view(raw).substr(f.prefix.size());
        if (f.label.empty() && rest.size() < 2) rest = raw;
        break;
    }
    item.name = std::string(label) + title_case(rest);
    if (item.name.empty() || item.name == label) item.name = title_case(raw);
    while (!item.name.empty() && item.name.back() == ' ') item.name.pop_back();
}

struct Chunk { uint32_t id; std::string_view data; };
std::vector<Chunk> chunks(std::string_view data) {
    std::vector<Chunk> out;
    for (size_t at = 0; at + 8 <= data.size();) {
        uint32_t id, size;
        std::memcpy(&id, data.data() + at, 4); std::memcpy(&size, data.data() + at + 4, 4);
        at += 8;
        if (size > data.size() - at) break;
        out.push_back({id, data.substr(at, size)});
        at += size;
    }
    return out;
}
template <class T> T value(std::string_view d, size_t at) {
    T v{};
    if (at + sizeof v <= d.size()) std::memcpy(&v, d.data() + at, sizeof v);
    return v;
}
uint32_t colour(std::string_view d, size_t at) {
    uint32_t c = 0;
    for (int i = 0; i < 4; ++i) c = c << 8 | (at + i < d.size() ? uint8_t(d[at + i]) : 255u);
    return c;
}
uint32_t name_hash(std::string_view s) {
    uint32_t h = 0xFFFFFFFFu;
    for (char c : s) h = h * 33 + uint8_t(std::toupper(static_cast<unsigned char>(c)));
    return h;
}

// Length units: Carbon measures effects in sheets, this format in artwork heights.
bool convert_vinyl(std::string_view data, Item &item) {
    struct Raw { Shape shape; std::vector<uint32_t> colours; };
    std::vector<Raw> raws;
    float low[2]{2, 2}, high[2]{-1, -1}, spill = 0;
    for (const auto &c : chunks(data)) {
        if (c.id != 0x8003CE03u) continue;
        Raw raw;
        Shape &s = raw.shape;
        s.effects = 0;
        uint32_t fill = 0, fill_end = 0, stroke = 0, shadow = 0, inner = 0, glow = 0;
        for (const auto &p : chunks(c.data)) switch (p.id) {
            case 0x3CE05u:
                for (size_t i = 0; i + 4 <= p.data.size(); i += 4) s.paths.emplace_back(value<uint16_t>(p.data, i), value<uint16_t>(p.data, i + 2));
                break;
            case 0x3CE06u:
                s.points.resize(p.data.size() / 4 * 2);
                std::memcpy(s.points.data(), p.data.data(), s.points.size() * 2);
                break;
            case 0x3CE07u: fill = colour(p.data, 0); s.effects |= Shape::Fill; break;
            case 0x3CE08u: stroke = colour(p.data, 0); s.stroke_width = value<float>(p.data, 4); s.effects |= Shape::Stroke; break;
            case 0x3CE09u:
                shadow = colour(p.data, 0); s.effects |= Shape::Shadow;
                s.shadow_x = value<float>(p.data, 4); s.shadow_y = value<float>(p.data, 8); s.shadow_blur = value<float>(p.data, 12);
                break;
            case 0x3CE0Au: glow = colour(p.data, 0); s.glow_size = value<float>(p.data, 8); s.effects |= Shape::InnerGlow; break;
            case 0x3CE0Bu:
                inner = colour(p.data, 0); s.effects |= Shape::InnerShadow;
                s.inner_x = value<float>(p.data, 4); s.inner_y = value<float>(p.data, 8); s.inner_size = value<float>(p.data, 12);
                break;
            case 0x3CE0Cu:
                fill = colour(p.data, 8); fill_end = colour(p.data, 12); s.effects |= Shape::Gradient;
                s.gradient_angle = value<float>(p.data, 0); s.gradient_from = value<float>(p.data, 16); s.gradient_to = value<float>(p.data, 20);
                break;
            default: break;
        }
        std::erase_if(s.paths, [&](const auto &p) { return !p.second || size_t(p.first) + 3 * size_t(p.second) + 1 > s.points.size() / 2; });
        if (s.paths.empty()) continue;
        if (!s.effects) s.effects = Shape::Fill, fill = 0x000000FFu;
        for (float f : {s.stroke_width, s.shadow_x, s.shadow_y, s.shadow_blur, s.inner_x, s.inner_y, s.inner_size, s.glow_size})
            if (!std::isfinite(f) || std::abs(f) > 1.f) return false;
        for (const auto &[first, curves] : s.paths) for (uint32_t i = first; i <= first + 3 * curves; ++i) for (int a = 0; a < 2; ++a) {
            const float v = s.points[size_t(i) * 2 + a] / 65535.f;
            low[a] = std::min(low[a], v); high[a] = std::max(high[a], v);
        }
        spill = std::max({spill, s.stroke_width * .5f, s.effects & Shape::Shadow ? std::max(std::abs(s.shadow_x), std::abs(s.shadow_y)) + s.shadow_blur : 0.f});
        raw.colours = {fill, fill_end, stroke, shadow, inner, glow};
        raws.push_back(std::move(raw));
    }
    if (raws.empty() || raws.size() > kMaxShapes) return false;
    for (int a = 0; a < 2; ++a) {
        low[a] = std::max(0.f, low[a] - spill - .002f); high[a] = std::min(1.f, high[a] + spill + .002f);
        if (high[a] - low[a] < .004f) return false;
    }
    const float bw = high[0] - low[0], bh = high[1] - low[1], cu = .5f * (low[0] + high[0]), cv = .5f * (low[1] + high[1]);
    // Artwork drawn for the car's side lies on the sheet with its top towards the roof.
    const bool side = cu > .62f && bw < .4f;
    const bool whole = !side && (bw > .5f || bh > .5f);
    constexpr float across = .9f, along = 1.f / kSheetBodyLength;  // car lengths per sheet
    Art art;
    item.placement = {cu, cv, side ? bh * along : bw * across, side ? bw * across : bh * along, side ? -90.f : 0.f, side, whole, false};
    if (whole) { item.placement.width = bw; item.placement.height = bh; }
    art.aspect = side ? bh * along / (bw * across) : bw * across / (bh * along);
    const float unit = .5f * (across + along) / (side ? bw * across : bh * along);
    std::vector<uint32_t> effects;
    const auto index = [](std::vector<uint32_t> &list, uint32_t c) {
        const auto it = std::find(list.begin(), list.end(), c);
        if (it != list.end()) return size_t(it - list.begin());
        list.push_back(c);
        return list.size() - 1;
    };
    for (const auto &r : raws) {
        if (r.shape.effects & (Shape::Fill | Shape::Gradient)) index(art.palette, r.colours[0]);
        if (r.shape.effects & Shape::Gradient) index(art.palette, r.colours[1]);
        if (r.shape.effects & Shape::Stroke) index(art.palette, r.colours[2]);
    }
    if (art.palette.empty() || art.palette.size() > 200) return false;
    art.parts = uint8_t(art.palette.size());
    for (auto &r : raws) {
        Shape s = std::move(r.shape);
        for (size_t i = 0; i < s.points.size(); i += 2) {
            const float x = std::clamp((s.points[i] / 65535.f - low[0]) / bw, 0.f, 1.f), y = std::clamp((s.points[i + 1] / 65535.f - low[1]) / bh, 0.f, 1.f);
            s.points[i] = uint16_t((side ? 1.f - y : x) * 65535.f + .5f);
            s.points[i + 1] = uint16_t((side ? x : y) * 65535.f + .5f);
        }
        const auto turn = [&](float &x, float &y) { if (side) { const float t = x; x = -y; y = t; } x *= unit; y *= unit; };
        turn(s.shadow_x, s.shadow_y); turn(s.inner_x, s.inner_y);
        for (float *f : {&s.stroke_width, &s.shadow_blur, &s.inner_size, &s.glow_size}) *f = std::clamp(*f * unit, 0.f, 1.f);
        for (float *f : {&s.shadow_x, &s.shadow_y, &s.inner_x, &s.inner_y}) *f = std::clamp(*f, -1.f, 1.f);
        if (side) s.gradient_angle -= 90.f;
        if (s.effects & (Shape::Fill | Shape::Gradient)) s.fill = uint8_t(index(art.palette, r.colours[0]));
        if (s.effects & Shape::Gradient) s.fill_end = uint8_t(index(art.palette, r.colours[1]));
        if (s.effects & Shape::Stroke) s.stroke = uint8_t(index(art.palette, r.colours[2]));
        // Shadow and glow colours follow the player's choice only when it is the same colour.
        if (s.effects & Shape::Shadow) s.shadow = uint8_t(std::min(index(art.palette, r.colours[3]), kMaxPalette - 1));
        if (s.effects & Shape::InnerShadow) s.inner = uint8_t(std::min(index(art.palette, r.colours[4]), kMaxPalette - 1));
        if (s.effects & Shape::InnerGlow) s.glow = uint8_t(std::min(index(art.palette, r.colours[5]), kMaxPalette - 1));
        art.shapes.push_back(std::move(s));
    }
    item.art = std::make_shared<const Art>(std::move(art));
    return true;
}

// Names are stored only as hashes; the text is in the game's other files.
std::unordered_map<uint32_t, std::string> find_names(const fs::path &game, const std::unordered_set<uint32_t> &keys) {
    std::unordered_map<uint32_t, std::string> out;
    for (const char *file : {"NFSC.exe", "GLOBAL/GLOBALB.BUN", "GLOBAL/attributes.bin", "GLOBAL/gameplay.bin"}) {
        std::string data;
        if (!read_file(game / file, data, 256u << 20)) continue;
        for (size_t i = 0; i < data.size();) {
            const auto word = [&](size_t k) { const auto c = static_cast<unsigned char>(data[k]); return c < 128 && (std::isalnum(c) || c == '_' || c == '-'); };
            size_t end = i;
            while (end < data.size() && word(end)) ++end;
            if (end - i >= 3 && end - i <= 64) {
                std::string text = data.substr(i, end - i);
                for (char &c : text) c = char(std::toupper(static_cast<unsigned char>(c)));
                if (const uint32_t h = name_hash(text); keys.contains(h)) out.emplace(h, std::move(text));
            }
            i = end + 1;
        }
    }
    return out;
}

// Lettering reads the right way on both sides of the car.
constexpr Category kLettering[] = {Category::Numbers, Category::Emblems, Category::Flags, Category::CarMakers, Category::Brands};

// GENERIC_KINGSGENERIC is Kings, 300C_CS_300C is 300C and RX8_YUMI is RX8 Yumi.
// Wraps of a whole crew, which stand with the crew's other designs. Null for any other wrap.
const char *crew_wrap(std::string_view stem) {
    static constexpr const char *kWraps[][2] = {{"21STSTREET", "21st Street"}, {"BLACKHEARTSGENERIC", "Black Hearts"}, {"BUSHIDO", "Bushido"}, {"COLIBRISGENERIC", "Colibris"},
        {"INFERNO", "Inferno"}, {"INFERNOGENERIC", "Inferno 2"}, {"KINGSGENERIC", "Kings"}, {"LESAMURAI", "Le Samurai"}, {"ROTOR4GENERIC", "Rotor 4"}, {"SCORPIOS", "Scorpios"},
        {"SCORPIOSGENERIC", "Scorpios 2"}, {"STACKEDGENERIC1", "Stacked Deck 1"}, {"STACKEDGENERIC2", "Stacked Deck 2"}, {"STACKEDGENERIC3", "Stacked Deck 3"},
        {"STACKEDGENERIC4", "Stacked Deck 4"}, {"TFK", "TFK"}};
    if (stem.starts_with("GENERIC_")) for (const auto &wrap : kWraps) if (stem.substr(8) == wrap[0]) return wrap[1];
    return nullptr;
}
std::string wrap_name(const std::string &stem) {
    if (stem == "GENERIC_HEROCAR") return "M3 GTR";
    std::vector<std::string> words;
    for (size_t from = 0; from < stem.size();) {
        const size_t to = std::min(stem.find_first_of("_ ", from), stem.size());
        std::string word = stem.substr(from, to - from);
        from = to + 1;
        if (const size_t at = word.find("GENERIC"); at != std::string::npos) word.erase(at, 7);
        if (word == "CS") continue;
        if (word.starts_with("RED") && word.size() > 6) word.erase(0, 3);  // a boss's second car
        if (word == "CE") word = "Collector";
        else if (word.starts_with("CE") && word.size() > 5) word.erase(0, 2);
        if (word.empty()) continue;
        if (word.size() > 4 && std::none_of(word.begin(), word.end(), [](char c) { return c >= '0' && c <= '9'; })) word = title_case(word);
        if (std::find(words.begin(), words.end(), word) == words.end()) words.push_back(word);
    }
    // The driver comes first, and the car by its proper name.
    static constexpr const char *kCars[][2] = {{"Challengern", "Challenger"}, {"CHARGER69", "Charger '69"}, {"CHARGER06", "Charger '06"}, {"CORVETTEZ06", "Corvette Z06"},
        {"LANCEREVO9", "Lancer Evo"}, {"CAYMANS", "Cayman S"}, {"Caymans", "Cayman S"}, {"Carreragt", "Carrera GT"}, {"Eclipsegt", "Eclipse GT"}, {"Fordgt", "Ford GT"}, {"Jaguarxk", "Jaguar XK"},
        {"MAZDASPEED3", "Mazdaspeed 3"}, {"Mustanggt", "Mustang GT"}, {"Mustangshlbyo", "Shelby GT500 '67"}, {"Imprezawrxsti", "Impreza"}};
    for (auto &word : words) for (const auto &car : kCars) if (word == car[0]) word = car[1];
    static constexpr const char *kPeople[] = {"Angie", "Kenji", "Wolf", "Darius", "Cross", "Neville", "Sal", "Samson", "Yumi", "Colin", "Nikki"};
    if (words.size() > 1) for (const char *who : kPeople) if (title_case(words.back()) == who) { words.insert(words.begin(), std::string(who) + ":"); words.pop_back(); break; }
    std::string out;
    for (const auto &word : words) out += (out.empty() ? "" : " ") + word;
    return out.empty() ? title_case(stem) : out;
}

bool picture_size(const fs::path &path, bool png, uint32_t &w, uint32_t &h) {
    FILE *f = host_fopen(host_path_utf8(path).c_str(), "rb");
    if (!f) return false;
    uint8_t d[32]{};
    const bool ok = std::fread(d, 1, sizeof d, f) == sizeof d;
    std::fclose(f);
    if (!ok) return false;
    if (png) { w = uint32_t(d[16]) << 24 | d[17] << 16 | d[18] << 8 | d[19]; h = uint32_t(d[20]) << 24 | d[21] << 16 | d[22] << 8 | d[23]; }
    else { std::memcpy(&h, d + 12, 4); std::memcpy(&w, d + 16, 4); }
    return w && h && w <= 8192 && h <= 8192;
}

fs::path wrap_folder(const fs::path &pack) {
    // The largest set that a car's own texture can still show.
    for (const char *sub : {"2048", "4096", "1024", "ORIGINAL"})
        for (const auto &base : {pack / "BINARY" / "FILES", pack / "FILES", pack}) {
            const auto folder = base / sub / "PRECOMPVINYLS_BIN";
            std::error_code ec;
            if (fs::is_directory(folder, ec)) return folder;
        }
    return {};
}
bool is_carbon(const fs::path &folder) {
    std::error_code ec;
    return fs::is_regular_file(folder / "CARS" / "VINYLS" / "VINYLS.BIN", ec);
}
}  // namespace

const char *category_name(Category c) {
    static constexpr const char *names[] = {"Bosses", "Full wraps", "Stripes", "Car stripes", "Pinstripes", "Flames", "Tribal", "Racing",
        "Numbers", "Shapes", "Patterns", "Derby", "Emblems", "National flags", "Two-tone", "Body graphics", "Crews", "Car makers", "Brands", "Specials"};
    static_assert(std::size(names) == size_t(Category::Count));
    return c < Category::Count ? names[size_t(c)] : "";
}

Image rasterize(const Art &art, const std::vector<uint32_t> &colours, uint32_t side) {
    Image out;
    side = std::clamp(side, 8u, 4096u);
    out.width = art.aspect >= 1 ? side : std::max(8u, uint32_t(std::lround(side * art.aspect)));
    out.height = art.aspect >= 1 ? std::max(8u, uint32_t(std::lround(side / art.aspect))) : side;
    const int w = int(out.width), h = int(out.height);
    const size_t count = size_t(w) * h;
    auto palette = art.palette;
    for (size_t i = 0; i < std::min(colours.size(), palette.size()); ++i) palette[i] = colours[i];
    std::vector<float> canvas(count * 4, 0.f);  // premultiplied
    const auto over = [&](size_t k, uint32_t rgba, float cover) {
        const float a = channel(rgba, 3) * std::min(cover, 1.f);
        if (a <= 0) return;
        float *p = &canvas[k * 4];
        for (int c = 0; c < 3; ++c) p[c] = channel(rgba, c) * a + p[c] * (1 - a);
        p[3] = a + p[3] * (1 - a);
    };
    const float height = float(h);
    for (const auto &s : art.shapes) {
        const Lines lines = flatten(s, float(w), float(h));
        const Mask body = fill_mask(lines, w, h);
        const bool filled = s.effects & (Shape::Fill | Shape::Gradient);
        if (s.effects & Shape::Shadow) {
            Mask soft = body;
            blur(soft, w, h, s.shadow_blur * height, 0);
            for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x)
                over(size_t(y) * w + x, palette[s.shadow], shifted(soft, w, h, x, y, s.shadow_x * height, s.shadow_y * height, 0));
        }
        if (s.effects & Shape::Gradient) {
            const float c = std::cos(s.gradient_angle * kPi / 180), sn = std::sin(s.gradient_angle * kPi / 180);
            const float reach = std::max(1e-3f, std::abs(c) + std::abs(sn)), range = s.gradient_to - s.gradient_from;
            const uint32_t from = palette[s.fill], to = palette[s.fill_end];
            for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
                const size_t k = size_t(y) * w + x;
                if (body[k] <= 0) continue;
                const float at = ((x + .5f) / w - .5f) * c + ((y + .5f) / h - .5f) * sn;
                const float t = std::abs(range) < 1e-4f ? 1.f : std::clamp((at / reach + .5f - s.gradient_from) / range, 0.f, 1.f);
                uint32_t mix = 0;
                for (int i = 0; i < 4; ++i) mix = mix << 8 | uint32_t(std::lround((channel(from, i) * (1 - t) + channel(to, i) * t) * 255.f));
                over(k, mix, body[k]);
            }
        } else if (filled) {
            for (size_t k = 0; k < count; ++k) if (body[k] > 0) over(k, palette[s.fill], body[k]);
        }
        const auto inside = [&](uint32_t rgba, float size, float dx, float dy) {
            Mask edge(count);
            for (size_t k = 0; k < count; ++k) edge[k] = 1 - body[k];
            blur(edge, w, h, size * height, 1);
            for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
                const size_t k = size_t(y) * w + x;
                if (body[k] > 0) over(k, rgba, body[k] * std::min(1.f, 1.6f * shifted(edge, w, h, x, y, dx, dy, 1)));
            }
        };
        if (s.effects & Shape::InnerShadow) inside(palette[s.inner], s.inner_size, s.inner_x * height, s.inner_y * height);
        if (s.effects & Shape::InnerGlow) inside(palette[s.glow], s.glow_size, 0, 0);
        if (s.effects & Shape::Stroke) {
            const Mask line = stroke_mask(lines, w, h, s.stroke_width * height * .5f);
            for (size_t k = 0; k < count; ++k) if (line[k] > 0) over(k, palette[s.stroke], line[k]);
        }
    }
    out.rgba.resize(count * 4);
    for (size_t k = 0; k < count; ++k) {
        const float a = canvas[k * 4 + 3];
        for (int c = 0; c < 3; ++c) out.rgba[k * 4 + c] = a > 0 ? uint8_t(std::lround(std::clamp(canvas[k * 4 + c] / a, 0.f, 1.f) * 255.f)) : 0;
        out.rgba[k * 4 + 3] = uint8_t(std::lround(std::clamp(a, 0.f, 1.f) * 255.f));
    }
    return out;
}

std::string encode(const Art &art) {
    Writer w;
    put_art(w, art);
    std::string out;
    const auto &b = w.bytes;
    for (size_t i = 0; i < b.size(); i += 3) {
        const uint32_t v = uint32_t(uint8_t(b[i])) << 16 | (i + 1 < b.size() ? uint32_t(uint8_t(b[i + 1])) << 8 : 0) | (i + 2 < b.size() ? uint8_t(b[i + 2]) : 0);
        out += kDigits[v >> 18]; out += kDigits[v >> 12 & 63];
        if (i + 1 < b.size()) out += kDigits[v >> 6 & 63];
        if (i + 2 < b.size()) out += kDigits[v & 63];
    }
    return out;
}

bool decode(std::string_view text, Art &out) {
    std::array<int8_t, 256> table;
    table.fill(-1);
    for (int i = 0; i < 64; ++i) table[uint8_t(kDigits[i])] = int8_t(i);
    std::string bytes;
    bytes.reserve(text.size() * 3 / 4);
    uint32_t bits = 0; int have = 0;
    for (char c : text) {
        const int v = table[uint8_t(c)];
        if (v < 0) return false;
        bits = bits << 6 | uint32_t(v); have += 6;
        if (have >= 8) { have -= 8; bytes += char(bits >> have & 255); }
    }
    Reader in{bytes};
    return get_art(in, out) && in.at == bytes.size();
}

std::vector<Item> list_pictures(const std::string &folder_utf8) {
    std::vector<Item> out;
    std::error_code ec;
    for (fs::recursive_directory_iterator it(host_path(folder_utf8), ec), end; !ec && it != end; it.increment(ec)) {
        auto ext = host_path_utf8(it->path().extension());
        for (char &c : ext) c = char(std::tolower(static_cast<unsigned char>(c)));
        if (ext != ".dds" && ext != ".png") continue;
        const auto stem = host_path_utf8(it->path().stem()), shelf = host_path_utf8(it->path().parent_path().filename());
        if (stem.empty() || stem.size() > 64) continue;
        Item item;
        item.id = "picture." + shelf + "." + stem;
        item.name = title_case(stem);
        item.category = Category::Specials;
        for (size_t c = 0; c < size_t(Category::Count); ++c) {
            const std::string_view name = category_name(Category(c));
            if (std::equal(name.begin(), name.end(), shelf.begin(), shelf.end(), [](unsigned char a, unsigned char b) { return std::tolower(a) == std::tolower(b); })) item.category = Category(c);
        }
        item.image = host_path_utf8(it->path());
        const bool wrap = item.category == Category::Wraps || item.category == Category::Bosses;
        if (wrap) {
            const char *crew = crew_wrap(stem);
            item.name = crew ? crew : wrap_name(stem);
            if (crew) item.category = Category::Crews;
            item.placement = {.5f, .5f, 1, 1, 0, false, true, false};
        } else {
            uint32_t w = 0, h = 0;
            if (!picture_size(it->path(), ext == ".png", w, h)) continue;
            const float scale = std::min(.3f / float(w), .15f / float(h));
            item.placement.width = float(w) * scale; item.placement.height = float(h) * scale;
            for (const auto c : kLettering) item.placement.readable |= item.category == c;
        }
        out.push_back(std::move(item));
    }
    std::sort(out.begin(), out.end(), [](const Item &a, const Item &b) { return a.name < b.name; });
    return out;
}

bool read_picture(const std::string &path_utf8, uint32_t max_side, Image &out) {
    if (path_utf8.size() > 4 && (path_utf8.ends_with(".png") || path_utf8.ends_with(".PNG"))) {
        out = {};
        return paint_png::read_png_rgba(path_utf8, out.width, out.height, out.rgba) && out.width && out.height && out.width <= 8192 && out.height <= 8192;
    }
    return read_dds(path_utf8, max_side, out);
}

namespace {
size_t block_size(std::string_view format) { return format == "DXT1" ? 8 : format == "DXT5" || format == "DXT3" ? 16 : 0; }
void decode_blocks(const uint8_t *src, std::string_view format, uint32_t w, uint32_t h, Image &out) {
    const size_t block = block_size(format);
    out = {w, h, std::vector<uint8_t>(size_t(w) * h * 4)};
    for (uint32_t by = 0; by < h; by += 4) for (uint32_t bx = 0; bx < w; bx += 4, src += block) {
        uint8_t alpha[16];
        std::fill_n(alpha, 16, uint8_t(255));
        const uint8_t *c = src;
        if (block == 16) {
            c = src + 8;
            if (format == "DXT3") for (int i = 0; i < 16; ++i) alpha[i] = uint8_t((src[i / 2] >> (i % 2 * 4) & 15) * 17);
            else {
                uint8_t a[8] = {src[0], src[1]};
                for (int i = 1; i < 7; ++i) a[i + 1] = a[0] > a[1] ? uint8_t(((7 - i) * a[0] + i * a[1]) / 7) : i < 5 ? uint8_t(((5 - i) * a[0] + i * a[1]) / 5) : i == 5 ? 0 : 255;
                uint64_t v = 0;
                for (int i = 0; i < 6; ++i) v |= uint64_t(src[2 + i]) << (8 * i);
                for (int i = 0; i < 16; ++i) alpha[i] = a[v >> (3 * i) & 7];
            }
        }
        const uint16_t c0 = uint16_t(c[0] | c[1] << 8), c1 = uint16_t(c[2] | c[3] << 8);
        uint8_t rgb[4][4];
        const auto expand = [](uint16_t v, uint8_t *o) { o[0] = uint8_t((v >> 11) * 255 / 31); o[1] = uint8_t((v >> 5 & 63) * 255 / 63); o[2] = uint8_t((v & 31) * 255 / 31); o[3] = 255; };
        expand(c0, rgb[0]); expand(c1, rgb[1]);
        const bool three = block == 8 && c0 <= c1;
        for (int i = 0; i < 3; ++i) {
            rgb[2][i] = uint8_t(three ? (rgb[0][i] + rgb[1][i]) / 2 : (2 * rgb[0][i] + rgb[1][i]) / 3);
            rgb[3][i] = uint8_t(three ? 0 : (rgb[0][i] + 2 * rgb[1][i]) / 3);
        }
        rgb[2][3] = 255; rgb[3][3] = three ? 0 : 255;
        for (uint32_t y = 0; y < 4 && by + y < h; ++y) for (uint32_t x = 0; x < 4 && bx + x < w; ++x) {
            const uint8_t *p = rgb[c[4 + y] >> (2 * x) & 3];
            uint8_t *o = &out.rgba[(size_t(by + y) * w + bx + x) * 4];
            o[0] = p[0]; o[1] = p[1]; o[2] = p[2]; o[3] = block == 16 ? alpha[y * 4 + x] : p[3];
        }
    }
}

bool unpack_jdlz(std::string_view in, std::string &out, size_t size) {
    const auto byte = [&](size_t at) -> uint32_t { return at < in.size() ? uint8_t(in[at]) : 0u; };
    const size_t start = out.size(), end = start + size;
    uint32_t copies = 1, longs = 1;
    for (size_t at = 0; out.size() < end;) {
        if (at >= in.size()) return false;
        if (copies == 1) copies = byte(at++) | 0x100;
        if (longs == 1) longs = byte(at++) | 0x100;
        if (copies & 1) {
            const uint32_t a = byte(at), b = byte(at + 1);
            at += 2;
            const size_t length = longs & 1 ? (b | (a & 0xF0) << 4) + 3 : (a & 0x1F) + 3, back = longs & 1 ? (a & 0x0F) + 1 : (b | (a & 0xE0) << 3) + 17;
            if (back > out.size() - start || length > end - out.size()) return false;
            for (size_t n = 0; n < length; ++n) out.push_back(out[out.size() - back]);
            longs >>= 1;
        } else out.push_back(char(byte(at++)));
        copies >>= 1;
    }
    return true;
}
bool unpack_huff(std::string_view in, std::string &out, size_t size) {
    size_t bit = 0;
    const auto bits = [&](int count) {
        uint32_t v = 0;
        for (; count > 0; --count, ++bit) v = v << 1 | (bit / 8 < in.size() ? uint8_t(in[bit / 8]) >> (7 - bit % 8) & 1 : 0);
        return v;
    };
    const auto number = [&] {
        int n = 2;
        while (!bits(1)) if (++n > 24) return 0u;
        return bits(n) + (1u << n) - 4;
    };
    const uint32_t kind = bits(16);
    if ((kind & 0xFEFF) != 0x30FB) return false;
    if (kind & 0x100) bits(24);
    if (bits(24) != size) return false;
    const uint32_t clue = bits(8);
    uint32_t delta[33]{}, limit[33]{}, chars = 0, code = 0;
    int longest = 1;
    for (;; ++longest) {
        if (longest > 16) return false;
        code <<= 1;
        delta[longest] = code - chars;
        const uint32_t count = number();
        chars += count; code += count;
        if (chars > 256) return false;
        limit[longest] = code;
        if (count && !(code << (16 - longest) & 0xFFFF)) break;
    }
    uint8_t symbols[256]{};
    bool used[256]{};
    uint32_t next = 255;
    for (uint32_t n = 0; n < chars; ++n) {
        uint32_t leap = number() + 1;
        for (int turns = 0; leap; ++turns) {
            if (turns > 70000) return false;
            next = (next + 1) & 255;
            if (!used[next]) --leap;
        }
        used[next] = true;
        symbols[n] = uint8_t(next);
    }
    const size_t start = out.size(), end = start + size;
    for (;;) {
        if (bit / 8 > in.size()) return false;
        uint32_t v = 0;
        int length = 0;
        do { if (++length > longest) return false; v = v << 1 | bits(1); } while (v >= limit[length]);
        const uint32_t at = v - delta[length];
        if (at >= chars) return false;
        if (symbols[at] != clue) { if (out.size() >= end) return false; out.push_back(char(symbols[at])); continue; }
        if (const uint32_t run = number()) {
            if (out.size() == start || run > end - out.size()) return false;
            out.append(run, out.back());
        } else if (bits(1)) break;
        else { if (out.size() >= end) return false; out.push_back(char(bits(8))); }
    }
    return out.size() == end;
}
bool unpack_texture(std::string_view in, std::string &out, size_t size) {
    out.assign(size, 0);
    size_t filled = 0;
    std::string piece;
    for (size_t at = 0; filled < size && value<uint32_t>(in, at) == 0x55441122u;) {
        const uint32_t length = value<uint32_t>(in, at + 4), packed = value<uint32_t>(in, at + 8), to = value<uint32_t>(in, at + 12);
        if (packed < 40 || packed > in.size() - at || to > size || length > size - to) return false;
        const auto data = in.substr(at + 24, packed - 24);
        piece.clear();
        if (data.starts_with("JDLZ") ? !unpack_jdlz(data.substr(16), piece, length) : data.starts_with("HUFF") ? !unpack_huff(data.substr(16), piece, length) : true) return false;
        std::copy(piece.begin(), piece.end(), out.begin() + to);
        filled += length;
        at += (packed + 3) & ~size_t(3);
    }
    return filled == size;
}
}  // namespace

bool read_dds(const std::string &path_utf8, uint32_t max_side, Image &out) {
    std::string d;
    if (!read_file(host_path(path_utf8), d, 128u << 20) || d.size() < 128 || std::memcmp(d.data(), "DDS ", 4)) return false;
    uint32_t h = value<uint32_t>(d, 12), w = value<uint32_t>(d, 16);
    const uint32_t mips = std::max(1u, value<uint32_t>(d, 28));
    const std::string_view format(d.data() + 84, 4);
    const size_t block = block_size(format);
    if (!block || !w || !h || w > 8192 || h > 8192) return false;
    size_t at = 128;
    const auto bytes = [&] { return size_t((w + 3) / 4) * ((h + 3) / 4) * block; };
    for (uint32_t m = 1; m < mips && std::max(w, h) > max_side && at + bytes() < d.size(); ++m) { at += bytes(); w = std::max(1u, w / 2); h = std::max(1u, h / 2); }
    if (d.size() - at < bytes()) return false;
    decode_blocks(reinterpret_cast<const uint8_t *>(d.data()) + at, format, w, h, out);
    return true;
}

// Carbon keeps each texture as a row of packed pieces, its name and size in the last 0x94 bytes.
bool read_carbon_wraps(const std::string &game_folder, const WrapVisit &visit) {
    std::string data, raw;
    if (!read_file(host_path(game_folder) / "CARS" / "PRECOMPVINYLS" / "PRECOMPVINYLS.BIN", data, 64u << 20)) return false;
    for (const auto &package : chunks(data)) if (package.id == 0xB3300000u) for (const auto &part : chunks(package.data)) if (part.id == 0xB3310000u)
        for (const auto &list : chunks(part.data)) if (list.id == 0x33310003u) for (size_t at = 0; at + 24 <= list.data.size(); at += 24) {
            const uint32_t from = value<uint32_t>(list.data, at + 4), packed = value<uint32_t>(list.data, at + 8), size = value<uint32_t>(list.data, at + 12);
            if (from > data.size() || packed > data.size() - from || size < 0x94 || size > 32u << 20 || !unpack_texture(std::string_view(data).substr(from, packed), raw, size)) continue;
            const std::string_view info = std::string_view(raw).substr(size - 0x94);
            const uint32_t w = value<uint16_t>(info, 0x28), h = value<uint16_t>(info, 0x2A);
            const auto text = info.substr(0x59, 0x23), format = info.substr(0x88, 4);
            const size_t need = size_t((w + 3) / 4) * ((h + 3) / 4) * block_size(format);
            if (!need || need > size - 0x94 || w > 4096 || h > 4096) continue;
            Image picture;
            decode_blocks(reinterpret_cast<const uint8_t *>(raw.data()), format, w, h, picture);
            if (!visit(std::string(text.substr(0, text.find('\0'))), std::move(picture))) return true;
        }
    return true;
}

Category wrap_category(std::string_view name) {
    for (const char *who : {"_REDANGIE", "_ANGIE", "_REDKENJI", "_KENJI", "_REDWOLF", "_WOLF", "_DARIUS", "_CROSS", "_HEROCAR"}) if (name.ends_with(who)) return Category::Bosses;
    return Category::Wraps;
}

Sources find_sources() {
    Sources out;
    std::vector<fs::path> folders, roots;
#ifdef _WIN32
    for (const char *key : {"SOFTWARE\\WOW6432Node\\Electronic Arts\\Need for Speed Carbon", "SOFTWARE\\Electronic Arts\\Need for Speed Carbon"})
        for (const char *name : {"Install Dir", "InstallDir", "Path"}) {
            char text[MAX_PATH * 2]{};
            DWORD size = sizeof text - 1;
            if (RegGetValueA(HKEY_LOCAL_MACHINE, key, name, RRF_RT_REG_SZ, nullptr, text, &size) == ERROR_SUCCESS && *text) folders.emplace_back(text);
        }
    // Fixed drives only: a sleeping network or optical drive would stall the search.
    for (char letter = 'A'; letter <= 'Z'; ++letter) {
        const char root[] = {letter, ':', '\\', 0};
        if (GetDriveTypeA(root) == DRIVE_FIXED) roots.emplace_back(root);
    }
    if (const char *home = std::getenv("USERPROFILE")) { roots.push_back(fs::path(home) / "Downloads"); roots.push_back(fs::path(home) / "Desktop"); }
#else
    if (const char *home = std::getenv("HOME")) { roots.emplace_back(home); roots.push_back(fs::path(home) / "Downloads"); }
#endif
    for (const auto &root : roots) for (const char *sub : {"", "Games", "Program Files (x86)", "Program Files (x86)/EA GAMES", "Program Files (x86)/Electronic Arts", "Program Files", "Program Files/EA GAMES", "EA Games"})
        folders.push_back(root / sub / "Need for Speed Carbon");
    for (const auto &folder : folders) if (out.carbon.empty() && is_carbon(folder)) out.carbon = host_path_utf8(folder);
    for (const auto &root : roots) {
        std::error_code ec;
        for (fs::directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end; !ec && it != end && out.pack.empty(); it.increment(ec)) {
            std::error_code kind;
            if (!it->is_directory(kind) || !host_path_utf8(it->path().filename()).starts_with("NFSC HD Vinyls")) continue;
            auto folder = wrap_folder(it->path());
            for (fs::directory_iterator in(it->path(), kind), last; folder.empty() && !kind && in != last; in.increment(kind)) folder = wrap_folder(in->path());
            if (!folder.empty()) out.pack = host_path_utf8(folder);
        }
    }
    return out;
}

Sources sources_near(const std::string &path_utf8) {
    Sources out;
    fs::path at = host_path(path_utf8).parent_path();
    for (int i = 0; i < 6 && !at.empty(); ++i) {
        if (out.carbon.empty() && is_carbon(at)) out.carbon = host_path_utf8(at);
        if (out.pack.empty()) if (const auto folder = wrap_folder(at); !folder.empty()) out.pack = host_path_utf8(folder);
        if (at == at.parent_path()) break;
        at = at.parent_path();
    }
    return out;
}

std::vector<Item> read_carbon(const std::string &game_folder, std::string &error) {
    std::vector<Item> out;
    const fs::path game = host_path(game_folder);
    std::string data;
    if (!read_file(game / "CARS" / "VINYLS" / "VINYLS.BIN", data, 64u << 20)) { error = "Carbon's vinyls could not be read"; return out; }
    std::vector<std::pair<uint32_t, std::string_view>> found;
    std::unordered_set<uint32_t> keys;
    for (const auto &c : chunks(data)) {
        if (c.id != 0x8003CE00u) continue;
        uint32_t key = 0;
        for (const auto &p : chunks(c.data)) if (p.id == 0x3CE01u) key = value<uint32_t>(p.data, 16);
        found.emplace_back(key, c.data);
        keys.insert(key);
    }
    const auto names = find_names(game, keys);
    std::unordered_set<std::string> ids;
    for (size_t i = 0; i < found.size(); ++i) {
        Item item;
                const auto name = names.find(found[i].first);
        const std::string raw = name == names.end() ? "SPECIAL_" + std::to_string(i) : name->second;
        name_item(raw, item);
        if (name == names.end()) { item.category = Category::Specials; item.name = "Special " + std::to_string(i); }
        item.id = "nfsc." + raw;
        while (!ids.insert(item.id).second) { item.id += "b"; item.name += " B"; }
        if (!convert_vinyl(found[i].second, item)) continue;
        for (const auto c : kLettering) item.placement.readable |= item.category == c;
        out.push_back(std::move(item));
    }
    if (out.empty()) error = "No vinyls found in this Carbon install";
    return out;
}

// Packs name their vinyls after Carbon's files. People read crews and cars by their proper names.
std::string proper_name(const std::string &name) {
    static constexpr const char *kWords[][2] = {{"Stacked", "Stacked Deck"}, {"Generic", "Crew"}, {"Generic3", "3"}, {"Generic4", "4"}, {"Generic5", "5"}, {"Dariushenchman", "Darius Henchman"},
        {"Tfk", "TFK"}, {"Lesamurai", "Le Samurai"}, {"Rotor4", "Rotor 4"}, {"787", "Rotor 4"}, {"240sx", "240SX"}, {"300c", "300C"}, {"350z", "350Z"}, {"911turbo", "911 Turbo"},
        {"997gt3rs", "911 GT3 RS"}, {"Camaron", "Camaro Concept"}, {"Carreragt", "Carrera GT"}, {"Caymans", "Cayman S"}, {"Ccx", "CCX"}, {"Challenger71", "Challenger '71"}, {"Challengern", "Challenger"},
        {"Challengern2", "Challenger 2"}, {"Charger69", "Charger '69"}, {"Charger06", "Charger '06"}, {"Clk500", "CLK 500"}, {"Corvettez06", "Corvette Z06"}, {"Db9", "DB9"}, {"Eclipsegt", "Eclipse GT"},
        {"Fordgt", "Ford GT"}, {"Fordgt2", "Ford GT 2"}, {"Fordgt3", "Ford GT 3"}, {"Gto", "GTO"}, {"Gt500", "GT500"}, {"Imprezawrxsti", "Impreza WRX STI"}, {"Sti", "STI"}, {"Is300", "IS 300"},
        {"Jaguarxk", "Jaguar XK"}, {"Lancerevo9", "Lancer Evo 9"}, {"Mazdaspeed3", "Mazdaspeed 3"}, {"Mr2", "MR2"}, {"Murcielago640", "Murcielago LP640"}, {"Mustanggt", "Mustang GT"},
        {"Mustangshlbyn", "Shelby GT500"}, {"Mustangshlbyn2", "Shelby GT500 2"}, {"Mustangshlbyn3", "Shelby GT500 3"}, {"Mustangshlbyo", "Shelby GT500 '67"}, {"Rx7", "RX7"}, {"Rx8", "RX8"}, {"Sl65", "SL 65"}, {"Slr", "SLR"}};
    std::string out;
    for (size_t from = 0; from < name.size();) {
        const size_t to = std::min(name.find(' ', from), name.size());
        std::string word = name.substr(from, to - from);
        for (const auto &known : kWords) if (word == known[0]) { word = known[1]; break; }
        if (!word.empty()) out += (out.empty() ? "" : " ") + word;
        from = to + 1;
    }
    return out;
}

constexpr std::string_view kPackMagic = "EODVINYL1";
bool write_pack(const std::string &path_utf8, const std::vector<Item> &items) {
    Writer w;
    w.bytes = kPackMagic;
    w.put(uint32_t(items.size()));
    for (const auto &item : items) {
        w.text(item.id); w.text(item.name);
        w.put(uint8_t(item.category));
        const auto &p = item.placement;
        for (float f : {p.u, p.v, p.width, p.height, p.rotation}) w.put(f);
        w.put(uint8_t(p.mirror | p.stretch << 1 | p.readable << 2));
        if (!item.art) return false;
        put_art(w, *item.art);
    }
    const auto path = host_path(path_utf8);
    auto temporary = path;
    temporary += ".tmp";
    FILE *f = host_fopen(host_path_utf8(temporary).c_str(), "wb");
    if (!f) return false;
    const bool ok = std::fwrite(w.bytes.data(), 1, w.bytes.size(), f) == w.bytes.size();
    std::error_code ec;
    if (std::fclose(f) != 0 || !ok) { fs::remove(temporary, ec); return false; }
    fs::rename(temporary, path, ec);
    return !ec;
}

bool read_pack(const std::string &path_utf8, std::vector<Item> &items) {
    std::string data;
    items.clear();
    if (!read_file(host_path(path_utf8), data, 256u << 20) || !data.starts_with(kPackMagic)) return false;
    Reader in{data, kPackMagic.size()};
    const auto count = in.get<uint32_t>();
    std::map<std::string, int> used;
    for (uint32_t i = 0; i < count; ++i) {
        Item item;
        item.id = in.text(128); item.name = proper_name(in.text(128));
        const auto category = in.get<uint8_t>();
        if (category >= uint8_t(Category::Count)) return false;
        item.category = Category(category);
        if (const int n = ++used[std::to_string(category) + item.name]; n > 1) item.name += " " + std::to_string(n);
        auto &p = item.placement;
        for (float *f : {&p.u, &p.v, &p.width, &p.height, &p.rotation}) if (!std::isfinite(*f = in.get<float>())) return false;
        const auto flags = in.get<uint8_t>();
        p.mirror = flags & 1; p.stretch = flags & 2; p.readable = flags & 4;
        Art art;
        if (!get_art(in, art)) return false;
        item.art = std::make_shared<const Art>(std::move(art));
        items.push_back(std::move(item));
    }
    return in.ok;
}

}  // namespace vinyl
