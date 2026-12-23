#pragma once

#include "paint_uv_domain.h"

#include <cstdint>
#include <mutex>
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

// A design's bumper, rim and cabin textures hang off its body livery, so every place
// that binds a body livery (races, career, split screen, online) carries them.
// Texture ids: local bodies use 32 bits and netplay::livery::gpu_id sets bit 63
// over 60 hash bits, so bit 62 is free to tag a part and bit 61 one without the gloss pass.
constexpr uint64_t kPartLiveryTag = 1ull << 62, kUnglossedLiveryTag = 1ull << 61;

inline uint64_t part_livery_id(uint64_t body, paint_studio::PaintPart part) {
    uint64_t n = body * 16u + static_cast<uint64_t>(part) + 0x9E3779B97F4A7C15ull;
    n = (n ^ (n >> 30)) * 0xBF58476D1CE4E5B9ull;
    n = (n ^ (n >> 27)) * 0x94D049BB133111EBull;
    n ^= n >> 31;
    return (n & (kUnglossedLiveryTag - 1)) | kPartLiveryTag | (paint_studio::is_unglossed(part) ? kUnglossedLiveryTag : 0);
}

class PartLiveries {
public:
    void set(uint64_t body, paint_studio::PaintPart part, bool painted) {
        const std::lock_guard lock(mutex_);
        const uint16_t bit = static_cast<uint16_t>(1u << static_cast<unsigned>(part));
        if (painted) masks_[body] |= bit;
        else if (const auto it = masks_.find(body); it != masks_.end() && !(it->second &= static_cast<uint16_t>(~bit))) masks_.erase(it);
    }
    // 0 = the part keeps its factory texture.
    uint64_t get(uint64_t body, paint_studio::PaintPart part) const {
        const std::lock_guard lock(mutex_);
        const auto it = masks_.find(body);
        return it != masks_.end() && (it->second >> static_cast<unsigned>(part) & 1u) ? part_livery_id(body, part) : 0;
    }
private:
    mutable std::mutex mutex_;
    std::unordered_map<uint64_t, uint16_t> masks_;
};
inline PartLiveries part_liveries;

// The texture a batch drawn under this body livery should use, 0 = factory.
inline uint64_t livery_for_batch(uint64_t body, const char* batch, std::size_t bytes) {
    const auto part = paint_studio::classify_paint_batch(batch, bytes);
    if (part == paint_studio::PaintPart::None) return 0;
    return part == paint_studio::PaintPart::Body ? body : part_liveries.get(body, part);
}

inline bool belongs_to_livery(uint64_t id, uint64_t body) {
    if (!id || !body) return false;
    if (id == body) return true;
    if ((id & (1ull << 63)) || !(id & kPartLiveryTag)) return false;
    for (unsigned part = 2; part < static_cast<unsigned>(paint_studio::PaintPart::Count); ++part)
        if (id == part_livery_id(body, static_cast<paint_studio::PaintPart>(part))) return true;
    return false;
}

} // namespace native_garage
