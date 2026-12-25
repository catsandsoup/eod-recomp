#pragma once
// The referee: the object that keeps the score of an arena event (soccer, red rover, push-off, detention, ...).
// Every computer runs its own, fed by slightly different crashes. Online the host's is the true one; a guest keeps
// its own running, so nothing waits for the network, and takes the host's value wherever the two really disagree.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace netplay_car { struct State; }

namespace netplay_referee {

struct Region { uint32_t address = 0, words = 0; };

constexpr uint32_t kMasterPtr = 0x003CF194u;
constexpr size_t kPageWords = 256;

std::vector<Region> regions(uint32_t event_type);           // empty: this event has no referee
std::vector<uint32_t> capture(const std::vector<Region> &where);
void write(const std::vector<Region> &where, size_t word, uint32_t value);
bool ended(uint32_t event_type);                            // the referee has blown the whistle
bool out_of_derby(uint32_t slot);                          // wrecked, or 60 seconds without a hit
uint32_t cars_home(uint32_t event_type);                   // point-to-point: how many have arrived; 0 in other events
bool read_ball(uint32_t event_type, netplay_car::State &s); // soccer's ball; false in every other event
void write_ball(const netplay_car::State &s);

inline bool address_like(uint32_t v, uint32_t ram) { return v >= 0x00100000u && v < ram && !(v & 3u); }

// What the host sends: pages that changed, oldest first, and every page now and then for lost packets.
class Sender {
public:
    std::vector<uint8_t> due(const std::vector<uint32_t> &now, uint32_t tick, size_t most);
private:
    struct Page { std::vector<uint32_t> sent; uint32_t tick = 0; bool known = false; };
    std::vector<Page> pages_;
};

// Decides on a guest which words of a host page to take over. The same thing often happens a few steps earlier or
// later here, so a word is only wrong when the host's value has not been seen here within kWindow steps, and stays
// wrong for kPatience. A clock or counter that runs on is corrected by the difference at the same moment.
class Follower {
public:
    static constexpr uint32_t kKept = 64, kWindow = 30, kPatience = 12;
    struct Fix { size_t word; uint32_t value; };
    void remember(uint32_t tick, const std::vector<uint32_t> &own);
    std::vector<Fix> compare(uint32_t tick, size_t first, const std::vector<uint32_t> &host, uint32_t ram);
    uint32_t newest() const { return newest_; }
private:
    const std::vector<uint32_t> *at(uint32_t tick) const;
    std::array<std::vector<uint32_t>, kKept> own_;
    std::array<uint32_t, kKept> ticks_{};
    std::vector<uint32_t> wrong_since_;
    uint32_t newest_ = 0;
};

inline std::vector<uint8_t> Sender::due(const std::vector<uint32_t> &now, uint32_t tick, size_t most) {
    pages_.resize((now.size() + kPageWords - 1) / kPageWords);
    std::vector<uint8_t> out;
    for (size_t i = 0; i < pages_.size(); ++i) {
        const auto from = now.begin() + static_cast<std::ptrdiff_t>(i * kPageWords);
        const auto to = now.begin() + static_cast<std::ptrdiff_t>(std::min(now.size(), (i + 1) * kPageWords));
        if (!pages_[i].known || tick - pages_[i].tick >= 90 || !std::equal(from, to, pages_[i].sent.begin(), pages_[i].sent.end()))
            out.push_back(static_cast<uint8_t>(i));
    }
    std::stable_sort(out.begin(), out.end(), [&](uint8_t a, uint8_t b) {
        return pages_[a].known != pages_[b].known ? !pages_[a].known : pages_[a].tick < pages_[b].tick;
    });
    if (out.size() > most) out.resize(most);
    for (const uint8_t i : out)
        pages_[i] = {{now.begin() + static_cast<std::ptrdiff_t>(i * kPageWords),
                      now.begin() + static_cast<std::ptrdiff_t>(std::min(now.size(), (i + 1) * kPageWords))}, tick, true};
    return out;
}

inline void Follower::remember(uint32_t tick, const std::vector<uint32_t> &own) {
    own_[tick % kKept] = own;
    ticks_[tick % kKept] = tick;
    newest_ = tick;
    if (wrong_since_.size() != own.size()) wrong_since_.assign(own.size(), 0);
}

inline const std::vector<uint32_t> *Follower::at(uint32_t tick) const {
    const auto &v = own_[tick % kKept];
    return ticks_[tick % kKept] == tick && v.size() == wrong_since_.size() && !v.empty() ? &v : nullptr;
}

inline std::vector<Follower::Fix> Follower::compare(uint32_t tick, size_t first, const std::vector<uint32_t> &host, uint32_t ram) {
    std::vector<Fix> out;
    const auto *now = at(newest_);
    if (!now || first + host.size() > now->size() || tick + kWindow / 2 + kKept / 2 < newest_ || newest_ + 600 < tick) return out;
    // The host may be a little ahead of this computer; then its page is held against the newest state here.
    const auto *then = at(std::min(tick, newest_));
    if (!then) return out;
    const uint32_t from = std::min(tick, newest_) > kWindow ? std::min(tick, newest_) - kWindow : 0;
    for (size_t i = 0; i < host.size(); ++i) {
        const size_t w = first + i;
        const uint32_t theirs = host[i];
        bool seen = theirs == (*then)[w] || address_like(theirs, ram) || address_like((*now)[w], ram);
        for (uint32_t t = from; !seen && t <= newest_; ++t) if (const auto *v = at(t)) seen = (*v)[w] == theirs;
        if (!seen) {
            // Clocks: near enough is the same.
            float a, b;
            std::memcpy(&a, &theirs, 4); std::memcpy(&b, &(*then)[w], 4);
            const bool numbers = std::isfinite(a) && std::isfinite(b) && std::fabs(a) > 1e-6f && std::fabs(b) > 1e-6f && std::fabs(a) < 1e6f && std::fabs(b) < 1e6f;
            if (numbers && std::fabs(a - b) < .1f) seen = true;
            else if (!wrong_since_[w]) wrong_since_[w] = tick ? tick : 1;
            else if (tick - wrong_since_[w] >= kPatience) {
                uint32_t value = theirs;
                if (numbers && (*now)[w] != (*then)[w]) {
                    float c;
                    std::memcpy(&c, &(*now)[w], 4);
                    c += a - b;
                    std::memcpy(&value, &c, 4);
                }
                out.push_back({w, value});
                wrong_since_[w] = 0;
            }
        }
        if (seen) wrong_since_[w] = 0;
    }
    return out;
}

}  // namespace netplay_referee
