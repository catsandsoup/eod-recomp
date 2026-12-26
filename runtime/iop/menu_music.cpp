// menu_music.cpp - see menu_music.h.
#include "menu_music.h"

#include "../core/host_file.h"
#include "../core/log.h"
#include "custom_music.h"

#include <algorithm>
#include <cstdio>
#include <random>

namespace menu_music {
namespace {

constexpr int kFade = 48000 * 3 / 4;           // frames from silent to full
constexpr uint32_t kStep = 0x751;              // the game's own pitch for its music channel, 0x1000 = 48 kHz
constexpr uint32_t kSector = 2048;

std::string g_bank;
std::vector<music::BankRecord> g_disc;

struct Pick { int disc = -1; Own own; };
std::vector<Pick> g_bag;
std::string g_last;
FILE *g_file = nullptr;
bool g_adpcm = false;
uint64_t g_left = 0;        // ADPCM blocks, or PCM frames
float g_gain = 1;
int g_fade = 0;
int g_h1 = 0, g_h2 = 0, g_dec[28], g_at = 28, g_prev = 0, g_cur = 0;
uint32_t g_pos = 0;

std::mt19937 &dice() { static std::mt19937 d{std::random_device{}()}; return d; }
std::string name(const Pick &p) { return p.disc >= 0 ? std::to_string(g_disc[size_t(p.disc)].id) : p.own.path; }

void close_song() { if (g_file) fclose(g_file); g_file = nullptr; }

bool open_song(const Pick &p) {
    g_adpcm = p.disc >= 0;
    g_h1 = g_h2 = g_prev = g_cur = 0;
    g_at = 28;
    g_pos = 0;
    g_file = host_fopen((g_adpcm ? g_bank : p.own.path).c_str(), "rb");
    if (!g_file) return false;
    if (g_adpcm) {
        const auto &r = g_disc[size_t(p.disc)];
        g_left = r.bytes / 16;
        g_gain = 1;
        return fseek(g_file, long(r.start_sector) * long(kSector), SEEK_SET) == 0;
    }
    music::CacheHeader h;
    if (fread(&h, sizeof h, 1, g_file) != 1 || !music::cache_header_ok(h)) return false;
    g_left = h.frames;
    g_gain = p.own.gain;
    return true;
}

bool next_song() {
    close_song();
    for (int tries = 0; tries < 8; ++tries) {  // a song whose file has gone is passed over
        if (g_bag.empty()) {
            for (int i = 0; i < int(g_disc.size()); ++i) g_bag.push_back({i, {}});
            for (auto &o : custom_music::ready_files()) g_bag.push_back({-1, std::move(o)});
            if (g_bag.empty()) return false;
            std::shuffle(g_bag.begin(), g_bag.end(), dice());
            if (g_bag.size() > 1 && name(g_bag.back()) == g_last) std::swap(g_bag.front(), g_bag.back());
        }
        const Pick p = g_bag.back();
        g_bag.pop_back();
        if (open_song(p)) {
            g_last = name(p);
            LOG(LOG_SND, "menu music: %s %s", g_adpcm ? "disc song" : "own song", g_last.c_str());
            return true;
        }
        close_song();
    }
    return false;
}

bool sample(int &out) {  // the next decoded sample of a disc song
    if (g_at == 28) {
        static constexpr int kFilter[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};
        uint8_t b[16];
        if (!g_left || fread(b, 16, 1, g_file) != 1) return false;
        --g_left;
        const int shift = (b[0] & 15) > 12 ? 9 : b[0] & 15, filter = ((b[0] >> 4) & 7) > 4 ? 0 : (b[0] >> 4) & 7;
        for (int i = 0; i < 28; ++i) {
            const int nibble = (b[2 + i / 2] >> ((i & 1) * 4)) & 15;
            const int s = std::clamp((int16_t(nibble << 12) >> shift) + ((g_h1 * kFilter[filter][0] + g_h2 * kFilter[filter][1] + 32) >> 6), -32768, 32767);
            g_h2 = g_h1;
            g_h1 = g_dec[i] = s;
        }
        g_at = 0;
    }
    out = g_dec[g_at++];
    return true;
}

bool frame(int &l, int &r) {
    if (!g_adpcm) {
        int16_t s[2];
        if (!g_left || fread(s, 4, 1, g_file) != 1) return false;
        --g_left;
        l = s[0]; r = s[1];
        return true;
    }
    for (g_pos += kStep; g_pos >= 0x1000; g_pos -= 0x1000) {
        g_prev = g_cur;
        if (!sample(g_cur)) return false;
    }
    l = r = g_prev + ((g_cur - g_prev) * int(g_pos) >> 12);
    return true;
}

}  // namespace

void set_bank(const std::string &path, std::vector<music::BankRecord> songs) {
    reset();
    g_bank = path;
    g_disc = std::move(songs);
}

bool ready() { return !g_disc.empty(); }

void reset() {
    close_song();
    g_bag.clear();
    g_disc.clear();
    g_bank.clear();
    g_last.clear();
    g_fade = 0;
}

void mix(int16_t *stereo, int frames, bool wanted, int volume) {
    if (!ready() || volume <= 0 || (!wanted && !g_fade)) { g_fade = 0; return; }
    for (int n = 0; n < frames; ++n) {
        g_fade = std::clamp(g_fade + (wanted ? 1 : -1), 0, kFade);
        if (!g_fade) return;
        int l = 0, r = 0;
        if (!g_file || !frame(l, r)) {
            if (!next_song()) return;
            if (!frame(l, r)) return;
        }
        const float k = g_gain * float(volume) / 100 * float(g_fade) / kFade;
        stereo[n * 2] = int16_t(std::clamp(int(stereo[n * 2]) + int(float(l) * k), -32768, 32767));
        stereo[n * 2 + 1] = int16_t(std::clamp(int(stereo[n * 2 + 1]) + int(float(r) * k), -32768, 32767));
    }
}

}  // namespace menu_music
