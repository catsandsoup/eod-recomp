#include "online_career_state.h"

#include <algorithm>

namespace online_career {

uint64_t NativeCareerProfile::next_stable_car_id() const noexcept {
    uint64_t max_id = 0;
    for (const auto &c : garage) {
        if (c.stable_id > max_id) max_id = c.stable_id;
    }
    return max_id + 1u;
}

NativeOwnedCar &NativeCareerProfile::add_car(uint32_t raw_vehicle_id) {
    NativeOwnedCar car{};
    car.stable_id = next_stable_car_id();
    car.vehicle_id = normalize_career_vehicle_id(raw_vehicle_id);
    garage.push_back(car);
    if (active_car_id == 0) active_car_id = car.stable_id;
    return garage.back();
}

bool NativeCareerProfile::remove_car(uint64_t stable_id) {
    const auto it = std::find_if(garage.begin(), garage.end(),
                                 [stable_id](const NativeOwnedCar &c) { return c.stable_id == stable_id; });
    if (it == garage.end()) return false;
    garage.erase(it);
    if (active_car_id == stable_id) {
        active_car_id = garage.empty() ? 0u : garage.front().stable_id;
    }
    return true;
}

NativeOwnedCar *NativeCareerProfile::find_car(uint64_t stable_id) noexcept {
    for (auto &c : garage) {
        if (c.stable_id == stable_id) return &c;
    }
    return nullptr;
}

const NativeOwnedCar *NativeCareerProfile::find_car(uint64_t stable_id) const noexcept {
    for (const auto &c : garage) {
        if (c.stable_id == stable_id) return &c;
    }
    return nullptr;
}

NativeCareerProfile &active_profile() {
    static NativeCareerProfile profile{};
    return profile;
}

CoopCampaignState &active_campaign() {
    static CoopCampaignState campaign{};
    return campaign;
}

void reset_active_session() {
    active_profile() = NativeCareerProfile{};
    active_campaign() = CoopCampaignState{};
    set_active_save_seq(0);
    set_active(false);
}

}  // namespace online_career
