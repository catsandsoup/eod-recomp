#include "cooker/retail_writer.h"

#include <algorithm>
#include <cctype>
#include <set>
#include <unordered_map>

namespace eod::cooker::writer {
std::string lower(std::string s) {
    for (char &c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
std::string cstr(View d, size_t o, size_t max) {
    std::string s;
    for (size_t i = o; i < d.size() && i < o + max && d[i]; ++i) s.push_back(char(d[i]));
    return s;
}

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
}  // namespace eod::cooker::writer
