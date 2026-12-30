// When a derby is over, played out for every field: with humans, without any, and with nobody left standing.
#include "derby_rules.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>

int main() {
    int bad = 0;
    const auto check = [&](bool ok, const char *what, int a, int b) { if (!ok && bad++ < 20) std::printf("FAIL %s (%d, %d)\n", what, a, b); };
    std::mt19937 rng(5);
    for (int cars = 2; cars <= 128; ++cars)
        for (int humans : {0, 1, 4}) {
            if (humans > cars) continue;
            std::vector<int> order(static_cast<size_t>(cars));
            std::iota(order.begin(), order.end(), 0);
            std::shuffle(order.begin(), order.end(), rng);
            derby::Field f{cars, 0, humans, humans};
            check(!derby::over(f), "over before anybody is out", cars, humans);
            while (!derby::over(f) && f.out < cars) f.humans_alive -= order[static_cast<size_t>(f.out++)] < humans;
            if (!humans) check(f.out == cars - 1, "a field without humans does not play to its last car", cars, f.out);
            else check(f.humans_alive == 0 || f.out == cars - 1, "ends with a human and rivals left", cars, f.out);
        }
    check(derby::over({10, 10, 0, 0}), "all out at once is over too", 10, 10);
    // The survivors get their point and nobody else anything: no wreck is made up.
    const std::array<bool, 6> out{true, false, true, false, true, true};
    std::array<int32_t, 6> score{3, 1, 0, 0, 2, 5};
    derby::reward_survivors(out, score);
    check(score == std::array<int32_t, 6>{3, 2, 0, 1, 2, 5}, "points", score[1], score[3]);
    std::printf("%d failures\n", bad);
    return bad != 0;
}
