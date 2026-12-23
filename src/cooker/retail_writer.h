// Writers for the disc's file formats, shared by the source-game converters (nascar_track.cpp, nascar_car.cpp).
#pragma once
#include "cooker/retail_formats.h"

#include <cstring>
#include <span>
#include <string>
#include <vector>

namespace eod::cooker::writer {
using Bytes = std::vector<uint8_t>;
using View = std::span<const uint8_t>;
using Sections = std::vector<KeyValueSection>;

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
inline void append(Bytes &d, View v) { d.insert(d.end(), v.begin(), v.end()); }
inline float as_float(uint32_t u) { float f; std::memcpy(&f, &u, 4); return f; }
std::string lower(std::string s);
std::string cstr(View d, size_t o, size_t max);

Bytes write_table(const Sections &secs, uint32_t root_count);  // key/value table (v11)
bool upgrade_texture(View d, Bytes &out);                      // v9 -> v10: longer header, same pixels

struct OutMember {
    std::string name, fourcc;
    uint32_t version = 0;
    Bytes data;
    bool streamed = false;  // read when needed, instead of staying in memory with the archive
};
bool write_archive(std::vector<OutMember> members, Bytes &out, std::string &error);
}  // namespace eod::cooker::writer
