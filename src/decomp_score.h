// How much of each game mode still runs as original console code. The original game keeps every mode in blocks of
// neighbouring functions, so a mode's own code is a list of address ranges. A function is done when config/hle.txt
// puts C++ in its place: `wrap` (compared with the original by EOD_DIFF) or `replace` (native). A wrapper that calls
// f_X_orig() itself only adds something around the original, so it does not count; diff_run takes the bare name.
#pragma once

#include "../tools/editor/third_party/nlohmann/json.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace decomp_score {

struct Range { uint32_t from, to; };
struct Block { const char *name; std::vector<Range> ranges; };
struct Mode { const char *name; std::vector<Range> own; std::vector<const char *> uses; bool race_ai = false; };

// Code several modes run on. Changing how a mode's cars drive means doing its AI block too.
inline const std::vector<Block> &shared() {
    static const std::vector<Block> all = {
        {"AI racing line", {{0x137A00, 0x13EEF0}}},              // centre and racing lines, distances between cars
        {"AI skill and catch-up", {{0x15D9A0, 0x1606A0}}},       // difficulty, speed_factor, catchup.val, track exceptions
        {"AI look-ahead", {{0x1633B0, 0x164358}}},               // lineinfo.val: how far it looks, where it leaves the line
        {"AI tactics and grudges", {{0x167FF0, 0x16EF58}}},      // Director, VengeanceTG, Rammer, Spinner, Blocker ...
        {"AI driver", {{0x1919E8, 0x198D10}, {0x1A2D20, 0x1A2D24}}},  // passing, moving out, pedals and wheel
        {"Lap rules", {{0x1B4000, 0x1BC400}}},
        {"Referee and start grid", {{0x1511F0, 0x151D08}, {0x1D9200, 0x1DAE68}}},
        {"Arena rules and AI", {{0x13F1E8, 0x145B78}}},
        {"Moving bodies", {{0x17A000, 0x17E000}}},               // pose, forces, impulses, contacts
        {"Car setup", {{0x184000, 0x188000}}},                   // engine, gears, wheels, a trailer's too
        {"Car", {{0x188000, 0x18E000}}},                         // controls, damage, wreck, return
        {"Human driver", {{0x18E000, 0x1919E8}}},
        {"Collision shapes", {{0x198D10, 0x1A2D20}}},
        {"Tyres", {{0x1B1000, 0x1B4000}}},
        {"Eves and contests", {{0x120000, 0x128000}}},           // what is on offer and what comes next
        {"Roster and prizes", {{0x128000, 0x12E000}}},
        {"Track ground", {{0x134000, 0x137A00}}},
        {"Lap dares", {{0x171000, 0x174710}}},                   // Stop-and-Go, Whip Around, challenges on the road
        {"Race session and world", {{0x175220, 0x17A000}}},      // phases, clock, participants, physics steps
        {"Chicken gun and controls", {{0x17E000, 0x184000}}},
        {"Obstacles on the track", {{0x1AA000, 0x1AD7F8}, {0x1AE000, 0x1B0000}}},
        {"Results", {{0x1B0000, 0x1B1000}}},
        {"Collision pairs", {{0x1BC400, 0x1BE000}, {0x1C1000, 0x1C2000}}},
        {"Flagpole", {{0x1DB400, 0x1DD000}}},
        {"Car solver, doors and hoods", {{0x1DD000, 0x1E4000}}},
        {"Awards and style points", {{0x1F0800, 0x205000}}},
        {"Race loop and setup", {{0x110000, 0x120000}}},
        {"Fire", {{0x30AD28, 0x311100}}},
        {"Radar", {{0x381D40, 0x382380}}},                       // only in the town of a Career
        {"Driver's body", {{0x234470, 0x2377A8}}},
        {"Sound, crowd and race music", {{0x2377A8, 0x23E7B8}, {0x267CB8, 0x2694F0}}},
        {"Announcer", {{0x23E7B8, 0x267CB8}}},
        {"Text, widgets and pictures", {{0x2694F0, 0x2A0CF0}}},  // what every original menu is made of
        {"Menus", {{0x2A0CF0, 0x2CDD08}, {0x2DAAD8, 0x2DC000}}},
        {"Paint shop", {{0x2CDD08, 0x2DAAD8}}},
        {"Career", {{0x2DC000, 0x2E7000}, {0x3694D0, 0x381D40}, {0x382380, 0x388800}}},
        {"Effects", {{0x2E7000, 0x30AD28}, {0x311100, 0x31C2C0}, {0x327588, 0x32E7F8}}},
        {"Water (never used)", {{0x31C2C0, 0x327588}}},
        {"Drawing", {{0x33EB30, 0x359F60}}},                     // views, models, textures, canvases, the world
        {"Packets for the old graphics chip", {{0x359F60, 0x367020}}},  // C++, but to be deleted, not kept
    };
    return all;
}

inline const std::vector<Mode> &modes() {
    static const std::vector<Mode> all = {
        {"Detention", {{0x165C98, 0x166B00}}, {"Lap rules", "Referee and start grid"}, true},
        {"Wrangling", {{0x159590, 0x15BBE8}}, {"Referee and start grid"}},
        {"Soccer", {{0x14A240, 0x1511F0}}, {"Referee and start grid"}},
        {"Trailer and Chain", {{0x174710, 0x175220}, {0x1AD7F8, 0x1AE000}, {0x1DAE68, 0x1DB400}}, {"Lap rules", "Referee and start grid"}, true},
        {"Gauntlet", {{0x1476C8, 0x14A240}}, {"Lap rules", "Referee and start grid"}, true},
        {"Derby, Push-Off, Knock-Out, Red Rover", {{0x13F1E8, 0x145B78}}, {"Referee and start grid"}},
        {"Survival", {{0x1606A0, 0x1633B0}}, {"Referee and start grid"}},
        {"Capture the Flag", {{0x164358, 0x165C98}}, {"Referee and start grid"}},
        {"Battle", {{0x166B00, 0x167FF0}}, {"Referee and start grid"}},
        {"Point-to-Point", {{0x151D08, 0x157AA8}}, {"Referee and start grid"}},
        {"King of the Ring (unused)", {{0x157AA8, 0x159590}}, {"Referee and start grid"}},
        {"Jump for Dough, Accuracy Jump (cut)", {{0x145B78, 0x1476C8}}, {"Referee and start grid"}},
        {"Stunt Man (cut)", {{0x15BBE8, 0x15D9A0}}, {"Referee and start grid"}},
    };
    return all;
}

// `sources` is the folder that holds config/hle.txt and gen/. With `only`, what that mode or block still needs, largest first.
inline nlohmann::json report(const std::filesystem::path &sources, std::string_view only, size_t limit, std::string &error) {
    using Json = nlohmann::json;
    std::map<uint32_t, uint32_t> size;  // address -> instructions
    std::set<uint32_t> done;
    std::map<uint32_t, std::string> names;
    const auto lines = [](const std::filesystem::path &file, auto &&each) {
        std::ifstream in(file);
        for (std::string line; std::getline(in, line);) each(line);
    };
    const auto address = [](const std::string &text, size_t at, uint32_t &out) {
        if (text.size() < at + 8) return false;
        out = 0;
        for (size_t i = at; i < at + 8; ++i) {
            const char c = text[i];
            const int digit = c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
            if (digit < 0) return false;
            out = out * 16 + static_cast<uint32_t>(digit);
        }
        return true;
    };
    uint32_t a = 0;
    std::error_code ec;
    for (const auto &e : std::filesystem::directory_iterator(sources / "gen", ec))
        if (e.path().extension() == ".c" && e.path().filename().string().rfind("rec_", 0) == 0)
            lines(e.path(), [&](const std::string &l) { if (l.rfind("void f_", 0) == 0 && l.back() == '{' && address(l, 7, a)) size[a] = 0; });
    lines(sources / "config/hle.txt", [&](const std::string &l) {
        if (address(l, 0, a) && (l.find(" wrap") == 8 || l.find(" replace") == 8)) done.insert(a);
    });
    for (const char *folder : {"src", "runtime"})
        for (std::filesystem::recursive_directory_iterator it(sources / folder, ec), end; !ec && it != end; it.increment(ec)) {
            if (it->path().extension() != ".cpp" || it->path().stem().string().ends_with(" 2")) continue;  // "name 2.cpp" is a leftover copy, not built
            lines(it->path(), [&](const std::string &l) {
                for (size_t at = l.find("_orig()"); at != std::string::npos; at = l.find("_orig()", at + 1))
                    if (at >= 10 && l.compare(at - 10, 2, "f_") == 0 && address(l, at - 8, a)) done.erase(a);
            });
        }
    lines(sources / "config/symbols.txt", [&](const std::string &l) {
        if (address(l, 0, a) && l.size() > 9) names[a] = l.substr(9, l.find(' ', 9) - 9);
    });
    if (size.empty() || done.empty()) { error = "gen/ and config/hle.txt were not found; run this from the source folder after a build"; return {}; }
    for (auto it = size.begin(); it != size.end(); ++it) {
        const auto next = std::next(it);
        it->second = next == size.end() ? 1 : (next->first - it->first) / 4;
    }

    struct Sum { uint32_t functions = 0, functions_done = 0, code = 0, code_done = 0; };
    const auto add = [&](Sum &sum, const std::vector<Range> &ranges, std::vector<uint32_t> *left) {
        for (const Range &r : ranges)
            for (auto it = size.lower_bound(r.from); it != size.end() && it->first < r.to; ++it) {
                const bool ok = done.count(it->first) != 0;
                ++sum.functions; sum.code += it->second;
                if (ok) { ++sum.functions_done; sum.code_done += it->second; }
                else if (left) left->push_back(it->first);
            }
    };
    const auto percent = [](const Sum &s) { return s.code ? static_cast<int>(100ull * s.code_done / s.code) : 0; };  // rounded down: 100 means all
    const auto row = [&](const Sum &s) {
        return Json{{"percent", percent(s)}, {"functions", s.functions}, {"done", s.functions_done}, {"instructions", s.code}, {"instructions_left", s.code - s.code_done}};
    };
    const auto list_left = [&](Json &r, std::vector<uint32_t> &left) {
        std::stable_sort(left.begin(), left.end(), [&](uint32_t x, uint32_t y) { return size[x] > size[y]; });
        r["left"] = Json::array();
        for (size_t i = 0; i < left.size() && i < limit; ++i) {
            char text[16]; std::snprintf(text, sizeof text, "%06X", left[i]);
            r["left"].push_back({{"address", text}, {"instructions", size[left[i]]}, {"name", names.count(left[i]) ? names[left[i]] : ""}});
        }
    };
    Json out;
    // Everything seen running in any race, wherever it lives (config/race_census.txt).
    Sum seen[2]; std::vector<uint32_t> seen_left;
    lines(sources / "config/race_census.txt", [&](const std::string &l) {
        if (!address(l, 0, a) || !size.count(a)) return;
        Sum &s = seen[a >= 0x214000];
        const bool ok = done.count(a) != 0;
        ++s.functions; s.code += size[a];
        if (ok) ++s.functions_done, s.code_done += size[a];
        else seen_left.push_back(a);
    });
    out["ran in races"] = {{"race code", row(seen[0])}, {"drawing, sound, files and library", row(seen[1])}};
    if (only == "ran in races") { list_left(out["ran in races"], seen_left); return out; }
    if (!only.empty()) out = Json();
    for (const Block &b : shared()) {
        Sum s; std::vector<uint32_t> left;
        add(s, b.ranges, &left);
        Json r = row(s);
        if (only == b.name) {
            list_left(r, left);
            Json one;
            one["shared"][b.name] = r;
            return one;
        }
        out["shared"][b.name] = r;
    }
    for (const Mode &m : modes()) {
        if (!only.empty() && only != m.name) continue;
        Sum own; std::vector<uint32_t> left;
        add(own, m.own, &left);
        Json r = row(own);
        Sum whole = own;
        std::vector<std::string> uses(m.uses.begin(), m.uses.end());
        if (m.race_ai) for (const Block &b : shared()) if (std::string_view(b.name).substr(0, 3) == "AI ") uses.push_back(b.name);
        for (const std::string &use : uses) for (const Block &b : shared()) if (use == b.name) add(whole, b.ranges, nullptr);
        r["percent_with_shared"] = percent(whole);
        r["uses"] = uses;
        if (!only.empty()) list_left(r, left);
        out["modes"][m.name] = r;
    }
    if (!only.empty() && !out.contains("modes")) error = "No such mode. Call it without one to see the names";
    return out;
}

}  // namespace decomp_score
