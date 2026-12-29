// The cars a whole field hunts (Gauntlet hearses, Detention buses): who they are, what became of each and which
// hunter goes after which. The one answer for every car count and every number of targets; the console globals
// 0x3CD584 / 0x3CD8F4 only mirror lead(). Plain C++, no console memory, and the same on every computer of an online
// game for the same inputs.
#pragma once

#include "battle_layout.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <vector>

namespace hunt {

enum class Fate : uint8_t { Driving, Wrecked, Home };
enum class Outcome : uint8_t { Running, TargetsWin, HuntersWin };

class Targets {
public:
    static constexpr int kMax = static_cast<int>(battle_layout::kMaxCars);

    void clear() { *this = Targets{}; }

    // `first_human`: the retail target, -1 without one. special(slot): the car already is a hearse / bus; those come
    // first, because online a person can sit in an ordinary car. Then the first person, then the lowest slots, so a
    // field without people or without enough special cars still gets its targets.
    template <class Special>
    void choose(int cars, int want, int first_human, Special &&special) {
        clear();
        cars_ = std::clamp(cars, 0, kMax);
        if (!cars_) return;
        want = std::clamp(want, 1, std::max(1, cars_ - 1));
        const auto add = [&](int slot) {
            if (count_ >= want || has(slot)) return;
            in_[static_cast<size_t>(slot)] = true;
            ++count_;
            if (lead_ < 0) lead_ = slot;
        };
        const bool human = first_human >= 0 && first_human < cars_;
        if (human && special(first_human)) add(first_human);
        for (int i = 0; i < cars_; ++i) if (special(i)) add(i);
        if (human) add(first_human);
        for (int i = 0; i < cars_; ++i) add(i);
        extended_ = lead_ != first_human || count_ > 1;
    }

    bool has(int slot) const { return slot >= 0 && slot < cars_ && in_[static_cast<size_t>(slot)]; }
    int cars() const { return cars_; }
    int count() const { return count_; }
    // More than the retail game knows: several targets, or one picked without a person to take the part.
    bool extended() const { return extended_; }
    // The target the single-target code follows: one that still drives, for as long as it does.
    int lead() const { return lead_; }

    Fate fate(int slot) const { return has(slot) ? fate_[static_cast<size_t>(slot)] : Fate::Driving; }
    bool driving(int slot) const { return has(slot) && fate(slot) == Fate::Driving; }
    // Wrecked and home are final: a hearse hit after the line still got there.
    void settle(int slot, Fate f) {
        if (driving(slot)) fate_[static_cast<size_t>(slot)] = f;
        if (!driving(lead_))
            for (int i = 0; i < cars_; ++i) if (driving(i)) { lead_ = i; break; }
    }
    void restart() { fate_.fill(Fate::Driving); }

    // Over once no target drives. One that got home wins it for all of them.
    Outcome outcome() const {
        bool home = false;
        for (int i = 0; i < cars_; ++i) {
            if (driving(i)) return Outcome::Running;
            home |= has(i) && fate(i) == Fate::Home;
        }
        return home ? Outcome::TargetsWin : Outcome::HuntersWin;
    }

    // able(slot): a computer driver that can still give chase. A hunter keeps its target until that one is settled;
    // free hunters go where the fewest are, and no driving target is left alone while another has two.
    template <class Able>
    void assign_hunters(Able &&able) {
        std::array<int, kMax> load{};
        std::vector<int> free;
        for (int i = 0; i < cars_; ++i) {
            int &q = quarry_[static_cast<size_t>(i)];
            if (has(i) || !able(i)) { q = -1; continue; }
            if (driving(q)) ++load[static_cast<size_t>(q)];
            else { q = -1; free.push_back(i); }
        }
        const auto fewest = [&] {
            int best = -1;
            for (int t = 0; t < cars_; ++t)
                if (driving(t) && (best < 0 || load[static_cast<size_t>(t)] < load[static_cast<size_t>(best)])) best = t;
            return best;
        };
        const auto send = [&](int hunter, int target) {
            quarry_[static_cast<size_t>(hunter)] = target;
            ++load[static_cast<size_t>(target)];
        };
        for (const int h : free) if (const int t = fewest(); t >= 0) send(h, t);
        for (int t = fewest(); t >= 0 && !load[static_cast<size_t>(t)]; t = fewest()) {
            const auto most = std::max_element(load.begin(), load.begin() + cars_) - load.begin();
            if (load[static_cast<size_t>(most)] < 2) break;
            for (int h = cars_ - 1; h >= 0; --h)
                if (quarry_[static_cast<size_t>(h)] == most) { --load[static_cast<size_t>(most)]; send(h, t); break; }
        }
    }
    // Whom this car's driver has in mind: a target thinks of itself, a hunter without orders follows the lead.
    int quarry(int slot) const {
        if (has(slot)) return slot;
        const int q = slot >= 0 && slot < cars_ ? quarry_[static_cast<size_t>(slot)] : -1;
        return driving(q) ? q : lead_;
    }

private:
    static constexpr std::array<int, kMax> nobody() { std::array<int, kMax> a{}; a.fill(-1); return a; }
    std::array<bool, kMax> in_{};
    std::array<Fate, kMax> fate_{};
    std::array<int, kMax> quarry_ = nobody();
    int cars_ = 0, count_ = 0, lead_ = -1;
    bool extended_ = false;
};

}  // namespace hunt
