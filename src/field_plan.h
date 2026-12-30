// Who hunts and who is hunted when the setup says so (match_rules::Rules::role, hunted_car, other_car): a free choice
// of side and car model for every seat of Gauntlet and Detention. Pure, and the same on every computer for the same grid.
#pragma once

#include <algorithm>
#include <vector>

namespace field_plan {

enum Role : int { kUsual, kHunted, kHunters, kRoles };   // the side of the people

// person(i): somebody plays in seat i. first: the seat of the host, or of player 1.
//   kUsual    the first person is hunted, computer drivers fill up the rest
//   kHunted   everybody who plays is hunted, also when that is more than `want`
//   kHunters  nobody who plays is, as long as there is a computer driver to hunt
template <class Person>
std::vector<bool> hunted_seats(int cars, int want, int role, int first, Person &&person) {
    std::vector<bool> in(static_cast<size_t>(std::max(cars, 0)), false);
    if (cars < 1) return in;
    want = std::clamp(want, 1, std::max(1, cars - 1));
    int n = 0;
    const auto add = [&](int i, int most) {
        if (i < 0 || i >= cars || in[static_cast<size_t>(i)] || n >= most) return;
        in[static_cast<size_t>(i)] = true;
        ++n;
    };
    const auto all = [&](bool people, int most) { for (int i = 0; i < cars; ++i) if (bool(person(i)) == people) add(i, most); };
    if (role == kHunted) all(true, std::max(1, cars - 1));
    if (role == kUsual) add(first, want);
    all(false, want);
    if (role != kHunters || !n) all(true, role == kHunters ? 1 : want);   // too few computer drivers
    return in;
}

// The running event's, set when its grid is made; empty: who is hunted goes by the car, as in the original.
inline std::vector<bool> &seats() { static std::vector<bool> s; return s; }
inline bool chosen() { return !seats().empty(); }
inline bool hunted(int seat) { return seat >= 0 && seat < static_cast<int>(seats().size()) && seats()[static_cast<size_t>(seat)]; }

}  // namespace field_plan
