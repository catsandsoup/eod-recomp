#pragma once
#include "netplay_wire.h"
#include <deque>
#include <string>
#include <vector>

namespace netplay::design_offer {
// An immutable gallery revision or an explicitly offered local package.
// No path is transmitted. The receiver verifies the full package before import.
constexpr uint8_t kRequest=0x63, kDelivery=0x64, kPackageRequest=0x65, kPackageChunk=0x66, kPackageDone=0x67;
constexpr uint32_t kPackageLimit=64*1024*1024, kChunkBytes=1024;
constexpr uint32_t kWindow=8;
constexpr uint64_t kTransferLifetime=600000000;
constexpr size_t kInboxLimit=16, kRecentLimit=128;
struct Target { uint8_t id=0; std::string name; };
struct Offer {
    uint32_t nonce=0;
    uint8_t sender=0, recipient=0;
    std::string sender_name, recipient_name, revision, title;
    uint32_t package_size=0;
};
inline bool label_valid(const std::string& s,size_t max){
    return !s.empty()&&s.size()<=max&&std::all_of(s.begin(),s.end(),[](unsigned char c){return c>=32&&c!=127;});
}
inline bool valid(const Offer& o){
    return o.package_size<=kPackageLimit&&o.nonce&&o.sender<kMaxPlayers&&o.recipient<kMaxPlayers&&o.sender!=o.recipient&&
        label_valid(o.sender_name,16)&&label_valid(o.recipient_name,16)&&label_valid(o.title,100)&&
        o.revision.size()==64&&o.revision.find_first_not_of("0123456789abcdef")==std::string::npos;
}
inline void put(Writer& w,const Offer& o){
    w.u32(o.nonce);w.u8(o.sender);w.u8(o.recipient);w.str(o.sender_name,16);w.str(o.recipient_name,16);w.str(o.revision,64);w.str(o.title,100);w.u32(o.package_size);
}
inline bool get(Reader& r,Offer& o){
    o.nonce=r.u32();o.sender=static_cast<uint8_t>(r.u8());o.recipient=static_cast<uint8_t>(r.u8());
    o.sender_name=r.str();o.recipient_name=r.str();o.revision=r.str();o.title=r.str();o.package_size=r.u32();
    return r.ok&&r.p==r.e&&valid(o);
}
inline std::string key(const Offer& o){return std::to_string(o.sender)+":"+o.sender_name+":"+std::to_string(o.nonce)+":"+o.revision;}
struct Route {
    uint32_t nonce=0;
    uint8_t sender=0, recipient=0;
    std::string revision;
    bool operator==(const Route&) const = default;
};
inline Route route(const Offer& o){return {o.nonce,o.sender,o.recipient,o.revision};}
inline void put(Writer& w,const Route& x){w.u32(x.nonce);w.u8(x.sender);w.u8(x.recipient);w.str(x.revision,64);}
inline bool get_route(Reader& r,Route& x){
    x.nonce=r.u32();x.sender=r.u8();x.recipient=r.u8();x.revision=r.str();
    return r.ok&&x.nonce&&x.sender<kMaxPlayers&&x.recipient<kMaxPlayers&&x.sender!=x.recipient&&
        x.revision.size()==64&&x.revision.find_first_not_of("0123456789abcdef")==std::string::npos;
}
inline uint32_t chunk_count(uint32_t size){return (size+kChunkBytes-1)/kChunkBytes;}
inline uint32_t chunk_size(uint32_t size,uint32_t index){
    return index<chunk_count(size)?std::min(kChunkBytes,size-index*kChunkBytes):0;
}
struct PackageRequest { Route route; uint32_t first=0; uint8_t missing=0; };
inline void put(Writer& w,const PackageRequest& q){put(w,q.route);w.u32(q.first);w.u8(q.missing);}
inline bool get(Reader& r,PackageRequest& q){
    if(!get_route(r,q.route))return false;
    q.first=r.u32();q.missing=r.u8();return r.ok&&r.p==r.e&&q.missing&&q.first<chunk_count(kPackageLimit);
}
struct PackageChunk { Route route; uint32_t index=0; std::string bytes; };
inline void put(Writer& w,const PackageChunk& c){put(w,c.route);w.u32(c.index);w.b.insert(w.b.end(),c.bytes.begin(),c.bytes.end());}
inline bool get(Reader& r,PackageChunk& c){
    if(!get_route(r,c.route))return false;
    c.index=r.u32();const auto n=static_cast<size_t>(r.e-r.p);
    if(!r.ok||!n||n>kChunkBytes||c.index>=chunk_count(kPackageLimit))return false;
    c.bytes.assign(reinterpret_cast<const char*>(r.p),n);r.p=r.e;return true;
}
inline bool valid(const PackageRequest& q,const Offer& o){
    if(q.route!=route(o)||!o.package_size||!q.missing)return false;
    for(uint32_t i=0;i<kWindow;++i)if((q.missing&(1u<<i))&&!chunk_size(o.package_size,q.first+i))return false;
    return true;
}
inline bool valid(const PackageChunk& c,const Offer& o){return c.route==route(o)&&!c.bytes.empty()&&c.bytes.size()==chunk_size(o.package_size,c.index);}
class Download {
public:
    bool begin(const Offer& o){
        if(!valid(o)||!o.package_size)return false;
        offer_=o;bytes_.assign(o.package_size,'\0');received_.assign(chunk_count(o.package_size),false);received_bytes_=0;first_=0;return true;
    }
    PackageRequest request() const {
        PackageRequest q{route(offer_),first_,0};
        for(uint32_t i=0;i<kWindow&&q.first+i<received_.size();++i)if(!received_[q.first+i])q.missing|=uint8_t(1u<<i);
        return q;
    }
    bool accept(const PackageChunk& c){
        if(!valid(c,offer_)||c.index>=received_.size())return false;
        if(received_[c.index])return true;
        bytes_.replace(c.index*kChunkBytes,c.bytes.size(),c.bytes);received_[c.index]=true;received_bytes_+=c.bytes.size();
        while(first_<received_.size()&&received_[first_])++first_;
        return true;
    }
    const Offer& offer()const{return offer_;}
    size_t received()const{return received_bytes_;}
    bool complete()const{return !bytes_.empty()&&received_bytes_==bytes_.size();}
    const std::string& bytes()const{return bytes_;}
private:
    Offer offer_;
    std::string bytes_;
    std::vector<bool> received_;
    size_t received_bytes_=0;
    uint32_t first_=0;
};
struct TransferStatus {std::string key,error;size_t received=0,total=0;bool active=false,complete=false;};
class Inbox {
public:
    bool receive(const Offer& offer,uint8_t local,const std::string& local_name){
        if(!valid(offer)||offer.recipient!=local||offer.recipient_name!=local_name)return false;
        const auto id=key(offer);
        if(std::find(seen_.begin(),seen_.end(),id)!=seen_.end())return false;
        seen_.push_back(id);if(seen_.size()>kRecentLimit)seen_.pop_front();
        if(items_.size()==kInboxLimit)items_.erase(items_.begin());
        items_.push_back(offer);return true;
    }
    const std::vector<Offer>& items()const{return items_;}
    void ignore(const std::string& id){items_.erase(std::remove_if(items_.begin(),items_.end(),[&](const Offer& o){return key(o)==id;}),items_.end());}
    void clear(){items_.clear();seen_.clear();}
private:
    std::vector<Offer> items_;std::deque<std::string> seen_;
};
} // namespace netplay::design_offer
