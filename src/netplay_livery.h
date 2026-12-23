#pragma once
#include "netplay_wire.h"
#include "paint_network_raster.h"
#include "../runtime/mods/mod_package.h"
#include <memory>
#include <string_view>

namespace netplay::livery {
// The room cache contains immutable, transport-bounded baked RGBA. No editable
// layers, source images or Garage bindings cross the network.
constexpr size_t kChunk=1024;
constexpr uint32_t kMaxChunks=(paint_network_raster::direct_budget+kChunk-1)/kChunk;
constexpr size_t kRoomEncodedBudget=256ull*1024*1024;
constexpr size_t kRoomDecodedBudget=1024ull*1024*1024;
constexpr uint8_t kOffer=0x60,kRequest=0x61,kChunkMessage=0x62;
constexpr unsigned kWindow=8;
constexpr uint64_t kRetry=250000;  // microseconds before a piece that did not come is asked for again

inline bool hash_valid(const std::string& value){return value.size()==64&&value.find_first_not_of("0123456789abcdef")==value.npos;}
struct Offer {
    uint8_t owner=0;uint32_t event=0,vehicle=0;std::string layout,hash;
    uint32_t width=0,height=0,source_width=0,source_height=0,size=0;
    bool stock()const{return hash.empty();}
    bool reduced()const{return width!=source_width||height!=source_height;}
    uint32_t chunks()const{return static_cast<uint32_t>((size_t(size)+kChunk-1)/kChunk);}
    size_t decoded_size()const{return paint_network_raster::rgba_bytes(width,height);}
    bool valid(size_t limit=paint_network_raster::direct_budget)const{
        if(owner>=kMaxPlayers)return false;
        if(stock())return layout.empty()&&!width&&!height&&!source_width&&!source_height&&!size;
        return vehicle&&hash_valid(layout)&&hash_valid(hash)&&decoded_size()&&
            paint_network_raster::rgba_bytes(source_width,source_height)&&width<=source_width&&height<=source_height&&
            size>=paint_network_raster::header_bytes&&size<=limit&&size<=decoded_size()*2+paint_network_raster::mapped_header_bytes+paint_network_raster::parts_budget+paint_network_raster::header_bytes&&chunks()<=kMaxChunks;
    }
};
inline void put_offer(Writer& w,const Offer& o){w.u8(o.owner);w.u32(o.event);w.u32(o.vehicle);w.str(o.layout,64);w.str(o.hash,64);w.u16(o.width);w.u16(o.height);w.u16(o.source_width);w.u16(o.source_height);w.u32(o.size);}
inline bool get_offer(Reader& r,Offer& o){o.owner=static_cast<uint8_t>(r.u8());o.event=r.u32();o.vehicle=r.u32();o.layout=r.str();o.hash=r.str();o.width=r.u16();o.height=r.u16();o.source_width=r.u16();o.source_height=r.u16();o.size=r.u32();return r.ok&&r.p==r.e&&o.valid();}
inline std::string digest(const Offer& offer,const std::vector<uint8_t>& bytes){
    Writer w;w.u32(offer.vehicle);w.str(offer.layout,64);w.u16(offer.width);w.u16(offer.height);w.u16(offer.source_width);w.u16(offer.source_height);w.u32(offer.size);w.b.insert(w.b.end(),bytes.begin(),bytes.end());
    return eod::mods::sha256_hex(std::string_view(reinterpret_cast<const char*>(w.b.data()),w.b.size()));
}
struct Asset {
    Offer offer;std::shared_ptr<const std::vector<uint8_t>> bytes;
    bool verified() const {return bytes&&offer.valid()&&bytes->size()==offer.size;}
};
inline Asset make_asset(uint8_t owner,uint32_t vehicle,const std::string& layout,std::vector<uint8_t> bytes,
                        uint32_t width,uint32_t height,uint32_t source_width,uint32_t source_height){
    Asset out;out.offer={owner,0,vehicle,{},{}};
    if(bytes.size()>paint_network_raster::direct_budget)return out;
    Offer o{owner,0,vehicle,layout,std::string(64,'0'),width,height,source_width,source_height,static_cast<uint32_t>(bytes.size())};
    if(!o.valid()||!paint_network_raster::decode(bytes,width,height,nullptr))return out;
    o.hash=digest(o,bytes);out.offer=std::move(o);out.bytes=std::make_shared<const std::vector<uint8_t>>(std::move(bytes));return out;
}
struct Request {uint8_t owner=0;uint32_t event=0;std::string hash;uint32_t first=0;uint8_t missing=0;};
inline void put_request(Writer& w,const Request& q){w.u8(q.owner);w.u32(q.event);w.str(q.hash,64);w.u32(q.first);w.u8(q.missing);}
inline bool get_request(Reader& r,Request& q){q.owner=static_cast<uint8_t>(r.u8());q.event=r.u32();q.hash=r.str();q.first=r.u32();q.missing=static_cast<uint8_t>(r.u8());return r.ok&&r.p==r.e&&q.owner<kMaxPlayers&&hash_valid(q.hash)&&q.first<kMaxChunks&&q.missing;}
inline void put_chunk(Writer& w,const Asset& a,uint32_t index){if(!a.verified()||index>=a.offer.chunks())return;w.u8(a.offer.owner);w.u32(a.offer.event);w.str(a.offer.hash,64);w.u32(index);const size_t from=size_t(index)*kChunk;const size_t last=std::min(from+kChunk,a.bytes->size());w.b.insert(w.b.end(),a.bytes->begin()+from,a.bytes->begin()+last);}
struct Chunk {uint8_t owner=0;uint32_t event=0,index=0;std::string hash;const uint8_t* data=nullptr;size_t size=0;};
inline bool get_chunk(Reader& r,Chunk& c){c.owner=static_cast<uint8_t>(r.u8());c.event=r.u32();c.hash=r.str();c.index=r.u32();c.data=r.p;c.size=static_cast<size_t>(r.e-r.p);return r.ok&&c.owner<kMaxPlayers&&hash_valid(c.hash)&&c.index<kMaxChunks&&c.size&&c.size<=kChunk;}
class Download {
public:
    bool offer(const Offer& o){
        if(!o.valid())return false;
        const auto& a=asset_.offer;
        const bool same=a.hash==o.hash&&a.vehicle==o.vehicle&&a.layout==o.layout&&a.owner==o.owner&&a.width==o.width&&a.height==o.height&&a.source_width==o.source_width&&a.source_height==o.source_height&&a.size==o.size;
        if(same){asset_.offer=o;return false;}
        asset_={o,{}};std::vector<uint8_t>().swap(data_);have_.assign(o.chunks(),false);asked_.assign((o.chunks()+kWindow-1)/kWindow,0);received_=0;first_missing_=0;failed_=false;
        if(!o.stock())data_.resize(o.size);return true;
    }
    const Asset& asset()const{return asset_;}
    bool pending()const{return !data_.empty();}
    bool failed()const{return failed_;}
    // The next window with missing pieces that is not already on its way. Call it again for more at once.
    bool next(Request& q,uint64_t now=0){
        if(!pending())return false;
        for(size_t window=first_missing_/kWindow;window<asked_.size();++window){
            if(now&&asked_[window]&&now-asked_[window]<kRetry)continue;
            const uint32_t first=static_cast<uint32_t>(window*kWindow);
            uint8_t bits=0;for(unsigned i=0;i<kWindow&&first+i<have_.size();++i)if(!have_[first+i])bits|=uint8_t(1u<<i);
            if(!bits)continue;
            asked_[window]=now;
            q={asset_.offer.owner,asset_.offer.event,asset_.offer.hash,first,bits};return true;
        }
        return false;
    }
    bool accept(const Chunk& c){
        const auto& o=asset_.offer;
        if(!pending()||c.owner!=o.owner||c.event!=o.event||c.hash!=o.hash||c.index>=o.chunks()||!c.data||c.size!=std::min(kChunk,size_t(o.size)-size_t(c.index)*kChunk))return false;
        if(have_[c.index])return false;
        std::copy(c.data,c.data+c.size,data_.begin()+size_t(c.index)*kChunk);have_[c.index]=true;++received_;
        while(first_missing_<have_.size()&&have_[first_missing_])++first_missing_;
        if(received_!=have_.size())return false;
        if(digest(o,data_)==o.hash&&paint_network_raster::decode(data_,o.width,o.height,nullptr)){asset_.bytes=std::make_shared<const std::vector<uint8_t>>(std::move(data_));data_.clear();return true;}
        std::vector<uint8_t>().swap(data_);failed_=true;return false;
    }
private:
    Asset asset_;std::vector<uint8_t> data_;std::vector<bool> have_;std::vector<uint64_t> asked_;uint32_t received_=0,first_missing_=0;bool failed_=false;
};
inline uint64_t gpu_id(const std::string& hash){uint64_t out=0;for(size_t i=0;i<15&&i<hash.size();++i){const char c=hash[i];out=(out<<4)|uint64_t(c<='9'?c-'0':c-'a'+10);}return out|0x8000000000000000ull;}
} // namespace netplay::livery
