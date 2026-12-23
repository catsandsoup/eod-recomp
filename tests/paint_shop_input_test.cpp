#include "../runtime/ui/paint_shop_input.h"
#include <cstdio>

using namespace paint_shop_input;

struct Widget {
    std::string id;
    float x, y, w, h;
    bool enabled;
};

int main() {
    int failures = 0;
    auto check = [&](bool result, const char *label) {
        if (!result) { std::fprintf(stderr, "FAIL: %s\n", label); ++failures; }
    };
    const std::vector<Widget> palette = {
        {"red", 0, 0, 40, 30, true}, {"orange", 50, 0, 40, 30, true},
        {"unavailable", 100, 0, 40, 30, false}, {"blue", 150, 0, 40, 30, true},
        {"green", 0, 50, 40, 30, true}
    };
    check(directional_focus(palette, "red", 1, 0) == "orange", "right moves one swatch");
    check(directional_focus(palette, "orange", 1, 0) == "blue", "right skips unavailable target");
    check(directional_focus(palette, "red", 0, 1) == "green", "down goes to next row");
    check(directional_focus(palette, "unknown", 0, 1) == "red", "focus recovers after changing tabs");
    check(directional_focus(palette, "blue", 1, 0) == "blue", "edge keeps focus");
    const std::vector<Widget> vinyl = {
        {"tools", 0, 0, 133, 32, true}, {"text", 141, 0, 122, 32, true},
        {"swatch", 84, 36, 34, 26, true}
    };
    check(directional_focus(vinyl, "tools", 1, 0) == "text", "stay in row across wide buttons");
    check(directional_focus(vinyl, "tools", 0, 1) == "swatch", "reach swatch below wide button");
    const std::vector<Widget> finish = {
        {"compare", 1026, 329, 218, 22, true}, {"wear", 1026, 356, 106, 22, true}, {"properties", 1138, 356, 106, 22, true},
        {"roughness", 1026, 411, 174, 20, true}
    };
    check(directional_focus(finish, "roughness", 0, -1) == "wear", "up from a slider reaches the nearest row");
    check(directional_focus(finish, "compare", 0, 1) == "wear" || directional_focus(finish, "compare", 0, 1) == "properties", "down leaves a wide button one row at a time");
    bool consumed = false;
    check(activate(true, true, "apply", "", "apply", consumed), "mouse and A commit once");
    check(!activate(true, false, "discard", "discard", "discard", consumed), "other simultaneous input cannot commit");
    consumed = false;
    check(!activate(false, true, "disabled", "disabled", "disabled", consumed), "disabled cannot activate");
    check(activate(true, false, "keep", "", "keep", consumed), "Enter or A activates focused safe exit");
    consumed = false;
    check(activate(true, false, "apply", "apply", "", consumed), "semantic activation remains supported");
    check(cancel_scope(Mode::ScalarExact, true, false, true) == CancelScope::ExactEntry, "B closes exact entry first");
    check(cancel_scope(Mode::LayerEdit, true, false, false) == CancelScope::Scalar, "B reverts active scalar before transform");
    check(cancel_scope(Mode::LayerEdit, false, false, false) == CancelScope::Transform, "B reverts transform");
    check(cancel_scope(Mode::Browse, false, true, false) == CancelScope::Stroke, "B cancels uncommitted stroke");
    check(cancel_scope(Mode::Placement, false, false, false) == CancelScope::Placement, "B cancels pending placement");
    check(cancel_scope(Mode::Hex, false, false, true) == CancelScope::Hex, "B returns hex entry to color editor");
    check(cancel_scope(Mode::Browse, false, false, true) == CancelScope::Preview, "B cancels swatch preview before exit");
    check(cancel_scope(Mode::Exit, false, false, false) == CancelScope::Dialog, "B dismisses unsaved exit modal");
    check(cancel_scope(Mode::Browse, false, false, false) == CancelScope::ExitEditor, "clean browse B requests exit");
    check(cancel_scope(Mode::External, false, false, false) == CancelScope::External, "B stops external editing scope");
    struct Control { std::string id, role; bool enabled, selected; };
    const std::vector<Control> layers = {
        {"ps_undo", "button", true, false}, {"ps_tab_layers", "tab", true, true}, {"ps_group_save", "button", true, false},
        {"ps_layer_select_4", "button", true, true}, {"ps_stack_4", "button", true, false}, {"ps_stack_2", "button", true, true}
    };
    check(region_focus(layers, Region::Panel) == "ps_layer_select_4", "a panel opens on what is chosen, not on Undo");
    check(next_region(layers, "ps_layer_select_4") == "ps_stack_2", "View goes from the panel to the chosen layer");
    check(next_region(layers, "ps_stack_4") == "ps_undo", "View goes from the layers to the header");
    check(next_region(layers, "ps_undo") == "ps_layer_select_4", "View returns to the panel");
    check(next_region(std::vector<Control>{layers.front()}, "ps_undo") == "ps_undo", "View stays put with nowhere to go");
    check(fine_step("%.0f deg", -180, 180) == 1.f && fine_step("%.0f", 0, 65535) == 1.f, "one press is one degree or one unit");
    check(fine_step("%.2f", 0, 1) == .01f && fine_step("%.3f", 0, 1) == .002f, "one press is one shown step");
    if (failures == 0) std::puts("Paint Shop input focus, activation and cancellation checks passed");
    return failures != 0;
}
