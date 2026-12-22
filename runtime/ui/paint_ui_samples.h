#pragma once
#include "../../third_party/imgui/imgui.h"
#include <cstdint>
#include <cmath>
#include <initializer_list>

namespace paint_ui::kit {

// Small UV illustrations follow Studio::apply_racing_preset's replacement colours.
// Installation and preview still use the vehicle's own surface coordinates.
inline void DrawPresetSample(ImDrawList *dl, ImVec2 a, float px, int index, uint32_t rgba) {
    auto pt=[&](float x,float y){return ImVec2{a.x+x*px,a.y+y*px};};
    auto band=[&](float x,float y,float w,float h,ImU32 c){
        dl->AddRectFilled(pt(x,y),pt(x+w,y+h),c);
    };
    auto slash=[&](float x,float y,float run,float width,float h,ImU32 c) {
        dl->AddQuadFilled(pt(x,y),pt(x+width,y),pt(x+width+run,y+h),pt(x+run,y+h),c);
    };
    const ImU32 silver=IM_COL32(200,205,212,255),blue=IM_COL32(29,78,216,255);
    const ImU32 navy=IM_COL32(15,41,112,255),white=IM_COL32(248,249,250,255);
    const ImU32 base=IM_COL32(rgba>>24,(rgba>>16)&255,(rgba>>8)&255,255);
    const ImVec2 b=pt(96,44);
    dl->AddRectFilled(pt(-1,-1),pt(97,45),IM_COL32(0,0,0,190),6*px);
    dl->AddRectFilled(a,b,index==4?IM_COL32(32,35,40,255):index==3?silver:base,5*px);
    if(index==0||index==3) {
        const ImU32 main=index==0?white:blue,trim=index==0?white:navy;
        for(float x:{39.f,51.f})band(x,0,6,44,main);
        for(float x:{36.f,59.f})band(x,0,1,44,trim);
        if(index==3){
            slash(19,11,-13,3,22,navy);slash(23,10,-13,10,24,blue);
            slash(74,11,13,3,22,navy);slash(63,10,13,10,24,blue);
        }
    } else if(index==1) {
        dl->AddRectFilled(pt(0,24),b,IM_COL32(22,26,32,255),5*px,ImDrawFlags_RoundCornersBottom);
        band(0,24,96,1.5f,IM_COL32(240,244,248,255));
    } else if(index==2) {
        const ImU32 gold=IM_COL32(245,194,46,255);
        for(float x:{2.f,50.f})band(x,31,44,3,IM_COL32(24,24,28,255));
        slash(29,13,-14,9,20,gold);slash(58,13,14,9,20,gold);
    } else {
        // A restore mark avoids implying a stock colour before the car is loaded.
        dl->PathArcTo(pt(48,22),12*px,-2.6f,2.65f,32);
        dl->PathStroke(silver,0,2*px);
        dl->AddTriangleFilled(pt(35,21),pt(37,11),pt(44,18),silver);
        for(float x:{11.f,68.f})band(x,21,17,1,silver);
    }
    dl->AddRectFilledMultiColor(pt(1,4),pt(95,21),IM_COL32(255,255,255,46),IM_COL32(255,255,255,46),0,0);
    dl->AddRectFilledMultiColor(pt(1,23),pt(95,41),0,0,IM_COL32(0,0,0,62),IM_COL32(0,0,0,62));
    dl->AddRect(a,b,IM_COL32(220,223,228,76),5*px,0,px);
}

// The default race number 65 uses the same two 5x7 masks and middle
// stencil bridge as kStencil and stencil_coverage in paint_studio.cpp.
inline void DrawFaceSample(ImDrawList *dl,ImVec2 center,float px,int face,ImU32 tint){
    constexpr unsigned masks[2][7]={{14,16,16,30,17,17,14},{31,16,16,30,1,1,30}};
    const float glyph=face==1?3.5f:5.f;
    const float width=55*px*(face==1?.72f:1.f);
    const float step=width/(2*glyph+1.f);
    const auto point=[&](int digit,int col,float row){
        return ImVec2{std::round(center.x-width*.5f+step*(digit*(glyph+1.f)+col*glyph/5.f)),
                      std::round(center.y+(row-3.5f)*(24.f/7.f)*px)};
    };
    for(int d=0;d<2;++d)for(int r=0;r<7;++r)for(int c=0;c<5;++c) {
        if(!(masks[d][r]&(1u<<(4-c))))continue;
        if(face==2&&r==3){
            auto above=point(d,c+1,3.3f),below=point(d,c,3.65f);
            if(below.y<=above.y)below.y=above.y+1;
            dl->AddRectFilled(point(d,c,3),above,tint);
            dl->AddRectFilled(below,point(d,c+1,4),tint);
        }else dl->AddRectFilled(point(d,c,float(r)),point(d,c+1,float(r+1)),tint);
    }
}
} // namespace paint_ui::kit
