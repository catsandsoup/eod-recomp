// Standalone macOS test from the repository root (no game data or GPU needed).
// clang++ -std=c++20 -O1 -ffunction-sections -Wl,-dead_strip -Iruntime -Iruntime/include -Isrc tests/paint_ui_smoke_test.cpp runtime/ui/ui_preview.cpp third_party/imgui/imgui{,_draw,_widgets,_tables}.cpp -o /tmp/paint_ui_smoke && /tmp/paint_ui_smoke
#include "ui/paint_ui_surfaces.h"
#include "ui/paint_ui_assets.h"
#include "ui/paint_ui_kit.h"
#include "ui/paint_ui_icons.h"
#include "ui/paint_ui_samples.h"
#include "ui/ui_preview.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

static void check(bool ok, const char *reason) {
    if (!ok) {
        std::fprintf(stderr, "Paint UI smoke test failed: %s\n", reason);
        std::exit(EXIT_FAILURE);
    }
}

static void decode(const auto &bytes, int expected_w, int expected_h) {
    std::vector<uint8_t> png(std::begin(bytes), std::end(bytes));
    int w = 0, h = 0;
    std::vector<uint32_t> pixels;
    check(ui_preview::decode_png(png, w, h, pixels), "PNG decode");
    check(w == expected_w && h == expected_h && pixels.size() == size_t(w * h), "PNG dimensions");
}

int main() {
    using namespace paint_ui_assets;
    using namespace paint_ui::kit;
    decode(kCrestPng, kCrestWidth, kCrestHeight);
    decode(kGraphitePng, 256, 256);
    decode(kEnamelPng, 128, 128);
    decode(kAmberPng, 256, 256);
    decode(kMaterialsPng, 384, 384);
    decode(kPartsPng, 384, 256);

    ImGui::CreateContext();
    auto &io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.Fonts->AddFontDefault();
    unsigned char *pixels;
    int tw, th;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &tw, &th);
    io.Fonts->SetTexID(1);
    for (const auto size : {ImVec2{1920,1080}, ImVec2{1280,720}, ImVec2{2560,1440}, ImVec2{1440,1080}}) {
        io.DisplaySize = size;
        io.DeltaTime = 1.f / 60;
        ImGui::NewFrame();
        const float px = std::min(size.x / 1920.f, size.y / 1080.f);
        auto *draw = ImGui::GetBackgroundDrawList();
        const ImVec2 a{size.x - 408*px, 134*px}, b{size.x - 32*px, 512*px};
        auto at = [&](float x, float y) { return ImVec2{a.x + x*px, a.y + y*px}; };
        check(a.x >= 0 && b.x <= size.x && b.y <= size.y, "palette viewport bounds");

        // Use distinct texture handles per widget so a missing binding cannot
        // pass just because another widget draws from the same source PNG.
        DrawGlassPanel(draw, a, b, 10*px, px, size.x, size.y, 0, 2);
        paint_ui::WidgetAnim idle;
        DrawGlossySwatch(draw, at(24,66), at(72,110), 0xC82020FF, px, true, false, false, idle, 1, 3);
        DrawSkewedTab(draw, size.x/2 - 310*px, 34*px, 126*px, 40*px, 14*px, px, 4);
        DrawControlFace(draw, at(24,130), at(352,170), px, ControlTone::Primary, true, true, false, true, 0, 5);
        DrawSliderTrack(draw, at(24,190), at(352,228), .5f, px, true, true, true, 6, 0);
        DrawProgressTrack(draw, at(24,248), at(352,272), .75f, px, 7, 8);
        for(int i=0;i<9;++i)
            DrawMaterialTile(draw,at(20+i*37,290),at(52+i*37,320),i,IM_COL32_WHITE,px,9+i);
        constexpr const char *parts[]={"Engine","Suspension","Weight / aero","Brakes","Chassis reinforcement","Stock assembly"};
        for(int i=0;i<6;++i)DrawPartTile(draw,at(20+i*50,325),40*px,parts[i],18+i);
        for(int i=0;i<7;++i)
            check(DrawActionIcon(draw,"ps_camera_"+std::to_string(i),at(36+i*40,45),24*px,IM_COL32_WHITE),"camera view");
        for(auto id:{"ps_tool_0","ps_tool_1","ps_tool_2","ps_tool_3","ps_brush_symmetry","ps_layer_lock_1",
                     "ps_layer_vis_1","ps_layer_dup_1","ps_layer_edit_1","ps_layer_del_1","ps_light_daylight",
                     "ps_light_garage","ps_light_neutral","ps_light_night","ps_import_png","ps_share","ps_export_png"})
            check(DrawActionIcon(draw,id,at(300,110),18*px,IM_COL32_WHITE),"action glyph");
        check(!DrawActionIcon(draw,"unknown",a,20*px,IM_COL32_WHITE),"text-only action");
        for(int i=0;i<5;++i)DrawPresetSample(draw,a,px,i,0xc82020ff);
        for(int i=0;i<3;++i){
            DrawFaceSample(draw,a,px,i,IM_COL32_WHITE);
            DrawSwitch(draw,at(300,160),px,i*.5f,i!=0,i==1);
        }
        ImGui::Render();

        std::array<bool, 24> seen{};
        const auto *data = ImGui::GetDrawData();
        for (int i = 0; i < data->CmdListsCount; ++i) {
            for (const auto &v : data->CmdLists[i]->VtxBuffer)
                check(std::isfinite(v.pos.x) && std::isfinite(v.pos.y), "non-finite vertex");
            for (const auto &cmd : data->CmdLists[i]->CmdBuffer)
                if (cmd.TextureId < seen.size() && cmd.ElemCount) seen[cmd.TextureId] = true;
        }
        for(int i=9;i<24;++i)check(seen[i],"material or part tile");
        check(seen[2], "graphite panel");
        check(seen[3], "enamel swatch");
        check(seen[4], "amber tab");
        check(seen[5], "amber primary control");
        check(seen[6], "graphite slider");
        check(seen[7] && seen[8], "graphite and amber progress bar");
        std::printf("%.0fx%.0f paint UI smoke test passed\n", size.x, size.y);
    }
    ImGui::DestroyContext();
}
