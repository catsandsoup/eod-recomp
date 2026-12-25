#pragma once
// Battle Royale: one life each, the last car running wins. Decides on the host (or alone) when it is over and in which order.
#include "netplay_slot_mask.h"
#include <vector>

namespace battle_royale {
class Referee {
public:
    void reset() { *this = {}; }
    // running: cars that can still drive. True from the moment at most one of them is left.
    bool update(const netplay::SlotMask &running) {
        entered_ |= running;
        if (running.count() > 1) started_ = true;   // the cars appear one after another
        if (!started_) return false;
        for (size_t i = 0; i < entered_.size(); ++i)
            if (entered_[i] && !running[i] && !out_[i]) { out_[i] = true; order_.push_back(static_cast<uint32_t>(i)); }
        return (entered_ & ~out_).count() <= 1;
    }
    bool out(size_t slot) const { return netplay::slot_in(out_, slot); }
    // Slots of a grid of count cars, winner first: who still runs, then the last one out before the first.
    std::vector<uint32_t> places(size_t count) const {
        std::vector<uint32_t> list;
        for (uint32_t i = 0; i < count; ++i) if (netplay::slot_in(entered_, i) && !out(i)) list.push_back(i);
        for (auto it = order_.rbegin(); it != order_.rend(); ++it) if (*it < count) list.push_back(*it);
        for (uint32_t i = 0; i < count; ++i) if (!netplay::slot_in(entered_, i)) list.push_back(i);
        return list;
    }

private:
    netplay::SlotMask entered_, out_;
    std::vector<uint32_t> order_;
    bool started_ = false;
};
}  // namespace battle_royale
