// paint_ui_tokens.h — Design tokens for the zero-chrome EoD Paint Shop HUD.
// Single source of truth for palette, spacing grid, radii, alpha tiers, and timings.
#pragma once
#include <cstdint>
#include "../../third_party/imgui/imgui.h"

namespace paint_ui::tokens {

// Brand accent: warm tungsten/amber echoing Garage Bay 03 shop lamps.
inline constexpr ImU32 col_amber(int a = 255)       { return IM_COL32(245, 166, 35, a); }
inline constexpr ImU32 col_amber_bright(int a = 255){ return IM_COL32(255, 186, 66, a); }
inline constexpr ImU32 col_amber_deep(int a = 255)  { return IM_COL32(180, 108, 18, a); }

// Neutral gunmetal / cool concrete shadow tones.
inline constexpr ImU32 col_text_primary(int a = 255){ return IM_COL32(244, 245, 247, a); }
inline constexpr ImU32 col_text_muted(int a = 255)  { return IM_COL32(154, 160, 170, a); }
inline constexpr ImU32 col_text_dim(int a = 255)    { return IM_COL32(118, 124, 134, a); }
inline constexpr ImU32 col_shadow(int a = 217)      { return IM_COL32(0, 0, 0, a); }
inline constexpr ImU32 col_scrim(int a = 200)       { return IM_COL32(9, 11, 14, a); }
inline constexpr ImU32 col_glass_tint(int a = 178)  { return IM_COL32(15, 17, 21, a); }
inline constexpr ImU32 col_glass_dark(int a = 210)  { return IM_COL32(11, 13, 17, a); }
inline constexpr ImU32 col_bevel_top(int a = 38)    { return IM_COL32(255, 255, 255, a); }
inline constexpr ImU32 col_border_metal(int a = 56) { return IM_COL32(220, 226, 236, a); }

// Status pills.
inline constexpr ImU32 col_saved_bg(int a = 165)    { return IM_COL32(22, 62, 46, a); }
inline constexpr ImU32 col_saved_fg(int a = 255)    { return IM_COL32(124, 224, 172, a); }
inline constexpr ImU32 col_dirty_bg(int a = 175)    { return IM_COL32(78, 50, 20, a); }
inline constexpr ImU32 col_dirty_fg(int a = 255)    { return IM_COL32(255, 196, 98, a); }

// Controller face-button semantic ring colors.
inline constexpr ImU32 col_btn_a(int a = 255)       { return IM_COL32(76, 217, 100, a); }
inline constexpr ImU32 col_btn_b(int a = 255)       { return IM_COL32(255, 76, 66, a); }
inline constexpr ImU32 col_btn_x(int a = 255)       { return IM_COL32(56, 152, 255, a); }
inline constexpr ImU32 col_btn_y(int a = 255)       { return IM_COL32(255, 190, 59, a); }

// 4/8/12/16px reference grid (1920x1080 canvas units, scaled uniformly by `px`).
inline constexpr float kSpace4  = 4.0f;
inline constexpr float kSpace8  = 8.0f;
inline constexpr float kSpace12 = 12.0f;
inline constexpr float kSpace16 = 16.0f;
inline constexpr float kSpace24 = 24.0f;
inline constexpr float kSpace32 = 32.0f;

// Corner radii & chrome metrics.
inline constexpr float kRadiusPanel  = 10.0f;
inline constexpr float kRadiusSwatch = 6.0f;
inline constexpr float kRadiusPill   = 4.0f;
inline constexpr float kTabSkewPx    = 14.0f;  // ~18 deg slant over 44px tab height

// Animation timing constants (seconds).
inline constexpr float kHoverSpeed   = 14.0f;
inline constexpr float kTabGlide     = 14.0f;
inline constexpr float kPulseSpeed   = 2.6f;   // ~2.4s breathing glow period
inline constexpr float kSwatchPop    = 0.06f;  // 1.00 -> 1.06 focus/hover scale

} // namespace paint_ui::tokens
