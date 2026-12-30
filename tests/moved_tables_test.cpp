// No rebuilt function may still use a per-car table at the place where the original had it: src/battle_layout.h moved those
// tables because they hold 20 to 30 cars there, and car 112 marked in the old one wrote over the crowd's sound (MemFree: bad
// cookie at the end of a 128-car race). Reads the constants in src/decomp; comments do not count.
#include "../src/battle_layout.h"

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <regex>
#include <string>

struct Table { uint32_t old_place, bytes; const char *what; };
constexpr Table kMoved[] = {
    {0x3C61A8, 320 * 0x28, "kContestTable"}, {0x3CD110, 80, "kAiCarInfoTable"}, {0x3CD528, 80, "kAiDriverState"},
    {0x3CD768, 21 * 0xC, "kAiSkillTable"}, {0x3CD968, 80, "kAiChaseTable"}, {0x3CE3F8, 0xC4, "kWeaponRegistry"},
    {0x3CE4F8, 80, "kCarObjList"}, {0x3CE718, 80, "kDriverObjs"}, {0x3CF1A8, 80, "kTrailerCars"},
    {0x3D1E10, 640, "kWheelTable"}, {0x3D20A8, 80, "kWeaponObjs"}, {0x3D7250, 20, "kIncidentFlags"},
    {0x439500, 0x78, "kEveChassisHandles"}, {0x439578, 0xF8, "kDavmapGlobal"}, {0x447458, 80, "kParticipantTable"},
    {0x482698, 0x54, "kDerbyAiList"}, {0x483E90, 160, "kRacePairs"}, {0x483F30, 0x9A8, "kRaceRecords"},
    {0x4848E0, 80, "kRaceStandings"}, {0x484F58, 80, "kLeadLapFlags"}, {0x485030, 80, "kContestOrder"},
    {0x4850B8, 0x24, "kPaceCarList"}, {0x4850E0, 0xC, "kWreckerList"}, {0x4850F0, 0x54, "kContestObjs"},
    {0x485148, 0x24, "kTrailerDriverList"}, {0x485230, 80, "kDriverTable"}, {0x4852F0, 80, "kContestRankA"},
    {0x485340, 80, "kContestRankB"}, {0x494F50, 20 * 0x14, "kInterludeCars"}, {0x495250, 0x9D8, "kSetupGlobal"},
    {0x4A0CF8, 0x60, "kAnnouncerOrder"}, {0x4B2780, 200 * 0xC, "kSpuCmdBatchA"}, {0x4B3100, 200 * 8, "kSpuCmdBatchB"},
    {0x4B8240, 0x280, "kStreamReqs"}, {0x4CA6E8, 256 * 0x2C, "kTexRemaps"},
};

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    static const std::regex number(R"(0x0*([0-9A-Fa-f]{6})\b)"), note(R"(/\*.*?\*/|//.*)");
    int files = 0, bad = 0;
    for (const auto &e : std::filesystem::recursive_directory_iterator(argv[1])) {
        if (e.path().extension() != ".cpp" && e.path().extension() != ".h") continue;
        ++files;
        std::ifstream in(e.path());
        std::string line;
        for (int n = 1; std::getline(in, line); ++n) {
            if (line.find("0x") == line.npos || line.size() > 4000) continue;
            const std::string code = std::regex_replace(line, note, "");
            for (std::sregex_iterator i(code.begin(), code.end(), number), end; i != end; ++i) {
                const uint32_t at = uint32_t(std::stoul((*i)[1], nullptr, 16));
                for (const Table &t : kMoved) if (at >= t.old_place && at < t.old_place + t.bytes) {
                    std::printf("%s:%d: 0x%X was moved to battle_layout::%s\n", e.path().filename().string().c_str(), n, at, t.what);
                    ++bad;
                }
            }
        }
    }
    std::printf("%d files, %d old places\n", files, bad);
    return files < 50 || bad ? 1 : 0;
}
