#pragma once

#include <cstdint>
#include <unordered_map>

namespace native_garage {

// Render identity belongs to the vehicle instance. A stock car and two owners
// of the same cooked model can all submit the shared geometry independently.
class InstanceAppearances {
public:
    void set(uint32_t owner, uint64_t livery) {
        if (!owner) return;
        if (livery) ids_[owner] = livery;
        else ids_.erase(owner);
    }
    void erase(uint32_t owner, uint64_t expected) {
        const auto it = ids_.find(owner);
        if (it != ids_.end() && it->second == expected) ids_.erase(it);
    }
    uint64_t get(uint32_t owner) const {
        const auto it = ids_.find(owner);
        return it == ids_.end() ? 0 : it->second;
    }
private:
    std::unordered_map<uint32_t, uint64_t> ids_;
};

// Submission scope is captured by the render queue at record creation, before
// buckets are sorted or rendered on another thread. An explicit stock value (0)
// must override a shared-model fallback for cars without custom artwork.
// Only the live editor texture receives the inspection light. Both values
// are set on the game thread before its sorted vehicle records are emitted.
struct InspectionLight {
    uint64_t livery = 0;
    float diffuse[3] = {1,1,1};
    float ambient[3] = {1,1,1};
};
inline thread_local InspectionLight inspection_light;

struct SubmissionAppearance {
    bool active = false;
    uint64_t livery_id = 0;
};
inline thread_local SubmissionAppearance current_submission_appearance;

class AppearanceScope {
public:
    explicit AppearanceScope(uint64_t livery) : previous_(current_submission_appearance) {
        current_submission_appearance = {true, livery};
    }
    ~AppearanceScope() { current_submission_appearance = previous_; }
    AppearanceScope(const AppearanceScope&) = delete;
    AppearanceScope& operator=(const AppearanceScope&) = delete;
private:
    SubmissionAppearance previous_;
};

inline uint64_t appearance_for_submission(uint64_t model_binding) {
    return current_submission_appearance.active ? current_submission_appearance.livery_id : model_binding;
}

} // namespace native_garage
