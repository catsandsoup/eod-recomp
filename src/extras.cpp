// extras.cpp - see extras.h.
#include "extras.h"

#include "cooker/cooker.h"
#include "cooker/retail_formats.h"
#include "core/config.h"
#include "core/host_file.h"
#include "core/log.h"
#include "core/memory.h"
#include "ee.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <filesystem>
#include <mutex>

extern "C" {
void f_002DA8D0(void);  // plays a film; the music rests meanwhile
void f_002DAAD8(void);  // builds the credits: {style, text} at kCredits, count at +0x2000
}
extern std::string g_game_root;
extern std::atomic<bool> g_movie_playing;
extern bool g_movie_asked;  // hle_movie.cpp: plays though opening films are skipped

namespace extras {
namespace {
constexpr uint32_t kPoints = 0x003CC150;  // wrecks * 100 + hits * 50 + the rest (0x12D028)
constexpr uint32_t kCredits = 0x004A8F18;
constexpr uint32_t kKeys = 0x004B5778;    // waiting key events, four half words
std::mutex g_mtx;
std::string g_asked;
std::atomic<bool> g_on{false};
std::atomic<bool> g_credits_ready{false}, g_credits_asked{false};
std::vector<std::pair<std::string, bool>> g_credits;

std::vector<eod::cooker::KeyValueSection> table(const char *member) {
    std::vector<eod::cooker::KeyValueSection> out;
    eod::cooker::Archive a;
    std::string error;
    if (!a.open(host_path(g_game_root + "/DATA/RES/COMMON.RES"), error)) { LOG(LOG_CORE, "extras: %s", error.c_str()); return out; }
    if (const auto *e = a.find(member)) eod::cooker::parse_key_value_table(a.member_ptr(*e), e->size, out, error);
    return out;
}
std::string word(const eod::cooker::KeyValueSection &s, const char *key) { const auto *v = s.find(key); return v ? *v : ""; }
std::string plain(std::string s) { for (size_t i = 1; i < s.size(); ++i) s[i] = char(std::tolower(uint8_t(s[i]))); return s; }
}  // namespace

const std::vector<Film> &films(int career_rank) {
    static std::vector<Film> all = [] {
        std::vector<Film> v;
        for (const auto &s : table("vidrank.val")) if (s.name == "video") {
            std::string file = word(s, "video");
            for (char &c : file) c = char(std::toupper(uint8_t(c)));
            v.push_back({file, word(s, "title"), std::atoi(word(s, "rank").c_str()), false});
        }
        return v;
    }();
    for (auto &f : all) f.open = g_config.unlock_all || career_rank <= f.rank;
    return all;
}
int points() {
    if (!g_ram) return 0;
    const auto n = [](uint32_t a) { return int64_t(int32_t(ee_r32(a))); };
    return int(std::clamp<int64_t>(n(kPoints) * 100 + n(kPoints + 4) * 50 + n(kPoints + 8), 0, 999999));
}
const std::vector<Prize> &prizes() {
    static std::vector<Prize> all = [] {
        std::vector<Prize> v;
        for (const auto &s : table("unlock.val")) if (s.name == "schedule") v.push_back({plain(word(s, "name")), std::atoi(word(s, "points").c_str()), word(s, "type") == "CAR", false});
        return v;
    }();
    const int have = points();
    for (auto &p : all) p.open = g_config.unlock_all || have >= p.points;
    return all;
}
const std::vector<std::pair<std::string, bool>> &credits() {
    static const std::vector<std::pair<std::string, bool>> none;
    if (g_credits_ready) return g_credits;
    g_credits_asked = true;
    return none;
}

void play(const std::string &file) { std::lock_guard<std::mutex> lk(g_mtx); g_asked = file; g_on = true; }
bool playing() { return g_on; }
bool working() { return g_on || (g_credits_asked && !g_credits_ready); }
void stop() { if (g_on && g_ram && g_movie_playing) ee_w16(kKeys, 0x1B); }

void at_home() {
    std::string file;
    { std::lock_guard<std::mutex> lk(g_mtx); file.swap(g_asked); }
    const EEState saved = g_ee;
    if (!file.empty()) {
        const uint32_t name = (saved.r[29].uw[0] - 0x80) & ~0xFu;
        file += ".pss";
        for (size_t i = 0; i <= file.size() && i < 32; ++i) ee_w8(name + uint32_t(i), i < file.size() ? uint8_t(std::tolower(uint8_t(file[i]))) : 0);
        g_ee.r[4].ud[0] = name;
        g_ee.r[29].ud[0] = name - 0x40;
        g_ee.r[31].ud[0] = 0;
        g_movie_asked = true;
        f_002DA8D0();
        g_movie_asked = false;
        g_ee = saved;
        g_on = false;
    }
    if (g_credits_asked && !g_credits_ready) {
        g_ee.r[31].ud[0] = 0;
        f_002DAAD8();
        g_ee = saved;
        const uint32_t n = std::min(ee_r32(kCredits + 0x2000), 1024u);
        for (uint32_t i = 0; i < n; ++i) {
            const uint32_t style = ee_r32(kCredits + i * 8), text = ee_r32(kCredits + i * 8 + 4);
            char line[160] = "";
            if (text && text < EE_RAM_SIZE - sizeof line) ee_read_string(text, line, sizeof line);
            g_credits.push_back({line, style == 0});
            LOG(LOG_CORE, "credits %u: %u %s", i, style, line);
        }
        g_credits_ready = true;
    }
}

}  // namespace extras
