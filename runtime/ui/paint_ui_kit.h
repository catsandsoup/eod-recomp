// paint_ui_kit.h — Zero-chrome resolution-independent ImDrawList widgets
// matching the approved Garage Bay 03 Paint Shop visual direction.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <string_view>
#include "../../third_party/imgui/imgui.h"
#include "paint_ui_anim.h"
#include "paint_ui_tokens.h"

namespace paint_ui::kit {

inline ImU32 with_alpha(ImU32 col, float factor) {
    const int a = std::clamp(int(((col >> 24) & 0xFFu) * factor), 0, 255);
    return (col & 0x00FFFFFFu) | (uint32_t(a) << 24);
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

// 4-layer frosted glass panel:
//  1) Soft outer drop shadow (multi-pass decaying rounded rects)
//  2) Real blurred backdrop texture (screen-space UVs) + translucent dark glass tint
//  3) 1px top/left inner specular bevel + faint vertical sheen gradient
//  4) 1px outer metallic hairline
inline void DrawGlassPanel(ImDrawList *dl, ImVec2 a, ImVec2 b, float radius, float px,
                           float screen_w, float screen_h, uint32_t blur_tex_id) {
    for (int i = 3; i >= 1; --i) {
        const float e = float(i) * 6.0f * px;
        dl->AddRectFilled({a.x - e, a.y - e * 0.5f}, {b.x + e, b.y + e}, IM_COL32(0, 0, 0, 34), radius + e * 0.6f);
    }
    if (blur_tex_id != 0 && screen_w > 1.0f && screen_h > 1.0f) {
        const ImVec2 uv0{std::clamp(a.x / screen_w, 0.0f, 1.0f), std::clamp(a.y / screen_h, 0.0f, 1.0f)};
        const ImVec2 uv1{std::clamp(b.x / screen_w, 0.0f, 1.0f), std::clamp(b.y / screen_h, 0.0f, 1.0f)};
        dl->AddImageRounded(static_cast<ImTextureID>(blur_tex_id), a, b, uv0, uv1, IM_COL32_WHITE, radius);
    }
    dl->AddRectFilled(a, b, IM_COL32(18, 22, 28, blur_tex_id ? 226 : 246), radius);
    dl->AddRect(a, b, IM_COL32(56, 65, 79, 255), radius, 0, 1.2f * px);
}

// Crisp glossy paint swatch with diagonal specular sheen, inner dark edge, and
// breathing glowing double amber outline when active/selected/focused.
inline void DrawGlossySwatch(ImDrawList *dl, ImVec2 a, ImVec2 b, uint32_t rgba,
                             float px, bool selected, bool hovered, bool focused,
                             const WidgetAnim &anim, float glow_pulse, uint32_t enamel_tex_id = 0) {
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

    if (enamel_tex_id)
        dl->AddImageRounded(static_cast<ImTextureID>(enamel_tex_id), sa, sb, {0, 0}, {1, 1},
                            base, r);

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

// Shared chrome for normal action, selected, primary and destructive controls.
enum class ControlTone { Neutral, Primary, Saved, Destructive };
inline void DrawControlFace(ImDrawList *dl, ImVec2 a, ImVec2 b, float px,
                            ControlTone tone, bool enabled, bool hovered, bool pressed, bool selected) {
    const float radius=7.f*px,opacity=enabled?1.f:.45f;
    const bool warm=tone==ControlTone::Primary||tone==ControlTone::Saved,lit=enabled&&(hovered||pressed);
    if(warm) {
        dl->AddRectFilled(a,b,with_alpha(lit?IM_COL32(255,190,104,255):IM_COL32(255,171,71,255),opacity),radius);
        dl->AddRectFilled({a.x,(a.y+b.y)*.5f},b,with_alpha(IM_COL32(242,143,36,110),opacity),radius,ImDrawFlags_RoundCornersBottom);
        return;
    }
    const ImU32 fill=tone==ControlTone::Destructive?(lit?IM_COL32(96,44,38,255):IM_COL32(62,30,28,255)):
        lit?IM_COL32(43,51,63,255):selected?IM_COL32(48,40,29,255):IM_COL32(27,33,41,255);
    dl->AddRectFilled(a,b,with_alpha(fill,opacity),radius);
    const ImU32 edge=selected||lit?IM_COL32(255,171,71,255):tone==ControlTone::Destructive?IM_COL32(150,78,68,255):IM_COL32(56,65,79,255);
    dl->AddRect(a,b,with_alpha(edge,opacity),radius,0,(selected?2.2f:1.2f)*px);
}

// Representative catalog art, keyed by category because available upgrades vary by car.
inline void DrawPartTile(ImDrawList *dl, ImVec2 a, float side, std::string_view category, uint32_t atlas) {
    constexpr std::string_view categories[]={"Engine","Suspension","Weight / aero","Brakes","Chassis reinforcement","Stock assembly"};
    for(int i=0;i<6;++i)if(categories[i]==category&&atlas){
        const float x=i%3,y=i/3;
        const float left=i==4?.968f:x+.006f;
        const float right=i==3?.953f:x+.994f;
        dl->AddImageRounded(static_cast<ImTextureID>(atlas),a,{a.x+side,a.y+side},
            {left/3,(y+.01f)/2},{right/3,(y+.99f)/2},IM_COL32_WHITE,side*.08f);
        break;
    }
}

// The material atlas has three rows of three. Keep filtering inside each sample.
inline void DrawMaterialTile(ImDrawList *dl, ImVec2 a, ImVec2 b, int index,
                             ImU32 tint, float px, uint32_t atlas) {
    if(index<0||index>=9||!atlas)return;
    const int x=index%3, y=index/3;
    const float r=5.f*px;
    const ImVec2 uv0{(x+.08f)/3,(y+.08f)/3},uv1{(x+.92f)/3,(y+.92f)/3};
    dl->AddRectFilled({a.x-px,a.y-px},{b.x+px,b.y+2*px},IM_COL32(0,0,0,215),r+px);
    // Tint the paint but retain a neutral reflection and the authored patina.
    const bool painted=index<4;
    dl->AddImageRounded(static_cast<ImTextureID>(atlas),a,b,uv0,uv1,painted?tint:IM_COL32_WHITE,r);
    if(painted)dl->AddImageRounded(static_cast<ImTextureID>(atlas),a,b,uv0,uv1,
        IM_COL32(255,255,255,index==3?92:index==1?22:48),r);
    dl->AddRect(a,b,IM_COL32(255,255,255,62),r,0,px);
    dl->AddLine({a.x+r,a.y+px},{b.x-r,a.y+px},IM_COL32(255,255,255,55),px);
}

// Native scroll hit testing stays in the gutter. Draw the narrower visible rail inside it.
inline void DrawScrollRail(float px) {
    const float max_y=ImGui::GetScrollMaxY();
    if(max_y<=0.f)return;
    const auto pos=ImGui::GetWindowPos(),size=ImGui::GetWindowSize();
    const float gutter=ImGui::GetStyle().ScrollbarSize;
    const float x=pos.x+size.x-.5f*gutter;
    const float start=pos.y+5*px,span=size.y-10*px;
    if(span<1)return;
    const float height=std::min(span,std::max(ImGui::GetStyle().GrabMinSize,span*size.y/(size.y+max_y)));
    const float top=start+(span-height)*std::clamp(ImGui::GetScrollY()/max_y,0.f,1.f);
    const auto mouse=ImGui::GetMousePos();
    const bool hover=std::abs(mouse.x-x)<gutter*.5f&&mouse.y>=start&&mouse.y<=start+span;
    auto *draw=ImGui::GetWindowDrawList();
    draw->PushClipRect(pos,{pos.x+size.x,pos.y+size.y},false);
    draw->AddRectFilled({x-2*px,start},{x+2*px,start+span},IM_COL32(2,3,5,165),2*px);
    draw->AddRectFilled({x-2*px,top},{x+2*px,top+height},hover?tokens::col_amber_bright():tokens::col_border_metal(180),2*px);
    draw->AddLine({x-px,top+2*px},{x-px,top+height-2*px},IM_COL32(255,255,255,65),px);
    draw->PopClipRect();
}

inline void DrawSwitch(ImDrawList *dl, ImVec2 c, float px, float on, bool enabled, bool hovered) {
    on=std::clamp(on,0.f,1.f);
    const float opacity=enabled?1.f:.42f;
    const ImVec2 a{c.x-18*px,c.y-9*px},b{c.x+18*px,c.y+9*px};
    dl->AddRectFilled(a,b,IM_COL32(5,6,9,245),9*px);
    dl->AddRectFilled(a,b,with_alpha(tokens::col_amber_deep(),on*.86f*opacity),9*px);
    dl->AddRect(a,b,with_alpha(hovered||on>.5f?tokens::col_amber_bright(210):tokens::col_border_metal(145),opacity),9*px,0,px);
    const ImVec2 p{c.x+(on*2-1)*9*px,c.y};
    dl->AddCircleFilled({p.x,p.y+px},7*px,IM_COL32(0,0,0,165),24);
    dl->AddCircleFilled(p,6.25f*px,with_alpha(tokens::col_text_muted(),opacity),24);
    dl->AddCircleFilled(p,6.25f*px,with_alpha(tokens::col_amber_bright(),opacity*on),24);
    dl->AddCircleFilled({p.x,p.y-1.4f*px},4.65f*px,with_alpha(IM_COL32(255,255,255,100),opacity),24);
}

inline void DrawSliderTrack(ImDrawList *dl, ImVec2 a, ImVec2 b, float ratio,float px,
                            bool hovered,bool active,bool enabled) {
    DrawControlFace(dl,a,b,px,ControlTone::Neutral,enabled,hovered,active,false);
    const float inset=9*px,mid=b.y-6*px,alpha=enabled?1.f:.45f;
    const float x=a.x+inset+(b.x-a.x-2*inset)*std::clamp(ratio,0.f,1.f);
    const ImVec2 lo{a.x+inset,mid-1.5f*px},hi{b.x-inset,mid+1.5f*px};
    dl->AddRectFilled(lo,hi,IM_COL32(2,3,5,240),px);
    dl->AddLine({lo.x,hi.y+px},{hi.x,hi.y+px},IM_COL32(255,255,255,32),px);
    if(x>lo.x)dl->AddRectFilled(lo,{x,hi.y},with_alpha(tokens::col_amber(),alpha),px);
    const ImVec2 thumb{x,mid};
    if(active||hovered)dl->AddCircleFilled(thumb,7*px,tokens::col_amber(55),20);
    dl->AddCircleFilled(thumb,5*px,IM_COL32(0,0,0,210),20);
    dl->AddCircleFilled(thumb,4*px,with_alpha(tokens::col_amber_bright(),alpha),20);
    dl->AddCircleFilled({x,mid-px},2.6f*px,with_alpha(IM_COL32(255,242,213,195),alpha),16);
}

inline void DrawProgressTrack(ImDrawList *dl,ImVec2 a,ImVec2 b,float progress,float px) {
    DrawControlFace(dl,a,b,px,ControlTone::Neutral,true,false,false,false);
    const float x=a.x+(b.x-a.x-4.f*px)*std::clamp(progress,0.f,1.f)+2.f*px;
    if(x>a.x+2.f*px) {
        const ImVec2 left{a.x+2.f*px,a.y+2.f*px},right{x,b.y-2.f*px};
        dl->AddRectFilled(left,right,tokens::col_amber(),3.f*px);
    }
}

// Vector capsule bumper / keycap glyph (`LB`, `RB`, `Q`, `E`, `ESC`, `RMB`).
} // namespace paint_ui::kit
