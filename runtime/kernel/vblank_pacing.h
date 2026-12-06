// vblank_pacing.h - deterministic VBlank debt-cap and post-stall resync helpers (BUG-004).
#pragma once
#include <cstdint>

// Maximum missed VBlanks allowed to run as immediate catchup before resyncing
// to wall-clock time. Capping at 1 guarantees at most 1 catchup frame (<= 2
// consecutive zero-sleep VBlanks) while preserving exact 1.0x pacing on minor
// sub-frame jitter.
inline constexpr uint64_t kMaxVblankCatchupFrames = 1;

// Advance next_vblank_us when now >= next_vblank_us.
// Returns true if another VBlank is already due (catchup frame).
inline bool vblank_schedule_advance(uint64_t now, uint64_t period_us,
                                    uint64_t &next_vblank_us,
                                    bool *did_resync = nullptr) {
    next_vblank_us += period_us;
    if (now > next_vblank_us + kMaxVblankCatchupFrames * period_us) {
        next_vblank_us = now + period_us;
        if (did_resync) *did_resync = true;
        return false;
    }
    if (did_resync) *did_resync = false;
    return next_vblank_us <= now;
}

// Resync next_vblank_us after gs_vblank() / presentation completes so a long
// GPU/swapchain stall never triggers a zero-sleep catchup burst on subsequent
// service_events() calls.
inline bool vblank_resync_after_stall(uint64_t after_gs_us, uint64_t period_us,
                                      uint64_t &next_vblank_us) {
    if (after_gs_us > next_vblank_us + kMaxVblankCatchupFrames * period_us) {
        next_vblank_us = after_gs_us + period_us;
        return true;
    }
    return false;
}
