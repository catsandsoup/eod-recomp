#pragma once
#include "paint_studio.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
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
constexpr int tile=64;
// Texels of one row of a triangle, at most one tile wide: which of them it
// covers and where they lie on the car.
struct Run {
    static constexpr int size=tile;
    int count=0;
    float b0[size],b1[size],b2[size];
    int inside[size];
};
// A triangle's place on a w x h canvas. The same test as bary(), a run at a time.
struct Texels {
    int x0=0,y0=0,x1=0,y1=0;
    bool usable=false;
    float ax,ay,bx,by,cx,cy,area,inv_w,inv_h;
    double slope[2],offset[2][2],tolerance;  // b0 and b1 along a row, to skip what it cannot cover
    double corner[2][3]={};bool inside_artwork=false;  // artwork position of each corner, when that bounds it too
    Texels()=default;
    Texels(const MeshTriangle& t,uint32_t w,uint32_t h) {
        float u[3],v[3];bool finite=true;
        for(int i=0;i<3;++i){u[i]=t.uv[i][0]*float(w-1);v[i]=t.uv[i][1]*float(h-1);finite&=std::isfinite(u[i])&&std::isfinite(v[i]);}
        if(!finite)return;
        const auto low=[](const float* p,uint32_t n){return int(std::floor(std::clamp(*std::min_element(p,p+3),0.f,float(n))));};
        const auto high=[](const float* p,uint32_t n){return std::min(int(n),int(std::ceil(std::clamp(*std::max_element(p,p+3),0.f,float(n))))+1);};
        x0=low(u,w);y0=low(v,h);x1=high(u,w);y1=high(v,h);
        ax=t.uv[0][0];ay=t.uv[0][1];bx=t.uv[1][0];by=t.uv[1][1];cx=t.uv[2][0];cy=t.uv[2][1];
        area=edge(ax,ay,bx,by,cx,cy);inv_w=float(w-1);inv_h=float(h-1);
        usable=std::isfinite(area)&&std::abs(area)>=1e-10f&&x0<x1&&y0<y1;
        if(!usable)return;
        slope[0]=(double(cy)-by)/area;slope[1]=(double(ay)-cy)/area;
        offset[0][0]=-double(bx)*(double(cy)-by)/area;offset[0][1]=-(double(cx)-bx)/area;
        offset[1][0]=-double(cx)*(double(ay)-cy)/area;offset[1][1]=-(double(ax)-cx)/area;
        const double reach=1.+std::max({std::abs(ax),std::abs(ay),std::abs(bx),std::abs(by),std::abs(cx),std::abs(cy)});
        tolerance=2e-5+1e-6*reach*reach/std::abs(double(area));  // the test's own rounding, and then some
    }
    // The part of row y that can be covered, never too little.
    void span(int y,int& from,int& to) const {
        const double v=double(y)/inv_h;
        double low=x0,high=x1-1;
        const auto limit=[&](double a,double b){  // a*u+b >= -tolerance
            const double rest=b+tolerance;
            if(std::abs(a)<1e-9){if(rest<-1.)high=-1.;return;}
            const double at=-rest/a*inv_w;
            if(a>0)low=std::max(low,at-1.);else high=std::min(high,at+1.);
        };
        const double o0=offset[0][0]+(v-by)*offset[0][1],o1=offset[1][0]+(v-cy)*offset[1][1];
        limit(slope[0],o0);limit(slope[1],o1);limit(-slope[0]-slope[1],1.-o0-o1);
        if(inside_artwork)for(const auto& p:corner) {
            // -.5 <= position <= .5, plus what rounding can add
            const double most=std::max({std::abs(p[0]),std::abs(p[1]),std::abs(p[2])}),room=.501+(1e-5+3.*tolerance)*most;
            const double a=p[0]*slope[0]+p[1]*slope[1]-p[2]*(slope[0]+slope[1]),b=p[0]*o0+p[1]*o1+p[2]*(1.-o0-o1);
            limit(a,b+room);limit(-a,room-b);
        }
        from=int(std::max<double>(x0,std::floor(low)));to=high<low?from:int(std::min<double>(x1,std::ceil(high)+1.));
    }
    // Barycentric coordinates of texels x..x+count-1. False when none is covered.
    bool run(int x,int y,int count,Run& r) const {
        r.count=count;const float v=float(y)/inv_h;
        const float e0=cy-by,f0=(v-by)*(cx-bx),e1=ay-cy,f1=(v-cy)*(ax-cx);
        int any=0;
        for(int i=0;i<count;++i){
            const float u=float(x+i)/inv_w;
            const float b0=((u-bx)*e0-f0)/area,b1=((u-cx)*e1-f1)/area,b2=1-b0-b1;
            r.b0[i]=b0;r.b1[i]=b1;r.b2[i]=b2;
            const int in=int(b0>=-1e-5f)&int(b1>=-1e-5f)&int(b2>=-1e-5f);
            r.inside[i]=in;any|=in;
        }
        return any!=0;
    }
};
// Runs body(0..count-1), on as many threads as the caller has.
using Parallel=std::function<void(size_t,const std::function<void(size_t)>&)>;
// Texels that more than one triangle uses, and every triangle whose inside they
// are in. They depend only on the car and the canvas size.
struct SharedTexels {
    struct Use { uint32_t triangle; uint16_t texel; };  // texel inside its tile
    uint32_t width=0,height=0;
    std::vector<std::vector<Use>> tiles;
    SharedTexels()=default;
    SharedTexels(const std::vector<MeshTriangle>& mesh,uint32_t w,uint32_t h,const Parallel& parallel):width(w),height(h) {
        const size_t columns=(w+tile-1)/tile,rows=(h+tile-1)/tile;
        tiles.resize(columns*rows);
        std::vector<std::pair<uint32_t,Texels>> all;
        for(uint32_t i=0;i<mesh.size();++i)if(mesh[i].paintable)if(const Texels t(mesh[i],w,h);t.usable)all.push_back({i,t});
        const auto row=[&](size_t index){
            const int y0=int(index)*tile,y1=std::min(int(h),y0+tile);
            std::vector<uint8_t> uses(size_t(w)*size_t(y1-y0));
            Run r;
            const auto each=[&](const auto& body){
                for(const auto& [id,t]:all)for(int y=std::max(y0,t.y0);y<std::min(y1,t.y1);++y){
                    int from,to;t.span(y,from,to);
                    for(int x=from,n;x<to;x+=n){n=std::min(to,(x/tile+1)*tile)-x;if(t.run(x,y,n,r))body(id,x,y);}
                }
            };
            each([&](uint32_t,int x,int y){auto* p=&uses[size_t(y-y0)*w+size_t(x)];for(int i=0;i<r.count;++i)p[i]=uint8_t(std::min(2,p[i]+r.inside[i]));});
            each([&](uint32_t id,int x,int y){const auto* p=&uses[size_t(y-y0)*w+size_t(x)];
                for(int i=0;i<r.count;++i)if(p[i]>1&&r.inside[i]&&std::min({r.b0[i],r.b1[i],r.b2[i]})>1e-4f)
                    tiles[index*columns+size_t(x/tile)].push_back({id,uint16_t((y-y0)*tile+(x+i)%tile)});
            });
        };
        if(parallel)parallel(rows,row);else for(size_t n=0;n<rows;++n)row(n);
    }
};
// Orthographic projector visibility. Each queried UV sample is projected into
// the anchor's tangent plane and compared against exact triangle interpolated
// depths. Spatial bins bound the work without quantising the visibility decision.
class Occlusion {
public:
    struct Triangle { V3 x,y,z; float area,front,x0,x1,y0,y1; };  // front..y1: what it can cover, rounding included
    static constexpr int n=32;
private:
    std::vector<Triangle> triangles;
    std::array<std::vector<uint32_t>,n*n> bins;
    float radius,epsilon;
    const Frame& frame;
    int cell(float p) const { return std::clamp(int((p/radius*.5f+.5f)*n),0,n-1); }
    Triangle project(const MeshTriangle& t) const {
        Triangle p{};for(int i=0;i<3;++i){auto d=sub(vec(t.v[i]),frame.anchor);p.x[i]=dot(d,frame.right);p.y[i]=dot(d,frame.down);p.z[i]=dot(d,frame.normal);}
        p.area=edge(p.x[0],p.y[0],p.x[1],p.y[1],p.x[2],p.y[2]);
        const auto [xl,xh]=std::minmax_element(p.x.begin(),p.x.end());const auto [yl,yh]=std::minmax_element(p.y.begin(),p.y.end());const auto [zl,zh]=std::minmax_element(p.z.begin(),p.z.end());
        // How far outside a texel can lie and still pass the test in hide(),
        // which for slivers is mostly rounding.
        const float wide=*xh-*xl,tall=*yh-*yl,reach=radius*3.f+std::max({std::abs(*xl),std::abs(*xh),std::abs(*yl),std::abs(*yh)});
        const float slack=4.f*(1e-5f+1e-6f*reach*(wide+tall)/std::max(std::abs(p.area),1e-20f));
        p.front=*zh+slack*(*zh-*zl)+1e-5f*(std::abs(*zh)+std::abs(*zl));
        p.x0=*xl-slack*wide-1e-6f*reach;p.x1=*xh+slack*wide+1e-6f*reach;p.y0=*yl-slack*tall-1e-6f*reach;p.y1=*yh+slack*tall+1e-6f*reach;
        return p;
    }
public:
    // Samples lie no deeper than `depth`, so nothing wholly behind that can hide one.
    Occlusion(const std::vector<MeshTriangle>& mesh,const Frame& f,float r,float depth):radius(std::max(r,1e-5f)),epsilon(std::max(1e-5f,radius*1e-4f)),frame(f) {
        for(const auto& t:mesh){if(is_optional_exhaust(t))continue;const Triangle p=project(t);
            auto [xmin,xmax]=std::minmax_element(p.x.begin(),p.x.end());auto [ymin,ymax]=std::minmax_element(p.y.begin(),p.y.end());
            if(*xmin>radius||*xmax< -radius||*ymin>radius||*ymax< -radius||std::abs(p.area)<1e-10f||p.front< -depth)continue;
            const auto i=uint32_t(triangles.size());triangles.push_back(p);
            for(int y=cell(*ymin);y<=cell(*ymax);++y)for(int x=cell(*xmin);x<=cell(*xmax);++x)bins[y*n+x].push_back(i);
        }
    }
    // The triangles that could hide some point of t.
    std::vector<Triangle> before(const MeshTriangle& t) const {
        const Triangle p=project(t);
        const auto [xmin,xmax]=std::minmax_element(p.x.begin(),p.x.end());const auto [ymin,ymax]=std::minmax_element(p.y.begin(),p.y.end());
        const auto [zmin,zmax]=std::minmax_element(p.z.begin(),p.z.end());
        const float back=*zmin-1e-4f*(*zmax-*zmin)-1e-5f*(std::abs(*zmax)+std::abs(*zmin));
        // Texels just outside its edges count as covered: allow for that.
        const float mx=1e-4f*(*xmax-*xmin)+1e-5f*radius,my=1e-4f*(*ymax-*ymin)+1e-5f*radius;
        std::vector<uint32_t> found;
        for(int y=cell(*ymin-my);y<=cell(*ymax+my);++y)for(int x=cell(*xmin-mx);x<=cell(*xmax+mx);++x)
            for(auto i:bins[y*n+x])if(triangles[i].front>back)found.push_back(i);
        std::sort(found.begin(),found.end());found.erase(std::unique(found.begin(),found.end()),found.end());
        std::vector<Triangle> out;out.reserve(found.size());
        for(auto i:found)out.push_back(triangles[i]);
        return out;
    }
    // Clears keep[i] for every point that something in `list` is in front of.
    void hide(const std::vector<Triangle>& list,const float* x,const float* y,const float* z,int count,int* keep) const {
        float xl=INFINITY,xh=-INFINITY,yl=INFINITY,yh=-INFINITY,zl=INFINITY;
        for(int i=0;i<count;++i)if(keep[i]){xl=std::min(xl,x[i]);xh=std::max(xh,x[i]);yl=std::min(yl,y[i]);yh=std::max(yh,y[i]);zl=std::min(zl,z[i]);}
        for(const auto& t:list){
            if(t.front<=zl||t.x0>xh||t.x1<xl||t.y0>yh||t.y1<yl)continue;
            const float x1=t.x[1],y1=t.y[1],ex0=t.x[2]-t.x[1],ey0=t.y[2]-t.y[1],x2=t.x[2],y2=t.y[2],ex1=t.x[0]-t.x[2],ey1=t.y[0]-t.y[2];
            const float area=t.area,z0=t.z[0],z1=t.z[1],z2=t.z[2],e=epsilon;
            for(int i=0;i<count;++i){
                const float a=((x[i]-x1)*ey0-(y[i]-y1)*ex0)/area,b=((x[i]-x2)*ey1-(y[i]-y2)*ex1)/area,c=1.f-a-b;
                keep[i]&=~(int(a>=-1e-5f)&int(b>=-1e-5f)&int(c>=-1e-5f)&int(a*z0+b*z1+c*z2>z[i]+e));
            }
        }
    }
};
// Can any point of the triangle fall inside the projector box? Never says no wrongly.
inline bool reaches(const Frame& f,const MeshTriangle& t,float width,float height,float depth,float rotation,float skew) {
    const float a=-rotation*.017453292519943295f,c=std::cos(a),s=std::sin(a);
    float x[3],y[3],z[3];
    for(int i=0;i<3;++i){
        const V3 d=sub(vec(t.v[i]),f.anchor);const float px=dot(d,f.right),py=dot(d,f.down);
        z[i]=dot(d,f.normal)/depth;y[i]=(px*s+py*c)/height;x[i]=(px*c-py*s)/width-skew*y[i];
    }
    const auto outside=[](const float* p,float limit){return (p[0]>limit&&p[1]>limit&&p[2]>limit)||(p[0]<-limit&&p[1]<-limit&&p[2]<-limit);};
    return !(outside(x,.51f)||outside(y,.51f)||outside(z,1.01f));
}
// Artwork position of every texel one placement reaches, stored only for the
// 64 px tiles it touches.
struct Coverage {
    struct Row { std::vector<uint32_t> slots,samples; };  // slot 0: empty tile, else 1 + its block
    std::vector<Row> rows;
    const uint32_t* block(int column,int row) const {
        const auto& r=rows[size_t(row)];const auto slot=r.slots.empty()?0u:r.slots[size_t(column)];
        return slot?r.samples.data()+size_t(slot-1)*tile*tile:nullptr;
    }
    uint32_t at(int x,int y) const {
        const auto* b=block(x/tile,y/tile);return b?b[(y%tile)*tile+x%tile]:0u;
    }
    bool any() const {
        return std::any_of(rows.begin(),rows.end(),[](const Row& r){return std::any_of(r.samples.begin(),r.samples.end(),[](uint32_t s){return s&&s!=blocked;});});
    }
};
// `only_whether` stops at the first row with a sample: enough for any().
inline Coverage coverage(const std::vector<MeshTriangle>& mesh,const Frame& f,uint32_t w,uint32_t h,float width,float height,float depth,float angle,float rotation,float skew,bool flip,PaintSurface domain=PaintSurface::Body,const Parallel& parallel={},const SharedTexels* shared=nullptr,bool only_whether=false) {
    Coverage out;out.rows.resize((h+tile-1)/tile);
    const size_t columns=(w+tile-1)/tile;
    const auto& part=mesh[f.triangle].part_name;
    const Occlusion visibility(mesh,f,.5f*std::hypot(width*(1.f+std::abs(skew)),height),depth);
    constexpr float rad=.017453292519943295f;
    const float facing=std::cos(angle*rad),turn=-rotation*rad,c=std::cos(turn),s=std::sin(turn);
    struct Candidate { const MeshTriangle* t; Texels texels; std::vector<Occlusion::Triangle> front; bool ready=false; };
    std::vector<Candidate> candidates;
    std::vector<uint32_t> candidate_of(mesh.size(),UINT32_MAX);
    for(uint32_t i=0;i<mesh.size();++i){
        const auto& t=mesh[i];
        if(!t.paintable||t.part_name!=part||!in_domain(t,domain)||!reaches(f,t,width,height,depth,rotation,skew))continue;
        Texels texels(t,w,h);if(!texels.usable)continue;
        for(int k=0;k<3;++k){
            const V3 d=sub(vec(t.v[k]),f.anchor);const float px=dot(d,f.right),py=dot(d,f.down);
            const float y=(px*s+py*c)/height;texels.corner[0][k]=(px*c-py*s)/width-skew*y;texels.corner[1][k]=y;
        }
        texels.inside_artwork=true;
        candidate_of[i]=uint32_t(candidates.size());
        candidates.push_back({&t,texels,{}});
    }
    const auto prepare=[&](size_t n){auto& q=candidates[n];if(!q.ready){q.front=visibility.before(*q.t);q.ready=true;}};
    if(!only_whether) {
        if(parallel)parallel(candidates.size(),prepare);else for(size_t n=0;n<candidates.size();++n)prepare(n);
    }
    // Artwork position of each covered texel in the run; `valid` where it shows.
    struct Placed { float x[Run::size],y[Run::size]; int valid[Run::size]; };
    const auto place=[&](const Candidate& q,const Run& r,Placed& p){
        const MeshTriangle& triangle=*q.t;
        // Copies: the compiler can only do several texels at once when it knows
        // that writing the results changes none of these.
        float v[3][3],n[3][3];std::memcpy(v,triangle.v,sizeof v);std::memcpy(n,triangle.n,sizeof n);
        const V3 right=f.right,down=f.down;
        const float cosine=c,sine=s,least=facing,deep=depth,wide=width,tall=height,lean=skew,side=flip?-1.f:1.f;
        const int count=r.count;
        float px[Run::size],py[Run::size],pz[Run::size];
        int any=0,flat=0;
        const float ox=f.anchor[0],oy=f.anchor[1],oz=f.anchor[2];
        const float nx=f.normal[0],ny=f.normal[1],nz=f.normal[2];
        for(int i=0;i<count;++i){
            const float b0=r.b0[i],b1=r.b1[i],b2=r.b2[i];
            const float dx=v[0][0]*b0+v[1][0]*b1+v[2][0]*b2-ox,dy=v[0][1]*b0+v[1][1]*b1+v[2][1]*b2-oy,dz=v[0][2]*b0+v[1][2]*b1+v[2][2]*b2-oz;
            const float z=dx*nx+dy*ny+dz*nz;
            const float mx=n[0][0]*b0+n[1][0]*b1+n[2][0]*b2,my=n[0][1]*b0+n[1][1]*b1+n[2][1]*b2,mz=n[0][2]*b0+n[1][2]*b1+n[2][2]*b2;
            const float len=std::sqrt(mx*mx+my*my+mz*mz),inv=1.f/len;
            flat|=int(!(len>=1e-7f));
            const float towards=(mx*inv)*nx+(my*inv)*ny+(mz*inv)*nz;
            const float across=dx*right[0]+dy*right[1]+dz*right[2],along=dx*down[0]+dy*down[1]+dz*down[2];
            const float y=(across*sine+along*cosine)/tall,x=(across*cosine-along*sine)/wide-lean*y;
            const int ok=r.inside[i]&int(std::abs(z)<=deep)&int(towards>=least)&int(std::abs(x)<=.5f)&int(std::abs(y)<=.5f);
            p.x[i]=side*x;p.y[i]=y;p.valid[i]=ok;any|=ok;
            px[i]=across;py[i]=along;pz[i]=z;
        }
        if(flat){  // no usable vertex normals somewhere: the triangle's own decides there
            any=0;
            for(int i=0;i<r.count;++i){
                const auto one=r.inside[i]?sample(f,triangle,{r.b0[i],r.b1[i],r.b2[i]},width,height,depth,angle,rotation,skew,flip):Sample{};
                p.x[i]=one.x;p.y[i]=one.y;p.valid[i]=one.valid;any|=int(one.valid);
            }
        }
        if(!any)return false;
        visibility.hide(q.front,px,py,pz,r.count,p.valid);
        return true;
    };
    SharedTexels own;
    if(domain==PaintSurface::Body&&(!shared||shared->width!=w||shared->height!=h)){own=SharedTexels(mesh,w,h,parallel);shared=&own;}
    const auto fill_row=[&](size_t index){
        auto& row=out.rows[index];
        const int y0=int(index)*tile,y1=std::min(int(h),y0+tile);
        Run r;Placed p;
        if(only_whether)for(size_t n=0;n<candidates.size();++n)
            if(candidates[n].texels.y0<y1&&candidates[n].texels.y1>y0)prepare(n);
        for(const auto& q:candidates)for(int y=std::max(y0,q.texels.y0);y<std::min(y1,q.texels.y1);++y){
            int from,to;q.texels.span(y,from,to);
            for(int x=from,n;x<to;x+=n){
                n=std::min(to,(x/tile+1)*tile)-x;
                if(!q.texels.run(x,y,n,r)||!place(q,r,p))continue;
                if(row.slots.empty())row.slots.resize(columns);
                auto& slot=row.slots[size_t(x/tile)];
                if(!slot){
                    int any=0;for(int i=0;i<n;++i)any|=p.valid[i];
                    if(!any)continue;
                    row.samples.resize(row.samples.size()+tile*tile);slot=uint32_t(row.samples.size()/(tile*tile));
                }
                auto* texels=row.samples.data()+size_t(slot-1)*tile*tile+size_t(y-y0)*tile+size_t(x%tile);
                for(int i=0;i<n;++i){
                    const uint32_t code=encode({p.x[i],p.y[i],true});
                    texels[i]=texels[i]||!p.valid[i]?texels[i]:code;
                }
            }
        }
        // A bumper's hidden faces reuse the texels of its visible ones; blocking
        // those would leave holes, so the first visible sample wins there.
        if(domain!=PaintSurface::Body||row.samples.empty())return;
        for(size_t column=0;column<columns;++column)if(const auto slot=row.slots[column]){
            auto* block=row.samples.data()+size_t(slot-1)*tile*tile;
            for(const auto& use:shared->tiles[index*columns+column]){
                auto& texel=block[use.texel];
                if(!texel||texel==blocked)continue;
                const auto which=candidate_of[use.triangle];
                if(which==UINT32_MAX){texel=blocked;continue;}
                if(only_whether)prepare(which);
                const auto& q=candidates[which];
                q.texels.run(int(column)*tile+use.texel%tile,y0+use.texel/tile,1,r);
                if(!place(q,r,p)||!p.valid[0]){texel=blocked;continue;}
                const auto other=decode(texel);if(std::abs(other.x-p.x[0])>.002f||std::abs(other.y-p.y[0])>.002f)texel=blocked;
            }
        }
    };
    if(only_whether) {
        // Nearest rows first: the anchor's own nearly always settles it.
        const auto& t=mesh[f.triangle];
        const float v=(t.uv[0][1]+t.uv[1][1]+t.uv[2][1])/3.f;
        const int start=std::clamp(int(std::clamp(v,0.f,1.f)*float(h-1))/tile,0,int(out.rows.size())-1);
        for(int away=0;away<int(out.rows.size());++away)for(const int row:{start-away,start+away}) {
            if(row<0||row>=int(out.rows.size()))continue;
            out.rows[size_t(row)]={};
            fill_row(size_t(row));
            if(out.any())return out;
        }
        return out;
    }
    if(parallel)parallel(out.rows.size(),fill_row);
    else for(size_t row=0;row<out.rows.size();++row)fill_row(row);
    return out;
}
} // namespace paint_studio::projection
