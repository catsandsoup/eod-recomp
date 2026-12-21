#pragma once

#include "../../third_party/imgui/imgui.h"

#include <algorithm>
#include <cstdio>

namespace paint_shop_reference_color {

// Reference 07 track geometry on a 1920×1080 screen. The dock is at (20,738).
// The existing slider owns the input state, undo, exact value editor and semantic
// ID. Only its appearance changes, so all controller and keyboard bindings are
// the same as the other Paint Shop scalar inputs.
enum class Channel { Hue, Saturation, Value, Red, Green, Blue };

struct Color {
    float hue, saturation, value;
    float red, green, blue;
};

inline ImU32 color_at(Channel channel, const Color &c, float t) {
    float red = c.red, green = c.green, blue = c.blue;
    switch (channel) {
    case Channel::Hue: ImGui::ColorConvertHSVtoRGB(t, 1.f, 1.f, red, green, blue); break;
    case Channel::Saturation: ImGui::ColorConvertHSVtoRGB(c.hue, t, c.value, red, green, blue); break;
    case Channel::Value: ImGui::ColorConvertHSVtoRGB(c.hue, c.saturation, t, red, green, blue); break;
    case Channel::Red: red = t; break;
    case Channel::Green: green = t; break;
    case Channel::Blue: blue = t; break;
    }
    return ImGui::ColorConvertFloat4ToU32({red, green, blue, 1.f});
}

template <typename Slider>
inline bool track(float px, float center_y, const char *id, const char *label,
                  float &value, float maximum, const char *format,
                  Channel channel, const Color &color, Slider &&slider) {
    const ImVec2 origin = ImGui::GetWindowPos();
    const float y = origin.y + center_y * px;
    const float start = origin.x + 386.f * px;
    const float end = origin.x + 770.f * px;
    const bool text_edit = ImGui::GetIO().WantTextInput;
    ImGui::SetCursorScreenPos({start, y - 21.f * px});
    ImGui::SetNextItemWidth(end - start);
    // A keyboard exact-number edit is still a real, readable native input.
    // Other interactions draw the reference gradient over the slider hit box.
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {4.f * px, 10.f * px});
    if (!text_edit) {
        const ImVec4 clear{0.f, 0.f, 0.f, 0.f};
        ImGui::PushStyleColor(ImGuiCol_Text, clear);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, clear);
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, clear);
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, clear);
        ImGui::PushStyleColor(ImGuiCol_SliderGrab, clear);
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, clear);
    }
    const bool changed = slider(id, label, value, 0.f, maximum, format);
    if (!text_edit) ImGui::PopStyleColor(6);
    ImGui::PopStyleVar();
    if (text_edit && ImGui::IsItemActive()) return changed;

    auto *draw = ImGui::GetWindowDrawList();
    const float font_height = ImGui::GetFontSize();
    draw->AddText({origin.x + 246.f * px, y - font_height * .5f},
                  IM_COL32(225, 229, 233, 255), label);
    const int segments = channel == Channel::Hue ? 12 : 1;
    const float thickness = 3.5f * px;
    for (int index = 0; index < segments; ++index) {
        const float t0 = float(index) / segments;
        const float t1 = float(index + 1) / segments;
        const ImU32 left = color_at(channel, color, t0);
        const ImU32 right = color_at(channel, color, t1);
        draw->AddRectFilledMultiColor({start + (end - start) * t0, y - thickness},
                                      {start + (end - start) * t1, y + thickness},
                                      left, right, right, left);
    }
    const float x = start + (end - start) * std::clamp(value / maximum, 0.f, 1.f);
    draw->AddCircleFilled({x, y}, 9.f * px, IM_COL32(255, 183, 85, 255), 32);
    draw->AddCircle({x, y}, 9.f * px, IM_COL32(255, 215, 158, 255), 32, px);
    char text[32];
    std::snprintf(text, sizeof(text), format, value);
    draw->AddText({origin.x + 808.f * px, y - font_height * .5f},
                  IM_COL32(240, 241, 243, 255), text);
    return changed;
}

} // namespace paint_shop_reference_color
