// hud_trace.h - UI/HUD layer presentation tracer (BUG-013 HUD flicker RCA).
//
// The native 2D HUD (KIND_HUD) is drawn into the display buffer (FBP 0) AFTER the
// per-frame display-history copy (0x1180 -> FBP 0). Any present that composes FBP 0
// between that copy and the end of the frame's HUD draws shows the new 3D image
// without (or with a partial) HUD. This tracer classifies every swapchain present
// against the GS-thread event order so a flicker is a counted, logged predicate
// rather than a visual impression.
//
// Env:
//   EOD_HUD_TRACE=1        per-second summary line  "[hudtrace] ..."
//   EOD_HUD_TRACE=2        + one line per present    "[hudtrace] present ..."
//   EOD_HUD_TRACE_SHOTS=d  read back every present at 1x, diff each redraw against the
//                          last fresh present; dump PPMs of mismatching pairs into d
//   EOD_HUD_TRACE_SHOTS_MAX=n  cap on dumped pairs (default 24)
//
// All entry points are called on the GS worker thread (run_cmds / show()).
#pragma once
#include <cstdint>

namespace hud_trace {

// Pure classification state (unit tested: tools/tests/hud_trace_test.cpp).
struct State {
    // current (in-flight) GS frame
    uint32_t hud_before_copy = 0;  // KIND_HUD objects before the display copy
    uint32_t hud_after_copy = 0;   // KIND_HUD objects after the display copy (drawn into FBP 0)
    bool copied = false;           // display copy already executed this frame
    // last completed frame
    uint32_t prev_hud_after_copy = 0;
    // totals
    uint64_t frames = 0, presents = 0, fresh = 0, redraws = 0;
    uint64_t redraw_midframe = 0;     // redraw after this frame's copy (new 3D in FBP 0)
    uint64_t redraw_hudless = 0;      // ... with 0 of the expected HUD objects drawn
    uint64_t redraw_hud_partial = 0;  // ... with some but not all HUD objects drawn
    uint64_t fresh_hudless = 0;       // fresh present of a frame with no post-copy HUD while the previous had one
    uint64_t copies_ok = 0, copy_fallbacks = 0, history_off_presents = 0;
    uint64_t hud_objects = 0;

    enum Kind : int { FRESH_OK = 0, FRESH_HUDLESS, REDRAW_COMPLETE, REDRAW_MIDFRAME_PARTIAL, REDRAW_MIDFRAME_HUDLESS,
                      REDRAW_MIDFRAME_OK };

    void hud_object() {
        ++hud_objects;
        if (copied) ++hud_after_copy; else ++hud_before_copy;
    }
    void display_copy(bool ok) {
        if (ok) { ++copies_ok; copied = true; }
        else ++copy_fallbacks;
    }
    // Classify one present. history = the display reads the FBP 0 history surface.
    int present(bool is_fresh, bool history) {
        ++presents;
        if (!history) ++history_off_presents;
        if (is_fresh) {
            ++fresh;
            if (copied && hud_after_copy == 0 && prev_hud_after_copy > 0) { ++fresh_hudless; return FRESH_HUDLESS; }
            return FRESH_OK;
        }
        ++redraws;
        if (!copied || !history) return REDRAW_COMPLETE;  // FBP 0 still holds the last finished frame
        ++redraw_midframe;
        if (prev_hud_after_copy == 0) return REDRAW_MIDFRAME_OK;
        if (hud_after_copy == 0) { ++redraw_hudless; return REDRAW_MIDFRAME_HUDLESS; }
        if (hud_after_copy < prev_hud_after_copy) { ++redraw_hud_partial; return REDRAW_MIDFRAME_PARTIAL; }
        return REDRAW_MIDFRAME_OK;
    }
    void frame_end() {
        ++frames;
        if (copied) prev_hud_after_copy = hud_after_copy;
        hud_before_copy = hud_after_copy = 0;
        copied = false;
    }
};

const char *kind_name(int kind);

int level();  // 0 off, 1 summary, 2 per present
inline bool enabled() { return level() > 0; }
const char *shots_dir();  // nullptr unless EOD_HUD_TRACE_SHOTS is set

// GS-thread hooks (no-ops unless enabled)
void on_hud_object();
void on_display_copy(bool ok);
// returns the classification kind (or -1 when disabled)
int on_present(bool fresh, bool history, uint32_t display_fbp, bool native_target_source);
void on_frame_end(uint64_t frame);

// Pixel evidence (EOD_HUD_TRACE_SHOTS): rgba w x h image of what was just presented.
void on_present_pixels(int kind, bool fresh, const uint32_t *rgba, int w, int h);

}  // namespace hud_trace
