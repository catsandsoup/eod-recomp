// Offline exact-pixel checker for the approved 1920x1080 atlas. macOS ImageIO
// decodes the source JPEG and actual PNG into identical sRGB RGBA buffers.
// Reports measured errors, never substitutes a mockup for a game screenshot.
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <ImageIO/ImageIO.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace {
struct Image { size_t width=0,height=0; std::vector<uint8_t> pixels; };
Image load(const std::filesystem::path& path) {
    Image out;
    const auto native=path.string();
    CFURLRef url=CFURLCreateFromFileSystemRepresentation(nullptr,reinterpret_cast<const UInt8*>(native.data()),native.size(),false);
    if(!url)return out;
    CGImageSourceRef src=CGImageSourceCreateWithURL(url,nullptr);CFRelease(url);if(!src)return out;
    CGImageRef image=CGImageSourceCreateImageAtIndex(src,0,nullptr);CFRelease(src);if(!image)return out;
    out.width=CGImageGetWidth(image);out.height=CGImageGetHeight(image);
    if(out.width>4096||out.height>4096||!out.width||!out.height){CGImageRelease(image);return {};}
    out.pixels.resize(out.width*out.height*4);
    CGColorSpaceRef space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    CGContextRef ctx=CGBitmapContextCreate(out.pixels.data(),out.width,out.height,8,out.width*4,space,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
    CGColorSpaceRelease(space);
    if(!ctx){CGImageRelease(image);return {};}
    CGContextSetBlendMode(ctx,kCGBlendModeCopy);
    CGContextTranslateCTM(ctx,0,out.height);CGContextScaleCTM(ctx,1,-1);
    CGContextDrawImage(ctx,CGRectMake(0,0,out.width,out.height),image);
    CGContextRelease(ctx);CGImageRelease(image);return out;
}
struct Stats { uint64_t count=0,exact=0,delta=0;unsigned maximum=0; };
void add(Stats& s,const uint8_t* ref,const uint8_t* actual){
    ++s.count;bool same=true;
    for(int i=0;i<3;++i){const unsigned d=static_cast<unsigned>(std::abs(int(ref[i])-int(actual[i])));s.delta+=d;s.maximum=std::max(s.maximum,d);same&=d==0;}
    s.exact+=same;
}
void output(const Stats& s){
    const double exact=s.count?100.*double(s.exact)/double(s.count):0.;
    const double mean=s.count?double(s.delta)/double(s.count*3):0.;
    std::printf("{\"pixels\":%llu,\"identical\":%llu,\"identical_percent\":%.6f,\"mean_rgb_error\":%.6f,\"max_rgb_error\":%u}",
      static_cast<unsigned long long>(s.count),static_cast<unsigned long long>(s.exact),exact,mean,s.maximum);
}
}
int main(int argc,char** argv) {
    if(argc!=3){std::cerr<<"usage: paint_shop_atlas_compare MOCKUP_DIR ACTUAL_DIR\n";return 2;}
    const std::filesystem::path refdir=argv[1],actualdir=argv[2];
    std::vector<std::filesystem::path> refs;
    for(const auto& entry:std::filesystem::directory_iterator(refdir)){
        const auto name=entry.path().filename().string();
        if(name.size()>4&&name[0]>='0'&&name[0]<='9'&&name[1]>='0'&&name[1]<='9'&&name[2]=='-'&&entry.path().extension()==".jpg")refs.push_back(entry.path());
    }
    std::sort(refs.begin(),refs.end());std::cout<<"[\n";bool first=true;
    for(const auto& refpath:refs){
        const auto file=refpath.filename().string();const auto id=file.substr(0,2);
        const auto actualpath=actualdir/(id+"-actual.png");
        if(!first)std::cout<<",\n";first=false;
        std::cout<<"{\"id\":\""<<id<<"\",\"reference\":\""<<file<<"\"";
        if(!std::filesystem::is_regular_file(actualpath)){std::cout<<",\"missing\":true}";continue;}
        const auto ref=load(refpath),actual=load(actualpath);
        if(ref.width!=1920||ref.height!=1080||actual.width!=ref.width||actual.height!=ref.height||ref.pixels.empty()||actual.pixels.empty()){
            std::cout<<",\"invalid_dimensions\":true}";continue;
        }
        Stats full,chrome,stage;
        for(size_t y=0;y<ref.height;++y)for(size_t x=0;x<ref.width;++x){
            const auto off=(y*ref.width+x)*4;const auto* r=&ref.pixels[off];const auto* a=&actual.pixels[off];add(full,r,a);
            // Canvas coordinates are top-left; top and bottom chrome bands
            // are measured separately from the variable vehicle stage.
            if(y<130||y>=1020)add(chrome,r,a);else if(y<738)add(stage,r,a);
        }
        std::cout<<",\"full_frame\":";output(full);std::cout<<",\"header_nav_footer\":";output(chrome);std::cout<<",\"vehicle_stage_and_rails\":";output(stage);std::cout<<"}";
    }
    std::cout<<"\n]\n";return refs.size()==81?0:1;
}
