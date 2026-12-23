#pragma once

// Native garage preview scene. Decode the shipped room and wheel models using
// the same C++ cooker as game assets; keep presentation surfaces outside the
// editable body UV mesh and its compatibility fingerprint.
#include "added_car_files.h"
#include "paint_studio.h"
#include <cmath>
#include <algorithm>
#ifndef EOD_R7_RELEASE
#include "native_garage_preview.h"
#endif
#include "cooker/retail_formats.h"
#include <bit>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <string_view>
#include <unordered_map>

namespace native_garage::scene {
using Vec = std::array<float,3>;
using Lighting = paint_studio::PreviewLighting;
using Model = eod::cooker::DecodedModel;
using Archive = eod::cooker::Archive;
inline Vec plus(Vec a, Vec b) {return {a[0]+b[0],a[1]+b[1],a[2]+b[2]};}
inline Vec scale(Vec a,float s){return {a[0]*s,a[1]*s,a[2]*s};}
inline Vec sub(Vec a, Vec b){return plus(a,scale(b,-1));}
inline float dot(Vec a,Vec b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}
inline Vec unit(Vec a){const auto len=std::sqrt(dot(a,a));return len>1e-6f?scale(a,1.f/len):Vec{0,1,0};}
struct Texture {uint32_t w=0,h=0;std::vector<uint8_t> rgba;};
struct Face {paint_studio::MeshTriangle triangle; int texture=-1;};
struct Room {
    std::vector<Face> bay;
    std::vector<Face> wheels;
    std::vector<Texture> textures;
    std::unordered_map<std::string,int> body_details;
    std::array<std::vector<uint32_t>,6> reflection;
    Vec minimum{}, maximum{};
    Vec car_minimum{}, car_maximum{};
    std::vector<Vec> wheel_contacts;
    bool car_bounds_valid=false;
    float bay_floor_y = 0.f;
    bool loaded=false;
    int cached_width=0,cached_height=0;
    Lighting cached_lighting=Lighting::Garage;
    Lighting reflection_lighting=Lighting::Garage;
    paint_studio::CameraBasis cached_camera{};
    std::vector<uint32_t> cached_background;
    std::vector<float> cached_depth;
};
inline std::string lower(std::string s){for(auto &c:s)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));return s;}
inline int texture_from(Room& room, const Archive& archive, std::string name,
                       std::unordered_map<std::string,int>& cache) {
    if(name.empty()) return -2;
    auto key=lower(name);if(auto it=cache.find(key);it!=cache.end())return it->second;
    auto* member=archive.find(name);
    if(!member && key.ends_with(".tex"))member=archive.find(key.substr(0,key.size()-4)+".tm0");
    eod::cooker::DecodedTexture tex;std::string err;
    if(!member||!eod::cooker::decode_texture(archive.member_ptr(*member),member->size,tex,err)||!tex.width||!tex.height||tex.rgba.size()!=size_t(tex.width)*tex.height*4){cache[key]=-2;return -2;}
    const int index=static_cast<int>(room.textures.size());room.textures.push_back({tex.width,tex.height,std::move(tex.rgba)});cache[key]=index;return index;
}
inline void append_model(Room& room,std::vector<Face>& target,const Archive& archive,const Model& model,
                         Vec location={},Vec stretch={1,1,1},bool flip=false) {
    std::unordered_map<std::string,int> cache;
    for(const auto& part:model.parts){
        const auto name=lower(part.texture);
        // Decals baked to the bay shadow are blended proxy surfaces, not room geometry.
        if(name.starts_with("ps-shad"))continue;
        int tex=texture_from(room,archive,part.texture,cache);
        for(size_t i=0;i+2<part.indices.size();i+=3){Face face;face.texture=tex;
            bool valid=true;for(int k=0;k<3;++k){const auto id=part.indices[i+k];if(id>=part.vertices.size()){valid=false;break;}
                const auto& v=part.vertices[id];for(int j=0;j<3;++j){float s=stretch[j]*((flip&&(j==0||j==2))?-1.f:1.f);face.triangle.v[k][j]=location[j]+v.pos[j]*s;face.triangle.n[k][j]=v.normal[j]/s;}
                std::copy_n(v.uv,2,face.triangle.uv[k]);}
            if(valid)target.push_back(std::move(face));}
    }
}
inline bool load_model(const Archive& archive,const std::string& name, Model& m){auto* entry=archive.find(name);std::string e;return entry&&eod::cooker::decode_model_file(archive.member_ptr(*entry),entry->size,m,e);}
// Retail model_control::LoadWheelFit (f_002B0D20) uses the physics
// chassis wheelbase/track widths and the first value of each axle ride range.
// WheelClass assets are independent of the physics tire size. In particular,
// TOP requests the 23.7-inch compact visual mesh but has a 28-inch physics tire.
struct WheelFit {
    float front_track=0,rear_track=0,wheelbase=0,front_radius=0,rear_radius=0;
    float front_ride=0,rear_ride=0;
    std::string front_class,rear_class;
    float hub_height() const { return rear_radius-rear_ride; }
};
inline float table_number(const eod::cooker::KeyValueSection& s,std::string_view name,float fallback=0){if(auto* v=s.find(name)){char* end=nullptr;float f=std::strtof(v->c_str(),&end);if(end!=v->c_str()&&std::isfinite(f)&&f>0)return f;}return fallback;}
inline bool read_wheel_fit(const Archive& car, WheelFit& fit){
    auto* entry=car.find("physics.val");std::vector<eod::cooker::KeyValueSection> table;std::string error;
    if(!entry||!eod::cooker::parse_key_value_table(car.member_ptr(*entry),entry->size,table,error))return false;
    for(const auto& section:table){auto name=lower(section.name);
        if(name=="chassis"){fit.front_track=table_number(section,"ftrack")*.0254f;fit.rear_track=table_number(section,"rtrack",fit.front_track/.0254f)*.0254f;fit.wheelbase=table_number(section,"wheelbase")*.0254f;}
        if(name=="front"||name=="rear"){
            std::string cl;if(auto* value=section.find("wheel_class"))cl=lower(*value);
            const float radius=table_number(section,"tire_diameter")*.0127f;
            const float ride=table_number(section,"ride")*.0254f;
            if(name=="front"){fit.front_class=cl;fit.front_radius=radius;fit.front_ride=ride;}
            else{fit.rear_class=cl;fit.rear_radius=radius;fit.rear_ride=ride;}
        }
    }
    // Retail axle tables commonly inherit the entire front wheel class/size.
    if(fit.rear_class.empty())fit.rear_class=fit.front_class;
    if(fit.rear_radius==0)fit.rear_radius=fit.front_radius;
    if(fit.rear_ride==0)fit.rear_ride=fit.front_ride;
    return fit.front_track>.4f&&fit.front_track<3.5f&&fit.rear_track>.4f&&fit.rear_track<3.5f&&fit.wheelbase>1.f&&fit.wheelbase<8.f&&fit.front_radius>.1f&&fit.front_radius<.9f&&fit.rear_radius>.1f&&fit.rear_radius<.9f&&fit.front_ride>0&&fit.rear_ride>0&&!fit.front_class.empty();
}
// Retail WheelClass::Load (f_0021F780) reads the class VAL's model base.
// WheelClass::LoadModels (f_0021F3A0) loads base + LOD1 fallback for LOD0,
// and f_00220740 submits this authored model at the hub without resizing it.
inline bool load_retail_wheel(const Archive& race,const std::string& key,Model& wheel){
    const auto* entry=race.find(key+".val");std::string error;std::vector<eod::cooker::KeyValueSection> table;
    if(!entry||!eod::cooker::parse_key_value_table(race.member_ptr(*entry),entry->size,table,error))return false;
    for(const auto& section:table)if(lower(section.name)=="model")if(const auto* base=section.find("base")){
        return load_model(race,*base+"0.mod",wheel)||load_model(race,*base+"1.mod",wheel);
    }
    return false;
}
inline bool open_car_archive(Archive& car, const std::filesystem::path& root, const std::string& stem, std::string& error) {
    if(const auto added=added_car::body(stem);!added.empty())return car.open(added,error);
    const auto directory=root/"DATA"/"CAR";
    const auto exact=lower(stem)+".car";
    const auto legacy=stem.size()>8?lower(stem.substr(0,6))+"_1.car":exact;
    std::filesystem::path fallback;
    std::error_code ec;
    for(std::filesystem::directory_iterator it(directory,ec),end;!ec&&it!=end;it.increment(ec)){
        const auto name=lower(it->path().filename().string());
        if(name==exact)return car.open(it->path(),error);
        if(name==legacy)fallback=it->path();
    }
    return !fallback.empty()&&car.open(fallback,error);
}
inline bool load(Room& room,const std::filesystem::path& root,const std::string& stem){
    room={};std::string error;Archive bay;Model model;
    if(!bay.open(root/"DATA"/"RES"/"PAINTKIT.RES",error)||!load_model(bay,"paint.mod",model))return false;
    // The retail model_control frame submits the bay with a translation of
    // 0x3E4FDF3B metres along the vehicle's up axis (f_002AE250, 0x2AF6F8).
    // Keep the body and wheel hub coordinates in that same model space.
    float floor_y=0.f;bool floor_found=false;
    for(const auto& part:model.parts){
        if(lower(part.texture)!="ps-flor.tex"||part.vertices.empty())continue;
        float sum=0.f,lowest=part.vertices.front().pos[1],highest=lowest;
        for(const auto& vertex:part.vertices){
            sum+=vertex.pos[1];lowest=std::min(lowest,vertex.pos[1]);highest=std::max(highest,vertex.pos[1]);
        }
        if(highest-lowest<.1f&&std::abs(sum/part.vertices.size())<1.f){floor_y=sum/part.vertices.size();floor_found=true;break;}
    }
    const Vec bay_offset{0.f,std::bit_cast<float>(0x3e4fdf3bu),0.f};
    room.bay_floor_y=(floor_found?floor_y:0.f)+bay_offset[1];
    room.minimum=plus(model.bbox_min,bay_offset);room.maximum=plus(model.bbox_max,bay_offset);
    append_model(room,room.bay,bay,model,bay_offset);
    // Retail car bodies reference shared interior, engine and glass maps. They
    // stay on their authored material; only the actual livery uses the canvas.
    Archive car,race;
    const bool car_loaded = open_car_archive(car,root,stem,error);
    std::vector<std::string> detail_names = {"all_intr.tex", "C_Detail.tex", "Chassis.tex", "Dash.tex",
        "DPanel.tex", "Engine.tex", "Cockpit2.tex", "Drvr_hlm.tex", "Brake.tex", "ExDetail.tex",
        "casket.tex", "interior.tex", "BIntr.tex"};
    Model car_model;
    if (car_loaded && (load_model(car, "low1.mod", car_model) || load_model(car, "low0.mod", car_model))) {
        room.car_minimum=car_model.bbox_min;room.car_maximum=car_model.bbox_max;
        room.car_bounds_valid=room.car_maximum[0]>room.car_minimum[0]&&room.car_maximum[2]>room.car_minimum[2];
        for (const auto& part : car_model.parts) {
            if (!part.texture.empty()) detail_names.push_back(part.texture);
        }
    }
    auto load_details = [&](const Archive& archive) {
        std::unordered_map<std::string,int> cache;
        for (const auto& name : detail_names) {
            const auto key = lower(name);
            if (room.body_details.contains(key)) continue;
            const int id = texture_from(room, archive, name, cache);
            if (id >= 0) room.body_details.emplace(key, id);
        }
    };
    if (car_loaded) load_details(car);
    for (const char* archive_name : {"HOBBYSET.RES", "RACE.RES"}) {
        Archive details;
        if (details.open(root/"DATA"/"RES"/archive_name,error)) load_details(details);
    }
    WheelFit fit;Archive added;
    if(car_loaded && read_wheel_fit(car,fit)&&race.open(root/"DATA"/"RES"/"RACE.RES",error)){
        for(int axle=0;axle<2;++axle){Model wheel;const auto& type=axle?fit.rear_class:fit.front_class;
            const Archive* from=&race;
            if(!load_retail_wheel(race,type,wheel)){
                const auto file=added_car::wheels(type);
                if(file.empty()||!added.open(file,error)||!load_retail_wheel(added,type,wheel))continue;
                from=&added;
            }
            const float track=axle?fit.rear_track:fit.front_track;
            for(int side=-1;side<=1;side+=2){
                // f_002B1270 uses the same computed hub Y on every wheel;
                // on the left it turns the model through pi around Y.
                const Vec hub{side*track*.5f,fit.hub_height(),fit.wheelbase*(axle?-.5f:.5f)};
                room.wheel_contacts.push_back({hub[0],room.bay_floor_y,hub[2]});
                append_model(room,room.wheels,*from,wheel,hub,{1,1,1},side<0);
            }
        }
    }
    room.loaded=!room.bay.empty()&&room.car_bounds_valid&&room.wheel_contacts.size()==4&&!room.wheels.empty();
    return room.loaded;
}

inline bool camera_equal(const paint_studio::CameraBasis& a,const paint_studio::CameraBasis& b) {
    return a.fov_deg==b.fov_deg
        && std::equal(a.eye,a.eye+3,b.eye) && std::equal(a.forward,a.forward+3,b.forward)
        && std::equal(a.right,a.right+3,b.right) && std::equal(a.up,a.up+3,b.up);
}
inline Vec from(const float* v){return {v[0],v[1],v[2]};}

// Reference-only comparison fixtures. Never compiled into the game.
#ifndef EOD_R7_RELEASE
struct ViewVertex {Vec position,normal;float u,v,depth,sx,sy;};

inline ViewVertex lerp(const ViewVertex& a,const ViewVertex& b,float t){return {plus(a.position,scale(sub(b.position,a.position),t)),plus(a.normal,scale(sub(b.normal,a.normal),t)),a.u+(b.u-a.u)*t,a.v+(b.v-a.v)*t,a.depth+(b.depth-a.depth)*t,0,0};}
inline float edge(const ViewVertex&a,const ViewVertex&b,float x,float y){return (x-a.sx)*(b.sy-a.sy)-(y-a.sy)*(b.sx-a.sx);}
inline int coord(float v,uint32_t dim,bool wrap){v=wrap?v-std::floor(v):std::clamp(v,0.f,1.f);return std::clamp(int(v*(dim-1)+.5f),0,int(dim)-1);}
struct Sample {Vec rgb;float alpha;};
inline int texel_index(int i,int dim,bool wrap){
    return wrap?(i%dim+dim)%dim:std::clamp(i,0,dim-1);
}
inline Sample bilinear_sample(const std::vector<uint8_t>& rgba,uint32_t w,uint32_t h,float u,float v,bool wrap){
    u=wrap?u-std::floor(u):std::clamp(u,0.f,1.f);
    v=wrap?v-std::floor(v):std::clamp(v,0.f,1.f);
    float x=u*w-.5f,y=v*h-.5f;
    const int ix=int(std::floor(x)),iy=int(std::floor(y));
    const float fx=x-ix,fy=y-iy;
    const int x0=texel_index(ix,w,wrap),x1=texel_index(ix+1,w,wrap);
    const int y0=texel_index(iy,h,wrap),y1=texel_index(iy+1,h,wrap);
    const auto* a=&rgba[(size_t(y0)*w+x0)*4];const auto* b=&rgba[(size_t(y0)*w+x1)*4];
    const auto* c=&rgba[(size_t(y1)*w+x0)*4];const auto* d=&rgba[(size_t(y1)*w+x1)*4];
    auto channel=[&](int ch){return (a[ch]+(b[ch]-a[ch])*fx)*(1.f-fy)+(c[ch]+(d[ch]-c[ch])*fx)*fy;};
    return {{channel(0),channel(1),channel(2)},channel(3)};
}
inline float ground_shadow(const Room& room,Vec position,bool daylight){
    if(!room.car_bounds_valid)return 1.f;
    const Vec center=scale(plus(room.car_minimum,room.car_maximum),.5f);
    const Vec extent=scale(sub(room.car_maximum,room.car_minimum),.5f);
    // A grounded soft capsule follows the real vehicle footprint. Tight tire
    // contact AO rings anchor all four wheels directly into the damp floor.
    const float dx=(position[0]-center[0]+(daylight?-.10f:.10f))/(extent[0]+.26f);
    const float dz=std::max(0.f,std::abs(position[2]-center[2])-.68f*extent[2])/(extent[2]*.32f+.24f);
    const float q=dx*dx+dz*dz;
    const float f=std::max(0.f,1.f-q/1.45f);
    float shade=1.f-.78f*f*f;
    for(auto contact:room.wheel_contacts){
        const float cx=(position[0]-contact[0])/.28f,cz=(position[2]-contact[2])/.36f;
        const float cq=cx*cx+cz*cz;
        if(cq<1.f)shade*=1.f-.54f*(1.f-cq)*(1.f-cq);
    }
    return shade;
}
inline float floor_puddle_mask(float x,float z){
    // Deterministic low-frequency damp concrete wetness variation (no textures needed).
    const float a=std::sin(x*1.15f+.4f)*std::cos(z*.92f-.7f);
    const float b=std::sin(x*2.6f-z*1.9f+1.2f)*.5f;
    const float c=std::cos(x*.55f+z*1.4f-.3f)*.45f;
    const float v=(a+b+c)*.48f+.5f;
    return std::clamp((v-.38f)/.42f,0.f,1.f);
}
constexpr int env_size=96;
inline Vec environment(const Room& room,Vec r){
    // Cube face orientations match the six cameras used to actually render the bay.
    const float x=std::abs(r[0]), y=std::abs(r[1]), z=std::abs(r[2]);int face;float u,v,d;
    if(x>=y&&x>=z){face=r[0]>0?0:1;d=x;u=(r[0]>0?-r[2]:r[2]);v=r[1];}
    else if(y>=z){face=r[1]>0?2:3;d=y;u=r[0];v=r[1]>0?-r[2]:r[2];}
    else{face=r[2]>0?4:5;d=z;u=r[2]>0?r[0]:-r[0];v=r[1];}
    if(room.reflection[face].size()!=size_t(env_size*env_size)||d<1e-6f)return {90,90,90};
    const int sx=coord(.5f+.5f*u/d,env_size,false),sy=coord(.5f-.5f*v/d,env_size,false);
    uint32_t p=room.reflection[face][sy*env_size+sx];return {float(p&255),float((p>>8)&255),float((p>>16)&255)};
}
inline Vec sample_shop_lights(Vec r,Lighting lighting){
    // Analytic overhead fluorescent tube strips / softboxes so Gloss, Pearl,
    // Metallic and Chrome catch razor-sharp linear highlights even at 96x96.
    const float y=r[1];
    if(lighting==Lighting::Garage){
        Vec out{0,0,0};
        if(y>0.06f){
            // Warm overhead ceiling pendant + twin parallel fluorescent bay tubes.
            const float px=r[0]/std::max(.2f,y), pz=r[2]/std::max(.2f,y);
            const float strip_l=std::exp(-std::pow((px+.62f)*7.5f,2.f))*std::exp(-std::pow(pz*.72f,4.f));
            const float strip_r=std::exp(-std::pow((px-.62f)*7.5f,2.f))*std::exp(-std::pow(pz*.72f,4.f));
            const float dome=std::exp(-(px*px+pz*pz)*3.8f);
            const float wall_l=std::exp(-std::pow((y-.34f)*9.0f,2.f))*std::exp(-std::pow((r[0]+.8f)*2.4f,2.f))*std::max(0.f,-r[0]);
            const float wall_r=std::exp(-std::pow((y-.34f)*9.0f,2.f))*std::exp(-std::pow((r[0]-.8f)*2.4f,2.f))*std::max(0.f,r[0]);
            const float energy=(strip_l+strip_r)*1.25f+dome*1.05f+(wall_l+wall_r)*.85f;
            out={255.f*energy,238.f*energy,204.f*energy};
        }
        return out;
    }
    if(lighting==Lighting::Daylight){
        const float sky=std::clamp(y*1.4f+.15f,0.f,1.f);
        const float sun=std::pow(std::max(0.f,dot(r,unit({-.31f,.86f,.405f}))),48.f)*2.2f;
        return {195.f*sky+255.f*sun,212.f*sky+248.f*sun,242.f*sky+232.f*sun};
    }
    if(lighting==Lighting::Night){
        const float f1=std::pow(std::max(0.f,dot(r,unit({.62f,.58f,.52f}))),36.f)*1.75f;
        const float f2=std::pow(std::max(0.f,dot(r,unit({-.68f,.52f,-.50f}))),28.f)*1.35f;
        return {190.f*f1+110.f*f2,216.f*f1+150.f*f2,255.f*(f1+f2)};
    }
    // Neutral studio softbox dome.
    const float top=std::clamp(y*1.1f+.25f,0.f,1.f);
    const float band=std::exp(-std::pow((y-.48f)*5.5f,2.f))*.75f;
    const float v=215.f*(top*.45f+band);
    return {v,v,v*1.02f};
}
inline void draw_faces(const Room& room,const std::vector<Face>& faces,const paint_studio::CameraBasis& camera,
                       const std::vector<uint8_t>& canvas,uint32_t tw,uint32_t th,int width,int height,std::vector<uint32_t>& pixels,
                       std::vector<float>& depth,const paint_studio::PaintMaterial* material,Lighting lighting,bool room_cutaway=false,bool bay_surface=false){
    const bool daylight=lighting==Lighting::Daylight;
    const bool night=lighting==Lighting::Night;
    const bool neutral=lighting==Lighting::Neutral;
    const Vec eye=from(camera.eye),forward=from(camera.forward),right=from(camera.right),up=from(camera.up);
    const float vv=std::tan(camera.fov_deg*.00872664626f),hh=vv*width/height;if(!(vv>0&&hh>0))return;
    const Vec light=daylight?unit({-.31f,.86f,.405f}):unit({.58f,.7f,.42f});
    const Vec fill=unit({-.72f,.35f,.60f});
    const Vec rim=unit({.05f,.72f,-.69f});
    for(const auto& f:faces){std::array<ViewVertex,5> polygon{},clipped{};size_t nc=0;
        for(int i=0;i<3;++i){const auto p=from(f.triangle.v[i]);polygon[i]={p,from(f.triangle.n[i]),f.triangle.uv[i][0],f.triangle.uv[i][1],dot(sub(p,eye),forward),0,0};}
        if(room_cutaway){
            // Keep a long orbit from being blocked by the near room shell. No
            // change is made to the body camera or to mesh-based paint picks.
            const auto n=unit(plus(plus(polygon[0].normal,polygon[1].normal),polygon[2].normal));
            if(dot(n,sub(eye,polygon[0].position))<0)continue;
        }
        constexpr float near=.06f;
        for(int i=0;i<3;++i){const auto& a=polygon[i];const auto& b=polygon[(i+1)%3];bool ai=a.depth>=near,bi=b.depth>=near;
            if(ai)clipped[nc++]=a;if(ai!=bi)clipped[nc++]=lerp(a,b,(near-a.depth)/(b.depth-a.depth));}
        if(nc<3)continue;
        for(size_t k=0;k<nc;++k){auto& p=clipped[k];auto d=sub(p.position,eye);p.sx=width*(.5f+dot(d,right)/(2*p.depth*hh));p.sy=height*(.5f-dot(d,up)/(2*p.depth*vv));}
        for(size_t k=1;k+1<nc;++k){const auto&a=clipped[0];const auto&b=clipped[k];const auto&c=clipped[k+1];const float area=edge(a,b,c.sx,c.sy);if(!std::isfinite(area)||std::abs(area)<1e-5f)continue;
            const int xmin=int(std::clamp(std::floor(std::min({a.sx,b.sx,c.sx})),0.f,float(width-1))),xmax=int(std::clamp(std::ceil(std::max({a.sx,b.sx,c.sx})),0.f,float(width-1)));
            const int ymin=int(std::clamp(std::floor(std::min({a.sy,b.sy,c.sy})),0.f,float(height-1))),ymax=int(std::clamp(std::ceil(std::max({a.sy,b.sy,c.sy})),0.f,float(height-1)));
            for(int y=ymin;y<=ymax;++y)for(int x=xmin;x<=xmax;++x){float wa=edge(b,c,x+.5f,y+.5f)/area,wb=edge(c,a,x+.5f,y+.5f)/area,wc=1-wa-wb;if(wa<0||wb<0||wc<0)continue;
                float qa=wa/a.depth,qb=wb/b.depth,qc=wc/c.depth,q=qa+qb+qc;size_t at=size_t(y)*width+x;if(q<=depth[at])continue;qa/=q;qb/=q;qc/=q;
                float u=a.u*qa+b.u*qb+c.u*qc,v=a.v*qa+b.v*qb+c.v*qc; if(!std::isfinite(u)||!std::isfinite(v))continue;
                Sample sampled{{145,145,145},255.f};
                if(f.texture>=0){const auto&t=room.textures[f.texture];sampled=bilinear_sample(t.rgba,t.w,t.h,u,v,true);}
                else if(f.texture==-1&&tw&&th&&canvas.size()==size_t(tw)*th*4){sampled=bilinear_sample(canvas,tw,th,u,v,false);}
                Vec rgb=sampled.rgb;const float alpha=sampled.alpha;
                if(alpha<24)continue;
                const Vec n=unit(plus(plus(scale(a.normal,qa),scale(b.normal,qb)),scale(c.normal,qc)));
                const bool body=f.texture==-1&&material;
                const float nl=std::max(0.f,dot(n,light)),nf=std::max(0.f,dot(n,fill)),nr=std::max(0.f,dot(n,rim));
                const Vec pos=plus(plus(scale(a.position,qa),scale(b.position,qb)),scale(c.position,qc));
                // Dramatic overhead garage bay stage lighting: lower ambient
                // floor with ground-bounce darkening so saturated paints read
                // rich and sculptural instead of flat pastel.
                const float up_hemi=.5f+.5f*n[1];
                float illum=daylight?(.48f+.20f*up_hemi+.42f*nl):(.16f+.14f*up_hemi+.58f*nl+.16f*nf+.18f*nr);
                Vec key_direction=light,fill_direction=fill;
                float spec_strength=1.18f;
                if(night){
                    const Vec key_delta=sub({3.4f,3.6f,3.2f},pos);
                    const Vec fill_delta=sub({-3.8f,3.1f,-2.2f},pos);
                    key_direction=unit(key_delta);fill_direction=unit(fill_delta);
                    const float key=std::max(0.f,dot(n,key_direction))*std::min(1.4f,25.f/(4.f+dot(key_delta,key_delta)));
                    const float bounce=std::max(0.f,dot(n,fill_direction))*std::min(1.1f,20.f/(4.f+dot(fill_delta,fill_delta)));
                    illum=.11f+.82f*key+.36f*bounce;
                    spec_strength=1.35f;
                }else if(neutral){
                    illum=.68f+.10f*up_hemi+.14f*nl+.09f*nf+.06f*nr;
                    spec_strength=.80f;
                }
                if(bay_surface){
                    const float radius=pos[0]*pos[0]+.42f*pos[2]*pos[2];
                    const float spot=night?(.32f+.68f/(1.f+.14f*radius)):
                                     neutral?(.74f+.26f/(1.f+.06f*radius)):
                                     daylight?(.70f+.32f/(1.f+.06f*radius)):
                                              (.42f+.76f/(1.f+.14f*radius));
                    const float room_exposure=night?.42f:neutral?.72f:daylight?.82f:.52f;
                    illum=room_exposure*illum*spot;
                    const bool is_floor=n[1]>.7f&&std::abs(pos[1]-room.bay_floor_y)<.075f;
                    float shadow=1.f;
                    if(is_floor){
                        shadow=ground_shadow(room,pos,daylight);
                        illum*=shadow;
                    }
                    rgb=scale(rgb,illum);
                    if(!daylight&&!night&&!neutral){
                        // Subtle warm tungsten key pool on garage bay surfaces.
                        const float warm=std::clamp(1.f/(1.f+.11f*radius),0.f,1.f);
                        rgb[0]*=1.f+.08f*warm;
                        rgb[1]*=1.f+.01f*warm;
                        rgb[2]*=1.f-.08f*warm;
                    }
                    if(is_floor&&!neutral){
                        // Damp concrete floor puddles reflecting overhead lamps.
                        const float wet=floor_puddle_mask(pos[0],pos[2]);
                        if(wet>.05f){
                            const Vec view=unit(sub(eye,pos));
                            const Vec reflect=unit(sub(scale(n,2*dot(n,view)),view));
                            const Vec lamp=sample_shop_lights(reflect,lighting);
                            const float fres=.06f+.94f*std::pow(1.f-std::max(0.f,dot(n,view)),4.f);
                            const float amt=wet*shadow*(.18f+.62f*fres)*(night?.55f:daylight?.32f:.46f);
                            const Vec env=environment(room,reflect);
                            for(int ch=0;ch<3;++ch)rgb[ch]=rgb[ch]*(1.f-amt*.45f)+(env[ch]*.52f+lamp[ch]*.65f)*amt;
                        }
                    }
                }else if(body){
                    Vec view=unit(sub(eye,pos));
                    Vec reflect=unit(sub(scale(n,2*dot(n,view)),view));
                    const Vec shop=sample_shop_lights(reflect,lighting);
                    auto env=environment(room,reflect);
                    for(int ch=0;ch<3;++ch)env[ch]=std::min(255.f,env[ch]*.85f+shop[ch]);
                    Vec half=unit(plus(view,key_direction));
                    const float rough=std::clamp(material->roughness,.04f,1.f);
                    const float key_power=std::clamp(2.f/(rough*rough+.0018f),2.f,260.f);
                    const float spec=std::pow(std::max(0.f,dot(n,half)),key_power);
                    const Vec fill_half=unit(plus(view,fill_direction));
                    const float fill_spec=.34f*std::pow(std::max(0.f,dot(n,fill_half)),std::max(2.f,key_power*.38f));
                    const Vec rim_half=unit(plus(view,rim));
                    const float rim_spec=.24f*std::pow(std::max(0.f,dot(n,rim_half)),std::max(3.f,key_power*.28f));
                    float metal=std::clamp(material->metallic,0.f,1.f);
                    float fresnel=.04f+.96f*std::pow(1.f-std::max(0.f,dot(n,view)),5.f);
                    float refl=std::clamp((metal+(1.f-metal)*fresnel*std::max(.08f,material->clearcoat))*(1.f-.82f*rough),0.f,.96f);
                    // Subtle metallic flake sparkle on Metallic finishes.
                    float flake=0.f;
                    if(material->effect==1){
                        const uint32_t h=uint32_t(int(pos[0]*97.f)*73856093)^uint32_t(int(pos[1]*97.f)*19349663)^uint32_t(int(pos[2]*97.f)*83492791);
                        if((h&31u)==0u)flake=.22f*std::max(0.f,dot(n,half))*(1.f-rough);
                    }
                    const float vh=std::clamp(dot(view,half),0.f,1.f);
                    const float transmitted=std::sqrt(std::max(0.f,1.f-(1.f-vh*vh)/(1.53f*1.53f)));
                    const float wave[3]={650,530,450};
                    for(int ch=0;ch<3;++ch){
                        const float pearl=material->effect==2?(.085f+.065f*std::cos(6.2831853f*2.f*1.53f*355.f*transmitted/wave[ch])):.035f;
                        const float tint=(1.f-metal)*.14f+metal*(.25f+.75f*rgb[ch]/255.f);
                        const float env_tint=metal?(.20f+.80f*rgb[ch]/255.f):(.86f+.14f*rgb[ch]/255.f);
                        const float base_diff=rgb[ch]*illum*(1.f-metal*.55f)*(1.f-refl*.65f);
                        const float coat_spec=(spec+fill_spec+rim_spec)*spec_strength*255.f*material->clearcoat*.85f*(1.f-rough*.75f);
                        const float metal_spec=spec*spec_strength*255.f*tint;
                        rgb[ch]=base_diff+env[ch]*refl*env_tint+coat_spec+metal_spec*(1.f-rough*.5f)+spec*spec_strength*255.f*pearl+flake*255.f;
                    }
                }else rgb=scale(rgb,illum);
                if(night){rgb[0]*=.86f;rgb[1]*=.94f;rgb[2]*=1.06f;}
                if(alpha<250){const uint32_t dst=pixels[at];const float a=alpha/255.f;rgb=plus(scale(rgb,a),scale(Vec{float(dst&255),float((dst>>8)&255),float((dst>>16)&255)},1.f-a));}
                pixels[at]=preview::detail::pack_pixel(rgb[0],rgb[1],rgb[2]);depth[at]=q;
            }
        }
    }
}
inline void prepare_reflection(Room& room,Lighting lighting){
    if(!room.reflection[0].empty()&&room.reflection_lighting==lighting)return;
    room.reflection_lighting=lighting;
    constexpr Vec forwards[]={{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
    constexpr Vec rights[]={{0,0,-1},{0,0,1},{1,0,0},{1,0,0},{1,0,0},{-1,0,0}};
    constexpr Vec ups[]={{0,1,0},{0,1,0},{0,0,-1},{0,0,1},{0,1,0},{0,1,0}};
    for(int i=0;i<6;++i){paint_studio::CameraBasis cam;cam.eye[1]=.75f;cam.fov_deg=90;
        std::copy(forwards[i].begin(),forwards[i].end(),cam.forward);std::copy(rights[i].begin(),rights[i].end(),cam.right);std::copy(ups[i].begin(),ups[i].end(),cam.up);
        room.reflection[i].assign(env_size*env_size,0xff1a1a1d);std::vector<float> depth(env_size*env_size,0);
        draw_faces(room,room.bay,cam,{},0,0,env_size,env_size,room.reflection[i],depth,nullptr,lighting);
        // Bake crisp analytic overhead shop-lamp tubes & skylights directly into cubemap texels.
        for(int sy=0;sy<env_size;++sy){
            const float v=1.f-2.f*(sy+.5f)/env_size;
            for(int sx=0;sx<env_size;++sx){
                const float u=2.f*(sx+.5f)/env_size-1.f;
                const Vec dir=unit(plus(forwards[i],plus(scale(rights[i],u),scale(ups[i],v))));
                const Vec lamp=sample_shop_lights(dir,lighting);
                if(lamp[0]+lamp[1]+lamp[2]>1.f){
                    uint32_t& px=room.reflection[i][sy*env_size+sx];
                    const float r=float(px&255)+lamp[0]*.55f;
                    const float g=float((px>>8)&255)+lamp[1]*.55f;
                    const float b=float((px>>16)&255)+lamp[2]*.55f;
                    px=preview::detail::pack_pixel(r,g,b);
                }
            }
        }
    }
}
inline bool render(Room& room,const std::vector<paint_studio::MeshTriangle>& body,const paint_studio::CameraBasis& camera,
                   const std::vector<uint8_t>& canvas,uint32_t tw,uint32_t th,int width,int height,std::vector<uint32_t>& pixels,
                   const paint_studio::PaintMaterial& material,Lighting lighting){
    if(!room.loaded||body.empty()||width<=0||height<=0||width>2048||height>2048||canvas.size()!=size_t(tw)*th*4)return false;
    prepare_reflection(room,lighting);
    // A paint edit touches the canvas and material but does not move the bay
    // or fitted wheels. Reuse their color and depth until the camera changes.
    if(room.cached_width!=width||room.cached_height!=height||room.cached_lighting!=lighting||
       !camera_equal(room.cached_camera,camera)){
        room.cached_background.assign(size_t(width)*height,0xff232323);
        room.cached_depth.assign(room.cached_background.size(),0.f);
        bool outside=false;
        for(size_t axis=0;axis<3;++axis)
            outside|=camera.eye[axis]<room.minimum[axis]||camera.eye[axis]>room.maximum[axis];
        draw_faces(room,room.bay,camera,{},0,0,width,height,room.cached_background,room.cached_depth,nullptr,lighting,outside,true);
        draw_faces(room,room.wheels,camera,{},0,0,width,height,room.cached_background,room.cached_depth,nullptr,lighting);
        room.cached_width=width;room.cached_height=height;room.cached_lighting=lighting;room.cached_camera=camera;
    }
    pixels=room.cached_background;
    auto depth=room.cached_depth;
    std::vector<Face> faces;faces.reserve(body.size());for(auto& tri:body){
        const auto sep=tri.part_name.find(':');const auto name=lower(sep==std::string::npos?tri.part_name:tri.part_name.substr(sep+1));
        const auto detail=room.body_details.find(name);
        const int texture = tri.paintable ? -1 : (detail == room.body_details.end() ? -2 : detail->second);
        faces.push_back({tri, texture});
    }
    draw_faces(room,faces,camera,canvas,tw,th,width,height,pixels,depth,&material,lighting);return true;
}

// Keep the original daylight toggle for existing renderer callers.
inline bool render(Room& room,const std::vector<paint_studio::MeshTriangle>& body,const paint_studio::CameraBasis& camera,
                   const std::vector<uint8_t>& canvas,uint32_t tw,uint32_t th,int width,int height,std::vector<uint32_t>& pixels,
                   const paint_studio::PaintMaterial& material,bool daylight){
    return render(room,body,camera,canvas,tw,th,width,height,pixels,material,
                  daylight?Lighting::Daylight:Lighting::Garage);
}
#endif
} // namespace native_garage::scene
