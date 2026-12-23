#pragma once

// Reference 12 and 21 use 1920 x 1080 coordinates relative to the dock
// (20,738). Native UI wrapper callbacks own input/focus and action registration.
#include "../../third_party/imgui/imgui.h"
#include "paint_studio.h"
#include "native_garage.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace paint_shop_reference_cards {
using paint_studio::FinishKind;
using native_garage::PartStatus;

inline void material_sample(ImDrawList* draw, ImVec2 center, float radius,
                            uint32_t rgba, FinishKind finish) {
    const auto mat=paint_studio::material_properties(finish);
    // A deterministic material preview under a fixed key light. The live car
    // remains the definitive preview of the actual authored finish.
    const float r=paint_studio::rgba_r(rgba)/255.f;
    const float g=paint_studio::rgba_g(rgba)/255.f;
    const float b=paint_studio::rgba_b(rgba)/255.f;
    float shifted[3]={r,g,b},hue,sat,val;
    ImGui::ColorConvertRGBtoHSV(r,g,b,hue,sat,val);
    ImGui::ColorConvertHSVtoRGB(std::fmod(hue+mat.metallic,1.f),.85f,std::max(val,.55f),shifted[0],shifted[1],shifted[2]);
    const float front[3]={r,g,b};
    constexpr int grid=40;
    const float cell=2*radius/grid;
    for(int y=0;y<grid;++y)for(int x=0;x<grid;++x) {
        const float nx=(x+.5f)*2/grid-1,ny=(y+.5f)*2/grid-1;
        const float rr=nx*nx+ny*ny;
        if(rr>=1)continue;
        const float nz=std::sqrt(1-rr);
        float base[3];
        for(int c=0;c<3;++c)base[c]=finish==FinishKind::Iridescent?front[c]+(shifted[c]-front[c])*std::clamp((1.f-nz)*1.6f,0.f,1.f):front[c];
        const float light=std::max(0.f,-.38f*nx-.49f*ny+.78f*nz);
        const float reflected=std::max(0.f,-.22f*nx-.35f*ny+.91f*nz);
        const float spec=std::pow(reflected,3.f+70.f*(1.f-mat.roughness))*mat.clearcoat;
        const float metal=std::pow(reflected,4.f+18.f*(1.f-mat.roughness))*mat.metallic;
        auto channel=[&](int c) {
            const float diffuse=base[c]*(.20f+.72f*light)*(1.f-.50f*mat.metallic);
            const float metal_reflection=metal*(.45f+.55f*base[c]);
            const float pearl=finish==FinishKind::Pearl ? .14f*(1-nz)*(c==2?1.f:.4f) : 0.f;
            return int(255*std::clamp(diffuse+spec*.7f+metal_reflection+pearl,0.f,1.f));
        };
        const ImVec2 p{center.x-radius+x*cell,center.y-radius+y*cell};
        draw->AddRectFilled(p,{p.x+cell+.25f,p.y+cell+.25f},IM_COL32(channel(0),channel(1),channel(2),255));
    }
    draw->AddCircle(center,radius,IM_COL32(147,151,156,165),48,1.2f);
}

template<class At,class Button,class SetLabel,class Select,class Hover>
void draw_finish_cards(float px, At at, Button button, SetLabel set_label,
                       uint32_t color, FinishKind active, Select select, Hover hover) {
    struct Card { FinishKind kind; const char* id; const char* label; };
    static constexpr Card cards[]={
        {FinishKind::Solid,"ps_finish_solid","Gloss"},
        {FinishKind::Matte,"ps_finish_matte","Matte"},
        {FinishKind::Metallic,"ps_finish_metallic","Metallic"},
        {FinishKind::Pearl,"ps_finish_pearl","Pearl"},
        {FinishKind::Chrome,"ps_finish_chrome","Chrome"},
        {FinishKind::Rust,"ps_finish_rust","Rust / Weathered"},
    };
    for(int i=0;i<6;++i) {
        const auto& card=cards[i];
        at(24+264*i,58);
        const auto p=ImGui::GetCursorScreenPos();
        const bool fire=button(card.id,"##finish",ImVec2(252*px,116*px),true,active==card.kind);
        set_label(card.label);
        const bool hovered=ImGui::IsItemHovered();
        auto* draw=ImGui::GetWindowDrawList();
        material_sample(draw,{p.x+126*px,p.y+42*px},32*px,color,card.kind);
        const auto label_size=ImGui::CalcTextSize(card.label);
        draw->AddText({p.x+126*px-label_size.x*.5f,p.y+82*px},IM_COL32_WHITE,card.label);
        if(fire)select(card.kind);
        else hover(card.id,card.kind,hovered);
    }
}

template<class At,class Heading,class Button>
void draw_lighting(float px, At at, Heading heading, Button button, paint_studio::Studio& studio) {
    using Light=paint_studio::PreviewLighting;
    auto* draw=ImGui::GetWindowDrawList();
    const auto p=ImGui::GetWindowPos();
    draw->AddLine({p.x+1620*px,p.y+18*px},{p.x+1620*px,p.y+266*px},IM_COL32(61,68,76,255),px);
    at(1644,12);heading("LIGHTING PREVIEW",20.f);
    const auto lighting=studio.preview_lighting();
    at(1644,58);if(button(lighting==Light::Daylight?"ps_light_preview":"ps_light_garage","Garage",{212*px,48*px},true,lighting==Light::Garage))studio.set_preview_lighting(Light::Garage);
    at(1644,112);if(button(lighting==Light::Daylight?"ps_light_daylight":"ps_light_preview","Daylight",{212*px,48*px},true,lighting==Light::Daylight))studio.set_preview_lighting(Light::Daylight);
    at(1644,166);if(button("ps_light_night","Night",{102*px,44*px},true,lighting==Light::Night))studio.set_preview_lighting(Light::Night);
    at(1754,166);if(button("ps_light_neutral","Neutral",{102*px,44*px},true,lighting==Light::Neutral))studio.set_preview_lighting(Light::Neutral);
    at(1644,220);if(button("ps_compare_applied",studio.applied_comparison()?"Return to working":"Compare applied",{212*px,48*px},studio.has_applied_preview(),studio.applied_comparison()))studio.set_applied_comparison(!studio.applied_comparison());
}

struct PartSelection { std::string category; unsigned page=0; uint32_t focused=0; };
inline std::vector<std::string> categories(const std::vector<PartStatus>& parts) {
    std::vector<std::string> result;
    for(const auto& part:parts)
        if(part.category!="Parts"&&std::find(result.begin(),result.end(),part.category)==result.end())
            result.push_back(part.category);
    return result;
}
inline std::vector<const PartStatus*> category_parts(const std::vector<PartStatus>& parts, PartSelection& state) {
    const auto cats=categories(parts);
    if(std::find(cats.begin(),cats.end(),state.category)==cats.end()) {
        state.category=cats.empty()?"":cats.front();state.page=0;
    }
    std::vector<const PartStatus*> result;
    for(const auto& part:parts)if(part.category==state.category)result.push_back(&part);
    const unsigned max_page=result.empty()?0:unsigned((result.size()-1)/4);
    state.page=std::min(state.page,max_page);
    if(std::none_of(result.begin(),result.end(),[&](const PartStatus* p){return p->part_key==state.focused;}))
        state.focused=result.empty()?0:result[state.page*4]->part_key;
    return result;
}

template<class At,class Button,class SetLabel,class Inspect>
void draw_parts_cards(float px, At at, Button button, SetLabel set_label,
                      const std::vector<PartStatus>& parts, PartSelection& state, Inspect inspect,const std::string& focus) {
    const auto options=category_parts(parts,state);
    if(options.empty()) {
        at(24,58);ImGui::TextWrapped("%s",parts.empty()?"No compatible mechanical parts available":parts.front().detail.c_str());
        return;
    }
    const unsigned begin=state.page*4,end=std::min(begin+4,unsigned(options.size()));
    for(unsigned i=begin;i<end;++i) {
        const auto& part=*options[i];
        at(24+461*(i-begin),58);
        const auto p=ImGui::GetCursorScreenPos();
        const auto id="garage_part_"+std::to_string(part.part_key);
        const bool fire=button(id,"##part",ImVec2(448*px,176*px),true,state.focused==part.part_key);
        set_label(part.installed.c_str());
        if((focus.empty()&&ImGui::IsItemHovered())||focus==id)state.focused=part.part_key;
        auto* draw=ImGui::GetWindowDrawList();
        const ImVec2 a{p.x+8*px,p.y+8*px},b{p.x+440*px,p.y+108*px};
        draw->AddRectFilled(a,b,IM_COL32(32,39,47,255),3*px);
        // Retail catalogue upgrades are mechanical data, and the stock
        // components are the actual installed assembly on the live vehicle.
        const char* kind=part.inspection_only?"ORIGINAL COMPONENT":"RETAIL UPGRADE";
        const auto ts=ImGui::CalcTextSize(kind);
        draw->AddText({(a.x+b.x-ts.x)/2,(a.y+b.y-ts.y)/2},IM_COL32(183,190,198,255),kind);
        draw->PushClipRect({p.x+8*px,p.y+114*px},{p.x+440*px,p.y+170*px},true);
        draw->AddText({p.x+8*px,p.y+114*px},IM_COL32_WHITE,part.installed.c_str());
        char status[80];
        if(part.inspection_only)std::snprintf(status,sizeof(status),"Installed · inspect specifications");
        else if(part.already_installed)std::snprintf(status,sizeof(status),"Already installed");
        else if(part.can_install)std::snprintf(status,sizeof(status),"Compatible · $%d",part.price);
        else std::snprintf(status,sizeof(status),"Inspect availability");
        draw->AddText({p.x+8*px,p.y+146*px},IM_COL32(163,173,182,255),status);
        draw->PopClipRect();
        if(fire){state.focused=part.part_key;inspect(part);}
    }
    if(options.size()>4){
        at(24,240);if(button("garage_parts_prev","Previous",{210*px,34*px},state.page>0,false))--state.page;
        at(245,240);if(button("garage_parts_next","Next",{210*px,34*px},end<options.size(),false))++state.page;
        at(470,244);ImGui::TextDisabled("%u / %u",state.page+1,unsigned((options.size()+3)/4));
    }
}

template<class At,class Heading,class Button>
void draw_part_categories(float px, At at, Heading heading, Button button,
                          const std::vector<PartStatus>& parts, PartSelection& state) {
    const auto cats=categories(parts);
    category_parts(parts,state);
    at(14,20);heading("PART CATEGORIES",20.f);
    if(cats.empty()){at(14,56);ImGui::TextDisabled("No compatible options");}
    for(unsigned i=0;i<cats.size();++i){
        unsigned count=0;for(const auto& part:parts)if(part.category==cats[i])++count;
        at(14,50+i*84);
        if(button("garage_category_"+std::to_string(i),cats[i],count,state.category==cats[i])){
            state.category=cats[i];state.page=0;category_parts(parts,state);
        }
    }
}

template<class At,class Heading,class Property,class Button,class Inspect>
void draw_selected_part(float px, At at, Heading heading, Property property, Button button,
                        const std::vector<PartStatus>& parts, PartSelection& state, Inspect inspect) {
    const auto options=category_parts(parts,state);
    at(16,20);heading("SELECTED PART",20.f);
    const auto it=std::find_if(options.begin(),options.end(),[&](const auto* part){return part->part_key==state.focused;});
    if(it==options.end()){at(16,56);ImGui::TextDisabled("No compatible part");return;}
    const auto& part=**it;
    at(16,52);property(part.category.c_str(),part.installed);
    property("Fitment",part.inspection_only?"Original fitted assembly":part.already_installed?"Installed":part.can_install?"Compatible":"Inspect availability");
    property(part.inspection_only?"Purchase":"Net cost",part.can_install?"$"+std::to_string(part.price):part.inspection_only?"Inspection only":"—");
    const auto car=native_garage::inspect_condition();
    if(car.available){char pct[20];std::snprintf(pct,sizeof(pct),"%.0f%%",car.condition*100.f);property("Condition",pct);}
    ImGui::TextWrapped("%s",part.detail.c_str());
    at(16,508);if(button("garage_part_preview",part.inspection_only?"Inspect fitted component":"Inspect upgrade",{348*px,48*px},true,false))inspect(part);
}

} // namespace paint_shop_reference_cards
