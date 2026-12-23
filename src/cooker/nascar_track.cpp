#include "cooker/nascar_track.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstring>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>

namespace eod::cooker {
namespace {

using Bytes = std::vector<uint8_t>;
using View = std::span<const uint8_t>;

template <class T> T get(View d, size_t o) {
    T v{};
    if (o + sizeof(T) <= d.size()) std::memcpy(&v, d.data() + o, sizeof(T));
    return v;
}
template <class T> void put(Bytes &d, size_t o, T v) { std::memcpy(d.data() + o, &v, sizeof(T)); }
template <class T> void add(Bytes &d, T v) {
    const size_t o = d.size();
    d.resize(o + sizeof(T));
    std::memcpy(d.data() + o, &v, sizeof(T));
}
void append(Bytes &d, View v) { d.insert(d.end(), v.begin(), v.end()); }
float as_float(uint32_t u) { float f; std::memcpy(&f, &u, 4); return f; }

std::string lower(std::string s) {
    for (char &c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
std::string cstr(View d, size_t o, size_t max) {
    std::string s;
    for (size_t i = o; i < d.size() && i < o + max && d[i]; ++i) s.push_back(char(d[i]));
    return s;
}
std::string fmt(const char *f, double a) { char b[64]; std::snprintf(b, sizeof b, f, a); return b; }
std::string pair_text(double a, double b) { char t[96]; std::snprintf(t, sizeof t, "%.2f, %.2f", a, b); return t; }

struct Shift { float x = 0, z = 0; };

// ---------------------------------------------------------------- key/value tables (v11)
using Sections = std::vector<KeyValueSection>;

Bytes write_table(const Sections &secs, uint32_t root_count) {
    const uint32_t head = uint32_t(16 + secs.size() * 28);
    size_t pairs = 0;
    for (const auto &s : secs) pairs += s.pairs.size();
    const uint32_t strings_at = uint32_t(head + pairs * 8);
    Bytes strings, pair_bytes, out;
    std::unordered_map<std::string, uint32_t> known;
    auto text = [&](const std::string &s) -> uint32_t {
        if (s.empty()) return 0;
        if (auto it = known.find(s); it != known.end()) return it->second;
        const uint32_t at = strings_at + uint32_t(strings.size());
        strings.insert(strings.end(), s.begin(), s.end());
        strings.push_back(0);
        known.emplace(s, at);
        return at;
    };
    for (uint32_t v : {0x40C218u, uint32_t(secs.size()), root_count, 0u}) add(out, v);
    for (const auto &s : secs) {
        const uint32_t n = text(s.name), p = text(s.parent);
        for (uint32_t v : {0x40C0D8u, n, p, uint32_t(s.pairs.size()), uint32_t(head + pair_bytes.size()), 0u, 0u}) add(out, v);
        for (const auto &[k, v] : s.pairs) { add(pair_bytes, text(k)); add(pair_bytes, text(v)); }
    }
    append(out, pair_bytes);
    append(out, strings);
    return out;
}

const std::string *value(const Sections &s, std::string_view section, std::string_view key) {
    for (const auto &e : s)
        if (lower(e.name) == lower(std::string(section)))
            if (auto *v = e.find(key)) return v;
    return nullptr;
}
void set_value(KeyValueSection &s, const std::string &key, const std::string &v) {
    for (auto &kv : s.pairs) if (kv.first == key) { kv.second = v; return; }
    s.pairs.emplace_back(key, v);
    std::sort(s.pairs.begin(), s.pairs.end());
}
double number(const std::string *s, double fallback) { return s ? std::atof(s->c_str()) : fallback; }

std::string encode_frame64(const std::array<float, 12> &f) {
    static constexpr char kAlphabet[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789,.";
    uint8_t b[48];
    std::memcpy(b, f.data(), 48);
    std::string out;
    for (int i = 0; i < 64; ++i) {
        unsigned v = 0;
        for (int k = 0; k < 6; ++k) { const int bit = i * 6 + k; v = v << 1 | (b[bit / 8] >> (7 - bit % 8) & 1u); }
        out.push_back(kAlphabet[v]);
    }
    return out;
}

// ---------------------------------------------------------------- textures (v9 -> v10: longer header, same pixels)
bool upgrade_texture(View d, Bytes &out) {
    const uint32_t mips = get<uint32_t>(d, 8);
    if (d.size() < 0x60 || get<uint32_t>(d, 24) != 0x60 || mips < 1 || mips > 9) return false;
    out.assign(0x80, 0);
    for (int i = 0; i < 5; ++i) put(out, size_t(i) * 4, get<uint32_t>(d, size_t(i) * 4));
    put(out, 24, 0x80u);
    for (uint32_t i = 0; i < mips; ++i) put(out, 28 + 4 * i, get<uint32_t>(d, 28 + 4 * i) + 0x20u);
    append(out, d.subspan(0x60));
    return true;
}

// ---------------------------------------------------------------- mesh parts
struct Placement {  // baked into the vertices of parts the source game positions at draw time
    float row[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    float pos[3] = {0, 0, 0};
};

// Rewrites one part's command stream: microprogram numbers, world shift, optional baked placement.
bool convert_stream(View s, const Placement *place, Shift shift, bool facing, Bytes &out) {
    struct Cmd { size_t at, end; uint32_t code, cl, wl, mode, batch; std::array<uint32_t, 4> row; };
    std::vector<Cmd> cmds;
    std::vector<std::array<float, 3>> offsets;  // per batch
    std::array<float, 3> offset{};
    uint32_t cl = 1, wl = 1, mode = 0;
    std::array<uint32_t, 4> row{};
    for (size_t p = 0; p + 4 <= s.size();) {
        const uint32_t code = get<uint32_t>(s, p), cmd = code >> 24 & 0x7F, num = code >> 16 & 0xFF, imm = code & 0xFFFF;
        size_t end = p + 4;
        const uint32_t batch = uint32_t(offsets.size());
        if (cmd == 0x01) { cl = std::max(1u, imm & 0xFF); wl = std::max(1u, imm >> 8 & 0xFF); }
        else if (cmd == 0x05) mode = imm & 3;
        else if (cmd == 0x20) end += 4;
        else if (cmd == 0x30) { for (int k = 0; k < 4; ++k) row[k] = get<uint32_t>(s, end + 4 * k); end += 16; }
        else if (cmd == 0x31) end += 16;
        else if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17) offsets.push_back(offset);
        else if (cmd >= 0x60) {
            const uint32_t vn = cmd >> 2 & 3, vl = cmd & 3, n = num ? num : 256, each = vl == 3 ? 2 : (4u >> vl) * (vn + 1);
            const uint32_t base = imm & 0x3FF;
            if (vn == 3 && vl == 0 && base <= 199 && base + n > 199 && cl == wl)
                for (int k = 0; k < 3; ++k) offset[k] = get<float>(s, end + (199 - base) * 16 + 4 * k);
            end += (size_t(n) * each + 3) & ~size_t(3);
        } else if (cmd != 0x00 && cmd != 0x02 && cmd != 0x03 && cmd != 0x04 && cmd != 0x06 && cmd != 0x07 && cmd != 0x10 &&
                   cmd != 0x11 && cmd != 0x13) return false;
        if (end > s.size()) return false;
        cmds.push_back({p, end, code, cl, wl, mode, batch, row});
        p = end;
    }
    out.clear();
    for (const Cmd &c : cmds) {
        const uint32_t cmd = c.code >> 24 & 0x7F, num = c.code >> 16 & 0xFF, base = c.code & 0x3FF, n = num ? num : 256;
        const size_t at = out.size();
        if (cmd == 0x14 || cmd == 0x15) {
            const uint32_t prog = c.code & 0xFFFF;
            // 31 = world mesh (78 here); 45 = camera-facing sprite (106 here), also used by a few plain meshes.
            const uint32_t mapped = prog == 4 ? 4u : facing && prog == 45 ? 106u : 78u;
            add(out, (c.code & 0xFFFF0000u) | mapped);
            continue;
        }
        const uint32_t vn = cmd >> 2 & 3, vl = cmd & 3;
        if (cmd >= 0x60 && place && vn == 2 && vl <= 2 && base < 198 && base % 3 == 2 && c.cl == 3 && c.wl == 1 && c.batch < offsets.size()) {
            const auto &off = offsets[c.batch];
            add(out, 0x05000000u);
            add(out, (c.code & 0x00FFFFFFu) | 0x68000000u);
            const uint32_t each = (4u >> vl) * 3;
            for (uint32_t i = 0; i < n; ++i) {
                float v[3], w[3];
                for (int k = 0; k < 3; ++k) {
                    const size_t o = c.at + 4 + i * each + (4u >> vl) * k;
                    const bool uns = c.code >> 14 & 1;
                    uint32_t raw = vl == 0 ? get<uint32_t>(s, o)
                                 : vl == 1 ? (uns ? get<uint16_t>(s, o) : uint32_t(int32_t(get<int16_t>(s, o))))
                                           : (uns ? get<uint8_t>(s, o) : uint32_t(int32_t(get<int8_t>(s, o))));
                    if (c.mode == 1) raw += c.row[k];
                    v[k] = as_float(raw) + off[k];
                }
                for (int k = 0; k < 3; ++k)
                    w[k] = v[0] * place->row[0][k] + v[1] * place->row[1][k] + v[2] * place->row[2][k] + place->pos[k];
                add(out, w[0] + shift.x); add(out, w[1]); add(out, w[2] + shift.z);
            }
            add(out, 0x05000000u | c.mode);
            continue;
        }
        append(out, s.subspan(c.at, c.end - c.at));
        if (cmd >= 0x60 && vn == 3 && vl == 0 && base <= 199 && base + n > 199 && c.cl == c.wl) {
            const size_t o = at + 4 + (199 - base) * 16;
            if (place) for (int k = 0; k < 3; ++k) put(out, o + 4 * k, 0.0f);
            else { put(out, o, get<float>(out, o) + shift.x); put(out, o + 8, get<float>(out, o + 8) + shift.z); }
        }
    }
    while (out.size() % 16) add(out, 0u);
    return true;
}

// ---------------------------------------------------------------- scene graph (v13 -> v18)
struct Leaf { uint32_t record; bool night_only; bool lower_detail; };

bool walk_scene(View d, std::vector<Leaf> &out, std::string &error) {
    struct Item { uint32_t node; bool night, low; };
    std::vector<Item> todo{{get<uint32_t>(d, 0), false, false}};
    std::unordered_set<uint32_t> seen;
    while (!todo.empty()) {
        Item it = todo.back();
        todo.pop_back();
        std::vector<Item> below;
        for (uint32_t n = it.node; n;) {
            if (n + 8 > d.size()) { error = "scene node outside the file"; return false; }
            if (!seen.insert(n).second) break;
            const uint32_t type = d[n] & 0x7F;
            const int16_t cond = get<int16_t>(d, n + 2);
            const bool night = it.night || ((type == 1 || type == 3) && cond < 0 && cond != -500);
            uint32_t next = 0;
            if (type == 0) {
                const uint32_t table = get<uint32_t>(d, n + 0x10);
                for (uint32_t i = 0; i < d[n + 1]; ++i) below.push_back({get<uint32_t>(d, table + i * 8 + 4), it.night, it.low || i > 0});
                next = get<uint32_t>(d, n + 0x14);
            } else if (type == 1) { below.push_back({n + 8, night, it.low}); next = get<uint32_t>(d, n + 4); }
            else if (type == 2 || type == 3) { below.push_back({n + 0x18, night, it.low}); next = get<uint32_t>(d, n + 0x14); }
            else if (type == 4) {
                if (const uint32_t r = get<uint32_t>(d, n + 4)) out.push_back({r, it.night, it.low});
                next = n + 8;
            } else if (type == 5) break;
            else { error = "unknown scene node type " + std::to_string(type); return false; }
            if (d[n] & 0x80) break;
            n = next;
        }
        for (auto b = below.rbegin(); b != below.rend(); ++b) todo.push_back(*b);
    }
    return true;
}

class SceneWriter {
public:
    SceneWriter(View src, Shift shift, const std::function<std::string(const std::string &)> &texture, TrackConvertReport &rep)
        : d_(src), shift_(shift), texture_(texture), rep_(rep) {}

    bool run(Bytes &out, std::string &error) {
        std::vector<Leaf> leaves;
        if (!walk_scene(d_, leaves, error)) return false;
        rep_.leaves = uint32_t(leaves.size());
        // A track whose only sky is the night one is a night race: use its night set.
        bool day_sky = false, night_sky = false;
        for (const Leaf &l : leaves) if (subtype(l.record) == 4) (l.night_only ? night_sky : day_sky) = true;
        rep_.night = !day_sky && night_sky;
        std::unordered_set<uint32_t> done;
        for (const Leaf &l : leaves) {
            if (l.night_only && !rep_.night) { ++rep_.night_only; continue; }
            if (l.lower_detail) { ++rep_.lower_detail; continue; }
            if (!done.insert(l.record).second) continue;
            if (!emit(l.record, error)) return false;
        }
        const size_t base = 0x10 + records_.size() * 12;
        size_t cur = (base + 15) & ~size_t(15);
        out.assign(cur, 0);
        put(out, 0, 0x10u);
        for (size_t i = 0; i < records_.size(); ++i) {
            put(out, 0x10 + i * 12, 4u);
            put(out, 0x14 + i * 12, i + 1 < records_.size() ? uint32_t(0x10 + (i + 1) * 12) : 0u);
            put(out, 0x18 + i * 12, uint32_t(out.size()));
            append(out, records_[i]);
            out.resize((out.size() + 15) & ~size_t(15));
        }
        // Two empty visibility lists: the native renderer draws the whole track, but both must exist.
        for (int k = 0; k < 2; ++k) {
            put(out, size_t(4 + 4 * k), uint32_t(out.size()));
            Bytes list(0xB0, 0);
            put(list, 0, 0x94u);
            put(list, 12, 0xFFFFFFFFu);
            for (int w : {5, 7, 9, 11, 13}) put(list, size_t(w) * 4, 0xA0u);
            put(list, 35 * 4, 0x60u);
            put(list, 36 * 4, 0xA0u);
            append(out, list);
        }
        return true;
    }

private:
    uint32_t subtype(uint32_t r) const { return get<uint32_t>(d_, r) == 4 ? get<uint32_t>(d_, r + 0x18) : 0; }

    bool emit(uint32_t r, std::string &error) {
        const uint32_t kind = get<uint32_t>(d_, r), st = subtype(r), m = r + get<uint32_t>(d_, r + 0x10);
        if (kind != 3 && kind != 4) { error = "unknown scene record kind"; return false; }
        if (st == 14) { ++rep_.markers; return true; }  // light marker from the authoring tool, never drawn
        static const std::set<uint32_t> kDisplay = {1, 2, 4, 9, 15, 16, 17, 18};
        const bool display = kDisplay.count(st) != 0;
        if (display && (st == 4 || st >= 9) && index_[st]) return true;  // the game holds exactly one of these
        Placement place;
        const Placement *use = nullptr;
        if (st == 3 || st == 6 || st == 7 || st == 10) {
            for (int k = 0; k < 3; ++k) place.pos[k] = get<float>(d_, r + 0x20 + 4 * k);
            if (st == 7) for (int k = 0; k < 9; ++k) place.row[k / 3][k % 3] = get<float>(d_, r + 0x2C + 4 * k);
            if (st == 6) {
                const float a = get<float>(d_, r + 0x2C), s = std::sin(a), c = std::cos(a);
                const float rows[3][3] = {{c, 0, -s}, {0, 1, 0}, {s, 0, c}};
                std::memcpy(place.row, rows, sizeof rows);
            }
            use = &place;
        }
        // The dome and the lights are relative to the camera, not to the world.
        const Shift shift = st == 4 || st >= 15 || st == 9 ? Shift{} : shift_;
        uint32_t n = get<uint32_t>(d_, m), table = get<uint32_t>(d_, m + 4);
        if (n > 4096 || m + table + n * 4 > d_.size()) { error = "scene model outside the file"; return false; }
        if (st == 12) n = std::min(n, 1u);  // flip-book: frame 0
        std::vector<Bytes> parts;
        for (uint32_t i = 0; i < n; ++i) {
            const uint32_t p = m + get<uint32_t>(d_, m + table + 4 * i), size = get<uint32_t>(d_, p + 4);
            if (p + 0x38 > d_.size() || std::memcmp(d_.data() + p, "4SPS", 4) != 0 || size < 0x38 || p + size > d_.size()) {
                error = "damaged mesh part"; return false;
            }
            Bytes part(d_.begin() + p, d_.begin() + p + 0x38), stream;
            if (!convert_stream(d_.subspan(p + 0x38, size - 0x38), use, shift, st == 1 || st == 2, stream)) { error = "unreadable mesh part"; return false; }
            const std::string tex = texture_(cstr(d_, p + 8, 16));
            std::memset(part.data() + 8, 0, 16);
            std::memcpy(part.data() + 8, tex.data(), std::min<size_t>(tex.size(), 15));
            append(part, stream);
            put(part, 4, uint32_t(part.size()));
            put(part, 0x34, uint32_t(stream.size() / 16));
            parts.push_back(std::move(part));
        }
        rep_.parts += uint32_t(parts.size());
        // Record + model header + part table; every part starts 8 bytes past a 16-byte line so its stream is aligned.
        Bytes rec;
        const size_t cones = st == 4 ? 32 * 16 : 0;
        const uint32_t model_at = display ? uint32_t(0x40 + cones) : 0x10u;
        // Model header (0x50), part offsets, one texture set {offset of its slots}, one empty slot per part.
        const uint32_t slots = uint32_t(parts.size() * 4 + 15) & ~15u, set_at = 0x50 + slots;
        rec.assign(model_at + set_at + 0x10 + slots, 0);
        put(rec, 8, model_at);
        if (display) {
            put(rec, 0, 1u);
            put(rec, 0x10, st);
            put(rec, 0x14, index_[st]++);
            put(rec, 0x18, 0xFFFFFFFFu);
            put(rec, 0x1C, 0xFFFFFFFFu);
            put(rec, 0x20, get<float>(d_, r + 0x20) + shift.x);
            put(rec, 0x24, get<float>(d_, r + 0x24));
            put(rec, 0x28, get<float>(d_, r + 0x28) + shift.z);
            if (st >= 9) for (int k = 0; k < 4; ++k) put(rec, size_t(0x2C + 4 * k), get<uint32_t>(d_, r + 0x2C + 4 * k));
            if (st == 16) rec[0x2F] = 0x80;  // car shadow darkness: the source game ignores it (always 255), this one uses it
            // Sky parts are view-tested by centre direction + half angle; a zero direction always passes.
            for (size_t k = 0; k < cones / 16; ++k) put(rec, 0x2C + k * 16 + 12, 2.4f);
            ++rep_.display_objects;
        } else if (use || st == 12 || st == 13) ++rep_.baked;
        else ++rep_.statics;
        put(rec, model_at, uint32_t(parts.size()));
        put(rec, model_at + 4, 0x50u);
        put(rec, model_at + 0xC, set_at);
        put(rec, model_at + 0x10, 1u);
        put(rec, model_at + 0x14, set_at);
        put(rec, model_at + set_at, set_at + 0x10);
        float b[10];  // radius, centre, min/max x, y, z
        for (int k = 0; k < 10; ++k) b[k] = get<float>(d_, m + 0x18 + 4 * k);
        if (use || st == 12) bounds(parts, b);
        else { b[1] += shift.x; b[4] += shift.x; b[5] += shift.x; b[3] += shift.z; b[8] += shift.z; b[9] += shift.z; }
        for (int k = 0; k < 10; ++k) put(rec, model_at + 0x18 + 4 * k, b[k]);
        for (size_t i = 0; i < parts.size(); ++i) {
            while (rec.size() % 16 != 8) rec.push_back(0);
            put(rec, model_at + 0x50 + 4 * i, uint32_t(rec.size() - model_at));
            append(rec, parts[i]);
        }
        put(rec, model_at + 0x40, uint32_t(rec.size() - model_at + 8));
        records_.push_back(std::move(rec));
        return true;
    }

    static void bounds(const std::vector<Bytes> &parts, float *b) {
        float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
        for (const Bytes &p : parts) {
            DecodedPart dp;
            if (!decode_mesh_part(p.data(), p.size(), 0, dp)) continue;
            for (const auto &v : dp.vertices)
                for (int k = 0; k < 3; ++k) { lo[k] = std::min(lo[k], v.pos[k]); hi[k] = std::max(hi[k], v.pos[k]); }
        }
        if (lo[0] > hi[0]) return;
        float r2 = 0;
        for (int k = 0; k < 3; ++k) {
            b[1 + k] = (lo[k] + hi[k]) / 2;
            b[4 + 2 * k] = lo[k];
            b[5 + 2 * k] = hi[k];
            r2 += (hi[k] - lo[k]) * (hi[k] - lo[k]) / 4;
        }
        b[0] = std::sqrt(r2);
    }

    View d_;
    Shift shift_;
    const std::function<std::string(const std::string &)> &texture_;
    TrackConvertReport &rep_;
    std::vector<Bytes> records_;
    std::map<uint32_t, uint32_t> index_;
};

// ---------------------------------------------------------------- driving surface (v1 -> v4)
struct SourceTri { double edge[3][3], plane[4]; int16_t nbr[3]; uint16_t surface; double v[3][2]; bool flat; };

bool read_ground(View d, std::vector<SourceTri> &out, std::string &error) {
    const uint32_t n = get<uint32_t>(d, 0), ne = get<uint32_t>(d, 4), tris = get<uint32_t>(d, 12), edges = get<uint32_t>(d, 16);
    if (!n || size_t(tris) + size_t(n) * 36 > d.size() || size_t(edges) + size_t(ne) * 12 > d.size()) { error = "driving surface tables truncated"; return false; }
    out.resize(n);
    for (uint32_t i = 0; i < n; ++i) {
        SourceTri &t = out[i];
        const size_t o = tris + size_t(i) * 36;
        for (int k = 0; k < 3; ++k) t.nbr[k] = get<int16_t>(d, o + 2 * k);
        for (int k = 0; k < 4; ++k) t.plane[k] = get<float>(d, o + 8 + 4 * k);
        for (int k = 0; k < 3; ++k) {
            const uint16_t e = get<uint16_t>(d, o + 24 + 2 * k);
            if ((e & 0x7FFFu) >= ne) { error = "driving surface edge out of range"; return false; }
            const double sign = e & 0x8000 ? -1 : 1;
            double len = 0;
            for (int c = 0; c < 3; ++c) t.edge[k][c] = sign * get<float>(d, edges + (e & 0x7FFFu) * 12 + 4 * c);
            len = std::hypot(t.edge[k][0], t.edge[k][1]);
            for (int c = 0; c < 3; ++c) t.edge[k][c] /= len > 1e-12 ? len : 1;
        }
        t.surface = get<uint16_t>(d, o + 30);
        t.flat = true;
        for (int k = 0; k < 3; ++k) {
            const double *a = t.edge[k], *b = t.edge[(k + 1) % 3], det = a[0] * b[1] - b[0] * a[1];
            if (std::abs(det) < 1e-12) { t.flat = false; t.v[k][0] = t.v[k][1] = 0; continue; }
            t.v[k][0] = (a[1] * b[2] - b[1] * a[2]) / det;
            t.v[k][1] = (a[2] * b[0] - b[2] * a[0]) / det;
        }
    }
    return true;
}

Bytes write_ground(const std::vector<SourceTri> &tris, Shift s) {
    const uint32_t n = uint32_t(tris.size());
    Bytes out, planes;
    add(out, n); add(out, 12u); add(out, 12u + n * 32u);
    for (const SourceTri &t : tris) {
        const double cx = (t.v[0][0] + t.v[1][0] + t.v[2][0]) / 3, cz = (t.v[0][1] + t.v[1][1] + t.v[2][1]) / 3;
        for (const auto &e : t.edge) {
            // Inside is positive here; the source game stores it negative.
            const double f = t.flat ? (e[0] * cx + e[1] * cz + e[2] < 0 ? -1 : 1) : -1;
            const double nx = e[0] * f, nz = e[1] * f;
            add(out, int16_t(std::lround(nx * 32767)));
            add(out, int16_t(std::lround(nz * 32767)));
            add(out, float(e[2] * f - nx * s.x - nz * s.z));
        }
        for (int16_t v : t.nbr) add(out, v);
        add(out, uint16_t(0));
        for (int k = 0; k < 3; ++k) add(planes, float(t.plane[k]));
        add(planes, float(t.plane[3] - t.plane[0] * s.x - t.plane[2] * s.z));
        add(planes, int16_t(t.surface));
        add(planes, uint16_t(0));
    }
    append(out, planes);
    return out;
}

// ---------------------------------------------------------------- walls (same record; lookup tree rebuilt)
struct WallTree {
    struct Box { int32_t x0, x1, z0, z1; };
    std::vector<Box> boxes;
    std::vector<uint16_t> list;
    std::vector<std::array<uint16_t, 4>> nodes;

    void build(size_t node, int32_t x0, int32_t x1, int32_t z0, int32_t z1, const std::vector<uint16_t> &in) {
        if (in.size() > 4 && x1 - x0 > 80) {
            const size_t child = nodes.size();
            nodes.resize(child + 4);
            nodes[node] = {uint16_t(list.size()), uint16_t(list.size()), uint16_t(child), 0};
            const int32_t mx = (x0 + x1) >> 1, mz = (z0 + z1) >> 1;
            for (int k = 0; k < 4; ++k) {
                const int32_t a = k & 1 ? mx : x0, b = k & 1 ? x1 : mx, c = k & 2 ? mz : z0, d = k & 2 ? z1 : mz;
                std::vector<uint16_t> part;
                for (uint16_t i : in) if (boxes[i].x1 >= a && boxes[i].x0 <= b && boxes[i].z1 >= c && boxes[i].z0 <= d) part.push_back(i);
                build(child + size_t(k), a, b, c, d, part);
            }
        } else {
            const size_t first = list.size();
            list.insert(list.end(), in.begin(), in.end());
            nodes[node] = {uint16_t(first), uint16_t(list.size()), 0, 0};
        }
    }
};

bool write_walls(View d, Shift s, Bytes &out, TrackConvertReport &rep, std::string &error) {
    constexpr size_t kHeader = 0x14, kRecord = 0x108;
    const uint32_t count = get<uint32_t>(d, 0);
    if (kHeader + count * kRecord > d.size()) { error = "wall table truncated"; return false; }
    WallTree tree;
    Bytes records;
    for (uint32_t i = 0; i < count; ++i) {
        const size_t o = kHeader + i * kRecord;
        // 1000 and up are pit-lane gates the source game opens and closes; nothing would ever open them here.
        if (get<uint32_t>(d, o + 0x34) >= 1000) { ++rep.gate_solids; continue; }
        Bytes r(d.begin() + o, d.begin() + o + kRecord);
        put(r, 0x24, get<float>(d, o + 0x24) + s.x);
        put(r, 0x2C, get<float>(d, o + 0x2C) + s.z);
        const float cx = get<float>(r, 0x24), cz = get<float>(r, 0x2C);
        float hx, hz;
        if (get<uint32_t>(d, o + 0x38) == 0x424F5820u) {
            const float h[3] = {get<float>(d, o + 0x60), get<float>(d, o + 0x64), get<float>(d, o + 0x68)};
            put(r, 0x6C, std::sqrt(h[0] * h[0] + h[1] * h[1] + h[2] * h[2]) + 0.2f);
            hx = hz = 0;
            for (int k = 0; k < 3; ++k) { hx += std::abs(get<float>(d, o + 12 * k)) * h[k]; hz += std::abs(get<float>(d, o + 12 * k + 8)) * h[k]; }
        } else if (get<uint32_t>(d, o + 0x38) == 0x54554245u) {
            const float rad = get<float>(d, o + 0x60), half = get<float>(d, o + 0x64);
            hx = std::abs(get<float>(d, o + 24)) * half + rad;
            hz = std::abs(get<float>(d, o + 32)) * half + rad;
        } else { error = "unknown wall shape"; return false; }
        tree.boxes.push_back({int32_t(std::floor((cx - hx - 0.3f) * 10)), int32_t(std::ceil((cx + hx + 0.3f) * 10)),
                              int32_t(std::floor((cz - hz - 0.3f) * 10)), int32_t(std::ceil((cz + hz + 0.3f) * 10))});
        append(records, r);
    }
    std::vector<uint16_t> all(tree.boxes.size());
    for (size_t i = 0; i < all.size(); ++i) all[i] = uint16_t(i);
    tree.nodes.resize(1);
    constexpr int32_t kRoot = 40000000;  // decimetres, fixed in the game's broadphase
    tree.build(0, -kRoot, kRoot, -kRoot, kRoot, all);
    if (tree.nodes.size() > 65535 || tree.list.size() > 65535) { error = "too many walls for the lookup tree"; return false; }
    rep.solids = uint32_t(all.size());
    out.clear();
    add(out, rep.solids); add(out, uint32_t(tree.list.size()));
    for (int k = 0; k < 3; ++k) add(out, 0u);
    append(out, records);
    for (uint16_t v : tree.list) add(out, v);
    for (const auto &node : tree.nodes) for (uint16_t v : node) add(out, v);
    return true;
}

// ---------------------------------------------------------------- racing line (v19 -> v27)
struct LineNode { float x, z, tx, tz, seg, curve, width, speed = 35.5555573f; };

bool read_line(View d, std::vector<LineNode> &out, std::string &error) {
    const uint32_t start = get<uint32_t>(d, 1840);
    std::unordered_set<uint32_t> seen;
    uint32_t p = start;
    while (p && p + 76 <= d.size() && seen.insert(p).second) {
        auto f = [&](int k) { return get<float>(d, p + size_t(k) * 4); };
        out.push_back({f(4), f(5), f(6), f(7), f(8), f(11), f(12)});
        p = get<uint32_t>(d, p);
    }
    if (p != start || out.size() < 8) { error = "the racing line is not a closed loop"; return false; }
    return true;
}

std::vector<LineNode> reversed(const std::vector<LineNode> &in) {
    const size_t n = in.size();
    std::vector<LineNode> out;
    for (size_t i = 0; i < n; ++i) {
        LineNode v = in[(n - i) % n];
        v.tx = -v.tx; v.tz = -v.tz;
        v.seg = in[(2 * n - i - 1) % n].seg;
        out.push_back(v);
    }
    return out;
}

// ---------------------------------------------------------------- recorded lap ("GCF2" v1 -> "ILIN" v27)
// Source: 0x174-byte header (u32 frame count at 0x170), then 60-byte frames about 0.1 s apart: position at +6, velocity
// at +18. The game's AI drivers follow such a line and its speeds, so the path is kept as driven and the speeds are
// what this game's cars can hold: its own recorded laps corner at about 1.0 g + banking, gain 3.5 and brake 6.5 m/s2.
bool read_recorded_lap(View d, Shift shift, const std::vector<LineNode> &centre, const GroundMesh &mesh,
                       std::vector<LineNode> &out, std::string &error) {
    struct P { double x, z, v; };
    std::vector<P> raw;
    const uint32_t count = d.size() >= 0x174 ? get<uint32_t>(d, 0x170) : 0;
    if (count < 20 || d.size() != 0x174 + size_t(count) * 60) { error = "unreadable recorded lap"; return false; }
    for (uint32_t i = 0; i < count; ++i) {
        const size_t o = 0x174 + size_t(i) * 60;
        const P p{get<float>(d, o + 6) + shift.x, get<float>(d, o + 14) + shift.z, std::hypot(get<float>(d, o + 18), get<float>(d, o + 26))};
        if (raw.empty() || std::hypot(p.x - raw.back().x, p.z - raw.back().z) > 0.5) raw.push_back(p);
    }
    // A recording may run slightly past its own start.
    while (raw.size() > 20 && std::hypot(raw.back().x - raw[0].x, raw.back().z - raw[0].z) < 40) {
        const P &a = raw[raw.size() - 2], &b = raw.back();
        if ((raw[0].x - b.x) * (b.x - a.x) + (raw[0].z - b.z) * (b.z - a.z) > 0) break;
        raw.pop_back();
    }
    const size_t m = raw.size();
    if (std::hypot(raw.back().x - raw[0].x, raw.back().z - raw[0].z) > 40) { error = "the recorded lap is not a closed loop"; return false; }
    std::vector<double> at(m + 1, 0);
    for (size_t i = 0; i < m; ++i) at[i + 1] = at[i] + std::hypot(raw[(i + 1) % m].x - raw[i].x, raw[(i + 1) % m].z - raw[i].z);
    {   // The car rarely ends a lap where it began it: ease the last stretch sideways onto the start.
        const double dx = raw[1].x - raw[0].x, dz = raw[1].z - raw[0].z, l = std::hypot(dx, dz), ease = std::min(250.0, at[m] / 4);
        const double off = ((raw[0].x - raw[m - 1].x) * dz - (raw[0].z - raw[m - 1].z) * dx) / l;
        for (size_t i = 0; i < m; ++i) {
            const double t = std::clamp(1 - (at[m] - at[i]) / ease, 0.0, 1.0), w = t * t * (3 - 2 * t) * off / l;
            raw[i].x += dz * w;
            raw[i].z -= dx * w;
        }
        for (size_t i = 0; i < m; ++i) at[i + 1] = at[i] + std::hypot(raw[(i + 1) % m].x - raw[i].x, raw[(i + 1) % m].z - raw[i].z);
    }
    const size_t n = size_t(std::clamp(at[m] / 5.0, 64.0, 1000.0));
    const double step = at[m] / double(n);
    std::vector<P> path(n);
    size_t i = 0;
    for (size_t k = 0; k < n; ++k) {
        const double s = double(k) * step;
        while (at[i + 1] <= s) ++i;
        const double t = (s - at[i]) / (at[i + 1] - at[i]);
        const P &p0 = raw[(i + m - 1) % m], &p1 = raw[i], &p2 = raw[(i + 1) % m], &p3 = raw[(i + 2) % m];
        auto spline = [t](double a, double b, double c, double e) {
            return 0.5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - e) * t * t + (3 * b - a - 3 * c + e) * t * t * t);
        };
        path[k] = {spline(p0.x, p1.x, p2.x, p3.x), spline(p0.z, p1.z, p2.z, p3.z), p1.v + (p2.v - p1.v) * t};
    }
    // Node 0 is the one at the start line, like every retail line.
    size_t zero = 0;
    double best = 1e30;
    for (size_t k = 0; k < n; ++k)
        if (const double e = std::hypot(path[k].x - centre[0].x, path[k].z - centre[0].z); e < best) { best = e; zero = k; }
    std::rotate(path.begin(), path.begin() + std::ptrdiff_t(zero), path.end());
    if ((path[1].x - path[0].x) * centre[0].tx + (path[1].z - path[0].z) * centre[0].tz <= 0) { error = "the recorded lap runs backwards"; return false; }
    std::vector<double> bend(n);
    out.resize(n);
    for (size_t k = 0; k < n; ++k) {
        const P &a = path[(k + n - 1) % n], &b = path[(k + 1) % n], &c = path[(k + 2) % n];
        const double l = std::hypot(b.x - a.x, b.z - a.z);
        out[k] = {float(path[k].x), float(path[k].z), float((b.x - a.x) / l), float((b.z - a.z) / l),
                  float(std::hypot(b.x - path[k].x, b.z - path[k].z)), 0, 4.f, float(path[k].v)};
        const double ux = b.x - path[k].x, uz = b.z - path[k].z, vx = c.x - b.x, vz = c.z - b.z;
        bend[k] = std::atan2(ux * vz - uz * vx, ux * vx + uz * vz) / step;
    }
    for (size_t k = 0; k < n; ++k) {
        double turn = 0;
        for (size_t j = 0; j < 6; ++j) turn += bend[(k + n + j - 3) % n] / 6;
        LineNode &v = out[k];
        v.curve = float(std::fabs(turn));
        // Banking: rise from the inside of the turn to the outside, 1.5 m either way.
        const float side = turn > 0 ? 1.f : -1.f, nx = v.tz * side * 1.5f, nz = -v.tx * side * 1.5f;
        const double lift = std::clamp(double(mesh.ground_height(v.x + nx, v.z + nz) - mesh.ground_height(v.x - nx, v.z - nz)) / 3.0, -0.3, 0.7);
        const double grip = 9.81 * (1.0 + lift) / std::max(1.0 - lift, 0.35);
        v.speed = float(std::min({double(v.speed), 52.0, std::sqrt(grip / std::max(std::fabs(turn), 1e-5))}));
    }
    return true;
}

// Speeds a car can reach from the node before and slow down from in time for the node after.
void reachable_speeds(std::vector<LineNode> &line) {
    const size_t n = line.size();
    for (size_t k = 0; k < 2 * n; ++k) {
        const LineNode &a = line[k % n];
        LineNode &b = line[(k + 1) % n];
        b.speed = std::min(b.speed, std::sqrt(a.speed * a.speed + 2 * 3.5f * a.seg));
    }
    for (size_t k = 2 * n; k-- > 0;) {
        LineNode &a = line[k % n];
        const LineNode &b = line[(k + 1) % n];
        a.speed = std::min(a.speed, std::sqrt(b.speed * b.speed + 2 * 6.5f * a.seg));
    }
}

Bytes write_line(const std::vector<LineNode> &line, float &length, const char *recorded = nullptr) {
    const uint32_t n = uint32_t(line.size()), links = n + (recorded ? 2 : 1), first = 48 + links * 4;
    float peak = 0;
    length = 0;
    const float bend = recorded ? 1.f : 2.5f;  // the centre lines store 2.5x the turn rate, recorded laps the rate itself
    for (const auto &v : line) { length += v.seg; peak = std::max(peak, v.curve * bend); }
    Bytes out;
    for (uint32_t v : {0u, 48u, 60u}) add(out, v);
    for (float v : {length, length, length, peak}) add(out, v);
    add(out, uint16_t(0)); add(out, uint16_t(n));
    for (uint32_t v : {first, 0u, recorded ? first + n * 60 : 0u, links}) add(out, v);
    add(out, 32u);  // every pointer in the file, for the loader's fix-up pass
    if (recorded) add(out, 40u);
    for (uint32_t i = 0; i < n; ++i) add(out, first + i * 60 + 20);
    float run = 0;
    for (uint32_t i = 0; i < n; ++i) {
        const LineNode &v = line[i];
        for (float f : {v.x, v.z, v.tx, v.tz}) add(out, f);
        add(out, i << 16);
        add(out, first + (i + 1 < n ? i + 1 : 0) * 60);
        for (float f : {v.seg, run, v.speed, v.curve * bend, v.width, 0.f, 0.f}) add(out, f);  // 35.5556 on every retail centre line
        add(out, recorded ? 0u : 0x100u); add(out, 0u);
        run += v.seg;
    }
    if (recorded) {  // who drove it: list links, then the recording's header without its frames
        float time = 0;
        for (const auto &v : line) time += v.seg / v.speed;
        const size_t at = out.size() + 8;
        out.resize(at + 0x174, 0);
        const uint32_t head[] = {2, 2400, 153972};
        std::memcpy(out.data() + at, head, sizeof head);
        std::strncpy(reinterpret_cast<char *>(out.data() + at + 0x10), recorded, 31);
        put(out, at + 0x34, 80u);
        std::strcpy(reinterpret_cast<char *>(out.data() + at + 0x38), "NASCAR");
        put(out, at + 0x164, time);
        put(out, at + 0x168, uint32_t(time * 60));
        put(out, at + 0x16C, 20u);
        put(out, at + 0x170, uint32_t(time * 10));
    }
    return out;
}

// ---------------------------------------------------------------- archive (v6)
// ---------------------------------------------------------------- open ground for the arena events
struct OpenGround {
    static constexpr float kCell = 2.0f;
    float x0 = 0, z0 = 0;
    int nx = 0, nz = 0;
    std::vector<float> y, clear;  // ground height (NaN = none) and distance to the nearest obstacle, metres

    float at(float x, float z) const {
        const int i = int(std::floor((x - x0) / kCell)), k = int(std::floor((z - z0) / kCell));
        return i < 0 || k < 0 || i >= nx || k >= nz ? 0 : clear[size_t(k) * size_t(nx) + size_t(i)];
    }

    // Obstacles: no ground, slopes over 8 degrees, steps, walls, and anything drawn between 0.5 m and 4 m above the ground.
    void build(const GroundMesh &mesh, const std::vector<SolidRecord> &walls, const DecodedScene &scene, const float extent[4]) {
        x0 = extent[0]; z0 = extent[2];
        nx = int((extent[1] - x0) / kCell) + 1; nz = int((extent[3] - z0) / kCell) + 1;
        const size_t n = size_t(nx) * size_t(nz);
        y.assign(n, NAN);
        std::vector<char> blocked(n, 0);
        auto cells = [&](float ax, float bx, float az, float bz, auto &&fn) {
            const int i0 = std::max(0, int((ax - x0) / kCell)), i1 = std::min(nx - 1, int((bx - x0) / kCell));
            const int k0 = std::max(0, int((az - z0) / kCell)), k1 = std::min(nz - 1, int((bz - z0) / kCell));
            for (int k = k0; k <= k1; ++k) for (int i = i0; i <= i1; ++i) fn(size_t(k) * size_t(nx) + size_t(i), x0 + (float(i) + 0.5f) * kCell, z0 + (float(k) + 0.5f) * kCell);
        };
        for (const GroundTri &t : mesh.tris) {
            const auto [ax, bx] = std::minmax({t.v[0][0], t.v[1][0], t.v[2][0]});
            const auto [az, bz] = std::minmax({t.v[0][2], t.v[1][2], t.v[2][2]});
            const float len = std::sqrt(t.plane[0] * t.plane[0] + t.plane[1] * t.plane[1] + t.plane[2] * t.plane[2]);
            if (len <= 0 || std::abs(t.plane[1]) < 1e-6f) continue;
            const bool steep = std::abs(t.plane[1]) / len < 0.990f;
            cells(ax, bx, az, bz, [&](size_t c, float x, float z) {
                int side = 0;
                for (int j = 0; j < 3; ++j) {
                    const float *a = t.v[j], *b = t.v[(j + 1) % 3];
                    side += (b[0] - a[0]) * (z - a[2]) - (b[2] - a[2]) * (x - a[0]) >= 0 ? 1 : -1;
                }
                if (std::abs(side) != 3) return;
                const float h = -(t.plane[0] * x + t.plane[2] * z + t.plane[3]) / t.plane[1];
                if (std::isfinite(y[c]) && std::abs(y[c] - h) > 1) blocked[c] = 1;  // a bridge
                if (!std::isfinite(y[c]) || h > y[c]) y[c] = h;
                if (steep) blocked[c] = 1;
            });
        }
        for (const SolidRecord &s : walls) {
            const float r = s.kind == SolidRecord::Box ? std::hypot(s.half_extents[0], std::max(s.half_extents[1], s.half_extents[2])) : s.half_length + s.radius;
            // Sample the shape's own axes; walls are long and thin.
            const float hx = s.kind == SolidRecord::Box ? s.half_extents[0] : s.radius, hy = s.kind == SolidRecord::Box ? s.half_extents[1] : s.radius,
                        hz = s.kind == SolidRecord::Box ? s.half_extents[2] : s.half_length;
            if (!(r > 0) || r > 2000) continue;
            const int ux = std::max(1, int(hx)), uy = std::max(1, int(hy)), uz = std::max(1, int(hz));
            for (int a = -ux; a <= ux; ++a) for (int b = -uy; b <= uy; ++b) for (int c = -uz; c <= uz; ++c) {
                const float l[3] = {hx * float(a) / float(ux), hy * float(b) / float(uy), hz * float(c) / float(uz)};
                float p[3];
                for (int k = 0; k < 3; ++k) p[k] = s.centre[k] + s.rows[0][k] * l[0] + s.rows[1][k] * l[1] + s.rows[2][k] * l[2];
                cells(p[0], p[0], p[2], p[2], [&](size_t q, float, float) { blocked[q] = 1; });
            }
        }
        for (const DecodedModel &m : scene.unique_models)
            for (const DecodedPart &p : m.parts)
                for (size_t i = 0; i + 2 < p.indices.size(); i += 3) {
                    const float *v[3] = {p.vertices[p.indices[i]].pos, p.vertices[p.indices[i + 1]].pos, p.vertices[p.indices[i + 2]].pos};
                    float longest = 0;
                    for (int j = 0; j < 3; ++j) longest = std::max(longest, std::hypot(v[j][0] - v[(j + 1) % 3][0], v[j][2] - v[(j + 1) % 3][2]));
                    const auto [low, high] = std::minmax({v[0][1], v[1][1], v[2][1]});
                    if (longest > 40 && high - low > 12) continue;  // the sky dome
                    const int steps = std::clamp(int(longest / 1.5f) + 1, 1, 400);
                    for (int a = 0; a <= steps; ++a) for (int b = 0; a + b <= steps; ++b) {
                        const float u = float(a) / float(steps), w = float(b) / float(steps);
                        float q[3];
                        for (int k = 0; k < 3; ++k) q[k] = v[0][k] + (v[1][k] - v[0][k]) * u + (v[2][k] - v[0][k]) * w;
                        cells(q[0], q[0], q[2], q[2], [&](size_t c, float, float) { if (q[1] - y[c] > 0.5f && q[1] - y[c] < 4) blocked[c] = 1; });
                    }
                }
        clear.assign(n, 1e6f);
        for (int k = 0; k < nz; ++k) for (int i = 0; i < nx; ++i) {
            const size_t c = size_t(k) * size_t(nx) + size_t(i);
            const bool step = (i && std::abs(y[c] - y[c - 1]) > 0.5f) || (k && std::abs(y[c] - y[c - size_t(nx)]) > 0.5f);
            if (blocked[c] || step || !std::isfinite(y[c]) || !i || !k || i == nx - 1 || k == nz - 1) clear[c] = 0;
        }
        // Two sweeps of a 3x3 distance transform (never more than 8% long; scaled to stay on the safe side).
        auto relax = [&](int i, int k, int di, int dk, float d) {
            const int a = i + di, b = k + dk;
            if (a < 0 || b < 0 || a >= nx || b >= nz) return;
            float &c = clear[size_t(k) * size_t(nx) + size_t(i)];
            c = std::min(c, clear[size_t(b) * size_t(nx) + size_t(a)] + d);
        };
        constexpr float d1 = kCell * 0.92f, d2 = kCell * 1.4142f * 0.92f;
        for (int k = 0; k < nz; ++k) for (int i = 0; i < nx; ++i) { relax(i, k, -1, 0, d1); relax(i, k, 0, -1, d1); relax(i, k, -1, -1, d2); relax(i, k, 1, -1, d2); }
        for (int k = nz - 1; k >= 0; --k) for (int i = nx - 1; i >= 0; --i) { relax(i, k, 1, 0, d1); relax(i, k, 0, 1, d1); relax(i, k, 1, 1, d2); relax(i, k, -1, 1, d2); }
    }

    // The biggest circle up to `want` metres; of equally big ones, the nearest to (nearx, nearz). `inside`: only inside the lap.
    std::array<float, 3> circle(float want, float nearx, float nearz, const std::vector<LineNode> &lap, bool inside) const {
        std::array<float, 3> best{0, 0, 0};
        float away = 1e30f;
        for (int k = 0; k < nz; ++k) for (int i = 0; i < nx; ++i) {
            const float r = std::min(want, clear[size_t(k) * size_t(nx) + size_t(i)]);
            const float x = x0 + (float(i) + 0.5f) * kCell, z = z0 + (float(k) + 0.5f) * kCell, d = std::hypot(x - nearx, z - nearz);
            if (r < best[2] || (r == best[2] && d >= away)) continue;
            if (inside && !within(lap, x, z)) continue;
            best = {x, z, r};
            away = d;
        }
        return best;
    }
    static bool within(const std::vector<LineNode> &lap, float x, float z) {
        bool in = false;
        for (size_t i = 0, j = lap.size() - 1; i < lap.size(); j = i++)
            if ((lap[i].z > z) != (lap[j].z > z) && x < (lap[j].x - lap[i].x) * (z - lap[i].z) / (lap[j].z - lap[i].z) + lap[i].x) in = !in;
        return in;
    }
};

struct RoverField { float x = 0, z = 0, ax = 1, az = 0, length = 0, width = 0; };  // (ax, az): along the field
RoverField rover_field(const OpenGround &g, float nearx, float nearz) {
    static constexpr float kSizes[][2] = {{154, 44}, {130, 40}, {110, 36}, {90, 32}};
    for (const auto &[length, width] : kSizes) {
        RoverField best;
        float away = 1e30f;
        for (float z = g.z0; z < g.z0 + float(g.nz) * g.kCell; z += 6) for (float x = g.x0; x < g.x0 + float(g.nx) * g.kCell; x += 6) {
            const float d = std::hypot(x - nearx, z - nearz);
            if (d >= away || g.at(x, z) < width / 2) continue;
            for (int a = 0; a < 12; ++a) {
                const float ax = std::cos(float(a) * 0.2617994f), az = std::sin(float(a) * 0.2617994f);
                bool ok = true;
                for (float s = -length / 2; ok && s <= length / 2; s += 4) ok = g.at(x + ax * s, z + az * s) >= std::min(width / 2, length / 2 - std::abs(s) + 6);
                if (!ok) continue;
                best = {x, z, ax, az, length, width};
                away = d;
                break;
            }
        }
        if (best.length > 0) return best;
    }
    return {};
}

struct OutMember { std::string name, fourcc; uint32_t version; Bytes data; bool streamed = false; };

bool write_archive(std::vector<OutMember> members, Bytes &out, std::string &error) {
    std::set<std::string> names;
    for (const auto &m : members)
        if (m.name.size() > 31 || !names.insert(lower(m.name)).second) { error = "bad or repeated member name " + m.name; return false; }
    std::stable_partition(members.begin(), members.end(), [](const OutMember &m) { return !m.streamed; });
    constexpr uint32_t dir = 0x80;
    uint32_t cur = (dir + uint32_t(members.size()) * 0x44 + 0x7F) & ~0x7Fu, first_streamed = 0;
    std::vector<uint32_t> at;
    for (const auto &m : members) {
        cur = m.streamed ? (cur + 0x7FF) & ~0x7FFu : (cur + 0x7F) & ~0x7Fu;
        if (m.streamed && !first_streamed) first_streamed = cur - dir;
        at.push_back(cur);
        cur += (uint32_t(m.data.size()) + 0x80) & ~0x7Fu;
    }
    out.assign(cur, 0);
    std::memcpy(out.data(), "0TSR", 4);
    const uint32_t head[] = {0x28, 6, cur, 1089734006, dir, uint32_t(members.size()), first_streamed ? first_streamed : cur - dir, 0};
    std::memcpy(out.data() + 4, head, sizeof head);
    put(out, 0x24, archive_crc32(out.data(), 0x24));
    for (size_t i = 0; i < members.size(); ++i) {
        const OutMember &m = members[i];
        const size_t row = dir + i * 0x44;
        std::memcpy(out.data() + row, m.name.data(), m.name.size());
        for (int k = 0; k < 4; ++k) out[row + 0x20 + size_t(k)] = uint8_t(m.fourcc[size_t(3 - k)]);
        put(out, row + 0x24, m.version);
        put(out, row + 0x28, uint32_t(m.data.size()));
        put(out, row + 0x2C, at[i] - dir);
        put(out, row + 0x30, archive_crc32(m.data.data(), m.data.size()));
        std::copy(m.data.begin(), m.data.end(), out.begin() + at[i]);
    }
    return true;
}

}  // namespace

// ---------------------------------------------------------------- public
bool read_source_archive(View d, std::vector<SourceMember> &out, std::string &error) {
    out.clear();
    if (d.size() < 0x18 || std::memcmp(d.data(), "0TSR", 4) != 0 || get<uint32_t>(d, 4) != 2) { error = "not a NASCAR track archive"; return false; }
    const uint32_t count = get<uint32_t>(d, 20);
    const size_t dir_end = 0x18 + size_t(count) * 0x38;
    if (dir_end > d.size()) { error = "archive directory truncated"; return false; }
    static constexpr uint8_t kTag[4] = {'!', 'I', 'G', 'M'};
    auto next_tag = [&](size_t from) { return size_t(std::search(d.begin() + from, d.end(), kTag, kTag + 4) - d.begin()); };
    size_t cur = next_tag(dir_end);
    for (uint32_t i = 0; i < count; ++i) {
        const size_t e = 0x18 + size_t(i) * 0x38;
        SourceMember m;
        m.name = cstr(d, e, 36);
        for (int k = 3; k >= 0; --k) m.fourcc.push_back(char(d[e + 0x24 + size_t(k)]));
        m.version = get<uint32_t>(d, e + 0x28);
        const size_t size = get<uint32_t>(d, e + 0x2C), at = cur + 4;
        if (at + size > d.size()) { error = "archive member truncated: " + m.name; return false; }
        m.data = d.subspan(at, size);
        out.push_back(m);
        if (i + 1 < count) cur = next_tag(at + size);
    }
    return true;
}

std::vector<SourceTrackName> source_track_names(View table) {
    Sections secs;
    std::string err;
    std::vector<SourceTrackName> out;
    if (!parse_key_value_table(table.data(), table.size(), secs, err)) return out;
    for (const auto &s : secs) {
        SourceTrackName n;
        n.slug = s.name;
        std::string up = s.name;
        for (char &c : up) c = char(std::toupper(static_cast<unsigned char>(c)));
        n.disc_stem = up.size() <= 8 ? up : up.substr(0, 6) + "_1";
        n.mod_stem = "N";
        for (char c : up) if (c != '_' && n.mod_stem.size() < 8) n.mod_stem.push_back(c);
        if (auto *v = s.find("name")) n.name = *v;
        if (auto *v = s.find("longname")) n.longname = *v;
        out.push_back(std::move(n));
    }
    return out;
}

bool convert_source_track(const TrackConvertInput &in, Bytes &trk_out, TrackConvertReport &rep, std::string &error) {
    rep = {};
    if (!in.donor) { error = "missing donor track"; return false; }
    std::vector<SourceMember> src;
    if (!read_source_archive(in.source, src, error)) return false;
    auto find = [&](std::string_view name) -> const SourceMember * {
        for (const auto &m : src) if (lower(m.name) == name) return &m;
        return nullptr;
    };
    std::vector<OutMember> out;
    auto donor = [&](const char *name) {
        const ArchiveEntry *e = in.donor->find(name);
        if (!e) { error = std::string("donor track has no ") + name; return false; }
        const uint8_t *p = in.donor->member_ptr(*e);
        out.push_back({e->name, e->fourcc, e->version, Bytes(p, p + e->size)});
        return true;
    };
    auto donor_table = [&](const char *name, Sections &secs) {
        const ArchiveEntry *e = in.donor->find(name);
        if (e && parse_key_value_table(in.donor->member_ptr(*e), e->size, secs, error)) return true;
        error = std::string("donor track has no ") + name;
        return false;
    };
    const SourceMember *ground = find("track.bsc"), *walls = find("track.sol"), *scene = find("track.grf"), *line = find("track.ild"),
                       *info = find("track.val");
    if (!ground || !walls || !scene || !line || !info) { error = "the source track is missing a required file"; return false; }

    // Textures.
    std::set<std::string> have;
    for (const auto &m : src) {
        if (m.fourcc != "TEX " && m.fourcc != "SETU") continue;
        OutMember o{m.name, m.fourcc, m.version, {}};
        if (m.fourcc == "TEX ") {
            if (!upgrade_texture(m.data, o.data)) { error = "unreadable texture " + m.name; return false; }
            o.version = 10;
            have.insert(lower(m.name));
            ++rep.textures;
        } else o.data.assign(m.data.begin(), m.data.end());
        out.push_back(std::move(o));
    }
    for (const char *setup : {"modifiedac.gar", "modifiedc.gar", "ai.gar"}) if (!find(setup) && !donor(setup)) return false;
    std::set<std::string> blank, borrowed;
    const std::function<std::string(const std::string &)> texture = [&](const std::string &name) -> std::string {
        if (name.empty() || have.count(lower(name))) return name;
        Bytes t;
        if (name[0] != '#' && in.find_texture)
            if (View v = in.find_texture(name); !v.empty() && upgrade_texture(v, t)) {
                out.push_back({name, "TEX ", 10, std::move(t)});
                have.insert(lower(name));
                borrowed.insert(name);
                ++rep.textures;
                return name;
            }
        blank.insert(name);  // "#pitN" = team board the source game fills in per career; drawn plain
        return {};
    };

    // Ground first: it decides whether the track must be moved to sit inside the game's +-1000 m car grid.
    std::vector<SourceTri> tris;
    if (!read_ground(ground->data, tris, error)) return false;
    double box[4] = {1e30, -1e30, 1e30, -1e30};
    for (const auto &t : tris)
        for (const auto &v : t.v) if (t.flat) { box[0] = std::min(box[0], v[0]); box[1] = std::max(box[1], v[0]); box[2] = std::min(box[2], v[1]); box[3] = std::max(box[3], v[1]); }
    Shift shift;
    if (box[0] < -990 || box[1] > 990 || box[2] < -990 || box[3] > 990)
        shift = {-float(std::round((box[0] + box[1]) / 2)), -float(std::round((box[2] + box[3]) / 2))};
    rep.shift[0] = shift.x; rep.shift[1] = shift.z;
    for (int k = 0; k < 4; ++k) rep.extent[k] = float(box[k]) + (k < 2 ? shift.x : shift.z);
    rep.ground_triangles = uint32_t(tris.size());
    out.push_back({"track.bsc", "SCOL", 4, write_ground(tris, shift)});
    GroundMesh mesh;
    if (!parse_ground_mesh(out.back().data.data(), out.back().data.size(), mesh, error)) return false;
    mesh.build_lookup();
    auto height = [&](float x, float z) { return mesh.ground_height(x, z); };

    OutMember sol{"track.sol", "SOBL", 3, {}};
    if (!write_walls(walls->data, shift, sol.data, rep, error)) return false;
    out.push_back(std::move(sol));

    std::vector<LineNode> nodes;
    if (!read_line(line->data, nodes, error)) return false;
    for (auto &n : nodes) { n.x += shift.x; n.z += shift.z; }
    rep.line_nodes = uint32_t(nodes.size());
    const auto back = reversed(nodes);
    for (const char *n : {"track.ild", "oval.ild", "fig8.ild"}) out.push_back({n, "ILIN", 27, write_line(nodes, rep.lap_length)});
    float unused = 0;
    for (const char *n : {"bw.ild", "bw_oval.ild", "bw_fig8.ild"}) out.push_back({n, "ILIN", 27, write_line(back, unused)});
    // The game looks for "<kind>oval_<track>.ili" in the track's own archive; "sc_" is its school bus line.
    std::vector<LineNode> lap;
    if (!read_recorded_lap(in.recorded_lap, shift, nodes, mesh, lap, error)) return false;
    auto lap_back = reversed(lap);
    reachable_speeds(lap);
    reachable_speeds(lap_back);
    for (const auto &v : lap) rep.race_line_lap += v.seg / v.speed;
    const auto [slow, fast] = std::minmax_element(lap.begin(), lap.end(), [](const LineNode &a, const LineNode &b) { return a.speed < b.speed; });
    rep.race_line_speed[0] = slow->speed; rep.race_line_speed[1] = fast->speed;
    const std::string stem = lower(in.name.mod_stem);
    for (const char *n : {"oval_", "sc_oval_", "fig8_"}) out.push_back({n + stem + ".ili", "ILIN", 27, write_line(lap, rep.race_line_length, stem.c_str())});
    for (const char *n : {"bw_oval_", "bw_sc_oval_", "bw_fig8_"}) out.push_back({n + stem + ".ili", "ILIN", 27, write_line(lap_back, unused, stem.c_str())});

    OutMember graf{"track.grf", "GRAF", 18, {}};
    if (!SceneWriter(scene->data, shift, texture, rep).run(graf.data, error)) return false;
    out.push_back(std::move(graf));
    rep.blank_textures.assign(blank.begin(), blank.end());
    rep.borrowed_textures.assign(borrowed.begin(), borrowed.end());

    for (const char *n : {"track.bpp", "track.bsp", "track.obt"}) if (!donor(n)) return false;

    // Tables.
    Sections facts;
    if (!parse_key_value_table(info->data.data(), info->data.size(), facts, error)) return false;
    const std::string *oval = value(facts, "Physics", "is_oval");
    rep.oval = !oval || lower(*oval) != "no";
    rep.dirt = find("dirtc.gar") != nullptr;
    const LineNode &s0 = nodes[0];
    const float start_y = height(s0.x, s0.z);
    auto table = [&](const char *name, const Sections &secs, size_t roots, bool streamed = false) {
        out.push_back({name, "VALT", 11, write_table(secs, uint32_t(roots)), streamed});
    };
    // Looks along the direction of travel from `behind` metres before the start line.
    auto start_frame = [&](float behind, float up) {
        const float x = s0.x - s0.tx * behind, z = s0.z - s0.tz * behind;
        return std::array<float, 12>{s0.tz, 0, -s0.tx, 0, 1, 0, s0.tx, 0, s0.tz, x, start_y + up, z};
    };
    {
        Sections t;
        if (!donor_table("track.val", t)) return false;
        for (auto &s : t) {
            if (s.name == "Info") set_value(s, "house_car_frame64", encode_frame64(start_frame(0, 0.6f)));
            if (s.name == "AI") for (const char *k : {"max_lookahead", "min_lookahead"}) if (auto *v = value(facts, "AI", k)) set_value(s, k, *v);
            if (s.name == "Physics") {
                set_value(s, "dirt_track", rep.dirt ? "yes" : "no");
                const auto *type = value(facts, "Physics", "track_type");
                if (!type) type = value(facts, "AI", "track_type");
                set_value(s, "track_type", type ? *type : rep.oval ? "Short Course" : "Road Course");
            }
        }
        table("track.val", t, t.size());
    }
    {
        Sections t;
        if (!donor_table("intrlude.val", t)) return false;
        const auto f = start_frame(13.1f, 3.0f);
        char origin[96], dir[64];
        std::snprintf(origin, sizeof origin, "%.2f, %.2f, %.2f", f[9], f[10], f[11]);
        std::snprintf(dir, sizeof dir, "-0.06, %.2f, 0.00", std::atan2(s0.tx, s0.tz));
        for (auto &s : t) if (auto *type = s.find("type"); type && *type == "camera") { set_value(s, "origin", origin); set_value(s, "dir", dir); }
        table("intrlude.val", t, 1);
    }
    std::string ewob = encode_frame64(start_frame(30, 9));
    {
        // Trackside cameras: the source game keys them by distance along the line, this one by a sphere on the line.
        Sections cams, t, spheres, views;
        if (auto *c2 = find("camera2.val"); !c2 || !parse_key_value_table(c2->data.data(), c2->data.size(), cams, error)) { error = "no trackside cameras"; return false; }
        if (!donor_table("camera3.val", t)) return false;
        KeyValueSection arena, race, view;
        for (const auto &s : t) {
            if (s.name == "region_sphere") {
                bool races = false;
                for (const auto &kv : s.pairs) races |= kv.second == "normal_race";
                KeyValueSection &slot = races ? race : arena;
                if (slot.name.empty()) slot = s;
            } else if (s.name == "cam" && view.name.empty()) view = s;
        }
        if (arena.name.empty() || race.name.empty() || view.name.empty()) { error = "donor camera table changed"; return false; }
        set_value(arena, "location_x", fmt("%.3f", s0.x)); set_value(arena, "location_y", fmt("%.3f", start_y)); set_value(arena, "location_z", fmt("%.3f", s0.z));
        spheres.push_back(arena);
        views.push_back(view);
        std::vector<const KeyValueSection *> sorted;
        for (const auto &s : cams) if (s.name == "origin" && number(s.find("group"), -1) == 2) sorted.push_back(&s);
        for (const KeyValueSection *o : sorted) {
            const KeyValueSection *cam = nullptr;
            for (const auto &c : cams) if (c.name == "cam" && number(c.find("origin"), -1) == number(o->find("index"), -2)) { cam = &c; break; }
            if (!cam) continue;
            const double at = number(o->find("long"), 0);
            double run = 0;
            size_t k = 0;
            while (k + 1 < nodes.size() && run + nodes[k].seg < at) run += nodes[k++].seg;
            const float along = float(at - run), px = nodes[k].x + nodes[k].tx * along, pz = nodes[k].z + nodes[k].tz * along;
            KeyValueSection sp = race, v = view;
            set_value(sp, "camera0", std::to_string(views.size()));
            set_value(sp, "location_x", fmt("%.3f", px)); set_value(sp, "location_y", fmt("%.3f", height(px, pz))); set_value(sp, "location_z", fmt("%.3f", pz));
            for (const char *key : {"ex_1", "ex_2", "ex_3", "new_fov", "type", "y"}) if (auto *q = cam->find(key)) set_value(v, key, *q);
            set_value(v, "x", fmt("%.1f", number(cam->find("x"), 0) + shift.x));
            set_value(v, "z", fmt("%.1f", number(cam->find("z"), 0) + shift.z));
            spheres.push_back(sp);
            views.push_back(v);
        }
        const auto f = start_frame(30, 9);
        Sections named;
        static constexpr const char *kKeys[12] = {"basis_x_x", "basis_x_y", "basis_x_z", "basis_y_x", "basis_y_y", "basis_y_z",
                                                  "basis_z_x", "basis_z_y", "basis_z_z", "location_x", "location_y", "location_z"};
        for (auto s : t) if (s.name == "namedcam") { for (int k = 0; k < 12; ++k) set_value(s, kKeys[k], fmt("%.3f", f[size_t(k)])); named.push_back(s); }
        Sections all = spheres;
        all.insert(all.end(), views.begin(), views.end());
        all.insert(all.end(), named.begin(), named.end());
        table("camera3.val", all, all.size());
        for (auto &c : cams) if (c.name == "cam") {
            set_value(c, "x", fmt("%.1f", number(c.find("x"), 0) + shift.x));
            set_value(c, "z", fmt("%.1f", number(c.find("z"), 0) + shift.z));
        }
        table("camera2.val", cams, cams.size());
    }
    {
        // Event layouts: no props, the start camera, and the donor's gauntlet blockade (distances along the line).
        Sections d, t{{"objects", "", {{"@ewob_cam", "$0000$ewob_cam"}}}}, gauntlet, loose;
        if (!donor_table("c_normal_race.va0", d)) return false;
        const KeyValueSection cam{"$0000$ewob_cam", "", {{"frame64", ewob}}};
        gauntlet = t;
        for (const auto &s : d) {
            if (s.name == "blockades") gauntlet.push_back(s);
            else if (s.name.ends_with("$blockade") || s.name.ends_with("$way") || s.name.ends_with("$waypoint")) loose.push_back(s);
        }
        const size_t roots = gauntlet.size();
        gauntlet.push_back(cam);
        gauntlet.insert(gauntlet.end(), loose.begin(), loose.end());
        table("c_normal_race.va0", gauntlet, roots, true);
        // Battle: eight respawn points spread round the lap, facing the direction of travel.
        Sections battle{{"respawn", "", {}}, t[0]}, points;
        for (int i = 0; i < 8; ++i) {
            const LineNode &n = nodes[nodes.size() * size_t(i) / 8];
            const std::string letter(1, char('a' + i)), key = "$000" + std::to_string(i + 1) + "$" + letter;
            battle[0].pairs.emplace_back("@" + letter, key);
            points.push_back({key, "", {{"dir", pair_text(n.tx, n.tz)}, {"pt", pair_text(n.x, n.z)}}});
        }
        battle.push_back(cam);
        battle.insert(battle.end(), points.begin(), points.end());
        table("c_battle.va0", battle, 2, true);
    }
    // Arena events, on the track's own open ground. A track without enough of it does not list the event.
    std::vector<std::array<std::string, 2>> arena_events;  // type, "key=value;..." for the event list
    {
        const auto member = [&](std::string_view name) -> const Bytes & { return std::find_if(out.begin(), out.end(), [&](const OutMember &m) { return m.name == name; })->data; };
        std::vector<SolidRecord> solids;
        DecodedScene drawn;
        const Bytes &sol_data = member("track.sol"), &graf_data = member("track.grf");
        if (!parse_solids(sol_data.data(), sol_data.size(), solids, error) || !parse_scene_graph(graf_data.data(), graf_data.size(), drawn, error)) return false;
        OpenGround open;
        open.build(mesh, solids, drawn, rep.extent);
        const KeyValueSection cam{"$0000$ewob_cam", "", {{"frame64", ewob}}}, objects{"objects", "", {{"@ewob_cam", "$0000$ewob_cam"}}};
        auto ring = [&](const char *name, float x, float z, float r, int corners) {
            KeyValueSection s{name, "", {}};
            for (int i = 0; i < corners; ++i) {
                const float a = -6.2831853f * float(i) / float(corners);
                s.pairs.emplace_back("bound" + std::to_string(i), pair_text(x + r * std::cos(a), z + r * std::sin(a)));
            }
            s.pairs.emplace_back("winding_ok", "yes");
            return s;
        };
        // The disc fences its arenas with "wall" props, 5.1 m pieces laid end to end along their own x axis.
        auto fence = [&](const std::vector<std::array<float, 2>> &corners, Sections roots, const char *name) {
            const size_t count = roots.size() + 1;
            KeyValueSection list = objects;
            Sections pieces;
            for (size_t i = 0; i < corners.size(); ++i) {
                const auto &a = corners[i], &b = corners[(i + 1) % corners.size()];
                const float length = std::hypot(b[0] - a[0], b[1] - a[1]);
                const int n = std::max(1, int(std::lround(length / 5.1f)));
                for (int k = 0; k < n; ++k) {
                    const auto at = [&](float t) { const float px = a[0] + (b[0] - a[0]) * t, pz = a[1] + (b[1] - a[1]) * t; return std::array<float, 3>{px, height(px, pz), pz}; };
                    const auto p0 = at(float(k) / float(n)), p1 = at(float(k + 1) / float(n));
                    float dx[3] = {p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]};
                    const float l = std::sqrt(dx[0] * dx[0] + dx[1] * dx[1] + dx[2] * dx[2]), flat = std::hypot(dx[0], dx[2]) / l;
                    for (float &v : dx) v /= l;
                    const float up[3] = {-dx[1] * dx[0] / flat, flat, -dx[1] * dx[2] / flat};
                    char id[32];
                    std::snprintf(id, sizeof id, "$%04zu$object", pieces.size() + 1);
                    list.pairs.emplace_back("@object", id);
                    pieces.push_back({id, "", {{"dyno", "wall"}, {"unfloat_frame64", encode_frame64({dx[0], dx[1], dx[2], up[0], up[1], up[2],
                        dx[1] * up[2] - dx[2] * up[1], dx[2] * up[0] - dx[0] * up[2], dx[0] * up[1] - dx[1] * up[0],
                        (p0[0] + p1[0]) / 2, (p0[1] + p1[1]) / 2, (p0[2] + p1[2]) / 2})}}});
                }
            }
            roots.push_back(list);
            roots.push_back(cam);
            roots.insert(roots.end(), pieces.begin(), pieces.end());
            table(name, roots, count, true);
        };
        auto c = open.circle(50, s0.x, s0.z, nodes, true);
        if (c[2] < 23) if (const auto anywhere = open.circle(50, s0.x, s0.z, nodes, false); anywhere[2] > c[2] + 4) c = anywhere;
        const auto [x, z, r] = c;
        std::copy(c.begin(), c.end(), rep.arena);
        if (r >= 23) {
            std::vector<std::array<float, 2>> round;
            const int sides = int((r - 2) * 6.2831853f / 5.1f);
            for (int i = 0; i < sides; ++i) round.push_back({x + (r - 2) * std::cos(6.2831853f * float(i) / float(sides)), z + (r - 2) * std::sin(6.2831853f * float(i) / float(sides))});
            for (const char *kind : {"kill_derby", "kill_push"}) {
                fence(round, {ring("bound", x, z, r - 8, 16), ring("ringout", x, z, r, 16)}, (std::string("c_") + kind + ".va0").c_str());
                arena_events.push_back({kind, "arena_place_a=" + pair_text(x - r + 10, z) + ";arena_place_b=" + pair_text(x + r - 10, z) + ";max_cars=14;rounds=1"});
            }
            const float pen = std::min(24.0f, r - 11);
            table("c_wrangle.va0", {ring("bound", x, z, pen, 12)}, 1, true);
            arena_events.push_back({"wrangle", "gizmo_start=" + pair_text(x + pen * 0.4f, z) + ";max_cars=2;rounds=1;wrangler_start=" + pair_text(x - pen - 6, z)});
        }
        if (const RoverField f = rover_field(open, s0.x, s0.z); f.length > 0) {
            rep.rover[0] = f.length; rep.rover[1] = f.width;
            auto box = [&](const char *name, float a0, float a1, float half) {
                KeyValueSection s{name, "", {}};
                const float at[4][2] = {{a0, half}, {a0, -half}, {a1, -half}, {a1, half}};
                for (int i = 0; i < 4; ++i) s.pairs.emplace_back("bound" + std::to_string(i), pair_text(f.x + f.ax * at[i][0] - f.az * at[i][1], f.z + f.az * at[i][0] + f.ax * at[i][1]));
                return s;
            };
            const float end = f.length / 2 - 2, zone = f.length * 0.16f, half = f.width / 2 - 2;
            std::vector<std::array<float, 2>> edge;
            for (const auto &[u, v] : {std::array{-end - 1, half + 1}, std::array{end + 1, half + 1}, std::array{end + 1, -half - 1}, std::array{-end - 1, -half - 1}})
                edge.push_back({f.x + f.ax * u - f.az * v, f.z + f.az * u + f.ax * v});
            fence(edge, {box("away_endzone", end - zone, end, half), box("home_endzone", zone - end, -end, half), box("play_area", -end - 2, end + 2, half + 2)}, "c_red_rover.va0");
            arena_events.push_back({"red_rover", "arena_place_a=" + pair_text(f.x - f.ax * end, f.z - f.az * end) + ";arena_place_b=" + pair_text(f.x + f.ax * end, f.z + f.az * end) + ";max_cars=14;rounds=1"});
        }
        // Capture points either side of the start line, so each flag means turning round.
        KeyValueSection points{"points", "", {}};
        const float reach = std::min(rep.lap_length * 0.4f, 320.0f);
        for (int i = 0; i < 8; ++i) {
            const float along = reach * (0.35f + 0.65f * float((i * 5) % 8) / 7) * (i & 1 ? -1.0f : 1.0f);
            float run = along < 0 ? rep.lap_length + along : along;
            size_t k = 0;
            while (k + 1 < nodes.size() && run > nodes[k].seg) run -= nodes[k++].seg;
            points.pairs.emplace_back("bound" + std::to_string(i), pair_text(nodes[k].x + nodes[k].tx * run, nodes[k].z + nodes[k].tz * run));
        }
        table("c_capture.va0", {points, objects, cam}, 2, true);
        arena_events.push_back({"capture", "max_cars=2;start_point=" + pair_text(s0.x, s0.z)});
        table("c_detention.va0", {objects, cam}, 1, true);
        arena_events.push_back({"detention", "damage_factor=3.50;laps=60;max_cars=11"});
    }
    {
        // The track's own event list, in the shape of the disc's <track>_eves.val: the game lists the track from it and
        // loads it when the track is picked (src/mod_tracks.cpp). "track_info" is for the menus.
        const std::string *place = value(facts, "Info", "Location");
        const int race_laps = std::clamp(int(std::lround(5000 / std::max(rep.lap_length, 1.f))), 2, 10);
        const std::string laps = std::to_string(race_laps);
        struct Contest { const char *type, *cars; std::string laps; const char *easy_f, *easy_r, *medium_f, *medium_r, *hard_f, *hard_r; };
        // Driver tuning (speed and skill per difficulty): the disc's own values for the same events.
        const Contest contests[] = {
            {"normal_race", "14", laps, "-0.05", "-0.05", "-0.05", "-0.05", "0", "0"},
            {"suicide_race", "14", laps, "0.00", "0", "-0.01", "0", "0.00", "0"},
            {"stop_and_go_race", "14", laps, "-0.05", "0.00", "-0.05", "0.00", "-0.01", "-0.01"},
            {"school_bus", "7", laps, "-0.10", "0.10", "-0.10", "0.05", "-0.05", "0.05"},
            {"trailer_race", "7", laps, "-0.20", "0.10", "-0.17", "0.10", "-0.17", "0.05"},
            {"chain_race", "6", laps, "-0.20", "0.10", "-0.15", "0.10", "-0.17", "0.05"},
            {"last_man_race", "10", "40", "0", "0.00", "-0.01", "0.00", "-0.01", "-0.01"},
            {"fwd_bwd_race", "14", laps, "0", "0", "0", "0", "0", "0"},
            {"gauntlet", "14", std::to_string(std::min(race_laps, 5)), "-0.10", "0", "-0.10", "0", "0", "0"},
        };
        KeyValueSection eve{"eve", "", {}};
        Sections events;
        for (const Contest &c : contests) {
            char id[32];
            std::snprintf(id, sizeof id, "$%04zu$contest", events.size());
            eve.pairs.emplace_back("@contest", id);
            events.push_back({id, "", {{"easy_sfd", c.easy_f}, {"easy_srd", c.easy_r}, {"event_type", c.type},
                                       {"external_table", "c_normal_race"}, {"hard_sfd", c.hard_f}, {"hard_srd", c.hard_r},
                                       {"laps", c.laps}, {"max_cars", c.cars}, {"medium_sfd", c.medium_f}, {"medium_srd", c.medium_r}}});
        }
        char battle_id[32];
        std::snprintf(battle_id, sizeof battle_id, "$%04zu$contest", events.size());
        eve.pairs.emplace_back("@contest", battle_id);
        events.push_back({battle_id, "", {{"event_type", "battle"}, {"max_cars", "2"}}});
        for (const auto &[type, facts_text] : arena_events) {
            char id[32];
            std::snprintf(id, sizeof id, "$%04zu$contest", events.size());
            eve.pairs.emplace_back("@contest", id);
            KeyValueSection s{id, "", {{"event_type", type}}};
            for (size_t at = 0; at < facts_text.size();) {
                const size_t end = std::min(facts_text.find(';', at), facts_text.size()), eq = facts_text.find('=', at);
                s.pairs.emplace_back(facts_text.substr(at, eq - at), facts_text.substr(eq + 1, end - eq - 1));
                at = end + 1;
            }
            std::sort(s.pairs.begin(), s.pairs.end());
            events.push_back(s);
        }
        for (const auto &kv : std::initializer_list<std::pair<const char *, std::string>>{
                 {"date", "12/31"}, {"easy_skill_range", ".25"}, {"easy_speed_factor", ".75"}, {"hard_skill_range", ".10"},
                 {"hard_speed_factor", "1.00"}, {"league", "dirt"}, {"medium_skill_range", ".20"}, {"medium_speed_factor", ".85"},
                 {"name", in.name.name + " (NASCAR)"}, {"time", rep.night ? "21:00" : "12:00"}, {"track", in.name.mod_stem}})
            eve.pairs.emplace_back(kv.first, kv.second);
        KeyValueSection multi = eve;
        multi.pairs.insert(multi.pairs.end() - 3, {"mode", "multi"});
        Sections all{eve, multi,
                     {"track_info", "", {{"length", fmt("%.0f", rep.lap_length)}, {"layout", rep.oval ? "oval" : "road course"},
                                         {"location", place ? *place : ""}, {"longname", in.name.longname}, {"name", in.name.name},
                                         {"surface", rep.dirt ? "dirt" : "asphalt"}}}};
        all.insert(all.end(), events.begin(), events.end());
        table("mod_track.val", all, 3);
    }
    return write_archive(std::move(out), trk_out, error);
}

Bytes encode_png_rgb(uint32_t w, uint32_t h, View rgb) {
    Bytes raw;
    for (uint32_t y = 0; y < h; ++y) {
        raw.push_back(0);
        append(raw, rgb.subspan(size_t(y) * w * 3, size_t(w) * 3));
    }
    auto be32 = [](Bytes &o, uint32_t v) { for (int k = 24; k >= 0; k -= 8) o.push_back(uint8_t(v >> k)); };
    Bytes out{137, 80, 78, 71, 13, 10, 26, 10};
    auto chunk = [&](const char *type, const Bytes &body) {
        be32(out, uint32_t(body.size()));
        const size_t at = out.size();
        out.insert(out.end(), type, type + 4);
        append(out, body);
        uint32_t c = ~0u;
        for (size_t i = at; i < out.size(); ++i) { c ^= out[i]; for (int k = 0; k < 8; ++k) c = c >> 1 ^ (c & 1 ? 0xEDB88320u : 0); }
        be32(out, ~c);
    };
    Bytes ihdr, z{0x78, 0x01};
    be32(ihdr, w); be32(ihdr, h);
    for (uint8_t v : {8, 2, 0, 0, 0}) ihdr.push_back(v);
    uint32_t a = 1, b = 0;
    for (uint8_t v : raw) { a = (a + v) % 65521; b = (b + a) % 65521; }
    for (size_t at = 0; at < raw.size(); at += 65535) {
        const uint16_t n = uint16_t(std::min<size_t>(65535, raw.size() - at));
        z.push_back(at + n == raw.size());
        add(z, n); add(z, uint16_t(~n));
        append(z, View(raw).subspan(at, n));
    }
    be32(z, b << 16 | a);
    chunk("IHDR", ihdr); chunk("IDAT", z); chunk("IEND", {});
    return out;
}

Bytes menu_picture_png(View d) {
    constexpr uint32_t w = 512, first = 132, h = 512 - first;  // the top band is a loading hint, not picture
    if (d.size() < 64 + 1024 + size_t(w) * 512 || get<uint32_t>(d, 0) != w || get<uint32_t>(d, 4) != 512) return {};
    Bytes rgb;
    for (size_t i = 0; i < size_t(w) * h; ++i) append(rgb, d.subspan(64 + d[64 + 1024 + size_t(first) * w + i] * size_t(4), 3));
    return encode_png_rgb(w, h, rgb);
}

}  // namespace eod::cooker
