// crash_report_text.cpp - the parts of crash_report_upload.h that only read text and files.
#include "crash_report_upload.h"

#include "../runtime/core/host_file.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <regex>
#include <sstream>

namespace crash_reports {
std::string without_personal_data(const std::string &text, const std::vector<std::string> &names) {
    using Rx = std::regex;
    constexpr auto kFast = Rx::optimize, kAny = Rx::optimize | Rx::icase;
    static const Rx home(R"x(((/Users|/home)/|[\\/]+(Users|Documents and Settings)[\\/]+)[^/\\"'<>|:]+)x", kAny),
        mail(R"x([\w.+-]+@[\w-]+\.[\w.-]+)x", kFast), ip4(R"x(\b\d{1,3}(\.\d{1,3}){3}\b(:\d+)?)x", kFast),
        ip6(R"x(\b[0-9a-f]{1,4}(:[0-9a-f]{1,4}){3,7}\b|\b([0-9a-f]{1,4}:)*[0-9a-f]{1,4}::([0-9a-f]{1,4}(:[0-9a-f]{1,4})*)?\b)x", kAny),
        secret(R"x(\b((garage |lobby |join |room )?code|lobby|token|password|passwd|secret|authorization|apikey|bearer)(["' ]*[=:] *["']?|\s+)[^\s"',]+)x", kAny),
        named(R"x(\b(name|player|driver|nick(name)?|host|sender|creator|callsign|from)(["']?\s*[=:]\s*)("[^"]*"|'[^']*'|[^\s"',\]})]+))x", kAny),
        talk(R"x(\bchat\b|\bvoice from\b|\bsays\b)x", kAny), json_name(R"x("(name|procName|procPath|path|source|symbol|os_family)"\s*:)x", kFast);
    std::vector<Rx> own;
    for (const auto &n : names) {
        if (n.size() < 3) continue;
        std::string safe;
        for (char c : n) { if (std::strchr("\\^$.|?*+()[]{}", c)) safe += '\\'; safe += c; }
        own.emplace_back("(^|[^A-Za-z0-9])" + safe + "(?![A-Za-z0-9])", kAny);
    }
    std::string out, line;
    std::istringstream in(text);
    const bool one_line = text.find('\n') == text.npos;
    while (std::getline(in, line)) {
        // Long lines are cut: the expression library recurses for every character.
        if (!one_line && line.size() > 1500) line.resize(1500);
        std::string done;
        for (size_t at = 0; at < line.size() || (at == 0 && line.empty()); at += 1500) {
            std::string part = line.substr(at, 1500);
            if (std::regex_search(part, talk) && !one_line) { done += "(chat line left out)"; break; }
            part = std::regex_replace(part, home, "$1me");
            part = std::regex_replace(part, mail, "(mail)");
            part = std::regex_replace(part, ip4, "(address)");
            part = std::regex_replace(part, ip6, "(address)");
            if (!std::regex_search(part, json_name)) {
                part = std::regex_replace(part, secret, "$1$3(left out)");
                part = std::regex_replace(part, named, "$1$3(name)");
            }
            for (const auto &n : own) part = std::regex_replace(part, n, "$1(name)");
            done += part;
            if (line.empty()) break;
        }
        out += done;
        if (!in.eof()) out += '\n';
    }
    return out;
}

std::string build_id(const std::string &executable) {
    std::ifstream in(host_path(executable), std::ios::binary);
    std::string head(64 << 10, 0);
    in.read(head.data(), std::streamsize(head.size()));
    head.resize(size_t(in.gcount()));
    in.clear();
    const auto u32 = [&](size_t at) { uint32_t v = 0; if (at + 4 <= head.size()) std::memcpy(&v, head.data() + at, 4); return v; };
    const auto hex = [](std::string_view b) { std::string s; char t[3]; for (unsigned char c : b) { std::snprintf(t, sizeof t, "%02x", c); s += t; } return s; };
    if (u32(0) == 0xFEEDFACFu) {
        size_t at = 32;
        for (uint32_t i = 0; i < u32(16) && at + 24 <= head.size(); ++i, at += std::max<uint32_t>(u32(at + 4), 8)) if (u32(at) == 0x1B) return hex(std::string_view(head).substr(at + 8, 16));
    } else if (head.rfind("MZ", 0) == 0) {
        const size_t pe = u32(0x3C);
        const uint32_t sections = u32(pe + 6) & 0xFFFF, optional = u32(pe + 20) & 0xFFFF;
        for (uint32_t i = 0; i < sections && i < 96; ++i) {
            const size_t at = pe + 24 + optional + i * 40;
            if (at + 40 > head.size() || std::strncmp(head.data() + at, ".buildid", 8)) continue;
            std::string part(std::min<uint32_t>(u32(at + 16), 4096), 0);
            in.seekg(u32(at + 20));
            in.read(part.data(), std::streamsize(part.size()));
            if (const size_t id = part.find("RSDS"); id != part.npos && id + 20 <= part.size()) return hex(std::string_view(part).substr(id + 4, 16));
        }
    } else if (head.rfind("\x7F" "ELF", 0) == 0) {
        static constexpr char kNote[] = "\x14\0\0\0\x03\0\0\0GNU";
        if (const size_t at = head.find(std::string_view(kNote, 12)); at != head.npos && at + 32 <= head.size()) return hex(std::string_view(head).substr(at + 12, 20));
    }
    return {};
}
}  // namespace crash_reports
