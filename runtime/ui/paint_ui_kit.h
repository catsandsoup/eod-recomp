// paint_ui_kit.h — Zero-chrome resolution-independent ImDrawList widgets
// matching the approved Garage Bay 03 Paint Shop visual direction.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include "../../third_party/imgui/imgui.h"
#include "paint_ui_anim.h"
#include "paint_ui_tokens.h"

namespace paint_ui::kit {

inline ImU32 with_alpha(ImU32 col, float factor) {
    const int a = std::clamp(int(((col >> 24) & 0xFFu) * factor), 0, 255);
    return (col & 0x00FFFFFFu) | (uint32_t(a) << 24);
}

// Feathered gradient scrim fading smoothly to 0 alpha into the 3D garage bay.
inline void DrawFeatheredScrimRect(ImDrawList *dl, ImVec2 a, ImVec2 b,
                                   ImU32 tl, ImU32 tr, ImU32 br, ImU32 bl) {
    dl->AddRectFilledMultiColor(a, b, tl, tr, br, bl);
}

// Crisp shadowed text with optional soft warm-amber optical bloom pass.
inline void DrawShadowedText(ImDrawList *dl, ImFont *font, float font_size, ImVec2 pos,
                             ImU32 col, const char *text, float px, bool glow = false) {
    if (!text || !*text) return;
    if (glow) {
        const ImU32 gc = tokens::col_amber_bright(55);
        const float o = 1.5f * px;
        dl->AddText(font, font_size, {pos.x - o, pos.y}, gc, text);
        dl->AddText(font, font_size, {pos.x + o, pos.y}, gc, text);
        dl->AddText(font, font_size, {pos.x, pos.y - o}, gc, text);
        dl->AddText(font, font_size, {pos.x, pos.y + o}, gc, text);
    }
    dl->AddText(font, font_size, {pos.x + 1.0f * px, pos.y + 1.5f * px}, tokens::col_shadow(210), text);
    dl->AddText(font, font_size, pos, col, text);
}

// Architectural dotted amber crosshair rules framing the header crest/title.
inline void DrawCrosshairRules(ImDrawList *dl, ImVec2 a, ImVec2 b, float px) {
    const ImU32 line_col = tokens::col_amber(115);
    const ImU32 tick_col = tokens::col_amber_bright(155);
    const float dash = 4.0f * px, gap = 4.0f * px;
    auto hdashed = [&](float x0, float x1, float y) {
        for (float x = x0; x < x1; x += dash + gap)
            dl->AddLine({x, y}, {std::min(x + dash, x1), y}, line_col, 1.0f * px);
    };
    auto vdashed = [&](float x, float y0, float y1) {
        for (float y = y0; y < y1; y += dash + gap)
            dl->AddLine({x, y}, {x, std::min(y + dash, y1)}, line_col, 1.0f * px);
    };
    hdashed(a.x - 14.0f * px, b.x + 18.0f * px, a.y);
    hdashed(a.x - 14.0f * px, b.x + 18.0f * px, b.y);
    vdashed(a.x, a.y - 10.0f * px, b.y + 10.0f * px);
    vdashed(b.x, a.y - 10.0f * px, b.y + 10.0f * px);
    const float c = 4.0f * px;
    for (const ImVec2 pt : {ImVec2{a.x, a.y}, ImVec2{b.x, a.y}, ImVec2{a.x, b.y}, ImVec2{b.x, b.y}}) {
        dl->AddLine({pt.x - c, pt.y}, {pt.x + c, pt.y}, tick_col, 1.5f * px);
        dl->AddLine({pt.x, pt.y - c}, {pt.x, pt.y + c}, tick_col, 1.5f * px);
    }
}

// 4-layer frosted glass panel:
//  1) Soft outer drop shadow (multi-pass decaying rounded rects)
//  2) Real blurred backdrop texture (screen-space UVs) + translucent dark glass tint
//  3) 1px top/left inner specular bevel + faint vertical sheen gradient
//  4) 1px outer metallic hairline
inline void DrawGlassPanel(ImDrawList *dl, ImVec2 a, ImVec2 b, float radius, float px,
                           float screen_w, float screen_h, uint32_t blur_tex_id) {
    // Layer 1: soft outer drop shadow
    for (int i = 4; i >= 1; --i) {
        const float e = float(i) * 4.0f * px;
        const int alpha = 12 + (5 - i) * 14;
        dl->AddRectFilled({a.x - e, a.y - e * 0.5f + 3.0f * px},
                          {b.x + e, b.y + e + 4.0f * px},
                          IM_COL32(0, 0, 0, alpha), radius + e * 0.6f);
    }
    // Layer 2: blurred live backdrop + translucent dark charcoal tint
    if (blur_tex_id != 0 && screen_w > 1.0f && screen_h > 1.0f) {
        const ImVec2 uv0{std::clamp(a.x / screen_w, 0.0f, 1.0f), std::clamp(a.y / screen_h, 0.0f, 1.0f)};
        const ImVec2 uv1{std::clamp(b.x / screen_w, 0.0f, 1.0f), std::clamp(b.y / screen_h, 0.0f, 1.0f)};
        dl->AddImageRounded(static_cast<ImTextureID>(blur_tex_id), a, b, uv0, uv1,
                            IM_COL32(255, 255, 255, 240), radius);
    }
    dl->AddRectFilled(a, b, tokens::col_glass_tint(blur_tex_id ? 168 : 206), radius);
    // Faint vertical glass sheen
    dl->AddRectFilledMultiColor({a.x + 2.0f * px, a.y + 1.0f * px},
                                {b.x - 2.0f * px, a.y + (b.y - a.y) * 0.42f},
                                IM_COL32(255, 255, 255, 16), IM_COL32(255, 255, 255, 16),
                                IM_COL32(255, 255, 255, 0),  IM_COL32(255, 255, 255, 0));
    // Layer 3: 1px inner top/left specular bevel
    dl->AddLine({a.x + radius, a.y + 1.0f * px}, {b.x - radius, a.y + 1.0f * px},
                tokens::col_bevel_top(46), 1.0f * px);
    dl->AddLine({a.x + 1.0f * px, a.y + radius}, {a.x + 1.0f * px, b.y - radius},
                tokens::col_bevel_top(26), 1.0f * px);
    // Layer 4: outer metallic hairline
    dl->AddRect(a, b, tokens::col_border_metal(68), radius, 0, 1.0f * px);
}

// Crisp glossy paint swatch with diagonal specular sheen, inner dark edge, and
// breathing glowing double amber outline when active/selected/focused.
inline void DrawGlossySwatch(ImDrawList *dl, ImVec2 a, ImVec2 b, uint32_t rgba,
                             float px, bool selected, bool hovered, bool focused,
                             const WidgetAnim &anim, float glow_pulse) {
    const float cx = (a.x + b.x) * 0.5f, cy = (a.y + b.y) * 0.5f;
    const float hw = (b.x - a.x) * 0.5f * anim.scale;
    const float hh = (b.y - a.y) * 0.5f * anim.scale;
    const ImVec2 sa{cx - hw, cy - hh}, sb{cx + hw, cy + hh};
    const float r = tokens::kRadiusSwatch * px;

    // Drop shadow under swatch tile
    dl->AddRectFilled({sa.x, sa.y + 2.0f * px}, {sb.x, sb.y + 3.0f * px}, IM_COL32(0, 0, 0, 125), r);

    // Outer amber bloom on active/focused/hovered swatch
    const float emphasis = std::max({selected ? 1.0f : 0.0f, anim.focus, anim.hover * 0.7f});
    if (emphasis > 0.02f) {
        const float gp = selected ? glow_pulse : 1.0f;
        for (int i = 3; i >= 1; --i) {
            const float e = float(i) * 3.0f * px;
            const int ga = int((26 + (4 - i) * 24) * emphasis * gp);
            dl->AddRect({sa.x - e, sa.y - e}, {sb.x + e, sb.y + e},
                        tokens::col_amber_bright(ga), r + e * 0.6f, 0, 2.0f * px);
        }
    }

    // Swatch base fill
    const ImU32 base = IM_COL32((rgba >> 24) & 0xFFu, (rgba >> 16) & 0xFFu, (rgba >> 8) & 0xFFu, 255);
    dl->AddRectFilled(sa, sb, base, r);

    // Top-half diagonal glossy clearcoat sheen (gives metallic/enamel bead feel)
    const float mid_y = sa.y + (sb.y - sa.y) * 0.52f;
    dl->AddRectFilledMultiColor({sa.x + 1.0f * px, sa.y + 1.0f * px}, {sb.x - 1.0f * px, mid_y},
                                IM_COL32(255, 255, 255, 68), IM_COL32(255, 255, 255, 18),
                                IM_COL32(255, 255, 255, 0),  IM_COL32(255, 255, 255, 12));
    // Bottom subtle depth darkening
    dl->AddRectFilledMultiColor({sa.x + 1.0f * px, mid_y}, {sb.x - 1.0f * px, sb.y - 1.0f * px},
                                IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0),
                                IM_COL32(0, 0, 0, 62), IM_COL32(0, 0, 0, 42));

    // Inner dark edge for crisp tile separation
    dl->AddRect(sa, sb, IM_COL32(0, 0, 0, 120), r, 0, 1.0f * px);

    // Double-bordered glowing active outline
    if (selected || focused) {
        const float gp = selected ? glow_pulse : 0.92f;
        dl->AddRect({sa.x - 2.0f * px, sa.y - 2.0f * px}, {sb.x + 2.0f * px, sb.y + 2.0f * px},
                    tokens::col_amber_bright(int(245 * gp)), r + 1.5f * px, 0, 2.0f * px);
        dl->AddRect({sa.x + 1.0f * px, sa.y + 1.0f * px}, {sb.x - 1.0f * px, sb.y - 1.0f * px},
                    IM_COL32(255, 248, 224, int(190 * gp)), std::max(1.0f, r - 1.0f * px), 0, 1.0f * px);
    } else if (hovered) {
        dl->AddRect({sa.x - 1.0f * px, sa.y - 1.0f * px}, {sb.x + 1.0f * px, sb.y + 1.0f * px},
                    IM_COL32(255, 232, 178, 175), r + 1.0f * px, 0, 1.5f * px);
    }
}

// Skewed parallelogram helper for AAA motorsport tabs.
inline void AddSkewedQuad(ImDrawList *dl, float x, float y, float w, float h, float skew, ImU32 col) {
    const ImVec2 pts[4] = {{x + skew, y}, {x + w + skew, y}, {x + w, y + h}, {x, y + h}};
    dl->AddConvexPolyFilled(pts, 4, col);
}

// Vector color-ringed controller button glyph (resolution-independent at 720p-5K).
inline void DrawFaceButtonGlyph(ImDrawList *dl, ImFont *font, float font_size,
                                ImVec2 center, float radius, ImU32 ring_col, const char *letter, float px) {
    dl->AddCircleFilled({center.x, center.y + 1.5f * px}, radius + 1.0f * px, IM_COL32(0, 0, 0, 150), 24);
    dl->AddCircleFilled(center, radius, IM_COL32(20, 24, 30, 225), 24);
    dl->AddCircle(center, radius, ring_col, 24, 2.0f * px);
    const ImVec2 ts = font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, letter);
    dl->AddText(font, font_size, {center.x - ts.x * 0.5f, center.y - ts.y * 0.5f}, ring_col, letter);
}

// Vector capsule bumper / keycap glyph (`LB`, `RB`, `Q`, `E`, `ESC`, `RMB`).
inline float DrawCapsuleGlyph(ImDrawList *dl, ImFont *font, float font_size,
                              ImVec2 pos, const char *label, float px, bool active_tint = false) {
    const ImVec2 ts = font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, label);
    const float w = std::max(34.0f * px, ts.x + 14.0f * px);
    const float h = 24.0f * px;
    const ImVec2 b{pos.x + w, pos.y + h};
    const float r = 5.0f * px;
    dl->AddRectFilled({pos.x, pos.y + 1.5f * px}, {b.x, b.y + 1.5f * px}, IM_COL32(0, 0, 0, 150), r);
    dl->AddRectFilled(pos, b, active_tint ? tokens::col_amber_deep(165) : IM_COL32(26, 30, 36, 220), r);
    dl->AddRect(pos, b, active_tint ? tokens::col_amber_bright(220) : IM_COL32(190, 198, 210, 175), r, 0, 1.2f * px);
    dl->AddLine({pos.x + r, pos.y + 1.0f * px}, {b.x - r, pos.y + 1.0f * px}, IM_COL32(255, 255, 255, 55), 1.0f * px);
    dl->AddText(font, font_size, {pos.x + (w - ts.x) * 0.5f, pos.y + (h - ts.y) * 0.5f},
                tokens::col_text_primary(245), label);
    return w;
}

// Vector Right-Stick orbit glyph (`RS` inside circular directional arc).
inline void DrawStickOrbitGlyph(ImDrawList *dl, ImFont *font, float font_size,
                                ImVec2 center, float radius, float px) {
    dl->AddCircleFilled(center, radius, IM_COL32(20, 24, 30, 220), 24);
    dl->AddCircle(center, radius, IM_COL32(195, 202, 214, 195), 24, 1.5f * px);
    dl->PathClear();
    dl->PathArcTo(center, radius + 3.0f * px, -2.5f, -0.6f, 12);
    dl->PathStroke(tokens::col_amber(210), 0, 1.4f * px);
    const ImVec2 ts = font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, "RS");
    dl->AddText(font, font_size, {center.x - ts.x * 0.5f, center.y - ts.y * 0.5f},
                tokens::col_text_primary(240), "RS");
}

// Bottom feathered prompt ribbon with full-width 1px horizon hairline peaking
// warm amber at horizontal center and fading smoothly to 0% alpha at edges.
inline void DrawHorizonHairline(ImDrawList *dl, float x0, float x1, float y, float px, float glow_pulse) {
    const float mid = (x0 + x1) * 0.5f;
    const ImU32 fade = IM_COL32(245, 166, 35, 0);
    const ImU32 peak = tokens::col_amber_bright(int(215 * glow_pulse));
    const ImU32 soft = tokens::col_amber(int(55 * glow_pulse));
    // Soft bloom halo directly along the center hairline
    dl->AddRectFilledMultiColor({x0, y - 3.0f * px}, {mid, y + 3.0f * px}, fade, soft, soft, fade);
    dl->AddRectFilledMultiColor({mid, y - 3.0f * px}, {x1, y + 3.0f * px}, soft, fade, fade, soft);
    // Crisp 1px horizon line
    dl->AddRectFilledMultiColor({x0, y}, {mid, y + 1.2f * px}, fade, peak, peak, fade);
    dl->AddRectFilledMultiColor({mid, y}, {x1, y + 1.2f * px}, peak, fade, fade, peak);
}

} // namespace paint_ui::kit
