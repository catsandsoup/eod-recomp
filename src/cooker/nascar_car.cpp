#include "cooker/nascar_car.h"

#include "cooker/nascar_track.h"
#include "cooker/retail_writer.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <set>

namespace eod::cooker {
namespace {
using namespace writer;
using Vec = std::array<float, 3>;
constexpr float kInch = 0.0254f;

// ---------------------------------------------------------------- what the source game contains
struct Box {  // a detachable panel: every outside triangle of the groups in `from` inside the box
    uint32_t group, from;
    Vec lo, hi;
};
struct Body {
    const char *chassis, *name, *style;  // style: drivers of this make use the body ("" = all others)
    uint32_t visible;                    // source part groups this make shows (0x16ED78 in the source game)
};
struct Series {
    const char *id, *slug, *title, *archive, *paint_archive, *roster, *body_texture, *setup, *surface, *sound;
    const char *wheels, *shared;  // three letters, the wheel part names; two letters, "*nc.res/650.tex" just fits the game's name fields
    std::array<int, 3> stats;  // speed, handling, durability
    std::vector<Body> bodies;
    std::vector<Box> panels;
    uint16_t first_number;     // vehicle numbers in the game: fixed for good, in the order of `paints`
    std::vector<uint16_t> paints;
};
constexpr float kFar = 9;
constexpr uint32_t kFront = 1u << 1, kBody = 1u << 9, kRear = 1u << 10;
// Panel groups the game detaches: 2 hood, 3/4 right/left fender, 5/6 right/left door, 11 rear lid, 12/13 bumpers.
const std::vector<Series> &all_series() {
    static const std::vector<Series> s = {
        {"cup", "NASCAR Cup", "NASCAR Cup cars", "STOCK.CAR", "PAINT256.RES", "cup.val", "stock1.tex", "default", "tarmac", "eng1", "ncu", "NC", {10, 8, 6},
         {{"CupChevy", "Cup Chevrolet", "", 0x1867}, {"CupFord", "Cup Ford", "ford", 0x1B07}, {"CupPontiac", "Cup Pontiac", "pontiac", 0x1E07}, {"CupDodge", "Cup Dodge", "dodge", 0x1999}},
         {{12, kFront, {-kFar, -1, 2.05f}, {kFar, kFar, kFar}}, {3, kFront, {0.62f, -1, 0.85f}, {kFar, kFar, 2.05f}}, {4, kFront, {-kFar, -1, 0.85f}, {-0.62f, kFar, 2.05f}},
          {11, kRear, {-0.88f, 0.80f, -kFar}, {0.88f, kFar, 0}}, {13, kRear, {-kFar, -1, -kFar}, {kFar, 0.55f, -2.55f}},
          {5, kBody, {0.80f, -1, -0.75f}, {kFar, 1.22f, 0.72f}}, {6, kBody, {-kFar, -1, -0.75f}, {-0.80f, 1.22f, 0.72f}}},
         650, {1, 2, 4, 5, 6, 7, 8, 12, 17, 18, 20, 21, 22, 24, 28, 29, 31, 33, 36, 40, 43, 55, 77, 88, 97, 99, 101, 111, 112, 113, 115, 116, 117, 118, 119, 121, 131, 141, 151, 161, 171, 181, 211, 902, 943}},
        {"truck", "NASCAR Trucks", "NASCAR Craftsman trucks", "TRUCK.CAR", "TRUCKSET.RES", "truck.val", "truck1.tex", "truck", "tarmac", "eng1", "ntr", "NT", {9, 6, 8},
         {{"RaceTruck", "Race Truck", "", 0x1807}, {"DodgeTruck", "Race Truck Dodge", "dodge", 0x1819}},
         {{12, kFront, {-kFar, -1, 2.05f}, {kFar, kFar, kFar}}, {3, kFront, {0.62f, -1, 0.85f}, {kFar, kFar, 2.05f}}, {4, kFront, {-kFar, -1, 0.85f}, {-0.62f, kFar, 2.05f}},
          {11, kBody, {-kFar, 0.42f, -kFar}, {kFar, 0.98f, -2.60f}}, {13, kBody, {-kFar, -1, -kFar}, {kFar, 0.42f, -2.45f}},
          {5, kBody, {0.80f, -1, -0.55f}, {kFar, 1.30f, 0.80f}}, {6, kBody, {-kFar, -1, -0.55f}, {-0.80f, 1.30f, 0.80f}}},
         695, {4, 8, 14, 15, 18, 46, 50, 52, 60, 62, 72, 88, 90, 203, 205, 215, 218, 221, 224, 229, 235, 237, 241, 248, 253, 258, 264, 268, 275, 277, 282, 285, 291, 296, 299, 907, 908}},
        {"mod", "NASCAR Modifieds", "NASCAR Featherlite Modifieds", "MODIFIED.CAR", "MODFYSET.RES", "modified.val", "modfied1.tex", "modified", "tarmac", "eng4", "nmo", "NM", {8, 9, 4},
         {{"Modified", "Modified", "", 0x1807}},  // the body sits 0.1 m left of the centre line
         {{12, kBody, {-kFar, -1, 1.95f}, {kFar, kFar, kFar}}, {2, kBody, {-kFar, 0.60f, 0.85f}, {kFar, kFar, 1.95f}},
          {11, kBody, {-0.90f, 0.72f, -kFar}, {0.70f, kFar, -1.35f}}, {13, kBody, {-kFar, -1, -kFar}, {kFar, 0.60f, -2.20f}},
          {5, kBody, {0.40f, -1, -0.70f}, {kFar, 0.95f, 0.75f}}, {6, kBody, {-kFar, -1, -0.70f}, {-0.60f, 0.95f, 0.75f}}},
         732, {1, 302, 311, 313, 316, 321, 324, 327, 331, 342, 356, 362, 369, 373, 375, 377, 382, 383, 386, 392, 399}},
        {"hobby", "NASCAR Hobby Stocks", "NASCAR dirt track hobby stocks", "HOBBY.CAR", "HOBBYSET.RES", "dirt.val", "hobby.tex", "dirtc", "dirt", "eng3", "ndt", "NH", {6, 6, 7},
         {{"HobbyStock", "Hobby Stock", "", 0x1807}},
         {{12, kBody, {-kFar, -1, 2.20f}, {kFar, kFar, kFar}}, {2, kBody, {-0.72f, 0.60f, 0.98f}, {0.72f, kFar, 2.20f}},
          {3, kBody, {0.72f, -1, 0.98f}, {kFar, kFar, 2.20f}}, {4, kBody, {-kFar, -1, 0.98f}, {-0.72f, kFar, 2.20f}},
          {11, kBody, {-0.78f, 0.78f, -kFar}, {0.78f, kFar, -1.65f}}, {13, kBody, {-kFar, -1, -kFar}, {kFar, 0.55f, -2.40f}},
          {5, kBody, {0.72f, -1, -0.62f}, {kFar, 1.22f, 0.80f}}, {6, kBody, {-kFar, -1, -0.62f}, {-0.72f, 1.22f, 0.80f}}},
         753, {1, 402, 408, 424, 425, 428, 429, 434, 442, 444, 450, 456, 459, 463, 468, 471, 476, 480, 482, 484, 486}},
        {"pace", "NASCAR Pace Car", "NASCAR pace car", "PACECAR.CAR", "", "", "pacecar.tex", "default", "tarmac", "eng1", "npc", "NP", {7, 7, 7},
         {{"PaceCar", "Pace Car", "", 0xFFFFFFFF}},
         {{12, kBody, {-kFar, -1, 2.05f}, {kFar, kFar, kFar}}, {2, kBody, {-0.72f, 0.48f, 0.92f}, {0.72f, kFar, 2.05f}},
          {3, kBody, {0.72f, -1, 0.92f}, {kFar, kFar, 2.05f}}, {4, kBody, {-kFar, -1, 0.92f}, {-0.72f, kFar, 2.05f}},
          {11, kBody, {-0.88f, 0.80f, -kFar}, {0.88f, 1.12f, -1.90f}}, {13, kBody, {-kFar, -1, -kFar}, {kFar, 0.55f, -2.55f}},
          {5, kBody, {0.80f, -1, -0.75f}, {kFar, 1.22f, 0.72f}}, {6, kBody, {-kFar, -1, -0.75f}, {-0.80f, 1.22f, 0.72f}}},
         774, {0}},
    };
    return s;
}
// Parts that stay on the car and never bend: cage, driver, engine, trim.
bool fixed_part(const Series &s, const std::string &tex) {
    static const std::set<std::string> cup = {"rollwht.tex", "airhose.tex", "nsuit.tex", "padding.tex", "swindnet.tex"};
    static const std::set<std::string> rest = {"nsuit.tex", "rollblk.tex", "rollslv.tex", "rollbar.tex", "padding.tex", "airclean.tex", "filter.tex",
                                               "pipe.tex", "windcage.tex", "flagger.tex", "spoke.tex", "wheel2.tex", "lights.tex"};
    return (std::string_view(s.id) == "cup" ? cup : rest).count(tex) != 0;
}

struct SourceArchive {
    Bytes bytes;
    std::map<std::string, SourceMember> members;
    View find(const std::string &name) const { const auto it = members.find(lower(name)); return it == members.end() ? View{} : it->second.data; }
};
struct Disc {
    std::map<std::string, SourceArchive> res;  // by file name
    const Archive *donor = nullptr;            // a car of the game: shared tables the source game has no equivalent for
    const SourceArchive &operator[](const std::string &n) const { return res.at(n); }
    View any(const std::vector<std::string> &where, const std::string &name) const {
        for (const auto &w : where) if (View v = res.at(w).find(name); !v.empty()) return v;
        return {};
    }
};

// ---------------------------------------------------------------- key/value tables
const KeyValueSection *section(const Sections &t, std::string_view name) {
    for (const auto &s : t) if (s.name == name) return &s;
    return nullptr;
}
std::string value(const KeyValueSection &s, std::string_view key, std::string fallback = {}) {
    const auto *v = s.find(key);
    return v ? *v : fallback;
}
void set(KeyValueSection &s, const std::string &key, const std::string &v) {
    for (auto &kv : s.pairs) if (kv.first == key) { kv.second = v; return; }
    s.pairs.emplace_back(key, v);
}
void erase(KeyValueSection &s, const std::string &key) { std::erase_if(s.pairs, [&](const auto &kv) { return kv.first == key; }); }
std::string text(const char *f, double v) { char b[64]; std::snprintf(b, sizeof b, f, v); return b; }
std::string text(const Vec &v, const char *f = "%.5f") { return text(f, v[0]) + ", " + text(f, v[1]) + ", " + text(f, v[2]); }
Vec vec(const std::string &s) { Vec v{}; std::sscanf(s.c_str(), "%f , %f , %f", &v[0], &v[1], &v[2]); return v; }
Bytes table(Sections t) { for (auto &s : t) std::sort(s.pairs.begin(), s.pairs.end()); return write_table(t, uint32_t(t.size())); }
bool read_table(View d, Sections &out, std::string &error) { return !d.empty() && parse_key_value_table(d.data(), d.size(), out, error); }

// ---------------------------------------------------------------- models
struct Part { Bytes head, stream; };
struct Helper { std::string name; std::array<float, 9> turn{1, 0, 0, 0, 1, 0, 0, 0, 1}; Vec at{}; };
struct Model { Bytes head; std::vector<Part> parts; std::vector<Helper> helpers; bool has_helpers = false; uint32_t records = 0; };

std::string texture_of(const Part &p) { return lower(cstr(p.head, 8, 16)); }
void set_texture(Part &p, const std::string &t) { for (size_t i = 0; i < 16; ++i) p.head[8 + i] = i < t.size() ? uint8_t(t[i]) : 0; }
uint32_t group_of(const Part &p) { return get<uint32_t>(p.head, 0x18) & 0xFFFF; }
void set_group(Part &p, uint32_t g) { put(p.head, 0x18, (get<uint32_t>(p.head, 0x18) & 0xFFFF0000u) | g); }

struct Unpack { uint32_t cmd = 0, num = 0, mode = 0; size_t at = 0; std::array<uint32_t, 4> row{}; };
struct Batch { size_t begin = 0, end = 0; uint32_t count = 0, program = 0; std::map<uint32_t, Unpack> unpacks; std::array<uint32_t, 8> origin{}; };
size_t unpack_bytes(uint32_t cmd, uint32_t num) {
    const size_t n = num ? num : 256, vn = cmd >> 2 & 3, vl = cmd & 3;
    return ((vl == 3 ? n * 2 : n * (4u >> vl) * (vn + 1)) + 3) & ~size_t(3);
}
std::vector<Batch> batches_of(View s) {
    std::vector<Batch> out;
    Batch cur;
    std::array<uint32_t, 4> row{};
    uint32_t mode = 0;
    for (size_t p = 0; p + 4 <= s.size();) {
        const uint32_t w = get<uint32_t>(s, p), cmd = w >> 24 & 0x7F, num = w >> 16 & 0xFF, imm = w & 0xFFFF;
        size_t end = p + 4;
        if (cmd >= 0x60) { cur.unpacks[imm & 0x3FF] = {cmd, num ? num : 256, mode, p + 4, row}; end += unpack_bytes(cmd, num); }
        else if (cmd == 0x05) mode = imm & 3;
        else if (cmd == 0x20) end += 4;
        else if (cmd == 0x30 || cmd == 0x31) { if (cmd == 0x30) for (int k = 0; k < 4; ++k) row[k] = get<uint32_t>(s, p + 4 + 4 * k); end += 16; }
        else if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17) {
            if (const auto c = cur.unpacks.find(0); c != cur.unpacks.end()) cur.count = get<uint32_t>(s, c->second.at) & 0x7FFF;
            if (const auto o = cur.unpacks.find(198); o != cur.unpacks.end()) for (int k = 0; k < 8; ++k) cur.origin[k] = get<uint32_t>(s, o->second.at + 4 * k);
            cur.program = imm;
            cur.end = end;
            out.push_back(std::move(cur));
            cur = {};
            cur.begin = end;
        }
        p = end;
    }
    return out;
}
Vec position(View s, const Batch &b, uint32_t i) {
    const Unpack &u = b.unpacks.at(2);
    Vec v;
    for (int c = 0; c < 3; ++c) v[c] = as_float((u.mode == 1 ? u.row[c] : 0) + get<uint16_t>(s, u.at + 6 * i + 2 * c)) + as_float(b.origin[4 + c]);
    return v;
}
void collect(const Part &p, std::vector<Vec> &out) {
    for (const Batch &b : batches_of(p.stream)) for (uint32_t i = 0; i < b.count; ++i) out.push_back(position(p.stream, b, i));
}
uint16_t quantised(float v, uint32_t row, uint32_t origin) {
    const float base = as_float(row), step = as_float(row + 1) - base;
    return uint16_t(std::clamp(std::lround((v - as_float(origin) - base) / step), 0L, 0xFFFFL));
}

// The two games' draw programs take the same batches with other normals, skin weights and entry points.
bool convert_stream(View s, Bytes &out, std::string &error) {
    out.clear();
    bool uv_row = false;
    for (size_t p = 0; p + 4 <= s.size();) {
        const uint32_t code = get<uint32_t>(s, p), cmd = code >> 24 & 0x7F, num = code >> 16 & 0xFF, imm = code & 0xFFFF, n = num ? num : 256;
        size_t end = p + 4;
        if (cmd >= 0x60) {
            end += unpack_bytes(cmd, num);
            if (end > s.size()) { error = "truncated mesh"; return false; }
            const uint32_t kind = cmd & 0x6F;
            if (kind == 0x6F) {  // 5-bit normals -> 8-bit
                for (uint32_t v : {0x30000000u, 0x47800000u, 0x47800000u, 0x47800000u, 0x7F80u, (code & 0x80000000u) | (0x6Eu | (cmd & 0x10)) << 24 | num << 16 | imm}) add(out, v);
                for (uint32_t i = 0; i < n; ++i) {
                    const uint16_t v = get<uint16_t>(s, p + 4 + 2 * i);
                    for (uint8_t b : {uint8_t((v & 31) << 3), uint8_t((v >> 5 & 31) << 3), uint8_t((v >> 10 & 31) << 3), uint8_t(v >> 15 << 7)}) out.push_back(b);
                }
            } else if (kind == 0x62) {  // one bone -> weighted bones (filled in by skin())
                for (uint32_t v : {0x30000000u, 0u, 0u, 0x47000000u, 0x47000000u, 0x05000001u, (code & 0x80000000u) | 0x6E000000u | num << 16 | imm}) add(out, v);
                for (uint32_t i = 0; i < n; ++i) for (uint8_t b : {s[p + 4 + i], uint8_t(0), uint8_t(255), uint8_t(0)}) out.push_back(b);
                add(out, 0x05000000u);
            } else append(out, s.subspan(p, end - p));
        } else if (cmd == 0x20) {
            end += 4;
            uv_row = get<uint32_t>(s, p + 4) == 0x50505050u;
            append(out, s.subspan(p, 8));
        } else if (cmd == 0x30 || cmd == 0x31) {
            end += 16;
            append(out, s.subspan(p, 20));
            if (cmd == 0x30 && uv_row) { put(out, out.size() - 4, 0x8000u); uv_row = false; }
        } else if (cmd == 0x14 || cmd == 0x15) {
            if (imm != 0x2D && imm != 0x26) { error = "unknown draw program"; return false; }
            add(out, (code & 0xFFFF0000u) | (imm == 0x2D ? 0x5Cu : 0x55u));
        } else if (cmd == 0x50 || cmd == 0x51 || cmd == 0x4A) { error = "unexpected mesh command"; return false; }
        else add(out, code);
        p = end;
    }
    while (out.size() % 16) add(out, 0u);
    return true;
}

bool read_model(View d, Model &m, std::string &error, bool convert = true) {
    m = {};
    const uint32_t n = get<uint32_t>(d, 0);
    if (d.size() < 0x58 || n > 256) { error = "not a model"; return false; }
    m.head.assign(d.begin(), d.begin() + 0x58);
    m.records = get<uint32_t>(d, 16);
    for (uint32_t i = 0; i < n; ++i) {
        const size_t o = get<uint32_t>(d, 0x58 + 4 * i), size = get<uint32_t>(d, o + 4);
        if (o + size > d.size() || size < 0x38 || std::memcmp(d.data() + o, "4SPS", 4)) { error = "damaged model part"; return false; }
        Part p;
        p.head.assign(d.begin() + o, d.begin() + o + 0x38);
        const View s = d.subspan(o + 0x38, size - 0x38);
        if (!convert) p.stream.assign(s.begin(), s.end());
        else if (!convert_stream(s, p.stream, error)) return false;
        if (convert && p.head[0x1C] == 4) p.head[0x1C] = 3;
        m.parts.push_back(std::move(p));
    }
    if (get<uint32_t>(d, 8)) {
        m.has_helpers = true;
        const size_t t = get<uint32_t>(d, get<uint32_t>(d, 12));
        for (uint32_t i = 0, count = std::min(get<uint32_t>(d, t + 8), 256u); i < count; ++i) {
            const size_t at = t + 12 + 80 * size_t(i);
            Helper h;
            h.name = cstr(d, at, 32);
            for (int k = 0; k < 9; ++k) h.turn[k] = get<float>(d, at + 32 + 4 * k);
            for (int k = 0; k < 3; ++k) h.at[k] = get<float>(d, at + 68 + 4 * k);
            m.helpers.push_back(std::move(h));
        }
    }
    return true;
}
Bytes write_model(const Model &m) {
    constexpr uint32_t kEmpty = 0xE3E3E3E3u;
    const uint32_t n = uint32_t(m.parts.size()), slots = (n + 3) / 4 * 4, table_end = 0x58 + 4 * slots;
    const uint32_t records_at = m.has_helpers ? table_end + 16 : table_end;
    uint32_t first = records_at + 4 * m.records;
    const uint32_t pad_from = first;
    first += (8u - first) % 16;
    Bytes out(first + size_t(m.records) * slots * 4, 0);
    std::copy(m.head.begin(), m.head.end(), out.begin());
    const uint32_t head[] = {n, 0x58, m.has_helpers ? 1u : 0u, table_end, m.records, records_at};
    std::memcpy(out.data(), head, sizeof head);
    for (uint32_t i = 0; i < slots; ++i) put(out, 0x58 + 4 * i, kEmpty);
    for (uint32_t a = pad_from; a < first; a += 4) put(out, a, kEmpty);
    for (uint32_t k = 0; k < m.records; ++k) {
        put(out, records_at + 4 * k, first + k * slots * 4);
        for (uint32_t i = n; i < slots; ++i) put(out, first + (k * slots + i) * 4, kEmpty);
    }
    for (uint32_t i = 0; i < n; ++i) {
        put(out, 0x58 + 4 * i, uint32_t(out.size()));
        Bytes h = m.parts[i].head;
        put(h, 4, uint32_t(0x38 + m.parts[i].stream.size()));
        put(h, 0x34, uint32_t(m.parts[i].stream.size() / 16));
        append(out, h);
        append(out, m.parts[i].stream);
        add(out, kEmpty); add(out, kEmpty);
    }
    if (m.has_helpers) {
        const uint32_t at[] = {uint32_t(out.size()), kEmpty, kEmpty, kEmpty};
        std::memcpy(out.data() + table_end, at, sizeof at);
        out.insert(out.end(), {'T', 'J', 'R', 'M'});
        add(out, uint32_t(12 + 80 * m.helpers.size())); add(out, uint32_t(m.helpers.size()));
        for (const Helper &h : m.helpers) {
            for (size_t i = 0; i < 32; ++i) out.push_back(i < h.name.size() && i < 31 ? uint8_t(h.name[i]) : 0);
            for (float f : h.turn) add(out, f);
            for (float f : h.at) add(out, f);
        }
    }
    put(out, 0x40, uint32_t(out.size()));
    for (uint32_t a = 0x44; a < 0x58; a += 4) put(out, a, kEmpty);
    return out;
}

// ---------------------------------------------------------------- detachable panels
struct Vertex { Vec at{}, normal{}; std::array<float, 2> uv{}; };
using Polygon = std::vector<Vertex>;
Vertex between(const Vertex &a, const Vertex &b, float t) {
    Vertex v;
    for (int k = 0; k < 3; ++k) { v.at[k] = a.at[k] + (b.at[k] - a.at[k]) * t; v.normal[k] = a.normal[k] + (b.normal[k] - a.normal[k]) * t; }
    for (int k = 0; k < 2; ++k) v.uv[k] = a.uv[k] + (b.uv[k] - a.uv[k]) * t;
    return v;
}
void cut(const Polygon &p, int axis, float at, Polygon &below, Polygon &above) {
    below.clear(); above.clear();
    for (size_t i = 0; i < p.size(); ++i) {
        const Vertex &a = p[i], &b = p[(i + 1) % p.size()];
        const float da = a.at[axis] - at, db = b.at[axis] - at;
        (da < 0 ? below : above).push_back(a);
        if ((da < 0) != (db < 0)) { Vertex v = between(a, b, da / (da - db)); v.at[axis] = at; below.push_back(v); above.push_back(v); }
    }
}
float area(const Polygon &p) {
    float s = 0;
    for (size_t i = 1; i + 1 < p.size(); ++i) {
        Vec e, f;
        for (int k = 0; k < 3; ++k) { e[k] = p[i].at[k] - p[0].at[k]; f[k] = p[i + 1].at[k] - p[0].at[k]; }
        s += std::hypot(e[1] * f[2] - e[2] * f[1], e[2] * f[0] - e[0] * f[2], e[0] * f[1] - e[1] * f[0]);
    }
    return s;
}
// Splits a triangle along the panel boxes. Overhangs under 3 cm stay whole, so panels keep their own edges.
std::vector<std::pair<uint32_t, Polygon>> carve(uint32_t group, const Polygon &tri, const std::vector<Box> &boxes) {
    constexpr float kSlack = 0.03f;
    std::vector<std::pair<uint32_t, Polygon>> out;
    std::vector<Polygon> rest{tri};
    for (const Box &box : boxes) {
        if (!(box.from >> group & 1)) continue;
        std::vector<Polygon> next;
        for (Polygon &p : rest) {
            auto range = [&](int k) { float lo = 1e9f, hi = -1e9f; for (const auto &v : p) { lo = std::min(lo, v.at[k]); hi = std::max(hi, v.at[k]); } return std::pair{lo, hi}; };
            bool outside = false;
            for (int k = 0; k < 3; ++k) {
                const auto [lo, hi] = range(k);
                const float flat = std::min(kSlack, (hi - lo) * 0.5f);  // thin pieces go where their middle is
                outside |= hi <= box.lo[k] + flat || lo >= box.hi[k] - flat;
            }
            if (outside) { next.push_back(std::move(p)); continue; }
            Polygon below, above;
            for (int k = 0; k < 3; ++k) {
                if (range(k).first < box.lo[k] - kSlack) { cut(p, k, box.lo[k], below, above); next.push_back(below); p = above; }
                if (range(k).second > box.hi[k] + kSlack) { cut(p, k, box.hi[k], below, above); next.push_back(above); p = below; }
            }
            out.emplace_back(box.group, std::move(p));
        }
        rest = std::move(next);
    }
    for (Polygon &p : rest) out.emplace_back(group, std::move(p));
    std::erase_if(out, [](const auto &e) { return e.second.size() < 3 || area(e.second) <= 1e-9f; });
    return out;
}
struct SkinnedBatch { std::vector<Vertex> v; std::vector<uint8_t> restart; std::vector<std::array<uint32_t, 3>> tris; };  // tris[k][2] draws it
SkinnedBatch decode(View s, const Batch &b) {
    SkinnedBatch o;
    const Unpack &n = b.unpacks.at(1), &t = b.unpacks.at(3);
    uint32_t start = 0;
    for (uint32_t i = 0; i < b.count; ++i) {
        Vertex v;
        v.at = position(s, b, i);
        for (int k = 0; k < 3; ++k) v.normal[k] = s[n.at + 4 * i + k];
        for (int k = 0; k < 2; ++k) v.uv[k] = as_float(t.row[k] + get<uint16_t>(s, t.at + 4 * i + 2 * k)) + as_float(b.origin[k]);
        const bool restart = s[n.at + 4 * i + 3] & 0x80;
        if (restart && (i == 0 || !o.restart.back())) start = i;
        o.v.push_back(v);
        o.restart.push_back(restart);
        if (i >= 2 && !restart) o.tris.push_back((i - start) % 2 == 0 ? std::array{i - 2, i - 1, i} : std::array{i - 1, i - 2, i});
    }
    return o;
}
// New triangles in the shape of batch `b`: same commands and number ranges, three vertices per strip.
void encode(View s, const Batch &b, std::span<const std::array<Vertex, 3>> tris, Bytes &out) {
    const uint32_t n = uint32_t(tris.size() * 3);
    for (size_t p = b.begin; p < b.end;) {
        const uint32_t w = get<uint32_t>(s, p), cmd = w >> 24 & 0x7F, num = w >> 16 & 0xFF, addr = w & 0x3FF;
        const size_t end = p + 4 + (cmd >= 0x60 ? unpack_bytes(cmd, num) : cmd == 0x20 ? 4 : cmd == 0x30 || cmd == 0x31 ? 16 : 0);
        if (cmd < 0x60 || (addr > 3 && addr != 150)) { append(out, s.subspan(p, end - p)); p = end; continue; }
        const Unpack &u = b.unpacks.at(addr);
        add(out, addr == 0 ? w : (w & 0xFF00FFFFu) | (n & 0xFF) << 16);
        if (addr == 0) add(out, 0x8000u | n);
        else for (const auto &t : tris)
            for (int k = 0; k < 3; ++k) {
                if (addr == 1) { for (int c = 0; c < 3; ++c) out.push_back(uint8_t(std::clamp(std::lround(t[k].normal[c]), 0L, 255L))); out.push_back(k < 2 ? 0x80 : 0); }
                else if (addr == 2) for (int c = 0; c < 3; ++c) add(out, quantised(t[k].at[c], u.row[c], b.origin[4 + c]));
                else if (addr == 3) for (int c = 0; c < 2; ++c) add(out, quantised(t[k].uv[c], u.row[c], b.origin[c]));
                else add(out, 0u);
            }
        while (out.size() % 4) out.push_back(0);
        p = end;
    }
}
bool split_panels(Model &m, const Series &s, const std::string &body_texture, std::string &error) {
    std::map<std::pair<uint32_t, std::string>, Part> moved;
    std::vector<Part> kept;
    for (Part &p : m.parts) {
        const uint32_t g = group_of(p);
        const std::string tex = texture_of(p);
        const bool outside = tex == body_texture || (tex.find("window") != tex.npos && tex.find("net") == tex.npos);
        const bool wanted = std::any_of(s.panels.begin(), s.panels.end(), [&](const Box &b) { return b.from >> g & 1; });
        const auto batches = batches_of(p.stream);
        if (g > 31 || !outside || !wanted || std::any_of(batches.begin(), batches.end(), [](const Batch &b) { return b.program != 0x5C || !b.unpacks.count(150); })) { kept.push_back(std::move(p)); continue; }
        Bytes stream = p.stream;
        bool alive = false;
        for (const Batch &b : batches) {
            const SkinnedBatch d = decode(p.stream, b);
            std::map<uint32_t, std::vector<std::array<Vertex, 3>>> gone;
            for (const auto &t : d.tris) {
                const auto pieces = carve(g, {d.v[t[0]], d.v[t[1]], d.v[t[2]]}, s.panels);
                if (pieces.size() == 1 && pieces[0].first == g) { alive = true; continue; }
                stream[b.unpacks.at(1).at + 4 * t[2] + 3] |= 0x80;  // the original no longer draws
                for (const auto &[to, poly] : pieces) for (size_t k = 1; k + 1 < poly.size(); ++k) gone[to].push_back({poly[0], poly[k], poly[k + 1]});
            }
            for (const auto &[to, tris] : gone) {
                auto [it, fresh] = moved.try_emplace({to, tex});
                if (fresh) { it->second.head = p.head; set_group(it->second, to); }
                for (size_t i = 0; i < tris.size(); i += 16) encode(p.stream, b, std::span(tris).subspan(i, std::min<size_t>(16, tris.size() - i)), it->second.stream);
            }
        }
        if (alive) { p.stream = std::move(stream); kept.push_back(std::move(p)); }
    }
    for (auto &[key, p] : moved) { while (p.stream.size() % 16) add(p.stream, 0u); kept.push_back(std::move(p)); }
    m.parts = std::move(kept);
    if (m.parts.size() > 36) { error = "the split body has too many parts"; return false; }
    return true;
}

using GroupPoints = std::map<uint32_t, std::vector<Vec>>;
std::pair<Vec, Vec> bounds(const std::vector<Vec> &pts) {
    Vec lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f};
    for (const Vec &p : pts) for (int k = 0; k < 3; ++k) { lo[k] = std::min(lo[k], p[k]); hi[k] = std::max(hi[k], p[k]); }
    return {lo, hi};
}
// The points panels hang from, by the names the game looks up; no helper = the panel never comes off.
void add_helpers(Model &m, const GroupPoints &g) {
    std::vector<Helper> add;
    auto put = [&](const char *name, float x, float y, float z) { Helper h; h.name = name; h.at = {x, y, z}; add.push_back(h); };
    auto has = [&](uint32_t k) { return g.count(k) && !g.at(k).empty(); };
    if (has(2)) {
        const auto [lo, hi] = bounds(g.at(2));
        float rear = -1e9f, front = 1e9f;
        for (const Vec &p : g.at(2)) { if (p[2] < lo[2] + 0.06f) rear = std::max(rear, p[1]); if (p[2] > hi[2] - 0.06f) front = std::min(front, p[1]); }
        put("left hood hinge", lo[0], rear, lo[2]); put("right hood hinge", hi[0], rear, lo[2]); put("hood latch", (lo[0] + hi[0]) / 2, front, hi[2]);
    }
    for (int left = 0; left < 2; ++left) {
        if (!has(5 + left)) continue;
        const auto [lo, hi] = bounds(g.at(5 + left));
        const float x = left ? lo[0] + 0.024f : hi[0] - 0.024f;
        put(left ? "left door hinge" : "right door hinge", x, lo[1] + 0.186f, hi[2] - 0.007f);
        put(left ? "left door latch" : "right door latch", x, lo[1] + 0.52f, lo[2] + 0.009f);
    }
    if (has(11)) {
        const auto [lo, hi] = bounds(g.at(11));
        const float x = (lo[0] + hi[0]) / 2;
        put("left decklid hinge", x - 0.588f, hi[1], hi[2]); put("right decklid hinge", x + 0.588f, hi[1], hi[2]); put("decklid latch", x, lo[1], lo[2]);
    }
    for (int rear = 0; rear < 2; ++rear) {
        if (!has(12 + rear)) continue;
        const auto [lo, hi] = bounds(g.at(12 + rear));
        const float in = rear ? 0.118f : 0.105f, y = hi[1] - 0.054f, z = rear ? lo[2] + 0.082f : hi[2] - 0.086f;
        put(rear ? "left rear bumper" : "left front bumper", lo[0] + in, y, z); put(rear ? "right rear bumper" : "right front bumper", hi[0] - in, y, z);
    }
    std::vector<Vec> outside;
    for (const auto &[k, pts] : g) if (k) outside.insert(outside.end(), pts.begin(), pts.end());
    const auto [lo, hi] = bounds(outside);
    float low = 1e9f;
    for (const Vec &p : outside) if (p[2] < lo[2] + 0.15f) low = std::min(low, p[1]);
    put("hitch", 0, low + 0.12f, lo[2] + 0.05f);
    m.has_helpers = true;
    for (Helper &h : add) { std::erase_if(m.helpers, [&](const Helper &o) { return o.name == h.name; }); m.helpers.push_back(std::move(h)); }
}

// ---------------------------------------------------------------- dents
float distance(const Vec &a, const Vec &b) { return std::hypot(a[0] - b[0], a[1] - b[1], a[2] - b[2]); }
void skin(Model &m, const std::vector<Vec> &bones, bool rigid) {
    for (Part &p : m.parts) {
        const bool fixed = rigid || group_of(p) == 0;
        for (const Batch &b : batches_of(p.stream)) {
            const auto u = b.unpacks.find(150);
            if (u == b.unpacks.end()) continue;
            for (uint32_t i = 0; i < b.count; ++i) {
                std::array<uint8_t, 4> w{0, 0, 255, 0};
                if (!fixed) {
                    const Vec at = position(p.stream, b, i);
                    float d1 = 1e9f, d2 = 1e9f;
                    for (size_t k = 0; k < bones.size(); ++k) {
                        const float d = distance(at, bones[k]);
                        if (d < d1) { d2 = d1; w[1] = w[0]; d1 = d; w[0] = uint8_t(k + 1); } else if (d < d2) { d2 = d; w[1] = uint8_t(k + 1); }
                    }
                    w[2] = d1 + d2 <= 1e-9f ? 254 : uint8_t(std::clamp(std::lround(254.0f * d2 / (d1 + d2)), 0L, 254L));
                    w[3] = uint8_t(254 - w[2]);
                }
                std::copy(w.begin(), w.end(), p.stream.begin() + u->second.at + 4 * (b.count - 1 - i));  // stored last vertex first
            }
        }
    }
}
// The source skeleton with its own centres, travel and weakness, plus the panel boxes the game wants with it.
bool dent_table(const Sections &source, const GroupPoints &groups, Sections &out, std::vector<Vec> &bones, std::string &error) {
    out = {{"bounds", "", {}}, {"bonesurf_1", "", {}}};
    uint32_t mask = 0;
    for (uint32_t g = 0; g < 32; ++g) {
        std::pair<Vec, Vec> b{};
        if (const auto it = groups.find(g); it != groups.end()) { b = bounds(it->second); mask |= 1u << g; }
        out[0].pairs.emplace_back("max_" + std::to_string(g), text(b.second));
        out[0].pairs.emplace_back("min_" + std::to_string(g), text(b.first));
    }
    for (int i = 1; const auto *b = section(source, "bone_" + std::to_string(i)); ++i) {
        out.push_back(*b);
        out.back().parent.clear();
        Vec c = vec(value(*b, "link_center"));
        for (float &f : c) f *= kInch;
        bones.push_back(c);
    }
    if (bones.empty() || bones.size() > 79) { error = "unexpected skeleton"; return false; }
    char hex[16];
    std::snprintf(hex, sizeof hex, "%X", mask);
    out[1].pairs = {{"first_bone", "0"}, {"group_mask", hex}, {"last_bone", std::to_string(bones.size())}};
    return true;
}

// ---------------------------------------------------------------- shadows
struct Face { std::array<Vec, 3> at; std::array<Vec, 3> normal; };
Vec minus(const Vec &a, const Vec &b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
Vec cross(const Vec &a, const Vec &b) { return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]}; }
float dot(const Vec &a, const Vec &b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
std::vector<Vec> simplified(const std::vector<Vec> &pts, float cell) {  // symmetric about the centre line
    std::map<std::array<int, 3>, std::vector<Vec>> cells;
    for (Vec p : pts) {
        p[0] = std::fabs(p[0]);
        cells[{int(std::floor(p[0] / cell + 0.5f)), int(std::floor(p[1] / cell)), int(std::floor(p[2] / cell))}].push_back(p);
    }
    std::set<Vec> out;
    for (const auto &[key, q] : cells) {
        Vec c{};
        for (const Vec &p : q) for (int k = 0; k < 3; ++k) c[k] += p[k] / float(q.size());
        Vec r = *std::min_element(q.begin(), q.end(), [&](const Vec &a, const Vec &b) { return distance(a, c) < distance(b, c); });
        for (float &f : r) f = std::round(f * 1e5f) / 1e5f;
        if (key[0] == 0 || r[0] < 0.02f) out.insert({0, r[1], r[2]});
        else { out.insert({-r[0], r[1], r[2]}); out.insert(r); }
    }
    return {out.begin(), out.end()};
}
std::vector<std::array<Vec, 3>> convex_hull(const std::vector<Vec> &p) {
    auto best = [&](auto score) { size_t b = 0; for (size_t i = 1; i < p.size(); ++i) if (score(p[i]) > score(p[b])) b = i; return b; };
    const size_t a = 0, b = best([&](const Vec &v) { return distance(v, p[a]); });
    const size_t c = best([&](const Vec &v) { const Vec n = cross(minus(p[b], p[a]), minus(v, p[a])); return dot(n, n); });
    const Vec n0 = cross(minus(p[b], p[a]), minus(p[c], p[a]));
    const size_t d = best([&](const Vec &v) { return std::fabs(dot(n0, minus(v, p[a]))); });
    Vec mid{};
    for (size_t i : {a, b, c, d}) for (int k = 0; k < 3; ++k) mid[k] += p[i][k] / 4;
    using Tri = std::array<size_t, 3>;
    auto normal = [&](const Tri &t) { return cross(minus(p[t[1]], p[t[0]]), minus(p[t[2]], p[t[0]])); };
    std::vector<Tri> faces;
    for (Tri t : {Tri{a, b, c}, Tri{a, c, d}, Tri{a, d, b}, Tri{b, d, c}}) {
        if (dot(normal(t), minus(p[t[0]], mid)) <= 0) std::swap(t[1], t[2]);
        faces.push_back(t);
    }
    for (size_t i = 0; i < p.size(); ++i) {
        if (i == a || i == b || i == c || i == d) continue;
        std::set<std::pair<size_t, size_t>> edges;
        std::vector<Tri> rest;
        for (const Tri &t : faces) {
            const Vec n = normal(t);
            if (dot(n, minus(p[i], p[t[0]])) > 1e-6f * std::sqrt(dot(n, n))) for (int k = 0; k < 3; ++k) edges.insert({t[k], t[(k + 1) % 3]});
            else rest.push_back(t);
        }
        for (const auto &[u, v] : edges) if (!edges.count({v, u})) rest.push_back({u, v, i});
        faces = std::move(rest);
    }
    std::vector<std::array<Vec, 3>> out;
    for (const Tri &t : faces) out.push_back({p[t[0]], p[t[1]], p[t[2]]});
    return out;
}
// Closed volume the light stretches: faces store the inward normal, and every edge between two faces carries a
// zero-area strip with one normal on each side, which becomes the wall of the shadow.
std::vector<Face> shadow_volume(const std::vector<std::array<Vec, 3>> &hull) {
    std::vector<Face> out;
    std::map<std::pair<Vec, Vec>, Vec> edges;
    for (const auto &t : hull) {
        Vec n = cross(minus(t[1], t[0]), minus(t[2], t[0]));
        const float len = std::sqrt(dot(n, n));
        if (len < 1e-9f) continue;
        for (float &f : n) f = -f / len;
        out.push_back({t, {n, n, n}});
        for (int k = 0; k < 3; ++k) edges[{t[k], t[(k + 1) % 3]}] = n;
    }
    for (const auto &[e, n1] : edges) {
        const auto &[p, q] = e;
        const auto other = edges.find({q, p});
        if (other == edges.end() || q < p) continue;
        out.push_back({{q, p, p}, {n1, n1, other->second}});
        out.push_back({{q, p, q}, {n1, other->second, other->second}});
    }
    return out;
}
Bytes shadow_model(const std::vector<Face> &faces, const Model &donor) {
    struct V { Vec at, n; bool restart; };
    std::vector<V> verts;
    for (size_t t = 0; t < faces.size(); ++t)
        for (int k = 0; k < 3; ++k) { const int j = t % 2 && k < 2 ? 1 - k : k; verts.push_back({faces[t].at[j], faces[t].normal[j], k < 2}); }  // odd strips are drawn mirrored
    std::vector<Vec> pts;
    for (const V &v : verts) pts.push_back(v.at);
    const auto [lo, hi] = bounds(pts);
    uint32_t row[3], origin[3];
    for (int k = 0; k < 3; ++k) {
        const float base = std::exp2(std::max(std::ceil(std::log2(std::max(hi[k] - lo[k], 1e-6f) * 128.0f)), -20.0f)), off = lo[k] - base;
        std::memcpy(&row[k], &base, 4); std::memcpy(&origin[k], &off, 4);
    }
    Part part;
    part.head = donor.parts.at(0).head;
    const uint32_t first_z = batches_of(donor.parts[0].stream).at(0).origin[2];
    Bytes &s = part.stream;
    for (size_t at = 0; at < verts.size(); at += 96) {
        const uint32_t n = uint32_t(std::min<size_t>(96, verts.size() - at));
        for (uint32_t w : {0x6001C000u, 0x8000u | n, 0x01000102u, 0x05000001u, 0x20000000u, 0x40404040u, 0x30000000u, row[0], row[1], row[2], 0x3F800000u, 0x7900C002u | n << 16}) add(s, w);
        for (uint32_t i = 0; i < n; ++i) for (int k = 0; k < 3; ++k) add(s, quantised(verts[at + i].at[k], row[k], origin[k]));
        while (s.size() % 4) s.push_back(0);
        for (uint32_t w : {0x30000000u, 0x47800000u, 0x47800000u, 0x47800000u, 0x7F80u, 0x6E00C001u | n << 16}) add(s, w);
        for (uint32_t i = 0; i < n; ++i) {
            for (int k = 0; k < 3; ++k) s.push_back(uint8_t(std::clamp(std::lround(verts[at + i].n[k] * 127.0f) + 128, 0L, 255L)));
            s.push_back(verts[at + i].restart ? 0x80 : 0);
        }
        for (uint32_t w : {0x05000000u, 0x01000101u, 0x6C02C000u | 198u, 0u, 0u, at ? 5u : first_z, 0u, origin[0], origin[1], origin[2], 0u, at ? 0x17000000u : 0x14000004u}) add(s, w);
    }
    while (s.size() % 16) add(s, 0u);
    std::fill(part.head.begin() + 8, part.head.begin() + 0x30, uint8_t(0));
    std::memcpy(part.head.data() + 8, ".tex", 4);
    put(part.head, 0x1C, 0x001F0007u);
    put(part.head, 0x2C, uint32_t(verts.size() - 2));
    Model m;
    m.head = donor.head;
    m.records = donor.records;
    const Vec c{(lo[0] + hi[0]) / 2, (lo[1] + hi[1]) / 2, (lo[2] + hi[2]) / 2};
    float r = 0;
    for (const Vec &p : pts) r = std::max(r, distance(p, c));
    const float head[] = {r, c[0], c[1], c[2], lo[0], hi[0], lo[1], hi[1], lo[2], hi[2]};
    std::memcpy(m.head.data() + 0x18, head, sizeof head);
    m.parts.push_back(std::move(part));
    return write_model(m);
}

// ---------------------------------------------------------------- textures
Bytes half_size(const Bytes &d) {  // the same picture without its largest level
    const uint32_t mips = get<uint32_t>(d, 8), second = get<uint32_t>(d, 32);
    if (mips < 2) return d;
    Bytes out(0x80, 0);
    const uint32_t shift = second - 0x480;
    for (uint32_t v[7] = {get<uint32_t>(d, 0) / 2, get<uint32_t>(d, 4) / 2, mips - 1, get<uint32_t>(d, 12), get<uint32_t>(d, 16), get<uint32_t>(d, 20), 0x80}, i = 0; i < 7; ++i) put(out, 4 * i, v[i]);
    for (uint32_t i = 1; i < mips; ++i) put(out, 28 + 4 * (i - 1), get<uint32_t>(d, 28 + 4 * i) - shift);
    append(out, View(d).subspan(get<uint32_t>(d, 24), 0x400));
    append(out, View(d).subspan(second));
    return out;
}

// ---------------------------------------------------------------- menu portraits
struct Picture { uint32_t w = 0, h = 0; Bytes rgba; };
struct Scene { std::vector<const DecodedPart *> parts; std::vector<std::pair<const DecodedPart *, Vec>> wheels; };
using Textures = std::map<std::string, DecodedTexture>;
Picture render(const Scene &scene, const Textures &tex, uint32_t w, uint32_t h, float fit) {
    constexpr uint32_t kSamples = 3;
    const uint32_t W = w * kSamples, H = h * kSamples;
    const float yaw = 0.62f, pitch = 0.30f, cy = std::cos(yaw), sy = std::sin(yaw), cp = std::cos(pitch), sp = std::sin(pitch), away = 9.5f;
    std::vector<float> depth(size_t(W) * H, 1e9f), sum(size_t(w) * h * 4, 0.0f);
    std::vector<std::array<float, 3>> colour(size_t(W) * H);
    auto draw = [&](const DecodedPart &p, const Vec &at, bool turned) {
        const auto it = tex.find(lower(p.texture));
        const DecodedTexture *t = it == tex.end() || it->second.rgba.empty() ? nullptr : &it->second;
        for (size_t i = 0; i + 2 < p.indices.size(); i += 3) {
            float x[3], y[3], z[3], light[3];
            for (int k = 0; k < 3; ++k) {
                const MeshVertex &v = p.vertices[p.indices[i + k]];
                const float s = turned ? -1.0f : 1.0f;
                const Vec q{at[0] + v.pos[0] * s, at[1] + v.pos[1] - 0.62f, at[2] + v.pos[2] * s};
                const float rx = q[0] * cy - q[2] * sy, rz = q[0] * sy + q[2] * cy;  // towards the viewer: +z of the turned car
                const float ry = q[1] * cp - rz * sp, d = away - (q[1] * sp + rz * cp);
                x[k] = W * 0.5f - rx / d * fit * float(W); y[k] = H * 0.52f - ry / d * fit * float(W); z[k] = d;
                const Vec n{v.normal[0] * s, v.normal[1], v.normal[2] * s};
                const float ny = n[1], nz = (n[0] * sy + n[2] * cy) * cp + ny * sp;
                light[k] = 0.50f + 0.38f * std::max(0.0f, ny) + 0.30f * std::fabs(nz);
            }
            const float area = (x[1] - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (y[1] - y[0]);
            if (std::fabs(area) < 1e-4f) continue;
            const int x0 = std::max(0, int(std::min({x[0], x[1], x[2]}))), x1 = std::min(int(W) - 1, int(std::max({x[0], x[1], x[2]})) + 1);
            const int y0 = std::max(0, int(std::min({y[0], y[1], y[2]}))), y1 = std::min(int(H) - 1, int(std::max({y[0], y[1], y[2]})) + 1);
            for (int py = y0; py <= y1; ++py)
                for (int px = x0; px <= x1; ++px) {
                    const float fx = px + 0.5f, fy = py + 0.5f;
                    float b[3];
                    b[1] = ((fx - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (fy - y[0])) / area;
                    b[2] = ((x[1] - x[0]) * (fy - y[0]) - (fx - x[0]) * (y[1] - y[0])) / area;
                    b[0] = 1 - b[1] - b[2];
                    if (b[0] < 0 || b[1] < 0 || b[2] < 0) continue;
                    float iz = 0, u = 0, v = 0, l = 0;
                    for (int k = 0; k < 3; ++k) {
                        const MeshVertex &m = p.vertices[p.indices[i + k]];
                        iz += b[k] / z[k]; u += b[k] * m.uv[0] / z[k]; v += b[k] * m.uv[1] / z[k]; l += b[k] * light[k];
                    }
                    const size_t o = size_t(py) * W + px;
                    if (1 / iz >= depth[o]) continue;
                    std::array<float, 3> c{120, 120, 124};
                    float a = 1;
                    if (t) {
                        const float tu = u / iz, tv = v / iz;
                        const uint32_t ix = std::min(t->width - 1, uint32_t((tu - std::floor(tu)) * float(t->width))), iy = std::min(t->height - 1, uint32_t((tv - std::floor(tv)) * float(t->height)));
                        const uint8_t *q = &t->rgba[(size_t(iy) * t->width + ix) * 4];
                        c = {float(q[0]), float(q[1]), float(q[2])};
                        a = q[3] / 255.0f;
                    }
                    if (a < 0.25f) continue;  // window glass shows as dark glass, nets by their holes
                    depth[o] = 1 / iz;
                    for (int k = 0; k < 3; ++k) colour[o][k] = std::min(255.0f, c[k] * l * 1.12f);
                }
        }
    };
    for (const auto *p : scene.parts) draw(*p, {}, false);
    for (const auto &[p, at] : scene.wheels) draw(*p, at, at[0] > 0);
    Picture out{w, h, Bytes(size_t(w) * h * 4, 0)};
    for (uint32_t y = 0; y < h; ++y)
        for (uint32_t x = 0; x < w; ++x) {
            float c[3] = {}, n = 0;
            for (uint32_t j = 0; j < kSamples; ++j)
                for (uint32_t i = 0; i < kSamples; ++i) {
                    const size_t o = size_t(y * kSamples + j) * W + x * kSamples + i;
                    if (depth[o] > 1e8f) continue;
                    ++n;
                    for (int k = 0; k < 3; ++k) c[k] += colour[o][k];
                }
            uint8_t *q = &out.rgba[(size_t(y) * w + x) * 4];
            if (n) for (int k = 0; k < 3; ++k) q[k] = uint8_t(c[k] / n);
            q[3] = uint8_t(n * 255 / (kSamples * kSamples));
        }
    return out;
}
Bytes indexed(const Picture &p) {  // 256 colours by repeatedly halving the widest box
    struct Cell { std::vector<uint32_t> at; int axis = 0, span = 0; };
    auto measure = [&](Cell &c) {
        for (int k = 0; k < 4; ++k) {
            int lo = 255, hi = 0;
            for (uint32_t i : c.at) { lo = std::min<int>(lo, p.rgba[i * 4 + k]); hi = std::max<int>(hi, p.rgba[i * 4 + k]); }
            if (k == 0 || hi - lo > c.span) { c.span = hi - lo; c.axis = k; }
        }
    };
    std::vector<Cell> cells(1);
    for (uint32_t i = 0; i < p.w * p.h; ++i) cells[0].at.push_back(i);
    measure(cells[0]);
    while (cells.size() < 256) {
        const auto widest = std::max_element(cells.begin(), cells.end(), [](const Cell &a, const Cell &b) { return double(a.span) * std::sqrt(double(a.at.size())) < double(b.span) * std::sqrt(double(b.at.size())); });
        if (!widest->span) break;
        auto &at = widest->at;
        const int k = widest->axis;
        std::sort(at.begin(), at.end(), [&](uint32_t a, uint32_t b) { return p.rgba[a * 4 + k] < p.rgba[b * 4 + k]; });
        size_t half = at.size() / 2;
        while (half < at.size() - 1 && p.rgba[at[half] * 4 + k] == p.rgba[at[0] * 4 + k]) ++half;
        Cell other;
        other.at.assign(at.begin() + half, at.end());
        at.resize(half);
        widest->span = 0;
        measure(*widest);
        measure(other);
        cells.push_back(std::move(other));
    }
    Bytes out{'P', 'I', 'C', '8'};
    add(out, uint16_t(p.w)); add(out, uint16_t(p.h));
    out.resize(8 + 1024 + size_t(p.w) * p.h, 0);
    for (size_t c = 0; c < cells.size(); ++c) {
        uint64_t sum[4] = {};
        for (uint32_t i : cells[c].at) { for (int k = 0; k < 4; ++k) sum[k] += p.rgba[i * 4 + k]; out[8 + 1024 + i] = uint8_t(c); }
        for (int k = 0; k < 4; ++k) out[8 + c * 4 + k] = uint8_t(sum[k] / std::max<size_t>(1, cells[c].at.size()));
    }
    return out;
}

// ---------------------------------------------------------------- one series
struct Paint { uint16_t number = 0, source = 0; const Body *body = nullptr; KeyValueSection driver; Bytes full; };

class Builder {
public:
    Builder(const Disc &d, const Series &s) : disc_(d), s_(s) {}
    bool run(CarPack &out, std::string &error) {
        const std::string prefix = s_.wheels;
        if (!roster(error) || !wheels(prefix, error) || !sounds(error)) return false;
        for (const Body &b : s_.bodies) if (!body(b, prefix, out, error)) { error = std::string(b.chassis) + ": " + error; return false; }
        for (const Paint &p : paints_) {
            shared_.push_back({std::to_string(p.number) + ".tm0", "TEX ", 10, p.full, true});
            shared_.push_back({std::to_string(p.number) + ".tex", "TEX ", 10, half_size(p.full), true});
        }
        portraits(out);
        shared_.push_back({"mod_cars.val", "VALT", 11, catalogue()});
        out.slug = s_.slug;
        out.title = s_.title;
        // What players read in the Workshop. Claims follow the series' speed, handling and durability ratings above.
        static const std::map<std::string, std::string> about = {
            {"cup", "The top series from NASCAR: Dirt to Daytona. Chevrolet, Ford, Pontiac and Dodge stock cars in # paint schemes, the fastest cars in the set. Made for tarmac: they lose about a quarter of their grip on dirt."},
            {"truck", "Racing pickups from NASCAR: Dirt to Daytona, in two body styles and # paint schemes. Almost as fast as the Cup cars, and they take a hit better. Made for tarmac: they lose about a quarter of their grip on dirt."},
            {"mod", "Open-wheel Modifieds from NASCAR: Dirt to Daytona, in # paint schemes. The best handling in the set, but they break easily. Made for tarmac: they lose about a quarter of their grip on dirt."},
            {"hobby", "Old-school short-track sedans from NASCAR: Dirt to Daytona, in # paint schemes. Slower, sturdy and made for sliding on dirt: they lose about a quarter of their grip on tarmac."},
            {"pace", "The official pace car from NASCAR: Dirt to Daytona, with a passenger along for the ride. Drive it and the computer drivers get one too. Made for tarmac: it loses about a quarter of its grip on dirt."}};
        out.description = about.at(s_.id);
        if (const auto at = out.description.find('#'); at != std::string::npos) out.description.replace(at, 1, std::to_string(paints_.size()));
        out.files.push_back({std::string("DATA/RES/") + s_.shared + ".RES", {}});
        return write_archive(std::move(shared_), out.files.back().data, error);
    }

private:
    static std::string upper(std::string t) { for (char &c : t) c = char(std::toupper(static_cast<unsigned char>(c))); return t; }
    static std::string body_texture(const Body &b) { return lower(b.chassis) + ".tex"; }

    bool roster(std::string &error) {
        Sections rows;
        if (*s_.roster && !read_table(disc_["COMMON.RES"].find(s_.roster), rows, error)) return false;
        for (size_t i = 0; i < s_.paints.size(); ++i) {
            Paint p;
            p.source = s_.paints[i];
            p.number = uint16_t(s_.first_number + i);
            std::string style;
            for (const auto &r : rows)
                if (r.name == "Driver" && value(r, "custom") != "yes" && value(r, "number") == std::to_string(p.source)) { p.driver = r; style = lower(value(r, "body_style")); }
            for (const Body &b : s_.bodies) if (!*b.style || style == b.style) { p.body = &b; if (*b.style) break; }
            const View tex = *s_.paint_archive ? disc_[s_.paint_archive].find("car" + std::to_string(p.source) + ".tex") : disc_[s_.archive].find(s_.body_texture);
            if (!upgrade_texture(tex, p.full)) { error = "no paint for car " + std::to_string(p.source); return false; }
            put(p.full, 20, 0x100u);  // marks a car paint
            paints_.push_back(std::move(p));
        }
        return true;
    }

    bool texture(const std::string &name, const std::vector<std::string> &where, const std::string &as, std::vector<OutMember> &to, std::string &error) {
        Bytes t;
        if (!upgrade_texture(disc_.any(where, name), t)) { error = "no texture " + name; return false; }
        to.push_back({as, "TEX ", 10, std::move(t)});
        return true;
    }

    bool wheels(const std::string &prefix, std::string &error) {
        const auto &race = disc_["RACE.RES"];
        Sections physics;
        if (!read_table(disc_[s_.archive].find("physics.val"), physics, error)) return false;
        const auto *axle = section(physics, "Front");
        const std::string model = lower(value(*axle, "model"));
        std::set<std::string> textures;
        for (int i = 0; i < 5; ++i)
            for (const char *fast : {"", "f"}) {
                const std::string stem = std::to_string(i) + fast;
                View src = race.find(model + stem + ".mod");
                // The pace car's disc wheel starts at level 1; close up the game asks for level 0.
                if (src.empty() && i == 0) src = race.find(model + "1" + fast + ".mod");
                if (src.empty()) continue;
                Model m;
                if (!read_model(src, m, error)) return false;
                for (Part &p : m.parts) { textures.insert(texture_of(p)); set_texture(p, prefix + texture_of(p)); }
                shared_.push_back({prefix + stem + ".mod", "MODL", 9, write_model(m)});
            }
        const std::map<std::string, std::string> blur = model == "rtire" ? std::map<std::string, std::string>{{"tire.tex", "blurtire.tex"}, {"tread.tex", "blrtread.tex"}}
                                                                        : std::map<std::string, std::string>{{"ptire.tex", "ptireblr.tex"}};
        KeyValueSection remap{"$0000$fast_remap", "", {}}, lod{"lod", "", {}};
        for (const auto &[slow, fast] : blur) { textures.insert(fast); remap.pairs.emplace_back(prefix + slow, prefix + fast); }
        for (const auto &t : textures) if (!texture(t, {"RACE.RES"}, prefix + t, shared_, error)) return false;
        const View tab = race.find(model + ".tab");
        // Metres at which each level ends. The disc's (5, 10, 20, 40) end in a flat picture, square-cornered on the pace car: always draw level 0, turning.
        for (uint32_t i = 0; i < get<uint32_t>(tab, 0); ++i)
            lod.pairs.emplace_back("lod" + std::to_string(i), std::to_string(100000 + i) + "\ty");
        Sections t = {{"dimensions", "", {{"rim_diameter", value(*axle, "diameter")}, {"tire_diameter", value(*axle, "tire_diameter")}, {"width", text("%.6g", std::atof(value(*axle, "width").c_str()) / 25.4)}}},
                      {"model", "", {{"@fast_remap", "$0000$fast_remap"}, {"base", prefix}}}, lod, remap};
        shared_.push_back({prefix + ".val", "VALT", 11, write_table(t, 3)});
        return true;
    }

    bool sounds(std::string &error) {
        const std::string name = std::string(s_.sound) + "e.ens";
        View profile;
        for (const auto &[file, a] : disc_.res) if (profile.empty()) profile = a.find(name);
        const uint32_t n = get<uint32_t>(profile, 0);
        if (profile.empty() || n == 0 || n > 8 || profile.size() < 4 + 44 * size_t(n)) { error = "no engine sound " + name; return false; }
        Bytes out(profile.begin(), profile.begin() + 4 + 44 * n);
        std::set<std::string> samples{"eng1i.sfx"};
        for (uint32_t i = 0; i < n; ++i) {
            const std::string sample = lower(cstr(out, 4 + 44 * i, 16)), as = "ns" + sample;
            samples.insert(sample);
            for (size_t k = 0; k < 16; ++k) out[4 + 44 * i + k] = k < as.size() ? uint8_t(as[k]) : 0;
        }
        shared_.push_back({"ns" + std::string(s_.sound) + ".ens", "ESFX", 2, out});
        for (const auto &sample : samples) {
            const View d = disc_["RACESND.RES"].find(sample);
            if (d.empty() || get<uint32_t>(d, 4) != 32 || get<uint32_t>(d, 16) != 22050 || get<uint32_t>(d, 0) + 32 != d.size()) { error = "unexpected sound " + sample; return false; }
            shared_.push_back({"ns" + sample, "SFX0", 3, Bytes(d.begin(), d.end())});
        }
        return true;
    }

    bool body(const Body &b, const std::string &wheel, CarPack &pack, std::string &error) {
        const auto &src = disc_[s_.archive];
        const bool pace = std::string_view(s_.id) == "pace", cup = std::string_view(s_.id) == "cup";
        const std::string paint = body_texture(b), stem = pace ? "pacecar" : "low";
        Model view, car;  // the driver's view, and the whole outside at full detail (the source repeats it as levels 1-3)
        if (!read_model(src.find(stem + "0.mod"), view, error) || !read_model(src.find(stem + "1.mod"), car, error)) return false;
        for (Model *m : {&view, &car})
            for (Part &p : m->parts) {
                std::string t = texture_of(p);
                if (t == s_.body_texture || (pace && t == "hood.tex")) t = paint;
                else if (t == "template01c.tex") t = "nsuit.tex";
                else if (pace && (t == "steer2.tex" || t == "steer3.tex")) t = "wheel2.tex";
                set_texture(p, t);
            }
        std::vector<Part> shown;
        for (Part &p : car.parts) {
            uint32_t g = group_of(p);
            if (g < 32 && !(b.visible >> g & 1)) continue;
            if (cup) g = g == 5 || g == 7 || g == 9 ? 9 : g == 6 || g == 8 || g == 10 ? 10 : g == 11 ? 2 : g == 12 ? 1 : g;
            else if (std::string_view(s_.id) == "truck") g = g == 3 ? 1 : g == 4 ? 2 : g;
            else g = 0;
            if (g == 0 && !fixed_part(s_, texture_of(p))) g = 9;
            set_group(p, g);
            shown.push_back(std::move(p));
        }
        car.parts = std::move(shown);
        if (!split_panels(car, s_, paint, error)) return false;
        GroupPoints groups;
        for (const Part &p : car.parts) collect(p, groups[group_of(p)]);
        Sections source_bones, dents;
        std::vector<Vec> bones;
        if (!read_table(src.find("bone.val"), source_bones, error) || !dent_table(source_bones, groups, dents, bones, error)) return false;
        skin(view, bones, true);
        skin(car, bones, false);
        add_helpers(car, groups);
        if (cup) lower_roof_liner(view, groups);

        std::vector<OutMember> out;
        std::set<std::string> textures;
        for (const Model *m : {&view, &car}) for (const Part &p : m->parts) if (const auto t = texture_of(p); t.ends_with(".tex")) textures.insert(t);
        out.push_back({"Low0.mod", "MODL", 9, write_model(view)});
        out.push_back({"Low1.mod", "MODL", 9, write_model(car)});
        out.push_back({"Bone.mvl", "VALT", 11, table(dents)});
        for (auto &x : source_bones) x.parent.clear();
        out.push_back({"Bone.val", "VALT", 11, table(source_bones)});
        std::vector<Vec> outside;
        for (const auto &[g, pts] : groups) if (g) outside.insert(outside.end(), pts.begin(), pts.end());
        const auto [low, high] = bounds(outside);
        if (!shadows(outside, out, error)) return false;

        textures.erase(paint);
        for (const auto &t : textures) {
            if (t == "nsuit.tex") {  // the source game paints the driver from the team's sheet
                if (!texture("team000.tex", {std::string_view(s_.id) == "truck" ? "TRUCKSET.RES" : "PAINT256.RES"}, t, out, error)) return false;
            } else if (!texture(t, {s_.archive, "RACE.RES", "COMMON.RES"}, t, out, error)) return false;
        }
        const Paint *shown_paint = nullptr;
        for (const Paint &p : paints_) if (p.body == &b && (!shown_paint || (shown_paint->driver.pairs.empty() && !p.driver.pairs.empty()) || p.source == 24)) shown_paint = &p;
        if (!shown_paint) { error = "no paint uses this body"; return false; }
        out.push_back({paint, "TEX ", 10, half_size(shown_paint->full)});
        out.push_back({lower(b.chassis) + ".tm0", "TEX ", 10, shown_paint->full, true});

        Sections lod, effects, physics;
        if (!donor("lod.val", lod, error) || !donor("efx.val", effects, error) || !tuning(wheel, physics, error)) return false;
        for (auto &x : lod)
            if (x.name == "low") x.pairs = {{"base_tex", paint}, {"lod0", "0\t\tn"}, {"lod1", "10\t\ty"}, {"model", "low"}};  // full detail at every distance
        for (auto &x : effects)
            if (x.name == "carflag" || x.name == "siren") {
                Vec at = vec(value(x, "offset"));
                at[1] = high[1] + (x.name == "siren" ? 0.12f : 0.0f);
                set(x, "offset", text(at, "%.2f"));
            }
        // Named sub-tables follow the root sections in the donor's own order, so its root count still holds.
        out.push_back({"lod.val", "VALT", 11, write_table(lod, uint32_t(lod.size()))});
        out.push_back({"efx.val", "VALT", 11, write_table(effects, roots(effects))});
        out.push_back({"physics.val", "VALT", 11, write_table(physics, roots(physics))});

        DecodedModel shape;
        const Bytes *bytes = nullptr;
        for (const auto &x : out) if (x.name == "Low1.mod") bytes = &x.data;
        if (!decode_model_file(bytes->data(), bytes->size(), shape, error)) return false;
        for (const auto &x : out) if (x.fourcc == "TEX " && x.name != paint) { DecodedTexture t; std::string e; if (decode_texture(x.data.data(), x.data.size(), t, e)) looks_[&b].textures[lower(x.name)] = std::move(t); }
        looks_[&b].shape = std::move(shape);
        char line[256];
        std::string panels;
        for (const auto &[g, pts] : groups) panels += (panels.empty() ? "" : ",") + std::to_string(g);
        std::snprintf(line, sizeof line, "%-9s parts=%zu tris=%u groups=%s bones=%zu textures=%zu size=%.2fx%.2fx%.2f m\n", b.chassis, car.parts.size(), looks_[&b].shape.tri_count, panels.c_str(), bones.size(), textures.size(),
                      high[0] - low[0], high[1] - low[1], high[2] - low[2]);
        pack.report += line;
        pack.files.push_back({"DATA/CAR/" + upper(b.chassis) + ".CAR", {}});
        return write_archive(std::move(out), pack.files.back().data, error);
    }

    static uint32_t roots(const Sections &t) { return uint32_t(std::count_if(t.begin(), t.end(), [](const auto &s) { return !s.name.starts_with("$"); })); }
    bool donor(const char *name, Sections &out, std::string &error) {
        Bytes raw;
        if (!disc_.donor->read_member(name, raw)) { error = std::string("the game has no ") + name; return false; }
        return read_table(raw, out, error);
    }

    // Every source value, plus the few keys only this game knows.
    bool tuning(const std::string &wheel, Sections &out, std::string &error) {
        Sections source;
        if (!donor("physics.val", out, error) || !read_table(disc_[s_.archive].find("physics.val"), source, error)) return false;
        auto target = [&](const std::string &name) -> KeyValueSection & {
            for (auto &x : out) if (x.name == name) return x;
            const auto sub = std::find_if(out.begin(), out.end(), [](const auto &x) { return x.name.starts_with("$"); });
            return *out.insert(sub, KeyValueSection{name, "", {}});
        };
        for (const auto &x : source) { auto &t = target(x.name); for (const auto &[k, v] : x.pairs) if (k != "//") set(t, k, v); }
        auto &chassis = target("Chassis");
        set(chassis, "grip", "1.0");
        set(chassis, "best_surface", s_.surface);  // the game takes a quarter of the grip on the other one
        set(chassis, "damage_scale", "1.0");
        set(target("EngineNormal"), "engine_sound", "ns" + std::string(s_.sound) + ".ens");
        if (section(source, "EngineRestrictor")) set(target("EngineRestrictor"), "engine_sound", "ns" + std::string(s_.sound) + ".ens");
        auto &gears = target("Transmission");
        erase(gears, "ratio_factor");
        const auto ratios = setup_for("KENYON");
        for (int i = 0; i < 4; ++i) set(gears, "g" + std::to_string(i + 1), text("%.9g", ratios[i]));
        set(gears, "rear_end_ratio", text("%.9g", ratios[4]));
        set(gears, "gear_set", s_.id);  // the game then takes the ratios for the track from mod_cars.val
        for (const char *axle : {"Front", "Rear"}) {
            const auto *own = section(source, axle);
            auto &dirt = target(std::string(axle) + "Dirt");
            dirt.pairs = own->pairs;
            erase(dirt, "//");
            auto &tarmac = target(axle);
            set(tarmac, "wheel_class", wheel);
        }
        for (auto &x : out) if (!x.name.starts_with("$")) std::sort(x.pairs.begin(), x.pairs.end());
        return true;
    }

    // First gear .. fourth gear, final drive: this series' own setup for a track, else the stock car setup for it.
    std::array<float, 5> setup_for(const std::string &track) const {
        std::array<float, 5> r{3.5f, 2.7f, 1.9f, 1.25f, 5.67f};
        const auto it = disc_.res.find(track + ".TRK");
        if (it == disc_.res.end()) return r;
        View g;
        for (const std::string &name : {std::string(s_.setup), std::string(s_.setup) + "c", std::string("default")}) if (g.empty()) g = it->second.find(name + ".gar");
        if (g.size() < 0x98) return r;
        for (int i = 0; i < 4; ++i) r[i] = get<float>(g, 0x78 + 4 * i);
        r[4] = get<float>(g, 0x94);
        return r;
    }

    bool shadows(std::vector<Vec> pts, std::vector<OutMember> &out, std::string &error) {
        const auto [lo, hi] = bounds(pts);
        for (Vec &p : pts) p[1] = std::max(p[1], lo[1] + 0.12f);
        const float w = hi[0] + 0.07f, y = 0.35f, z0 = lo[2] - 0.02f, z1 = hi[2] + 0.02f;
        const Vec a{-w, y, z1}, b{w, y, z1}, c{w, y, z0}, d{-w, y, z0};
        const std::vector<Face> volumes[3] = {shadow_volume(convex_hull(simplified(pts, 0.9f))), shadow_volume(convex_hull(simplified(pts, 1.5f))),
                                              shadow_volume({{a, b, c}, {a, c, d}, {a, c, b}, {a, d, c}})};
        for (int i = 0; i < 3; ++i) {
            const std::string name = "shadow" + std::to_string(i + 1) + ".mod";
            Bytes raw;
            Model donor;
            if (!disc_.donor->read_member(name, raw) || !read_model(raw, donor, error, false) || donor.parts.empty()) { error = "no donor shadow"; return false; }
            out.push_back({name, "MODL", 9, shadow_model(volumes[i], donor)});
        }
        return true;
    }

    // The source cockpit's roof lining sits above the outside roof; from the seat the paint would show through.
    static void lower_roof_liner(Model &view, const GroupPoints &groups) {
        std::vector<Vec> roof;
        if (const auto it = groups.find(9); it != groups.end()) for (const Vec &p : it->second) if (p[1] > 1.0f) roof.push_back(p);
        if (roof.empty()) return;
        for (Part &part : view.parts) {
            if (texture_of(part) != "cockpit.tex") continue;
            for (const Batch &b : batches_of(part.stream)) {
                const Unpack &u = b.unpacks.at(2);
                for (uint32_t i = 0; i < b.count; ++i) {
                    const Vec p = position(part.stream, b, i);
                    if (p[1] < 1.30f) continue;
                    float top = -1e9f, any = -1e9f;
                    for (const Vec &q : roof) { any = std::max(any, q[1]); if (std::fabs(q[2] - p[2]) < 0.35f && std::fabs(q[0]) < 0.6f) top = std::max(top, q[1]); }
                    put(part.stream, u.at + 6 * i + 2, quantised((top > 0 ? top : any) - 0.02f, u.row[1], b.origin[5]));
                }
            }
        }
    }

    Bytes catalogue() const {
        Sections t = {{"series", "", {{"id", s_.id}, {"name", s_.slug}, {"surface", s_.surface}, {"wheels", s_.wheels}}}, {"gears", "", {}}};
        std::vector<SourceTrackName> names = source_track_names(disc_["COMMON.RES"].find("tracks.val"));
        for (const auto &[file, a] : disc_.res) {
            if (!file.ends_with(".TRK")) continue;
            const std::string stem = file.substr(0, file.size() - 4);
            std::string line;
            for (float f : setup_for(stem)) line += (line.empty() ? "" : " ") + text("%.4g", f);
            t[1].pairs.emplace_back(lower(stem), line);  // the game has some of these tracks itself
            for (const auto &n : names) if (n.disc_stem == stem) t[1].pairs.emplace_back(lower(n.mod_stem), line);
        }
        Sections physics;
        std::string error;
        read_table(disc_[s_.archive].find("physics.val"), physics, error);
        for (const Body &b : s_.bodies)
            t.push_back({"car", "", {{"chassis", b.chassis}, {"durability", std::to_string(s_.stats[2])}, {"handling", std::to_string(s_.stats[1])}, {"mass", value(*section(physics, "Chassis"), "mass")},
                                     {"name", b.name}, {"power", value(*section(physics, "EngineNormal"), "power_max")}, {"speed", std::to_string(s_.stats[0])}}});
        for (const Paint &p : paints_)
            t.push_back({"driver", "", {{"body_color", value(p.driver, "body_color", "0xFFFFFFFF")}, {"chassis", p.body->chassis}, {"display_number", std::to_string(p.source)},
                                        {"name", value(p.driver, "name", *s_.roster ? "Car " + std::to_string(p.source) : "Official Pace Car")}, {"number", std::to_string(p.number)}, {"rank", value(p.driver, "rank", "50")}}});
        return table(std::move(t));
    }

    void portraits(CarPack &pack) {
        std::map<std::string, DecodedModel> wheel;
        Textures wheel_tex;
        std::string e;
        for (const auto &m : shared_) {
            if (m.name.size() == 8 && m.name.ends_with("1.mod")) decode_model_file(m.data.data(), m.data.size(), wheel[""], e);
            if (m.fourcc == "TEX ") { DecodedTexture t; if (decode_texture(m.data.data(), m.data.size(), t, e)) wheel_tex[lower(m.name)] = std::move(t); }
        }
        Sections physics;
        read_table(disc_[s_.archive].find("physics.val"), physics, e);
        const auto *c = section(physics, "Chassis");
        auto inches = [&](const KeyValueSection *x, const char *k) { return float(std::atof(value(*x, k).c_str())) * kInch; };
        for (const Paint &p : paints_) {
            const Look &look = looks_.at(p.body);
            Textures tex = look.textures;
            tex.insert(wheel_tex.begin(), wheel_tex.end());
            const Bytes &t = p.full;
            decode_texture(t.data(), t.size(), tex[body_texture(*p.body)], e);
            Scene scene;
            for (const auto &x : look.shape.parts) scene.parts.push_back(&x);
            for (int axle = 0; axle < 2; ++axle)
                for (float side : {-0.5f, 0.5f})
                    for (const auto &x : wheel[""].parts)
                        scene.wheels.push_back({&x, {side * inches(c, axle ? "rtrack" : "ftrack"), inches(section(physics, axle ? "Rear" : "Front"), "tire_diameter") / 2, inches(c, "wheelbase") * (axle ? -0.5f : 0.5f)}});
            shared_.push_back({std::to_string(p.number) + ".pic", "PICT", 1, indexed(render(scene, tex, 256, 160, 1.72f)), true});
            if (p.source == 24 || (pack.preview_png.empty() && !p.driver.pairs.empty()) || paints_.size() == 1) {
                const Picture big = render(scene, tex, 512, 320, 1.72f);
                Bytes rgb;
                for (uint32_t i = 0; i < big.w * big.h; ++i) for (int k = 0; k < 3; ++k) rgb.push_back(uint8_t((big.rgba[i * 4 + k] * big.rgba[i * 4 + 3] + (28 + 4 * k) * (255 - big.rgba[i * 4 + 3])) / 255));
                pack.preview_png = encode_png_rgb(big.w, big.h, rgb);
            }
        }
    }

    struct Look { DecodedModel shape; Textures textures; };
    const Disc &disc_;
    const Series &s_;
    std::vector<Paint> paints_;
    std::vector<OutMember> shared_;
    std::map<const Body *, Look> looks_;
};
}  // namespace

bool convert_source_cars(const std::filesystem::path &nascar, const std::filesystem::path &game, const ParallelFor &parallel_for, std::vector<CarPack> &out, std::string &error) {
    namespace fs = std::filesystem;
    Disc disc;
    Archive donor;
    if (!donor.open(game / "DATA/CAR/ALGAR.CAR", error)) return false;
    disc.donor = &donor;
    std::vector<fs::path> files;
    std::error_code ec;
    for (const char *dir : {"DATA", "DATA/RES", "DATA/TRACKS", "DATA/TRACKS2"})
        for (const auto &e : fs::directory_iterator(nascar / dir, ec))
            if (const auto x = e.path().extension(); x == ".CAR" || x == ".RES" || x == ".TRK") files.push_back(e.path());
    std::mutex lock;
    parallel_for(files.size(), [&](size_t i) {
        SourceArchive a;
        std::ifstream f(files[i], std::ios::binary);
        a.bytes.assign(std::istreambuf_iterator<char>(f), {});
        std::vector<SourceMember> members;
        std::string e;
        if (!read_source_archive(a.bytes, members, e)) return;
        for (auto &m : members) { const std::string key = lower(m.name); a.members.emplace(key, std::move(m)); }
        std::lock_guard g(lock);
        disc.res.emplace(files[i].filename().string(), std::move(a));
    });
    std::set<std::string> need{"COMMON.RES", "RACE.RES", "RACESND.RES", "PAINT256.RES"};
    for (const Series &s : all_series()) { need.insert(s.archive); if (*s.paint_archive) need.insert(s.paint_archive); }
    for (const auto &n : need) if (!disc.res.count(n)) { error = "the NASCAR disc has no readable " + n; return false; }
    out.assign(all_series().size(), {});
    std::vector<std::string> errors(out.size());
    parallel_for(out.size(), [&](size_t i) {
        if (!Builder(disc, all_series()[i]).run(out[i], errors[i])) errors[i] = std::string(all_series()[i].slug) + ": " + errors[i];
        else errors[i].clear();
    });
    for (const auto &e : errors) if (!e.empty()) { error = e; return false; }
    return true;
}
}  // namespace eod::cooker
