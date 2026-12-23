#include "track_film.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <thread>

#include "../core/host_file.h"
#include "../platform/platform.h"
#include "overlay.h"

extern std::string g_game_root;

namespace track_film {
namespace {

struct VlcCode { uint32_t code; int len, a, b; };
#include "../hw/ipu_vlc.inc"  // the MPEG-2 code tables

struct Entry { int16_t a; int8_t b; uint8_t len; };
struct Table {
    int bits;
    std::vector<Entry> t;
    Table(const VlcCode *c, int n) : bits(n), t(size_t(1) << n, Entry{0, 0, 0}) {
        for (; c->len; ++c) std::fill_n(t.begin() + long(c->code << (n - c->len)), size_t(1) << (n - c->len), Entry{int16_t(c->a), int8_t(c->b), uint8_t(c->len)});
    }
};
const Table &kI() { static const Table t(kMbI, 2); return t; }
const Table &kP() { static const Table t(kMbP, 6); return t; }
const Table &kB() { static const Table t(kMbB, 6); return t; }
const Table &kMv() { static const Table t(kMotion, 10); return t; }
const Table &kPattern() { static const Table t(kCbp, 9); return t; }
const Table &kStep() { static const Table t(kMba, 11); return t; }
const Table &kDcY() { static const Table t(kDcLum, 9); return t; }
const Table &kDcC() { static const Table t(kDcChrom, 10); return t; }
const Table &kFirst() { static const Table t(kDctFirst, 16); return t; }
const Table &kNext() { static const Table t(kDctNext, 16); return t; }
const Table &kIntra() { static const Table t(kDctB15, 16); return t; }

constexpr uint8_t kZigzag[64] = {0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
                                 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};
constexpr uint8_t kAlternate[64] = {0, 8, 16, 24, 1, 9, 2, 10, 17, 25, 32, 40, 48, 56, 57, 49, 41, 33, 26, 18, 3, 11, 4, 12, 19, 27, 34, 42, 50, 58, 35, 43,
                                    51, 59, 20, 28, 5, 13, 6, 14, 21, 29, 36, 44, 52, 60, 37, 45, 53, 61, 22, 30, 7, 15, 23, 31, 38, 46, 54, 62, 39, 47, 55, 63};
constexpr uint8_t kIntraDefault[64] = {8, 16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37, 19, 22, 26, 27, 29, 34, 34, 38, 22, 22, 26, 27, 29, 34, 37, 40,
                                       22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58, 26, 27, 29, 34, 38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83};
constexpr int kOddScale[32] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 14, 16, 18, 20, 22, 24, 28, 32, 36, 40, 44, 48, 52, 56, 64, 72, 80, 88, 96, 104, 112};
enum { Intra = 1, Pattern = 2, Backward = 4, Forward = 8, Quant = 16 };

uint8_t clip(int v) { return uint8_t(std::clamp(v, 0, 255)); }

void idct(const int16_t *in, int *out) {
    static const auto basis = [] {
        std::array<float, 64> m{};
        for (int u = 0; u < 8; ++u) for (int x = 0; x < 8; ++x) m[size_t(u * 8 + x)] = float((u ? 0.5 : std::sqrt(0.125)) * std::cos((2 * x + 1) * u * 3.14159265358979 / 16));
        return m;
    }();
    float rows[64] = {}, sum[64] = {};
    for (int v = 0; v < 8; ++v) for (int u = 0; u < 8; ++u) if (const float c = in[v * 8 + u]; c != 0) for (int x = 0; x < 8; ++x) rows[v * 8 + x] += c * basis[size_t(u * 8 + x)];
    for (int v = 0; v < 8; ++v) for (int y = 0; y < 8; ++y) { const float k = basis[size_t(v * 8 + y)]; for (int x = 0; x < 8; ++x) sum[y * 8 + x] += rows[v * 8 + x] * k; }
    for (int i = 0; i < 64; ++i) out[i] = int(std::lround(sum[i]));
}

}  // namespace

struct Decoder::Bits {
    const uint8_t *p;
    size_t at = 0, end;  // bits
    uint32_t peek(int n) const {
        uint64_t v = 0;
        for (size_t i = 0, k = at >> 3; i < 5; ++i, ++k) v = v << 8 | (k < end >> 3 ? p[k] : 0);
        return uint32_t(v >> (40 - int(at & 7) - n) & ((uint64_t(1) << n) - 1));
    }
    uint32_t get(int n) { const uint32_t v = n ? peek(n) : 0; at += size_t(n); return v; }
    bool past() const { return at > end; }
    Entry code(const Table &t) { const Entry e = t.t[peek(t.bits)]; if (e.len) at += e.len; else at = end + 1; return e; }
};

bool Decoder::open(const std::string &path) {
    path_ = path;
    data_.clear();
    at_ = first_ = 0;
    all_ = pending_ = false;
    w_ = h_ = refs_ = 0;
    size_t start, end;
    while (!w_) if (!unit(start, end)) return false; else if (data_[start] == 0xB3) sequence({data_.data() + start + 1, 0, (end - start - 1) * 8});
    at_ = 0;
    for (int i = 0; i < 78 && next(); ++i) {}  // the title card: the menu already says the name
    first_ = at_;
    return w_ > 0 && w_ <= 1024 && h_ <= 1024 && refs_ > 0;
}

bool Decoder::still(std::vector<uint8_t> film) {
    path_.clear();
    data_ = std::move(film);
    at_ = first_ = 0;
    all_ = true;
    pending_ = false;
    w_ = h_ = refs_ = 0;
    return next() && w_ > 0 && w_ <= 1024 && h_ <= 1024;
}

void Decoder::rewind() { at_ = first_; refs_ = 0; pending_ = false; }

bool Decoder::more(size_t upto) {
    if (upto <= data_.size() || all_) return upto <= data_.size();
    std::FILE *f = std::fopen(path_.c_str(), "rb");
    if (!f) { all_ = true; return false; }
    const size_t had = data_.size(), want = std::max<size_t>(upto - had, 4u << 20);
    data_.resize(had + want);
    std::fseek(f, long(had), SEEK_SET);
    const size_t got = std::fread(data_.data() + had, 1, want, f);
    std::fclose(f);
    data_.resize(had + got);
    all_ = got < want;
    return upto <= data_.size();
}

bool Decoder::unit(size_t &start, size_t &end) {
    const auto find = [&](size_t from) {
        for (size_t i = from; more(i + 4); ++i) if (!data_[i] && !data_[i + 1] && data_[i + 2] == 1) return i;
        return data_.size();
    };
    const size_t here = find(at_);
    if (here + 4 > data_.size()) return false;
    start = here + 3;
    end = at_ = find(start + 1);
    return true;
}

void Decoder::sequence(Bits b) {
    const int w = int(b.get(12)), h = int(b.get(12));
    b.get(4 + 4 + 18 + 1); b.get(10 + 1);
    if (b.get(1)) for (const uint8_t z : kZigzag) intra_q_[z] = uint8_t(b.get(8)); else std::copy(kIntraDefault, kIntraDefault + 64, intra_q_);
    if (b.get(1)) for (const uint8_t z : kZigzag) inter_q_[z] = uint8_t(b.get(8)); else std::fill(inter_q_, inter_q_ + 64, uint8_t(16));
    if (w == w_ && h == h_) return;
    w_ = w, h_ = h, mw_ = (w + 15) / 16, mh_ = (h + 31) / 32 * 2;
    for (auto &p : pic_) { p.y.assign(size_t(mw_ * mh_) * 256, 16); for (auto &c : p.c) c.assign(size_t(mw_ * mh_) * 64, 128); }
}

void Decoder::extension(Bits b) {
    const uint32_t id = b.get(4);
    if (id == 3) {  // new weights
        if (b.get(1)) for (const uint8_t z : kZigzag) intra_q_[z] = uint8_t(b.get(8));
        if (b.get(1)) for (const uint8_t z : kZigzag) inter_q_[z] = uint8_t(b.get(8));
    }
    if (id != 8) return;
    for (auto &way : f_code_) for (int &f : way) f = int(b.get(4));
    dc_bits_ = int(b.get(2));
    broken_ = b.get(2) != 3;  // single fields: not in these films
    b.get(1);
    frame_only_ = b.get(1);
    concealment_ = b.get(1);
    odd_q_ = b.get(1);
    b15_ = b.get(1);
    alternate_ = b.get(1);
}

bool Decoder::next() {
    size_t start, end;
    bool drawing = false;
    for (;;) {
        const size_t before = at_;
        if (!unit(start, end)) {
            if (drawing) break;
            if (!pending_) return false;
            pending_ = false;  // the last one held back
            shown_ = newer_;
            return true;
        }
        const uint8_t code = data_[start];
        const Bits b{data_.data() + start + 1, 0, (end - start - 1) * 8};
        if (drawing && (code == 0x00 || code == 0xB3 || code == 0xB8 || code == 0xB7)) { at_ = before; break; }
        if (code == 0xB3) sequence(b);
        else if (code == 0xB5) extension(b);
        else if (code == 0x00) {
            Bits h = b;
            h.get(10);
            type_ = int(h.get(3));
            broken_ = false;
            if (type_ < 1 || type_ > 3 || (type_ == 2 && refs_ < 1) || (type_ == 3 && refs_ < 2)) { type_ = 0; continue; }
            if (type_ < 3) { std::swap(older_, newer_); now_ = newer_; } else now_ = between_;
            drawing = true;
        } else if (code >= 0x01 && code <= 0xAF && drawing && !broken_) slice(code - 1, b);
    }
    if (type_ == 3) { shown_ = between_; return true; }
    ++refs_;
    const bool ready = pending_;
    pending_ = true;
    if (!ready) return next();  // the first one waits for its turn
    shown_ = older_;
    return true;
}

void Decoder::block(Bits &b, int plane, bool intra, int16_t *out) {
    std::memset(out, 0, 128);
    const uint8_t *scan = alternate_ ? kAlternate : kZigzag, *weight = intra ? intra_q_ : inter_q_;
    int sum = 0, i = 0;
    if (intra) {
        const int size = b.code(plane ? kDcC() : kDcY()).a;
        int d = int(b.get(size));
        if (size && !(d >> (size - 1))) d -= (1 << size) - 1;
        dc_[plane] += d;
        sum = out[0] = int16_t(dc_[plane] << (3 - dc_bits_));
        i = 1;
    }
    for (bool first = !intra;; ++i, first = false) {  // a full block still ends with its end code
        const Entry e = b.code(first ? kFirst() : intra && b15_ ? kIntra() : kNext());
        if (!e.len || e.a == 64) break;
        int level;
        if (e.a == 65) { i += int(b.get(6)); level = int(b.get(12)); if (level & 2048) level -= 4096; }
        else { i += e.a; level = b.get(1) ? -e.b : e.b; }
        if (i > 63) break;
        const int z = scan[i], v = intra ? level * scale_ * weight[z] / 16 : (2 * level + (level > 0 ? 1 : -1)) * scale_ * weight[z] / 32;
        out[z] = int16_t(std::clamp(v, -2048, 2047));
        sum += out[z];
    }
    if (!(sum & 1)) out[63] ^= 1;
}

void Decoder::vectors(Bits &b, int back) {
    const auto part = [&](int r, bool half) {
        for (int t = 0; t < 2; ++t) {
            const int size = f_code_[back][t] - 1, f = 1 << size;
            int delta = 0;
            if (b.peek(1)) b.get(1);
            else {
                delta = b.code(kMv()).a + 1;
                const bool minus = b.get(1);
                if (size) delta = (delta - 1) * f + int(b.get(size)) + 1;
                if (minus) delta = -delta;
            }
            int &from = pmv_[r][back][t];
            int v = (half && t ? from >> 1 : from) + delta;
            if (v < -16 * f) v += 32 * f;
            if (v > 16 * f - 1) v -= 32 * f;
            mv_[r][back][t] = v;
            from = half && t ? v * 2 : v;
        }
    };
    if (motion_ == 1) for (int r = 0; r < 2; ++r) { select_[r][back] = int(b.get(1)); part(r, true); }
    else {
        part(0, false);
        for (int t = 0; t < 2; ++t) pmv_[1][back][t] = pmv_[0][back][t];
    }
}

// Copies (or blends in) one prediction: the whole macroblock, or one field of it.
void Decoder::compensate(const Picture &ref, int mbx, int mby, int parts, int part, const int *mv, int field, bool blend) {
    for (int plane = 0; plane < 3; ++plane) {
        const int size = plane ? 8 : 16, stride = mw_ * size, rows = mh_ * size / parts, vx = plane ? mv[0] / 2 : mv[0], vy = plane ? mv[1] / 2 : mv[1];
        const uint8_t *src = (plane ? ref.c[plane - 1] : ref.y).data();
        uint8_t *dst = (plane ? now_->c[plane - 1] : now_->y).data() + mby * size * stride + mbx * size + part * stride;
        const int x0 = mbx * size + (vx >> 1), y0 = mby * size / parts + (vy >> 1), hx = vx & 1, hy = vy & 1;
        const auto line = [&](int y) { return src + (std::clamp(y, 0, rows - 1) * parts + field) * stride; };
        for (int y = 0; y < size / parts; ++y, dst += stride * parts) {
            const uint8_t *a = line(y0 + y), *c = line(y0 + y + hy);
            for (int x = 0; x < size; ++x) {
                const int l = std::clamp(x0 + x, 0, stride - 1), r = std::clamp(x0 + x + hx, 0, stride - 1);
                const int v = hx && hy ? (a[l] + a[r] + c[l] + c[r] + 2) >> 2 : hx ? (a[l] + a[r] + 1) >> 1 : (a[l] + c[l] + 1) >> 1;
                dst[x] = uint8_t(blend ? (dst[x] + v + 1) >> 1 : v);
            }
        }
    }
}

void Decoder::predict(int mbx, int mby, bool forward, bool backward) {
    for (int back = 0; back < 2; ++back) {
        if (!(back ? backward : forward)) continue;
        const Picture &ref = type_ == 3 ? (back ? *newer_ : *older_) : *older_;
        const bool blend = back && forward;
        if (motion_ == 1) for (int r = 0; r < 2; ++r) compensate(ref, mbx, mby, 2, r, mv_[r][back], select_[r][back], blend);
        else compensate(ref, mbx, mby, 1, 0, mv_[0][back], 0, blend);
    }
}

void Decoder::slice(int row, Bits b) {
    if (row >= mh_) return;
    const auto scale = [&] { const int c = int(b.get(5)); scale_ = odd_q_ ? kOddScale[c] : c * 2; };
    const auto reset_dc = [&] { dc_[0] = dc_[1] = dc_[2] = 128 << dc_bits_; };
    const auto still = [&] { std::memset(pmv_, 0, sizeof pmv_); };
    scale();
    if (b.peek(1)) { b.get(9); while (b.peek(1) && !b.past()) b.get(9); }
    b.get(1);
    reset_dc();
    still();
    int at = row * mw_ - 1;
    bool begin = true, fwd = false, bwd = false;
    while (!b.past() && b.end - b.at >= 2 && b.peek(23)) {
        int step = 0;
        while (b.peek(11) == 8) { b.get(11); step += 33; }
        const Entry e = b.code(kStep());
        if (!e.len) return;
        step += e.a + 1;
        for (int i = 1; i < step && !begin; ++i) {  // the ones left out move like nothing changed
            if (++at >= mw_ * mh_) return;
            if (type_ == 2) { still(); std::memset(mv_, 0, sizeof mv_); fwd = true, bwd = false; }
            else for (int back = 0; back < 2; ++back) for (int t = 0; t < 2; ++t) mv_[0][back][t] = pmv_[0][back][t];
            motion_ = 2;
            predict(at % mw_, at / mw_, fwd, bwd);
        }
        at += begin ? step : 1;
        if (step > 1) reset_dc();
        begin = false;
        if (at >= mw_ * mh_) return;
        const int mbx = at % mw_, mby = at / mw_, kind = b.code(type_ == 1 ? kI() : type_ == 2 ? kP() : kB()).a;
        const bool intra = kind & Intra;
        motion_ = 2;
        if (kind & (Forward | Backward) && !frame_only_) motion_ = int(b.get(2));
        const bool fields = !frame_only_ && kind & (Intra | Pattern) && b.get(1);
        if (kind & Quant) scale();
        if (motion_ != 1) motion_ = 2;
        if (kind & Forward || (intra && concealment_)) vectors(b, 0);
        if (kind & Backward) vectors(b, 1);
        if (intra && concealment_) b.get(1);
        if (intra) { if (!concealment_) still(); }
        else {
            reset_dc();
            fwd = kind & Forward, bwd = kind & Backward;
            if (type_ == 2 && !fwd) { still(); std::memset(mv_, 0, sizeof mv_); fwd = true; }
            predict(mbx, mby, fwd, bwd);
        }
        const int pattern = intra ? 63 : kind & Pattern ? b.code(kPattern()).a : 0;
        for (int n = 0; n < 6; ++n) {
            if (!(pattern & 32 >> n)) continue;
            int16_t coded[64];
            int px[64];
            const int plane = n < 4 ? 0 : n - 3, size = plane ? 8 : 16, stride = mw_ * size;
            block(b, plane, intra, coded);
            idct(coded, px);
            uint8_t *d = (plane ? now_->c[plane - 1] : now_->y).data() + mby * size * stride + mbx * size + (n < 4 ? (n & 1) * 8 + (n >> 1) * (fields ? 1 : 8) * stride : 0);
            const int by = n < 4 && fields ? stride * 2 : stride;
            for (int y = 0; y < 8; ++y, d += by) for (int x = 0; x < 8; ++x) d[x] = clip(px[y * 8 + x] + (intra ? 0 : d[x]));
        }
    }
}

// ---- playing it ----------------------------------------------------------------------------------
namespace {

struct Image { int w, h; std::vector<uint32_t> px; };

// Enlarges one plane with a Lanczos filter: far crisper than the usual smear at this size.
struct Enlarger {
    int from = 0, to = 0;
    float lo = 0, span = 0;
    std::vector<int> at;
    std::vector<float> k;  // 6 weights for each output pixel
    void plan(int n, float start, float length, int out) {
        if (n == from && out == to && start == lo && length == span) return;
        from = n, to = out, lo = start, span = length;
        at.resize(size_t(out) * 6);
        k.resize(size_t(out) * 6);
        const auto wave = [](float x) { x = std::fabs(x); if (x < 1e-5f) return 1.0f; if (x >= 3) return 0.0f; const float p = 3.14159265f * x; return 3 * std::sin(p) * std::sin(p / 3) / (p * p); };
        for (int i = 0; i < out; ++i) {
            const float c = start + (float(i) + 0.5f) * length / float(out) - 0.5f;
            const int base = int(std::floor(c)) - 2;
            float sum = 0;
            for (int j = 0; j < 6; ++j) { at[size_t(i * 6 + j)] = std::clamp(base + j, 0, n - 1); sum += k[size_t(i * 6 + j)] = wave(c - float(base + j)); }
            for (int j = 0; j < 6; ++j) k[size_t(i * 6 + j)] /= sum;
        }
    }
};

struct Scaler {
    Enlarger x[2], y[2];
    std::vector<float> rows, plane[3];
    void run(const uint8_t *src, int stride, const Enlarger &ex, const Enlarger &ey, std::vector<float> &out) {
        const int ow = ex.to, oh = ey.to;
        rows.assign(size_t(ow) * size_t(ey.from), 0);
        for (int r = 0; r < ey.from; ++r) {
            const uint8_t *s = src + r * stride;
            float *d = rows.data() + size_t(r) * size_t(ow);
            for (int i = 0; i < ow; ++i) { const int *a = &ex.at[size_t(i) * 6]; const float *k = &ex.k[size_t(i) * 6]; d[i] = s[a[0]] * k[0] + s[a[1]] * k[1] + s[a[2]] * k[2] + s[a[3]] * k[3] + s[a[4]] * k[4] + s[a[5]] * k[5]; }
        }
        out.assign(size_t(ow) * size_t(oh), 0);
        for (int r = 0; r < oh; ++r) {
            float *d = out.data() + size_t(r) * size_t(ow);
            for (int j = 0; j < 6; ++j) {
                const float k = ey.k[size_t(r * 6 + j)], *s = rows.data() + size_t(ey.at[size_t(r * 6 + j)]) * size_t(ow);
                for (int i = 0; i < ow; ++i) d[i] += s[i] * k;
            }
        }
    }
    Image picture(const Decoder &f, float aspect) {
        const int w = f.width(), h = f.height(), stride = (w + 15) / 16 * 16, ow = 1280, oh = std::clamp(int(float(ow) / aspect), 360, 960);
        const float shape = 2.0f, cw = aspect < shape ? float(w) * aspect / shape : float(w), ch = aspect > shape ? float(h) * shape / aspect : float(h);
        x[0].plan(w, (float(w) - cw) * 0.5f, cw, ow);
        y[0].plan(h, (float(h) - ch) * 0.5f, ch, oh);
        x[1].plan(w / 2, (float(w) - cw) * 0.25f, cw * 0.5f, ow);
        y[1].plan(h / 2, (float(h) - ch) * 0.25f, ch * 0.5f, oh);
        run(f.luma(), stride, x[0], y[0], plane[0]);
        run(f.cb(), stride / 2, x[1], y[1], plane[1]);
        run(f.cr(), stride / 2, x[1], y[1], plane[2]);
        Image out{ow, oh, std::vector<uint32_t>(size_t(ow) * size_t(oh))};
        for (size_t i = 0; i < out.px.size(); ++i) {
            const float l = (plane[0][i] - 16) * 1.1644f, b = plane[1][i] - 128, r = plane[2][i] - 128;
            const auto to = [](float v) { return uint32_t(std::clamp(v + 0.5f, 0.0f, 255.0f)); };
            out.px[i] = 0xff000000u | to(l + 2.0172f * b) << 16 | to(l - 0.3918f * b - 0.8130f * r) << 8 | to(l + 1.5960f * r);
        }
        return out;
    }
};

struct Player {
    std::mutex mu;
    std::condition_variable cv;
    std::string folder, wanted;
    float aspect = 1.78f;
    std::deque<Image> ready;
    uint64_t due = 0;
    std::map<std::string, bool> known;
    uint32_t tex = 0;
    std::string showing;
    bool started = false;

    void run() {
        Decoder film;
        Scaler scaler;
        std::string open_for;
        bool ok = false;
        for (;;) {
            float shape;
            std::string want;
            {
                std::unique_lock lk(mu);
                cv.wait(lk, [&] { return (wanted != open_for || ok) && !wanted.empty() && ready.size() < 3; });
                want = wanted, shape = aspect;
            }
            if (want != open_for) { open_for = want; ok = film.open(folder + "/" + want + ".M2V"); if (!ok) continue; }
            else if (!film.next()) { film.rewind(); if (!film.next()) { ok = false; continue; } }
            Image p = scaler.picture(film, shape);
            std::lock_guard lk(mu);
            if (wanted == open_for) ready.push_back(std::move(p));
        }
    }
};
Player &player() { static Player *p = new Player; return *p; }  // its thread may outlive every static

std::string file_name(std::string track) { for (char &c : track) c = char(toupper((unsigned char)c)); return track; }

}  // namespace

void set_folder(const std::string &video_folder) { player().folder = video_folder; }

bool has(const std::string &track) {
    Player &p = player();
    if (track.empty() || p.folder.empty()) return false;
    const auto it = p.known.find(track);
    if (it != p.known.end()) return it->second;
    std::error_code ec;
    return p.known[track] = track.find_first_of("/\\.") == std::string::npos && std::filesystem::exists(p.folder + "/" + file_name(track) + ".M2V", ec);
}

uint32_t play(const std::string &track, float aspect) {
    Player &p = player();
    if (!has(track)) return 0;
    const std::string want = file_name(track);
    const uint64_t now = platform_time_us();
    Image next{};
    {
        std::lock_guard lk(p.mu);
        if (p.wanted != want) { p.wanted = want; p.ready.clear(); p.due = 0; }
        p.aspect = std::clamp(aspect, 1.0f, 4.0f);
        if (!p.ready.empty() && now >= p.due) {
            next = std::move(p.ready.front());
            p.ready.pop_front();
            p.due = p.due && now - p.due < 100000 ? p.due + 33367 : now + 33367;  // 29.97 a second
        }
        if (!p.started) { p.started = true; std::thread([&p] { p.run(); }).detach(); }
    }
    p.cv.notify_one();
    if (!next.px.empty()) { p.tex = overlay_set_texture(p.tex, next.w, next.h, std::move(next.px)); p.showing = want; }
    return p.showing == want ? p.tex : 0;
}

bool still(const std::string &spot, std::vector<uint8_t> &rgba, int &w, int &h) {
    const size_t at = spot.find('@');
    if (at == std::string::npos || spot.find_first_of("/\\.") != std::string::npos) return false;
    std::ifstream in(host_path(g_game_root + "/DATA/VIDEO/" + spot.substr(0, at) + ".PSS"), std::ios::binary);
    in.seekg(std::streamoff(std::strtoull(spot.c_str() + at + 1, nullptr, 10)));
    std::vector<uint8_t> file(768u << 10), film;  // the key frame, and the start of the next to know where it ends
    in.read(reinterpret_cast<char *>(file.data()), std::streamsize(file.size()));
    file.resize(size_t(std::max<std::streamsize>(in.gcount(), 0)));
    for (size_t p = 0; p + 14 < file.size() && !file[p] && !file[p + 1] && file[p + 2] == 1;) {  // the picture's packets; sound and the rest are skipped
        const uint8_t id = file[p + 3];
        if (id == 0xBA) { p += 14 + (file[p + 13] & 7); continue; }
        const size_t end = std::min(p + 6 + (size_t(file[p + 4]) << 8 | file[p + 5]), file.size());
        if (id == 0xE0) if (const size_t from = p + 9 + file[p + 8]; from < end) film.insert(film.end(), file.begin() + long(from), file.begin() + long(end));
        p = end;
    }
    Decoder d;
    if (!d.still(std::move(film)) || d.width() < 64 || d.height() < 64) return false;
    // The outermost lines are black or half drawn. Two moments share the picture line by line: where a line does not fit
    // between its neighbours, it is made from them.
    const int x0 = 8, y0 = 4, stride = (d.width() + 15) / 16 * 16;
    w = d.width() - 16, h = d.height() - 10;
    rgba.resize(size_t(w) * size_t(h) * 4);
    for (int y = 0; y < h; ++y) {
        const uint8_t *here = d.luma() + (y + y0) * stride, *over = here - stride, *under = here + stride;
        const float cy = float(y + y0) * 0.5f - 0.25f;
        const int c0 = int(cy);
        const float fy = cy - float(c0);
        for (int x = 0; x < w; ++x) {
            const int sx = x + x0, a = over[sx], b = under[sx], v = here[sx], c = sx / 2, c2 = c + (sx & 1);
            const float l = float((y & 1) && (v - a) * (v - b) > 60 ? (a + b) / 2 : v);
            const auto mix = [&](const uint8_t *plane) {
                const uint8_t *r0 = plane + c0 * (stride / 2), *r1 = r0 + stride / 2;
                return (float(r0[c] + r0[c2]) * (1 - fy) + float(r1[c] + r1[c2]) * fy) * 0.5f - 128;
            };
            const float cb = mix(d.cb()), cr = mix(d.cr()), g = (l - 16) * 1.1644f;
            uint8_t *out = &rgba[(size_t(y) * size_t(w) + size_t(x)) * 4];
            out[0] = clip(int(g + 1.5960f * cr + 0.5f));
            out[1] = clip(int(g - 0.3918f * cb - 0.8130f * cr + 0.5f));
            out[2] = clip(int(g + 2.0172f * cb + 0.5f));
            out[3] = 255;
        }
    }
    return true;
}

}  // namespace track_film
