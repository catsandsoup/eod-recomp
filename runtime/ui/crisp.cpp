// crisp.cpp - see crisp.h.
#include "crisp.h"

#include "../../third_party/imgui/imgui_internal.h"
#include "../core/host_file.h"
#include "menu_pictures.h"
#include "overlay.h"
#include "track_film.h"
#include "ui_preview.h"

#include <algorithm>
#include <chrono>
#include <climits>
#include <cmath>
#include <condition_variable>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <fstream>
#include <future>
#include <map>
#include <memory>
#include <mutex>
#include <span>
#include <thread>

#if defined(__ARM_NEON) || defined(__aarch64__)
#include <arm_neon.h>  // before stb_image, which would include it inside a namespace
#elif defined(__SSE2__) || defined(_M_X64)
#include <emmintrin.h>
#endif
#include "../../third_party/stb/stb_image_local.h"

namespace crisp {
namespace {
namespace tt {
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#include "../../third_party/imgui/imstb_truetype.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
}  // namespace tt

// ---- letters -----------------------------------------------------------------------------------
struct FaceFile {
    std::string path;
    int index = 0;
    std::vector<uint8_t> bytes;
    float ascent = 0.8f, descent = 0.2f;  // of the em
    tt::stbtt_fontinfo info{};
    bool kerns = false;
    float per_em = 0;
    std::map<uint32_t, float> pairs;  // gap change between two letters, of the em
};

uint32_t be32(const uint8_t *p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; }
int be16(const uint8_t *p) { return int16_t(uint16_t(p[0] << 8 | p[1])); }

bool read_metrics(FaceFile &f) {
    const auto &b = f.bytes;
    if (b.size() < 64) return false;
    size_t at = 0;
    if (std::memcmp(b.data(), "ttcf", 4) == 0) {
        if (16 + size_t(f.index) * 4 > b.size()) return false;
        at = be32(&b[12 + size_t(f.index) * 4]);
    }
    if (at + 12 > b.size()) return false;
    const int tables = be16(&b[at + 4]);
    size_t head = 0, hhea = 0;
    for (int i = 0; i < tables; ++i) {
        const size_t e = at + 12 + size_t(i) * 16;
        if (e + 16 > b.size()) return false;
        if (std::memcmp(&b[e], "head", 4) == 0) head = be32(&b[e + 8]);
        if (std::memcmp(&b[e], "hhea", 4) == 0) hhea = be32(&b[e + 8]);
    }
    if (!head || !hhea || head + 20 > b.size() || hhea + 8 > b.size()) return false;
    const float em = float(uint16_t(be16(&b[head + 18])));
    if (em <= 0) return false;
    f.ascent = float(be16(&b[hhea + 4])) / em;
    f.descent = -float(be16(&b[hhea + 6])) / em;
    return f.ascent + f.descent > 0.1f;
}

FaceFile &face_file(Face face) {
    static FaceFile files[3];
    static bool loaded = false;
    if (loaded) return files[int(face)];
    loaded = true;
    struct Candidate { const char *path; int index; };
    static const std::vector<Candidate> kCandidates[3] = {
#ifdef _WIN32
        {{"C:\\Windows\\Fonts\\ARIALNB.TTF", 0}, {"C:\\Windows\\Fonts\\bahnschrift.ttf", 0}, {"C:\\Windows\\Fonts\\arialbd.ttf", 0}},
        {{"C:\\Windows\\Fonts\\arial.ttf", 0}, {"C:\\Windows\\Fonts\\segoeui.ttf", 0}},
        {{"C:\\Windows\\Fonts\\arialbd.ttf", 0}, {"C:\\Windows\\Fonts\\segoeuib.ttf", 0}},
#else
        {{"/System/Library/Fonts/Supplemental/DIN Condensed Bold.ttf", 0}, {"/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf", 0}},
        {{"/System/Library/Fonts/HelveticaNeue.ttc", 0}, {"/System/Library/Fonts/Supplemental/Arial.ttf", 0}, {"/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 0}},
        {{"/System/Library/Fonts/HelveticaNeue.ttc", 1}, {"/System/Library/Fonts/Supplemental/Arial Bold.ttf", 0}, {"/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 0}},
#endif
    };
    for (int i = 0; i < 3; ++i)
        for (const Candidate &c : kCandidates[i]) {
            std::ifstream in(c.path, std::ios::binary);
            if (!in) continue;
            FaceFile f{c.path, c.index, std::vector<uint8_t>(std::istreambuf_iterator<char>(in), {})};
            if (!read_metrics(f)) continue;
            files[i] = std::move(f);
            FaceFile &in_place = files[i];
            const int at = tt::stbtt_GetFontOffsetForIndex(in_place.bytes.data(), in_place.index);
            in_place.kerns = at >= 0 && tt::stbtt_InitFont(&in_place.info, in_place.bytes.data(), at) != 0;
            if (in_place.kerns) in_place.per_em = tt::stbtt_ScaleForMappingEmToPixels(&in_place.info, 1);
            break;
        }
    return files[int(face)];
}

float kern(FaceFile &f, unsigned a, unsigned b) {
    if (!f.kerns || !a || a > 0xFFFF || b > 0xFFFF) return 0;
    const auto [it, fresh] = f.pairs.try_emplace(a << 16 | b, 0.0f);
    if (fresh) it->second = float(tt::stbtt_GetCodepointKernAdvance(&f.info, int(a), int(b))) * f.per_em;
    return it->second;
}

// Light text on a dark screen looks thinner than it is; letters gain a fraction of a pixel all round.
void thicken(std::vector<uint32_t> &px, int w, int h, float by) {
    const auto pass = [&](int step, float k) {
        std::vector<uint8_t> in(px.size());
        for (size_t i = 0; i < px.size(); ++i) in[i] = uint8_t(px[i] >> IM_COL32_A_SHIFT);
        for (int y = 1; y < h - 1; ++y)
            for (int x = 1; x < w - 1; ++x) {
                const size_t i = size_t(y) * size_t(w) + size_t(x);
                const int me = in[i], l = in[i - size_t(step)], r = in[i + size_t(step)];
                if (me == 255 || (l <= me && r <= me)) continue;
                const float v = std::min(255.0f, float(me) + k * float(std::max(l - me, 0) + std::max(r - me, 0)));
                px[i] = (px[i] & ~IM_COL32_A_MASK) | uint32_t(v + 0.5f) << IM_COL32_A_SHIFT;
            }
    };
    pass(1, std::min(1.0f, by * 2.5f));  // sideways the letters are stored two to three times larger
    pass(w, by);
}

struct Letters {
    std::unique_ptr<ImFontAtlas> atlas;
    uint32_t tex = 0;
    float unit = 0, text = 0;
    std::vector<Style> styles;
    std::vector<ImFont *> fonts;
    float pending = 0;
    double pending_since = 0;
    std::vector<uint32_t> px;
    int w = 0, h = 0;
};
Letters g;
std::future<Letters> g_building;

bool same(const Style &a, const Style &b) { return a.face == b.face && a.size == b.size; }
// Titles (60 and up) keep their size: they are already far above the readable minimum.
float em_px(const Letters &l, const Style &s) { return s.size * l.unit * (s.size >= 60 ? 1.0f : l.text); }
float em_px(const Style &s) { return em_px(g, s); }

// Runs on its own thread: drawing every letter at the screen's exact size takes a tenth of a second.
Letters build(Letters g) {
    g.atlas = std::make_unique<ImFontAtlas>();
    g.fonts.assign(g.styles.size(), nullptr);
    g.atlas->TexGlyphPadding = 4;  // run() draws one pixel more on every side, where thicken() may have spilled
    // On a large sharp screen the usual 4096 makes the sheet taller than the 16384 a graphics chip takes.
    g.atlas->TexDesiredWidth = 8192;
    g.atlas->Flags |= ImFontAtlasFlags_NoMouseCursors | ImFontAtlasFlags_NoBakedLines | ImFontAtlasFlags_NoPowerOfTwoHeight;
    for (size_t i = 0; i < g.styles.size(); ++i) {
        for (size_t k = 0; k < i && !g.fonts[i]; ++k) if (same(g.styles[k], g.styles[i])) g.fonts[i] = g.fonts[k];
        if (g.fonts[i]) continue;
        FaceFile &f = face_file(g.styles[i].face);
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas = false;
        cfg.FontNo = f.index;
        cfg.OversampleH = em_px(g, g.styles[i]) < 60 ? 3 : 2;
        cfg.OversampleV = 1;
        static const ImWchar kAll[] = {0x20, 0x7E, 0xA0, 0xFF, 0x2013, 0x2014, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2022, 0x2026, 0x2026, 0};
        static const ImWchar kCaps[] = {0x20, 0x5F, 0xC0, 0xDE, 0x2019, 0x2019, 0x2026, 0x2026, 0};  // titles are capitals
        const float px = em_px(g, g.styles[i]) * (f.ascent + f.descent);
        if (f.bytes.empty()) { cfg.SizePixels = px; g.fonts[i] = g.atlas->AddFontDefault(&cfg); }
        else g.fonts[i] = g.atlas->AddFontFromMemoryTTF(f.bytes.data(), int(f.bytes.size()), px, &cfg, g.styles[i].size >= 74 ? kCaps : kAll);
    }
    unsigned char *px = nullptr;
    int w = 0, h = 0;
    g.atlas->GetTexDataAsRGBA32(&px, &w, &h);
    const uint32_t *p = reinterpret_cast<const uint32_t *>(px);
    std::vector<uint32_t> letters(p, p + size_t(w) * size_t(h));
    thicken(letters, w, h, 0.38f * std::clamp(g.unit / 1.5f, 0.35f, 1.0f));
    g.w = w, g.h = h;
    g.px = std::move(letters);
    g.atlas->ClearTexData();
    return g;
}

ImFont *font(const Style &s) {
    for (size_t i = 0; i < g.styles.size(); ++i) if (same(g.styles[i], s)) return g.fonts[i];
    return g.fonts.empty() ? nullptr : g.fonts[0];
}
unsigned next_char(const char *&p, const char *end) {
    unsigned c = 0;
    const int n = ImTextCharFromUtf8(&c, p, end);
    p += n > 0 ? n : 1;
    return c;
}

float run(ImDrawList *dl, const Style &s, float x, float y, ImU32 col, const std::string &t, float zoom = 1) {
    ImFont *f = font(s);
    if (!f) return 0;
    const float gap = s.spacing * g.unit, x0 = x, em = em_px(s);
    FaceFile &file = face_file(s.face);
    const ImVec2 px = g.atlas->TexUvScale;
    unsigned before = 0;
    if (dl) { dl->PushTextureID(ImTextureID(g.tex)); dl->PrimReserve(int(t.size()) * 6, int(t.size()) * 4); }
    int unused = 0;
    for (const char *p = t.data(), *end = p + t.size(); p < end;) {
        const char *start = p;
        const unsigned c = next_char(p, end);
        const ImFontGlyph *q = f->FindGlyph(ImWchar(c));
        unused += int(p - start) - 1;
        if (!q) { ++unused; continue; }
        x += kern(file, before, c) * em * zoom;
        before = c;
        if (dl && q->Visible) {
            const float sx = (q->X1 - q->X0) / std::max(1.0f, (q->U1 - q->U0) / px.x);  // sideways the letters are stored larger
            dl->PrimRectUV(ImVec2(x + (q->X0 - sx) * zoom, y + (q->Y0 - 1) * zoom), ImVec2(x + (q->X1 + sx) * zoom, y + (q->Y1 + 1) * zoom),
                           ImVec2(q->U0 - px.x, q->V0 - px.y), ImVec2(q->U1 + px.x, q->V1 + px.y), col);
        }
        else ++unused;
        x += (q->AdvanceX + gap) * zoom;
    }
    if (dl) { dl->PrimUnreserve(unused * 6, unused * 4); dl->PopTextureID(); }
    return x - x0;
}

// ---- pictures ----------------------------------------------------------------------------------
// The loading screen art of each track, and where the town's sign stands in it (pixels below the tip): a crop keeps it whole.
struct Town { const char *name, *file; float x0, y0, x1, y1; };
constexpr Town kTowns[] = {
    {"Anoka", "l-anoka.img", 58, 213, 126, 294}, {"Ashland", "l-springfield.img", 320, 2, 408, 80}, {"Baxter", "l-baxter.img", 364, 22, 436, 104},
    {"Dennison", "l-dennison.img", 78, 242, 164, 324}, {"Dundas", "l-dundas.img", 78, 274, 152, 362}, {"Eagan", "l-eagan.img", 260, 283, 326, 360},
    {"Gilroy", "l-gilroy.img", 387, 208, 455, 288}, {"Hampton", "l-bemidji.img", 362, 250, 448, 336}, {"Hastings", "l-hastings.img", 26, 158, 114, 236},
    {"Home", "l-homebase.img", 432, 58, 496, 136}, {"Kenyon", "l-kenyon.img", 338, 116, 412, 200}, {"Mankato", "l-mankato.img", 160, 248, 244, 330},
    {"Welch", "l-welch.img", 414, 176, 480, 216}, {"Woodly", "l-afton.img", 54, 18, 134, 92}};
const Town *town(std::string_view name) {
    for (const Town &t : kTowns) if (name == t.name) return &t;
    return nullptr;
}
struct Want { std::string key, path; int w, h; float fx, fy; };
struct Shown { uint32_t tex = 0; bool failed = false; uint64_t used = 0; size_t pixels = 0; };
struct Loader {
    std::mutex mu;
    std::condition_variable cv;
    std::deque<Want> todo;
    struct Done { std::string key; int w, h; std::vector<uint32_t> px; };
    std::vector<Done> done;
    std::map<std::string, bool> bad;
    bool quit = false;
    std::thread thread;
    ~Loader() {
        { std::lock_guard lk(mu); quit = true; }
        cv.notify_all();
        if (thread.joinable()) thread.join();
    }
};
Loader &loader() { static Loader l; return l; }
std::map<std::string, Shown> g_shown;
std::vector<uint32_t> g_free;
size_t g_pixels = 0;
uint64_t g_frame = 0;
constexpr size_t kPixelBudget = 96u << 20;  // 384 MB of RGBA

// Triangle filter whose width follows the reduction: sharp when shrinking, smooth when enlarging.
void resample(const uint8_t *src, int sw, int sh, float x0, float y0, float cw, float ch, int w, int h, std::vector<uint32_t> &out) {
    struct Tap { int first; std::vector<float> k; };
    const auto taps = [](float origin, float span, int to) {
        std::vector<Tap> all(static_cast<size_t>(to));
        const float scale = span / float(to), reach = std::max(1.0f, scale);
        for (int i = 0; i < to; ++i) {
            const float c = origin + (float(i) + 0.5f) * scale - 0.5f;
            const int a = int(std::ceil(c - reach)), b = int(std::floor(c + reach));
            Tap &t = all[size_t(i)];
            t.first = a;
            float sum = 0;
            for (int s = a; s <= b; ++s) { const float k = std::max(0.0f, 1.0f - std::fabs(float(s) - c) / reach); t.k.push_back(k); sum += k; }
            for (float &k : t.k) k /= sum > 0 ? sum : 1;
        }
        return all;
    };
    const auto tx = taps(x0, cw, w), ty = taps(y0, ch, h);
    const int y_lo = std::clamp(ty.front().first, 0, sh - 1), y_hi = std::clamp(ty.back().first + int(ty.back().k.size()) - 1, 0, sh - 1);
    std::vector<float> mid(size_t(y_hi - y_lo + 1) * size_t(w) * 3);
    for (int y = y_lo; y <= y_hi; ++y)
        for (int x = 0; x < w; ++x) {
            float c[3] = {};
            const Tap &t = tx[size_t(x)];
            for (size_t n = 0; n < t.k.size(); ++n) {
                const uint8_t *p = src + (size_t(y) * size_t(sw) + size_t(std::clamp(t.first + int(n), 0, sw - 1))) * 4;
                for (int i = 0; i < 3; ++i) c[i] += t.k[n] * p[i];
            }
            std::memcpy(&mid[(size_t(y - y_lo) * size_t(w) + size_t(x)) * 3], c, sizeof c);
        }
    out.resize(size_t(w) * size_t(h));
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            float c[3] = {};
            const Tap &t = ty[size_t(y)];
            for (size_t n = 0; n < t.k.size(); ++n) {
                const float *p = &mid[(size_t(std::clamp(t.first + int(n), y_lo, y_hi) - y_lo) * size_t(w) + size_t(x)) * 3];
                for (int i = 0; i < 3; ++i) c[i] += t.k[n] * p[i];
            }
            out[size_t(y) * size_t(w) + size_t(x)] = IM_COL32(int(c[0] + 0.5f), int(c[1] + 0.5f), int(c[2] + 0.5f), 255);
        }
}

void load_loop() {
    Loader &l = loader();
    std::unique_lock lk(l.mu);
    std::string last_path;
    std::vector<uint8_t> image;  // the last decoded file: a tile and its big picture often share one
    int iw = 0, ih = 0;
    const Town *sign = nullptr;
    float shape = 1;  // of a pixel: the disc's films have narrow ones
    while (!l.quit) {
        if (l.todo.empty()) { l.cv.wait(lk); continue; }
        const Want want = l.todo.back();  // newest first: what the player is looking at now
        l.todo.pop_back();
        lk.unlock();
        if (want.path != last_path) {
            last_path = want.path;
            image.clear();
            std::vector<uint8_t> file;
            std::span<const uint8_t> bytes;
            sign = want.path.starts_with("town:") ? town(std::string_view(want.path).substr(5)) : nullptr;
            if (sign && !ui_preview::track_art(sign->file, iw, ih, image)) { image.clear(); sign = nullptr; }  // no art: the track's scene
            if (sign || want.path.starts_with("film:")) {}  // read, or read below
            else if (want.path.starts_with("menu:") || want.path.starts_with("town:")) bytes = menu_pictures::find(std::string_view(want.path).substr(5));
            else {
                std::ifstream in(host_path(want.path), std::ios::binary);
                file.assign(std::istreambuf_iterator<char>(in), {});
                bytes = file;
            }
            int n = 0;
            shape = 1;
            if (want.path.starts_with("film:")) { if (track_film::still(want.path.substr(5), image, iw, ih)) shape = 10.0f / 11; else image.clear(); }
            else if (!bytes.empty())
                if (uint8_t *px = stb_local::stbi_load_from_memory(bytes.data(), int(bytes.size()), &iw, &ih, &n, 4)) {
                    image.assign(px, px + size_t(iw) * size_t(ih) * 4);
                    stb_local::stbi_image_free(px);
                }
        }
        Loader::Done d{want.key, want.w, want.h, {}};
        if (!image.empty()) {
            const float want_aspect = float(want.w) / float(want.h) / shape, have = float(iw) / float(ih);
            const float cw = have > want_aspect ? float(ih) * want_aspect : float(iw), ch = have > want_aspect ? float(ih) : float(iw) / want_aspect;
            float x = (float(iw) - cw) * want.fx, y = (float(ih) - ch) * want.fy;
            if (sign) {
                x = std::clamp(std::min(std::max(x, sign->x1 - cw), sign->x0), 0.0f, float(iw) - cw);
                y = std::clamp(std::min(std::max(y, sign->y1 - ch), sign->y0), 0.0f, float(ih) - ch);
            }
            resample(image.data(), iw, ih, x, y, cw, ch, want.w, want.h, d.px);
        }
        lk.lock();
        if (d.px.empty()) l.bad[want.path] = true;
        l.done.push_back(std::move(d));
    }
}

void pump_pictures() {
    Loader &l = loader();
    std::vector<Loader::Done> ready;
    {
        std::lock_guard lk(l.mu);
        const size_t n = std::min<size_t>(l.done.size(), 3);  // spread uploads over frames
        ready.assign(std::make_move_iterator(l.done.begin()), std::make_move_iterator(l.done.begin() + long(n)));
        l.done.erase(l.done.begin(), l.done.begin() + long(n));
    }
    for (auto &d : ready) {
        Shown &s = g_shown[d.key];
        if (d.px.empty()) { s.failed = true; continue; }
        s.pixels = d.px.size();
        g_pixels += s.pixels;
        uint32_t reuse = 0;
        if (!g_free.empty()) { reuse = g_free.back(); g_free.pop_back(); }
        s.tex = overlay_set_texture(reuse, d.w, d.h, std::move(d.px));
        s.used = g_frame;
    }
    while (g_pixels > kPixelBudget) {
        auto oldest = g_shown.end();
        for (auto it = g_shown.begin(); it != g_shown.end(); ++it)
            if (it->second.tex && it->second.used + 120 < g_frame && (oldest == g_shown.end() || it->second.used < oldest->second.used)) oldest = it;
        if (oldest == g_shown.end()) break;
        g_free.push_back(oldest->second.tex);
        g_pixels -= oldest->second.pixels;
        g_shown.erase(oldest);
    }
}

// ---- shadows -----------------------------------------------------------------------------------
constexpr int kSoft = 192, kSoftEdge = 48;  // box edge 48 px in, falloff over +-48 px (3 sigma)
uint32_t soft_texture() {
    static uint32_t tex = 0;
    if (tex) return tex;
    std::vector<float> edge(kSoft);
    const float sigma = kSoftEdge / 3.0f;
    for (int i = 0; i < kSoft; ++i) {
        const float x = float(i) + 0.5f;
        edge[size_t(i)] = 0.5f * (std::erf((x - kSoftEdge) / (sigma * 1.41421f)) - std::erf((x - (kSoft - kSoftEdge)) / (sigma * 1.41421f)));
    }
    std::vector<uint32_t> px(size_t(kSoft) * kSoft);
    for (int y = 0; y < kSoft; ++y)
        for (int x = 0; x < kSoft; ++x) px[size_t(y) * kSoft + size_t(x)] = IM_COL32(255, 255, 255, int(255.0f * edge[size_t(x)] * edge[size_t(y)] + 0.5f));
    return tex = overlay_set_texture(0, kSoft, kSoft, std::move(px));
}

}  // namespace

void begin(float unit, float text_size, const std::vector<Style> &styles) {
    ++g_frame;
    pump_pictures();
    if (g_building.valid()) {
        if (g_building.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return;
        Letters next = g_building.get();
        next.tex = overlay_set_texture(g.tex, next.w, next.h, std::move(next.px));
        next.atlas->SetTexID(ImTextureID(next.tex));
        g = std::move(next);
    }
    const bool styles_same = styles.size() == g.styles.size() && std::equal(styles.begin(), styles.end(), g.styles.begin(), same);
    if (g.atlas && styles_same && g.text == text_size && std::fabs(g.unit - unit) < 0.0005f) { g.pending = 0; return; }
    // while the window is being dragged to a new size the letters stay as they are until it settles
    const double now = double(g_frame);
    if (g.atlas && styles_same && g.text == text_size) {
        if (g.pending != unit) { g.pending = unit; g.pending_since = now; }
        if (now - g.pending_since < 8) return;
    }
    g.pending = 0;
    face_file(Face::Body);  // loaded here, only read over there
    Letters next;
    next.unit = unit;
    next.text = text_size;
    next.styles = styles;
    g_building = std::async(std::launch::async, build, std::move(next));
}

bool ready() { return g.atlas != nullptr; }
float line(const Style &s) { return s.line * g.unit * (s.size >= 60 ? 1.0f : g.text); }
float width(const Style &s, const std::string &t) { return run(nullptr, s, 0, 0, 0, t); }

float text(ImDrawList *dl, const Style &s, float x, float y, ImU32 col, const std::string &t, const Shadow &sh, float zoom) {
    const FaceFile &f = face_file(s.face);
    const ImFont *fnt = font(s);
    if (!fnt || t.empty()) return 0;
    const float em = em_px(s), a = std::round(f.ascent * em), d = std::round(f.descent * em);
    const float baseline = y + ((line(s) - (a + d)) * 0.5f + a) * zoom;
    const float top = zoom == 1 ? std::round(baseline) - std::round(fnt->Ascent) : baseline - std::round(fnt->Ascent) * zoom;
    if (sh.blur > 0) {
        // two rings of the Gaussian: soft, and cheap enough for any amount of text
        const float sigma = sh.blur * g.unit * 0.5f, oy = top + sh.dy * g.unit;
        const float al = float(sh.col >> IM_COL32_A_SHIFT & 0xFF) / 255.0f;
        for (int i = 0; i < 8; ++i) {
            const float an = float(i) * 0.785398f;
            run(dl, s, x + std::cos(an) * sigma * 1.35f, oy + std::sin(an) * sigma * 1.35f, alpha(sh.col, 0.075f / std::max(al, 0.01f) * al), t, zoom);
            run(dl, s, x + std::cos(an + 0.39f) * sigma * 0.6f, oy + std::sin(an + 0.39f) * sigma * 0.6f, alpha(sh.col, 0.12f), t, zoom);
        }
    }
    return run(dl, s, x, top, col, t, zoom);
}

std::string ellipsis(const Style &s, const std::string &t, float max_w) {
    if (width(s, t) <= max_w) return t;
    std::string cut = t;
    while (!cut.empty() && width(s, cut + "\xE2\x80\xA6") > max_w) {
        do cut.pop_back(); while (!cut.empty() && (uint8_t(cut.back()) & 0xC0) == 0x80);
        if (!cut.empty() && uint8_t(cut.back()) >= 0xC0) cut.pop_back();
    }
    while (!cut.empty() && cut.back() == ' ') cut.pop_back();
    return cut + "\xE2\x80\xA6";
}

std::vector<std::string> wrap(const Style &s, const std::string &t, float max_w, int max_lines) {
    std::vector<std::string> out;
    std::string cur;
    size_t at = 0;
    while (at < t.size()) {
        size_t end = t.find_first_of(" \n", at);
        if (end == t.npos) end = t.size();
        const std::string word = t.substr(at, end - at), next = cur.empty() ? word : cur + " " + word;
        if (cur.empty() || width(s, next) <= max_w) cur = next;
        else if (int(out.size()) + 1 == max_lines) { out.push_back(ellipsis(s, cur + " " + t.substr(at), max_w)); return out; }
        else { out.push_back(cur); cur = word; }
        if (end < t.size() && t[end] == '\n' && int(out.size()) + 1 < max_lines) { out.push_back(ellipsis(s, cur, max_w)); cur.clear(); }
        at = end + 1;
    }
    if (!cur.empty()) out.push_back(ellipsis(s, cur, max_w));
    return out;
}

void box(ImDrawList *dl, ImVec2 a, ImVec2 b, float r, ImU32 top, ImU32 bottom, ImDrawFlags corners) {
    if (b.x <= a.x || b.y <= a.y) return;
    const int v0 = dl->VtxBuffer.Size;
    // the shape carries the alpha, the gradient the colour; equal alpha at both ends, or faded per vertex below
    dl->AddRectFilled(a, b, IM_COL32_WHITE, r, corners);
    const int v1 = dl->VtxBuffer.Size;
    for (int i = v0; i < v1; ++i) {
        ImDrawVert &v = dl->VtxBuffer[i];
        const ImU32 c = mix(top, bottom, std::clamp((v.pos.y - a.y) / (b.y - a.y), 0.0f, 1.0f));
        const uint32_t cover = v.col >> IM_COL32_A_SHIFT & 0xFF, al = (c >> IM_COL32_A_SHIFT & 0xFF) * cover / 255;
        v.col = (c & ~IM_COL32_A_MASK) | al << IM_COL32_A_SHIFT;
    }
}

void shadow(ImDrawList *dl, ImVec2 a, ImVec2 b, float blur, ImU32 col, bool outside_only, float under) {
    const float m = std::max(1.0f, blur * 1.5f);
    // a box thinner than its blur never reaches full strength
    const auto peak = [&](float side) { return side >= m * 2 ? 1.0f : std::erf(side * 0.5f / (m / 3) / 1.41421f) / std::max(0.01f, 0.5f * (1 + std::erf(std::min(side * 0.5f, m) / (m / 3) / 1.41421f))); };
    col = alpha(col, peak(b.x - a.x) * peak(b.y - a.y));
    const ImVec2 o0(a.x - m, a.y - m), o1(b.x + m, b.y + m);
    const float ix = std::min(m, (b.x - a.x) * 0.5f), iy = std::min(m, (b.y - a.y) * 0.5f);
    const float xs[4] = {o0.x, a.x + ix, b.x - ix, o1.x}, ys[4] = {o0.y, a.y + iy, b.y - iy, o1.y};
    const float in_u = float(kSoftEdge) / kSoft, uv_x = in_u + in_u * ix / m, uv_y = in_u + in_u * iy / m;
    const float us[4] = {0, uv_x, 1 - uv_x, 1}, vs[4] = {0, uv_y, 1 - uv_y, 1};
    const ImTextureID tex = ImTextureID(soft_texture());
    const auto patches = [&] {
        for (int y = 0; y < 3; ++y)
            for (int x = 0; x < 3; ++x)
                if (xs[x + 1] > xs[x] && ys[y + 1] > ys[y]) dl->AddImage(tex, ImVec2(xs[x], ys[y]), ImVec2(xs[x + 1], ys[y + 1]), ImVec2(us[x], vs[y]), ImVec2(us[x + 1], vs[y + 1]), col);
    };
    if (!outside_only) { patches(); return; }
    // whole pixels, so that the four pieces neither overlap nor leave a seam
    a = ImVec2(std::round(a.x), std::round(a.y)), b = ImVec2(std::round(b.x), std::round(b.y));
    under = std::round(under);
    a.x += under, a.y += under, b.x -= under, b.y -= under;
    const ImVec2 clips[4][2] = {{o0, ImVec2(o1.x, a.y)}, {ImVec2(o0.x, b.y), o1}, {ImVec2(o0.x, a.y), ImVec2(a.x, b.y)}, {ImVec2(b.x, a.y), ImVec2(o1.x, b.y)}};
    for (const auto &c : clips) { dl->PushClipRect(c[0], c[1], true); patches(); dl->PopClipRect(); }
}

uint32_t picture(const std::string &path, int w, int h, float fx, float fy) {
    if (path.empty() || w <= 0 || h <= 0) return 0;
    const std::string key = path + "|" + std::to_string(w) + "x" + std::to_string(h);
    const auto it = g_shown.find(key);
    if (it != g_shown.end()) { it->second.used = g_frame; return it->second.tex; }
    g_shown[key].used = g_frame;
    Loader &l = loader();
    std::lock_guard lk(l.mu);
    l.todo.push_back({key, path, w, h, fx, fy});
    if (!l.thread.joinable()) l.thread = std::thread(load_loop);
    l.cv.notify_one();
    return 0;
}
std::string small_picture(const std::string &path) {
    return path.starts_with("menu:") && town(std::string_view(path).substr(5)) ? "town:" + path.substr(5) : path;
}
bool picture_failed(const std::string &path) {
    Loader &l = loader();
    std::lock_guard lk(l.mu);
    return l.bad.count(path) != 0;
}

ImU32 alpha(ImU32 col, float a) {
    const uint32_t v = uint32_t(float(col >> IM_COL32_A_SHIFT & 0xFF) * std::clamp(a, 0.0f, 1.0f) + 0.5f);
    return (col & ~IM_COL32_A_MASK) | v << IM_COL32_A_SHIFT;
}
ImU32 mix(ImU32 a, ImU32 b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    ImU32 out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        const float x = float(a >> shift & 0xFF), y = float(b >> shift & 0xFF);
        out |= ImU32(x + (y - x) * t + 0.5f) << shift;
    }
    return out;
}
float ease(float t) {
    if (t <= 0) return 0;
    if (t >= 1) return 1;
    float s = t;
    for (int i = 0; i < 6; ++i) {  // x(s) = t for the curve through (.2,.8) and (.2,1)
        const float n = 1 - s, x = 3 * n * n * s * 0.2f + 3 * n * s * s * 0.2f + s * s * s;
        const float dx = 3 * n * n * 0.2f + 6 * n * s * 0.0f + 3 * s * s * 0.8f;
        s = std::clamp(s - (x - t) / std::max(dx, 0.05f), 0.0f, 1.0f);
    }
    const float n = 1 - s;
    return 3 * n * n * s * 0.8f + 3 * n * s * s + s * s * s;
}
bool still = false;
float Glide::at(float now) const { return dur <= 0 ? to : from + (to - from) * ease((now - t0) / dur); }
void Glide::go(float target, float now, float seconds) {
    if (target == to) return;
    from = at(now);
    to = target;
    t0 = now;
    dur = still ? 0 : seconds;
}

}  // namespace crisp
