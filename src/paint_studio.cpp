// paint_studio.cpp - Native C++20 3D Paint Studio core engine, BVH raycaster,
// 2K/4K/8K non-destructive layer compositor, self-contained PNG codec & SHA-256,
// and cross-platform 2026 livery store.
#include "added_car_files.h"
#include "paint_studio.h"
#include "paint_projection.h"
#include "paint_sheet.h"
#include "vinyl_library.h"
#include "paint_group_store.h"
#include "paint_png.h"
#include "paint_network_raster.h"
#include "paint_uv_domain.h"
#include "native_garage_appearance.h"
#define EOD_CAREER_TRACE_HOST_ONLY
#include "career_trace.h"

#include "cooker/retail_formats.h"
#include "core/host_file.h"
#include "render/native_renderer.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <climits>
#include <limits>
#include <mutex>
#include <locale>
#include <numeric>
#include <span>
#include <utility>
#include <sstream>

namespace paint_studio {

namespace {

constexpr float kPi = 3.14159265358979323846f;
constexpr float kDegToRad = kPi / 180.0f;

// ============================================================================
// Small math helpers
// ============================================================================

inline float clampf(float v, float lo, float hi) {
    return std::max(lo, std::min(hi, v));
}

inline uint8_t clamp_u8(float v) {
    if (v <= 0.0f) return 0;
    if (v >= 255.0f) return 255;
    return static_cast<uint8_t>(v + 0.5f);
}

inline void v3_sub(const float a[3], const float b[3], float out[3]) {
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

inline float v3_dot(const float a[3], const float b[3]) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

inline void v3_cross(const float a[3], const float b[3], float out[3]) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

inline float v3_len(const float a[3]) {
    return std::sqrt(v3_dot(a, a));
}

inline void v3_norm(float a[3]) {
    const float l = v3_len(a);
    if (l > 1e-8f) {
        const float inv = 1.0f / l;
        a[0] *= inv;
        a[1] *= inv;
        a[2] *= inv;
    }
}

inline std::string to_lower_ascii(std::string_view sv) {
    std::string out;
    out.reserve(sv.size());
    for (char c : sv) {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    return out;
}

inline std::string sanitize_stem(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        const unsigned char uc = static_cast<unsigned char>(c);
        if (std::isalnum(uc) || c == '_' || c == '-') {
            out.push_back(static_cast<char>(std::tolower(uc)));
        }
    }
    return out.empty() ? "unknown_car" : out;
}

bool valid_design_id(std::string_view id) {
    return !id.empty() && id.size() <= 160 &&
        std::all_of(id.begin(), id.end(), [](unsigned char c) {
            return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                   (c >= '0' && c <= '9') || c == '_' || c == '-';
        });
}

std::string revision_id() {
    return "design_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) +
           "_" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
}

inline std::string archive_name_83(const std::string &stem) {
    if (stem.size() <= 8) return stem;
    return stem.substr(0, 6) + "_1";
}

// Deterministic 2D hash noise for Metallic/Matte/Rust procedural finishes.
inline uint32_t hash_u32(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7FEB352Du;
    x ^= x >> 15;
    x *= 0x846CA68Bu;
    x ^= x >> 16;
    return x;
}

inline float hash2f(int x, int y, uint32_t seed = 0) {
    const uint32_t h = hash_u32(static_cast<uint32_t>(x) * 374761393u +
                                static_cast<uint32_t>(y) * 668265263u + seed * 1442695041u);
    return static_cast<float>(h & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
}

inline float value_noise_2d(float x, float y, uint32_t seed = 0) {
    const int xi = static_cast<int>(std::floor(x));
    const int yi = static_cast<int>(std::floor(y));
    const float fx = x - static_cast<float>(xi);
    const float fy = y - static_cast<float>(yi);
    const float ux = fx * fx * (3.0f - 2.0f * fx);
    const float uy = fy * fy * (3.0f - 2.0f * fy);
    const float a = hash2f(xi, yi, seed);
    const float b = hash2f(xi + 1, yi, seed);
    const float c = hash2f(xi, yi + 1, seed);
    const float d = hash2f(xi + 1, yi + 1, seed);
    return (a * (1.0f - ux) + b * ux) * (1.0f - uy) + (c * (1.0f - ux) + d * ux) * uy;
}

inline float fbm_2d(float x, float y) {
    float sum = 0.0f;
    float amp = 0.5f;
    float freq = 1.0f;
    for (int i = 0; i < 4; ++i) {
        sum += amp * value_noise_2d(x * freq, y * freq, static_cast<uint32_t>(i * 17 + 3));
        freq *= 2.03f;
        amp *= 0.5f;
    }
    return sum;
}

// ============================================================================
// Self-contained FIPS 180-4 SHA-256
// ============================================================================

std::string sha256_hex(const uint8_t *data, size_t len) {
    static constexpr uint32_t K[64] = {
        0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
        0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
        0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
        0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
        0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
        0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
        0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
        0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
    };
    uint32_t H[8] = {
        0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
        0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u
    };
    auto rotr = [](uint32_t x, uint32_t n) -> uint32_t { return (x >> n) | (x << (32u - n)); };
    auto process_block = [&](const uint8_t block[64]) {
        uint32_t w[64];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<uint32_t>(block[i * 4]) << 24) |
                   (static_cast<uint32_t>(block[i * 4 + 1]) << 16) |
                   (static_cast<uint32_t>(block[i * 4 + 2]) << 8) |
                   static_cast<uint32_t>(block[i * 4 + 3]);
        }
        for (int i = 16; i < 64; ++i) {
            const uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a = H[0], b = H[1], c = H[2], d = H[3];
        uint32_t e = H[4], f = H[5], g = H[6], h = H[7];
        for (int i = 0; i < 64; ++i) {
            const uint32_t S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
            const uint32_t ch = (e & f) ^ ((~e) & g);
            const uint32_t temp1 = h + S1 + ch + K[i] + w[i];
            const uint32_t S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
            const uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            const uint32_t temp2 = S0 + maj;
            h = g; g = f; f = e; e = d + temp1;
            d = c; c = b; b = a; a = temp1 + temp2;
        }
        H[0] += a; H[1] += b; H[2] += c; H[3] += d;
        H[4] += e; H[5] += f; H[6] += g; H[7] += h;
    };

    size_t off = 0;
    while (off + 64 <= len) {
        process_block(data + off);
        off += 64;
    }
    uint8_t tail[128] = {};
    const size_t rem = len - off;
    if (rem > 0) std::memcpy(tail, data + off, rem);
    tail[rem] = 0x80u;
    const size_t total_tail = (rem < 56) ? 64 : 128;
    const uint64_t bit_len = static_cast<uint64_t>(len) * 8u;
    for (int i = 0; i < 8; ++i) {
        tail[total_tail - 1 - i] = static_cast<uint8_t>((bit_len >> (i * 8)) & 0xFFu);
    }
    process_block(tail);
    if (total_tail == 128) process_block(tail + 64);

    static constexpr char kHex[] = "0123456789abcdef";
    std::string out(64, '0');
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            out[i * 8 + j] = kHex[(H[i] >> ((7 - j) * 4)) & 0xFu];
        }
    }
    return out;
}

using paint_png::write_png_rgba;

using paint_png::read_png_rgba;

// Visits every texel a triangle samples in a w x h texture, wrapping repeats.
template <class Visit>
void raster_uv_triangle(const MeshTriangle &t, uint32_t w, uint32_t h, Visit &&visit) {
    const auto [u0, u1] = std::minmax({t.uv[0][0], t.uv[1][0], t.uv[2][0]});
    const auto [v0, v1] = std::minmax({t.uv[0][1], t.uv[1][1], t.uv[2][1]});
    if (w < 2 || h < 2 || !std::isfinite(u0 + u1 + v0 + v1)) return;
    const float ou = std::floor(u0 + 1e-4f), ov = std::floor(v0 + 1e-4f);
    const int x0 = std::max(0, int(std::floor((u0 - ou) * float(w - 1)))), x1 = std::min(int(w) - 1, int(std::ceil((u1 - ou) * float(w - 1))));
    const int y0 = std::max(0, int(std::floor((v0 - ov) * float(h - 1)))), y1 = std::min(int(h) - 1, int(std::ceil((v1 - ov) * float(h - 1))));
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        projection::V3 b;
        if (projection::bary(t, float(x) / float(w - 1) + ou, float(y) / float(h - 1) + ov, b)) visit(size_t(y) * w + size_t(x), b);
    }
}

// A repaint throws the factory picture away. What it puts back is a clean
// details layer (lamps, grille slots, vents, handles), because the
// retail cars draw those into the same picture as the paint, rust and dirt.
struct CleanCoat {
    uint32_t width=0,height=0;
    std::vector<uint8_t> rust;     // factory rust, for players who keep it
    std::vector<uint8_t> details;  // RGBA, alpha 0 where only paint shows
    std::vector<uint8_t> lamps;    // 255 on the front and rear details, which wraps leave clear
};
// Lamps, grilles and roof signs whose picture is too close to the bodywork
// around it to be found by comparison. Texels, end exclusive.
struct MarkedDetail { std::string_view stem; uint8_t x0,y0,x1,y1; float tone; bool colour; };
constexpr MarkedDetail kMarkedDetails[]={
    {"algar",86,7,125,14,.6f,false},
    {"ambulance",45,10,51,18,1.f,true},{"ambulance",45,23,51,32,1.f,true},{"ambulance",45,37,51,45,1.f,true},
    {"ambulance",166,32,220,36,1.f,false},{"ambulance",172,36,214,43,1.f,false},
    {"copcar",205,76,225,108,1.f,true},
    {"durand",3,7,61,14,.6f,false},{"durand",66,4,93,10,.6f,false},{"durand",99,4,126,10,.6f,false},
    {"fillmore",196,47,208,81,.8f,false},
    {"guerilla",70,4,128,13,.6f,false},
    {"hearse",175,108,233,123,1.f,false},
    {"moth",93,4,135,13,.5f,false},
    {"rocket",6,7,21,11,.6f,false},{"rocket",44,7,60,11,.6f,false},
    {"rocket",69,3,95,10,.5f,false},{"rocket",102,3,127,10,.5f,false},
    {"taxi",63,54,75,77,1.f,true},
};
// used: 1 where the body mesh samples the picture (the rest is packing filler),
// 2 on its front and rear faces, the only places lamps and grilles live.
// mirror: the texel on the opposite side of the car, or itself.
// clean_livery: an added car. Its sheet has no rust, and dark shapes on its sides are artwork, not trim.
CleanCoat derive_clean_coat(const std::vector<std::vector<uint8_t>>& paints,uint32_t w,uint32_t h,
                            const std::vector<uint8_t>& used,const std::vector<uint32_t>& mirror,
                            std::string_view stem,const std::vector<uint8_t>& factory,bool clean_livery) {
    CleanCoat out;
    const size_t n=paints.size(),count=size_t(w)*h;
    if(!n||!count||used.size()!=count||mirror.size()!=count)return out;
    const auto luma=[](const auto* p){return (54*p[0]+183*p[1]+19*p[2])/256.f;};
    const auto is_warm=[](const auto* s){return s[0]>s[1]+6&&s[1]+2>=s[2]&&float(s[0]-s[2])>.25f*s[0]&&float(s[0]-s[2])<.72f*s[0];};
    const auto median=[](std::vector<float>& v,size_t num=1,size_t den=2){
        const auto at=v.begin()+(v.size()-1)*num/den;std::nth_element(v.begin(),at,v.end());return *at;};
    std::vector<float> scratch;
    // Normalise every job by its own coat brightness, then take the middle of
    // the set. Numbers, stripes and lettering only appear on a few jobs.
    std::vector<float> level(count),chroma(count),spread(count);std::vector<uint8_t> warm(count);
    std::vector<std::array<float,3>> colour(count);
    std::vector<float> mids(n);
    for(size_t i=0;i<n;++i){
        scratch.clear();for(size_t k=0;k<count;++k)if(used[k])scratch.push_back(luma(&paints[i][k*4]));
        if(scratch.empty())return out;
        mids[i]=std::max(12.f,median(scratch));
    }
    for(size_t k=0;k<count;++k){
        size_t votes=0;scratch.clear();
        for(size_t i=0;i<n;++i){const auto* p=&paints[i][k*4];scratch.push_back(luma(p)/mids[i]);votes+=is_warm(p);}
        level[k]=median(scratch);warm[k]=votes*2>n;
        // Paint changes colour between jobs; lamps, glass and metal do not.
        for(int c=0;c<3;++c){
            float mean=0,var=0;for(const auto& p:paints)mean+=p[k*4+c]/float(n);
            for(const auto& p:paints)var+=(p[k*4+c]-mean)*(p[k*4+c]-mean)/float(n);
            spread[k]+=var;
        }
        for(int c=0;c<3;++c){scratch.clear();for(const auto& p:paints)scratch.push_back(p[k*4+c]);colour[k][c]=median(scratch);}
        const auto [low,high]=std::minmax_element(colour[k].begin(),colour[k].end());chroma[k]=*high-*low;
    }
    // A car's face is symmetrical and dirt is not: judge both halves together.
    {
        const auto l=level,c=chroma,s=spread;const auto r=warm;const auto t=colour;
        for(size_t k=0;k<count;++k)if(const size_t m=mirror[k];m!=k){
            level[k]=.5f*(l[k]+l[m]);chroma[k]=.5f*(c[k]+c[m]);spread[k]=.5f*(s[k]+s[m]);warm[k]=r[k]&&r[m];
            for(int i=0;i<3;++i)colour[k][i]=.5f*(t[k][i]+t[m][i]);
        }
    }
    const auto window=[&](size_t k,int radius,auto&& visit){
        const int x=int(k%w),y=int(k/w);
        for(int dy=-radius;dy<=radius;++dy)for(int dx=-radius;dx<=radius;++dx){
            const int nx=x+dx,ny=y+dy;
            if(nx>=0&&ny>=0&&nx<int(w)&&ny<int(h)){const size_t q=size_t(ny)*w+size_t(nx);if(used[q])visit(q);}
        }
    };
    // Bodywork is bright; a lamp, slot or vent is a compact shape well below
    // the bodywork around it. Rust, grime and arch shadows are either warm,
    // large, or run off the edge of the panel.
    std::vector<float> around(count,1.f);
    for(size_t k=0;k<count;++k){
        if(!used[k])continue;
        scratch.clear();window(k,10,[&](size_t q){scratch.push_back(level[q]);});
        around[k]=median(scratch,3,4);
    }
    const bool few=n<5;  // too few jobs to tell paint from trim, so only trust clear shapes
    std::vector<uint8_t> keep(count),seen(count);std::vector<size_t> shape;
    const auto dark=[&](size_t k){return used[k]&&(!clean_livery||used[k]==2)&&level[k]<std::min(.42f,.5f*around[k])&&!(used[k]!=2&&warm[k]&&chroma[k]>26.f)&&
        !(few&&chroma[k]>std::max(10.f,.4f**std::max_element(colour[k].begin(),colour[k].end())));};
    const auto collect=[&](auto&& wanted,auto&& accept){
        std::fill(seen.begin(),seen.end(),0);
        for(size_t k=0;k<count;++k){
            if(seen[k]||!wanted(k))continue;
            shape.assign(1,k);seen[k]=1;size_t border=0,edge=0;
            int left=int(w),right=0,top=int(h),bottom=0;
            for(size_t i=0;i<shape.size();++i){
                const int x=int(shape[i]%w),y=int(shape[i]/w);
                left=std::min(left,x);right=std::max(right,x);top=std::min(top,y);bottom=std::max(bottom,y);
                for(auto [dx,dy]:{std::pair{1,0},{-1,0},{0,1},{0,-1}}){
                    const int nx=x+dx,ny=y+dy;++edge;
                    if(nx<0||ny<0||nx>=int(w)||ny>=int(h)){++border;continue;}
                    const size_t q=size_t(ny)*w+size_t(nx);
                    if(!used[q])++border;
                    else if(wanted(q)){--edge;if(!seen[q]){seen[q]=1;shape.push_back(q);}}
                }
            }
            if(accept(edge?float(border)/float(edge):1.f,float(shape.size())/float((right-left+1)*(bottom-top+1))))
                for(size_t q:shape)keep[q]=1;
        }
    };
    collect(dark,[&](float border,float solid){
        const size_t size=shape.size();
        return size>=3&&size*50<count&&border<.3f&&(!few||(solid>.55f&&size*300<count));
    });
    // On the front and rear, keep the whole unit around those shapes: bezel,
    // bars, lens and all.
    if(!few){
        std::vector<float> steady(count);
        for(size_t k=0;k<count;++k)if(used[k]==2){
            scratch.clear();window(k,1,[&](size_t q){scratch.push_back(std::sqrt(spread[q])/(level[q]*70.f+14.f));});
            steady[k]=median(scratch);
        }
        const auto slots=keep;
        collect([&](size_t k){return used[k]==2&&(slots[k]||steady[k]<.13f);},[&](float,float){
            const auto inside=size_t(std::count_if(shape.begin(),shape.end(),[&](size_t q){return slots[q]!=0;}));
            return inside>=6&&shape.size()*28<count;
        });
    }
    {
        const auto half=keep;
        for(size_t k=0;k<count;++k)if(used[k]==2&&half[mirror[k]])keep[k]=1;
    }
    // Close pinholes and round off ragged edges on lamps and grilles.
    for(int pass=0;pass<3;++pass){
        const auto before=keep;
        for(size_t k=0;k<count;++k){
            if(used[k]!=2)continue;
            int on=0,all=0;window(k,2,[&](size_t q){on+=before[q];++all;});
            keep[k]=on*2>all;
        }
    }
    // Details come back as clean neutral metal, glass and shadow, with the
    // brown and the speckle taken out.
    out.width=w;out.height=h;out.rust.resize(count);out.details.assign(count*4,0);out.lamps.assign(count,0);
    for(size_t k=0;k<count;++k){
        out.rust[k]=!clean_livery&&warm[k]&&chroma[k]>14.f?255:0;
        if(!keep[k])continue;
        scratch.clear();window(k,1,[&](size_t q){if(keep[q])scratch.push_back(luma(colour[q].data()));});
        const float y=.5f*luma(colour[k].data())+.5f*median(scratch);
        for(int c=0;c<3;++c)out.details[k*4+c]=clamp_u8(y);
        out.details[k*4+3]=255;
        out.lamps[k]=used[k]==2?255:0;
    }
    if(w==256&&h==128&&factory.size()==count*4)for(const auto& mark:kMarkedDetails){
        if(mark.stem!=stem)continue;
        for(int y=mark.y0;y<mark.y1;++y)for(int x=mark.x0;x<mark.x1;++x){
            const size_t k=size_t(y)*w+size_t(x);
            const float grey=luma(colour[k].data())*mark.tone;
            for(int c=0;c<3;++c)out.details[k*4+c]=mark.colour?factory[k*4+c]:clamp_u8(grey);
            out.details[k*4+3]=255;out.rust[k]=0;out.lamps[k]=255;
        }
    }
    return out;
}

std::vector<uint8_t> resample_rgba_bilinear(const uint8_t *src, uint32_t sw, uint32_t sh,
                                            uint32_t dw, uint32_t dh, const Studio::Parallel &parallel = {}) {
    std::vector<uint8_t> dst(static_cast<size_t>(dw) * static_cast<size_t>(dh) * 4u, 0);
    if (!src || sw == 0 || sh == 0 || dw == 0 || dh == 0) return dst;
    if (sw == dw && sh == dh) {
        std::memcpy(dst.data(), src, dst.size());
        return dst;
    }
    const float sx_scale = static_cast<float>(sw) / static_cast<float>(dw);
    const float sy_scale = static_cast<float>(sh) / static_cast<float>(dh);
    const auto row = [&](size_t y) {
        const float fy = (static_cast<float>(y) + 0.5f) * sy_scale - 0.5f;
        const int y0 = std::clamp(static_cast<int>(std::floor(fy)), 0, static_cast<int>(sh) - 1);
        const int y1 = std::min(y0 + 1, static_cast<int>(sh) - 1);
        const float wy = clampf(fy - static_cast<float>(y0), 0.0f, 1.0f);
        for (uint32_t x = 0; x < dw; ++x) {
            const float fx = (static_cast<float>(x) + 0.5f) * sx_scale - 0.5f;
            const int x0 = std::clamp(static_cast<int>(std::floor(fx)), 0, static_cast<int>(sw) - 1);
            const int x1 = std::min(x0 + 1, static_cast<int>(sw) - 1);
            const float wx = clampf(fx - static_cast<float>(x0), 0.0f, 1.0f);

            const uint8_t *p00 = src + (static_cast<size_t>(y0) * sw + static_cast<size_t>(x0)) * 4u;
            const uint8_t *p10 = src + (static_cast<size_t>(y0) * sw + static_cast<size_t>(x1)) * 4u;
            const uint8_t *p01 = src + (static_cast<size_t>(y1) * sw + static_cast<size_t>(x0)) * 4u;
            const uint8_t *p11 = src + (static_cast<size_t>(y1) * sw + static_cast<size_t>(x1)) * 4u;

            uint8_t *out = dst.data() + (static_cast<size_t>(y) * dw + static_cast<size_t>(x)) * 4u;
            for (int c = 0; c < 4; ++c) {
                const float top = static_cast<float>(p00[c]) * (1.0f - wx) + static_cast<float>(p10[c]) * wx;
                const float bot = static_cast<float>(p01[c]) * (1.0f - wx) + static_cast<float>(p11[c]) * wx;
                out[c] = clamp_u8(top * (1.0f - wy) + bot * wy);
            }
        }
    };
    if (parallel) parallel(dh, row);
    else for (size_t y = 0; y < dh; ++y) row(y);
    return dst;
}

// ============================================================================
// Minimal JSON escaper & recursive-descent parser (for design.json & bindings)
// ============================================================================

std::string json_escape(std::string_view s) {
    std::string out;
    out.reserve(s.size() + 2);
    out.push_back('"');
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20u) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned char>(c));
                    out += buf;
                } else {
                    out.push_back(c);
                }
                break;
        }
    }
    out.push_back('"');
    return out;
}

struct JsonVal {
    enum Type { Null, Bool, Number, String, Array, Object } type = Null;
    bool b = false;
    double num = 0.0;
    std::string str;
    std::vector<JsonVal> arr;
    std::vector<std::pair<std::string, JsonVal>> obj;

    const JsonVal *find(std::string_view key) const {
        if (type != Object) return nullptr;
        for (const auto &kv : obj) {
            if (kv.first == key) return &kv.second;
        }
        return nullptr;
    }
    std::string as_str(const std::string &def = {}) const { return type == String ? str : def; }
    double as_num(double def = 0.0) const { return type == Number ? num : def; }
    bool as_bool(bool def = false) const { return type == Bool ? b : def; }
};

struct JsonParser {
    const char *p = nullptr;
    const char *end = nullptr;

    void skip_ws() {
        while (p < end && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')) ++p;
    }

    bool parse_string(std::string &out) {
        skip_ws();
        if (p >= end || *p != '"') return false;
        ++p;
        out.clear();
        while (p < end && *p != '"') {
            if (*p == '\\') {
                ++p;
                if (p >= end) return false;
                switch (*p) {
                    case '"':  out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/':  out.push_back('/'); break;
                    case 'n':  out.push_back('\n'); break;
                    case 'r':  out.push_back('\r'); break;
                    case 't':  out.push_back('\t'); break;
                    case 'u':
                        if (p + 4 < end) {
                            unsigned code = 0;
                            for (int i = 1; i <= 4; ++i) {
                                code <<= 4;
                                const char h = p[i];
                                if (h >= '0' && h <= '9') code |= static_cast<unsigned>(h - '0');
                                else if (h >= 'a' && h <= 'f') code |= static_cast<unsigned>(h - 'a' + 10);
                                else if (h >= 'A' && h <= 'F') code |= static_cast<unsigned>(h - 'A' + 10);
                            }
                            out.push_back(static_cast<char>(code & 0xFFu));
                            p += 4;
                        }
                        break;
                    default: out.push_back(*p); break;
                }
                ++p;
            } else {
                out.push_back(*p++);
            }
        }
        if (p >= end || *p != '"') return false;
        ++p;
        return true;
    }

    bool parse_value(JsonVal &v) {
        skip_ws();
        if (p >= end) return false;
        if (*p == '"') {
            v.type = JsonVal::String;
            return parse_string(v.str);
        }
        if (*p == '{') {
            v.type = JsonVal::Object;
            ++p;
            skip_ws();
            if (p < end && *p == '}') { ++p; return true; }
            for (;;) {
                std::string k;
                if (!parse_string(k)) return false;
                skip_ws();
                if (p >= end || *p != ':') return false;
                ++p;
                JsonVal child;
                if (!parse_value(child)) return false;
                v.obj.emplace_back(std::move(k), std::move(child));
                skip_ws();
                if (p < end && *p == ',') { ++p; continue; }
                if (p < end && *p == '}') { ++p; return true; }
                return false;
            }
        }
        if (*p == '[') {
            v.type = JsonVal::Array;
            ++p;
            skip_ws();
            if (p < end && *p == ']') { ++p; return true; }
            for (;;) {
                JsonVal child;
                if (!parse_value(child)) return false;
                v.arr.push_back(std::move(child));
                skip_ws();
                if (p < end && *p == ',') { ++p; continue; }
                if (p < end && *p == ']') { ++p; return true; }
                return false;
            }
        }
        if (end - p >= 4 && std::memcmp(p, "true", 4) == 0) {
            v.type = JsonVal::Bool; v.b = true; p += 4; return true;
        }
        if (end - p >= 5 && std::memcmp(p, "false", 5) == 0) {
            v.type = JsonVal::Bool; v.b = false; p += 5; return true;
        }
        if (end - p >= 4 && std::memcmp(p, "null", 4) == 0) {
            v.type = JsonVal::Null; p += 4; return true;
        }
        char *num_end = nullptr;
        const double val = std::strtod(p, &num_end);
        if (num_end == p) return false;
        v.type = JsonVal::Number;
        v.num = val;
        p = num_end;
        return true;
    }
};

bool parse_json(std::string_view text, JsonVal &out) {
    JsonParser parser{text.data(), text.data() + text.size()};
    return parser.parse_value(out);
}

bool read_text_file(const std::filesystem::path &p, std::string &out) {
    std::ifstream in(p, std::ios::binary);
    if (!in) return false;
    std::ostringstream ss;
    ss << in.rdbuf();
    out = ss.str();
    return true;
}

bool write_text_file(const std::filesystem::path &p, const std::string &text) {
    std::ofstream out(p, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
    return static_cast<bool>(out);
}

// Case-insensitive path lookup under root for retail DATA/CAR/... and DATA/RES/...
bool find_case_insensitive_file(const std::filesystem::path &root,
                                std::initializer_list<std::string_view> components,
                                std::filesystem::path &out) {
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::path cur = root;
    if (!fs::exists(cur, ec)) return false;

    for (std::string_view comp : components) {
        const fs::path exact = cur / host_path(comp);
        if (fs::exists(exact, ec)) {
            cur = exact;
            continue;
        }
        const std::string want = to_lower_ascii(comp);
        bool matched = false;
        for (fs::directory_iterator it(cur, ec), end; !ec && it != end; it.increment(ec)) {
            if (to_lower_ascii(host_path_utf8(it->path().filename())) == want) {
                cur = it->path();
                matched = true;
                break;
            }
        }
        if (!matched) return false;
    }
    if (!fs::is_regular_file(cur, ec)) return false;
    out = cur;
    return true;
}

// Filter out wheels, tires, shadow proxies, and collision shells; keep 100% of body panels.
bool is_excluded_car_part(std::string_view name) {
    const std::string low = to_lower_ascii(name);
    static constexpr std::string_view kExcluded[] = {
        "wheel", "tire", "tyre", "rim", "hubcap",
        "shadow", "shad", "shdw", "proxy", "coll", "bbox"
    };
    for (std::string_view tok : kExcluded) {
        if (low.find(tok) != std::string::npos) return true;
    }
    return false;
}

// Procedural finish color evaluator at pixel (x, y) with UV (u, v).
void eval_finish_pixel(FinishKind finish, uint32_t base_rgba,
                       uint32_t x, uint32_t y, float u, float v,
                       uint8_t out[4]) {
    const float br = static_cast<float>(rgba_r(base_rgba));
    const float bg = static_cast<float>(rgba_g(base_rgba));
    const float bb = static_cast<float>(rgba_b(base_rgba));
    const uint8_t ba = rgba_a(base_rgba);

    switch (finish) {
        case FinishKind::Solid:  // metal flakes and pearl come from the light on them, not from the picture
        default:
            out[0] = rgba_r(base_rgba);
            out[1] = rgba_g(base_rgba);
            out[2] = rgba_b(base_rgba);
            out[3] = ba;
            return;

        case FinishKind::Matte: {
            const float lum = 0.299f * br + 0.587f * bg + 0.114f * bb;
            const float sat = 0.82f;
            const float dim = 0.90f;
            out[0] = clamp_u8((lum + (br - lum) * sat) * dim);
            out[1] = clamp_u8((lum + (bg - lum) * sat) * dim);
            out[2] = clamp_u8((lum + (bb - lum) * sat) * dim);
            out[3] = ba;
            return;
        }

        case FinishKind::Chrome: {
            const float band = std::sin(v * kPi * 4.0f + std::sin(u * kPi * 2.0f) * 0.5f);
            const float env = clampf(0.55f + 0.45f * band, 0.15f, 1.0f);
            const float mirror = env * 255.0f;
            out[0] = clamp_u8(mirror * 0.72f + br * 0.28f);
            out[1] = clamp_u8(mirror * 0.74f + bg * 0.26f);
            out[2] = clamp_u8(mirror * 0.78f + bb * 0.22f);
            out[3] = ba;
            return;
        }

        case FinishKind::Rust: {
            const float n = fbm_2d(u * 14.0f, v * 14.0f);
            const float edge_bias = clampf(v * 0.35f, 0.0f, 0.35f);
            const float rust_t = clampf((n + edge_bias - 0.52f) * 3.2f, 0.0f, 1.0f);
            const float dark_n = fbm_2d(u * 32.0f + 7.1f, v * 32.0f + 3.4f);
            const float rr = 112.0f + dark_n * 54.0f;
            const float rg = 50.0f + dark_n * 26.0f;
            const float rb = 24.0f + dark_n * 14.0f;
            out[0] = clamp_u8(br * (1.0f - rust_t) + rr * rust_t);
            out[1] = clamp_u8(bg * (1.0f - rust_t) + rg * rust_t);
            out[2] = clamp_u8(bb * (1.0f - rust_t) + rb * rust_t);
            out[3] = ba;
            return;
        }
    }
}

// Procedural decal/shape coverage in local normalized coordinates lx, ly in [-0.5, 0.5].
// Returns alpha coverage in [0, 1].
float eval_procedural_shape(std::string_view shape, float lx, float ly) {
    if (lx < -0.5f || lx > 0.5f || ly < -0.5f || ly > 0.5f) return 0.0f;

    if (shape == "rect" || shape == "stripe") {
        return 1.0f;
    }
    if (shape == "slant_stripe") {
        const float sx = lx + ly * 0.45f;
        return (std::fabs(sx) <= 0.32f) ? 1.0f : 0.0f;
    }
    if (shape == "circle") {
        const float r2 = lx * lx + ly * ly;
        if (r2 >= 0.25f) return 0.0f;
        const float r = std::sqrt(r2);
        return clampf((0.5f - r) * 40.0f, 0.0f, 1.0f);
    }
    if (shape == "chevron") {
        const float v_shift = std::fabs(lx) * 0.75f - 0.18f;
        const float d = std::fabs(ly - v_shift);
        return (d <= 0.16f) ? 1.0f : 0.0f;
    }
    if (shape == "star") {
        // Intersect the local ray with the alternating outer and inner edges.
        const float theta = std::atan2(lx, -ly);
        float angle = theta < 0.f ? theta + 2.f * kPi : theta;
        const float sector = kPi / 5.f;
        const int index = static_cast<int>(angle / sector);
        const float fraction = angle - index * sector;
        const float r0 = index % 2 == 0 ? .49f : .21f;
        const float r1 = index % 2 == 0 ? .21f : .49f;
        const float edge = r0 * r1 * std::sin(sector) /
                           (r1 * std::sin(sector - fraction) + r0 * std::sin(fraction));
        return std::hypot(lx, ly) <= edge ? 1.f : 0.f;
    }
    if (shape == "checkers") {
        const int x = std::min(7, static_cast<int>((lx + .5f) * 8.f));
        const int y = std::min(3, static_cast<int>((ly + .5f) * 4.f));
        return ((x + y) & 1) == 0 ? 1.f : 0.f;
    }
    if (shape == "hood_vent") {
        // 4 angled louver slats inside a rounded frame
        if (std::fabs(lx) > 0.46f || std::fabs(ly) > 0.46f) return 0.0f;
        const bool border = (std::fabs(lx) > 0.41f || std::fabs(ly) > 0.41f);
        if (border) return 1.0f;
        const float slot = std::fmod((ly + 0.40f) * 5.0f, 1.0f);
        return (slot < 0.45f) ? 0.92f : 0.18f;
    }
    if (shape == "number_plate") {
        // Racing roundel / square plate with crisp double border
        if (std::fabs(lx) > 0.48f || std::fabs(ly) > 0.48f) return 0.0f;
        const bool outer = (std::fabs(lx) > 0.43f || std::fabs(ly) > 0.43f);
        const bool inner_gap = (std::fabs(lx) > 0.39f || std::fabs(ly) > 0.39f);
        if (outer) return 1.0f;
        if (inner_gap) return 0.2f;
        return 0.95f;
    }
    return 1.0f;
}

// Compact block-letter stencil. Text stays semantic and renders from glyph masks at any canvas resolution.
constexpr std::array<std::array<uint8_t, 7>, 37> kStencil = {{
    {14,17,17,17,17,17,14}, {4,12,4,4,4,4,14}, {14,17,1,2,4,8,31},
    {30,1,1,14,1,1,30}, {2,6,10,18,31,2,2}, {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8}, {14,17,17,14,17,17,14},
    {14,17,17,15,1,1,14},
    {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30}, {14,17,16,16,16,17,14},
    {30,17,17,17,17,17,30}, {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15}, {17,17,17,31,17,17,17}, {14,4,4,4,4,4,14},
    {7,2,2,2,18,18,12}, {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17}, {17,25,21,19,17,17,17}, {14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16}, {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30}, {31,4,4,4,4,4,4}, {17,17,17,17,17,17,14},
    {17,17,17,17,17,10,4}, {17,17,17,21,21,27,17}, {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4}, {31,1,2,4,8,16,31}, {10,10,31,10,31,10,10}
}};

bool valid_stencil_text(std::string_view text) {
    return !text.empty() && text.size() <= 64 &&
        std::all_of(text.begin(), text.end(), [](unsigned char c) {
            return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ||
                   (c >= 'a' && c <= 'z') || c == ' ' || c == '#';
        });
}

float stencil_coverage(std::string_view text, const TextStyle &style, float x, float y) {
    if (text.empty() || y < -.5f || y >= .5f) return 0.0f;
    const float glyph_width = style.face == TextFace::Condensed ? 3.5f : 5.f;
    const float stride = glyph_width + style.tracking;
    const float total = stride * static_cast<float>(text.size()) - style.tracking;
    const float used_width = style.width * (style.face == TextFace::Condensed ? .72f : 1.f);
    const float start = style.align == TextAlign::Left ? 0.f : style.align == TextAlign::Right ? 1.f - used_width : (1.f - used_width) * .5f;
    const float column = ((x + .5f - start) / used_width) * total;
    if (column < 0.f || column >= total) return 0.f;
    const int index = static_cast<int>(column / stride);
    const float glyph_column = column - static_cast<float>(index) * stride;
    if (index >= static_cast<int>(text.size()) || glyph_column >= glyph_width) return 0.f;
    const float row_position = (y + .5f) * 7.f;
    const int row = static_cast<int>(row_position);
    const int bit = std::min(4, static_cast<int>(glyph_column * 5.f / glyph_width));
    // The stencil face interrupts the middle of each letter with a narrow bridge.
    if (style.face == TextFace::Stencil && row_position > 3.3f && row_position < 3.65f) return 0.f;
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(text[index])));
    if (c == ' ') return 0.f;
    const int glyph = c == '#' ? 36 : c >= '0' && c <= '9' ? c - '0' : c - 'A' + 10;
    if (row < 0 || row >= 7 || glyph < 0 || glyph >= static_cast<int>(kStencil.size())) return 0.f;
    return (kStencil[glyph][row] & (1u << (4 - bit))) ? 1.f : 0.f;
}

inline void alpha_blend_over(uint8_t dst[4], uint8_t sr, uint8_t sg, uint8_t sb, float sa) {
    if (sa <= 0.0f) return;
    if (sa >= 0.999f) {
        dst[0] = sr;
        dst[1] = sg;
        dst[2] = sb;
        dst[3] = 255;
        return;
    }
    const float inv = 1.0f - sa;
    dst[0] = clamp_u8(static_cast<float>(sr) * sa + static_cast<float>(dst[0]) * inv);
    dst[1] = clamp_u8(static_cast<float>(sg) * sa + static_cast<float>(dst[1]) * inv);
    dst[2] = clamp_u8(static_cast<float>(sb) * sa + static_cast<float>(dst[2]) * inv);
    dst[3] = 255;
}

void draw_line_rgba(std::vector<uint8_t> &rgba, uint32_t w, uint32_t h,
                    int x0, int y0, int x1, int y1, uint32_t color) {
    const uint8_t cr = rgba_r(color), cg = rgba_g(color), cb = rgba_b(color);
    const float ca = static_cast<float>(rgba_a(color)) / 255.0f;
    int dx = std::abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -std::abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        if (x0 >= 0 && x0 < static_cast<int>(w) && y0 >= 0 && y0 < static_cast<int>(h)) {
            uint8_t *px = rgba.data() + (static_cast<size_t>(y0) * w + static_cast<size_t>(x0)) * 4u;
            alpha_blend_over(px, cr, cg, cb, ca);
        }
        if (x0 == x1 && y0 == y1) break;
        const int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

uint32_t fnv1a_32(std::string_view s, uint32_t seed = 2166136261u) {
    uint32_t h = seed;
    for (unsigned char c : s) {
        h ^= c;
        h *= 16777619u;
    }
    return h ? h : 1u;
}

bool ray_aabb_intersect(const float orig[3], const float inv_dir[3],
                        const float bmin[3], const float bmax[3],
                        float t_max, float &out_tmin) {
    float tmin = 0.0f;
    float tmax = t_max;
    for (int i = 0; i < 3; ++i) {
        float t0 = (bmin[i] - orig[i]) * inv_dir[i];
        float t1 = (bmax[i] - orig[i]) * inv_dir[i];
        if (t0 > t1) std::swap(t0, t1);
        tmin = std::max(tmin, t0);
        tmax = std::min(tmax, t1);
        if (tmax < tmin) return false;
    }
    out_tmin = tmin;
    return true;
}

bool ray_triangle_mt(const float orig[3], const float dir[3],
                     const MeshTriangle &tri, float t_max,
                     float &out_t, float &out_b1, float &out_b2) {
    float e1[3], e2[3];
    v3_sub(tri.v[1], tri.v[0], e1);
    v3_sub(tri.v[2], tri.v[0], e2);
    float pvec[3];
    v3_cross(dir, e2, pvec);
    const float det = v3_dot(e1, pvec);
    if (std::fabs(det) < 1e-8f) return false;
    const float inv_det = 1.0f / det;

    float tvec[3];
    v3_sub(orig, tri.v[0], tvec);
    const float u = v3_dot(tvec, pvec) * inv_det;
    if (u < -1e-5f || u > 1.0f + 1e-5f) return false;

    float qvec[3];
    v3_cross(tvec, e1, qvec);
    const float v = v3_dot(dir, qvec) * inv_det;
    if (v < -1e-5f || u + v > 1.0f + 1e-5f) return false;

    const float t = v3_dot(e2, qvec) * inv_det;
    if (t <= 1e-4f || t >= t_max) return false;

    out_t = t;
    out_b1 = clampf(u, 0.0f, 1.0f);
    out_b2 = clampf(v, 0.0f, 1.0f);
    return true;
}

}  // namespace

float procedural_shape_coverage(std::string_view shape, float x, float y) {
    return eval_procedural_shape(shape, x, y);
}

// ============================================================================
// Enum string conversions
// ============================================================================

const char *camera_preset_name(CameraPreset preset) {
    switch (preset) {
        case CameraPreset::Hero34:      return "Hero34";
        case CameraPreset::Left:        return "Left";
        case CameraPreset::Right:       return "Right";
        case CameraPreset::FrontBumper: return "FrontBumper";
        case CameraPreset::RearBumper:  return "RearBumper";
        case CameraPreset::TopRoof:     return "TopRoof";
        case CameraPreset::Hood:        return "Hood";
        default:                        return "Hero34";
    }
}

const char *finish_kind_name(FinishKind finish) {
    switch (finish) {
        case FinishKind::Solid:    return "Solid";
        case FinishKind::Metallic: return "Metallic";
        case FinishKind::Matte:    return "Matte";
        case FinishKind::Pearl:    return "Pearl";
        case FinishKind::Chrome:   return "Chrome";
        case FinishKind::Rust:     return "Rust";
        case FinishKind::Iridescent: return "Iridescent";
        default:                   return "Solid";
    }
}

const char *tool_kind_name(ToolKind tool) {
    switch (tool) {
        case ToolKind::Brush:      return "Brush";
        case ToolKind::Fill:       return "Fill";
        case ToolKind::Decal:      return "Decal";
        case ToolKind::Eyedropper: return "Eyedropper";
        default:                   return "Brush";
    }
}

FinishKind finish_kind_from_name(std::string_view name) {
    const std::string low = to_lower_ascii(name);
    if (low == "metallic") return FinishKind::Metallic;
    if (low == "matte")    return FinishKind::Matte;
    if (low == "pearl")    return FinishKind::Pearl;
    if (low == "chrome")   return FinishKind::Chrome;
    if (low == "rust")     return FinishKind::Rust;
    if (low == "iridescent") return FinishKind::Iridescent;
    return FinishKind::Solid;
}

ToolKind tool_kind_from_name(std::string_view name) {
    const std::string low = to_lower_ascii(name);
    if (low == "fill")       return ToolKind::Fill;
    if (low == "decal")      return ToolKind::Decal;
    if (low == "eyedropper") return ToolKind::Eyedropper;
    return ToolKind::Brush;
}

// ============================================================================
// Studio Singleton & Lifecycle
// ============================================================================

const char *surface_name(PaintSurface surface) {
    return surface == PaintSurface::FrontBumper ? "front_bumper" : surface == PaintSurface::RearBumper ? "rear_bumper" : "body";
}
bool surface_from_name(std::string_view name, PaintSurface &out) {
    for (auto surface : {PaintSurface::Body, PaintSurface::FrontBumper, PaintSurface::RearBumper})
        if (name == surface_name(surface)) { out = surface; return true; }
    return false;
}

static uint8_t read_paint_effect(const JsonVal &object);

namespace {
constexpr const char *kBumperFiles[] = {"front_bumper.png", "rear_bumper.png"};
constexpr const char *kCoatKeys[] = {"front_bumper", "rear_bumper", "rims", "interior"};

// Optional block: a design without it keeps every factory part.
std::string part_coats_json(const PartCoats &coats) {
    std::string out;
    for (int n = 0; n < int(CarPart::Count); ++n) {
        const auto &coat = coats[static_cast<CarPart>(n)];
        if (!coat.painted && !coat.factory) continue;
        out += (out.empty() ? "" : ", ") + ("\"" + std::string(kCoatKeys[n])) + "\": {\"rgba\": " + std::to_string(coat.rgba) +
               ", \"finish\": \"" + finish_kind_name(coat.finish) + "\"";
        if (!coat.painted) out += ", \"factory\": true";
        else if (const auto &m = coat.material; m != material_properties(coat.finish))
            out += ", \"roughness\": " + std::to_string(m.roughness) + ", \"metallic\": " + std::to_string(m.metallic) +
                   ", \"clearcoat\": " + std::to_string(m.clearcoat) + ", \"paint_effect\": " + std::to_string(unsigned(m.effect));
        out += "}";
    }
    return out.empty() ? out : "  \"part_coats\": {" + out + "},\n";
}
bool read_part_coats(const JsonVal &design, PartCoats &coats) {
    coats = {};
    const auto *block = design.find("part_coats");
    if (!block) return true;
    if (block->type != JsonVal::Object) return false;
    for (int n = 0; n < int(CarPart::Count); ++n) {
        const auto *item = block->find(kCoatKeys[n]);
        if (!item) continue;
        const double rgba = item->find("rgba") ? item->find("rgba")->as_num(-1) : -1;
        if (!(rgba >= 0 && rgba <= UINT32_MAX)) return false;
        auto &coat = coats[static_cast<CarPart>(n)];
        if (item->find("factory") && item->find("factory")->as_bool(false)) { coat.factory = true; continue; }
        coat = {true, static_cast<uint32_t>(rgba) | 0xFFu,
            finish_kind_from_name(item->find("finish") ? item->find("finish")->as_str() : "")};
        coat.material = material_properties(coat.finish);
        const auto level = [&](const char *name, float &value, float low) {
            const double read = item->find(name) ? item->find(name)->as_num(value) : value;
            if (std::isfinite(read)) value = clampf(static_cast<float>(read), low, 1.f);
        };
        level("roughness", coat.material.roughness, .05f);
        level("metallic", coat.material.metallic, 0.f);
        level("clearcoat", coat.material.clearcoat, 0.f);
        if (item->find("paint_effect")) coat.material.effect = read_paint_effect(*item);
    }
    return true;
}

// Career numbers its cars 0..129; races list the same cars from here up.
constexpr uint32_t kCareerCarBase = 800, kCareerCars = 130;
// The design a car wears in a seat: the seat's own, one for every seat, or for a
// Career car the one it wears in Career.
const JsonVal *find_binding(const JsonVal &bindings, uint32_t vehicle, int slot) {
    const std::string number = std::to_string(vehicle);
    if (const auto *own = bindings.find(number + ":" + std::to_string(slot))) return own;
    if (const auto *any = bindings.find(number + ":-1")) return any;
    if (slot >= -1 || vehicle < kCareerCarBase || vehicle >= kCareerCarBase + kCareerCars) return nullptr;
    const std::string career = std::to_string(vehicle - kCareerCarBase) + ":";
    for (int garage = 0; garage < 16; ++garage)
        if (const auto *worn = bindings.find(career + std::to_string(garage))) return worn;
    return nullptr;
}

// Races and online read the finished files; only the editor recomposes them.
PartImages saved_part_images(const std::filesystem::path &dir, const JsonVal &design) {
    PartImages parts;
    PartCoats coats;
    if (!read_part_coats(design, coats)) return parts;
    for (int n = 0; n < 2; ++n) {
        auto &image = parts.bumpers[n];
        const auto &coat = coats[static_cast<CarPart>(n)];
        if (!read_png_rgba(host_path_utf8(dir / kBumperFiles[n]), image.width, image.height, image.rgba)) image = {};
        image.pbr = coat.painted;
        if (coat.painted) image.material = coat.material;
    }
    parts.rims = coats.rims.painted;
    parts.rims_rgba = coats.rims.rgba;
    parts.interior = coats.interior.painted;
    parts.interior_rgba = coats.interior.rgba;
    return parts;
}

struct SharedTexture { uint32_t width = 0, height = 0; std::vector<uint8_t> rgba; };
// The four wheel atlases every car shares, in PaintPart::Rim0.. order.
const std::array<SharedTexture, 4> &tyre_textures(const std::string &game_data_root) {
    static std::mutex mutex;
    static std::unordered_map<std::string, std::array<SharedTexture, 4>> cache;
    const std::lock_guard lock(mutex);
    const auto [slot, fresh] = cache.try_emplace(game_data_root);
    if (!fresh) return slot->second;
    std::filesystem::path path;
    eod::cooker::Archive archive;
    std::string error;
    if (!find_case_insensitive_file(host_path(game_data_root), {"DATA", "RES", "RACE.RES"}, path) ||
        !archive.open(path, error, false)) return slot->second;
    for (const auto &entry : archive.entries()) {
        const auto name = to_lower_ascii(entry.name);
        for (size_t n = 0; n < 4; ++n) {
            std::vector<uint8_t> raw;
            eod::cooker::DecodedTexture decoded;
            // Wheels are lit without the body gloss pass, whose alpha is in
            // hardware units (0x80 opaque), so keep the stored alpha as it is.
            if (name != kTyreTextures[n] || !archive.read_member(entry.name, raw) ||
                !eod::cooker::decode_texture(raw.data(), raw.size(), decoded, error, false) ||
                decoded.rgba.size() != size_t(decoded.width) * decoded.height * 4u) continue;
            slot->second[n] = {decoded.width, decoded.height, std::move(decoded.rgba)};
        }
    }
    return slot->second;
}
float luma(const uint8_t *p) { return .299f * p[0] + .587f * p[1] + .114f * p[2]; }
// Only the rim's own batches sample this copy, so tint all of it.
std::vector<uint8_t> tinted_tyre(const SharedTexture &tyre, uint32_t rgba) {
    auto tinted = tyre.rgba;
    for (size_t k = 0; k + 3 < tinted.size(); k += 4) {
        const float shade = clampf(luma(&tinted[k]) / 110.f, .12f, 1.35f);
        tinted[k] = clamp_u8(rgba_r(rgba) * shade);
        tinted[k + 1] = clamp_u8(rgba_g(rgba) * shade);
        tinted[k + 2] = clamp_u8(rgba_b(rgba) * shade);
    }
    return tinted;
}

using Cabins = std::array<SharedTexture, std::size(kInteriorTextures)>;
// The cabin pictures in PaintPart::Interior0.. order, the sharp version where the game has one.
const Cabins &cabin_textures(const std::string &game_data_root) {
    static std::mutex mutex;
    static std::unordered_map<std::string, Cabins> cache;
    const std::lock_guard lock(mutex);
    const auto [slot, fresh] = cache.try_emplace(game_data_root);
    if (!fresh) return slot->second;
    for (const auto &[folder, file] : {std::pair{"RES", "HOBBYSET.RES"}, std::pair{"CAR", "BUS.CAR"}}) {
        std::filesystem::path path;
        eod::cooker::Archive archive;
        std::string error;
        if (!find_case_insensitive_file(host_path(game_data_root), {"DATA", folder, file}, path) || !archive.open(path, error, false)) continue;
        for (size_t n = 0; n < std::size(kInteriorTextures); ++n) {
            const std::string name(kInteriorTextures[n]);
            for (const auto &member : {name.substr(0, name.size() - 1) + "m0", name}) {
                std::vector<uint8_t> raw;
                eod::cooker::DecodedTexture decoded;
                if (!slot->second[n].rgba.empty() || !archive.read_member(member, raw) ||
                    !eod::cooker::decode_texture(raw.data(), raw.size(), decoded, error, false) ||
                    decoded.rgba.size() != size_t(decoded.width) * decoded.height * 4u) continue;
                slot->second[n] = {decoded.width, decoded.height, std::move(decoded.rgba)};
            }
        }
    }
    return slot->second;
}
// Where a cabin picture shows cloth, vinyl, carpet or painted trim, and how fully
// it takes the dye. Gauges, roll cage, bare metal and rust are left out.
struct Trim { float x0, y0, x1, y1, dye; };
std::span<const Trim> cabin_trim(size_t cabin) {
    static constexpr Trim all[] = {{0, 0, .25f, .10f, .85f}, {.25f, 0, 1, .25f, 1}, {0, .10f, .35f, .46f, .8f}, {.43f, .25f, .585f, .46f, 1},
        {.585f, .25f, 1, .46f, .85f}, {.405f, .46f, .705f, .757f, 1}, {.705f, .46f, 1, .757f, .85f},
        {0, .757f, 1, .82f, 1}, {0, .882f, 1, .94f, 1}};
    static constexpr Trim hearse[] = {{0, 0, .74f, .74f, .9f}, {.74f, .14f, 1, .74f, .9f}, {0, .75f, 1, .85f, 1}};
    static constexpr Trim bus[] = {{.35f, .22f, .56f, 1, .7f}, {.56f, .22f, .80f, 1, 1}, {.80f, .22f, 1, 1, .7f}, {.5f, 0, 1, .22f, .7f}};
    static constexpr Trim dash[] = {{0, 0, 1, .225f, 1}, {0, .5f, 1, .73f, 1}, {.38f, .755f, .93f, .915f, 1}};
    static constexpr Trim doors[] = {{0, 0, 1, 1, .9f}};
    switch (cabin) {
    case 0: return all;
    case 1: return hearse;
    case 2: return bus;
    case 3: return dash;
    default: return doors;
    }
}
// Dyes the trim like a retrim would: the folds, shadows and wear of the original
// stay, and any colour comes out as fabric, never glowing or pitch black.
std::vector<uint8_t> dyed_cabin(const SharedTexture &cabin, size_t which, uint32_t rgba) {
    auto dyed = cabin.rgba;
    if (dyed.empty()) return dyed;
    float cloth[3] = {float(rgba_r(rgba)), float(rgba_g(rgba)), float(rgba_b(rgba))};
    const float grey = .299f * cloth[0] + .587f * cloth[1] + .114f * cloth[2];
    for (float &c : cloth) c = 14.f + (grey + (c - grey) * .75f) * .5f;
    for (const auto &trim : cabin_trim(which)) {
        const uint32_t x0 = uint32_t(trim.x0 * cabin.width), x1 = uint32_t(trim.x1 * cabin.width);
        const uint32_t y0 = uint32_t(trim.y0 * cabin.height), y1 = uint32_t(trim.y1 * cabin.height);
        double sum = 0;
        for (uint32_t y = y0; y < y1; ++y)
            for (uint32_t x = x0; x < x1; ++x) sum += luma(&cabin.rgba[(size_t(y) * cabin.width + x) * 4]);
        const float mean = std::max(55.f, float(sum / std::max<double>(1, double(x1 - x0) * (y1 - y0))));
        for (uint32_t y = y0; y < y1; ++y)
            for (uint32_t x = x0; x < x1; ++x) {
                const size_t k = (size_t(y) * cabin.width + x) * 4;
                const float light = luma(&cabin.rgba[k]), shade = std::min(1.6f, light / mean);
                const float dye = trim.dye * std::clamp((light - 14.f) / 26.f, 0.f, 1.f);  // gaps and deep shadow stay black
                for (int c = 0; c < 3; ++c)
                    dyed[k + c] = clamp_u8(cabin.rgba[k + c] * (1.f - dye) + cloth[c] * shade * dye);
            }
    }
    return dyed;
}
// Rims and cabins in PaintPart::Rim0.. and Interior0.. order; empty = factory.
PartImage tinted_part(size_t n, bool cabin, uint32_t rgba, const std::string &game_data_root) {
    const auto &from = cabin ? cabin_textures(game_data_root)[n] : tyre_textures(game_data_root)[n];
    if (from.rgba.empty()) return {};
    return {from.width, from.height, cabin ? dyed_cabin(from, n, rgba) : tinted_tyre(from, rgba), false, {}};
}
}  // namespace

namespace {
void drop_part(uint64_t body, PaintPart part) {
    auto &registry = native_garage::part_liveries;
    if (const auto id = registry.get(body, part)) {
        registry.set(body, part, false);
        native::clear_livery_texture(id);
    }
}

// Empty regions send the whole picture.
void publish_bumper(uint64_t body, size_t n, uint32_t width, uint32_t height, const std::vector<uint8_t> &rgba,
                    bool pbr, const PaintMaterial &material, std::span<const native::LiveryRegion> regions = {}) {
    const auto part = n ? PaintPart::RearBumper : PaintPart::FrontBumper;
    if (rgba.empty()) return drop_part(body, part);
    const auto id = native_garage::part_livery_id(body, part);
    native::upload_livery_texture(id, width, height, rgba.data(), regions);
    native::set_livery_material(id, pbr, material.roughness, material.metallic, material.clearcoat, material.effect);
    native_garage::part_liveries.set(body, part, true);
}

void publish_tinted(uint64_t body, bool cabin, bool painted, uint32_t rgba, const std::string &game_data_root) {
    const size_t count = cabin ? std::size(kInteriorTextures) : std::size(kTyreTextures);
    for (size_t n = 0; n < count; ++n) {
        const auto part = static_cast<PaintPart>(static_cast<unsigned>(cabin ? PaintPart::Interior0 : PaintPart::Rim0) + n);
        if (!painted) { drop_part(body, part); continue; }
        const auto image = tinted_part(n, cabin, rgba, game_data_root);
        if (image.rgba.empty()) continue;
        const auto id = native_garage::part_livery_id(body, part);
        native::upload_livery_texture(id, image.width, image.height, image.rgba.data());
        native_garage::part_liveries.set(body, part, true);
    }
}
}  // namespace

void publish_part_liveries(uint64_t body, const PartImages &parts, const std::string &game_data_root) {
    if (!body) return;
    for (size_t n = 0; n < parts.bumpers.size(); ++n) {
        const auto &image = parts.bumpers[n];
        publish_bumper(body, n, image.width, image.height, image.rgba, image.pbr, image.material);
    }
    publish_tinted(body, false, parts.rims, parts.rims_rgba, game_data_root);
    publish_tinted(body, true, parts.interior, parts.interior_rgba, game_data_root);
}

PartImages network_part_images(paint_network_raster::Parts &&parts) {
    PartImages out;
    for (size_t n = 0; n < 2; ++n) {
        auto &from = parts.bumpers[n];
        const auto &m = from.material;
        out.bumpers[n] = {from.width, from.height, std::move(from.rgba), m[0] != 0,
                          {m[1] / 255.f, m[2] / 255.f, m[3] / 255.f, static_cast<uint8_t>(m[0] ? m[0] - 1 : 0)}};
    }
    out.rims = parts.rims;
    out.rims_rgba = make_rgba(parts.rim_rgb[0], parts.rim_rgb[1], parts.rim_rgb[2]);
    out.interior = parts.interior;
    out.interior_rgba = make_rgba(parts.interior_rgb[0], parts.interior_rgb[1], parts.interior_rgb[2]);
    return out;
}

void clear_part_liveries(uint64_t body) { publish_part_liveries(body, {}, {}); }

Studio &Studio::instance() {
    static Studio s;
    return s;
}

void Studio::set_user_data_root(const std::string &utf8_root) {
    user_data_root_override_ = utf8_root;
}

void Studio::set_game_data_root(const std::string &utf8_root) {
    game_data_root_override_ = utf8_root;
}

std::string Studio::user_data_root() const {
    if (!user_data_root_override_.empty()) return user_data_root_override_;
    if (const char *env = std::getenv("EOD_USER_DATA_DIR"); env && *env) return env;
#if defined(_WIN32)
    if (const char *local_app = std::getenv("LOCALAPPDATA"); local_app && *local_app) {
        return host_path_utf8(host_path(local_app) / "EveOfDestruction");
    }
#elif defined(__APPLE__)
    if (const char *home = std::getenv("HOME"); home && *home) {
        return host_path_utf8(host_path(home) / "Library" / "Application Support" / "EveOfDestruction");
    }
#else
    if (const char *xdg = std::getenv("XDG_DATA_HOME"); xdg && *xdg) {
        return host_path_utf8(host_path(xdg) / "EveOfDestruction");
    }
    if (const char *home = std::getenv("HOME"); home && *home) {
        return host_path_utf8(host_path(home) / ".local" / "share" / "EveOfDestruction");
    }
#endif
    std::error_code ec;
    return host_path_utf8(std::filesystem::current_path(ec));
}

std::string Studio::game_data_root() const {
    if (!game_data_root_override_.empty()) return game_data_root_override_;
    if (const char *env = std::getenv("EOD_DATA_DIR"); env && *env) return env;
    std::error_code ec;
    return host_path_utf8(std::filesystem::current_path(ec));
}

bool Studio::open(uint32_t vehicle_id, int garage_slot, const std::string &car_stem, uint32_t model_handle,
                  const std::vector<uint32_t> &compatible_stock_ids) {
    if (save_job_) return false;
    stop_autosave();
    if (car_stem_ != sanitize_stem(car_stem)) {
        triangles_.clear();
        bvh_nodes_.clear();
        bvh_tri_indices_.clear();
    }
    open_ = true;
    set_stage_viewport(0.f, 1.f);
    vehicle_id_ = vehicle_id;
    garage_slot_ = garage_slot;
    car_stem_ = sanitize_stem(car_stem);
    model_handle_ = model_handle;
    livery_id_ = fnv1a_32(car_stem_ + "#" + std::to_string(vehicle_id_) + "#" + std::to_string(garage_slot_) + "#editor");
    design_id_ = "slot_" + std::to_string(garage_slot_) + "_v" + std::to_string(vehicle_id_);
    title_ = "Untitled Design";
    source_read_only_ = false;
    material_canvas_.clear();
    baked_material_canvas_.clear();
    part_coats_ = {};
    baked_bumpers_ = {};
    share_origin_json_.clear();
    edit_active_ = edit_changed_ = false;
    edit_snapshot_ = {};
    stop_external_edit();

    if (width_ == 0 || height_ == 0) {
        width_ = kDefaultWidth;
        height_ = kDefaultHeight;
    }
    canvas_.assign(static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4u, 255);
    composed_body_.reset();
    composed_bumpers_ = {};
    layers_.clear();
    layer_rasters_.clear();
    next_layer_id_ = 1;
    reset_history();
    last_hit_ = {};
    dirty_ = false;
    preview_override_active_ = false;

    compatible_stock_ids_ = compatible_stock_ids;
    if (compatible_stock_ids_.empty() && vehicle_id != 0) compatible_stock_ids_.push_back(vehicle_id);
    load_car_mesh_from_archive(car_stem_);
    populate_stock_paints();
    set_camera_preset(CameraPreset::Hero34, true);

    // Attempt to load an existing bound design; otherwise initialize with a clean solid base coat.
    bool loaded_existing = false;
    {
        const std::filesystem::path bindings_path = host_path(user_data_root()) / "liveries" / "garage_bindings.json";
        std::string txt;
        JsonVal root;
        if (read_text_file(bindings_path, txt) && parse_json(txt, root)) {
            if (const JsonVal *bindings = root.find("bindings")) {
                if (const JsonVal *entry = find_binding(*bindings, vehicle_id_, garage_slot_)) {
                    const std::string saved_stem = entry->find("car_stem") ? entry->find("car_stem")->as_str(car_stem_) : car_stem_;
                    const std::string saved_id = entry->find("design_id") ? entry->find("design_id")->as_str() : std::string();
                    if (!saved_id.empty() && load_design(saved_stem, saved_id)) {
                        loaded_existing = true;
                    }
                }
            }
        }
    }

    if (!loaded_existing && !stock_paints_.empty()) {
        // A clean vehicle starts from the real compatible retail variant.
        // The caller orders its selected variant first when Career uses a
        // distinct numeric ID namespace.
        for (uint32_t id : compatible_stock_ids_) {
            if (apply_stock_livery(id)) {
                reset_history();
                dirty_ = false;
                loaded_existing = true;
                break;
            }
        }
    }
    if (!loaded_existing) {
        Layer base;
        base.id = next_layer_id_++;
        base.name = "Base Coat";
        base.kind = "fill";
        base.visible = true;
        base.color_rgba = 0x2B2D42FFu;
        base.finish = FinishKind::Solid;
        base.opacity = 1.0f;
        layers_.push_back(std::move(base));
        composite_and_upload();
    }

    if (model_handle_ != UINT32_MAX && livery_id_ != 0) {
        native::bind_model_livery(model_handle_, livery_id_);
    }
    if (loaded_existing) remember_applied_preview();
    else {
        applied_comparison_ = false;
        applied_preview_rgba_.clear();
    }
    return true;
}

void Studio::remember_applied_preview() {
    // Snapshot the actually bound vehicle appearance, independent of editing
    // history, hover previews and draft loads. Bound memory to a 2K texture.
    applied_comparison_ = false;
    applied_preview_width_ = std::min(width_, 2048u);
    applied_preview_height_ = std::max(1u, height_ * applied_preview_width_ / std::max(width_, 1u));
    if (!width_ || !height_ || canvas_.size() != size_t(width_) * height_ * 4) {
        applied_preview_rgba_.clear();
        return;
    }
    applied_preview_rgba_ = (applied_preview_width_ == width_ && applied_preview_height_ == height_)
        ? canvas_ : resample_rgba_bilinear(canvas_.data(), width_, height_, applied_preview_width_, applied_preview_height_);
    applied_preview_material_ = base_material();
    ++applied_preview_revision_;
}

bool Studio::reload_applied_design() {
    if (!open_ || save_job_) return false;
    // open() reloads the actual binding or the compatible stock appearance.
    // Take copies because the current editor owns both fields.
    const auto stem = car_stem_;
    const auto stock = compatible_stock_ids_;
    return open(vehicle_id_, garage_slot_, stem, model_handle_, stock);
}

void Studio::close(bool save_changes) {
    if (!open_) return;
    career_trace::log_host("PaintStudio::close(ExitPaintShop)", 0x00000000u,
                           "save_changes=%d vehicle_id=%u garage_slot=%d car_stem=%s",
                           save_changes ? 1 : 0, vehicle_id_, garage_slot_, car_stem_.c_str());
    if (save_job_) {
        cancel_save_apply();
        save_job_->worker.wait();
        poll_save_apply();
    }
    if (preview_override_active_) {
        preview_override_active_ = false;
        composite_and_upload();
    }
    if (edit_active_) cancel_edit();
    stop_external_edit();
    stop_autosave();
    if (save_changes) {
        if (!save_current()) return;
    }
    if (model_handle_ != UINT32_MAX) {
        if (!bind_saved_livery_for_car(vehicle_id_, garage_slot_, car_stem_, model_handle_))
            native::bind_model_livery(model_handle_, 0);
    }
    if (livery_id_ != 0) {
        native::clear_livery_texture(livery_id_);
        clear_part_liveries(livery_id_);
        composed_parts_.reset();
    }
    composed_body_.reset();
    composed_bumpers_ = {};
    open_ = false;
}

// ============================================================================
// Mesh Loading & CPU BVH
// ============================================================================

bool Studio::load_car_mesh_from_archive(const std::string &car_stem) {
    const std::string clean = sanitize_stem(car_stem);
    const std::filesystem::path root = host_path(game_data_root());
    std::filesystem::path archive_path;

    const std::string cand1 = clean + ".CAR";
    const std::string cand2 = archive_name_83(clean) + ".CAR";
    archive_path = added_car::body(car_stem);
    bool found = !archive_path.empty() || find_case_insensitive_file(root, {"DATA", "CAR", cand1}, archive_path);
    if (!found && cand2 != cand1) {
        found = find_case_insensitive_file(root, {"DATA", "CAR", cand2}, archive_path);
    }
    if (!found) {
        return false;
    }

    eod::cooker::Archive arch;
    std::string err;
    if (!arch.open(archive_path, err, false)) {
        return false;
    }

    // Prefer the single highest-detail body LOD (low1.mod -> low0.mod -> lowest lowN.mod) so
    // wireframe & raycast BVH aren't polluted by overlapping LODs; fall back to all body .mods.
    std::vector<const eod::cooker::ArchiveEntry *> targets;
    const eod::cooker::ArchiveEntry *best_low = nullptr;
    int best_low_rank = 1000;
    std::vector<const eod::cooker::ArchiveEntry *> fallback_mods;
    for (const auto &entry : arch.entries()) {
        const std::string low_name = to_lower_ascii(entry.name);
        if (low_name.size() < 4 || low_name.substr(low_name.size() - 4) != ".mod") continue;
        if (is_excluded_car_part(low_name)) continue;
        fallback_mods.push_back(&entry);
        if (low_name == "low1.mod") {
            best_low = &entry;
            best_low_rank = -1;
        } else if (low_name == "low0.mod" && best_low_rank > 0) {
            best_low = &entry;
            best_low_rank = 0;
        } else if (low_name.size() == 8 && low_name.compare(0, 3, "low") == 0 &&
                   low_name[3] >= '0' && low_name[3] <= '9') {
            const int rank = 1 + (low_name[3] - '0');
            if (rank < best_low_rank) {
                best_low = &entry;
                best_low_rank = rank;
            }
        }
    }
    if (best_low) {
        targets.push_back(best_low);
    } else {
        targets = std::move(fallback_mods);
    }

    std::vector<MeshTriangle> loaded;
    for (const auto *entry_ptr : targets) {
        const auto &entry = *entry_ptr;
        const uint8_t *ptr = arch.member_ptr(entry);
        if (!ptr || entry.size == 0) continue;

        eod::cooker::DecodedModel model;
        std::string merr;
        if (!eod::cooker::decode_model_file(ptr, entry.size, model, merr)) continue;

        for (const auto &part : model.parts) {
            if (is_excluded_car_part(part.texture)) continue;
            const std::string pname = part.texture.empty() ? entry.name : (entry.name + ":" + part.texture);
            for (size_t i = 0; i + 2 < part.indices.size(); i += 3) {
                const uint32_t i0 = part.indices[i];
                const uint32_t i1 = part.indices[i + 1];
                const uint32_t i2 = part.indices[i + 2];
                if (i0 >= part.vertices.size() || i1 >= part.vertices.size() || i2 >= part.vertices.size()) continue;
                MeshTriangle mt;
                mt.part_name = pname;
                mt.paintable = is_car_livery_surface(part.texture);
                mt.damage_group = part.group;
                const uint32_t idx[3] = {i0, i1, i2};
                for (int k = 0; k < 3; ++k) {
                    const auto &mv = part.vertices[idx[k]];
                    std::memcpy(mt.v[k], mv.pos, sizeof(float) * 3);
                    std::memcpy(mt.n[k], mv.normal, sizeof(float) * 3);
                    std::memcpy(mt.uv[k], mv.uv, sizeof(float) * 2);
                    if (idx[k] < part.dent_bindings.size()) {
                        const auto& dent = part.dent_bindings[idx[k]];
                        mt.dent_bound[k] = dent.valid;
                        std::copy_n(dent.bone,2,mt.dent_bones[k]);
                        std::copy_n(dent.weight,2,mt.dent_weights[k]);
                    }
                }
                loaded.push_back(std::move(mt));
            }
        }
    }

    if (loaded.empty()) return false;
    load_mesh_triangles(loaded);
    return true;
}

void Studio::load_mesh_triangles(const std::vector<MeshTriangle> &tris) {
    triangles_ = tris;
    ++mesh_revision_;
    rebuild_bvh();
    set_camera_preset(active_preset_, true);
}

void Studio::rebuild_bvh() {
    bvh_nodes_.clear();
    bvh_tri_indices_.clear();
    if (triangles_.empty()) {
        model_center_[0] = 0.0f;
        model_center_[1] = 0.5f;
        model_center_[2] = 0.0f;
        paint_middle_ = 0.0f;
        model_radius_ = 2.0f;
        return;
    }

    float bmin[3] = {
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max()
    };
    float bmax[3] = {
        std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::lowest()
    };
    for (const auto &t : triangles_) {
        for (int k = 0; k < 3; ++k) {
            for (int a = 0; a < 3; ++a) {
                bmin[a] = std::min(bmin[a], t.v[k][a]);
                bmax[a] = std::max(bmax[a], t.v[k][a]);
            }
        }
    }
    for (int a = 0; a < 3; ++a) {
        model_center_[a] = 0.5f * (bmin[a] + bmax[a]);
    }
    // Mirrored vinyls go across the middle of the painted panels: an oval Modified carries its body to one side of its wheels.
    float left = 1e30f, right = -1e30f;
    for (const auto &t : triangles_) if (t.paintable) for (const auto &v : t.v) { left = std::min(left, v[0]); right = std::max(right, v[0]); }
    paint_middle_ = left < right ? 0.5f * (left + right) : model_center_[0];
    const float dx = bmax[0] - bmin[0];
    const float dy = bmax[1] - bmin[1];
    const float dz = bmax[2] - bmin[2];
    model_radius_ = std::max(0.25f, 0.5f * std::sqrt(dx * dx + dy * dy + dz * dz));

    bvh_tri_indices_.resize(triangles_.size());
    std::iota(bvh_tri_indices_.begin(), bvh_tri_indices_.end(), 0u);
    bvh_nodes_.reserve(triangles_.size() * 2);
    build_bvh_recursive(0, static_cast<uint32_t>(triangles_.size()));
}

uint32_t Studio::build_bvh_recursive(uint32_t start, uint32_t count) {
    const uint32_t node_idx = static_cast<uint32_t>(bvh_nodes_.size());
    bvh_nodes_.push_back({});

    float bmin[3] = {
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max()
    };
    float bmax[3] = {
        std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::lowest()
    };
    float cmin[3] = {bmin[0], bmin[1], bmin[2]};
    float cmax[3] = {bmax[0], bmax[1], bmax[2]};

    for (uint32_t i = start; i < start + count; ++i) {
        const auto &t = triangles_[bvh_tri_indices_[i]];
        for (int a = 0; a < 3; ++a) {
            const float c = (t.v[0][a] + t.v[1][a] + t.v[2][a]) * (1.0f / 3.0f);
            cmin[a] = std::min(cmin[a], c);
            cmax[a] = std::max(cmax[a], c);
            for (int k = 0; k < 3; ++k) {
                bmin[a] = std::min(bmin[a], t.v[k][a]);
                bmax[a] = std::max(bmax[a], t.v[k][a]);
            }
        }
    }

    for (int a = 0; a < 3; ++a) {
        bvh_nodes_[node_idx].bmin[a] = bmin[a] - 1e-4f;
        bvh_nodes_[node_idx].bmax[a] = bmax[a] + 1e-4f;
    }

    if (count <= 4) {
        bvh_nodes_[node_idx].first_tri = start;
        bvh_nodes_[node_idx].tri_count = count;
        return node_idx;
    }

    int axis = 0;
    float best_extent = cmax[0] - cmin[0];
    for (int a = 1; a < 3; ++a) {
        const float ext = cmax[a] - cmin[a];
        if (ext > best_extent) {
            best_extent = ext;
            axis = a;
        }
    }

    const uint32_t mid = start + count / 2;
    std::nth_element(
        bvh_tri_indices_.begin() + start,
        bvh_tri_indices_.begin() + mid,
        bvh_tri_indices_.begin() + start + count,
        [&](uint32_t a, uint32_t b) {
            const auto &ta = triangles_[a];
            const auto &tb = triangles_[b];
            const float ca = ta.v[0][axis] + ta.v[1][axis] + ta.v[2][axis];
            const float cb = tb.v[0][axis] + tb.v[1][axis] + tb.v[2][axis];
            return ca < cb;
        });

    const uint32_t left = build_bvh_recursive(start, mid - start);
    const uint32_t right = build_bvh_recursive(mid, start + count - mid);
    bvh_nodes_[node_idx].left = left;
    bvh_nodes_[node_idx].right = right;
    bvh_nodes_[node_idx].tri_count = 0;
    return node_idx;
}

void Studio::populate_stock_paints() {
    stock_paints_.clear();
    clean_coat_.reset();
    clean_coat_scaled_.reset();
    details_.reset();
    details_scaled_.reset();
    factory_paint_.reset();
    const std::filesystem::path root = host_path(game_data_root());
    std::filesystem::path ct_path;
    if (!compatible_stock_ids_.empty()) ct_path = added_car::paint(compatible_stock_ids_.front());
    if (!ct_path.empty() || find_case_insensitive_file(root, {"DATA", "RES", "CT.RES"}, ct_path)) {
        eod::cooker::Archive ct;
        std::string err;
        if (ct.open(ct_path, err, false)) {
            for (const auto &entry : ct.entries()) {
                const std::string low = to_lower_ascii(entry.name);
                if (low.size() < 5) continue;
                const std::string ext = low.substr(low.size() - 4);
                if (ext != ".tex" && ext != ".tm0") continue;
                const std::string stem = low.substr(0, low.size() - 4);
                if (stem.empty() || !std::all_of(stem.begin(), stem.end(), [](unsigned char c) { return std::isdigit(c); })) {
                    continue;
                }
                StockPaintInfo info;
                info.vehicle_id = static_cast<uint32_t>(std::strtoul(stem.c_str(), nullptr, 10));
                if (std::find(compatible_stock_ids_.begin(), compatible_stock_ids_.end(), info.vehicle_id) == compatible_stock_ids_.end()) continue;
                info.label = added_car::label(info.vehicle_id);
                if (info.label.empty()) info.label = "Stock #" + stem;
                info.tex_name = entry.name;
                const auto existing=std::find_if(stock_paints_.begin(),stock_paints_.end(),[&](const StockPaintInfo &p){return p.vehicle_id==info.vehicle_id;});
                if(existing==stock_paints_.end())stock_paints_.push_back(std::move(info));
                else if(ext==(added_car::paint(info.vehicle_id).empty()?".tex":".tm0"))*existing=std::move(info);  // an added car's sharper sheet is the .tm0
            }
            std::sort(stock_paints_.begin(), stock_paints_.end(),
                      [](const StockPaintInfo &a, const StockPaintInfo &b) {
                          return a.vehicle_id < b.vehicle_id;
                      });
            std::vector<std::vector<uint8_t>> paints;
            uint32_t w=0,h=0;
            for (const auto &info : stock_paints_) {
                std::vector<uint8_t> raw;
                eod::cooker::DecodedTexture decoded;
                if (!ct.read_member(info.tex_name, raw) ||
                    !eod::cooker::decode_texture(raw.data(), raw.size(), decoded, err, true) ||
                    decoded.rgba.size() != size_t(decoded.width) * decoded.height * 4u) continue;
                if (!factory_paint_ || (!compatible_stock_ids_.empty() && info.vehicle_id==compatible_stock_ids_.front()))
                    factory_paint_=std::make_shared<RasterImage>(RasterImage{decoded.width,decoded.height,decoded.rgba});
                if (paints.empty()) { w=decoded.width; h=decoded.height; }
                if (decoded.width == w && decoded.height == h) paints.push_back(std::move(decoded.rgba));
            }
            // Texels the body itself samples, bumpers excluded.
            std::vector<uint8_t> used(size_t(w)*h);
            // Where each end-face texel sits, seen square on, to find its opposite.
            constexpr int kFace=256;
            std::array<std::vector<uint32_t>,2> face;
            for (auto &f : face) f.assign(size_t(kFace)*kFace,UINT32_MAX);
            std::vector<std::array<int,3>> spot(used.size(),{-1,0,0});
            float low=std::numeric_limits<float>::max(),high=-low;
            for (const auto &t : triangles_) for (const auto &p : t.v) { low=std::min(low,p[2]); high=std::max(high,p[2]); }
            for (const auto &t : triangles_) {
                if (!t.paintable || surface_of(t)!=PaintSurface::Body) continue;
                const float facing=(t.n[0][2]+t.n[1][2]+t.n[2][2])/3.f;
                const float along=((t.v[0][2]+t.v[1][2]+t.v[2][2])/3.f-low)/std::max(.01f,high-low);
                const bool end=(facing>.45f&&along>.75f)||(facing<-.45f&&along<.25f);
                raster_uv_triangle(t,w,h,[&](size_t k,const auto &b){
                    used[k]=std::max<uint8_t>(used[k],end?2:1);
                    if (!end) return;
                    const auto p=projection::interpolate(t.v,b);
                    const int x=int(std::lround((p[0]-paint_middle_)/model_radius_*float(kFace))),y=int((p[1]-model_center_[1])/model_radius_*float(kFace)+float(kFace)/2);
                    if (std::abs(x)>=kFace/2||y<0||y>=kFace) return;
                    spot[k]={facing>0?0:1,x,y};
                    face[facing>0?0:1][size_t(y)*kFace+size_t(x+kFace/2)]=uint32_t(k);
                });
            }
            std::vector<uint32_t> mirror(used.size());
            for (size_t k=0; k<mirror.size(); ++k) {
                mirror[k]=uint32_t(k);
                const auto [side,x,y]=spot[k];
                int best=INT_MAX;
                if (side>=0) for (int dy=-3;dy<=3;++dy) for (int dx=-3;dx<=3;++dx) {
                    const int nx=kFace/2-x+dx,ny=y+dy;
                    if (nx<0||ny<0||nx>=kFace||ny>=kFace||dx*dx+dy*dy>=best) continue;
                    if (const auto q=face[side][size_t(ny)*kFace+size_t(nx)]; q!=UINT32_MAX) { best=dx*dx+dy*dy; mirror[k]=q; }
                }
            }
            if (std::count(used.begin(),used.end(),0)==std::ptrdiff_t(used.size())) used.assign(used.size(),1);
            // One-job specials share a body layout with a car that has a full set.
            const uint32_t donor=car_stem_=="copcar"?915u:car_stem_=="taxi"?925u:0u;
            if (donor) {
                std::vector<std::vector<uint8_t>> set;
                for (uint32_t id=donor; id<donor+5u; ++id) {
                    std::vector<uint8_t> raw;
                    eod::cooker::DecodedTexture decoded;
                    if (ct.read_member(std::to_string(id)+".tex", raw) &&
                        eod::cooker::decode_texture(raw.data(), raw.size(), decoded, err, true) &&
                        decoded.width==w && decoded.height==h) set.push_back(std::move(decoded.rgba));
                }
                if (set.size()==5) paints=std::move(set);
            }
            const CleanCoat coat = derive_clean_coat(paints, w, h, used, mirror, car_stem_, factory_paint_ ? factory_paint_->rgba : std::vector<uint8_t>{},
                                                     !compatible_stock_ids_.empty() && !added_car::paint(compatible_stock_ids_.front()).empty());
            if (coat.width) {
                auto map=std::make_shared<RasterImage>(),details=std::make_shared<RasterImage>();
                map->width=details->width=w; map->height=details->height=h; map->rgba.assign(size_t(w)*h*4u,255);
                for (size_t k=0; k<coat.rust.size(); ++k) { map->rgba[k*4]=coat.rust[k]; map->rgba[k*4+1]=coat.lamps[k]; }
                details->rgba=coat.details;
                clean_coat_=std::move(map); details_=std::move(details);
            }
        }
    }
}

// ============================================================================
// Spherical Orbit Camera + 7 Preset Pivots + BVH Raycast
// ============================================================================

void Studio::set_camera_preset(CameraPreset preset, bool snap) {
    active_preset_ = preset;
    const float R = std::max(0.5f, model_radius_);
    switch (preset) {
        case CameraPreset::Hero34:
            cam_target_yaw_ = 0.83f;
            cam_target_pitch_ = 0.18f;
            cam_target_dist_ = 1.95f * R;
            break;
        case CameraPreset::Left:
            cam_target_yaw_ = kPi * 0.5f;
            cam_target_pitch_ = 0.10f;
            cam_target_dist_ = 1.85f * R;
            break;
        case CameraPreset::Right:
            cam_target_yaw_ = -kPi * 0.5f;
            cam_target_pitch_ = 0.10f;
            cam_target_dist_ = 1.85f * R;
            break;
        case CameraPreset::FrontBumper:
            cam_target_yaw_ = 0.0f;
            cam_target_pitch_ = 0.10f;
            cam_target_dist_ = 1.75f * R;
            break;
        case CameraPreset::RearBumper:
            cam_target_yaw_ = kPi;
            cam_target_pitch_ = 0.10f;
            cam_target_dist_ = 1.75f * R;
            break;
        case CameraPreset::TopRoof:
            cam_target_yaw_ = 0.0f;
            cam_target_pitch_ = 0.70f;
            cam_target_dist_ = 2.05f * R;
            break;
        case CameraPreset::Hood:
            cam_target_yaw_ = 0.0f;
            cam_target_pitch_ = 0.42f;
            cam_target_dist_ = 1.65f * R;
            break;
        default:
            break;
    }
    cam_target_yaw_ = cam_yaw_ + std::remainder(cam_target_yaw_ - cam_yaw_, 2.f * kPi);  // the short way round
    cam_target_pan_x_ = 0.0f;
    cam_target_pan_y_ = 0.0f;
    if (snap) {
        cam_yaw_ = cam_target_yaw_;
        cam_pitch_ = cam_target_pitch_;
        cam_dist_ = cam_target_dist_;
        cam_pan_x_ = cam_target_pan_x_;
        cam_pan_y_ = cam_target_pan_y_;
    }
}

void Studio::orbit_camera(float delta_yaw_rad, float delta_pitch_rad) {
    cam_target_yaw_ += delta_yaw_rad;
    cam_target_pitch_ = clampf(cam_target_pitch_ + delta_pitch_rad, -0.35f, 1.48f);
}

void Studio::pan_camera(float delta_right, float delta_up) {
    const float limit = model_radius_ * 1.25f;
    cam_target_pan_x_ = clampf(cam_target_pan_x_ + delta_right, -limit, limit);
    cam_target_pan_y_ = clampf(cam_target_pan_y_ + delta_up, -limit, limit);
}

void Studio::zoom_camera(float delta_dist) {
    const float far = std::clamp(room_reach_, model_radius_ * 0.9f, model_radius_ * 6.0f);
    const float next = cam_target_dist_ + delta_dist;
    cam_target_dist_ = std::max(model_radius_ * 0.9f, delta_dist > 0.f ? std::min(next, std::max(far, cam_dist_)) : std::min(next, far));
}

void Studio::tick_camera(float dt_sec) {
    const float dt = clampf(dt_sec, 0.0f, 0.25f);
    const float alpha = 1.0f - std::exp(-20.0f * dt);
    cam_yaw_ += (cam_target_yaw_ - cam_yaw_) * alpha;
    cam_pitch_ += (cam_target_pitch_ - cam_pitch_) * alpha;
    cam_dist_ += (cam_target_dist_ - cam_dist_) * alpha;
    cam_pan_x_ += (cam_target_pan_x_ - cam_pan_x_) * alpha;
    cam_pan_y_ += (cam_target_pan_y_ - cam_pan_y_) * alpha;
    if (room_.empty()) return;
    const float cp = std::cos(cam_pitch_), away[3] = {-std::sin(cam_yaw_) * cp, std::sin(cam_pitch_), std::cos(cam_yaw_) * cp};
    float reach = model_radius_ * 6.f;
    for (const auto &wall : room_) {
        float e1[3], e2[3], p[3], q[3], from[3];
        v3_sub(wall[1].data(), wall[0].data(), e1);
        v3_sub(wall[2].data(), wall[0].data(), e2);
        v3_cross(away, e2, p);
        const float det = v3_dot(e1, p);
        if (std::fabs(det) < 1e-7f) continue;
        v3_sub(model_center_, wall[0].data(), from);
        const float u = v3_dot(from, p) / det;
        if (u < 0.f || u > 1.f) continue;
        v3_cross(from, e1, q);
        const float v = v3_dot(away, q) / det, t = v3_dot(e2, q) / det;
        // Closer than this it is a shadow, a stand or a tool beside the car.
        if (v >= 0.f && u + v <= 1.f && t > model_radius_ * 1.05f) reach = std::min(reach, t * .95f);
    }
    room_reach_ = reach < room_reach_ ? reach : std::min(reach, std::min(room_reach_, reach) + dt * model_radius_ * 4.f);
    cam_dist_ = std::min(cam_dist_, room_reach_);
}

CameraState Studio::capture_camera()const {
    return {active_preset_,{cam_yaw_,cam_pitch_,cam_dist_,cam_pan_x_,cam_pan_y_},
        {cam_target_yaw_,cam_target_pitch_,cam_target_dist_,cam_target_pan_x_,cam_target_pan_y_}};
}
void Studio::restore_camera(const CameraState& s) {
    active_preset_=s.preset;
    cam_yaw_=s.current[0];cam_pitch_=s.current[1];cam_dist_=s.current[2];cam_pan_x_=s.current[3];cam_pan_y_=s.current[4];
    cam_target_yaw_=s.target[0];cam_target_pitch_=s.target[1];cam_target_dist_=s.target[2];cam_target_pan_x_=s.target[3];cam_target_pan_y_=s.target[4];
}

void Studio::set_stage_viewport(float top, float bottom) {
    stage_top_ = std::clamp(top, 0.f, 0.75f);
    stage_bottom_ = std::clamp(bottom, stage_top_ + 0.25f, 1.f);
}

CameraBasis Studio::get_camera_basis() const {
    CameraBasis cb;
    const float available_height = stage_bottom_ - stage_top_;
    const float stage_scale = std::clamp(0.62f / available_height, 1.f, 1.55f);
    const float half_height = std::tan(cam_fov_deg_ * 0.5f * kDegToRad) * stage_scale;
    cb.fov_deg = 2.f * std::atan(half_height) / kDegToRad;
    const float stage_pan = (stage_top_ + stage_bottom_ - 1.f) * cam_dist_ * half_height;

    const float cp = std::cos(cam_pitch_);
    const float sp = std::sin(cam_pitch_);
    const float cy = std::cos(cam_yaw_);
    const float sy = std::sin(cam_yaw_);

    // Unpanned offset vector from center to eye
    const float offset[3] = {
        -cam_dist_ * sy * cp,
        cam_dist_ * sp,
        cam_dist_ * cy * cp
    };

    float fwd[3] = {-offset[0], -offset[1], -offset[2]};
    v3_norm(fwd);

    float world_up[3] = {0.0f, 1.0f, 0.0f};
    if (std::fabs(v3_dot(fwd, world_up)) > 0.995f) {
        world_up[0] = 0.0f; world_up[1] = 0.0f; world_up[2] = -1.0f;
    }
    float right[3];
    // Retail cars face +Z in a left-handed space. Keep the same basis for
    // drawing, panning and ray picking so lettering and brush hits agree.
    v3_cross(world_up, fwd, right);
    v3_norm(right);

    float up[3];
    v3_cross(fwd, right, up);
    v3_norm(up);

    for (int i = 0; i < 3; ++i) {
        cb.target[i] = model_center_[i] + right[i] * cam_pan_x_ + up[i] * (cam_pan_y_ + stage_pan);
        cb.eye[i] = cb.target[i] + offset[i];
        cb.forward[i] = fwd[i];
        cb.right[i] = right[i];
        cb.up[i] = up[i];
    }
    return cb;
}

RayHit Studio::raycast_screen(float norm_x, float norm_y, float aspect) const {
    RayHit result;
    if (bvh_nodes_.empty() || triangles_.empty()) return result;
    const float safe_aspect = (aspect > 0.05f) ? aspect : (16.0f / 9.0f);

    const CameraBasis cb = get_camera_basis();
    const float ndc_x = norm_x * 2.0f - 1.0f;
    const float ndc_y = 1.0f - norm_y * 2.0f;
    const float half_h = std::tan(cb.fov_deg * 0.5f * kDegToRad);
    const float half_w = half_h * safe_aspect;

    float ray_dir[3] = {
        cb.forward[0] + cb.right[0] * (ndc_x * half_w) + cb.up[0] * (ndc_y * half_h),
        cb.forward[1] + cb.right[1] * (ndc_x * half_w) + cb.up[1] * (ndc_y * half_h),
        cb.forward[2] + cb.right[2] * (ndc_x * half_w) + cb.up[2] * (ndc_y * half_h)
    };
    v3_norm(ray_dir);

    float inv_dir[3] = {
        std::fabs(ray_dir[0]) > 1e-12f ? (1.0f / ray_dir[0]) : 1e12f,
        std::fabs(ray_dir[1]) > 1e-12f ? (1.0f / ray_dir[1]) : 1e12f,
        std::fabs(ray_dir[2]) > 1e-12f ? (1.0f / ray_dir[2]) : 1e12f
    };

    float best_t = std::numeric_limits<float>::max();
    float best_b1 = 0.0f, best_b2 = 0.0f;
    uint32_t best_tri = 0;

    uint32_t stack[64];
    int sp = 0;
    float root_tmin = 0.0f;
    if (ray_aabb_intersect(cb.eye, inv_dir, bvh_nodes_[0].bmin, bvh_nodes_[0].bmax, best_t, root_tmin)) {
        stack[sp++] = 0;
    }

    while (sp > 0) {
        const BvhNode &node = bvh_nodes_[stack[--sp]];
        if (node.tri_count > 0) {
            for (uint32_t i = 0; i < node.tri_count; ++i) {
                const uint32_t ti = bvh_tri_indices_[node.first_tri + i];
                if (is_optional_exhaust(triangles_[ti])) continue;
                float t = 0.0f, b1 = 0.0f, b2 = 0.0f;
                if (ray_triangle_mt(cb.eye, ray_dir, triangles_[ti], best_t, t, b1, b2)) {
                    best_t = t;
                    best_b1 = b1;
                    best_b2 = b2;
                    best_tri = ti;
                    result.hit = true;
                }
            }
        } else {
            float tl = 0.0f, tr = 0.0f;
            const bool hl = ray_aabb_intersect(cb.eye, inv_dir,
                                               bvh_nodes_[node.left].bmin, bvh_nodes_[node.left].bmax, best_t, tl);
            const bool hr = ray_aabb_intersect(cb.eye, inv_dir,
                                               bvh_nodes_[node.right].bmin, bvh_nodes_[node.right].bmax, best_t, tr);
            if (hl && hr) {
                if (tl < tr) {
                    if (sp < 62) { stack[sp++] = node.right; stack[sp++] = node.left; }
                } else {
                    if (sp < 62) { stack[sp++] = node.left; stack[sp++] = node.right; }
                }
            } else if (hl) {
                if (sp < 63) stack[sp++] = node.left;
            } else if (hr) {
                if (sp < 63) stack[sp++] = node.right;
            }
        }
    }

    if (result.hit) {
        const MeshTriangle &tri = triangles_[best_tri];
        const float b0 = 1.0f - best_b1 - best_b2;
        result.tri_idx = best_tri;
        result.part_name = tri.part_name;
        for (int a = 0; a < 3; ++a) {
            result.pos[a] = cb.eye[a] + ray_dir[a] * best_t;
            result.normal[a] = b0 * tri.n[0][a] + best_b1 * tri.n[1][a] + best_b2 * tri.n[2][a];
        }
        if (v3_len(result.normal) < 1e-5f) {
            float e1[3], e2[3];
            v3_sub(tri.v[1], tri.v[0], e1);
            v3_sub(tri.v[2], tri.v[0], e2);
            v3_cross(e1, e2, result.normal);
        }
        v3_norm(result.normal);
        result.uv[0] = b0 * tri.uv[0][0] + best_b1 * tri.uv[1][0] + best_b2 * tri.uv[2][0];
        result.uv[1] = b0 * tri.uv[0][1] + best_b1 * tri.uv[1][1] + best_b2 * tri.uv[2][1];
        // Keep the nearest surface as the occluder. A non-body surface must
        // never let a paint pick pass through to an obscured body panel.
        result.hit = tri.paintable;
        result.screen[0] = norm_x;
        result.screen[1] = norm_y;
    }
    return result;
}

RayHit Studio::nearest_paint(float &norm_x, float &norm_y, float aspect) const {
    const CameraBasis cb = get_camera_basis();
    const float half_h = std::tan(cb.fov_deg * 0.5f * kDegToRad), half_w = half_h * (aspect > .05f ? aspect : 16.f / 9.f);
    const float ratio = half_w / half_h;
    struct Spot { float distance, x, y; };
    std::vector<Spot> spots;
    spots.reserve(triangles_.size() / 2);
    float low[2] = {1.f, 1.f}, high[2] = {0.f, 0.f};
    std::vector<std::array<std::array<float, 2>, 3>> faces;
    faces.reserve(triangles_.size() / 2);
    for (const auto &t : triangles_) {
        if (!t.paintable) continue;
        std::array<std::array<float, 2>, 3> p{};
        bool ahead = true;
        for (int k = 0; k < 3 && ahead; ++k) {
            float d[3];
            v3_sub(t.v[k], cb.eye, d);
            const float z = v3_dot(d, cb.forward);
            ahead = z > .01f;
            if (ahead) p[k] = {.5f + .5f * v3_dot(d, cb.right) / (z * half_w), .5f - .5f * v3_dot(d, cb.up) / (z * half_h)};
        }
        if (!ahead) continue;
        for (const auto &c : p)
            for (int a = 0; a < 2; ++a) low[a] = std::min(low[a], c[a]), high[a] = std::max(high[a], c[a]);
        faces.push_back(p);
    }
    if (faces.empty() || low[0] > high[0]) return {};
    norm_x = std::clamp(norm_x, std::clamp(low[0], 0.f, 1.f), std::clamp(high[0], 0.f, 1.f));
    norm_y = std::clamp(norm_y, std::clamp(low[1], 0.f, 1.f), std::clamp(high[1], 0.f, 1.f));
    for (const auto &p : faces) {
        Spot best{std::numeric_limits<float>::max(), 0, 0};
        for (int k = 0; k < 3; ++k) {
            const auto &a = p[k], &b = p[(k + 1) % 3];
            const float ex = (b[0] - a[0]) * ratio, ey = b[1] - a[1], px = (norm_x - a[0]) * ratio, py = norm_y - a[1];
            const float f = std::clamp((px * ex + py * ey) / std::max(1e-12f, ex * ex + ey * ey), 0.f, 1.f);
            const float dx = px - ex * f, dy = py - ey * f, distance = dx * dx + dy * dy;
            if (distance < best.distance) best = {distance, a[0] + (b[0] - a[0]) * f, a[1] + (b[1] - a[1]) * f};
        }
        // Just inside the face, so the ray lands on it and not on the seam beside it.
        best.x += ((p[0][0] + p[1][0] + p[2][0]) / 3.f - best.x) * .1f;
        best.y += ((p[0][1] + p[1][1] + p[2][1]) / 3.f - best.y) * .1f;
        if (best.x >= 0.f && best.x <= 1.f && best.y >= 0.f && best.y <= 1.f) spots.push_back(best);
    }
    std::sort(spots.begin(), spots.end(), [](const Spot &a, const Spot &b) { return a.distance < b.distance; });
    for (const auto &spot : spots)  // faces behind the car or under a mirror are passed over
        if (const RayHit hit = raycast_screen(spot.x, spot.y, aspect); hit.hit) return hit;
    return {};
}

RayHit Studio::update_pointer(float norm_x, float norm_y, float aspect) {
    pointer_x_ = clampf(norm_x, 0.0f, 1.0f);
    pointer_y_ = clampf(norm_y, 0.0f, 1.0f);
    last_hit_ = raycast_screen(pointer_x_, pointer_y_, aspect);
    return last_hit_;
}

RayHit Studio::aim_artwork(float norm_x, float norm_y, float aspect, float height) {
    RayHit hit = update_pointer(norm_x, norm_y, aspect);
    if (!hit.hit) hit = last_hit_ = nearest_paint(pointer_x_, pointer_y_, aspect);
    if (!hit.hit || hit.tri_idx >= triangles_.size()) return hit;
    const PaintSurface surface = surface_of(triangles_[hit.tri_idx]);
    if (surface == PaintSurface::Body) return hit;
    float low = std::numeric_limits<float>::max(), high = std::numeric_limits<float>::lowest();
    for (const auto &t : triangles_) if (surface_of(t) == surface)
        for (const auto &p : t.v) { low = std::min(low, p[1]); high = std::max(high, p[1]); }
    const float half = std::min(height, surface_height(surface) * kBumperArtworkFit) * model_radius_;
    const float target = std::clamp(hit.pos[1], low + half, std::max(low + half, high - half));
    const float step = target > hit.pos[1] ? -.002f : .002f;
    RayHit best = hit;
    for (int i = 1; i <= 60; ++i) {
        const RayHit next = raycast_screen(hit.screen[0], hit.screen[1] + step * float(i), aspect);
        if (!next.hit || next.tri_idx >= triangles_.size() || surface_of(triangles_[next.tri_idx]) != surface ||
            std::abs(next.pos[1] - target) >= std::abs(best.pos[1] - target)) break;
        best = next;
    }
    return last_hit_ = best;
}

// ============================================================================
// Canvas Resolution & 20-Step Undo/Redo Ring Buffer
// ============================================================================

void Studio::set_resolution(uint32_t width, uint32_t height) {
    if (source_read_only_) return;
    if (width == 0 || height == 0 || width > 8192 || height > 8192) return;
    if (width == width_ && height == height_ && canvas_.size() == static_cast<size_t>(width) * height * 4u) {
        return;
    }
    if (open_) push_undo_snapshot();
    width_ = width;
    height_ = height;
    canvas_.assign(static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4u, 255);
    composed_body_.reset();

    // Resample existing raster paint layers cleanly to the new resolution.
    for (auto &[id, img_ptr] : layer_rasters_) {
        if (!img_ptr || img_ptr->rgba.empty()) continue;
        if (const auto *layer = find_layer(id); layer && layer->kind == "decal") continue;
        if (img_ptr->width == width_ && img_ptr->height == height_) continue;
        auto resampled = std::make_shared<RasterImage>();
        resampled->width = width_;
        resampled->height = height_;
        resampled->rgba = resample_rgba_bilinear(img_ptr->rgba.data(), img_ptr->width, img_ptr->height, width_, height_);
        img_ptr = std::move(resampled);
    }

    if (open_) dirty_ = true;
    composite_and_upload();
}

Studio::UndoSnapshot Studio::capture_snapshot() const {
    return {layers_, layer_rasters_, next_layer_id_, width_, height_, color_rgba_, active_finish_, part_coats_};
}

void Studio::record_undo(UndoSnapshot snap) {
    undo_ring_[undo_head_] = std::move(snap);
    undo_head_ = (undo_head_ + 1) % kMaxUndoSteps;
    if (undo_count_ < kMaxUndoSteps) ++undo_count_;
    redo_count_ = 0;
    redo_head_ = 0;
    ++change_serial_;
}

void Studio::push_undo_snapshot() {
    if (edit_active_) {
        edit_changed_ = true;
        return;
    }
    record_undo(capture_snapshot());
}

bool Studio::begin_edit() {
    if (!open_ || edit_active_ || source_read_only_) return false;
    set_preview_override(false, 0, FinishKind::Solid);
    edit_snapshot_ = capture_snapshot();
    edit_dirty_before_ = dirty_;
    edit_changed_ = false;
    edit_active_ = true;
    return true;
}

bool Studio::commit_edit() {
    if (!edit_active_) return false;
    if (edit_changed_) record_undo(std::move(edit_snapshot_));
    edit_snapshot_ = {};
    edit_active_ = false;
    edit_changed_ = false;
    return true;
}

bool Studio::cancel_edit() {
    if (!edit_active_) return false;
    const bool changed = edit_changed_;
    edit_active_ = false;
    edit_changed_ = false;
    if (changed) apply_snapshot(edit_snapshot_);
    edit_snapshot_ = {};
    dirty_ = edit_dirty_before_;
    return true;
}

void Studio::apply_snapshot(const UndoSnapshot &snap) {
    preview_override_active_ = false;
    ++change_serial_;
    last_change_ = [&]() -> std::string {
        if (snap.width != width_ || snap.height != height_) return "texture size";
        const auto base = [](const std::vector<Layer> &layers) {
            return layers.empty() || (layers.front().kind != "fill" && layers.front().kind != "stock") ? nullptr : &layers.front();
        };
        const Layer *was = base(layers_), *now = base(snap.layers);
        if (!was != !now || (was && !(*was == *now))) return "body paint";
        const bool front = snap.parts.front != part_coats_.front, rear = snap.parts.rear != part_coats_.rear;
        if (front && rear) return "bumper paint";
        if (front || rear) return front ? "front bumper paint" : "rear bumper paint";
        if (snap.parts.rims != part_coats_.rims) return "rim paint";
        if (snap.parts.interior != part_coats_.interior) return "interior paint";
        const auto missing = [](const std::vector<Layer> &from, const std::vector<Layer> &in) -> const Layer * {
            for (const auto &layer : from)
                if (std::none_of(in.begin(), in.end(), [&](const Layer &other) { return other.id == layer.id; })) return &layer;
            return nullptr;
        };
        if (const auto *layer = missing(snap.layers, layers_)) return layer->name;
        if (const auto *layer = missing(layers_, snap.layers)) return layer->name;
        for (const auto &layer : snap.layers) {
            const auto old = std::find_if(layers_.begin(), layers_.end(), [&](const Layer &other) { return other.id == layer.id; });
            const auto a = layer_rasters_.find(layer.id);
            const auto b = snap.rasters.find(layer.id);
            if (!(*old == layer) || (a == layer_rasters_.end()) != (b == snap.rasters.end()) ||
                (a != layer_rasters_.end() && a->second != b->second)) return layer.name;
        }
        return "layer order";
    }();
    layers_ = snap.layers;
    layer_rasters_ = snap.rasters;
    next_layer_id_ = snap.next_layer_id;
    width_ = snap.width;
    height_ = snap.height;
    color_rgba_ = snap.color;
    active_finish_ = snap.finish;
    part_coats_ = snap.parts;
    dirty_ = true;
    composite_and_upload();
}

void Studio::reset_history() {
    undo_head_ = 0;
    undo_count_ = 0;
    redo_head_ = 0;
    redo_count_ = 0;
    for (auto &s : undo_ring_) s = {};
    for (auto &s : redo_ring_) s = {};
}

bool Studio::can_undo() const { return undo_count_ > 0; }
bool Studio::can_redo() const { return redo_count_ > 0; }

bool Studio::undo() {
    if (source_read_only_ || edit_active_ || undo_count_ == 0) return false;

    // Push current state onto redo ring.
    UndoSnapshot cur = capture_snapshot();
    redo_ring_[redo_head_] = std::move(cur);
    redo_head_ = (redo_head_ + 1) % kMaxUndoSteps;
    if (redo_count_ < kMaxUndoSteps) ++redo_count_;

    // Pop from undo ring.
    undo_head_ = (undo_head_ + kMaxUndoSteps - 1) % kMaxUndoSteps;
    --undo_count_;
    apply_snapshot(undo_ring_[undo_head_]);
    return true;
}

bool Studio::redo() {
    if (source_read_only_ || edit_active_ || redo_count_ == 0) return false;

    // Push current state onto undo ring.
    UndoSnapshot cur = capture_snapshot();
    undo_ring_[undo_head_] = std::move(cur);
    undo_head_ = (undo_head_ + 1) % kMaxUndoSteps;
    if (undo_count_ < kMaxUndoSteps) ++undo_count_;

    // Pop from redo ring.
    redo_head_ = (redo_head_ + kMaxUndoSteps - 1) % kMaxUndoSteps;
    --redo_count_;
    apply_snapshot(redo_ring_[redo_head_]);
    return true;
}

// ============================================================================
// Painting & Livery Tools
// ============================================================================

static uint8_t read_paint_effect(const JsonVal &object) {
    const auto *value = object.find("paint_effect");
    const double effect = value ? value->as_num() : 0.0;
    return effect == 1.0 || effect == 2.0 || effect == 3.0 ? static_cast<uint8_t>(effect) : 0;
}

PaintMaterial material_properties(FinishKind finish) {
    switch (finish) {
    case FinishKind::Metallic: return {0.28f, 0.72f, 0.7f, 1};
    case FinishKind::Matte: return {0.82f, 0.0f, 0.0f};
    case FinishKind::Pearl: return {0.25f, 0.3f, 0.85f, 2};
    case FinishKind::Chrome: return {0.09f, 1.0f, 0.0f};
    case FinishKind::Rust: return {0.94f, 0.12f, 0.0f};
    // Metallic holds the second colour, as a turn around the hue circle.
    case FinishKind::Iridescent: return {0.2f, 0.35f, 1.0f, 3};
    default: return {0.28f, 0.0f, 0.65f};
    }
}

constexpr std::string_view kPanelPaint = "Panel paint: ";

// Transparent artwork layers add color without opting the entire car out of
// its authored base material. Only a new base or a baked material import can
// replace the material represented by the single car-wide shader.
static const Layer* material_layer(const std::vector<Layer>& layers) {
    const auto it = std::find_if(layers.rbegin(), layers.rend(), [](const Layer& layer) {
        return layer.visible && (layer.kind == "fill" || layer.kind == "stock" || (layer.kind == "import" && layer.pbr));
    });
    return it == layers.rend() ? nullptr : &*it;
}

PaintMaterial Studio::base_material() const {
    const auto* layer = material_layer(layers_);
    return layer ? layer->material : material_properties(active_finish_);
}

bool Studio::set_base_material(PaintMaterial material) {
    if (!open_ || source_read_only_ || !std::isfinite(material.roughness) ||
        !std::isfinite(material.metallic) || !std::isfinite(material.clearcoat) || material.effect > 3) return false;
    auto it = std::find_if(layers_.begin(), layers_.end(), [](const auto &layer) {
        return (layer.kind == "fill" || layer.kind == "stock") && layer.visible && !layer.locked;
    });
    if (it == layers_.end()) return false;
    push_undo_snapshot();
    const auto before = body_coat();
    material.roughness = clampf(material.roughness, 0.05f, 1.0f);
    material.metallic = clampf(material.metallic, 0.0f, 1.0f);
    material.clearcoat = clampf(material.clearcoat, 0.0f, 1.0f);
    it->material = material;
    it->pbr = true;
    carry_bumpers(before, false);
    dirty_ = true;
    preview_override_active_ = false;
    composite_and_upload();
    return true;
}

std::optional<PartCoat> Studio::body_coat() const {
    if (layers_.empty()) return {};
    const auto &base = layers_.front();
    if (base.kind != "fill" && !(base.kind == "stock" && base.stock_tinted)) return {};
    return PartCoat{true, base.color_rgba | 0xFFu, base.finish, false, base.pbr ? base.material : material_properties(base.finish)};
}

// Call after repainting the body: bumpers still wearing its previous paint change with it.
void Studio::carry_bumpers(const std::optional<PartCoat> &before, bool unpainted_too) {
    const auto after = body_coat();
    if (!after) return;
    for (const auto part : {CarPart::FrontBumper, CarPart::RearBumper})
        if (auto &coat = part_coats_[part]; supports_part(part) && (coat.painted || unpainted_too) && follows_body(coat, before)) coat = *after;
}

// The coats on screen, which include the colour under the pointer.
PartCoats Studio::shown_coats() const {
    PartCoats coats = part_coats_;
    const auto body = body_coat();
    if (!preview_override_active_ || (preview_finish_only_ && !body)) return coats;
    const PartCoat next{true, (preview_finish_only_ ? body->rgba : preview_override_rgba_) | 0xFFu, preview_override_finish_, false,
                        material_properties(preview_override_finish_)};
    for (const auto part : {CarPart::FrontBumper, CarPart::RearBumper})
        if (supports_part(part) && follows_body(coats[part], body)) coats[part] = next;
    return coats;
}

bool Studio::match_everything_to_body() {
    const auto body = body_coat();
    if (!open_ || source_read_only_ || edit_active_ || !body) return false;
    set_preview_override(false, 0, FinishKind::Solid);
    push_undo_snapshot();
    std::erase_if(layers_, [&](const Layer &layer) {
        const bool panel = layer.kind == "paint" && !layer.locked && layer.name.starts_with(kPanelPaint);
        if (panel) layer_rasters_.erase(layer.id);
        return panel;
    });
    for (const auto part : {CarPart::FrontBumper, CarPart::RearBumper}) if (supports_part(part)) part_coats_[part] = *body;
    dirty_ = true;
    composite_and_upload();
    return true;
}

std::string Studio::covering_picture() const {
    for (auto layer = layers_.rbegin(); layer != layers_.rend(); ++layer) {
        if (layer->kind != "import" || !layer->visible || layer->opacity < 1.f) continue;
        const auto raster = layer_rasters_.find(layer->id);
        if (raster == layer_rasters_.end() || !raster->second) continue;
        const auto &rgba = raster->second->rgba;
        bool opaque = !rgba.empty();
        for (size_t at = 3; opaque && at < rgba.size(); at += 4) opaque = rgba[at] == 255;
        if (opaque) return layer->name;
    }
    return {};
}

bool Studio::fill_whole_car(uint32_t rgba, FinishKind finish, bool finish_only) {
    if (source_read_only_ || (!layers_.empty() && (layers_.front().kind == "fill" || layers_.front().kind == "stock") && layers_.front().locked)) return false;
    const auto before = body_coat();
    rgba |= 0xFFu;
    preview_override_active_ = false;
    push_undo_snapshot();
    // Keep the original immutable texture as the detail source across
    // swatches, saves and undo. Never tint the previous composited result.
    if (!layers_.empty() && layers_.front().kind=="stock") {
        auto& base=layers_.front();
        if (!finish_only) {
            base.stock_tinted=true;
            base.color_rgba=color_rgba_=rgba;
        }
        if (!base.pbr || base.finish!=finish) base.material=material_properties(finish);
        base.finish=active_finish_=finish;
        base.visible=base.pbr=dirty_=true;
        carry_bumpers(before);
        composite_and_upload();
        return true;
    }
    active_finish_ = finish;
    color_rgba_ = rgba;
    dirty_ = true;

    // Update bottom fill layer if present, else insert one at the bottom.
    if (!layers_.empty() && layers_.front().kind == "fill") {
        layers_.front().color_rgba = rgba;
        if (layers_.front().finish != finish || !layers_.front().pbr)
            layers_.front().material = material_properties(finish);
        layers_.front().finish = finish;
        layers_.front().pbr = true;
        layers_.front().visible = true;
        layers_.front().opacity = 1.0f;
    } else {
        Layer fill;
        fill.id = next_layer_id_++;
        fill.name = std::string("Base ") + finish_kind_name(finish);
        fill.kind = "fill";
        fill.visible = true;
        fill.color_rgba = rgba;
        fill.finish = finish;
        fill.material = material_properties(finish);
        fill.pbr = true;
        fill.opacity = 1.0f;
        layers_.insert(layers_.begin(), std::move(fill));
    }
    carry_bumpers(before);
    composite_and_upload();
    return true;
}

bool Studio::can_keep_rust() const {
    return clean_coat_ && (compatible_stock_ids_.empty() || added_car::paint(compatible_stock_ids_.front()).empty()) && !source_read_only_ && !layers_.empty() && layers_.front().kind=="stock" &&
           layers_.front().stock_tinted && !layers_.front().locked;
}

bool Studio::keep_rust() const { return !layers_.empty() && layers_.front().keep_rust; }

bool Studio::set_keep_rust(bool keep) {
    if (!can_keep_rust()) return false;
    if (layers_.front().keep_rust==keep) return true;
    preview_override_active_ = false;
    push_undo_snapshot();
    layers_.front().keep_rust = keep;
    dirty_ = true;
    composite_and_upload();
    return true;
}

// The 64 px tiles of a picture that have to be drawn again.
struct Studio::Tiles {
    int width, height, columns, rows;
    std::vector<uint8_t> marked;
    Tiles(uint32_t w, uint32_t h) : width(int(w)), height(int(h)), columns((width + projection::tile - 1) / projection::tile),
        rows((height + projection::tile - 1) / projection::tile), marked(size_t(columns) * rows) {}
    bool any() const { return std::find(marked.begin(), marked.end(), 1) != marked.end(); }
    void all() { std::fill(marked.begin(), marked.end(), uint8_t(1)); }
    void add(const Tiles &other) { for (size_t n = 0; n < marked.size(); ++n) marked[n] |= other.marked[n]; }
    void add(const projection::Coverage &coverage) {
        for (int row = 0; row < rows; ++row) for (int column = 0; column < columns; ++column)
            if (coverage.block(column, row)) marked[size_t(row) * columns + column] = 1;
    }
    void add(int x0, int y0, int x1, int y1) {
        x0 = std::max(x0, 0); y0 = std::max(y0, 0); x1 = std::min(x1, width); y1 = std::min(y1, height);
        if (x0 >= x1 || y0 >= y1) return;
        for (int row = y0 / projection::tile; row <= (y1 - 1) / projection::tile; ++row)
            for (int column = x0 / projection::tile; column <= (x1 - 1) / projection::tile; ++column) marked[size_t(row) * columns + column] = 1;
    }
    struct Run { int x0, y0, x1, y1; };
    // Pixel rectangles one tile high, so that they can be drawn side by side.
    std::vector<Run> runs() const {
        std::vector<Run> out;
        for (int row = 0; row < rows; ++row) for (int column = 0; column < columns;) {
            const auto *line = marked.data() + size_t(row) * columns;
            if (!line[column]) { ++column; continue; }
            const int first = column;
            while (column < columns && line[column]) ++column;
            out.push_back({first * projection::tile, row * projection::tile,
                           std::min(width, column * projection::tile), std::min(height, (row + 1) * projection::tile)});
        }
        return out;
    }
    std::vector<native::LiveryRegion> regions() const {
        std::vector<native::LiveryRegion> out;
        for (const auto &run : runs()) {
            const auto above = std::find_if(out.rbegin(), out.rend(), [&](const auto &r) {
                return r.x == uint32_t(run.x0) && r.width == uint32_t(run.x1 - run.x0) && r.y + r.height == uint32_t(run.y0);
            });
            if (above != out.rend()) above->height += uint32_t(run.y1 - run.y0);
            else out.push_back({uint32_t(run.x0), uint32_t(run.y0), uint32_t(run.x1 - run.x0), uint32_t(run.y1 - run.y0)});
        }
        return out;
    }
};

void Studio::run_parallel(size_t count, const std::function<void(size_t)> &body) const {
    if (parallel_ && count > 1) parallel_(count, body);
    else for (size_t n = 0; n < count; ++n) body(n);
}

namespace {
struct PixelRect { int x0, y0, x1, y1; };
bool png_asset(const std::string &key) { return key.size() >= 4 && to_lower_ascii(key.substr(key.size() - 4)) == ".png"; }
bool surface_vinyl(const Layer &l) { return (l.kind == "decal" || l.kind == "text") && l.projector_triangle != UINT32_MAX; }
bool placed_vinyl(const Layer &l) { return l.sheet || surface_vinyl(l); }
bool same_projection(const Layer &a, const Layer &b) {
    if (a.sheet && b.sheet) return a.uv_x == b.uv_x && a.uv_y == b.uv_y && a.uv_w == b.uv_w && a.uv_h == b.uv_h &&
        a.rot_deg == b.rot_deg && a.skew == b.skew && a.flip_x == b.flip_x;
    return surface_vinyl(a) && surface_vinyl(b) && a.projector_triangle == b.projector_triangle && a.surface == b.surface &&
           a.uv_x == b.uv_x && a.uv_y == b.uv_y && a.uv_w == b.uv_w && a.uv_h == b.uv_h && a.rot_deg == b.rot_deg && a.skew == b.skew &&
           a.flip_x == b.flip_x && a.projector_depth == b.projector_depth && a.projector_angle == b.projector_angle;
}
// Texels a flat (UV) vinyl can touch.
PixelRect flat_bounds(const Layer &layer, uint32_t width, uint32_t height) {
    const float half_diag = 0.5f * std::hypot(layer.uv_w * (1.f + std::abs(layer.skew)), layer.uv_h);
    return {static_cast<int>(std::floor((layer.uv_x - half_diag) * static_cast<float>(width))) - 1,
            static_cast<int>(std::floor((layer.uv_y - half_diag) * static_cast<float>(height))) - 1,
            static_cast<int>(std::ceil((layer.uv_x + half_diag) * static_cast<float>(width))) + 1,
            static_cast<int>(std::ceil((layer.uv_y + half_diag) * static_cast<float>(height))) + 1};
}
}  // namespace

// The unfolded car and where every texel of each picture lies on it.
struct Studio::Sheet {
    uint32_t mesh = 0;
    sheet::Layout layout;
    std::array<std::array<float, 4>, 3> bounds;  // of each surface on the sheet: x0, y0, x1, y1
    std::array<std::shared_ptr<const sheet::Map>, 3> maps;
    struct Face { uint32_t triangle; sheet::Point at[3]; };
    std::vector<Face> faces;
    sheet::Placement placement(const Layer &l) const {
        return {l.uv_x, l.uv_y, l.uv_w * layout.body_length, l.uv_h * layout.body_length, l.rot_deg, l.skew, l.flip_x};
    }
    bool reaches(const Layer &l, PaintSurface surface) const {
        if (!layout.valid()) return false;
        float low[2]{2, 2}, high[2]{-2, -2};
        const auto place = placement(l);
        for (float x : {-.5f, .5f}) for (float y : {-.5f, .5f}) {
            const auto p = sheet::place(layout, place, x, y);
            low[0] = std::min(low[0], p.x); high[0] = std::max(high[0], p.x);
            low[1] = std::min(low[1], p.y); high[1] = std::max(high[1], p.y);
        }
        const auto &b = bounds[static_cast<size_t>(surface)];
        return low[0] <= b[2] && high[0] >= b[0] && low[1] <= b[3] && high[1] >= b[1];
    }
    const sheet::Map &map(const std::vector<MeshTriangle> &triangles, PaintSurface surface, uint32_t w, uint32_t h, const Parallel &parallel) {
        auto &known = maps[static_cast<size_t>(surface)];
        if (!known || known->width != w || known->height != h) known = std::make_shared<sheet::Map>(triangles, layout, w, h, surface, parallel);
        return *known;
    }
};

Studio::Sheet &Studio::unfolded() {
    if (!sheet_ || sheet_->mesh != mesh_revision_) {
        auto next = std::make_shared<Sheet>();
        next->mesh = mesh_revision_;
        next->layout = sheet::measure(triangles_);
        next->bounds.fill({2, 2, -1, -1});
        if (next->layout.valid()) for (const auto &t : triangles_) {
            if (!t.paintable) continue;
            auto &b = next->bounds[static_cast<size_t>(surface_of(t))];
            Sheet::Face face{uint32_t(&t - triangles_.data()), {}};
            int placed = 0;
            for (int i = 0; i < 3; ++i) {
                sheet::Point p;
                if (!sheet::unfold(next->layout, projection::vec(t.v[i]), projection::vec(t.n[i]), sheet::face_direction(t), p)) continue;
                b = {std::min(b[0], p.x), std::min(b[1], p.y), std::max(b[2], p.x), std::max(b[3], p.y)};
                face.at[i] = p;
                ++placed;
            }
            if (placed == 3) next->faces.push_back(face);
        }
        sheet_ = std::move(next);
    }
    return *sheet_;
}

const sheet::Layout &Studio::sheet_layout() { return unfolded().layout; }

bool Studio::sheet_from_screen(float norm_x, float norm_y, float aspect, float &u, float &v) {
    const auto &car = unfolded();
    const auto hit = raycast_screen(norm_x, norm_y, aspect);
    sheet::Point p;
    if (!car.layout.valid() || !hit.hit || hit.tri_idx >= triangles_.size() ||
        !sheet::unfold(car.layout, projection::vec(hit.pos), projection::vec(hit.normal), sheet::face_direction(triangles_[hit.tri_idx]), p)) return false;
    u = p.x; v = p.y;
    return true;
}

bool Studio::screen_from_sheet(float u, float v, float aspect, float &norm_x, float &norm_y) {
    using namespace projection;
    const auto &car = unfolded();
    const auto camera = get_camera_basis();
    const float reach = std::tan(camera.fov_deg * .00872664626f);
    float nearest = 1e30f;
    for (const auto &face : car.faces) {
        const auto &a = face.at[0], &b = face.at[1], &c = face.at[2];
        if (u < std::min({a.x, b.x, c.x}) || u > std::max({a.x, b.x, c.x}) || v < std::min({a.y, b.y, c.y}) || v > std::max({a.y, b.y, c.y})) continue;
        const float area = (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
        if (std::abs(area) < 1e-12f) continue;
        const float wb = ((u - a.x) * (c.y - a.y) - (c.x - a.x) * (v - a.y)) / area, wc = ((b.x - a.x) * (v - a.y) - (u - a.x) * (b.y - a.y)) / area;
        if (wb < 0 || wc < 0 || wb + wc > 1) continue;
        const auto &t = triangles_[face.triangle];
        const V3 away = sub(interpolate(t.v, {1 - wb - wc, wb, wc}), vec(camera.eye));
        const float depth = dot(away, vec(camera.forward));
        if (depth < 1e-3f || depth >= nearest || dot(sheet::face_direction(t), away) >= 0) continue;
        nearest = depth;
        norm_x = .5f + .5f * dot(away, vec(camera.right)) / (depth * reach * aspect);
        norm_y = .5f - .5f * dot(away, vec(camera.up)) / (depth * reach);
    }
    if (nearest > 1e29f) return false;
    const auto front = raycast_screen(norm_x, norm_y, aspect);  // hidden behind another part?
    return !front.hit || dot(sub(vec(front.pos), vec(camera.eye)), vec(camera.forward)) > nearest - .03f * car.layout.body_length;
}

void Studio::sheet_layer_point(const Layer &layer, float x, float y, float &u, float &v) {
    const auto &car = unfolded();
    const auto p = sheet::place(car.layout, car.placement(layer), x, y);
    u = p.x; v = p.y;
}

bool Studio::set_mirrored(uint32_t id, bool on) {
    Layer *layer = find_layer(id);
    if (source_read_only_ || !layer || layer->locked || !layer->sheet || next_layer_id_ >= UINT32_MAX - 3) return false;
    Layer *mirror = find_layer(layer->mirror_id);
    if (on == (mirror != nullptr)) return true;
    if (mirror && mirror->locked) return false;
    preview_override_active_ = false;
    push_undo_snapshot();
    if (mirror) {
        const uint32_t gone = mirror->id;
        layer->mirror_id = 0;
        layer_rasters_.erase(gone);
        std::erase_if(layers_, [&](const Layer &l) { return l.id == gone; });
    } else {
        Layer copy = *layer;
        copy.id = next_layer_id_++;
        copy.mirror_id = id;
        copy.name += " (Mirror)";
        copy.uv_x = 1.f - copy.uv_x;
        copy.rot_deg = -copy.rot_deg;
        copy.skew = -copy.skew;
        copy.flip_x = copy.mirror_readable ? copy.flip_x : !copy.flip_x;
        layer->mirror_id = copy.id;
        if (const auto it = layer_rasters_.find(id); it != layer_rasters_.end()) { const auto raster = it->second; layer_rasters_[copy.id] = raster; }
        layers_.insert(layers_.begin() + (layer - layers_.data()) + 1, std::move(copy));
    }
    dirty_ = true;
    composite_and_upload();
    return true;
}

std::shared_ptr<const Studio::RasterImage> Studio::sized_for(const std::shared_ptr<const RasterImage> &image, float texels_across) {
    std::erase_if(scaled_, [](const Scaled &s) { return s.source.expired(); });
    size_t level = 0;
    for (float width = float(image->width); width > texels_across * 1.5f && level < 12; width *= .5f) ++level;
    if (!level) return image;
    auto known = std::find_if(scaled_.begin(), scaled_.end(), [&](const Scaled &s) { return s.source.lock() == image; });
    if (known == scaled_.end()) known = scaled_.insert(scaled_.end(), Scaled{image, {}});
    while (known->levels.size() < level) {
        const RasterImage &from = known->levels.empty() ? *image : *known->levels.back();
        if (from.width < 4 || from.height < 4) break;
        auto half = std::make_shared<RasterImage>();
        half->width = from.width / 2; half->height = from.height / 2;
        half->rgba.resize(size_t(half->width) * half->height * 4u);
        run_parallel(half->height, [&](size_t y) {
            for (size_t x = 0; x < half->width; ++x) {
                uint32_t sum[4]{};
                for (size_t k = 0; k < 4; ++k) {
                    const uint8_t *p = &from.rgba[((2 * y + k / 2) * from.width + 2 * x + k % 2) * 4u];
                    for (int c = 0; c < 3; ++c) sum[c] += uint32_t(p[c]) * p[3];
                    sum[3] += p[3];
                }
                uint8_t *o = &half->rgba[(y * half->width + x) * 4u];
                for (int c = 0; c < 3; ++c) o[c] = sum[3] ? uint8_t((sum[c] + sum[3] / 2) / sum[3]) : 0;
                o[3] = uint8_t((sum[3] + 2) / 4);
            }
        });
        known->levels.push_back(std::move(half));
    }
    return known->levels.empty() ? image : known->levels[std::min(level, known->levels.size()) - 1];
}

std::shared_ptr<const Studio::RasterImage> Studio::vinyl_raster(const Layer &layer) const {
    // A mirror wears the picture its partner already has.
    for (const auto &other : layers_)
        if (other.id != layer.id && other.vinyl == layer.vinyl && other.vinyl_colors == layer.vinyl_colors)
            if (const auto it = layer_rasters_.find(other.id); it != layer_rasters_.end()) return it->second;
    auto drawn = ::vinyl::rasterize(*layer.vinyl, layer.vinyl_colors, 1024);
    return std::make_shared<RasterImage>(RasterImage{drawn.width, drawn.height, std::move(drawn.rgba)});
}

uint32_t Studio::add_vinyl(const ::vinyl::Item &item, bool mirror) {
    if (!open_ || source_read_only_ || next_layer_id_ >= UINT32_MAX - 3) return 0;
    const auto &layout = sheet_layout();
    if (!layout.valid()) return 0;
    Layer layer;
    layer.name = item.name;
    layer.kind = "decal";
    layer.sheet = true;
    const auto &place = item.placement;
    const float across = place.stretch ? layout.width / layout.body_length : 1.f, along = place.stretch ? layout.height / layout.body_length : 1.f;
    layer.uv_x = clampf(place.u, 0.f, 1.f);
    layer.uv_y = clampf(place.v, 0.f, 1.f);
    layer.uv_w = clampf(place.width * across, .005f, 2.f);
    layer.uv_h = clampf(place.height * along, .005f, 2.f);
    layer.rot_deg = std::remainder(place.rotation, 360.f);
    layer.mirror_readable = place.readable;
    std::shared_ptr<const RasterImage> raster;
    if (item.art) {
        layer.asset_key = "vinyl";
        layer.vinyl = item.art;
        layer.vinyl_colors.assign(item.art->palette.begin(), item.art->palette.begin() + item.art->parts);
        raster = vinyl_raster(layer);
    } else {
        ::vinyl::Image image;
        if (!::vinyl::read_picture(item.image, 2048, image)) return 0;
        layer.asset_key = "embedded_png";
        raster = std::make_shared<RasterImage>(RasterImage{image.width, image.height, std::move(image.rgba)});
    }
    preview_override_active_ = false;
    push_undo_snapshot();
    layer.id = next_layer_id_++;
    layer_rasters_[layer.id] = raster;
    layers_.push_back(layer);
    const uint32_t id = layer.id;
    if (mirror) {
        layers_.back().mirror_id = next_layer_id_;
        layer.id = next_layer_id_++;
        layer.mirror_id = id;
        layer.name += " (Mirror)";
        layer.uv_x = 1.f - layer.uv_x;
        layer.rot_deg = -layer.rot_deg;
        layer.flip_x = !layer.mirror_readable;
        layer_rasters_[layer.id] = raster;
        layers_.push_back(std::move(layer));
    }
    dirty_ = true;
    composite_and_upload();
    return id;
}

bool Studio::set_vinyl_color(uint32_t id, size_t part, uint32_t rgba) {
    Layer *layer = find_layer(id);
    if (source_read_only_ || !layer || layer->locked || !layer->vinyl || part >= layer->vinyl_colors.size()) return false;
    if (layer->vinyl_colors[part] == rgba) return true;
    push_undo_snapshot();
    preview_override_active_ = false;
    layer->vinyl_colors[part] = rgba;
    layer_rasters_[id] = vinyl_raster(*layer);
    if (Layer *mirror = find_layer(layer->mirror_id); mirror && !mirror->locked && mirror->vinyl == layer->vinyl) {
        mirror->vinyl_colors = layer->vinyl_colors;
        layer_rasters_[mirror->id] = layer_rasters_[id];
    }
    dirty_ = true;
    composite_and_upload();
    return true;
}

bool Studio::match_car_finish(uint32_t id) {
    Layer *layer = find_layer(id);
    if (source_read_only_ || !layer || layer->locked || (layer->kind != "text" && layer->kind != "decal")) return false;
    push_undo_snapshot();
    preview_override_active_ = false;
    for (Layer *one : {layer, find_layer(layer->mirror_id)}) if (one && !one->locked) {
        one->finish = FinishKind::Solid;
        one->material = {};
        one->pbr = false;
    }
    dirty_ = true;
    composite_and_upload();
    return true;
}

// `previous` is from the same mesh and size, so its placements can be reused.
const projection::SharedTexels *Studio::shared_texels(PaintSurface surface, uint32_t w, uint32_t h) {
    if (surface != PaintSurface::Body) return nullptr;
    if (shared_mesh_ != mesh_revision_) { shared_texels_.clear(); shared_mesh_ = mesh_revision_; }
    for (const auto &known : shared_texels_) if (known->width == w && known->height == h) return known.get();
    if (shared_texels_.size() > 1) shared_texels_.pop_back();  // the last canvas size; the probe's stays
    shared_texels_.push_back(std::make_shared<projection::SharedTexels>(triangles_, w, h, parallel_));
    return shared_texels_.back().get();
}

Studio::Artwork Studio::gather_artwork(PaintSurface surface, uint32_t w, uint32_t h, const Artwork *previous) {
    Artwork art;
    for (const auto &layer : layers_) {
        if ((layer.surface != surface && !layer.sheet) || !layer.visible || layer.opacity <= 0.f) continue;
        if (layer.sheet && !unfolded().reaches(layer, surface)) continue;
        std::shared_ptr<const RasterImage> raster;
        if (const auto it = layer_rasters_.find(layer.id); it != layer_rasters_.end()) raster = it->second;
        const bool vinyl = surface_vinyl(layer);
        if (!raster && !vinyl && (layer.kind == "decal" || layer.kind == "text") && png_asset(layer.asset_key))
            raster = load_decal_png_cached(layer.asset_key);
        std::shared_ptr<const projection::Coverage> coverage;
        if (layer.sheet) {
            auto &car = unfolded();
            const auto place = car.placement(layer);
            const auto &map = car.map(triangles_, surface, w, h, parallel_);
            if (raster) raster = sized_for(raster, place.width / map.texel);
            if (previous) for (size_t n = 0; n < previous->layers.size() && !coverage; ++n)
                if (previous->layers[n].id == layer.id && same_projection(previous->layers[n], layer)) coverage = previous->coverage[n];
            if (!coverage) coverage = std::make_shared<projection::Coverage>(sheet::coverage(map, car.layout, place, !layer.mirror_id, parallel_));
        } else if (vinyl) {
            if (previous) for (size_t n = 0; n < previous->layers.size() && !coverage; ++n)
                if (same_projection(previous->layers[n], layer)) coverage = previous->coverage[n];
            projection::Frame frame;
            if (!coverage && w > 1 && h > 1 && projection::frame(triangles_, layer.projector_triangle, layer.uv_x, layer.uv_y, frame, false, surface)) {
                const float scale = std::max(.01f, model_radius_ * 2.f);
                coverage = std::make_shared<projection::Coverage>(projection::coverage(triangles_, frame, w, h,
                    std::max(.005f, layer.uv_w) * scale, std::max(.005f, layer.uv_h) * scale, layer.projector_depth * scale,
                    layer.projector_angle, layer.rot_deg, layer.skew, layer.flip_x, surface, parallel_, shared_texels(surface, w, h)));
            }
        }
        // Keep only what shows, so that renaming or grouping repaints nothing.
        Layer shown = layer;
        shown.name.clear(); shown.group_name.clear();
        shown.locked = shown.mirror_readable = false;
        shown.group_id = shown.mirror_id = 0;
        art.layers.push_back(std::move(shown));
        art.rasters.push_back(std::move(raster));
        art.coverage.push_back(std::move(coverage));
    }
    return art;
}

// A tile that no changed layer touches, before or after, shows the same layers in
// the same order. `strokes` bounds what a brush changed in the paint layers.
void Studio::mark_changes(const Artwork &before, const Artwork &after, const Tiles *strokes, Tiles &dirty) {
    const auto mark = [&](const Artwork &art, size_t n) {
        const auto &layer = art.layers[n];
        if (placed_vinyl(layer)) { if (art.coverage[n]) dirty.add(*art.coverage[n]); }
        else if (layer.kind == "decal" || layer.kind == "text") {
            const auto b = flat_bounds(layer, uint32_t(dirty.width), uint32_t(dirty.height));
            dirty.add(b.x0, b.y0, b.x1, b.y1);
        } else if (strokes && (layer.kind == "paint" || layer.kind == "import")) dirty.add(*strokes);
        else dirty.all();
    };
    const auto same = [&](size_t a, size_t b) { return before.rasters[a] == after.rasters[b] && before.layers[a] == after.layers[b]; };
    const size_t old_count = before.layers.size(), new_count = after.layers.size();
    size_t first = 0, last = 0;
    while (first < old_count && first < new_count && same(first, first)) ++first;
    while (last < old_count - first && last < new_count - first && same(old_count - 1 - last, new_count - 1 - last)) ++last;
    for (size_t n = first; n < std::max(old_count, new_count) - last; ++n) {
        if (old_count == new_count && same(n, n)) continue;
        if (n < old_count - last) mark(before, n);
        if (n < new_count - last) mark(after, n);
    }
}

template <class Blend>
void Studio::draw_projected_layer(const Layer &layer, const RasterImage *image, const projection::Coverage &coverage,
                                  uint8_t *canvas, uint32_t w, uint32_t h,
                                  int x0, int y0, int x1, int y1, Blend &&blend) const {
    if(!image && (layer.asset_key=="embedded_png" || layer.asset_key=="vinyl"))return;
    const float layer_op=clampf(layer.opacity,0.f,1.f);
    const float inv_w=1.f/float(w-1),inv_h=1.f/float(h-1);
    const float ta=layer_op*float(rgba_a(layer.color_rgba))/255.f;
    constexpr int tile=projection::tile;
    for(int row=y0/tile;row*tile<y1;++row)for(int column=x0/tile;column*tile<x1;++column){
      const auto* block=coverage.block(column,row);
      if(!block)continue;
      for(int y=std::max(y0,row*tile);y<std::min(y1,(row+1)*tile);++y)for(int x=std::max(x0,column*tile);x<std::min(x1,(column+1)*tile);++x){
        const auto packed=block[(y-row*tile)*tile+x-column*tile];
        if(!packed||packed==projection::blocked)continue;
        const auto s=projection::decode(packed);
        uint8_t* dst=canvas+(size_t(y)*w+size_t(x))*4u;
        uint8_t c[4];
        if(image && layer.sheet){
            const float fx=clampf((s.x+.5f)*float(image->width)-.5f,0.f,float(image->width-1)),fy=clampf((s.y+.5f)*float(image->height)-.5f,0.f,float(image->height-1));
            const uint32_t ix=uint32_t(fx),iy=uint32_t(fy),jx=std::min(ix+1,image->width-1),jy=std::min(iy+1,image->height-1);
            const float tx=fx-float(ix),ty=fy-float(iy);
            float sum[4]{};
            const auto add=[&](uint32_t px,uint32_t py,float weight){
                const uint8_t* p=image->rgba.data()+(size_t(py)*image->width+px)*4u;const float a=weight*float(p[3]);
                sum[0]+=a*float(p[0]);sum[1]+=a*float(p[1]);sum[2]+=a*float(p[2]);sum[3]+=a;
            };
            add(ix,iy,(1-tx)*(1-ty));add(jx,iy,tx*(1-ty));add(ix,jy,(1-tx)*ty);add(jx,jy,tx*ty);
            if(sum[3]<=.5f)continue;
            const auto tint=[&](float v,uint8_t by){return uint8_t(v/sum[3]*float(by)/255.f+.5f);};
            blend(dst,tint(sum[0],rgba_r(layer.color_rgba)),tint(sum[1],rgba_g(layer.color_rgba)),tint(sum[2],rgba_b(layer.color_rgba)),ta*sum[3]/255.f);
        }else if(image){
            const auto sx=std::min(image->width-1,uint32_t((s.x+.5f)*float(image->width-1)+.5f));
            const auto sy=std::min(image->height-1,uint32_t((s.y+.5f)*float(image->height-1)+.5f));
            const uint8_t* p=image->rgba.data()+(size_t(sy)*image->width+sx)*4u;
            blend(dst,uint8_t(uint32_t(p[0])*rgba_r(layer.color_rgba)/255),
                uint8_t(uint32_t(p[1])*rgba_g(layer.color_rgba)/255),uint8_t(uint32_t(p[2])*rgba_b(layer.color_rgba)/255),ta*float(p[3])/255.f);
        }else if(layer.kind=="text"){
            const auto& style=layer.text_style;
            auto blend_text=[&](uint32_t rgba){blend(dst,rgba_r(rgba),rgba_g(rgba),rgba_b(rgba),rgba_a(rgba)/255.f*layer_op);};
            if(rgba_a(style.background_rgba))blend_text(style.background_rgba);
            if(stencil_coverage(layer.text,style,s.x,s.y)>0.f)blend_text(layer.color_rgba);
            else if(style.outline>0.f&&rgba_a(style.outline_rgba)){
                const float ox=std::min(.20f,style.outline*layer.uv_h/layer.uv_w),oy=style.outline;
                bool hit=false;for(int sy=-1;sy<=1&&!hit;++sy)for(int sx=-1;sx<=1;++sx)
                    if((sx||sy)&&stencil_coverage(layer.text,style,s.x+sx*ox,s.y+sy*oy)>0.f){hit=true;break;}
                if(hit)blend_text(style.outline_rgba);
            }
        }else{
            const float cov=eval_procedural_shape(layer.asset_key,s.x,s.y);
            if(cov<=1e-4f)continue;
            eval_finish_pixel(layer.pbr&&layer.finish!=FinishKind::Rust?FinishKind::Solid:layer.finish,layer.color_rgba,uint32_t(x),uint32_t(y),float(x)*inv_w,float(y)*inv_h,c);
            blend(dst,c[0],c[1],c[2],cov*ta);
        }
      }
    }
}

bool Studio::supports_part(CarPart part) const {
    if (part == CarPart::Interior)
        return std::any_of(triangles_.begin(), triangles_.end(), [](const MeshTriangle &t) {
            const std::string_view name = std::string_view(t.part_name).substr(t.part_name.rfind(':') + 1);
            return std::any_of(std::begin(kInteriorTextures), std::end(kInteriorTextures), [&](auto cabin) { return same_texture(name, cabin); });
        });
    const auto wanted = part == CarPart::FrontBumper ? PaintSurface::FrontBumper : PaintSurface::RearBumper;
    // Cars with their own wheel models (NASCAR, Phantom) have no factory body atlas either.
    return std::any_of(triangles_.begin(), triangles_.end(), [&](const MeshTriangle &t) {
        return part == CarPart::Rims ? t.paintable : surface_of(t) == wanted;
    });
}

bool Studio::set_part_coat(CarPart part, const PartCoat &coat) {
    if (source_read_only_ || !open_ || !supports_part(part) || coat.finish >= FinishKind::Count) return false;
    PartCoat next = coat.painted ? coat : PartCoat{};
    next.factory = !coat.painted && coat.factory;
    next.rgba |= 0xFFu;
    if (is_unglossed(part)) next.finish = FinishKind::Solid;
    next.material = coat.painted ? material_properties(next.finish) : PaintMaterial{};
    if (const auto body = body_coat(); coat.painted && !is_unglossed(part) && follows_body(next, body)) next.material = body->material;
    if (part_coats_[part] == next) return true;
    set_preview_override(false, 0, FinishKind::Solid);
    push_undo_snapshot();
    part_coats_[part] = next;
    dirty_ = true;
    compose_parts();
    return true;
}

bool Studio::surface_mirrors(PaintSurface surface) const {
    if (surface == PaintSurface::Body) return false;
    // Compare where the left and right halves of the outward faces land in the texture.
    constexpr int n = 128;
    std::array<uint8_t, n * n> side{};
    const float direction = surface == PaintSurface::FrontBumper ? 1.f : -1.f;
    for (const auto &t : triangles_) {
        if (surface_of(t) != surface || (t.n[0][2] + t.n[1][2] + t.n[2][2]) * direction < 1.5f) continue;
        for (int y = 0; y < n; ++y) for (int x = 0; x < n; ++x) {
            projection::V3 b;
            if (!projection::bary(t, (x + .5f) / n, (y + .5f) / n, b)) continue;
            const float at = projection::interpolate(t.v, b)[0] - paint_middle_;
            if (std::abs(at) > model_radius_ * .05f) side[size_t(y) * n + x] |= at < 0 ? 1 : 2;
        }
    }
    const auto used = std::count_if(side.begin(), side.end(), [](uint8_t s) { return s != 0; });
    return used && std::count(side.begin(), side.end(), 3) * 2 > used;
}

float Studio::surface_height(PaintSurface surface) const {
    float low = std::numeric_limits<float>::max(), high = std::numeric_limits<float>::lowest();
    for (const auto &t : triangles_) {
        if (surface_of(t) != surface) continue;
        for (const auto &p : t.v) { low = std::min(low, p[1]); high = std::max(high, p[1]); }
    }
    return high > low ? (high - low) / (model_radius_ * 2.f) : 1.f;
}

Studio::PartState Studio::part_state() const {
    PartState state{livery_id_, width_, height_, mesh_revision_, shown_coats(), {}, {}, factory_paint_};
    for (const auto &layer : layers_) {
        if ((layer.surface == PaintSurface::Body && !layer.sheet) || !layer.visible || layer.opacity <= 0.f) continue;
        state.art.push_back(layer);
        const auto raster = layer_rasters_.find(layer.id);
        state.rasters.push_back(raster == layer_rasters_.end() ? nullptr : raster->second);
    }
    return state;
}

// Bumpers, rims and cabins have their own textures; rebuild them only when something
// they show has changed.
void Studio::compose_parts() {
    auto state = part_state();
    if (composed_parts_ && *composed_parts_ == state) return;
    const auto previous = std::exchange(composed_parts_, std::move(state));
    const bool fresh = !previous || previous->livery != livery_id_;
    const auto &coats = composed_parts_->coats;
    for (size_t n = 0; n < 2; ++n) {
        Tiles dirty(width_, height_);
        bool changed = true;
        if (source_read_only_ && baked_bumpers_[n]) { bumpers_[n] = baked_bumpers_[n]; dirty.all(); }
        else changed = draw_bumper(n ? PaintSurface::RearBumper : PaintSurface::FrontBumper, dirty);
        const auto &coat = coats[static_cast<CarPart>(n)];
        if (!livery_id_ || (!changed && !fresh && previous->coats[static_cast<CarPart>(n)].material == coat.material)) continue;
        const auto &image = bumpers_[n];
        const auto regions = fresh || !dirty.any() ? std::vector<native::LiveryRegion>{} : dirty.regions();
        static const std::vector<uint8_t> factory;
        publish_bumper(livery_id_, n, image ? image->width : 0, image ? image->height : 0, image ? image->rgba : factory,
                       coat.painted, coat.painted ? coat.material : PaintMaterial{}, regions);
    }
    if (livery_id_ && (fresh || previous->coats.rims != coats.rims))
        publish_tinted(livery_id_, false, part_coats_.rims.painted, part_coats_.rims.rgba, game_data_root());
    if (livery_id_ && (fresh || previous->coats.interior != coats.interior))
        publish_tinted(livery_id_, true, part_coats_.interior.painted, part_coats_.interior.rgba, game_data_root());
}

// Brings one bumper up to date. False when it already was; `dirty` stays empty
// when the whole picture was replaced.
bool Studio::draw_bumper(PaintSurface surface, Tiles &dirty) {
    const size_t n = surface == PaintSurface::FrontBumper ? 0 : 1;
    auto &picture = composed_bumpers_[n];
    auto &image = bumpers_[n];
    auto coat = composed_parts_->coats[static_cast<CarPart>(n)];
    coat.material = {};  // changes how the paint shines, not the picture
    const bool has_art = std::any_of(layers_.begin(), layers_.end(), [&](const Layer &l) {
        return l.visible && l.opacity > 0.f && (l.sheet ? unfolded().reaches(l, surface) : l.surface == surface);
    });
    if (picture.mesh != mesh_revision_ || picture.width != width_ || picture.height != height_ ||
        picture.coat != coat || picture.factory != factory_paint_)
        picture = {mesh_revision_, width_, height_, coat, factory_paint_, {}, {}};
    // Plain colour needs no more texels than the factory texture has.
    const uint32_t w = has_art || !factory_paint_ ? width_ : std::min(width_, factory_paint_->width);
    const uint32_t h = has_art || !factory_paint_ ? height_ : std::min(height_, factory_paint_->height);
    auto &blank = picture.blank[has_art];
    if ((coat.painted || has_art) && !blank) blank = make_blank_bumper(surface, w, h);
    if (!blank || (!coat.painted && !has_art)) {
        picture.art.reset();
        return std::exchange(image, nullptr) != nullptr;
    }
    auto art = gather_artwork(surface, w, h, picture.art ? &*picture.art : nullptr);
    for (auto &layer : art.layers) layer.finish = FinishKind::Solid;  // one finish per bumper
    const bool keep = picture.art && image && image->width == w && image->height == h;
    Tiles changed(w, h);
    if (keep) {
        mark_changes(*picture.art, art, nullptr, changed);
        if (!changed.any()) { picture.art = std::move(art); return false; }
        if (image.use_count() > 1) image = std::make_shared<RasterImage>(*image);  // a save is still reading it
    } else {
        changed.all();
        image = std::make_shared<RasterImage>(*blank);
    }
    picture.art = std::move(art);
    const auto runs = changed.runs();
    run_parallel(runs.size(), [&](size_t index) {
        const auto &r = runs[index];
        if (keep) for (int y = r.y0; y < r.y1; ++y) {
            const size_t at = (size_t(y) * w + size_t(r.x0)) * 4u;
            std::copy_n(blank->rgba.data() + at, size_t(r.x1 - r.x0) * 4u, image->rgba.data() + at);
        }
        for (size_t k = 0; k < picture.art->layers.size(); ++k) if (picture.art->coverage[k])
            draw_projected_layer(picture.art->layers[k], picture.art->rasters[k].get(), *picture.art->coverage[k], image->rgba.data(), w, h,
                                 r.x0, r.y0, r.x1, r.y1,
                                 [](uint8_t *dst, uint8_t red, uint8_t g, uint8_t b, float coverage) { alpha_blend_over(dst, red, g, b, coverage); });
    });
    if (keep) dirty = std::move(changed);
    return true;
}

std::shared_ptr<const Studio::RasterImage> Studio::make_blank_bumper(PaintSurface surface, uint32_t w, uint32_t h) const {
    const auto &coat = composed_parts_->coats[surface == PaintSurface::FrontBumper ? CarPart::FrontBumper : CarPart::RearBumper];
    auto image = std::make_shared<RasterImage>();
    image->width = w;
    image->height = h;
    if (w < 2 || h < 2) return {};
    image->rgba = factory_paint_ ? resample_rgba_bilinear(factory_paint_->rgba.data(), factory_paint_->width, factory_paint_->height, w, h, parallel_)
                                 : std::vector<uint8_t>(size_t(w) * h * 4u, 160);

    // Texels this bumper uses, plus a margin so smaller mips do not pick up the fill colour.
    std::vector<uint8_t> used(size_t(w) * h, 0);
    const int margin = std::max(2, static_cast<int>(8u * w / 2048u));
    for (const auto &t : triangles_) {
        if (surface_of(t) != surface) continue;
        raster_uv_triangle(t, w, h, [&](size_t k, const auto &) { used[k] = 2; });
    }
    double sum = 0, rgb[3]{};
    size_t count = 0;
    for (size_t k = 0; k < used.size(); ++k) if (used[k]) { sum += luma(&image->rgba[k * 4]); ++count; }
    if (!count) return {};
    const float mean = std::max(1.f, float(sum / double(count)));
    if (coat.painted) for (size_t k = 0; k < used.size(); ++k) {
        // Fresh paint: keep a hint of the moulding, never the factory chrome or rust.
        auto *p = &image->rgba[k * 4];
        const float shade = clampf(std::pow(luma(p) / mean, .35f), .75f, 1.2f);
        p[0] = clamp_u8(rgba_r(coat.rgba) * shade);
        p[1] = clamp_u8(rgba_g(coat.rgba) * shade);
        p[2] = clamp_u8(rgba_b(coat.rgba) * shade);
    }
    for (size_t k = 0; k < used.size(); ++k) if (used[k]) for (int c = 0; c < 3; ++c) rgb[c] += image->rgba[k * 4 + c];
    // Grow by the margin along rows, then columns.
    for (int pass = 0; pass < 2; ++pass) {
        const int lines = pass ? int(w) : int(h), length = pass ? int(h) : int(w);
        const auto at = [&](int line, int i) -> uint8_t & { return pass ? used[size_t(i) * w + line] : used[size_t(line) * w + i]; };
        const uint8_t seed = pass ? 1 : 2;
        for (int line = 0; line < lines; ++line) {
            int since = margin + 1;
            for (int i = 0; i < length; ++i) { if (at(line, i) >= seed) since = 0; else if (++since <= margin) at(line, i) = pass ? 0x80 : 1; }
            since = margin + 1;
            for (int i = length - 1; i >= 0; --i) { const auto v = at(line, i); if (v >= seed && v != 0x80) since = 0; else if (++since <= margin && !v) at(line, i) = pass ? 0x80 : 1; }
        }
    }
    const uint8_t fill[4] = {clamp_u8(float(rgb[0] / double(count))), clamp_u8(float(rgb[1] / double(count))), clamp_u8(float(rgb[2] / double(count))), 255};
    for (size_t k = 0; k < used.size(); ++k) {
        if (used[k]) image->rgba[k * 4 + 3] = 255;
        else std::copy_n(fill, 4, &image->rgba[k * 4]);  // one flat colour so saves and online stay small
    }
    return image;
}

std::vector<std::string> Studio::paintable_parts() const {
    std::vector<std::string> parts;
    for (const auto &tri : triangles_) {
        if (tri.paintable && !tri.part_name.empty() && std::find(parts.begin(), parts.end(), tri.part_name) == parts.end())
            parts.push_back(tri.part_name);
    }
    std::sort(parts.begin(), parts.end());
    return parts;
}

std::shared_ptr<Studio::RasterImage> Studio::make_part_raster(const std::string &part_name, uint32_t rgba) const {
    if (triangles_.empty() || rgba_a(rgba) == 0) return {};
    auto image = std::make_shared<RasterImage>();
    image->width = width_;
    image->height = height_;
    image->rgba.assign(static_cast<size_t>(width_) * height_ * 4u, 0);
    bool painted = false;
    auto edge = [](float ax, float ay, float bx, float by, float px, float py) {
        return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
    };
    auto rasterize = [&](const MeshTriangle &tri, bool selected) {
        float u[3], v[3];
        for (int i = 0; i < 3; ++i) {
            u[i] = tri.uv[i][0] * static_cast<float>(width_ - 1);
            v[i] = tri.uv[i][1] * static_cast<float>(height_ - 1);
        }
        const float area = edge(u[0], v[0], u[1], v[1], u[2], v[2]);
        if (std::fabs(area) < 1e-8f) return true;
        const int x0 = std::clamp(static_cast<int>(std::floor(*std::min_element(u, u + 3))), 0, static_cast<int>(width_ - 1));
        const int x1 = std::clamp(static_cast<int>(std::ceil(*std::max_element(u, u + 3))), 0, static_cast<int>(width_ - 1));
        const int y0 = std::clamp(static_cast<int>(std::floor(*std::min_element(v, v + 3))), 0, static_cast<int>(height_ - 1));
        const int y1 = std::clamp(static_cast<int>(std::ceil(*std::max_element(v, v + 3))), 0, static_cast<int>(height_ - 1));
        for (int y = y0; y <= y1; ++y) {
            for (int x = x0; x <= x1; ++x) {
                const float wa = edge(u[1], v[1], u[2], v[2], x + .5f, y + .5f) / area;
                const float wb = edge(u[2], v[2], u[0], v[0], x + .5f, y + .5f) / area;
                if (wa < 0.f || wb < 0.f || wa + wb > 1.f) continue;
                uint8_t *pixel = image->rgba.data() + (static_cast<size_t>(y) * width_ + x) * 4u;
                if (!selected) {
                    // A shared UV texel cannot independently color two parts. Reject a
                    // genuine interior overlap rather than painting unintended panels.
                    if (pixel[3] && wa > 1e-4f && wb > 1e-4f && wa + wb < 1.f - 1e-4f) return false;
                    continue;
                }
                pixel[0] = rgba_r(rgba); pixel[1] = rgba_g(rgba); pixel[2] = rgba_b(rgba); pixel[3] = rgba_a(rgba);
                painted = true;
            }
        }
        return true;
    };
    for (const auto &tri : triangles_) if (tri.paintable && (part_name.empty() || tri.part_name == part_name)) rasterize(tri, true);
    if (!painted) return {};
    if (!part_name.empty()) for (const auto &tri : triangles_) if (tri.paintable && tri.part_name != part_name && !rasterize(tri, false)) return {};
    return image;
}

bool Studio::fill_part(const std::string &part_name, uint32_t rgba) {
    if (source_read_only_ || !open_ || part_name.empty()) return false;
    auto image = make_part_raster(part_name, rgba);
    if (!image) return false;
    push_undo_snapshot();
    preview_override_active_ = false;
    Layer layer;
    layer.id = next_layer_id_++;
    layer.kind = "paint";
    layer.name = std::string(kPanelPaint) + part_name;
    // The new coat covers the panel's previous one.
    std::erase_if(layers_, [&](const Layer &old) {
        const bool covered = old.kind == "paint" && !old.locked && !old.group_id && old.name == layer.name;
        if (covered) layer_rasters_.erase(old.id);
        return covered;
    });
    layer_rasters_[layer.id] = std::move(image);
    layers_.push_back(std::move(layer));
    dirty_ = true;
    composite_and_upload();
    return true;
}

namespace {
constexpr std::string_view kWearPrefix = "wear-v1:";

bool valid_wear(const WearSettings &s) {
    return static_cast<uint32_t>(s.kind) <= static_cast<uint32_t>(WearKind::Scuffs) &&
           std::isfinite(s.amount) && s.amount >= 0.f && s.amount <= 1.f &&
           std::isfinite(s.scale) && s.scale >= .5f && s.scale <= 8.f && s.part.size() <= 160 &&
           s.part.find_first_of("\r\n\t") == std::string::npos;
}

std::string encode_wear(const WearSettings &s) {
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << kWearPrefix << static_cast<uint32_t>(s.kind) << ' '
        << std::setprecision(std::numeric_limits<float>::max_digits10) << s.amount << ' ' << s.scale
        << ' ' << s.seed << ' ' << std::quoted(s.part);
    return out.str();
}

bool decode_wear(std::string_view asset, WearSettings &out) {
    if (!asset.starts_with(kWearPrefix) || asset.size() > 512) return false;
    std::istringstream in(std::string(asset.substr(kWearPrefix.size())));
    in.imbue(std::locale::classic());
    uint32_t kind;
    WearSettings s;
    if (!(in >> kind >> s.amount >> s.scale >> s.seed >> std::quoted(s.part))) return false;
    s.kind = static_cast<WearKind>(kind);
    in >> std::ws;
    if (!in.eof() || !valid_wear(s)) return false;
    out = std::move(s);
    return true;
}

// A deterministic low-frequency field gives clusters and irregular boundaries;
// a second field supplies small speckles. Coordinates are normalized to the
// body UV domain, making the pattern independent of export resolution.
struct WearNoise {
    int cells;
    std::vector<float> values;
    WearNoise(int count, uint32_t seed) : cells(count), values(static_cast<size_t>(count + 1) * (count + 1)) {
        for (size_t i = 0; i < values.size(); ++i) {
            uint32_t h = static_cast<uint32_t>(i) ^ seed;
            h ^= h >> 16; h *= 0x7feb352du; h ^= h >> 15; h *= 0x846ca68bu; h ^= h >> 16;
            values[i] = static_cast<float>(h >> 8) * (1.f / 16777215.f);
        }
    }
    float at(float u, float v) const {
        float x = u * cells, y = v * cells;
        int ix = std::min(static_cast<int>(x), cells - 1), iy = std::min(static_cast<int>(y), cells - 1);
        float fx = x - ix, fy = y - iy;
        fx *= fx * (3.f - 2.f * fx); fy *= fy * (3.f - 2.f * fy);
        const float *p = values.data() + static_cast<size_t>(iy) * (cells + 1) + ix;
        const float a = p[0] + (p[1] - p[0]) * fx;
        const float b = p[cells + 1] + (p[cells + 2] - p[cells + 1]) * fx;
        return a + (b - a) * fy;
    }
};
}

const char *wear_kind_name(WearKind kind) {
    switch (kind) {
    case WearKind::Rust: return "Oxidation / rust";
    case WearKind::PrimerChips: return "Primer chips";
    case WearKind::Scuffs: return "Surface scuffs";
    }
    return "Wear";
}

std::shared_ptr<Studio::RasterImage> Studio::make_wear_raster(const WearSettings &s) const {
    if (!valid_wear(s)) return {};
    auto image = make_part_raster(s.part, 0xffffffffu);
    if (!image) return {};
    WearNoise clusters(static_cast<int>(8.f * s.scale), s.seed);
    WearNoise grain(static_cast<int>(42.f * s.scale), s.seed ^ 0x6ca38b15u);
    const float inv_w = 1.f / width_, inv_h = 1.f / height_;
    for (uint32_t y=0; y<height_; ++y) for (uint32_t x=0; x<width_; ++x) {
        auto *pixel = image->rgba.data() + (static_cast<size_t>(y) * width_ + x) * 4;
        if (!pixel[3]) continue;
        const float u = (x + .5f) * inv_w, v = (y + .5f) * inv_h;
        const float large = clusters.at(u,v), fine = grain.at(u,v);
        float field = large * .72f + fine * .28f;
        if (s.kind == WearKind::Scuffs) {
            // Thin, interrupted scrape tracks rather than a generic rust map.
            const float track = std::fabs(std::sin((v + .07f * u + large * .025f) * s.scale * 160.f));
            field = .58f * (1.f - track) + .42f * fine;
        }
        const float cutoff = 1.02f - s.amount * 1.02f;
        const float edge = clampf((field - cutoff) * 12.f,0.f,1.f);
        const float variation = clampf(fine * .6f + large * .4f,0.f,1.f);
        if (s.kind == WearKind::Rust) {
            pixel[0] = clamp_u8(75.f + 116.f*variation);
            pixel[1] = clamp_u8(25.f + 58.f*variation);
            pixel[2] = clamp_u8(12.f + 25.f*variation);
        } else if (s.kind == WearKind::PrimerChips) {
            const float gray = 70.f + 60.f * variation;
            pixel[0] = clamp_u8(gray + 8.f); pixel[1] = clamp_u8(gray + 3.f); pixel[2] = clamp_u8(gray);
        } else {
            const float gray = 120.f + 90.f * variation;
            pixel[0] = pixel[1] = pixel[2] = clamp_u8(gray);
        }
        pixel[3] = clamp_u8(255.f * edge * (s.kind == WearKind::Scuffs ? .60f : .94f));
    }
    return image;
}

uint32_t Studio::add_wear_layer(const WearSettings &settings) {
    if (!open_ || source_read_only_ || !valid_wear(settings)) return 0;
    auto image = make_wear_raster(settings);
    if (!image) return 0;
    push_undo_snapshot();
    preview_override_active_ = false;
    Layer layer;
    layer.id = next_layer_id_++;
    layer.kind = "paint";
    layer.name = wear_kind_name(settings.kind);
    layer.asset_key = encode_wear(settings);
    layer_rasters_[layer.id] = std::move(image);
    const uint32_t id = layer.id;
    layers_.push_back(std::move(layer));
    dirty_ = true;
    composite_and_upload();
    return id;
}

bool Studio::wear_settings(uint32_t id, WearSettings &out) const {
    for (const auto &layer : layers_) if (layer.id == id && layer.kind == "paint") return decode_wear(layer.asset_key, out);
    return false;
}

bool Studio::update_wear_layer(uint32_t id, const WearSettings &settings) {
    WearSettings previous;
    if (!open_ || source_read_only_ || !valid_wear(settings) || !wear_settings(id,previous)) return false;
    auto *layer = find_layer(id);
    if (!layer || layer->locked) return false;
    auto image = make_wear_raster(settings);
    if (!image) return false;
    push_undo_snapshot();
    preview_override_active_ = false;
    layer->asset_key = encode_wear(settings);
    layer_rasters_[id] = std::move(image);
    dirty_ = true;
    composite_and_upload();
    return true;
}

void Studio::set_preview_override(bool active, uint32_t rgba, FinishKind finish, bool finish_only) {
    if (source_read_only_ && active) return;
    if (!active) {
        if (!preview_override_active_) return;
        preview_override_active_ = false;
        composite_and_upload();
        return;
    }
    if (preview_override_active_ &&
        preview_finish_only_ == finish_only &&
        preview_override_rgba_ == rgba &&
        preview_override_finish_ == finish) {
        return;
    }
    preview_finish_only_ = finish_only;
    preview_override_active_ = true;
    preview_override_rgba_ = rgba | 0xFFu;
    preview_override_finish_ = finish;
    composite_and_upload();
}

std::vector<std::string> Studio::stock_liveries() const {
    std::vector<std::string> out;
    out.reserve(stock_paints_.size());
    for (const auto &info : stock_paints_) {
        out.push_back(info.tex_name.empty() ? info.label : info.tex_name);
    }
    return out;
}

bool Studio::apply_stock_livery(const std::string &paint_name) {
    if (source_read_only_) return false;
    if (paint_name.empty()) return false;
    const std::string want = to_lower_ascii(paint_name);
    for (const auto &info : stock_paints_) {
        if (to_lower_ascii(info.tex_name) == want ||
            to_lower_ascii(info.label) == want ||
            std::to_string(info.vehicle_id) == paint_name) {
            return apply_stock_livery(info.vehicle_id);
        }
    }
    char *endp = nullptr;
    const unsigned long parsed = std::strtoul(paint_name.c_str(), &endp, 10);
    if (endp && endp != paint_name.c_str()) {
        return apply_stock_livery(static_cast<uint32_t>(parsed));
    }
    return false;
}

bool Studio::apply_racing_preset(const std::string &preset_id, bool additive) {
    if (source_read_only_) return false;
    const std::string id = to_lower_ascii(preset_id);
    if (id != "racing_stripes" && id != "two_tone" && id != "side_stripes" &&
        id != "m3_gtr" && id != "reset_stock" && id != "start_blank") {
        return false;
    }
    if (additive && (id == "m3_gtr" || id == "start_blank")) return false;
    if (id == "start_blank") {
        preview_override_active_ = false;
        push_undo_snapshot();
        layers_.clear();
        layer_rasters_.clear();
        part_coats_ = {};
        Layer fill;
        fill.id = next_layer_id_++;
        fill.name = std::string("Base ") + finish_kind_name(active_finish_);
        fill.kind = "fill";
        fill.visible = true;
        fill.color_rgba = color_rgba_ | 0xFFu;
        fill.finish = active_finish_;
        fill.material = material_properties(active_finish_);
        fill.pbr = true;
        fill.opacity = 1.0f;
        layers_.push_back(std::move(fill));
        dirty_ = true;
        composite_and_upload();
        return true;
    }
    if (id == "reset_stock") {
        if (additive) return false;
        const auto existing = std::find_if(stock_paints_.begin(), stock_paints_.end(), [&](const auto &stock) {
            return stock.vehicle_id == (compatible_stock_ids_.empty() ? vehicle_id_ : compatible_stock_ids_.front());
        });
        return existing != stock_paints_.end() && apply_stock_livery(existing->vehicle_id);
    }

    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;
    auto before = body_coat();

    // Preset insertion preserves the current artwork. Replacement keeps only
    // the underlying base coat unless this preset defines its own material.
    if (!additive) {
        auto base = std::find_if(layers_.begin(), layers_.end(), [](const Layer &layer) {
            return layer.kind == "fill" || layer.kind == "stock";
        });
        std::vector<Layer> retained;
        decltype(layer_rasters_) retained_rasters;
        if (base != layers_.end()) {
            retained.push_back(*base);
            retained.back().mirror_id = retained.back().group_id = 0;
            retained.back().group_name.clear();
            if (auto raster = layer_rasters_.find(base->id); raster != layer_rasters_.end())
                retained_rasters.emplace(raster->first, raster->second);
        }
        layers_ = std::move(retained);
        layer_rasters_ = std::move(retained_rasters);
        if (id == "m3_gtr") { part_coats_ = {}; before.reset(); }
    }

    auto ensure_base = [&](uint32_t rgba, FinishKind finish, const char *name) {
        if (!layers_.empty() && layers_.front().kind == "fill") {
            layers_.front().name = name;
            layers_.front().color_rgba = rgba;
            layers_.front().finish = finish;
            layers_.front().material = material_properties(finish);
            layers_.front().pbr = true;
            layers_.front().visible = true;
            layers_.front().opacity = 1.0f;
        } else {
            Layer base;
            base.id = next_layer_id_++;
            base.name = name;
            base.kind = "fill";
            base.visible = true;
            base.color_rgba = rgba;
            base.finish = finish;
            base.material = material_properties(finish);
            base.pbr = true;
            base.opacity = 1.0f;
            layers_.insert(layers_.begin(), std::move(base));
        }
    };

    if (!additive && layers_.empty()) ensure_base(color_rgba_, active_finish_, "Base Coat");
    const uint32_t group_id = next_layer_id_++;
    const char *group_name = id == "racing_stripes" ? "Racing stripes" : id == "two_tone" ? "Two-tone" : id == "side_stripes" ? "Side stripes" : "Blue racing";
    auto push_decal = [&](const char *name, const char *shape,
                          float u, float v, float w, float h,
                          float rot_deg, uint32_t rgba, bool flip_x = false) {
        Layer l;
        l.id = next_layer_id_++;
        l.name = name;
        l.kind = "decal";
        l.visible = true;
        l.color_rgba = rgba;
        l.opacity = 1.0f;
        l.uv_x = u;
        l.uv_y = v;
        l.uv_w = w;
        l.uv_h = h;
        l.rot_deg = rot_deg;
        l.flip_x = flip_x;
        l.asset_key = shape;
        l.group_id = group_id;
        l.group_name = group_name;
        layers_.push_back(std::move(l));
    };

    if (id == "racing_stripes") {
        const uint32_t stripe_col = make_rgba(248, 249, 250, 255);
        push_decal("Racing Stripe L", "stripe", 0.455f, 0.50f, 0.055f, 1.00f, 0.0f, stripe_col);
        push_decal("Racing Stripe R", "stripe", 0.545f, 0.50f, 0.055f, 1.00f, 0.0f, stripe_col);
        push_decal("Stripe Pinstripe L", "stripe", 0.415f, 0.50f, 0.010f, 1.00f, 0.0f, stripe_col);
        push_decal("Stripe Pinstripe R", "stripe", 0.585f, 0.50f, 0.010f, 1.00f, 0.0f, stripe_col);
    } else if (id == "two_tone") {
        const uint32_t lower_col = make_rgba(22, 26, 32, 255);
        const uint32_t divider_col = make_rgba(240, 244, 248, 255);
        push_decal("Two-Tone Lower", "rect", 0.50f, 0.78f, 1.00f, 0.44f, 0.0f, lower_col);
        push_decal("Two-Tone Pinstripe", "stripe", 0.50f, 0.555f, 1.00f, 0.018f, 0.0f, divider_col);
    } else if (id == "side_stripes") {
        const uint32_t main_col = make_rgba(245, 194, 46, 255);
        const uint32_t accent_col = make_rgba(24, 24, 28, 255);
        push_decal("Side Rocker L", "stripe", 0.25f, 0.74f, 0.46f, 0.065f, 0.0f, accent_col);
        push_decal("Side Rocker R", "stripe", 0.75f, 0.74f, 0.46f, 0.065f, 0.0f, accent_col);
        push_decal("Side Slash L", "slant_stripe", 0.24f, 0.54f, 0.16f, 0.42f, 18.0f, main_col);
        push_decal("Side Slash R", "slant_stripe", 0.76f, 0.54f, 0.16f, 0.42f, -18.0f, main_col, true);
    } else if (id == "m3_gtr") {
        // The bare silver car; the wrap itself comes from a vinyl pack.
        color_rgba_ = make_rgba(200, 205, 212, 255);
        active_finish_ = FinishKind::Metallic;
        layers_.clear();
        layer_rasters_.clear();
        ensure_base(color_rgba_, FinishKind::Metallic, "GTR Silver Metallic");
    }

    if (!additive) carry_bumpers(before);
    composite_and_upload();
    return true;
}

bool Studio::save_variant(const std::function<bool()> &change, const std::string &name) {
    if (name.empty() || name.size() > 128 || !begin_edit()) return false;
    bool ok = false;
    if (change()) {
        const std::string previous_title = title_;
        title_ = name;
        ok = write_design(revision_id(),false);
        title_ = previous_title;
    }
    cancel_edit();  // Preserve the active car, design, prior dirty state and history.
    return ok;
}

bool Studio::apply_stock_livery(uint32_t paint_vehicle_id) {
    if (source_read_only_ || std::none_of(stock_paints_.begin(),stock_paints_.end(),[paint_vehicle_id](const StockPaintInfo &p){return p.vehicle_id==paint_vehicle_id;})) return false;
    const std::filesystem::path root = host_path(game_data_root());
    std::filesystem::path ct_path = added_car::paint(paint_vehicle_id);
    if (ct_path.empty() && !find_case_insensitive_file(root, {"DATA", "RES", "CT.RES"}, ct_path)) {
        return false;
    }

    eod::cooker::Archive ct;
    std::string err;
    if (!ct.open(ct_path, err, false)) return false;

    const std::string stem = std::to_string(paint_vehicle_id);
    const bool sharp = !added_car::paint(paint_vehicle_id).empty();
    std::string tex_name = stem + (sharp ? ".tm0" : ".tex");
    std::vector<uint8_t> raw_tex;
    if (!ct.read_member(tex_name, raw_tex)) {
        tex_name = stem + (sharp ? ".tex" : ".tm0");
        if (!ct.read_member(tex_name, raw_tex)) return false;
    }

    eod::cooker::DecodedTexture decoded;
    if (!eod::cooker::decode_texture(raw_tex.data(), raw_tex.size(), decoded, err, true)) {
        return false;
    }
    if (decoded.width == 0 || decoded.height == 0 || decoded.rgba.empty()) return false;

    preview_override_active_ = false;
    push_undo_snapshot();
    // The stock action explicitly replaces the working appearance, retaining the
    // previous source in undo and in saved revisions.
    layers_.clear();
    layer_rasters_.clear();
    part_coats_ = {};

    auto img = std::make_shared<RasterImage>();
    img->width = width_;
    img->height = height_;
    img->rgba = resample_rgba_bilinear(decoded.rgba.data(), decoded.width, decoded.height, width_, height_);

    Layer layer;
    layer.id = next_layer_id_++;
    layer.name = added_car::label(paint_vehicle_id);
    if (layer.name.empty()) layer.name = "Stock #" + stem;
    layer.kind = "stock";
    layer.visible = true;
    layer.opacity = 1.0f;
    layer.asset_key = tex_name;
    // The HUD chip represents the stock atlas. Do not inherit a colour or
    // finish from a different car or from the last custom design.
    uint64_t sums[3]{}, weight=0;
    for (size_t i=0; i+3<decoded.rgba.size(); i+=4) {
        const auto alpha=decoded.rgba[i+3];
        weight+=alpha;
        for (int c=0; c<3; ++c) sums[c]+=uint64_t(decoded.rgba[i+c])*alpha;
    }
    uint32_t chip=0;
    for (auto sum:sums) chip=(chip<<8)|uint32_t(weight?sum/weight:0);
    layer.color_rgba=color_rgba_=(chip<<8)|255u;
    layer.finish=active_finish_=FinishKind::Solid;

    layer_rasters_[layer.id] = std::move(img);
    layers_.push_back(std::move(layer));
    dirty_ = true;
    composite_and_upload();
    return true;
}

std::shared_ptr<Studio::RasterImage> Studio::ensure_mutable_paint_layer(uint32_t &out_layer_id) {
    if (!layers_.empty() && layers_.back().kind == "paint" && layers_.back().visible && !layers_.back().locked && !layers_.back().asset_key.starts_with(kWearPrefix)) {
        out_layer_id = layers_.back().id;
        auto it = layer_rasters_.find(out_layer_id);
        if (it != layer_rasters_.end() && it->second &&
            it->second->width == width_ && it->second->height == height_) {
            // Copy-on-write clone so undo snapshots sharing the previous buffer stay immutable.
            auto clone = std::make_shared<RasterImage>(*it->second);
            layer_rasters_[out_layer_id] = clone;
            return clone;
        }
    }

    Layer layer;
    layer.id = next_layer_id_++;
    layer.name = "Paint Layer " + std::to_string(layer.id);
    layer.kind = "paint";
    layer.visible = true;
    layer.opacity = 1.0f;
    out_layer_id = layer.id;

    auto img = std::make_shared<RasterImage>();
    img->width = width_;
    img->height = height_;
    img->rgba.assign(static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4u, 0);

    layers_.push_back(std::move(layer));
    layer_rasters_[out_layer_id] = img;
    return img;
}

void Studio::paint_dab_into(RasterImage &img, float cx, float cy, uint32_t rgba,
                            float radius_px, float hardness, float opacity,
                            int &dirty_x0, int &dirty_y0, int &dirty_x1, int &dirty_y1, bool erase) {
    const float r = std::max(1.0f, radius_px);
    const float hard = clampf(hardness, 0.0f, 1.0f);
    const float op = clampf(opacity, 0.0f, 1.0f) * (static_cast<float>(rgba_a(rgba)) / 255.0f);
    if (op <= 0.0f) return;

    const int x0 = std::max(0, static_cast<int>(std::floor(cx - r)));
    const int y0 = std::max(0, static_cast<int>(std::floor(cy - r)));
    const int x1 = std::min(static_cast<int>(img.width), static_cast<int>(std::ceil(cx + r)) + 1);
    const int y1 = std::min(static_cast<int>(img.height), static_cast<int>(std::ceil(cy + r)) + 1);
    if (x0 >= x1 || y0 >= y1) return;

    dirty_x0 = std::min(dirty_x0, x0);
    dirty_y0 = std::min(dirty_y0, y0);
    dirty_x1 = std::max(dirty_x1, x1);
    dirty_y1 = std::max(dirty_y1, y1);

    const float sr = static_cast<float>(rgba_r(rgba));
    const float sg = static_cast<float>(rgba_g(rgba));
    const float sb = static_cast<float>(rgba_b(rgba));
    const float r_sq = r * r;
    const float inner_r = r * hard;
    const float inv_fade = (r - inner_r > 1e-4f) ? (1.0f / (r - inner_r)) : 0.0f;

    for (int y = y0; y < y1; ++y) {
        const float dy = (static_cast<float>(y) + 0.5f) - cy;
        uint8_t *row = img.rgba.data() + static_cast<size_t>(y) * static_cast<size_t>(img.width) * 4u;
        for (int x = x0; x < x1; ++x) {
            const float dx = (static_cast<float>(x) + 0.5f) - cx;
            const float d2 = dx * dx + dy * dy;
            if (d2 > r_sq) continue;

            float falloff = 1.0f;
            if (inv_fade > 0.0f) {
                const float d = std::sqrt(d2);
                if (d > inner_r) {
                    const float t = clampf((d - inner_r) * inv_fade, 0.0f, 1.0f);
                    // Smoothstep falloff
                    falloff = 1.0f - t * t * (3.0f - 2.0f * t);
                }
            }
            const float sa = op * falloff;
            if (sa <= 1e-4f) continue;

            uint8_t *dst = row + static_cast<size_t>(x) * 4u;
            const float da = static_cast<float>(dst[3]) / 255.0f;
            if (erase) {
                dst[3] = clamp_u8(da * (1.0f - sa) * 255.0f);
                continue;
            }
            const float out_a = sa + da * (1.0f - sa);
            if (out_a > 1e-5f) {
                const float inv_out = 1.0f / out_a;
                dst[0] = clamp_u8((sr * sa + static_cast<float>(dst[0]) * da * (1.0f - sa)) * inv_out);
                dst[1] = clamp_u8((sg * sa + static_cast<float>(dst[1]) * da * (1.0f - sa)) * inv_out);
                dst[2] = clamp_u8((sb * sa + static_cast<float>(dst[2]) * da * (1.0f - sa)) * inv_out);
                dst[3] = clamp_u8(out_a * 255.0f);
            }
        }
    }
}

void Studio::paint_uv_stroke_internal(RasterImage &img, float u0, float v0, float u1, float v1,
                                      uint32_t rgba, float radius_px, float hardness,
                                      float opacity, bool symmetry,
                                      int &dirty_x0, int &dirty_y0, int &dirty_x1, int &dirty_y1, bool erase) {
    auto stamp_seg = [&](float su0, float sv0, float su1, float sv1) {
        const float px0 = clampf(su0, 0.0f, 1.0f) * static_cast<float>(img.width - 1);
        const float py0 = clampf(sv0, 0.0f, 1.0f) * static_cast<float>(img.height - 1);
        const float px1 = clampf(su1, 0.0f, 1.0f) * static_cast<float>(img.width - 1);
        const float py1 = clampf(sv1, 0.0f, 1.0f) * static_cast<float>(img.height - 1);
        const float dist = std::hypot(px1 - px0, py1 - py0);
        const float spacing = std::max(1.0f, radius_px * 0.25f);
        const int steps = std::max(1, static_cast<int>(std::ceil(dist / spacing)));
        for (int s = 0; s <= steps; ++s) {
            const float t = static_cast<float>(s) / static_cast<float>(steps);
            const float cx = px0 + (px1 - px0) * t;
            const float cy = py0 + (py1 - py0) * t;
            paint_dab_into(img, cx, cy, rgba, radius_px, hardness, opacity,
                           dirty_x0, dirty_y0, dirty_x1, dirty_y1, erase);
        }
    };

    stamp_seg(u0, v0, u1, v1);
    if (symmetry) {
        stamp_seg(1.0f - u0, v0, 1.0f - u1, v1);
    }
}

void Studio::paint_uv_stroke(float u0, float v0, float u1, float v1,
                             uint32_t rgba, float radius_px, float hardness,
                             float opacity, bool symmetry) {
    if (source_read_only_) return;
    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;
    uint32_t layer_id = 0;
    auto img = ensure_mutable_paint_layer(layer_id);

    int dx0 = static_cast<int>(width_), dy0 = static_cast<int>(height_);
    int dx1 = 0, dy1 = 0;
    paint_uv_stroke_internal(*img, u0, v0, u1, v1, rgba, radius_px, hardness, opacity, symmetry,
                             dx0, dy0, dx1, dy1);
    if (dx0 < dx1 && dy0 < dy1) {
        composite_and_upload(dx0, dy0, dx1, dy1);
    }
}

bool Studio::paint_screen_stroke(float nx0, float ny0, float nx1, float ny1, float aspect,
                                 uint32_t rgba, float radius_px, float hardness,
                                 float opacity, bool symmetry) {
    if (source_read_only_) return false;
    const float screen_dist = std::hypot(nx1 - nx0, ny1 - ny0);
    const int samples = std::clamp(static_cast<int>(std::ceil(screen_dist * 48.0f)), 1, 64);

    const CameraBasis cb = get_camera_basis();
    const float max_depth_jump = model_radius_ * 0.35f;

    struct StrokeSample {
        bool valid = false;
        RayHit hit;
        float depth = 0.0f;
    };
    std::vector<StrokeSample> pts(static_cast<size_t>(samples) + 1u);
    bool any_hit = false;

    for (int i = 0; i <= samples; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(samples);
        const float nx = nx0 + (nx1 - nx0) * t;
        const float ny = ny0 + (ny1 - ny0) * t;
        RayHit h = raycast_screen(nx, ny, aspect);
        if (!h.hit) continue;

        // Normal facing cutoff: reject grazing/backfacing hits so paint does not bleed around edges.
        float to_eye[3];
        v3_sub(cb.eye, h.pos, to_eye);
        const float depth = v3_len(to_eye);
        if (depth <= 1e-5f) continue;
        const float inv_d = 1.0f / depth;
        to_eye[0] *= inv_d; to_eye[1] *= inv_d; to_eye[2] *= inv_d;
        if (v3_dot(h.normal, to_eye) <= 0.05f) continue;

        pts[static_cast<size_t>(i)] = {true, h, depth};
        any_hit = true;
    }

    if (!any_hit) return false;

    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;
    uint32_t layer_id = 0;
    auto img = ensure_mutable_paint_layer(layer_id);

    int dx0 = static_cast<int>(width_), dy0 = static_cast<int>(height_);
    int dx1 = 0, dy1 = 0;

    bool have_prev = false;
    StrokeSample prev{};
    for (const auto &cur : pts) {
        if (!cur.valid) {
            have_prev = false;
            continue;
        }
        pointer_x_ = nx1;
        pointer_y_ = ny1;
        last_hit_ = cur.hit;

        if (have_prev) {
            const float depth_diff = std::fabs(cur.depth - prev.depth);
            const float norm_dot = v3_dot(cur.hit.normal, prev.hit.normal);
            const float uv_jump = std::hypot(cur.hit.uv[0] - prev.hit.uv[0], cur.hit.uv[1] - prev.hit.uv[1]);
            // Depth, normal, and UV-seam cutoffs prevent strokes from streaking across disconnected panels.
            if (depth_diff <= max_depth_jump && norm_dot >= 0.5f && uv_jump <= 0.25f) {
                paint_uv_stroke_internal(*img, prev.hit.uv[0], prev.hit.uv[1],
                                         cur.hit.uv[0], cur.hit.uv[1],
                                         rgba, radius_px, hardness, opacity, symmetry,
                                         dx0, dy0, dx1, dy1);
            } else {
                paint_uv_stroke_internal(*img, cur.hit.uv[0], cur.hit.uv[1],
                                         cur.hit.uv[0], cur.hit.uv[1],
                                         rgba, radius_px, hardness, opacity, symmetry,
                                         dx0, dy0, dx1, dy1);
            }
        } else {
            paint_uv_stroke_internal(*img, cur.hit.uv[0], cur.hit.uv[1],
                                     cur.hit.uv[0], cur.hit.uv[1],
                                     rgba, radius_px, hardness, opacity, symmetry,
                                     dx0, dy0, dx1, dy1);
        }
        prev = cur;
        have_prev = true;
    }

    if (dx0 < dx1 && dy0 < dy1) {
        composite_and_upload(dx0, dy0, dx1, dy1);
    }
    return true;
}

uint32_t Studio::add_stripe_or_decal(const std::string &shape_or_asset,
                                     float u, float v, float w, float h,
                                     float rot_deg, uint32_t rgba, bool symmetry) {
    if (source_read_only_ || !std::isfinite(u) || !std::isfinite(v) || !std::isfinite(w) ||
        !std::isfinite(h) || !std::isfinite(rot_deg)) return 0;
    std::shared_ptr<const RasterImage> raster;
    if (shape_or_asset.size() >= 4 && to_lower_ascii(shape_or_asset.substr(shape_or_asset.size() - 4)) == ".png") {
        raster = load_decal_png_cached(shape_or_asset);
        if (!raster) return 0;
    }
    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;

    Layer layer;
    layer.id = next_layer_id_++;
    layer.name = shape_or_asset.empty() ? "Decal" : shape_or_asset;
    layer.kind = "decal";
    layer.visible = true;
    layer.color_rgba = rgba;
    layer.opacity = 1.0f;
    layer.uv_x = clampf(u, 0.0f, 1.0f);
    layer.uv_y = clampf(v, 0.0f, 1.0f);
    layer.uv_w = clampf(w, 0.005f, 2.0f);
    layer.uv_h = clampf(h, 0.005f, 2.0f);
    layer.rot_deg = rot_deg;
    layer.flip_x = false;
    layer.asset_key = shape_or_asset;
    const uint32_t primary_id = layer.id;
    if (raster) {
        layer.name = "Imported Decal";
        layer.asset_key = "embedded_png";
        layer_rasters_[layer.id] = raster;
    }
    if (symmetry) layer.mirror_id = next_layer_id_;
    layers_.push_back(layer);

    if (symmetry) {
        Layer mirror = layer;
        mirror.id = next_layer_id_++;
        mirror.name = layer.name + " (Mirror)";
        mirror.uv_x = clampf(1.0f - layer.uv_x, 0.0f, 1.0f);
        mirror.rot_deg = -layer.rot_deg;
        mirror.flip_x = !layer.flip_x;
        mirror.mirror_id = primary_id;
        if (raster) layer_rasters_[mirror.id] = raster;
        layers_.push_back(std::move(mirror));
    }

    composite_and_upload();
    return primary_id;
}

uint32_t Studio::eyedropper_at_uv(float u, float v) const {
    if (canvas_.empty() || width_ == 0 || height_ == 0) return 0xFFFFFFFFu;
    const uint32_t x = std::min(width_ - 1, static_cast<uint32_t>(clampf(u, 0.0f, 1.0f) * static_cast<float>(width_ - 1) + 0.5f));
    const uint32_t y = std::min(height_ - 1, static_cast<uint32_t>(clampf(v, 0.0f, 1.0f) * static_cast<float>(height_ - 1) + 0.5f));
    const uint8_t *px = canvas_.data() + (static_cast<size_t>(y) * width_ + static_cast<size_t>(x)) * 4u;
    return make_rgba(px[0], px[1], px[2], px[3]);
}

bool Studio::eyedropper_at_screen(float nx, float ny, float aspect, uint32_t &out_rgba) {
    const RayHit h = update_pointer(nx, ny, aspect);
    if (!h.hit) return false;
    out_rgba = eyedropper_at_uv(h.uv[0], h.uv[1]);
    color_rgba_ = out_rgba;
    return true;
}

// ============================================================================
// Layer Operations
// ============================================================================

bool Studio::toggle_layer(uint32_t layer_id) {
    if (source_read_only_) return false;
    for (auto &l : layers_) {
        if (l.id == layer_id) {
            preview_override_active_ = false;
            push_undo_snapshot();
            l.visible = !l.visible;
            dirty_ = true;
            composite_and_upload();
            return true;
        }
    }
    return false;
}

bool Studio::delete_layer(uint32_t layer_id) {
    if (source_read_only_) return false;
    for (size_t i = 0; i < layers_.size(); ++i) {
        if (layers_[i].id == layer_id && !layers_[i].locked) {
            preview_override_active_ = false;
            push_undo_snapshot();
            if (Layer *mirror = find_layer(layers_[i].mirror_id)) mirror->mirror_id = 0;
            layers_.erase(layers_.begin() + static_cast<std::ptrdiff_t>(i));
            layer_rasters_.erase(layer_id);
            dirty_ = true;
            composite_and_upload();
            return true;
        }
    }
    return false;
}

bool Studio::move_layer(uint32_t layer_id, int delta) {
    if (source_read_only_) return false;
    if (delta == 0) return false;
    for (size_t i = 0; i < layers_.size(); ++i) {
        if (layers_[i].id == layer_id && !layers_[i].locked) {
            const int target = std::clamp(static_cast<int>(i) + delta, 0, static_cast<int>(layers_.size()) - 1);
            if (target == static_cast<int>(i)) return false;
            preview_override_active_ = false;
            push_undo_snapshot();
            Layer moved = std::move(layers_[i]);
            layers_.erase(layers_.begin() + static_cast<std::ptrdiff_t>(i));
            layers_.insert(layers_.begin() + target, std::move(moved));
            dirty_ = true;
            composite_and_upload();
            return true;
        }
    }
    return false;
}

bool Studio::move_group(uint32_t id,int direction) {
    if(source_read_only_||!direction)return false;
    const auto* member=find_layer(id);
    if(!member||!member->group_id)return false;
    const auto group=member->group_id;
    size_t first=layers_.size(),last=0;
    for(size_t i=0;i<layers_.size();++i)if(layers_[i].group_id==group){
        if(layers_[i].locked)return false;first=std::min(first,i);last=i;
    }
    if((direction<0&&first==0)||(direction>0&&last+1==layers_.size()))return false;
    const size_t neighbor=direction<0?first-1:last+1;
    const auto other=layers_[neighbor].group_id;
    size_t boundary=neighbor;
    if(other)for(size_t i=0;i<layers_.size();++i)if(layers_[i].group_id==other)
        boundary=direction<0?std::min(boundary,i):std::max(boundary,i);
    push_undo_snapshot();preview_override_active_=false;
    std::vector<Layer> selected, remainder;
    size_t insertion=0;
    for(size_t i=0;i<layers_.size();++i){
        if(layers_[i].group_id==group)selected.push_back(std::move(layers_[i]));
        else {if(i<boundary|| (i==boundary&&direction>0))++insertion;remainder.push_back(std::move(layers_[i]));}
    }
    remainder.insert(remainder.begin()+static_cast<std::ptrdiff_t>(insertion),std::make_move_iterator(selected.begin()),std::make_move_iterator(selected.end()));
    layers_=std::move(remainder);dirty_=true;composite_and_upload();return true;
}

bool Studio::fill_raster_layer(uint32_t id,uint32_t rgba,const std::string& part_name) {
    if(source_read_only_)return false;
    auto* layer=find_layer(id);
    if(!layer||(layer->kind!="paint"&&layer->kind!="import")||layer->locked||!layer->visible||layer->asset_key.starts_with(kWearPrefix))return false;
    auto it=layer_rasters_.find(id);
    if(it==layer_rasters_.end()||!it->second||it->second->width!=width_||it->second->height!=height_)return false;
    auto mask=part_name.empty()?std::shared_ptr<RasterImage>{}:make_part_raster(part_name,0xffffffffu);
    if(!part_name.empty()&&!mask)return false;
    auto result=std::make_shared<RasterImage>(*it->second);
    bool changed=false;
    for(size_t i=0;i<result->rgba.size();i+=4){
        auto* p=result->rgba.data()+i;
        if(!p[3]||(mask&&!mask->rgba[i+3]))continue;
        if(p[0]==rgba_r(rgba)&&p[1]==rgba_g(rgba)&&p[2]==rgba_b(rgba))continue;
        p[0]=rgba_r(rgba);p[1]=rgba_g(rgba);p[2]=rgba_b(rgba);changed=true;
    }
    if(!changed)return false;
    push_undo_snapshot();preview_override_active_=false;it->second=std::move(result);dirty_=true;composite_and_upload();return true;
}

uint32_t Studio::duplicate_layer(uint32_t layer_id) {
    if (source_read_only_) return 0;
    for (size_t i = 0; i < layers_.size(); ++i) {
        if (layers_[i].id == layer_id) {
            preview_override_active_ = false;
            push_undo_snapshot();
            Layer copy = layers_[i];
            copy.id = next_layer_id_++;
            copy.mirror_id = 0;
            copy.locked = false;
            copy.name += " Copy";
            const uint32_t new_id = copy.id;
            if (auto it = layer_rasters_.find(layer_id); it != layer_rasters_.end() && it->second) {
                layer_rasters_[new_id] = it->second;  // copy-on-write shared_ptr
            }
            layers_.insert(layers_.begin() + static_cast<std::ptrdiff_t>(i + 1), std::move(copy));
            dirty_ = true;
            composite_and_upload();
            return new_id;
        }
    }
    return 0;
}

bool Studio::set_layer_opacity(uint32_t layer_id, float opacity) {
    if (source_read_only_) return false;
    for (auto &l : layers_) {
        if (l.id == layer_id && !l.locked && std::isfinite(opacity)) {
            preview_override_active_ = false;
            push_undo_snapshot();
            l.opacity = clampf(opacity, 0.0f, 1.0f);
            if (Layer *mirror = find_layer(l.mirror_id); mirror && !mirror->locked) mirror->opacity = l.opacity;
            dirty_ = true;
            composite_and_upload();
            return true;
        }
    }
    return false;
}

Layer *Studio::find_layer(uint32_t id) {
    if (id == 0) return nullptr;
    auto it = std::find_if(layers_.begin(), layers_.end(), [id](const Layer &l) { return l.id == id; });
    return it == layers_.end() ? nullptr : &*it;
}

bool Studio::rename_layer(uint32_t id, const std::string &name) {
    if (source_read_only_) return false;
    Layer *layer = find_layer(id);
    if (!layer || layer->locked || name.empty() || name.size() > 128) return false;
    if (layer->name == name) return true;
    push_undo_snapshot();
    layer->name = name;
    dirty_ = true;
    return true;
}

bool Studio::set_layer_locked(uint32_t id, bool locked) {
    if (source_read_only_) return false;
    Layer *layer = find_layer(id);
    if (!layer) return false;
    if (layer->locked == locked) return true;
    push_undo_snapshot();
    layer->locked = locked;
    dirty_ = true;
    return true;
}

bool Studio::set_layer_color(uint32_t id, uint32_t rgba) {
    if (source_read_only_) return false;
    Layer *layer = find_layer(id);
    if (!layer || layer->locked || (layer->kind != "fill" && layer->kind != "text" && layer->kind != "decal")) return false;
    const auto before = body_coat();
    push_undo_snapshot();
    preview_override_active_ = false;
    layer->color_rgba = rgba;
    if (layer == &layers_.front()) carry_bumpers(before);
    if (Layer *mirror = find_layer(layer->mirror_id); mirror && !mirror->locked) mirror->color_rgba = rgba;
    dirty_ = true;
    composite_and_upload();
    return true;
}

bool Studio::set_layer_transform(uint32_t id, float u, float v, float w, float h, float rot, bool flip_x) {
    const auto* layer = find_layer(id);
    if (!layer) return false;
    return set_projector_transform(id,layer->projector_triangle,u,v,w,h,rot,flip_x,layer->skew,layer->projector_depth,layer->projector_angle);
}

bool Studio::mirror_fits(uint32_t triangle, float u, float v) const {
    projection::Frame frame;
    projection::Counterpart other;
    return triangle < triangles_.size() &&
        projection::frame(triangles_, triangle, u, v, frame, false, surface_of(triangles_[triangle])) &&
        projection::counterpart(triangles_, frame, paint_middle_, model_radius_ * 2.f * .025f, other);
}

bool Studio::set_projector_transform(uint32_t id, uint32_t triangle, float u, float v, float w, float h,
                                     float rot, bool flip_x, float skew, float depth, float angle) {
    if (source_read_only_) return false;
    Layer *layer = find_layer(id);
    if (!layer || layer->locked || (layer->kind != "text" && layer->kind != "decal") || (layer->sheet && triangle != UINT32_MAX) ||
        !std::isfinite(u) || !std::isfinite(v) || !std::isfinite(w) || !std::isfinite(h) || !std::isfinite(rot) ||
        !std::isfinite(skew) || !std::isfinite(depth) || !std::isfinite(angle)) return false;
    Layer* mirror=find_layer(layer->mirror_id);
    projection::Counterpart mirrored;
    projection::MirrorTransform mirrored_transform;
    PaintSurface surface = PaintSurface::Body;
    if (triangle != UINT32_MAX) {
        if (triangle >= triangles_.size()) return false;
        surface = surface_of(triangles_[triangle]);
        projection::Frame frame;
        if (!projection::frame(triangles_,triangle,u,v,frame,false,surface)) return false;
        const float scale=std::max(.01f,model_radius_*2.f);
        // Reject wholly blocked or out-of-range panel placements instead of
        // confirming a layer that cannot be mapped to any sampled texel.
        const auto probe=projection::coverage(triangles_,frame,512,512,
            clampf(w,.005f,2.f)*scale,clampf(h,.005f,2.f)*scale,clampf(depth,.005f,1.f)*scale,
            clampf(angle,1.f,89.f),std::remainder(rot,360.f),clampf(skew,-1.f,1.f),flip_x,surface,parallel_,shared_texels(surface,512,512),true);
        if(!probe.any()) return false;
        triangle=frame.triangle;
        if(mirror){
            if(mirror->locked||!projection::counterpart(triangles_,frame,paint_middle_,scale*.025f,mirrored))return false;
            mirrored_transform=projection::mirror_transform(frame,mirrored.frame,rot,skew,flip_x,layer->mirror_readable);
            const auto mirror_probe=projection::coverage(triangles_,mirrored.frame,512,512,
                clampf(w,.005f,2.f)*scale,clampf(h,.005f,2.f)*scale,clampf(depth,.005f,1.f)*scale,
                clampf(angle,1.f,89.f),mirrored_transform.rotation,mirrored_transform.skew,mirrored_transform.flip,surface,parallel_,shared_texels(surface,512,512),true);
            if(!mirror_probe.any())return false;
        }
    }
    push_undo_snapshot();
    preview_override_active_ = false;
    layer->uv_x = clampf(u, 0.0f, 1.0f);
    layer->uv_y = clampf(v, 0.0f, 1.0f);
    layer->uv_w = clampf(w, 0.005f, 2.0f);
    layer->uv_h = clampf(h, 0.005f, 2.0f);
    layer->rot_deg = std::remainder(rot, 360.0f);
    layer->flip_x = flip_x;
    layer->skew = clampf(skew,-1.f,1.f);
    layer->projector_triangle = triangle;
    layer->projector_depth = clampf(depth,.005f,1.f);
    layer->projector_angle = clampf(angle,1.f,89.f);
    layer->surface = surface;
    if (mirror && !mirror->locked) {
        mirror->surface = surface;
        mirror->uv_x = 1.0f - layer->uv_x;
        mirror->uv_y = layer->uv_y;
        mirror->uv_w = layer->uv_w;
        mirror->uv_h = layer->uv_h;
        mirror->rot_deg = -layer->rot_deg;
        mirror->flip_x = layer->mirror_readable ? layer->flip_x : !layer->flip_x;
        mirror->skew = -layer->skew;
        mirror->projector_triangle=UINT32_MAX;
        if(triangle!=UINT32_MAX){
            mirror->projector_triangle=mirrored.frame.triangle;mirror->uv_x=mirrored.u;mirror->uv_y=mirrored.v;
            mirror->rot_deg=mirrored_transform.rotation;mirror->flip_x=mirrored_transform.flip;mirror->skew=mirrored_transform.skew;
            mirror->projector_depth=layer->projector_depth;mirror->projector_angle=layer->projector_angle;
        }
    }
    dirty_ = true;
    composite_and_upload();
    return true;
}

bool Studio::set_mirror_readable(uint32_t id,bool readable) {
    auto* layer=find_layer(id);auto* mirror=layer?find_layer(layer->mirror_id):nullptr;
    if(source_read_only_||!layer||!mirror||layer->locked||mirror->locked)return false;
    if(layer->mirror_readable==readable)return true;
    push_undo_snapshot();layer->mirror_readable=mirror->mirror_readable=readable;
    mirror->flip_x=!mirror->flip_x;dirty_=true;composite_and_upload();return true;
}

bool Studio::unlink_mirror(uint32_t id) {
    auto* layer=find_layer(id);auto* mirror=layer?find_layer(layer->mirror_id):nullptr;
    if(source_read_only_||!layer||!mirror||layer->locked||mirror->locked)return false;
    push_undo_snapshot();layer->mirror_id=mirror->mirror_id=0;dirty_=true;return true;
}

bool Studio::set_layer_material(uint32_t id, FinishKind finish) {
    if (source_read_only_) return false;
    Layer *layer = find_layer(id);
    if (!layer || layer->locked || finish >= FinishKind::Count ||
        (layer->kind != "fill" && layer->kind != "text" && layer->kind != "decal")) return false;
    const auto before = body_coat();
    push_undo_snapshot();
    preview_override_active_ = false;
    layer->finish = finish;
    layer->material = material_properties(finish);
    layer->pbr = true;
    if (layer == &layers_.front()) carry_bumpers(before);
    if (layer->kind == "fill") {
        active_finish_ = finish;
    }
    if (Layer *mirror = find_layer(layer->mirror_id); mirror && !mirror->locked) { mirror->finish = finish; mirror->material=layer->material; mirror->pbr=true; }
    dirty_ = true;
    composite_and_upload();
    return true;
}

bool Studio::group_layers(const std::vector<uint32_t> &ids, const std::string &name) {
    if (source_read_only_) return false;
    if (ids.size() < 2 || name.empty() || name.size() > 128) return false;
    std::vector<Layer *> selected;
    for (uint32_t id : ids) {
        Layer *layer = find_layer(id);
        if (!layer || layer->locked || std::find(selected.begin(), selected.end(), layer) != selected.end()) return false;
        selected.push_back(layer);
    }
    push_undo_snapshot();
    const uint32_t group = next_layer_id_++;
    for (Layer *layer : selected) {
        layer->group_id = group;
        layer->group_name = name;
    }
    dirty_ = true;
    return true;
}

bool Studio::ungroup_layer(uint32_t id) {
    if (source_read_only_) return false;
    Layer *layer = find_layer(id);
    if (!layer || !layer->group_id) return false;
    const uint32_t group = layer->group_id;
    for (const auto &member : layers_) if (member.group_id == group && member.locked) return false;
    push_undo_snapshot();
    for (auto &member : layers_) {
        if (member.group_id == group) {
            member.group_id = 0;
            member.group_name.clear();
        }
    }
    dirty_ = true;
    return true;
}

bool Studio::save_reusable_group(const std::vector<uint32_t> &ids, const std::string &name) const {
    namespace fs = std::filesystem;
    if (!open_ || edit_active_ || source_read_only_ || name.empty() || name.size() > 128 || ids.empty()) return false;
    std::unordered_set<uint32_t> selected(ids.begin(), ids.end());
    for (uint32_t id : ids) {
        if (std::none_of(layers_.begin(), layers_.end(), [&](const Layer &layer) { return layer.id == id; })) return false;
    }
    // Include every member of a selected group and its linked mirrors.
    size_t previous_size = 0;
    while (previous_size != selected.size()) {
        previous_size = selected.size();
        for (const Layer &layer : layers_) {
            if (!selected.contains(layer.id)) continue;
            if (layer.mirror_id) selected.insert(layer.mirror_id);
            if (layer.group_id) for (const Layer &member : layers_) if (member.group_id == layer.group_id) selected.insert(member.id);
        }
    }
    if (selected.size() > group_store::max_layers) return false;
    group_store::Document doc{name, layout_fingerprint(), car_stem_, share_origin_json_, {}, false};
    const auto root = host_path(user_data_root()) / "livery_groups";
    const std::string group_id = revision_id();
    const fs::path destination = root / group_id;
    const fs::path staging = root / (".stage_" + group_id);
    std::error_code ec;
    fs::create_directories(root, ec);
    if (ec || !fs::create_directory(staging, ec) || ec) return false;
    struct Cleanup {
        fs::path path;
        ~Cleanup() { std::error_code error; fs::remove_all(path,error); }
    } cleanup{staging};
    for (const Layer &layer : layers_) {
        if (!selected.contains(layer.id)) continue;
        if (!group_store::artwork_kind(layer)) return false; // full-vehicle base/stock coats belong in design variants.
        Layer saved = layer;
        saved.group_id = 0;
        saved.group_name.clear();
        auto stored = layer.vinyl ? layer_rasters_.end() : layer_rasters_.find(layer.id);
        const bool png_decal = layer.kind == "decal" && layer.asset_key.size() >= 4 && to_lower_ascii(layer.asset_key.substr(layer.asset_key.size()-4)) == ".png";
        if (stored != layer_rasters_.end() || png_decal) {
            RasterImage decoded;
            const RasterImage *image = stored != layer_rasters_.end() ? stored->second.get() : nullptr;
            if (!image && png_decal && read_png_rgba(layer.asset_key,decoded.width,decoded.height,decoded.rgba)) image=&decoded;
            if (!image || image->rgba.empty() || !write_png_rgba(host_path_utf8(group_store::layer_image(staging,layer.id)),image->width,image->height,image->rgba.data())) return false;
            if (!saved.asset_key.starts_with(kWearPrefix)) saved.asset_key = "embedded_png";
        } else if (group_store::embedded_raster(saved)) return false;
        if (saved.kind == "text" && !valid_stencil_text(saved.text)) return false;
        if (!group_store::valid_layer(saved)) return false;
        doc.has_uv_raster |= group_store::uv_raster_kind(saved) || saved.projector_triangle!=UINT32_MAX;
        doc.layers.push_back(std::move(saved));
    }
    if (doc.layers.size() != selected.size() || (doc.has_uv_raster && doc.layout.empty()) || !group_store::write_manifest(staging,doc)) return false;
    if (!group_store::read_manifest(staging)) return false;
    fs::rename(staging,destination,ec);
    return !ec;
}

std::vector<ReusableGroup> Studio::reusable_groups() const {
    namespace fs = std::filesystem;
    std::vector<ReusableGroup> result;
    if (!open_ || source_read_only_) return result;
    const auto root = host_path(user_data_root()) / "livery_groups";
    const auto layout = layout_fingerprint();
    std::error_code ec;
    for (fs::directory_iterator it(root,ec), end; !ec && it != end; it.increment(ec)) {
        const std::string id = host_path_utf8(it->path().filename());
        if (!valid_design_id(id) || !id.starts_with("design_") || it->is_symlink(ec) || ec || !it->is_directory(ec) || ec) continue;
        const auto doc = group_store::read_manifest(it->path());
        if (doc && group_store::compatible(*doc,car_stem_,layout,share_origin_json_))
            result.push_back({id,doc->name,doc->layers.size()});
    }
    std::sort(result.begin(),result.end(),[](const ReusableGroup &a,const ReusableGroup &b){return a.name == b.name ? a.id < b.id : a.name < b.name;});
    return result;
}

bool Studio::insert_reusable_group(const std::string &id) {
    namespace fs = std::filesystem;
    if (!open_ || edit_active_ || source_read_only_ || !valid_design_id(id) || !id.starts_with("design_")) return false;
    const auto dir = host_path(user_data_root()) / "livery_groups" / id;
    std::error_code ec;
    if (fs::is_symlink(dir,ec) || ec || !fs::is_directory(dir,ec) || ec) return false;
    auto doc = group_store::read_manifest(dir);
    if (!doc || !group_store::compatible(*doc,car_stem_,layout_fingerprint(),share_origin_json_) ||
        next_layer_id_ >= UINT32_MAX - doc->layers.size() - 1) return false;
    // Decode every raster before committing a single undoable insertion.
    std::unordered_map<uint32_t,std::shared_ptr<const RasterImage>> images;
    std::unordered_map<uint32_t,uint32_t> mapping;
    uint32_t next = next_layer_id_;
    const uint32_t group = next++;
    for (const Layer &layer : doc->layers) {
        if (layer.kind == "text" && !valid_stencil_text(layer.text)) return false;
        mapping.emplace(layer.id,next++);
        if (layer.vinyl) images.emplace(mapping.at(layer.id),vinyl_raster(layer));
        if (!group_store::embedded_raster(layer)) continue;
        auto image = std::make_shared<RasterImage>();
        if (!read_png_rgba(host_path_utf8(group_store::layer_image(dir,layer.id)),image->width,image->height,image->rgba)) return false;
        if (group_store::uv_raster_kind(layer) && (image->width != width_ || image->height != height_)) {
            image->rgba=resample_rgba_bilinear(image->rgba.data(),image->width,image->height,width_,height_);
            image->width=width_;
            image->height=height_;
        }
        images.emplace(mapping.at(layer.id),std::move(image));
    }
    for (Layer &layer : doc->layers) {
        if (layer.mirror_id) layer.mirror_id=mapping.at(layer.mirror_id);
        layer.id=mapping.at(layer.id);
        layer.group_id=group;
        layer.group_name=doc->name;
    }
    push_undo_snapshot();
    preview_override_active_=false;
    next_layer_id_=next;
    layers_.insert(layers_.end(),doc->layers.begin(),doc->layers.end());
    layer_rasters_.insert(images.begin(),images.end());
    dirty_=true;
    composite_and_upload();
    return true;
}

bool valid_text_style(const TextStyle &style) {
    return style.face <= TextFace::Stencil && style.align <= TextAlign::Right &&
           std::isfinite(style.tracking) && style.tracking >= .25f && style.tracking <= 3.f &&
           std::isfinite(style.width) && style.width >= .25f && style.width <= 1.f &&
           std::isfinite(style.outline) && style.outline >= 0.f && style.outline <= .10f;
}

uint32_t Studio::add_text_layer(const std::string &text, float u, float v, float w, float h,
                                float rotation, uint32_t rgba, bool symmetry, const TextStyle &style) {
    if (source_read_only_) return 0;
    if (!valid_text_style(style) || !valid_stencil_text(text) || !std::isfinite(u) || !std::isfinite(v) ||
        !std::isfinite(w) || !std::isfinite(h) || !std::isfinite(rotation)) return 0;
    push_undo_snapshot();
    preview_override_active_ = false;
    Layer layer;
    layer.id = next_layer_id_++;
    layer.name = "Text " + text;
    layer.kind = "text";
    layer.text = text;
    layer.text_style = style;
    layer.mirror_readable = true;
    layer.color_rgba = rgba;
    layer.uv_x = clampf(u, 0.0f, 1.0f);
    layer.uv_y = clampf(v, 0.0f, 1.0f);
    layer.uv_w = clampf(w, 0.005f, 2.0f);
    layer.uv_h = clampf(h, 0.005f, 2.0f);
    layer.rot_deg = std::remainder(rotation, 360.0f);
    if (symmetry) layer.mirror_id = next_layer_id_;
    layers_.push_back(layer);
    if (symmetry) {
        Layer mirror = layer;
        mirror.mirror_id = layer.id;
        mirror.id = next_layer_id_++;
        mirror.name += " (Mirror)";
        mirror.uv_x = 1.0f - layer.uv_x;
        mirror.rot_deg = -layer.rot_deg;
        // Opposite-side placement preserves lettering readability.
        layers_.push_back(std::move(mirror));
    }
    dirty_ = true;
    composite_and_upload();
    return layer.id;
}

bool Studio::set_layer_text(uint32_t id, const std::string &text) {
    if (source_read_only_) return false;
    Layer *layer = find_layer(id);
    if (!layer || layer->locked || layer->kind != "text" || !valid_stencil_text(text)) return false;
    push_undo_snapshot();
    layer->text = text;
    if (Layer *mirror = find_layer(layer->mirror_id); mirror && !mirror->locked) mirror->text = text;
    dirty_ = true;
    composite_and_upload();
    return true;
}

bool Studio::set_layer_text_style(uint32_t id, const TextStyle &style, uint32_t fill_rgba) {
    if (source_read_only_ || !valid_text_style(style)) return false;
    Layer *layer = find_layer(id);
    if (!layer || layer->locked || layer->kind != "text") return false;
    if (layer->text_style == style && layer->color_rgba == fill_rgba) return true;
    push_undo_snapshot();
    layer->text_style = style;
    layer->color_rgba = fill_rgba;
    if (Layer *mirror = find_layer(layer->mirror_id); mirror && !mirror->locked) {
        mirror->text_style = style;
        mirror->color_rgba = fill_rgba;
    }
    dirty_ = true;
    composite_and_upload();
    return true;
}

bool Studio::erase_uv_stroke(float u0, float v0, float u1, float v1, float radius, float hardness, float opacity, bool symmetry) {
    // Without an explicit selection use the uppermost editable raster brush layer.
    auto layer = std::find_if(layers_.rbegin(), layers_.rend(), [](const Layer &l) {
        return l.kind == "paint" && l.visible && !l.locked && !l.asset_key.starts_with(kWearPrefix);
    });
    return layer != layers_.rend() && erase_layer_uv_stroke(layer->id, u0, v0, u1, v1, radius, hardness, opacity, symmetry);
}

bool Studio::erase_layer_uv_stroke(uint32_t id, float u0, float v0, float u1, float v1,
                                    float radius, float hardness, float opacity, bool symmetry) {
    if (source_read_only_ || !std::isfinite(u0) || !std::isfinite(v0) || !std::isfinite(u1) ||
        !std::isfinite(v1) || !std::isfinite(radius) || !std::isfinite(hardness) || !std::isfinite(opacity)) return false;
    const auto *layer = find_layer(id);
    if (!layer || (layer->kind != "paint"&&layer->kind!="import") || !layer->visible || layer->locked || layer->asset_key.starts_with(kWearPrefix)) return false;
    const auto it = layer_rasters_.find(layer->id);
    if (it == layer_rasters_.end() || !it->second) return false;
    push_undo_snapshot();
    preview_override_active_ = false;
    auto raster = std::make_shared<RasterImage>(*it->second);
    it->second = raster;
    int dx0 = static_cast<int>(width_), dy0 = static_cast<int>(height_), dx1 = 0, dy1 = 0;
    paint_uv_stroke_internal(*raster, u0, v0, u1, v1, 0xFFFFFFFFu, radius, hardness, opacity, symmetry,
                             dx0, dy0, dx1, dy1, true);
    dirty_ = true;
    if (dx0 < dx1 && dy0 < dy1) composite_and_upload(dx0, dy0, dx1, dy1);
    return true;
}

// ============================================================================
// Fast Dirty-Rect Compositor & GPU Upload
// ============================================================================

std::shared_ptr<const Studio::RasterImage> Studio::load_decal_png_cached(const std::string &path_utf8) {
    auto it = decal_cache_.find(path_utf8);
    if (it != decal_cache_.end()) return it->second;

    uint32_t w = 0, h = 0;
    std::vector<uint8_t> rgba;
    if (!read_png_rgba(path_utf8, w, h, rgba)) {
        return nullptr;
    }
    auto img = std::make_shared<RasterImage>();
    img->width = w;
    img->height = h;
    img->rgba = std::move(rgba);
    decal_cache_[path_utf8] = img;
    return img;
}

// Brings the picture on the car up to date with the layers, redrawing only the
// tiles whose artwork changed. A brush passes the rectangle it painted.
void Studio::composite_and_upload(int x0, int y0, int x1, int y1) {
    ++look_revision_;
    if (width_ == 0 || height_ == 0) return;
    if (batch_depth_) { batch_pending_ = true; return; }
    struct Timer {
        RepaintCost &cost;
        std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        ~Timer() {
            const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
            ++cost.repaints;
            cost.total_ms += ms;
            cost.max_ms = std::max(cost.max_ms, ms);
        }
    } timer{repaint_cost_};
    const size_t expected = static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4u;
    bool keep = canvas_.size() == expected && !source_read_only_;
    if (canvas_.size() != expected) canvas_.assign(expected, 255);

    // Retain a physical material channel when any actual visible artwork
    // layer has an authored finish or wear. Pure color layers stay substrate-neutral.
    // Lamps, grilles and vents keep their own surface when the paint around them
    // is chrome, matte or anything else special.
    const bool detail_material=details_&&std::any_of(layers_.begin(),layers_.end(),[&](const Layer& layer) {
        const bool preview=preview_override_active_&&preview_override_finish_!=FinishKind::Solid;
        return layer.kind=="stock"&&layer.visible&&(layer.stock_tinted||(preview_override_active_&&!preview_finish_only_))&&
            (preview||layer.pbr||layer.finish!=FinishKind::Solid);
    });
    const bool mapped=detail_material||std::any_of(layers_.begin(),layers_.end(),[](const Layer& layer) {
        if(layer.surface!=PaintSurface::Body || !layer.visible || layer.opacity<=0.f)return false;
        if(layer.kind=="paint" && layer.asset_key.starts_with(kWearPrefix))return true;
        return (layer.kind=="text" || layer.kind=="decal" || layer.kind=="paint" || layer.kind=="import") &&
               (layer.pbr || layer.finish!=FinishKind::Solid);
    });
    if(mapped && material_canvas_.size()!=expected) { material_canvas_.resize(expected); keep=false; }
    if(!mapped)material_canvas_.clear();

    if (clean_coat_ && (preview_override_active_ || std::any_of(layers_.begin(), layers_.end(), [](const Layer &l) { return l.stock_tinted || l.sheet; })) &&
        (!clean_coat_scaled_ || clean_coat_scaled_->width!=width_ || clean_coat_scaled_->height!=height_)) {
        auto scaled=std::make_shared<RasterImage>();
        scaled->width=width_;scaled->height=height_;
        scaled->rgba=resample_rgba_bilinear(clean_coat_->rgba.data(),clean_coat_->width,clean_coat_->height,width_,height_,parallel_);
        clean_coat_scaled_=std::move(scaled);
        auto detail=std::make_shared<RasterImage>();
        detail->width=width_;detail->height=height_;
        detail->rgba=resample_rgba_bilinear(details_->rgba.data(),details_->width,details_->height,width_,height_,parallel_);
        details_scaled_=std::move(detail);
    }

    BodyPicture next{{livery_id_, width_, height_, mesh_revision_, preview_override_active_ ? preview_override_rgba_ : 0u,
                      preview_override_active_ ? preview_override_finish_ : FinishKind::Solid, mapped, preview_override_active_,
                      preview_override_active_ && preview_finish_only_, preview_material(), clean_coat_, details_}, {}};
    const auto *drawn = composed_body_ ? &*composed_body_ : nullptr;
    const bool same_layout = drawn && drawn->base.mesh == mesh_revision_ && drawn->base.width == width_ && drawn->base.height == height_;
    next.art = gather_artwork(PaintSurface::Body, width_, height_, same_layout ? &drawn->art : nullptr);
    Tiles dirty(width_, height_);
    if (!keep || !drawn || drawn->base != next.base) dirty.all();
    else if (x1 < 0 || y1 < 0) mark_changes(drawn->art, next.art, nullptr, dirty);
    else {
        Tiles strokes(width_, height_);
        strokes.add(x0, y0, x1, y1);
        mark_changes(drawn->art, next.art, &strokes, dirty);
    }
    composed_body_ = std::move(next);
    const auto runs = dirty.runs();
    run_parallel(runs.size(), [&](size_t n) { draw_body(composed_body_->art, mapped, runs[n].x0, runs[n].y0, runs[n].x1, runs[n].y1); });

    if(source_read_only_ && baked_material_canvas_.size()==expected)material_canvas_=baked_material_canvas_;
    if (!runs.empty()) sha256_dirty_ = true;
    if (livery_id_ != 0) {
        const auto regions = dirty.regions();
        for (const auto &r : regions) repaint_cost_.uploaded_texels += uint64_t(r.width) * r.height;
        if (!regions.empty()) native::upload_livery_texture(livery_id_, width_, height_, canvas_.data(), regions);
        const auto* base = material_layer(layers_);
        const bool use_material = !material_canvas_.empty() || preview_override_active_ || (base && base->pbr);
        const PaintMaterial material = preview_material();
        native::set_livery_material(livery_id_, use_material, material.roughness, material.metallic, material.clearcoat, material.effect);
        if (!regions.empty()) native::upload_livery_material_map(livery_id_, width_, height_, material_canvas_.empty()?nullptr:material_canvas_.data(), regions);
    }
    compose_parts();
}

Studio::RepaintCheck Studio::verify_repaint() {
    RepaintCheck check;
    if (!is_open() || batch_depth_) return check;
    const auto body = canvas_, material = material_canvas_;
    const auto bumpers = bumpers_;
    composed_body_.reset();
    composed_bumpers_ = {};
    composed_parts_.reset();
    composite_and_upload();
    const auto differing = [](const std::vector<uint8_t> &a, const std::vector<uint8_t> &b) {
        if (a.size() != b.size()) return std::max(a.size(), b.size()) / 4;
        size_t count = 0;
        for (size_t at = 0; at + 4 <= a.size(); at += 4) count += std::memcmp(&a[at], &b[at], 4) != 0;
        return count;
    };
    check.body = differing(body, canvas_);
    check.material = differing(material, material_canvas_);
    for (size_t n = 0; n < bumpers.size(); ++n)
        check.bumpers += differing(bumpers[n] ? bumpers[n]->rgba : std::vector<uint8_t>{}, bumpers_[n] ? bumpers_[n]->rgba : std::vector<uint8_t>{});
    return check;
}

// Draws every body layer inside one rectangle. Rectangles are independent, so
// several threads can each draw their own.
void Studio::draw_body(const Artwork &art, bool mapped, int x0, int y0, int x1, int y1) {
    auto packed_material=[](PaintMaterial m) {
        const auto q=[](float a){return static_cast<uint8_t>(std::lround(clampf(a,0.f,1.f)*255.f));};
        return std::array<uint8_t,4>{q(m.roughness),q(m.metallic),q(m.clearcoat),pack_paint_effect(m.effect)};
    };
    auto layer_material_rgba=packed_material(preview_material());
    bool blend_material_layer=mapped;
    auto blend_material=[&](uint8_t* color,float coverage) {
        if(!blend_material_layer)return;
        auto* dst=material_canvas_.data()+(color-canvas_.data());
        for(unsigned c=0;c<3;++c)dst[c]=static_cast<uint8_t>(std::lround(dst[c]*(1.f-coverage)+layer_material_rgba[c]*coverage));
        // Finish effect is categorical; a dominant layer replaces it rather
        // than misinterpreting a blend of solid and pearl as metallic flakes.
        if(coverage>=.5f)dst[3]=layer_material_rgba[3];
    };
    auto blend=[&](uint8_t* dst,uint8_t r,uint8_t g,uint8_t b,float coverage){
        alpha_blend_over(dst,r,g,b,coverage);blend_material(dst,coverage);
    };

    // Clear dirty rect to neutral dark primer.
    for (int y = y0; y < y1; ++y) {
        uint8_t *row = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
        for (int x = x0; x < x1; ++x) {
            uint8_t *px = row + static_cast<size_t>(x) * 4u;
            px[0] = 32; px[1] = 34; px[2] = 38; px[3] = 255;
            if(mapped)std::copy(layer_material_rgba.begin(),layer_material_rgba.end(),material_canvas_.data()+(px-canvas_.data()));
        }
    }

    const float inv_w = 1.0f / static_cast<float>(std::max(1u, width_ - 1));
    const float inv_h = 1.0f / static_cast<float>(std::max(1u, height_ - 1));

    bool preview_applied = false;
    bool has_fill_layer = false;
    if (preview_override_active_) {
        for (const auto &l : layers_) {
            if (l.kind == "fill" || l.kind=="stock") { has_fill_layer = true; break; }
        }
        if (!has_fill_layer) {
            const bool opaque_solid = (preview_override_finish_ != FinishKind::Rust &&
                                       rgba_a(preview_override_rgba_) == 255);
            const uint8_t sr = rgba_r(preview_override_rgba_);
            const uint8_t sg = rgba_g(preview_override_rgba_);
            const uint8_t sb = rgba_b(preview_override_rgba_);
            for (int y = y0; y < y1; ++y) {
                uint8_t *row = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                const float v = static_cast<float>(y) * inv_h;
                for (int x = x0; x < x1; ++x) {
                    uint8_t *dst = row + static_cast<size_t>(x) * 4u;
                    if (opaque_solid) {
                        dst[0] = sr; dst[1] = sg; dst[2] = sb; dst[3] = 255;blend_material(dst,1.f);
                    } else {
                        uint8_t c[4];
                        eval_finish_pixel(preview_override_finish_, preview_override_rgba_,
                                          static_cast<uint32_t>(x), static_cast<uint32_t>(y),
                                          static_cast<float>(x) * inv_w, v, c);
                        blend(dst, c[0], c[1], c[2], static_cast<float>(c[3]) / 255.0f);
                    }
                }
            }
            preview_applied = true;
        }
    }

    for (size_t index = 0; index < art.layers.size(); ++index) {
        const Layer &layer = art.layers[index];
        const auto &raster = art.rasters[index];
        const float layer_op = clampf(layer.opacity, 0.0f, 1.0f);
        WearSettings wear;
        const bool physical_wear=layer.kind=="paint"&&decode_wear(layer.asset_key,wear);
        PaintMaterial layer_finish=layer.pbr ? layer.material : material_properties(layer.finish);
        if(physical_wear) {
            layer_finish=wear.kind==WearKind::Rust ? material_properties(FinishKind::Rust)
                : PaintMaterial{wear.kind==WearKind::PrimerChips?.82f:.58f,0.f,0.f,0};
        }
        blend_material_layer=mapped&&(layer.kind=="fill"||layer.kind=="stock"||layer.pbr||physical_wear||layer.finish!=FinishKind::Solid);
        layer_material_rgba=packed_material(layer_finish);


        if (layer.kind == "fill") {
            const bool use_preview = (preview_override_active_ && !preview_applied);
            if (use_preview) preview_applied = true;
            const uint32_t fill_rgba = use_preview ? preview_override_rgba_ : layer.color_rgba;
            const FinishKind chosen_finish = use_preview ? preview_override_finish_ : layer.finish;
            if(use_preview)layer_material_rgba=packed_material(material_properties(chosen_finish));
            const FinishKind fill_finish = ((use_preview || layer.pbr) && chosen_finish != FinishKind::Rust)
                                                ? FinishKind::Solid : chosen_finish;
            const bool opaque_solid = (fill_finish == FinishKind::Solid &&
                                       layer_op >= 0.999f && rgba_a(fill_rgba) == 255);
            const uint8_t sr = rgba_r(fill_rgba);
            const uint8_t sg = rgba_g(fill_rgba);
            const uint8_t sb = rgba_b(fill_rgba);
            for (int y = y0; y < y1; ++y) {
                uint8_t *row = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                const float v = static_cast<float>(y) * inv_h;
                for (int x = x0; x < x1; ++x) {
                    uint8_t *dst = row + static_cast<size_t>(x) * 4u;
                    if (opaque_solid) {
                        dst[0] = sr; dst[1] = sg; dst[2] = sb; dst[3] = 255;blend_material(dst,1.f);
                    } else {
                        uint8_t c[4];
                        eval_finish_pixel(fill_finish, fill_rgba,
                                          static_cast<uint32_t>(x), static_cast<uint32_t>(y),
                                          static_cast<float>(x) * inv_w, v, c);
                        blend(dst, c[0], c[1], c[2], (static_cast<float>(c[3]) / 255.0f) * layer_op);
                    }
                }
            }
        } else if (layer.kind == "paint" || layer.kind == "stock" || layer.kind == "import") {
            if (!raster || raster->rgba.empty()) continue;
            const RasterImage &img = *raster;
            const bool preview_stock = layer.kind=="stock" && preview_override_active_ && !preview_applied;
            const bool tint = layer.kind=="stock" && ((preview_stock && !preview_finish_only_) || layer.stock_tinted);
            const uint32_t coat = preview_stock && !preview_finish_only_ ? preview_override_rgba_ : layer.color_rgba;
            if (preview_stock) {
                preview_applied=true;
                layer_material_rgba=packed_material(material_properties(preview_override_finish_));
            }
            const uint8_t* coat_map=tint&&clean_coat_?clean_coat_scaled_->rgba.data():nullptr;
            if (img.width == width_ && img.height == height_) {
                for (int y = y0; y < y1; ++y) {
                    const uint8_t *srow = img.rgba.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                    uint8_t *drow = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                    for (int x = x0; x < x1; ++x) {
                        const uint8_t *sp = srow + static_cast<size_t>(x) * 4u;
                        if (sp[3] == 0) continue;
                        uint8_t tinted[3];
                        if (tint) {
                            const uint8_t rgb[]={rgba_r(coat),rgba_g(coat),rgba_b(coat)};
                            if(coat_map){
                                // Nothing of the factory picture is read here: paint, then
                                // optional rust, then the clean details on top.
                                const size_t at=(size_t(y)*width_+size_t(x))*4u;
                                const float rust=layer.keep_rust?.9f*coat_map[at]/255.f:0.f;
                                const auto* d=details_scaled_->rgba.data()+at;
                                const float detail=d[3]/255.f;
                                constexpr float kRust[]={112.f,68.f,42.f};
                                for(int ch=0;ch<3;++ch){
                                    const float paint=rgb[ch]+rust*(kRust[ch]-rgb[ch]);
                                    tinted[ch]=clamp_u8(paint+detail*(d[ch]-paint));
                                }
                            }else for(int ch=0;ch<3;++ch)tinted[ch]=rgb[ch];
                        }
                        const auto* src=tint?tinted:sp;
                        blend(drow + static_cast<size_t>(x) * 4u,src[0],src[1],src[2],
                              (static_cast<float>(sp[3]) / 255.0f) * layer_op);
                        if (mapped && coat_map) {
                            const size_t at=(size_t(y)*width_+size_t(x))*4u;
                            const auto own=[&](const std::array<uint8_t,4>& from,float amount) {
                                auto* m=material_canvas_.data()+at;
                                for(int ch=0;ch<3;++ch)m[ch]=clamp_u8(m[ch]+amount*(from[ch]-m[ch]));
                                if(amount>=.5f)m[3]=from[3];
                            };
                            static const auto rust_surface=packed_material(material_properties(FinishKind::Rust));
                            static const auto detail_surface=packed_material({.34f,0.f,.5f,0});
                            if(layer.keep_rust)own(rust_surface,coat_map[at]/255.f*layer_op);
                            own(detail_surface,details_scaled_->rgba[at+3]/255.f*layer_op);
                        }
                    }
                }
            }
        } else if (layer.sheet) {
            // The factory picture's lamps and grilles stay clear of artwork that covers whole
            // panels, unless a coat of paint has already covered them.
            bool lamps_show=false;
            for (size_t n=0; n<index; ++n) {
                const Layer& under=art.layers[n];
                if (!under.visible) continue;
                if (under.kind=="stock") lamps_show=true;
                else if (under.kind=="fill" && under.opacity>=.999f && rgba_a(under.color_rgba)==255) lamps_show=false;
            }
            const uint8_t* lamps=lamps_show&&clean_coat_&&clean_coat_scaled_&&clean_coat_scaled_->width==width_&&clean_coat_scaled_->height==height_?clean_coat_scaled_->rgba.data():nullptr;
            if (art.coverage[index]) draw_projected_layer(layer,raster.get(),*art.coverage[index],canvas_.data(),width_,height_,x0,y0,x1,y1,
                [&](uint8_t* dst,uint8_t r,uint8_t g,uint8_t b,float coverage){
                    if(lamps)coverage*=1.f-float(lamps[(dst-canvas_.data())+1])/255.f;
                    if(coverage>0.f)blend(dst,r,g,b,coverage);
                });
        } else if (surface_vinyl(layer)) {
            if (art.coverage[index]) draw_projected_layer(layer,raster.get(),*art.coverage[index],canvas_.data(),width_,height_,x0,y0,x1,y1,blend);
        } else if (layer.kind == "decal" || layer.kind == "text") {
            const RasterImage *decal_img = raster.get();
            if (!decal_img && (png_asset(layer.asset_key) || layer.asset_key == "embedded_png")) continue;

            const float rad = -layer.rot_deg * kDegToRad;
            const float cos_r = std::cos(rad);
            const float sin_r = std::sin(rad);
            const float inv_lw = 1.0f / std::max(1e-4f, layer.uv_w);
            const float inv_lh = 1.0f / std::max(1e-4f, layer.uv_h);

            const auto bounds = flat_bounds(layer, width_, height_);
            const int bx0 = std::max(x0, bounds.x0), by0 = std::max(y0, bounds.y0);
            const int bx1 = std::min(x1, bounds.x1), by1 = std::min(y1, bounds.y1);
            if (bx0 >= bx1 || by0 >= by1) continue;

            const uint8_t tr = rgba_r(layer.color_rgba);
            const uint8_t tg = rgba_g(layer.color_rgba);
            const uint8_t tb = rgba_b(layer.color_rgba);
            const float ta = (static_cast<float>(rgba_a(layer.color_rgba)) / 255.0f) * layer_op;

            for (int y = by0; y < by1; ++y) {
                const float v = static_cast<float>(y) * inv_h;
                const float dv = v - layer.uv_y;
                uint8_t *drow = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                for (int x = bx0; x < bx1; ++x) {
                    const float u = static_cast<float>(x) * inv_w;
                    const float du = u - layer.uv_x;
                    const float ly = (du * sin_r + dv * cos_r) * inv_lh;
                    float lx = (du * cos_r - dv * sin_r) * inv_lw - layer.skew*ly;
                    if (layer.flip_x) lx = -lx;
                    if (lx < -0.5f || lx > 0.5f || ly < -0.5f || ly > 0.5f) continue;

                    if (decal_img) {
                        const uint32_t sx = std::min(decal_img->width - 1,
                            static_cast<uint32_t>((lx + 0.5f) * static_cast<float>(decal_img->width - 1) + 0.5f));
                        const uint32_t sy = std::min(decal_img->height - 1,
                            static_cast<uint32_t>((ly + 0.5f) * static_cast<float>(decal_img->height - 1) + 0.5f));
                        const uint8_t *sp = decal_img->rgba.data() +
                            (static_cast<size_t>(sy) * decal_img->width + static_cast<size_t>(sx)) * 4u;
                        const float sa = (static_cast<float>(sp[3]) / 255.0f) * ta;
                        if (sa <= 1e-4f) continue;
                        const uint8_t mr = static_cast<uint8_t>((static_cast<uint32_t>(sp[0]) * tr) / 255u);
                        const uint8_t mg = static_cast<uint8_t>((static_cast<uint32_t>(sp[1]) * tg) / 255u);
                        const uint8_t mb = static_cast<uint8_t>((static_cast<uint32_t>(sp[2]) * tb) / 255u);
                        blend(drow + static_cast<size_t>(x) * 4u, mr, mg, mb, sa);
                    } else {
                        if (layer.kind == "text") {
                            const auto &style = layer.text_style;
                            auto *dst = drow + static_cast<size_t>(x) * 4u;
                            auto blend_color = [&](uint32_t rgba) {
                                blend(dst, rgba_r(rgba), rgba_g(rgba), rgba_b(rgba), rgba_a(rgba) / 255.f * layer_op);
                            };
                            if (rgba_a(style.background_rgba)) blend_color(style.background_rgba);
                            const float fill = stencil_coverage(layer.text, style, lx, ly);
                            if (fill > 0.f) {
                                blend_color(layer.color_rgba);
                            } else if (style.outline > 0.f && rgba_a(style.outline_rgba)) {
                                const float ox = std::min(.20f, style.outline * layer.uv_h / layer.uv_w);
                                const float oy = style.outline;
                                bool hit = false;
                                for (int sy = -1; sy <= 1 && !hit; ++sy) for (int sx = -1; sx <= 1; ++sx) {
                                    if ((sx || sy) && stencil_coverage(layer.text, style, lx + sx * ox, ly + sy * oy) > 0.f) { hit = true; break; }
                                }
                                if (hit) blend_color(style.outline_rgba);
                            }
                            continue;
                        }
                        const float cov = eval_procedural_shape(layer.asset_key, lx, ly);
                        if (cov <= 1e-4f) continue;
                        uint8_t c[4];
                        eval_finish_pixel(layer.pbr&&layer.finish!=FinishKind::Rust?FinishKind::Solid:layer.finish, layer.color_rgba, static_cast<uint32_t>(x), static_cast<uint32_t>(y), u, v, c);
                        blend(drow + static_cast<size_t>(x) * 4u, c[0], c[1], c[2], cov * ta);
                    }
                }
            }
        }
    }
}

// ============================================================================
// Cross-Platform 2026 Livery Store (<user_data_root>/liveries/)
// ============================================================================

std::string Studio::draft_id() const {
    return "_draft_slot_" + std::to_string(garage_slot_) + "_v" + std::to_string(vehicle_id_);
}

std::filesystem::path Studio::design_folder(const std::string &id) const {
    return host_path(user_data_root()) / "liveries" / host_path(car_stem_) / host_path(id);
}

bool Studio::has_draft() const {
    std::error_code ec;
    for (const auto &id : {draft_id(), autosave_id()})
        if (std::filesystem::exists(design_folder(id) / "design.json", ec) ||
            std::filesystem::exists(design_folder(".backup_" + id) / "design.json", ec)) return true;
    return false;
}

bool Studio::save_draft() {
    if (!open_ || edit_active_ || save_job_ || !write_design(draft_id(), false)) return false;
    discard_autosave();
    return true;
}

bool Studio::recover_draft() {
    if (!open_ || save_job_) return false;
    stop_autosave();
    const std::string previous = design_id_;
    // An automatic copy only outlives its session when that ended without a choice, so it is the newer one.
    for (const auto &id : {autosave_id(), draft_id()}) {
        std::error_code ec;
        const auto dir = design_folder(id);
        if (!std::filesystem::exists(dir, ec)) std::filesystem::rename(design_folder(".backup_" + id), dir, ec);
        if (ec || !load_design(car_stem_, id)) continue;
        design_id_ = previous;
        dirty_ = true;
        autosaved_serial_ = change_serial_;
        return true;
    }
    return false;
}

void Studio::autosave(uint64_t now_us, bool idle) {
    constexpr uint64_t every_us = 45'000'000;
    if (autosave_job_) {
        if (autosave_job_->worker.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return;
        (void)autosave_job_->worker.get();
        autosave_job_.reset();
    }
    if (!open_ || !dirty_ || change_serial_ == autosaved_serial_) { autosave_due_us_ = now_us + every_us; return; }
    if (now_us < autosave_due_us_ || !idle || edit_active_ || save_job_ || preview_override_active_ || source_read_only_) return;
    autosaved_serial_ = change_serial_;
    autosave_due_us_ = now_us + every_us;
    autosave_job_ = start_save(autosave_id(), title_);
}

void Studio::stop_autosave() {
    if (!autosave_job_) return;
    autosave_job_->cancel = true;
    autosave_job_->worker.wait();
    autosave_job_.reset();
    autosaved_serial_ = 0;
}

void Studio::discard_autosave() {
    stop_autosave();
    std::error_code ec;
    std::filesystem::remove_all(design_folder(autosave_id()), ec);
    std::filesystem::remove_all(design_folder(".backup_" + autosave_id()), ec);
    autosaved_serial_ = change_serial_;
}

bool Studio::keep_unsaved_work() {
    if (!open_) return true;
    if (save_job_) {
        save_job_->worker.wait();
        poll_save_apply();
    }
    if (edit_active_) cancel_edit();
    return !dirty_ || source_read_only_ || save_draft();
}

bool Studio::save_as(const std::string &name, bool apply) {
    if (!open_ || edit_active_ || save_job_ || source_read_only_ || name.empty() || name.size() > 128) return false;
    const auto previous_title = title_;
    title_ = name;
    const std::string id = revision_id();
    if (!write_design(id, apply)) {
        title_ = previous_title;
        return false;
    }
    if (!apply) {
        design_id_ = id;
        dirty_ = true;  // document durable, but not applied to the vehicle
    }
    return true;
}

bool Studio::save_current(std::string *out_design_id) {
    if (!open_ || edit_active_ || save_job_) return false;
    const std::string id = revision_id();
    if (!write_design(id, true)) return false;
    if (out_design_id) *out_design_id = id;
    return true;
}

bool Studio::begin_save_apply(const std::string &title) {
    if (!open_ || edit_active_ || save_job_ || title.size() > 128 || (!title.empty() && source_read_only_)) return false;
    if (preview_override_active_) { preview_override_active_ = false; composite_and_upload(); }
    save_job_ = start_save(revision_id(), title.empty() ? title_ : title);
    return true;
}

std::shared_ptr<Studio::SaveJob> Studio::start_save(const std::string &id, const std::string &title) {
    auto job = std::make_shared<SaveJob>();
    job->id = id; job->title = title;
    job->parts = part_state();
    // Capture only immutable save data. Worker never mutates the active editor or GPU.
    auto snapshot = std::shared_ptr<Studio>(new Studio(), [](Studio *studio) { delete studio; });
    snapshot->car_stem_ = car_stem_; snapshot->vehicle_id_ = vehicle_id_; snapshot->garage_slot_ = garage_slot_;
    snapshot->title_ = job->title; snapshot->width_ = width_; snapshot->height_ = height_;
    snapshot->canvas_ = canvas_; snapshot->material_canvas_=material_canvas_;
    snapshot->part_coats_ = part_coats_; snapshot->bumpers_ = bumpers_; snapshot->layers_ = layers_; snapshot->layer_rasters_ = layer_rasters_;
    snapshot->triangles_ = triangles_; snapshot->share_origin_json_ = share_origin_json_;
    snapshot->user_data_root_override_ = user_data_root(); snapshot->game_data_root_override_ = game_data_root();
    snapshot->save_worker_job_ = job;
    job->saving = snapshot;
    job->worker = std::async(std::launch::async, [studio=snapshot.get(), id=job->id]() {
        try { return studio->write_design(id, false); } catch (...) { return false; }
    });
    return job;
}

bool Studio::cancel_save_apply() {
    if (!save_job_) return false;
    save_job_->cancel = true;
    return true;
}

float Studio::save_progress() const { return save_job_ ? save_job_->step.load() / 5.f : 0.f; }

Studio::SaveState Studio::poll_save_apply() {
    auto job = save_job_;
    if (!job) return SaveState::Idle;
    if (job->worker.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return SaveState::Writing;
    const bool written = job->worker.get();
    save_job_.reset();
    const auto destination = host_path(user_data_root()) / "liveries" / host_path(car_stem_) / host_path(job->id);
    if (job->cancel || !written || !open_ || canvas_ != job->saving->canvas_ || part_state() != job->parts || edit_active_) {
        std::error_code ec;
        if (written) std::filesystem::remove_all(destination, ec);
        return job->cancel ? SaveState::Cancelled : SaveState::Failed;
    }
    if (!apply_saved_revision(job->id)) return SaveState::Failed;
    title_ = job->title;
    return SaveState::Saved;
}

bool Studio::write_design(const std::string &id, bool apply) {
    namespace fs = std::filesystem;
    if (!valid_design_id(id) || car_stem_.empty()) return false;
    if (preview_override_active_) {
        preview_override_active_ = false;
        composite_and_upload();
    }
    const std::string stem = car_stem_;
    const fs::path store_root = host_path(user_data_root()) / "liveries";
    const fs::path parent = store_root / host_path(stem);
    const fs::path destination = parent / host_path(id);
    const fs::path design_dir = parent / (".stage_" + revision_id());
    const fs::path backup = parent / (".backup_" + id);
    std::error_code ec;
    if (!apply && fs::exists(backup, ec)) {
        if (!fs::exists(destination, ec)) {
            fs::rename(backup, destination, ec);
            if (ec) return false;
        } else {
            fs::remove_all(backup, ec);
            if (ec) return false;
        }
    }
    fs::create_directories(design_dir, ec);
    if (ec) return false;
    struct StagingCleanup {
        fs::path path;
        ~StagingCleanup() { std::error_code ignored; fs::remove_all(path, ignored); }
    } cleanup{design_dir};

    // Every picture of the design is packed at once, a few at a time.
    struct Picture { fs::path path; uint32_t width, height; const uint8_t *rgba; };
    std::vector<Picture> pictures{{design_dir / "albedo.png", width_, height_, canvas_.data()}};
    if (!material_canvas_.empty()) pictures.push_back({design_dir / "material.png", width_, height_, material_canvas_.data()});
    for (size_t n = 0; n < bumpers_.size(); ++n)
        if (const auto &image = bumpers_[n]) pictures.push_back({design_dir / kBumperFiles[n], image->width, image->height, image->rgba.data()});

    // preview.png is a 512x256 thumbnail.
    const uint32_t pw = std::min(512u, width_);
    const uint32_t ph = std::min(256u, height_);
    const std::vector<uint8_t> preview = resample_rgba_bilinear(canvas_.data(), width_, height_, pw, ph);
    pictures.push_back({design_dir / "preview.png", pw, ph, preview.data()});
    if (save_worker_job_) { save_worker_job_->step=1; if(save_worker_job_->cancel)return false; }

    // Per-layer raster PNGs, so non-destructive edits reload losslessly.
    // Legacy external decals are migrated to embedded data; never persist private absolute paths.
    for (const auto &l : layers_) {
        if (save_worker_job_ && save_worker_job_->cancel) return false;
        if (l.kind == "paint" || l.kind == "stock" || l.kind == "import" || l.kind == "decal") {
            if (l.vinyl) continue;  // saved as outlines in design.json
            auto it = layer_rasters_.find(l.id);
            if (l.kind == "decal" && l.asset_key.size() >= 4 &&
                to_lower_ascii(l.asset_key.substr(l.asset_key.size() - 4)) == ".png" && it == layer_rasters_.end()) {
                auto decal = load_decal_png_cached(l.asset_key);
                if (!decal) return false;
                layer_rasters_[l.id] = decal;
                it = layer_rasters_.find(l.id);
            }
            if (it != layer_rasters_.end() && it->second && !it->second->rgba.empty()) {
                pictures.push_back({design_dir / ("layer_" + std::to_string(l.id) + ".png"), it->second->width, it->second->height, it->second->rgba.data()});
            }
        }
    }
    std::atomic<size_t> next{0};
    std::atomic<bool> failed{false};
    const auto pack = [&] {
        for (size_t n; !failed && (n = next++) < pictures.size();) {
            const auto &p = pictures[n];
            if ((save_worker_job_ && save_worker_job_->cancel) || !write_png_rgba(host_path_utf8(p.path), p.width, p.height, p.rgba)) failed = true;
        }
    };
    {
        std::vector<std::future<void>> helpers;
        const size_t threads = std::min<size_t>({pictures.size(), 4u, std::max(1u, std::thread::hardware_concurrency() / 2u)});
        for (size_t n = 1; n < threads; ++n) helpers.push_back(std::async(std::launch::async, pack));
        pack();
    }
    if (failed) return false;
    if (save_worker_job_) save_worker_job_->step=3;

    // design.json
    const auto* base = material_layer(layers_);
    const bool use_material = !material_canvas_.empty() || (base && base->pbr);
    const PaintMaterial material = base_material();
    std::ostringstream dj;
    dj << std::setprecision(std::numeric_limits<float>::max_digits10) << "{\n"
       << "  \"schema_version\": 2,\n"
       << "  \"car_stem\": " << json_escape(stem) << ",\n"
       << "  \"design_id\": " << json_escape(id) << ",\n"
       << "  \"title\": " << json_escape(title_) << ",\n"
       << "  \"vehicle_id\": " << vehicle_id_ << ",\n"
       << "  \"garage_slot\": " << garage_slot_ << ",\n"
       << "  \"width\": " << width_ << ",\n"
       << "  \"height\": " << height_ << ",\n"
       << "  \"canvas_sha256\": " << json_escape(canvas_sha256()) << ",\n"
       << "  \"layout_fingerprint\": " << json_escape(layout_fingerprint()) << ",\n"
       << "  \"pbr\": " << (use_material ? "true" : "false") << ",\n"
       << "  \"roughness\": " << material.roughness << ",\n"
       << "  \"metallic\": " << material.metallic << ",\n"
       << "  \"clearcoat\": " << material.clearcoat << ",\n"
       << "  \"paint_effect\": " << unsigned(material.effect) << ",\n"
       << part_coats_json(part_coats_);
    // Each vinyl once, however many layers wear it.
    std::vector<const ::vinyl::Art *> vinyls;
    for (const auto &l : layers_) if (l.vinyl && std::find(vinyls.begin(), vinyls.end(), l.vinyl.get()) == vinyls.end()) {
        dj << (vinyls.empty() ? "  \"vinyls\": [\n    " : ",\n    ") << '"' << ::vinyl::encode(*l.vinyl) << '"';
        vinyls.push_back(l.vinyl.get());
    }
    if (!vinyls.empty()) dj << "\n  ],\n";
    dj << "  \"layers\": [\n";
    for (size_t i = 0; i < layers_.size(); ++i) {
        const auto &l = layers_[i];
        dj << "    {\n"
           << "      \"id\": " << l.id << ",\n"
           << "      \"name\": " << json_escape(l.name) << ",\n"
           << "      \"kind\": " << json_escape(l.kind) << ",\n"
           << "      \"visible\": " << (l.visible ? "true" : "false") << ",\n"
           << "      \"color_rgba\": " << l.color_rgba << ",\n"
           << "      \"finish\": " << json_escape(finish_kind_name(l.finish)) << ",\n"
           << "      \"opacity\": " << l.opacity << ",\n"
           << "      \"uv_x\": " << l.uv_x << ",\n"
           << "      \"uv_y\": " << l.uv_y << ",\n"
           << "      \"uv_w\": " << l.uv_w << ",\n"
           << "      \"uv_h\": " << l.uv_h << ",\n"
           << "      \"rot_deg\": " << l.rot_deg << ",\n"
           << "      \"skew\": " << l.skew << ",\n"
           << "      \"projector_triangle\": " << l.projector_triangle << ",\n"
           << "      \"projector_depth\": " << l.projector_depth << ",\n"
           << "      \"projector_angle\": " << l.projector_angle << ",\n"
           << "      \"surface\": \"" << surface_name(l.surface) << "\",\n"
           << "      \"flip_x\": " << (l.flip_x ? "true" : "false") << ",\n"
           << "      \"locked\": " << (l.locked ? "true" : "false") << ",\n"
           << "      \"group_id\": " << l.group_id << ",\n"
           << "      \"group_name\": " << json_escape(l.group_name) << ",\n"
           << "      \"mirror_id\": " << l.mirror_id << ",\n"
           << "      \"mirror_readable\": " << (l.mirror_readable?"true":"false") << ",\n"
           << "      \"text\": " << json_escape(l.text) << ",\n"
           << "      \"text_face\": " << static_cast<uint32_t>(l.text_style.face) << ",\n"
           << "      \"text_align\": " << static_cast<uint32_t>(l.text_style.align) << ",\n"
           << "      \"text_tracking\": " << l.text_style.tracking << ",\n"
           << "      \"text_width\": " << l.text_style.width << ",\n"
           << "      \"text_outline\": " << l.text_style.outline << ",\n"
           << "      \"text_outline_rgba\": " << l.text_style.outline_rgba << ",\n"
           << "      \"text_background_rgba\": " << l.text_style.background_rgba << ",\n"
           << "      \"stock_tinted\": " << (l.stock_tinted ? "true" : "false") << ",\n"
           << "      \"keep_rust\": " << (l.keep_rust ? "true" : "false") << ",\n"
           << "      \"pbr\": " << (l.pbr ? "true" : "false") << ",\n"
           << "      \"roughness\": " << l.material.roughness << ",\n"
           << "      \"metallic\": " << l.material.metallic << ",\n"
           << "      \"clearcoat\": " << l.material.clearcoat << ",\n"
           << "      \"paint_effect\": " << unsigned(l.material.effect) << ",\n"
           << "      \"sheet\": " << (l.sheet ? "true" : "false") << ",\n";
        if (l.vinyl) {
            dj << "      \"vinyl\": " << std::find(vinyls.begin(), vinyls.end(), l.vinyl.get()) - vinyls.begin() << ",\n      \"vinyl_colors\": [";
            for (size_t n = 0; n < l.vinyl_colors.size(); ++n) dj << (n ? ", " : "") << l.vinyl_colors[n];
            dj << "],\n";
        }
        dj << "      \"asset_key\": " << json_escape(l.vinyl ? "vinyl" : (l.kind == "decal" || l.kind == "import") && layer_rasters_.contains(l.id) ? "embedded_png" : l.asset_key) << "\n"
           << "    }" << (i + 1 < layers_.size() ? "," : "") << "\n";
    }
    dj << "  ]\n}\n";
    if (!share_origin_json_.empty() && !write_text_file(design_dir / "share_origin.json", share_origin_json_)) return false;
    if (!write_text_file(design_dir / "design.json", dj.str())) {
        return false;
    }
    if (save_worker_job_) { save_worker_job_->step=4; if(save_worker_job_->cancel)return false; }

    // Publish immutable files before updating the applied binding. Pending drafts use an
    // independent directory and may be replaced with a recoverable backup.
    if (fs::exists(destination, ec)) {
        if (apply) return false;
        fs::rename(destination, backup, ec);
        if (ec) return false;
    }
    fs::rename(design_dir, destination, ec);
    if (ec) {
        if (fs::exists(backup)) {
            std::error_code restore_error;
            fs::rename(backup, destination, restore_error);
        }
        return false;
    }
    fs::remove_all(backup, ec);
    if (save_worker_job_) save_worker_job_->step=5;
    if (!apply) return true;

    return apply_saved_revision(id);
}

bool Studio::apply_saved_revision(const std::string &id) {
    namespace fs = std::filesystem;
    const fs::path store_root = host_path(user_data_root()) / "liveries";
    const std::string stem = car_stem_;
    std::error_code ec;

    // Update garage_bindings.json (preserving existing entries)
    const fs::path bindings_path = store_root / "garage_bindings.json";
    std::unordered_map<std::string, std::pair<std::string, std::string>> bindings_map;
    {
        std::string existing;
        JsonVal root;
        if (fs::exists(bindings_path, ec)) {
            if (!read_text_file(bindings_path, existing) || !parse_json(existing, root)) return false;
            if (const JsonVal *b = root.find("bindings"); b && b->type == JsonVal::Object) {
                for (const auto &[k, val] : b->obj) {
                    const std::string cs = val.find("car_stem") ? val.find("car_stem")->as_str() : "";
                    const std::string did = val.find("design_id") ? val.find("design_id")->as_str() : "";
                    if (!cs.empty() && !did.empty()) {
                        bindings_map[k] = {cs, did};
                    }
                }
            }
        }
    }
    const std::string bkey = std::to_string(vehicle_id_) + ":" + std::to_string(garage_slot_);
    bindings_map[bkey] = {stem, id};

    std::ostringstream bj;
    bj << "{\n  \"schema_version\": 1,\n  \"bindings\": {\n";
    size_t idx = 0;
    for (const auto &[k, val] : bindings_map) {
        bj << "    " << json_escape(k) << ": { \"car_stem\": " << json_escape(val.first)
           << ", \"design_id\": " << json_escape(val.second) << " }"
           << (++idx < bindings_map.size() ? "," : "") << "\n";
    }
    bj << "  }\n}\n";
    const fs::path binding_tmp = store_root / (".bindings_" + revision_id() + ".tmp");
    if (!write_text_file(binding_tmp, bj.str())) return false;
    fs::rename(binding_tmp, bindings_path, ec);
    if (ec) {
        std::error_code cleanup_error;
        fs::remove(binding_tmp, cleanup_error);
        return false;
    }
    design_id_ = id;
    dirty_ = false;
    remember_applied_preview();
    // A successful apply supersedes a saved recovery draft.
    discard_autosave();
    fs::remove_all(store_root / host_path(stem) / host_path(draft_id()), ec);
    fs::remove_all(store_root / host_path(stem) / (".backup_" + draft_id()), ec);
    return true;
}

bool Studio::delete_design(const std::string &car_stem, const std::string &design_id) {
    namespace fs = std::filesystem;
    const std::string stem = sanitize_stem(car_stem);
    if (stem.empty() || !valid_design_id(design_id)) return false;
    const fs::path store_root = host_path(user_data_root()) / "liveries";
    const fs::path target = store_root / host_path(stem) / host_path(design_id);
    std::error_code ec;
    if (!fs::exists(target, ec)) return false;
    fs::remove_all(target, ec);
    if (ec) return false;
    fs::remove_all(store_root / host_path(stem) / (".backup_" + design_id), ec);

    // Clean any garage_bindings.json entries pointing at the deleted design.
    const fs::path bindings_path = store_root / "garage_bindings.json";
    if (fs::exists(bindings_path, ec)) {
        std::string existing;
        JsonVal root;
        if (read_text_file(bindings_path, existing) && parse_json(existing, root)) {
            if (const JsonVal *b = root.find("bindings"); b && b->type == JsonVal::Object) {
                std::unordered_map<std::string, std::pair<std::string, std::string>> bindings_map;
                bool changed = false;
                for (const auto &[k, val] : b->obj) {
                    const std::string cs = val.find("car_stem") ? val.find("car_stem")->as_str() : "";
                    const std::string did = val.find("design_id") ? val.find("design_id")->as_str() : "";
                    if (cs == stem && did == design_id) {
                        changed = true;
                        continue;
                    }
                    if (!cs.empty() && !did.empty()) bindings_map[k] = {cs, did};
                }
                if (changed) {
                    std::ostringstream bj;
                    bj << "{\n  \"schema_version\": 1,\n  \"bindings\": {\n";
                    size_t idx = 0;
                    for (const auto &[k, val] : bindings_map) {
                        bj << "    " << json_escape(k) << ": { \"car_stem\": " << json_escape(val.first)
                           << ", \"design_id\": " << json_escape(val.second) << " }"
                           << (++idx < bindings_map.size() ? "," : "") << "\n";
                    }
                    bj << "  }\n}\n";
                    const fs::path binding_tmp = store_root / (".bindings_" + revision_id() + ".tmp");
                    if (write_text_file(binding_tmp, bj.str())) {
                        fs::rename(binding_tmp, bindings_path, ec);
                        if (ec) { std::error_code ignored; fs::remove(binding_tmp, ignored); }
                    }
                }
            }
        }
    }
    if (design_id_ == design_id && car_stem_ == stem) {
        design_id_.clear();
        dirty_ = true;
    }
    return true;
}

bool Studio::load_design(const std::string &car_stem, const std::string &design_id) {
    namespace fs = std::filesystem;
    const std::string stem = sanitize_stem(car_stem);
    if (!valid_design_id(design_id) || (open_ && stem != car_stem_)) return false;
    const fs::path design_dir = host_path(user_data_root()) / "liveries" / host_path(stem) / host_path(design_id);

    std::string txt;
    JsonVal root;
    if (!read_text_file(design_dir / "design.json", txt) || !parse_json(txt, root)) {
        return false;
    }

    auto bounded_uint = [](const JsonVal &obj, std::string_view name, uint32_t fallback, uint32_t max, uint32_t &value) {
        const auto *field = obj.find(name);
        if (!field) { value = fallback; return true; }
        const double n = field->as_num(-1.0);
        if (!std::isfinite(n) || n < 0 || n > max || std::floor(n) != n) return false;
        value = static_cast<uint32_t>(n);
        return true;
    };
    uint32_t w = 0, h = 0;
    if (!bounded_uint(root, "width", kDefaultWidth, 8192, w) ||
        !bounded_uint(root, "height", kDefaultHeight, 8192, h) || w == 0 || h == 0) return false;

    PartCoats coats;
    if (!read_part_coats(root, coats)) return false;
    std::string origin;
    bool read_only = false;
    if (fs::exists(design_dir / "share_origin.json")) {
        JsonVal origin_root;
        if (!read_text_file(design_dir / "share_origin.json", origin) || !parse_json(origin, origin_root)) return false;
        const JsonVal *permission = origin_root.find("permission");
        if (!permission) return false;
        const auto *layout = origin_root.find("vehicle_layout");
        if (layout && !layout->as_str().empty() && layout->as_str() != layout_fingerprint()) return false;
        read_only = permission->as_str() == "baked_only";
        if (!read_only && permission->as_str() != "editable_remix") return false;
    }
    std::vector<Layer> loaded_layers;
    std::unordered_map<uint32_t, std::shared_ptr<const RasterImage>> loaded_rasters;
    uint32_t loaded_next_id = 1;
    std::vector<std::shared_ptr<const ::vinyl::Art>> vinyls;
    if (const JsonVal *list = root.find("vinyls"); list && list->type == JsonVal::Array) for (const auto &text : list->arr) {
        ::vinyl::Art art;
        if (!::vinyl::decode(text.as_str(), art)) return false;
        vinyls.push_back(std::make_shared<const ::vinyl::Art>(std::move(art)));
    }

    if (const JsonVal *arr = root.find("layers"); arr && arr->type == JsonVal::Array) {
        for (const auto &item : arr->arr) {
            if (item.type != JsonVal::Object) continue;
            Layer l;
            if (!bounded_uint(item, "id", loaded_next_id, UINT32_MAX - 2, l.id)) return false;
            loaded_next_id = std::max(loaded_next_id, l.id + 1);
            l.name = item.find("name") ? item.find("name")->as_str("Layer") : "Layer";
            l.kind = item.find("kind") ? item.find("kind")->as_str("fill") : "fill";
            l.visible = item.find("visible") ? item.find("visible")->as_bool(true) : true;
            if (!bounded_uint(item, "color_rgba", 0xFFFFFFFFu, UINT32_MAX, l.color_rgba)) return false;
            l.finish = finish_kind_from_name(item.find("finish") ? item.find("finish")->as_str("Solid") : "Solid");
            l.opacity = static_cast<float>(item.find("opacity") ? item.find("opacity")->as_num(1.0) : 1.0);
            l.uv_x = static_cast<float>(item.find("uv_x") ? item.find("uv_x")->as_num(0.5) : 0.5);
            l.uv_y = static_cast<float>(item.find("uv_y") ? item.find("uv_y")->as_num(0.5) : 0.5);
            l.uv_w = static_cast<float>(item.find("uv_w") ? item.find("uv_w")->as_num(0.25) : 0.25);
            l.uv_h = static_cast<float>(item.find("uv_h") ? item.find("uv_h")->as_num(0.25) : 0.25);
            l.rot_deg = static_cast<float>(item.find("rot_deg") ? item.find("rot_deg")->as_num(0.0) : 0.0);
            l.skew = static_cast<float>(item.find("skew") ? item.find("skew")->as_num(0.0) : 0.0);
            l.projector_depth = static_cast<float>(item.find("projector_depth") ? item.find("projector_depth")->as_num(.25) : .25);
            l.projector_angle = static_cast<float>(item.find("projector_angle") ? item.find("projector_angle")->as_num(60) : 60);
            if (!bounded_uint(item,"projector_triangle",UINT32_MAX,UINT32_MAX,l.projector_triangle) ||
                !std::isfinite(l.skew)||std::abs(l.skew)>1.f||!std::isfinite(l.projector_depth)||l.projector_depth<.005f||l.projector_depth>1.f||
                !std::isfinite(l.projector_angle)||l.projector_angle<1.f||l.projector_angle>89.f) return false;
            if (const auto *surface = item.find("surface"); surface && !surface_from_name(surface->as_str(), l.surface)) return false;
            if (l.surface != PaintSurface::Body && l.projector_triangle == UINT32_MAX) return false;
            if(l.projector_triangle!=UINT32_MAX){
                const auto* layout=root.find("layout_fingerprint");projection::Frame projector_frame;
                if((l.kind!="decal"&&l.kind!="text")||!layout||layout->as_str().empty()||layout->as_str()!=layout_fingerprint()||
                   !projection::frame(triangles_,l.projector_triangle,l.uv_x,l.uv_y,projector_frame,true,l.surface))return false;
                // Preserve valid legacy layers even if they were anchored to a
                // different texture atlas. Composition skips that projection;
                // the player can select and reposition it on the actual body.
            }
            l.flip_x = item.find("flip_x") ? item.find("flip_x")->as_bool(false) : false;
            l.asset_key = item.find("asset_key") ? item.find("asset_key")->as_str() : "";
            if (!origin.empty() && l.kind == "decal" && (l.asset_key.find('/') != std::string::npos ||
                l.asset_key.find('\\') != std::string::npos || l.asset_key.find(':') != std::string::npos ||
                (l.asset_key.size() >= 4 && to_lower_ascii(l.asset_key.substr(l.asset_key.size() - 4)) == ".png"))) return false;
            l.sheet = item.find("sheet") && item.find("sheet")->as_bool(false);
            if (l.sheet && ((l.kind != "decal" && l.kind != "text") || l.projector_triangle != UINT32_MAX)) return false;
            if (l.asset_key == "vinyl") {
                uint32_t index = 0;
                const auto *colors = item.find("vinyl_colors");
                if (l.kind != "decal" || !bounded_uint(item, "vinyl", UINT32_MAX, UINT32_MAX, index) || index >= vinyls.size() ||
                    !colors || colors->type != JsonVal::Array || colors->arr.size() != vinyls[index]->parts) return false;
                l.vinyl = vinyls[index];
                for (const auto &value : colors->arr) {
                    const double n = value.as_num(-1);
                    if (!(n >= 0 && n <= UINT32_MAX) || std::floor(n) != n) return false;
                    l.vinyl_colors.push_back(uint32_t(n));
                }
            }
            l.locked = item.find("locked") && item.find("locked")->as_bool(false);
            if (!bounded_uint(item, "group_id", 0, UINT32_MAX - 2, l.group_id)) return false;
            l.group_name = item.find("group_name") ? item.find("group_name")->as_str() : "";
            if (!bounded_uint(item, "mirror_id", 0, UINT32_MAX - 2, l.mirror_id)) return false;
            l.mirror_readable=item.find("mirror_readable")?item.find("mirror_readable")->as_bool(false):l.kind=="text";
            l.text = item.find("text") ? item.find("text")->as_str() : "";
            if (l.kind == "text") {
                uint32_t face = 0, align = 1;
                if (!bounded_uint(item, "text_face", 0, 2, face) || !bounded_uint(item, "text_align", 1, 2, align) ||
                    !bounded_uint(item, "text_outline_rgba", 0x000000FFu, UINT32_MAX, l.text_style.outline_rgba) ||
                    !bounded_uint(item, "text_background_rgba", 0, UINT32_MAX, l.text_style.background_rgba)) return false;
                l.text_style.face = static_cast<TextFace>(face);
                l.text_style.align = static_cast<TextAlign>(align);
                if (auto *v = item.find("text_tracking")) l.text_style.tracking = static_cast<float>(v->as_num());
                if (auto *v = item.find("text_width")) l.text_style.width = static_cast<float>(v->as_num());
                if (auto *v = item.find("text_outline")) l.text_style.outline = static_cast<float>(v->as_num());
                if (!valid_text_style(l.text_style)) return false;
            }
            l.material = material_properties(l.finish);
            l.stock_tinted = item.find("stock_tinted") && item.find("stock_tinted")->as_bool(false);
            l.keep_rust = item.find("keep_rust") && item.find("keep_rust")->as_bool(false);
            l.pbr = item.find("pbr") && item.find("pbr")->as_bool(false);
            if (const auto *m = item.find("roughness")) l.material.roughness = clampf(static_cast<float>(m->as_num()), .05f, 1.0f);
            if (const auto *m = item.find("metallic")) l.material.metallic = clampf(static_cast<float>(m->as_num()), 0.f, 1.0f);
            if (const auto *m = item.find("clearcoat")) l.material.clearcoat = clampf(static_cast<float>(m->as_num()), 0.f, 1.0f);
            l.material.effect = read_paint_effect(item);
            loaded_next_id = std::max(loaded_next_id, l.group_id + 1);
            if (l.id == 0 || l.id == UINT32_MAX || l.group_id == UINT32_MAX ||
                std::any_of(loaded_layers.begin(), loaded_layers.end(), [&](const Layer &old) { return old.id == l.id; })) return false;
            if (!std::isfinite(l.opacity) || !std::isfinite(l.rot_deg) || !std::isfinite(l.uv_x) ||
                !std::isfinite(l.uv_y) || !std::isfinite(l.uv_w) || !std::isfinite(l.uv_h)) return false;
            if (l.kind == "text" && !valid_stencil_text(l.text)) return false;
            if (l.kind != "text" && l.kind != "decal" && l.kind != "fill" && l.kind != "paint" &&
                l.kind != "stock" && l.kind != "import") return false;
            if (l.uv_x < 0.f || l.uv_x > 1.f || l.uv_y < 0.f || l.uv_y > 1.f ||
                l.uv_w < 0.005f || l.uv_w > 2.f || l.uv_h < 0.005f || l.uv_h > 2.f ||
                l.opacity < 0.f || l.opacity > 1.f) return false;

            if (l.kind == "paint" || l.kind == "stock" || l.kind == "import" || (l.kind == "decal" && l.asset_key == "embedded_png")) {
                const fs::path lp = design_dir / ("layer_" + std::to_string(l.id) + ".png");
                uint32_t lw = 0, lh = 0;
                std::vector<uint8_t> lrgba;
                if (read_png_rgba(host_path_utf8(lp), lw, lh, lrgba)) {
                    auto img = std::make_shared<RasterImage>();
                    img->width = l.kind == "decal" ? lw : w;
                    img->height = l.kind == "decal" ? lh : h;
                    img->rgba = (lw == img->width && lh == img->height)
                                    ? std::move(lrgba)
                                    : resample_rgba_bilinear(lrgba.data(), lw, lh, img->width, img->height);
                    loaded_rasters[l.id] = std::move(img);
                } else {
                    return false;
                }
            }
            loaded_layers.push_back(std::move(l));
        }
    }

    // Fallback: if no layers or missing per-layer rasters, load flattened albedo.png.
    if (loaded_layers.empty()) {
        uint32_t aw = 0, ah = 0;
        std::vector<uint8_t> argba;
        if (!read_png_rgba(host_path_utf8(design_dir / "albedo.png"), aw, ah, argba)) {
            return false;
        }
        Layer imp;
        imp.id = loaded_next_id++;
        imp.name = "Saved Albedo";
        imp.kind = "import";
        imp.visible = true;
        imp.opacity = 1.0f;
        imp.pbr = root.find("pbr") && root.find("pbr")->as_bool(false);
        if (const auto *field = root.find("roughness")) imp.material.roughness = clampf(static_cast<float>(field->as_num()), .05f, 1.f);
        if (const auto *field = root.find("metallic")) imp.material.metallic = clampf(static_cast<float>(field->as_num()), 0.f, 1.f);
        if (const auto *field = root.find("clearcoat")) imp.material.clearcoat = clampf(static_cast<float>(field->as_num()), 0.f, 1.f);
        imp.material.effect = read_paint_effect(root);
        auto img = std::make_shared<RasterImage>();
        img->width = w;
        img->height = h;
        img->rgba = (aw == w && ah == h)
                        ? std::move(argba)
                        : resample_rgba_bilinear(argba.data(), aw, ah, w, h);
        loaded_rasters[imp.id] = std::move(img);
        loaded_layers.push_back(std::move(imp));
    }

    width_ = w;
    height_ = h;
    design_id_ = design_id;
    share_origin_json_ = std::move(origin);
    source_read_only_ = read_only;
    part_coats_ = coats;
    baked_bumpers_ = {};
    if (read_only) for (size_t n = 0; n < baked_bumpers_.size(); ++n) {
        RasterImage image;
        if (read_png_rgba(host_path_utf8(design_dir / kBumperFiles[n]), image.width, image.height, image.rgba))
            baked_bumpers_[n] = std::make_shared<RasterImage>(std::move(image));
    }
    baked_material_canvas_.clear();
    if(read_only) {
        uint32_t mw=0,mh=0;
        if(!read_png_rgba(host_path_utf8(design_dir/"material.png"),mw,mh,baked_material_canvas_) || mw!=w || mh!=h)
            baked_material_canvas_.clear();
    }
    title_ = root.find("title") ? root.find("title")->as_str("Untitled Design") : "Untitled Design";
    layers_ = std::move(loaded_layers);
    layer_rasters_ = std::move(loaded_rasters);
    next_layer_id_ = loaded_next_id;
    for (const auto &layer : layers_) if (layer.vinyl) layer_rasters_[layer.id] = vinyl_raster(layer);
    for (const auto &layer : layers_) {
        if (layer.kind == "fill" || layer.kind == "stock") {
            color_rgba_ = layer.color_rgba;
            active_finish_ = layer.finish;
            break;
        }
    }
    edit_active_ = edit_changed_ = false;
    edit_snapshot_ = {};
    stop_external_edit();
    reset_history();
    dirty_ = false;
    preview_override_active_ = false;
    composite_and_upload();
    return true;
}

bool Studio::export_png(const std::string &path_utf8, bool with_uv_wireframe) const {
    if (canvas_.empty() || width_ == 0 || height_ == 0) return false;
    if (!with_uv_wireframe || triangles_.empty()) {
        return write_png_rgba(path_utf8, width_, height_, canvas_.data());
    }

    std::vector<uint8_t> copy = canvas_;
    const uint32_t wire_col = make_rgba(255, 255, 255, 192);
    for (const auto &tri : triangles_) {
        if (!tri.paintable) continue;
        int px[3], py[3];
        for (int k = 0; k < 3; ++k) {
            px[k] = static_cast<int>(clampf(tri.uv[k][0], 0.0f, 1.0f) * static_cast<float>(width_ - 1) + 0.5f);
            py[k] = static_cast<int>(clampf(tri.uv[k][1], 0.0f, 1.0f) * static_cast<float>(height_ - 1) + 0.5f);
        }
        draw_line_rgba(copy, width_, height_, px[0], py[0], px[1], py[1], wire_col);
        draw_line_rgba(copy, width_, height_, px[1], py[1], px[2], py[2], wire_col);
        draw_line_rgba(copy, width_, height_, px[2], py[2], px[0], py[0], wire_col);
    }
    return write_png_rgba(path_utf8, width_, height_, copy.data());
}

bool Studio::import_png(const std::string &path_utf8, const std::string &part) {
    if (source_read_only_ || save_job_) return false;
    uint32_t iw = 0, ih = 0;
    std::vector<uint8_t> rgba;
    if (!read_png_rgba(path_utf8, iw, ih, rgba)) return false;

    auto img = std::make_shared<RasterImage>();
    img->width = width_;
    img->height = height_;
    img->rgba = (iw == width_ && ih == height_)
                    ? std::move(rgba)
                    : resample_rgba_bilinear(rgba.data(), iw, ih, width_, height_);
    if (!part.empty()) {
        auto mask = make_part_raster(part, 0xFFFFFFFFu);
        if (!mask) return false;
        for (size_t i=3;i<img->rgba.size();i+=4)
            img->rgba[i] = static_cast<uint8_t>(unsigned(img->rgba[i])*mask->rgba[i]/255u);
    }
    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;

    Layer layer;
    layer.id = next_layer_id_++;
    layer.name = part.empty()?"Imported PNG":"Imported PNG: "+part;
    layer.kind = "import";
    layer.visible = true;
    layer.opacity = 1.0f;
    layer.asset_key = "embedded_png";

    layer_rasters_[layer.id] = std::move(img);
    layers_.push_back(std::move(layer));
    composite_and_upload();
    return true;
}

bool Studio::import_baked_png(const std::string &path_utf8) {
    if (source_read_only_ || !begin_edit()) return false;
    if (!import_png(path_utf8)) {
        cancel_edit();
        return false;
    }
    const Layer imported = layers_.back();
    auto raster = layer_rasters_.at(imported.id);
    layers_ = {imported};
    layer_rasters_.clear();
    layer_rasters_[imported.id] = std::move(raster);
    composite_and_upload();
    return commit_edit();
}

bool Studio::export_uv_template(const std::string &directory_utf8) const {
    if (canvas_.empty() || preview_override_active_ || edit_active_) return false;
    const auto destination = host_path(directory_utf8);
    std::error_code ec;
    if(std::filesystem::exists(destination,ec)||ec)return false;
    const auto dir = destination.parent_path() / (".uv_stage_"+revision_id());
    std::filesystem::create_directories(dir, ec);
    if (ec) return false;
    struct TemplateCleanup {
        std::filesystem::path path;
        ~TemplateCleanup(){std::error_code ignored;std::filesystem::remove_all(path,ignored);}
    } cleanup{dir};
    if (!write_png_rgba(host_path_utf8(dir / "paint.png"), width_, height_, canvas_.data())) return false;
    std::vector<uint8_t> guide(static_cast<size_t>(width_) * height_ * 4, 0);
    for (const auto &tri : triangles_) {
        if (!tri.paintable) continue;
        int px[3], py[3];
        for (int k = 0; k < 3; ++k) {
            px[k] = static_cast<int>(clampf(tri.uv[k][0], 0.0f, 1.0f) * static_cast<float>(width_ - 1) + 0.5f);
            py[k] = static_cast<int>(clampf(tri.uv[k][1], 0.0f, 1.0f) * static_cast<float>(height_ - 1) + 0.5f);
        }
        for (int k = 0; k < 3; ++k) {
            const int next = (k + 1) % 3;
            draw_line_rgba(guide, width_, height_, px[k], py[k], px[next], py[next], 0xFFFFFFFFu);
        }
    }
    if (!write_png_rgba(host_path_utf8(dir / "uv-guide.png"), width_, height_, guide.data())) return false;
    const auto material = base_material();
    const auto solid_channel = [&](const char *filename, float value,unsigned channel) {
        const uint8_t v=static_cast<uint8_t>(std::lround(std::clamp(value,0.f,1.f)*255.f));
        for(size_t at=0;at<guide.size();at+=4){const uint8_t pixel=material_canvas_.size()==guide.size()?material_canvas_[at+channel]:v;guide[at]=guide[at+1]=guide[at+2]=pixel;guide[at+3]=255;}
        return write_png_rgba(host_path_utf8(dir / filename),width_,height_,guide.data());
    };
    if(!solid_channel("roughness.png",material.roughness,0)||!solid_channel("metallic.png",material.metallic,1)||
       !solid_channel("clearcoat.png",material.clearcoat,2))return false;
    // Numbered filenames avoid filesystem collisions and preserve exact mesh part names in metadata.
    auto all = make_part_raster({},0xFFFFFFFFu);
    if(all&&!write_png_rgba(host_path_utf8(dir / "panel-mask.png"),width_,height_,all->rgba.data()))return false;
    std::ostringstream meta;
    meta << "{\n  \"car_stem\": " << json_escape(car_stem_)
         << ",\n  \"width\": " << width_ << ",\n  \"height\": " << height_
         << ",\n  \"uv_origin\": \"top_left\""
         << ",\n  \"layout_fingerprint\": " << json_escape(layout_fingerprint())
         << ",\n  \"material_channels\": \"authored per-pixel finish, grayscale linear\""
         << ",\n  \"paint_effect\": " << unsigned(material.effect)
         << ",\n  \"panel_masks\": [";
    const auto parts=paintable_parts();
    for(size_t i=0;i<parts.size();++i){
        if(i)meta<<',';
        auto mask=make_part_raster(parts[i],0xFFFFFFFFu);
        meta<<"\n    {\"part\": "<<json_escape(parts[i])<<", \"file\": ";
        if(!mask){meta<<"null, \"reason\": \"shared or unavailable UV coverage\"}";continue;}
        const std::string name="panel-"+std::to_string(i+1)+".png";
        if(!write_png_rgba(host_path_utf8(dir / name),width_,height_,mask->rgba.data()))return false;
        meta<<json_escape(name)<<'}';
    }
    meta << "\n  ]\n}\n";
    if(!write_text_file(dir / "template.json", meta.str()))return false;
    std::filesystem::rename(dir,destination,ec);
    return !ec;
}

bool Studio::start_external_edit(uint32_t layer_id, const std::string &path_utf8) {
    if (source_read_only_ || edit_active_ || !open_) return false;
    Layer *layer = find_layer(layer_id);
    const auto it = layer_rasters_.find(layer_id);
    if (!layer || layer->locked || layer->asset_key.starts_with(kWearPrefix) || it == layer_rasters_.end() || !it->second) return false;
    const auto &raster = *it->second;
    if (!write_png_rgba(path_utf8, raster.width, raster.height, raster.rgba.data())) return false;
    external_layer_id_ = layer_id;
    external_path_ = path_utf8;
    external_hash_ = sha256_hex(raster.rgba.data(), raster.rgba.size());
    external_base_ = it->second;
    std::error_code ec;
    const auto path = host_path(path_utf8);
    external_observed_time_ = std::filesystem::last_write_time(path, ec).time_since_epoch().count();
    external_observed_size_ = std::filesystem::file_size(path, ec);
    external_stamp_seen_ = external_stamp_validated_ = !ec;
    external_candidate_changed_ = false;
    return true;
}

bool Studio::external_edit_changed() const {
    if (external_path_.empty()) return false;
    std::error_code ec;
    const auto path = host_path(external_path_);
    const int64_t time = std::filesystem::last_write_time(path, ec).time_since_epoch().count();
    if (ec) return false;
    const uintmax_t size = std::filesystem::file_size(path, ec);
    if (ec) return false;
    if (!external_stamp_seen_ || time != external_observed_time_ || size != external_observed_size_) {
        // Observe identical file metadata twice before decoding a save. This handles
        // editors that replace or write the working copy over multiple passes.
        external_observed_time_ = time;
        external_observed_size_ = size;
        external_stamp_seen_ = true;
        external_stamp_validated_ = external_candidate_changed_ = false;
        return false;
    }
    if (external_stamp_validated_) return external_candidate_changed_;
    uint32_t w = 0, h = 0;
    std::vector<uint8_t> pixels;
    if (!read_png_rgba(external_path_, w, h, pixels)) return false;
    if (std::filesystem::last_write_time(path, ec).time_since_epoch().count() != time || ec ||
        std::filesystem::file_size(path, ec) != size || ec) return false;
    external_stamp_validated_ = true;
    external_candidate_changed_ = sha256_hex(pixels.data(), pixels.size()) != external_hash_;
    return external_candidate_changed_;
}

bool Studio::external_edit_conflicts() const {
    const auto it = layer_rasters_.find(external_layer_id_);
    return !external_path_.empty() && (it == layer_rasters_.end() || it->second != external_base_);
}

bool Studio::external_current_preview(uint32_t &width,uint32_t &height,std::vector<uint8_t>& rgba) const {
    const auto it=layer_rasters_.find(external_layer_id_);
    if(external_path_.empty()||it==layer_rasters_.end()||!it->second)return false;
    const auto &r=*it->second;
    width=std::max(1u,std::min(320u,r.width));height=std::max(1u,std::min(320u,r.height*width/r.width));
    rgba=resample_rgba_bilinear(r.rgba.data(),r.width,r.height,width,height);
    return true;
}

bool Studio::accept_external_edit(bool overwrite_conflict) {
    if (external_path_.empty() || source_read_only_ || edit_active_ || !external_edit_changed()) return false;
    Layer *layer = find_layer(external_layer_id_);
    auto it = layer_rasters_.find(external_layer_id_);
    // Never silently overwrite a layer independently edited while the external copy was open.
    if (!layer || layer->locked || it == layer_rasters_.end() || (!overwrite_conflict && it->second != external_base_)) return false;
    uint32_t w = 0, h = 0;
    std::vector<uint8_t> pixels;
    if (!read_png_rgba(external_path_, w, h, pixels) || w != it->second->width || h != it->second->height) return false;
    const auto hash = sha256_hex(pixels.data(), pixels.size());
    if (hash == external_hash_) return false;
    push_undo_snapshot();
    auto replacement = std::make_shared<RasterImage>();
    replacement->width = w;
    replacement->height = h;
    replacement->rgba = std::move(pixels);
    it->second = replacement;
    external_base_ = std::move(replacement);
    external_hash_ = hash;
    external_candidate_changed_ = false;
    dirty_ = true;
    composite_and_upload();
    return true;
}

void Studio::stop_external_edit() {
    external_path_.clear();
    external_hash_.clear();
    external_layer_id_ = 0;
    external_base_.reset();
    external_stamp_seen_ = external_stamp_validated_ = external_candidate_changed_ = false;
}

std::string Studio::network_layout(const std::string& car_stem) const {
    Studio probe;
    probe.set_game_data_root(game_data_root());
    return probe.load_car_mesh_from_archive(car_stem) ? probe.layout_fingerprint() : std::string{};
}

bool Studio::read_network_appearance(uint32_t vehicle_id, int slot, const std::string& car_stem,
                                     std::string& layout, std::vector<uint8_t>& pixels, size_t budget,
                                     uint32_t& width, uint32_t& height, uint32_t& source_width, uint32_t& source_height) const {
    layout.clear(); pixels.clear(); width=height=source_width=source_height=0;
    const auto root_path = host_path(user_data_root()) / "liveries";
    std::string text; JsonVal root;
    if (!read_text_file(root_path / "garage_bindings.json", text) || !parse_json(text, root)) return false;
    const auto* bindings = root.find("bindings");
    if (!bindings) return false;
    const auto* entry = find_binding(*bindings, vehicle_id, slot);
    if (!entry || !entry->find("car_stem") || !entry->find("design_id")) return false;
    const auto stem = entry->find("car_stem")->as_str();
    const auto id = entry->find("design_id")->as_str();
    if (stem != sanitize_stem(car_stem) || !valid_design_id(id)) return false;
    const auto path = root_path / host_path(stem) / host_path(id);
    JsonVal design;
    if (!read_text_file(path / "design.json", text) || !parse_json(text, design)) return false;
    const auto* fingerprint = design.find("layout_fingerprint");
    if (!fingerprint) return false;
    layout = fingerprint->as_str();
    if (layout.size() != 64 || layout.find_first_not_of("0123456789abcdef") != layout.npos) return false;
    uint32_t w=0,h=0; std::vector<uint8_t> rgba;
    // Decode only the durable baked artwork, never the editable source layers.
    if (!read_png_rgba(host_path_utf8(path / "albedo.png"), w,h,rgba)) return false;
    std::vector<uint8_t> material_map;uint32_t mw=0,mh=0;
    if(!read_png_rgba(host_path_utf8(path / "material.png"),mw,mh,material_map)||mw!=w||mh!=h)material_map.clear();
    source_width=w; source_height=h;
    auto material = [&](const char* key,float fallback) -> uint8_t {
        const auto* field = design.find(key);
        const float n = field ? static_cast<float>(field->as_num(fallback)) : fallback;
        return static_cast<uint8_t>(std::lround(std::clamp(std::isfinite(n) ? n : fallback,0.f,1.f)*255.f));
    };
    const bool enabled = design.find("pbr") && design.find("pbr")->as_bool(false);
    const paint_network_raster::Pixel channels{static_cast<uint8_t>(enabled ? 1 + read_paint_effect(design) : 0),
            material("roughness",.28f),material("metallic",0.f),material("clearcoat",.65f)};
    budget=std::min(budget,paint_network_raster::direct_budget);
    const PartImages saved = saved_part_images(path, design);
    uint32_t shrink = 0;
    for (width=w,height=h;;width=std::max(1u,width/2),height=std::max(1u,height/2),++shrink) {
        paint_network_raster::Parts parts;
        parts.rims = saved.rims;
        parts.rim_rgb = {rgba_r(saved.rims_rgba), rgba_g(saved.rims_rgba), rgba_b(saved.rims_rgba)};
        parts.interior = saved.interior;
        parts.interior_rgb = {rgba_r(saved.interior_rgba), rgba_g(saved.interior_rgba), rgba_b(saved.interior_rgba)};
        for (size_t n = 0; n < 2; ++n) {
            const auto &from = saved.bumpers[n];
            if (from.rgba.empty()) continue;
            auto &to = parts.bumpers[n];
            to.width = std::max(1u, from.width >> shrink); to.height = std::max(1u, from.height >> shrink);
            while (!paint_network_raster::part_size_valid(to.width, to.height)) { to.width = std::max(1u, to.width / 2); to.height = std::max(1u, to.height / 2); }
            to.rgba = resample_rgba_bilinear(from.rgba.data(), from.width, from.height, to.width, to.height);
            const auto byte = [](float v) { return static_cast<uint8_t>(std::lround(clampf(v, 0.f, 1.f) * 255.f)); };
            to.material = {static_cast<uint8_t>(from.pbr ? 1 + from.material.effect : 0), byte(from.material.roughness), byte(from.material.metallic), byte(from.material.clearcoat)};
        }
        const auto pack = [&](std::vector<uint8_t> body) { return paint_network_raster::encode_parts(body, parts, budget, pixels); };
        if (width==w&&height==h) {
            if (paint_network_raster::encode_maps(rgba,material_map,width,height,channels,budget,pixels) && pack(std::move(pixels))) return true;
        } else {
            const auto projection=resample_rgba_bilinear(rgba.data(),w,h,width,height);
            const auto map_projection=material_map.empty()?std::vector<uint8_t>{}:resample_rgba_bilinear(material_map.data(),w,h,width,height);
            if (paint_network_raster::encode_maps(projection,map_projection,width,height,channels,budget,pixels) && pack(std::move(pixels))) return true;
        }
        if (width==1&&height==1) break;
    }
    width=height=source_width=source_height=0;
    return false;
}

namespace {
// The folder of the design applied to this car in this seat's garage, empty when it wears stock paint.
std::filesystem::path bound_design_folder(const std::string &user_root, uint32_t vehicle_id, int garage_slot,
                                          const std::string &car_stem, std::string &stem, std::string &did) {
    const std::filesystem::path store_root = host_path(user_root) / "liveries";
    std::string txt;
    JsonVal root;
    if (!read_text_file(store_root / "garage_bindings.json", txt) || !parse_json(txt, root)) return {};
    const JsonVal *bindings = root.find("bindings");
    if (!bindings || bindings->type != JsonVal::Object) return {};
    const JsonVal *entry = find_binding(*bindings, vehicle_id, garage_slot);
    if (!entry) return {};
    stem = sanitize_stem(entry->find("car_stem") ? entry->find("car_stem")->as_str(car_stem) : car_stem);
    did = entry->find("design_id") ? entry->find("design_id")->as_str() : "";
    if (!valid_design_id(did)) return {};
    return store_root / host_path(stem) / host_path(did);
}
}  // namespace

std::vector<Studio::CareerCar> Studio::career_cars(const std::string &user_root) {
    std::vector<CareerCar> cars;
    std::string text;
    JsonVal root;
    if (!read_text_file(host_path(user_root) / "liveries" / "garage_bindings.json", text) || !parse_json(text, root)) return cars;
    const auto *bindings = root.find("bindings");
    if (!bindings || bindings->type != JsonVal::Object) return cars;
    for (int garage = 0; garage < 16; ++garage)
        for (uint32_t car = 0; car < kCareerCars; ++car) {
            const auto *entry = bindings->find(std::to_string(car) + ":" + std::to_string(garage));
            const uint32_t vehicle = kCareerCarBase + car;
            if (entry && entry->find("car_stem") && std::none_of(cars.begin(), cars.end(), [&](const auto &c) { return c.vehicle == vehicle; }))
                cars.push_back({vehicle, garage, entry->find("car_stem")->as_str()});
        }
    return cars;
}

bool Studio::saved_appearance(const std::string &user_root, const std::string &game_root, uint32_t vehicle_id, int garage_slot,
                              const std::string &car_stem, SavedAppearance &out) {
    out = {};
    std::string stem, did, text;
    const auto folder = bound_design_folder(user_root, vehicle_id, garage_slot, car_stem, stem, did);
    if (folder.empty() || !read_png_rgba(host_path_utf8(folder / "albedo.png"), out.body.width, out.body.height, out.body.rgba)) return false;
    JsonVal design;
    if (!read_text_file(folder / "design.json", text) || !parse_json(text, design)) return true;
    out.body.pbr = design.find("pbr") && design.find("pbr")->as_bool(false);
    auto &m = out.body.material;
    if (const auto *field = design.find("roughness")) m.roughness = static_cast<float>(field->as_num());
    if (const auto *field = design.find("metallic")) m.metallic = static_cast<float>(field->as_num());
    if (const auto *field = design.find("clearcoat")) m.clearcoat = static_cast<float>(field->as_num());
    m.effect = read_paint_effect(design);
    if (uint32_t w = 0, h = 0; !read_png_rgba(host_path_utf8(folder / "material.png"), w, h, out.body.finish) || w != out.body.width || h != out.body.height) out.body.finish.clear();
    auto parts = saved_part_images(folder, design);
    out.bumpers = std::move(parts.bumpers);
    if (parts.rims)
        for (size_t n = 0; n < out.rims.size(); ++n) out.rims[n] = tinted_part(n, false, parts.rims_rgba, game_root);
    if (parts.interior)
        for (size_t n = 0; n < out.interior.size(); ++n) out.interior[n] = tinted_part(n, true, parts.interior_rgba, game_root);
    return true;
}

bool Studio::sent_appearance(const std::vector<uint8_t> &bytes, uint32_t width, uint32_t height, const std::string &game_root, SavedAppearance &out) {
    out = {};
    paint_network_raster::Parts sent;
    if (!paint_network_raster::decode(bytes, width, height, &out.body.rgba, &out.body.finish, &sent)) { out = {}; return false; }
    out.body.width = width, out.body.height = height, out.body.pbr = bytes[0] != 0;
    out.body.material = {bytes[1] / 255.f, bytes[2] / 255.f, bytes[3] / 255.f, static_cast<uint8_t>(bytes[0] ? bytes[0] - 1 : 0)};
    auto parts = network_part_images(std::move(sent));
    out.bumpers = std::move(parts.bumpers);
    if (parts.rims)
        for (size_t n = 0; n < out.rims.size(); ++n) out.rims[n] = tinted_part(n, false, parts.rims_rgba, game_root);
    if (parts.interior)
        for (size_t n = 0; n < out.interior.size(); ++n) out.interior[n] = tinted_part(n, true, parts.interior_rgba, game_root);
    return true;
}

Studio::SavedAppearance Studio::look(uint32_t widest) const {
    SavedAppearance out;
    const auto shrunk = [&](uint32_t w, uint32_t h, const std::vector<uint8_t> &rgba, const PaintMaterial &material, const std::vector<uint8_t> &finish = {}) {
        PartImage image;
        if (rgba.size() != size_t(w) * h * 4) return image;
        uint32_t step = 1;
        while (w / step > widest) step *= 2;
        image.width = w / step, image.height = std::max(1u, h / step);
        image.pbr = true;
        image.material = material;
        const auto smaller = [&](const std::vector<uint8_t> &from, std::vector<uint8_t> &to) {
            if (step == 1) { to = from; return; }
            to.resize(size_t(image.width) * image.height * 4);
            for (uint32_t y = 0; y < image.height; ++y)
                for (uint32_t x = 0; x < image.width; ++x) std::memcpy(&to[(size_t(y) * image.width + x) * 4], &from[(size_t(y) * step * w + size_t(x) * step) * 4], 4);
        };
        smaller(rgba, image.rgba);
        if (finish.size() == rgba.size()) smaller(finish, image.finish);
        return image;
    };
    if (applied_comparison_) out.body = shrunk(applied_preview_width_, applied_preview_height_, applied_preview_rgba_, applied_preview_material_);
    else out.body = shrunk(width_, height_, canvas_, preview_material(), material_canvas_);
    const auto coats = shown_coats();
    for (size_t n = 0; n < 2; ++n)
        if (const auto &image = bumpers_[n]) {
            const auto &coat = coats[static_cast<CarPart>(n)];
            out.bumpers[n] = shrunk(image->width, image->height, image->rgba, coat.painted ? coat.material : PaintMaterial{});
        }
    if (part_coats_.rims.painted)
        for (size_t n = 0; n < out.rims.size(); ++n) out.rims[n] = tinted_part(n, false, part_coats_.rims.rgba, game_data_root());
    if (part_coats_.interior.painted)
        for (size_t n = 0; n < out.interior.size(); ++n) out.interior[n] = tinted_part(n, true, part_coats_.interior.rgba, game_data_root());
    return out;
}

uint64_t Studio::upload_saved_livery_for_car(uint32_t vehicle_id, int garage_slot, const std::string &car_stem) {
    namespace fs = std::filesystem;
    std::string stem, did;
    const fs::path folder = bound_design_folder(user_data_root(), vehicle_id, garage_slot, car_stem, stem, did);
    if (folder.empty()) return 0;

    const fs::path albedo_path = folder / "albedo.png";
    uint32_t w = 0, h = 0;
    std::vector<uint8_t> rgba;
    if (!read_png_rgba(host_path_utf8(albedo_path), w, h, rgba)) {
        return 0;
    }

    const uint32_t lid = fnv1a_32(stem + "#" + std::to_string(vehicle_id) + "#" + std::to_string(garage_slot) + "#" + did);
    native::upload_livery_texture(lid, w, h, rgba.data());
    std::string design_text;
    JsonVal design;
    bool pbr = false;
    PaintMaterial material;
    if (read_text_file(albedo_path.parent_path() / "design.json", design_text) && parse_json(design_text, design)) {
        pbr = design.find("pbr") && design.find("pbr")->as_bool(false);
        if (const auto *field = design.find("roughness")) material.roughness = static_cast<float>(field->as_num());
        if (const auto *field = design.find("metallic")) material.metallic = static_cast<float>(field->as_num());
        if (const auto *field = design.find("clearcoat")) material.clearcoat = static_cast<float>(field->as_num());
        material.effect = read_paint_effect(design);
    }
    publish_part_liveries(lid, saved_part_images(albedo_path.parent_path(), design), game_data_root());
    native::set_livery_material(lid, pbr, material.roughness, material.metallic, material.clearcoat, material.effect);
    std::vector<uint8_t> map;uint32_t mw=0,mh=0;
    if(read_png_rgba(host_path_utf8(albedo_path.parent_path()/"material.png"),mw,mh,map)&&mw==w&&mh==h)
        native::upload_livery_material_map(lid,mw,mh,map.data());
    else native::upload_livery_material_map(lid,0,0,nullptr);
    return lid;
}

bool Studio::bind_saved_livery_for_car(uint32_t vehicle_id, int garage_slot,
                                       const std::string &car_stem, uint32_t model_handle) {
    if (model_handle == UINT32_MAX) return false;
    const uint64_t lid = upload_saved_livery_for_car(vehicle_id, garage_slot, car_stem);
    if (!lid) return false;
    native::bind_model_livery(model_handle, lid);
    return true;
}

// ============================================================================
// Audit JSON & UI Mutators
// ============================================================================

void Studio::update_sha256_cache() const {
    if (!sha256_dirty_) return;
    cached_sha256_ = sha256_hex(canvas_.data(), canvas_.size());
    sha256_dirty_ = false;
}

std::string Studio::canvas_sha256() const {
    update_sha256_cache();
    return cached_sha256_;
}

std::string Studio::layout_fingerprint() const {
    if (triangles_.empty()) return {};
    // Versioned deterministic byte format, independent of host endian and struct padding.
    // Keep the original geometry and order, including detail surfaces, so the
    // paint-domain correction does not invalidate layouts or saved anchor IDs.
    std::vector<uint8_t> bytes;
    auto add_u32 = [&](uint32_t n) {
        for (unsigned shift = 0; shift < 32; shift += 8) bytes.push_back(static_cast<uint8_t>(n >> shift));
    };
    add_u32(1);
    add_u32(static_cast<uint32_t>(triangles_.size()));
    for (const auto &triangle : triangles_) {
        add_u32(static_cast<uint32_t>(triangle.part_name.size()));
        bytes.insert(bytes.end(), triangle.part_name.begin(), triangle.part_name.end());
        for (int vertex = 0; vertex < 3; ++vertex) {
            for (float value : triangle.v[vertex]) add_u32(std::bit_cast<uint32_t>(value == 0.f ? 0.f : value));
            for (float value : triangle.uv[vertex]) add_u32(std::bit_cast<uint32_t>(value == 0.f ? 0.f : value));
        }
    }
    return sha256_hex(bytes.data(), bytes.size());
}

std::string Studio::audit_json() const {
    update_sha256_cache();
    std::ostringstream os;
    os << std::fixed << std::setprecision(4);
    os << "{"
       << "\"car_id\":" << vehicle_id_ << ","
       << "\"car_stem\":" << json_escape(car_stem_) << ","
       << "\"garage_slot\":" << garage_slot_ << ","
       << "\"resolution\":\"" << width_ << "x" << height_ << "\","
       << "\"active_tool\":" << json_escape(tool_kind_name(active_tool_)) << ","
       << "\"color_rgba\":" << color_rgba_ << ","
       << "\"brush_size_px\":" << brush_size_px_ << ","
       << "\"brush_hardness\":" << brush_hardness_ << ","
       << "\"brush_opacity\":" << brush_opacity_ << ","
       << "\"symmetry\":" << (symmetry_ ? "true" : "false") << ","
       << "\"camera_preset\":" << json_escape(camera_preset_name(active_preset_)) << ","
       << "\"camera_yaw\":" << cam_yaw_ << ","
       << "\"camera_pitch\":" << cam_pitch_ << ","
       << "\"camera_dist\":" << cam_dist_ << ","
       << "\"pointer_x\":" << pointer_x_ << ","
       << "\"pointer_y\":" << pointer_y_ << ","
       << "\"raycast_hit\":" << (last_hit_.hit ? "true" : "false") << ","
       << "\"hit_uv\":[" << last_hit_.uv[0] << "," << last_hit_.uv[1] << "],"
       << "\"hit_part\":" << json_escape(last_hit_.part_name) << ","
       << "\"layer_count\":" << layers_.size() << ","
       << "\"layers\":[";
    for (size_t i = 0; i < layers_.size(); ++i) {
        const auto &l = layers_[i];
        os << "{"
           << "\"id\":" << l.id << ","
           << "\"name\":" << json_escape(l.name) << ","
           << "\"kind\":" << json_escape(l.kind) << ","
           << "\"visible\":" << (l.visible ? "true" : "false") << ","
           << "\"color_rgba\":" << l.color_rgba << ","
           << "\"finish\":" << json_escape(finish_kind_name(l.finish)) << ","
           << "\"opacity\":" << l.opacity << ","
           << "\"uv_x\":" << l.uv_x << ","
           << "\"uv_y\":" << l.uv_y << ","
           << "\"uv_w\":" << l.uv_w << ","
           << "\"uv_h\":" << l.uv_h << ","
           << "\"rot_deg\":" << l.rot_deg << ","
           << "\"skew\":" << l.skew << ","
           << "\"projector_triangle\":" << l.projector_triangle << ","
           << "\"projector_depth\":" << l.projector_depth << ","
           << "\"projector_angle\":" << l.projector_angle << ","
           << "\"flip_x\":" << (l.flip_x ? "true" : "false") << ","
           << "\"asset_key\":" << json_escape(l.asset_key)
           << "}";
        if (i + 1 < layers_.size()) os << ",";
    }
    os << "],"
       << "\"material\":{\"roughness\":" << base_material().roughness << ",\"metallic\":" << base_material().metallic
       << ",\"clearcoat\":" << base_material().clearcoat << "},"
       << "\"canvas_sha256\":" << json_escape(cached_sha256_) << ","
       << "\"livery_id\":" << livery_id_
       << "}";
    return os.str();
}

void Studio::set_brush_size_px(float px) {
    brush_size_px_ = clampf(px, 1.0f, 512.0f);
}

void Studio::set_brush_hardness(float hardness) {
    brush_hardness_ = clampf(hardness, 0.0f, 1.0f);
}

void Studio::set_brush_opacity(float opacity) {
    brush_opacity_ = clampf(opacity, 0.0f, 1.0f);
}

}  // namespace paint_studio
