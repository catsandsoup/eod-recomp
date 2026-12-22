#pragma once

#include <algorithm>
#include <initializer_list>
#include <string_view>
#include "../../third_party/imgui/imgui.h"

namespace paint_ui::kit {

// All strokes share a 24-unit box with a two-unit optical margin. The caller
// supplies the current text/focus tint. Unknown actions keep a text-only face.
inline bool DrawActionIcon(ImDrawList *dl, std::string_view id, ImVec2 center, float size, ImU32 color) {
    if (!dl || size <= 0) return false;
    const float k=size/24.f, pen=std::max(1.f,1.75f*k);
    auto p=[&](float x,float y){ return ImVec2(center.x+(x-12)*k,center.y+(y-12)*k); };
    auto line=[&](float a,float b,float c,float d){ dl->AddLine(p(a,b),p(c,d),color,pen); };
    auto path=[&](std::initializer_list<ImVec2> pts,bool close=false){
        for(auto v:pts)dl->PathLineTo(p(v.x,v.y));
        dl->PathStroke(color,close?ImDrawFlags_Closed:0,pen);
    };
    auto ring=[&](float x,float y,float r){ dl->AddCircle(p(x,y),r*k,color,20,pen); };
    auto dot=[&](float x,float y,float r){ dl->AddCircleFilled(p(x,y),r*k,color,16); };
    auto box=[&](float x,float y,float w,float h){ dl->AddRect(p(x,y),p(x+w,y+h),color,k,0,pen); };
    auto is=[&](std::string_view prefix){return id.starts_with(prefix);};

    // Match CameraPreset order. The silhouette carries the angle information.
    auto view=id;
    if(is("ps_camera_quick_"))view.remove_prefix(16);
    else if(is("ps_camera_"))view.remove_prefix(10);
    if(view.size()==1 && view[0]>='0' && view[0]<='6' && is("ps_camera_")){
        switch(view[0]){
        case '0':
            path({{2,12},{8,8},{10,5},{17,4},{21,9},{22,14},{13,20},{2,18}},true);
            path({{2,12},{13,14},{21,9}});line(13,14,13,20);line(8,8,17,10);line(5,15,9,16);break;
        case '1': case '2': {
            float d=view[0]=='1'?1.f:-1.f;
            auto x=[&](float a){return 12+d*(a-12);};
            path({{x(3),16},{x(2),12},{x(8),10},{x(12),6},{x(18),6},{x(21),11},{x(21),16}});
            ring(6,16,2.4f);ring(18,16,2.4f);line(8,16,16,16);line(8,10,20,10);break;
        }
        case '3': case '4':
            path({{2,18},{2,12},{5,9},{7,5},{17,5},{19,9},{22,12},{22,18}},true);
            line(5,10,19,10);
            if(view[0]=='3'){dot(6,14,1.7f);dot(18,14,1.7f);line(10,15,14,15);}
            else {line(2,13,7,13);line(17,13,22,13);box(9,13,6,3);}
            break;
        case '5':
            dl->AddRect(p(6,2),p(18,22),color,4*k,0,pen);
            path({{6,7},{9,10},{15,10},{18,7}});path({{6,18},{9,15},{15,15},{18,18}});break;
        case '6':
            path({{2,19},{5,6},{19,6},{22,19}},true);
            line(8,9,10,16);line(16,9,14,16);break;
        }
    } else if(id=="ps_light_garage"){
        path({{2,10},{12,4},{22,10}});box(4,10,16,10);
        line(8,14,16,14);line(8,17,16,17);
    } else if(id=="ps_light_daylight"){
        ring(12,12,5);line(12,2,12,5);line(12,19,12,22);line(2,12,5,12);line(19,12,22,12);
        line(5,5,7,7);line(17,17,19,19);line(5,19,7,17);line(17,7,19,5);
    } else if(id=="ps_light_night"){
        path({{10,3},{6,5},{3,10},{4,16},{8,20},{14,21},{19,18},{21,14},{16,15},{11,12},{9,8},{10,3}});
        line(17,3,17,9);line(14,6,20,6);
    } else if(id=="ps_light_neutral"){
        ring(12,12,9);line(12,3,12,21);
        line(15,6,15,18);line(18,8,18,16);
    } else if(id=="ps_cam_cycle"||id=="ps_transform_camera"){
        path({{2,7},{7,7},{9,4},{15,4},{17,7},{22,7},{22,20},{2,20}},true);ring(12,13,4);
    } else if(id=="ps_camera_pan"||is("ps_layer_edit_")){
        line(2,12,22,12);line(12,2,12,22);
        for(float d:{-1.f,1.f}){
            path({{9,12+7*d},{12,12+10*d},{15,12+7*d}});
            path({{12+7*d,9},{12+10*d,12},{12+7*d,15}});
        }
    } else if(id.ends_with("_reset")||id.ends_with("_refresh")||id=="ps_recover"){
        dl->PathArcTo(center,8*k,-2.45f,2.95f,24);dl->PathStroke(color,0,pen);
        path({{6,2},{6,8},{12,8}});
    } else if(id=="garage_change_vehicle"||is("garage_vehicle_")){
        path({{3,19},{3,11},{6,5},{18,5},{21,11},{21,19}});box(3,10,18,7);
        dot(7,13.5f,1.4f);dot(17,13.5f,1.4f);
    } else if(id=="garage_open_parts"||id=="garage_part_preview"){
        path({{21,7},{21,11},{17,14},{13,14},{6,21},{3,21},{2,18},{10,10},{10,6},{13,3},{17,3},{13,7},{17,11}},true);
    } else if(id=="garage_open_paint"||id=="ps_tool_1"){
        path({{2,12},{11,3},{20,12},{11,21}},true);line(3,12,19,12);line(6,2,12,8);dot(20,18,2);
    } else if(id=="ps_tool_0"||id=="ps_tab_tools"){
        path({{8,13},{19,2},{22,4},{12,16}},true);
        path({{8,13},{5,14},{2,21},{9,20},{12,16}});
    } else if(id=="ps_tool_2"){
        path({{2,15},{14,3},{22,11},{12,21},{8,21}},true);line(7,10,15,18);line(11,21,22,21);
    } else if(id=="ps_tool_3"||id=="ps_custom_eyedropper"){
        path({{3,21},{4,16},{13,7},{17,11},{8,20}},true);
        line(11,5,19,13);line(14,8,19,3);line(16,10,21,5);dot(20,4,2);
    } else if(id=="ps_design_library"||id=="garage_open_designs"){
        for(float x:{3.f,14.f})for(float y:{3.f,14.f})box(x,y,7,7);
    } else if(id=="ps_group_layers"||id=="ps_preset_add_group"){
        path({{2,8},{12,3},{22,8},{12,13}},true);
        for(float y:{12.f,16.f})path({{2,y},{12,y+5},{22,y}});
    } else if(is("ps_layer_dup_")){
        box(8,8,13,13);path({{5,16},{3,16},{3,3},{16,3},{16,5}});
    } else if(is("ps_layer_del_")||id=="ps_modal_discard"){
        path({{5,7},{7,21},{17,21},{19,7}});line(3,6,21,6);line(9,3,15,3);line(10,10,10,17);line(14,10,14,17);
    } else if(is("ps_layer_lock_")||is("ps_layer_unlock_")||id=="ps_visibility_private"){
        box(5,10,14,11);path({{8,10},{8,6},{10,3},{14,3},{16,6},{16,is("ps_layer_unlock_")?7.f:10.f}});line(12,14,12,17);
    } else if(is("ps_layer_vis_")||is("ps_layer_hidden_")||id.ends_with("_preview")||id=="ps_gallery_view_design"){
        path({{2,12},{7,7},{12,6},{17,7},{22,12},{17,17},{12,18},{7,17}},true);ring(12,12,3);
        if(is("ps_layer_hidden_"))line(3,3,21,21);
    } else if(is("ps_layer_multi_")||is("ps_layer_selected_")){
        box(4,4,16,16);if(is("ps_layer_selected_"))path({{7,12},{11,16},{17,8}});
    } else if(is("ps_layer_rename_")||id=="ps_text_edit_value"){
        path({{3,21},{4,16},{17,3},{21,7},{8,20}},true);line(14,6,18,10);line(13,21,21,21);
    } else if(id=="ps_tab_text"||is("ps_layer_typography_")||id=="ps_text_add"){
        path({{4,8},{4,4},{20,4},{20,8}});line(12,4,12,20);line(8,20,16,20);
    } else if(id=="ps_text_number"){
        for(float x:{9.f,16.f})line(x,3,x-3,21);
        line(4,8,21,8);line(3,16,20,16);
    } else if(id=="ps_uv_workspace"||id=="ps_uv_guides"){
        box(3,3,18,18);line(12,3,12,21);line(3,12,21,12);line(3,3,21,21);
    } else if(id=="ps_finish_properties"||id.ends_with("_filters")){
        for(float y:{6.f,12.f,18.f}){float x=y==12?16:8;line(3,y,x-2,y);ring(x,y,2);line(x+2,y,21,y);}
    } else if(id=="ps_brush_symmetry"||id=="ps_vinyl_flip"||is("ps_vinyl_mirror")){
        line(12,2,12,22);path({{8,6},{2,18},{8,18}},true);path({{16,6},{22,18},{16,18}},true);
    } else if(id=="ps_gallery_search"){
        ring(10,10,7);line(15,15,22,22);
    } else if(id=="ps_share"||id=="ps_local_room_share"){
        ring(5,12,3);ring(18,5,3);ring(18,19,3);line(8,11,15,6);line(8,13,15,18);
    } else if(id.ends_with("_favorite")||id=="ps_gallery_favorites"){
        path({{12,2},{15,9},{22,9},{17,14},{18,21},{12,17},{6,21},{7,14},{2,9},{9,9}},true);
    } else if(id.ends_with("_folder")||id=="ps_file_os"){
        path({{2,5},{9,5},{12,8},{22,8},{21,20},{3,20}},true);line(3,11,21,11);
    } else if(id.ends_with("_save")||id=="ps_save"||id=="ps_save_as"||id=="ps_save_draft"){
        path({{3,3},{17,3},{21,7},{21,21},{3,21}},true);box(7,3,8,6);box(7,14,10,7);
    } else if(is("ps_export_")||id=="ps_import_png"||id=="ps_share_export"||id.ends_with("_download")||is("ps_room_download_")){
        path({{3,16},{3,21},{21,21},{21,16}});
        float d=is("ps_export_")||id=="ps_share_export"?-1.f:1.f;
        line(12,3,12,15);path({{7,9+d},{12,9+6*d},{17,9+d}});
    } else if(is("ps_layer_up_")||is("ps_layer_dn_")||is("ps_group_preview_up")||is("ps_group_preview_down")){
        float d=is("ps_layer_up_")||id.ends_with("_up")?-1.f:1.f;
        line(12,4,12,20);path({{5,12+d},{12,12+8*d},{19,12+d}});
    } else if(id=="ps_stack_add"||id=="ps_wear_new"||is("ps_group_insert_")){
        line(3,12,21,12);line(12,3,12,21);
    } else if(id.ends_with("_apply")||id.ends_with("_confirm")||id.ends_with("_done")||id=="ps_stamp_vinyl"){
        path({{3,12},{9,18},{21,5}});
    } else if(id.ends_with("_cancel")){
        line(5,5,19,19);line(5,19,19,5);
    } else if(id.ends_with("_back")||id=="ps_exit"){
        path({{10,5},{3,12},{10,19}});line(3,12,21,12);
    } else return false;
    return true;
}
} // namespace paint_ui::kit
