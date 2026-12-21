#pragma once
#include "native_garage.h"
#include "career_upgrades.h"
#include "paint_studio.h"
#include "cooker/retail_formats.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <limits>

namespace native_garage {
namespace stored_damage {
struct Zone { unsigned first, last; uint32_t mask; };
inline bool parse_unsigned(const std::string* value, unsigned& result,int base=10) {
    if (!value || value->empty() || value->front()=='-') return false;
    char* end=nullptr;
    auto number=std::strtoul(value->c_str(),&end,base);
    if (end==value->c_str() || *end || number>std::numeric_limits<unsigned>::max()) return false;
    result=unsigned(number);return true;
}
inline std::string lower(std::string name) {
    for (char& c:name) c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return name;
}
// VisualCarLoadLodTable at 0x21ABF8 loads bonesurf_N from bone.mvl
// (falling back to bone.val); each describes first/last bone and group mask.
// Retail uses one all-groups zone when these sections are absent.
inline bool load_zones(const std::string& root,const std::string& stem,std::vector<Zone>& zones) {
    const auto dir=std::filesystem::path(root)/"DATA"/"CAR";
    std::error_code ec;
    eod::cooker::Archive car;std::string error;
    const auto target=lower(stem+".car");
    for (std::filesystem::directory_iterator it(dir,ec),end; !ec&&it!=end; it.increment(ec)) {
        if (lower(it->path().filename().string())==target) {
            if(!car.open(it->path(),error,false)) return false;
            break;
        }
    }
    const auto* file=car.find("bone.mvl");
    if(!file) file=car.find("bone.val");
    if(!file)return false;
    std::vector<eod::cooker::KeyValueSection> sections;
    if(!eod::cooker::parse_key_value_table(car.member_ptr(*file),file->size,sections,error))return false;
    unsigned bones=0;
    for(const auto& section:sections) {
        const auto name=lower(section.name);
        if(name.rfind("bone_",0)==0)++bones;
        if(name.rfind("bonesurf_",0)!=0)continue;
        unsigned first,last,mask;
        if(!parse_unsigned(section.find("first_bone"),first)||
           !parse_unsigned(section.find("last_bone"),last)||
           !parse_unsigned(section.find("group_mask"),mask,16)||
           first>=last||last>164||!mask)return false;
        zones.push_back({first,last,mask});
    }
    if(zones.empty()) {
        // Default zone encloses the bone array, whose stored snapshot has 164 slots.
        // First and last are bounds into that array, not synthetic vertex positions.
        if(!bones||bones>164)return false;
        zones.push_back({0,bones,0xffffffffu});
    }
    return true;
}
// CarApplyDamageSnapshot 0x18D878: each bone stores 3 bytes quantized
// over a 1.016m range around zero. Byte 3 records the native bone flags.
// VisualCarSubmitModel 0x2189C8 uploads the zone at VU qword 0x90, so
// the skin index is 1-based relative to the uploaded first bone.
inline bool deform(const std::vector<paint_studio::MeshTriangle>& pristine,
                   const eod::CarDamagePanelsState& damage,const std::vector<Zone>& zones,
                   std::vector<paint_studio::MeshTriangle>& output) {
    output=pristine;
    const auto* bytes=damage.vertex_deformation;
    // The original snapshot also has eight panel states at +0x29C. Detached
    // panels require the retail per-panel link matrices, not just dent weights.
    // Refuse an inaccurate inspection instead of drawing a missing panel intact.
    const auto* raw=reinterpret_cast<const uint8_t*>(&damage);
    for(unsigned i=0;i<8;++i) if(raw[0x29c+i]>=2) {output.clear();return false;}
    bool any=false;
    for(auto& tri:output) {
        const uint32_t group=1u<<(tri.damage_group&31u);
        const Zone* zone=nullptr;
        for(const auto& z:zones)if(z.mask&group) {
            if(zone){output.clear();return false;}zone=&z;
        }
        for(unsigned v=0;v<3;++v) {
            if(!tri.dent_bound[v])continue;
            if(!zone){output.clear();return false;}
            any=true;
            for(unsigned j=0;j<2;++j) {
                const auto weight=tri.dent_weights[v][j];
                if(std::abs(weight)<1e-6f)continue;
                const unsigned local=tri.dent_bones[v][j];
                // Bone zero points to reserved qword 143, before the V3 dent upload.
                // The runtime renderer treats a non-dent qword as zero offset.
                if(!local)continue;
                if(local>zone->last-zone->first) {output.clear();return false;}
                const unsigned bone=zone->first+local-1;
                if(bone>=164){output.clear();return false;}
                for(unsigned axis=0;axis<3;++axis) {
                    float offset=static_cast<float>(bytes[bone*4+axis])/255.f*1.016f-.508f;
                    tri.v[v][axis]+=offset*weight;
                }
            }
        }
    }
    if(!any)output.clear();
    return any;
}
inline bool& enabled(){static bool on=false;return on;}
inline const eod::CarDamagePanelsState* selected_snapshot(const paint_studio::Studio& studio) {
    if(!studio.is_open() || !is_active() || context().origin!=Origin::Career ||
       studio.garage_slot()<0)return nullptr;
    const auto* car=eod::Garage_GetSlot(static_cast<uint32_t>(studio.garage_slot()));
    if(!car || car->vehicle_id!=studio.vehicle_id())return nullptr;
    return &car->damage;
}
inline bool inspect(const paint_studio::Studio& studio,std::vector<paint_studio::MeshTriangle>& output) {
    const auto* snapshot=selected_snapshot(studio);
    if(!snapshot)return false;
    static std::string root,stem;static std::vector<Zone> zones;static bool valid=false;
    if(root!=studio.game_data_root()||stem!=studio.car_stem()){
        root=studio.game_data_root();stem=studio.car_stem();zones.clear();
        valid=load_zones(root,stem,zones);
    }
    return valid&&deform(studio.mesh_triangles(),*snapshot,zones,output);
}
} // namespace stored_damage

inline bool damage_preview_available(const paint_studio::Studio& studio) {
    std::vector<paint_studio::MeshTriangle> candidate;
    return stored_damage::inspect(studio,candidate);
}
inline bool damage_preview_active(){return stored_damage::enabled();}
inline bool set_damage_preview(const paint_studio::Studio& studio,bool enabled) {
    if(enabled&&!damage_preview_available(studio))return false;
    stored_damage::enabled()=enabled;return true;
}
inline bool damage_preview_mesh(const paint_studio::Studio& studio,std::vector<paint_studio::MeshTriangle>& output) {
    return damage_preview_active()&&stored_damage::inspect(studio,output);
}
} // namespace native_garage
