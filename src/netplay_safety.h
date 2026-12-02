#pragma once
// Wave 3 Phase 2 (RT-21): Crash-proof malformed-packet validator & plain-English
// fallback, 1-click bug report formatter, and lightweight online replay ring buffer.
// Pure C++17 core (zero graphics/audio/SDL/ImGui deps; NFR-5).

#include "netplay_protocol_v3.h"
#include <cstdint>
#include <deque>
#include <string>
#include <vector>

namespace netplay::safety {

struct PacketAuditResult {
    bool ok = false;
    uint8_t kind = 0;
    std::string plain_reason; // Human-readable notice for RT-21 lobby fallback
};

// Strictly validate any raw Wave 3 packet payload (0x40..0x5B) without crashing,
// throwing, or reading out of bounds.
PacketAuditResult validate_v3_packet(uint8_t kind, const uint8_t *data, size_t len);

// Format a compact, privacy-safe 1-click bug report string (RT-21).
std::string format_bug_report(const std::string &version,
                              const std::string &event_name,
                              const std::string &track_name,
                              uint32_t rtt_ms,
                              const std::string &last_error);

// Lightweight 20Hz replay frame ring buffer (capped to 5 minutes = 6000 frames).
struct ReplayFrame {
    uint32_t tick = 0;
    uint8_t slot = 0;
    float pos[3] = {};
    float yaw = 0.0f;
    float speed = 0.0f;
    uint8_t damage_stage = 0;
};

class ReplayRecorder {
public:
    static constexpr size_t kMaxFrames = 6000;
    void clear() { frames_.clear(); }
    void push(const ReplayFrame &f);
    size_t size() const { return frames_.size(); }
    const std::deque<ReplayFrame> &frames() const { return frames_; }
private:
    std::deque<ReplayFrame> frames_;
};

} // namespace netplay::safety
