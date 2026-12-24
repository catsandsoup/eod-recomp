#ifdef NDEBUG
#undef NDEBUG
#endif
#include "netplay_livery.h"
#include <cassert>
#include <iostream>
using namespace netplay;
using namespace netplay::livery;
namespace raster=paint_network_raster;

int main(){
    assert(kProtocol==28);
    constexpr uint32_t width=2048,height=1024;
    std::vector<uint8_t> rgba(raster::rgba_bytes(width,height));
    for(size_t n=0;n<rgba.size();n+=4) {
        const uint32_t x=static_cast<uint32_t>(n/4%width),y=static_cast<uint32_t>(n/4/width);
        rgba[n]=uint8_t(x/8);rgba[n+1]=uint8_t(y/4);rgba[n+2]=uint8_t((x+y)/16);rgba[n+3]=255;
    }
    const raster::Pixel material{3,80,170,192};
    std::vector<uint8_t> bytes,decoded;
    assert(raster::encode(rgba,width,height,material,raster::relay_budget,bytes));
    assert(bytes.size()<rgba.size());
    assert(raster::decode(bytes,width,height,&decoded)&&decoded==rgba);
    assert(bytes[0]==3);
    std::vector<uint8_t> map(rgba.size(),0),mapped,decoded_map;
    for(size_t i=0;i<map.size();i+=4){map[i]=uint8_t((i/1024)%255);map[i+1]=180;map[i+2]=200;map[i+3]=128;}
    assert(raster::encode_maps(rgba,map,width,height,material,raster::relay_budget,mapped));
    assert(raster::decode(mapped,width,height,&decoded,&decoded_map)&&decoded==rgba&&decoded_map==map);
    assert(make_asset(1,851,std::string(64,'a'),mapped,width,height,width,height).verified());
    mapped.pop_back();assert(!raster::decode(mapped,width,height,nullptr));
    assert(!raster::encode_maps(rgba,map,width,height,material,64,mapped));
    // Bumpers, rims and interior travel inside the hashed payload.
    raster::Parts parts,received;parts.rims=true;parts.rim_rgb={1,2,3};parts.interior=true;parts.interior_rgb={4,5,6};
    parts.bumpers[1]={64,32,material,std::vector<uint8_t>(64*32*4,77)};
    std::vector<uint8_t> dressed;
    assert(raster::encode_parts(bytes,parts,raster::relay_budget,dressed)&&dressed!=bytes);
    assert(raster::decode(dressed,width,height,&decoded,nullptr,&received)&&decoded==rgba);
    assert(received.rims&&received.rim_rgb==parts.rim_rgb&&received.interior&&received.interior_rgb==parts.interior_rgb&&received.bumpers[0].rgba.empty());
    assert(received.bumpers[1].rgba==parts.bumpers[1].rgba&&received.bumpers[1].material==material);
    auto repainted=parts;repainted.rim_rgb[0]=9;std::vector<uint8_t> other;
    assert(raster::encode_parts(bytes,repainted,raster::relay_budget,other));
    const auto dressed_asset=make_asset(1,851,std::string(64,'a'),dressed,width,height,width,height);
    assert(dressed_asset.verified()&&dressed_asset.offer.hash!=make_asset(1,851,std::string(64,'a'),other,width,height,width,height).offer.hash);
    for(size_t cut=1;cut<200;++cut)assert(!raster::decode(std::span(dressed).first(dressed.size()-cut),width,height,nullptr));
    parts.bumpers[1]={2048,1024,material,std::vector<uint8_t>(2048*1024*4)};assert(!raster::encode_parts(bytes,parts,raster::relay_budget,dressed));
    assert(raster::encode_parts(bytes,{},raster::relay_budget,dressed)&&dressed==bytes);
    auto unknown=bytes;unknown[0]=5;assert(!raster::decode(unknown,width,height,nullptr));
    assert(!raster::encode(rgba,width,height,raster::Pixel{5,80,170,192},raster::relay_budget,decoded));
    auto make=[&](uint32_t vehicle,const std::string& layout){return make_asset(3,vehicle,layout,bytes,width,height,width,height);};
    auto a=make(851,std::string(64,'a'));assert(a.verified());
    assert(!make(851,"bad").verified());
    Writer offer;put_offer(offer,a.offer);Reader ro(offer.b.data(),offer.b.size());Offer o;
    assert(get_offer(ro,o));assert(o.hash==a.offer.hash&&o.vehicle==851&&o.width==width&&o.height==height&&!o.reduced());
    auto bad_offer=o;bad_offer.size=static_cast<uint32_t>(raster::direct_budget+1);assert(!bad_offer.valid());
    bad_offer=o;bad_offer.width=8193;assert(!bad_offer.valid());
    bad_offer=o;bad_offer.source_width=1024;assert(!bad_offer.valid());
    bad_offer=o;bad_offer.size=4;assert(!bad_offer.valid());
    Download recv;recv.offer(o);assert(!recv.asset().verified());
    unsigned delivered=0;Request q;
    while(recv.next(q)){
        Writer rq;put_request(rq,q);Reader qr(rq.b.data(),rq.b.size());Request checked;assert(get_request(qr,checked));
        for(int i=kWindow-1;i>=0;--i){
            if(!(checked.missing&(1u<<i)))continue;
            Writer w;put_chunk(w,a,checked.first+i);assert(w.b.size()+kOuterHeaderBytes<=kMaxDatagramBytes);
            Reader r(w.b.data(),w.b.size());Chunk c;assert(get_chunk(r,c));
            auto wrong=c;wrong.event=42;assert(!recv.accept(wrong));
            wrong=c;--wrong.size;assert(!recv.accept(wrong));
            recv.accept(c);assert(!recv.accept(c));++delivered;
        }
    }
    assert(delivered==a.offer.chunks()&&recv.asset().verified()&&*recv.asset().bytes==bytes);
    {   // Several windows are on their way at once, and only a lost one is asked for again.
        Download many;many.offer(a.offer);Request first,again;unsigned asked=0;
        assert(many.next(first,1));for(Request more;many.next(more,1);++asked)assert(more.first!=first.first);
        assert(asked+1==(a.offer.chunks()+kWindow-1)/kWindow);
        assert(!many.next(again,kRetry)&&many.next(again,1+kRetry)&&again.first==first.first);
    }
    o.event=7;recv.offer(o);assert(recv.asset().verified()&&recv.asset().offer.event==7);
    assert(gpu_id(o.hash)==gpu_id(a.offer.hash));
    auto bad=a;auto copy=bytes;copy[100]^=1;bad.bytes=std::make_shared<const std::vector<uint8_t>>(copy);Download corrupt;corrupt.offer(a.offer);
    for(uint32_t index=0;index<a.offer.chunks();++index){Writer w;put_chunk(w,bad,index);Reader r(w.b.data(),w.b.size());Chunk c;assert(get_chunk(r,c));corrupt.accept(c);}
    assert(!corrupt.asset().verified()&&!corrupt.pending()&&corrupt.failed());
    corrupt.offer(a.offer);assert(corrupt.failed()&&!corrupt.pending());
    Offer stock{3,0,851,{},{}};recv.offer(stock);assert(!recv.asset().verified()&&!recv.pending());
    assert(make(852,std::string(64,'a')).offer.hash!=a.offer.hash);
    assert(make(851,std::string(64,'b')).offer.hash!=a.offer.hash);
    auto reduced=make_asset(3,851,std::string(64,'a'),bytes,width,height,width*2,height*2);
    assert(reduced.verified()&&reduced.offer.reduced()&&reduced.offer.hash!=a.offer.hash);
    // Corrupt or trailing stream data must not pass the codec checks.
    auto truncated=bytes;truncated.pop_back();assert(!raster::decode(truncated,width,height,nullptr));
    auto trailing=bytes;trailing.push_back(128);assert(!raster::decode(trailing,width,height,nullptr));
    std::vector<uint8_t> random(32*32*4);uint32_t seed=123;
    for(auto& b:random){seed=seed*1664525u+1013904223u;b=uint8_t(seed>>24);}
    assert(raster::encode(random,32,32,material,random.size()+raster::header_bytes,decoded)&&decoded[4]==0);
    assert(raster::decode(decoded,32,32,&copy)&&copy==random);
    assert(!raster::encode(random,32,32,material,64,decoded));
    // An actual 8K x 4K flat livery is tiny enough to retain full resolution through the relay.
    const uint32_t wide=8192,tall=4096;std::vector<uint8_t> solid(raster::rgba_bytes(wide,tall),255);
    assert(raster::encode(solid,wide,tall,material,raster::relay_budget,decoded));
    assert(decoded.size()<raster::relay_budget&&raster::decode(decoded,wide,tall,nullptr));
    assert(make_asset(1,851,std::string(64,'a'),std::move(decoded),wide,tall,wide,tall).verified());
    std::cout<<"netplay_livery_test: full resolution, budget, transfer, reordering, digest, pin and stock fallback PASS\n";
}
