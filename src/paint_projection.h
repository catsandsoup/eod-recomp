#pragma once
#include "paint_studio.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace paint_studio::projection {
// The projector is attached to a triangle in the undeformed mesh. Its tangent
// frame follows the surface UV axes, but dimensions/depth are model-space units.
using V3 = std::array<float,3>;
inline V3 vec(const float* p) { return {p[0],p[1],p[2]}; }
inline V3 sub(V3 a,V3 b) { return {a[0]-b[0],a[1]-b[1],a[2]-b[2]}; }
inline V3 add(V3 a,V3 b) { return {a[0]+b[0],a[1]+b[1],a[2]+b[2]}; }
inline V3 mul(V3 a,float s) { return {a[0]*s,a[1]*s,a[2]*s}; }
inline float dot(V3 a,V3 b) { return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }
inline V3 cross(V3 a,V3 b) { return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]}; }
inline bool unit(V3& a) { const float len=std::sqrt(dot(a,a));if(!std::isfinite(len)||len<1e-7f)return false;a=mul(a,1.f/len);return true; }
inline float edge(float ax,float ay,float bx,float by,float px,float py) { return (px-ax)*(by-ay)-(py-ay)*(bx-ax); }
inline bool bary(const MeshTriangle& t,float u,float v,V3& b) {
    const auto* a=t.uv[0];const auto* c=t.uv[1];const auto* d=t.uv[2];
    const float area=edge(a[0],a[1],c[0],c[1],d[0],d[1]);
    if(!std::isfinite(area)||std::abs(area)<1e-10f)return false;
    b[0]=edge(c[0],c[1],d[0],d[1],u,v)/area;
    b[1]=edge(d[0],d[1],a[0],a[1],u,v)/area;b[2]=1-b[0]-b[1];
    return b[0]>=-1e-5f&&b[1]>=-1e-5f&&b[2]>=-1e-5f;
}
inline V3 interpolate(const float (&values)[3][3], V3 b) {
    V3 out{};for(int i=0;i<3;++i)for(int k=0;k<3;++k)out[k]+=values[i][k]*b[i];return out;
}
// Bumpers are painted on canvases of their own, so inside a bumper domain only
// that bumper's triangles exist. Body keeps the whole mesh as it always had.
inline bool in_domain(const MeshTriangle& t,PaintSurface domain) { return domain==PaintSurface::Body||surface_of(t)==domain; }
struct Frame { V3 anchor,normal,right,down; uint32_t triangle=UINT32_MAX; };
inline bool frame(const std::vector<MeshTriangle>& mesh,uint32_t hint,float u,float v,Frame& out,bool allow_legacy_surface=false,PaintSurface domain=PaintSurface::Body) {
    if(hint>=mesh.size()||!in_domain(mesh[hint],domain)||(!mesh[hint].paintable&&!allow_legacy_surface)||mesh[hint].part_name.empty())return false;
    V3 b;uint32_t index=hint;
    if(!bary(mesh[index],u,v,b)) {
        index=UINT32_MAX;
        for(uint32_t i=0;i<mesh.size();++i)if((mesh[i].paintable||allow_legacy_surface)&&mesh[i].part_name==mesh[hint].part_name&&in_domain(mesh[i],domain)&&bary(mesh[i],u,v,b)){index=i;break;}
        if(index==UINT32_MAX)return false;
    }
    const auto& t=mesh[index]; auto e1=sub(vec(t.v[1]),vec(t.v[0])),e2=sub(vec(t.v[2]),vec(t.v[0]));
    V3 n=interpolate(t.n,b);if(!unit(n)){n=cross(e1,e2);if(!unit(n))return false;}
    const float du1=t.uv[1][0]-t.uv[0][0],dv1=t.uv[1][1]-t.uv[0][1];
    const float du2=t.uv[2][0]-t.uv[0][0],dv2=t.uv[2][1]-t.uv[0][1];
    const float det=du1*dv2-du2*dv1;if(std::abs(det)<1e-10f)return false;
    V3 right=mul(sub(mul(e1,dv2),mul(e2,dv1)),1.f/det);
    right=sub(right,mul(n,dot(right,n)));if(!unit(right))return false;
    V3 down=cross(n,right);if(!unit(down))return false;
    const V3 uv_down=mul(sub(mul(e2,du1),mul(e1,du2)),1.f/det);
    if(dot(down,uv_down)<0)down=mul(down,-1);
    out={interpolate(t.v,b),n,right,down,index};return true;
}
struct Sample { float x=0,y=0; bool valid=false; };
struct Counterpart { Frame frame; float u=0,v=0; };
// Vehicle coordinates are X=width, Y=height, Z=length. Find the nearest
// consistently facing triangle on the other side of the center plane.
// Asymmetric or missing geometry is deliberately rejected.
inline bool counterpart(const std::vector<MeshTriangle>& mesh,const Frame& source,float center_x,float tolerance,Counterpart& out) {
    const PaintSurface domain=surface_of(mesh[source.triangle]);
    V3 point=source.anchor,normal=source.normal;point[0]=2.f*center_x-point[0];normal[0]=-normal[0];
    if(std::abs(point[0]-center_x)<tolerance*.1f)return false;
    float best=tolerance*tolerance;bool found=false;
    for(uint32_t i=0;i<mesh.size();++i){
        const auto& t=mesh[i];if(!t.paintable||t.part_name.empty()||surface_of(t)!=domain)continue;
        const V3 a=vec(t.v[0]),ab=sub(vec(t.v[1]),a),ac=sub(vec(t.v[2]),a),ap=sub(point,a);
        const float aa=dot(ab,ab),bb=dot(ab,ac),cc=dot(ac,ac),d=dot(ap,ab),e=dot(ap,ac),denom=aa*cc-bb*bb;
        if(denom<=1e-12f)continue;
        const float b1=(cc*d-bb*e)/denom,b2=(aa*e-bb*d)/denom;
        V3 b{1.f-b1-b2,b1,b2};if(*std::min_element(b.begin(),b.end())<-.001f)continue;
        V3 hit=interpolate(t.v,b),diff=sub(hit,point),n=interpolate(t.n,b);
        if(!unit(n)){n=cross(ab,ac);if(!unit(n))continue;}
        const float dist=dot(diff,diff);
        if(dist>best||dot(n,normal)<.65f||(hit[0]-center_x)*(point[0]-center_x)<=0)continue;
        float u=0,v=0;for(int j=0;j<3;++j){u+=t.uv[j][0]*b[j];v+=t.uv[j][1]*b[j];}
        Frame candidate;if(!frame(mesh,i,u,v,candidate,false,domain))continue;
        out={candidate,u,v};best=dist;found=true;
    }
    return found;
}
struct MirrorTransform { float rotation=0,skew=0;bool flip=false; };
inline MirrorTransform mirror_transform(const Frame& source,const Frame& target,float rotation,float skew,bool flip,bool readable) {
    constexpr float rad=.017453292519943295f;
    const float c=std::cos(rotation*rad),s=std::sin(rotation*rad);
    V3 right=add(mul(source.right,c),mul(source.down,s));right[0]=-right[0];
    V3 down=add(mul(source.right,-s),mul(source.down,c));down[0]=-down[0];
    // Align the target down vector with the reflected source down vector;
    // its perpendicular can point opposite the reflected source right.
    const float angle=std::atan2(-dot(down,target.right),dot(down,target.down));
    const V3 target_right=add(mul(target.right,std::cos(angle)),mul(target.down,std::sin(angle)));
    const bool reversed=dot(target_right,right)<0.f;
    return {angle/rad,reversed?-skew:skew,bool(flip^reversed^readable)};
}
inline Sample sample(const Frame& f,const MeshTriangle& t,V3 b,float width,float height,float depth,float angle,float rotation,float skew,bool flip) {
    const V3 delta=sub(interpolate(t.v,b),f.anchor);
    if(std::abs(dot(delta,f.normal))>depth)return {};
    V3 n=interpolate(t.n,b);if(!unit(n)){n=cross(sub(vec(t.v[1]),vec(t.v[0])),sub(vec(t.v[2]),vec(t.v[0])));if(!unit(n))return {};}
    constexpr float rad=0.017453292519943295f;
    if(dot(n,f.normal)<std::cos(angle*rad))return {};
    const float a=-rotation*rad,c=std::cos(a),s=std::sin(a);
    const float px=dot(delta,f.right),py=dot(delta,f.down);
    const float y=(px*s+py*c)/height;
    float x=(px*c-py*s)/width-skew*y;if(flip)x=-x;
    return {x,y,std::abs(x)<=.5f&&std::abs(y)<=.5f};
}
// Encode local XY for each interior texel; a texel shared by incompatible
// surfaces is blocked instead of transferring artwork onto unrelated panels.
constexpr uint32_t blocked=UINT32_MAX;
inline uint32_t encode(Sample s) { return 1u+((uint32_t(std::clamp(s.x+.5f,0.f,1.f)*32766.f+.5f)<<15)|uint32_t(std::clamp(s.y+.5f,0.f,1.f)*32766.f+.5f)); }
inline Sample decode(uint32_t v) { --v;return {float(v>>15)/32766.f-.5f,float(v&32767)/32766.f-.5f,true}; }
// Orthographic projector visibility. Each queried UV sample is projected into
// the anchor's tangent plane and compared against exact triangle interpolated
// depths. Spatial bins bound the work without quantising the visibility decision.
class Occlusion {
    struct Triangle { V3 x,y,z; };
    static constexpr int n=32;
    std::vector<Triangle> triangles;
    std::array<std::vector<size_t>,n*n> bins;
    float radius;
    const Frame& frame;
    int cell(float p) const { return std::clamp(int((p/radius*.5f+.5f)*n),0,n-1); }
public:
    Occlusion(const std::vector<MeshTriangle>& mesh,const Frame& f,float r):radius(std::max(r,1e-5f)),frame(f) {
        for(const auto& t:mesh){Triangle p{};for(int i=0;i<3;++i){auto d=sub(vec(t.v[i]),f.anchor);p.x[i]=dot(d,f.right);p.y[i]=dot(d,f.down);p.z[i]=dot(d,f.normal);}
            auto [xmin,xmax]=std::minmax_element(p.x.begin(),p.x.end());auto [ymin,ymax]=std::minmax_element(p.y.begin(),p.y.end());
            if(*xmin>radius||*xmax< -radius||*ymin>radius||*ymax< -radius||std::abs(edge(p.x[0],p.y[0],p.x[1],p.y[1],p.x[2],p.y[2]))<1e-10f)continue;
            const auto i=triangles.size();triangles.push_back(p);
            for(int y=cell(*ymin);y<=cell(*ymax);++y)for(int x=cell(*xmin);x<=cell(*xmax);++x)bins[y*n+x].push_back(i);
        }
    }
    bool hidden(V3 pos)const {
        const V3 d=sub(pos,frame.anchor);const float x=dot(d,frame.right),y=dot(d,frame.down),z=dot(d,frame.normal);
        const float epsilon=std::max(1e-5f,radius*1e-4f);
        for(auto i:bins[cell(y)*n+cell(x)]){const auto& t=triangles[i];
            const float area=edge(t.x[0],t.y[0],t.x[1],t.y[1],t.x[2],t.y[2]);
            const float a=edge(t.x[1],t.y[1],t.x[2],t.y[2],x,y)/area,b=edge(t.x[2],t.y[2],t.x[0],t.y[0],x,y)/area,c=1.f-a-b;
            if(a>=-1e-5f&&b>=-1e-5f&&c>=-1e-5f&&a*t.z[0]+b*t.z[1]+c*t.z[2]>z+epsilon)return true;
        }return false;
    }
};
inline std::vector<uint32_t> coverage(const std::vector<MeshTriangle>& mesh,const Frame& f,uint32_t w,uint32_t h,int x0,int y0,int x1,int y1,float width,float height,float depth,float angle,float rotation,float skew,bool flip,PaintSurface domain=PaintSurface::Body) {
    const size_t rw=size_t(x1-x0);std::vector<uint32_t> out(rw*size_t(y1-y0));
    const auto& part=mesh[f.triangle].part_name;
    const Occlusion visibility(mesh,f,.5f*std::hypot(width*(1.f+std::abs(skew)),height));
    auto raster=[&](const MeshTriangle& t,bool eligible,bool check){
        float u[3],v[3];for(int i=0;i<3;++i){u[i]=t.uv[i][0]*float(w-1);v[i]=t.uv[i][1]*float(h-1);if(!std::isfinite(u[i])||!std::isfinite(v[i]))return;}
        const int ax=std::max(x0,int(std::floor(std::clamp(*std::min_element(u,u+3),0.f,float(w))))),bx=std::min(x1,int(std::ceil(std::clamp(*std::max_element(u,u+3),0.f,float(w))))+1);
        const int ay=std::max(y0,int(std::floor(std::clamp(*std::min_element(v,v+3),0.f,float(h))))),by=std::min(y1,int(std::ceil(std::clamp(*std::max_element(v,v+3),0.f,float(h))))+1);
        for(int y=ay;y<by;++y)for(int x=ax;x<bx;++x){
            auto& p=out[size_t(y-y0)*rw+size_t(x-x0)];if(check&&!p)continue;
            V3 b;if(!bary(t,float(x)/float(w-1),float(y)/float(h-1),b))continue;
            auto s=eligible?sample(f,t,b,width,height,depth,angle,rotation,skew,flip):Sample{};
            if(s.valid&&visibility.hidden(interpolate(t.v,b)))s.valid=false;
            if(!check){if(s.valid&&!p)p=encode(s);continue;}
            if(p==blocked||std::min({b[0],b[1],b[2]})<=1e-4f)continue;
            if(!s.valid){p=blocked;continue;}
            const auto other=decode(p);if(std::abs(other.x-s.x)>.002f||std::abs(other.y-s.y)>.002f)p=blocked;
        }
    };
    for(const auto& t:mesh)if(t.paintable&&t.part_name==part&&in_domain(t,domain))raster(t,true,false);
    // A bumper's hidden faces reuse the texels of its visible ones; blocking
    // those would leave holes, so the first visible sample wins there.
    if(domain!=PaintSurface::Body)return out;
    for(const auto& t:mesh)if(t.paintable)raster(t,t.part_name==part,true);
    return out;
}
} // namespace paint_studio::projection
