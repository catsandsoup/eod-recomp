#pragma once

#include "career_upgrades.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

namespace native_garage::mechanical {

// A decoded catalog record, independent of the asset reader and renderer.
struct Upgrade {
    uint32_t key = 0;
    uint32_t category = 0;
    int cost = 0;
    std::string name;
    std::string detail;
    std::array<float,17> delta{};
};

inline const Upgrade* find(const std::vector<Upgrade>& catalog, uint32_t key) {
    const auto it = std::find_if(catalog.begin(), catalog.end(), [key](const Upgrade& upgrade) { return upgrade.key == key; });
    return it == catalog.end() ? nullptr : &*it;
}

inline int installed_index(const eod::CDBupgr& state, uint32_t id, uint32_t category) {
    for (uint32_t i = 0; i < state.part_count && i < std::size(state.parts); ++i) {
        const auto& part = state.parts[i];
        if (part.car_idx == id && part.category == category) return static_cast<int>(i);
    }
    return -1;
}

inline bool quote(const eod::CDBupgr& state, int slot, const std::vector<Upgrade>& catalog,
                  const Upgrade& desired, bool allow_swap, bool free_swap, int& net, std::string& reason) {
    if (slot < 0 || slot >= 4 || static_cast<uint32_t>(slot) >= state.car_count ||
        state.car_count > 4 || state.part_count > std::size(state.parts) ||
        state.cars[slot].vehicle_id > 127 || desired.key > 127 || desired.category > 127 || desired.cost < 0) {
        reason = "Invalid vehicle or parts inventory";
        return false;
    }
    const uint32_t id = state.cars[slot].vehicle_id;
    net = desired.cost;
    const int existing = installed_index(state, id, desired.category);
    if (existing >= 0) {
        const auto old_key = state.parts[existing].part_id;
        if (old_key == desired.key) { reason = "Already installed"; return false; }
        if (!allow_swap) { reason = "An upgrade in this category is already installed"; return false; }
        const Upgrade* old = find(catalog, old_key);
        if (!old || old->category != desired.category || old->cost < 0) { reason = "Installed upgrade identity cannot be resolved"; return false; }
        net -= free_swap ? old->cost : static_cast<int>(old->cost * 0.75);
    } else if (state.part_count >= std::size(state.parts)) {
        reason = "Parts inventory is full";
        return false;
    }
    const int64_t balance = static_cast<int64_t>(state.money) - net;
    if (balance < 0 || balance > std::numeric_limits<int32_t>::max()) {
        reason = "Insufficient funds or unsupported balance";
        return false;
    }
    reason.clear();
    return true;
}

// Apply only after a successful quote and finite tuning result. All reads and
// validation happen before modifying the selected owner, cash or inventory.
inline bool apply(eod::CDBupgr& state, int slot, const std::vector<Upgrade>& catalog, uint32_t key,
                  bool allow_swap, bool free_swap, std::string& error) {
    const Upgrade* desired = find(catalog, key);
    if (!desired) { error = "Part is not compatible with this vehicle."; return false; }
    int cost = 0;
    if (!quote(state, slot, catalog, *desired, allow_swap, free_swap, cost, error)) return false;
    const uint32_t vehicle_id = state.cars[slot].vehicle_id;
    const int existing = installed_index(state, vehicle_id, desired->category);
    const Upgrade* old = existing >= 0 ? find(catalog, state.parts[existing].part_id) : nullptr;
    auto& tuning = state.cars[slot].tuning;
    std::array<float, 19> fields{};
    static_assert(sizeof(fields) == sizeof(tuning));
    std::memcpy(fields.data(), &tuning, sizeof(tuning));
    for (size_t i = 0; i < desired->delta.size(); ++i) {
        const float value = fields[i + 1] + desired->delta[i] - (old ? old->delta[i] : 0.0f);
        if (!std::isfinite(value)) { error = "Invalid tuning result for this upgrade."; return false; }
        fields[i + 1] = value;
    }
    std::memcpy(&tuning, fields.data(), sizeof(tuning));
    const eod::CDBPartEntry installed{static_cast<uint8_t>(key), static_cast<uint8_t>(vehicle_id), 0,
                                     static_cast<uint8_t>(desired->category)};
    if (existing >= 0) state.parts[existing] = installed;
    else state.parts[state.part_count++] = installed;
    state.money = static_cast<int32_t>(static_cast<int64_t>(state.money) - cost);
    error.clear();
    return true;
}

} // namespace native_garage::mechanical
