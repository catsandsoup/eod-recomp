#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <span>

namespace paint_network_raster {
// Baked RGBA only. The four material bytes precede a codec tag. A compact
// pixel stream uses repeated pixels, a small color cache and RGB(A) literals.
// The receiver knows the exact decoded dimensions from the host-approved offer.
constexpr uint32_t dimension_limit = 8192;
constexpr size_t header_bytes = 5;
constexpr size_t mapped_header_bytes = 19;
constexpr size_t relay_budget = 16ull * 1024 * 1024;
constexpr size_t direct_budget = 64ull * 1024 * 1024;

inline size_t rgba_bytes(uint32_t width, uint32_t height) {
    if (!width || width > dimension_limit || !height || height > dimension_limit) return 0;
    return size_t(width) * height * 4;
}
using Pixel = std::array<uint8_t, 4>;
inline size_t color_slot(const Pixel& p) {
    return (3u*p[0]+5u*p[1]+7u*p[2]+11u*p[3]) & 63u;
}

// Tags: 0..63 cache index, 64..127 small RGB delta (2 bits/channel),
// 128..191 repeated previous pixel, 192 RGB literal, 193 RGBA literal.
inline bool encode(const std::vector<uint8_t>& rgba, uint32_t width, uint32_t height,
                   const Pixel& material, size_t budget, std::vector<uint8_t>& out) {
    const size_t raw = rgba_bytes(width, height);
    out.clear();
    if (!raw || rgba.size() != raw || budget < header_bytes || material[0] > 3) return false;
    out.assign(material.begin(), material.end());
    out.push_back(1);
    const size_t limit = std::min(budget, raw + header_bytes);
    if (limit < header_bytes) return false;
    std::array<Pixel,64> cache{};
    Pixel last{0,0,0,255};
    unsigned run = 0;
    auto append = [&](uint8_t b) { if (out.size() >= limit) return false; out.push_back(b); return true; };
    bool fits = true;
    for (size_t at=0; at<raw && fits; at+=4) {
        const Pixel pixel{rgba[at],rgba[at+1],rgba[at+2],rgba[at+3]};
        if (pixel == last) {
            if (++run == 64 || at+4 == raw) { fits=append(uint8_t(128+run-1)); run=0; }
            continue;
        }
        if (run) { fits=append(uint8_t(128+run-1)); run=0; }
        if (!fits) break;
        const auto slot = color_slot(pixel);
        if (cache[slot] == pixel) fits=append(static_cast<uint8_t>(slot));
        else {
            cache[slot]=pixel;
            const int r=int(pixel[0])-last[0], g=int(pixel[1])-last[1], b=int(pixel[2])-last[2];
            if (pixel[3]==last[3] && r>=-2 && r<=1 && g>=-2 && g<=1 && b>=-2 && b<=1)
                fits=append(uint8_t(64|((r+2)<<4)|((g+2)<<2)|(b+2)));
            else {
                fits=append(pixel[3]==last[3]?192:193) && append(pixel[0]) && append(pixel[1]) && append(pixel[2]);
                if (fits && pixel[3]!=last[3]) fits=append(pixel[3]);
            }
        }
        last=pixel;
    }
    if (fits) return true;
    if (raw + header_bytes > budget) { out.clear(); return false; }
    out.assign(material.begin(), material.end());
    out.push_back(0);
    out.insert(out.end(),rgba.begin(),rgba.end());
    return true;
}

// Passing nullptr validates the complete stream without allocating decoded pixels.
inline bool decode_single(std::span<const uint8_t> encoded, uint32_t width, uint32_t height,
                   std::vector<uint8_t>* rgba) {
    const size_t raw=rgba_bytes(width,height);
    if (rgba) rgba->clear();
    if (!raw || encoded.size()<header_bytes || encoded.size()>direct_budget || encoded[0]>3) return false;
    const uint8_t codec=encoded[4];
    if (codec==0) {
        if (encoded.size()!=raw+header_bytes) return false;
        if (rgba) rgba->assign(encoded.begin()+header_bytes,encoded.end());
        return true;
    }
    if (codec!=1) return false;
    std::array<Pixel,64> cache{};
    Pixel last{0,0,0,255};
    size_t at=header_bytes, written=0;
    if (rgba) rgba->reserve(raw);
    while (at<encoded.size() && written<raw) {
        const uint8_t tag=encoded[at++];
        unsigned count=1;
        if (tag<64) last=cache[tag];
        else if (tag<128) {
            last[0]=uint8_t(int(last[0])+int((tag>>4)&3)-2);
            last[1]=uint8_t(int(last[1])+int((tag>>2)&3)-2);
            last[2]=uint8_t(int(last[2])+int(tag&3)-2);
            cache[color_slot(last)]=last;
        } else if (tag<192) count=(tag&63)+1;
        else if (tag==192 || tag==193) {
            const unsigned n=tag==192?3:4;
            if (encoded.size()-at<n) return false;
            std::copy_n(encoded.data()+at,n,last.begin()); at+=n;
            cache[color_slot(last)]=last;
        } else return false;
        if (size_t(count)*4 > raw-written) return false;
        written+=size_t(count)*4;
        if (rgba) for(unsigned i=0;i<count;++i) rgba->insert(rgba->end(),last.begin(),last.end());
    }
    return written==raw && at==encoded.size();
}
// Codec 2 contains two independently bounded streams, preserving the exact
// material atlas after the host has approved the vehicle/layout and dimensions.
inline bool encode_maps(const std::vector<uint8_t>& albedo,const std::vector<uint8_t>& material_map,
                        uint32_t width,uint32_t height,const Pixel& material,size_t budget,std::vector<uint8_t>& out) {
    if(material_map.empty())return encode(albedo,width,height,material,budget,out);
    out.clear();
    constexpr size_t framing=header_bytes+4;
    if(budget<framing+header_bytes*2)return false;
    std::vector<uint8_t> a,m;
    if(!encode(albedo,width,height,material,budget-framing-header_bytes,a) ||
       !encode(material_map,width,height,material,budget-framing-a.size(),m))return false;
    out.assign(material.begin(),material.end());out.push_back(2);
    uint32_t n=static_cast<uint32_t>(a.size());
    for(unsigned i=0;i<4;++i)out.push_back(uint8_t(n>>(8*i)));
    out.insert(out.end(),a.begin(),a.end());out.insert(out.end(),m.begin(),m.end());
    return true;
}
inline bool decode(std::span<const uint8_t> encoded,uint32_t width,uint32_t height,
                   std::vector<uint8_t>* rgba,std::vector<uint8_t>* material_map=nullptr) {
    if(material_map)material_map->clear();
    if(encoded.size()<header_bytes || encoded[4]!=2)return decode_single(encoded,width,height,rgba);
    if(rgba)rgba->clear();
    if(encoded.size()<mapped_header_bytes||encoded.size()>direct_budget||encoded[0]>3)return false;
    uint32_t n=0;for(unsigned i=0;i<4;++i)n|=uint32_t(encoded[5+i])<<(8*i);
    constexpr size_t framing=header_bytes+4;
    if(n<header_bytes||n>encoded.size()-framing-header_bytes)return false;
    const auto a=encoded.subspan(framing,n),m=encoded.subspan(framing+n);
    if(!std::equal(encoded.begin(),encoded.begin()+4,a.begin())||
       !std::equal(encoded.begin(),encoded.begin()+4,m.begin()))return false;
    return decode_single(a,width,height,rgba)&&decode_single(m,width,height,material_map);
}
} // namespace paint_network_raster
