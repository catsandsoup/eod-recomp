#ifdef NDEBUG
#undef NDEBUG
#endif
#include "netplay_design_offer.h"
#include <cassert>
#include <iostream>
#ifndef _WIN32
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#endif
using namespace netplay;
using namespace netplay::design_offer;
#ifndef _WIN32
struct LoopbackPeer {
    int fd=socket(AF_INET,SOCK_DGRAM,0);
    sockaddr_in address{};
    LoopbackPeer(){
        assert(fd>=0);address.sin_family=AF_INET;address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
        assert(bind(fd,reinterpret_cast<sockaddr*>(&address),sizeof(address))==0);
        socklen_t length=sizeof(address);assert(getsockname(fd,reinterpret_cast<sockaddr*>(&address),&length)==0);
        timeval timeout{2,0};assert(setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof(timeout))==0);
    }
    ~LoopbackPeer(){close(fd);}
    void send_to(const LoopbackPeer& peer,const Writer& w)const{
        assert(sendto(fd,w.b.data(),w.b.size(),0,reinterpret_cast<const sockaddr*>(&peer.address),sizeof(peer.address))==static_cast<ssize_t>(w.b.size()));
    }
    std::vector<uint8_t> receive_from(const LoopbackPeer& peer)const{
        std::vector<uint8_t> bytes(kMaxDatagramBytes);sockaddr_in from{};socklen_t len=sizeof(from);
        const auto n=recvfrom(fd,bytes.data(),bytes.size(),0,reinterpret_cast<sockaddr*>(&from),&len);
        assert(n>0&&from.sin_addr.s_addr==htonl(INADDR_LOOPBACK)&&from.sin_port==peer.address.sin_port);
        bytes.resize(static_cast<size_t>(n));return bytes;
    }
};
void loopback_gift(const Offer& offer,const std::string& bytes){
    LoopbackPeer sender,host,recipient;
    Writer offer_wire;put(offer_wire,offer);sender.send_to(host,offer_wire);
    auto message=host.receive_from(sender);Reader offer_read(message.data(),message.size());Offer received;assert(get(offer_read,received));
    Writer forwarded;put(forwarded,received);host.send_to(recipient,forwarded);
    message=recipient.receive_from(host);Reader forwarded_read(message.data(),message.size());assert(get(forwarded_read,received));
    // The recipient explicitly begins the download. Skip a chunk on the first
    // request, then recover with the missing-bit request on the next round.
    Download download;assert(download.begin(received));unsigned round=0;
    while(!download.complete()){
        assert(round++<8);auto q=download.request();Writer request_wire;put(request_wire,q);recipient.send_to(host,request_wire);
        auto request=host.receive_from(recipient);Reader request_read(request.data(),request.size());PackageRequest routed;assert(get(request_read,routed)&&valid(routed,offer));
        Writer relayed;put(relayed,routed);host.send_to(sender,relayed);
        request=sender.receive_from(host);Reader relayed_read(request.data(),request.size());assert(get(relayed_read,routed)&&valid(routed,offer));
        for(int i=kWindow-1;i>=0;--i){
            if(!(routed.missing&(1u<<i))||(round==1&&i==1))continue;
            const uint32_t index=routed.first+static_cast<uint32_t>(i);
            PackageChunk c{routed.route,index,bytes.substr(index*kChunkBytes,chunk_size(offer.package_size,index))};
            Writer wire;put(wire,c);sender.send_to(host,wire);auto datagram=host.receive_from(sender);
            Reader chunk_read(datagram.data(),datagram.size());PackageChunk chunk;assert(get(chunk_read,chunk)&&valid(chunk,offer));
            Writer out;put(out,chunk);host.send_to(recipient,out);datagram=recipient.receive_from(host);
            Reader recipient_read(datagram.data(),datagram.size());assert(get(recipient_read,chunk)&&download.accept(chunk));
        }
    }
    assert(round==2&&download.bytes()==bytes);
}
#endif
int main(){
    assert(kProtocol==23);
    const std::string digest(64,'a');
    Offer original{7,0,2,"Host","Guest",digest,"Derby 65"};
    assert(valid(original));Writer w;put(w,original);
    assert(w.b.size()+kOuterHeaderBytes<=kMaxDatagramBytes);
    Reader r(w.b.data(),w.b.size());Offer decoded;assert(get(r,decoded));
    assert(key(decoded)==key(original)&&decoded.recipient==2&&decoded.recipient_name=="Guest");
    for(size_t n=0;n<w.b.size();++n){Reader truncated(w.b.data(),n);Offer bad;assert(!get(truncated,bad));}
    auto trailing=w.b;trailing.push_back(0);Reader extra(trailing.data(),trailing.size());assert(!get(extra,decoded));
    auto invalid=original;invalid.revision[0]='g';assert(!valid(invalid));
    invalid=original;invalid.sender=invalid.recipient;assert(!valid(invalid));
    invalid=original;invalid.title="bad\ntext";assert(!valid(invalid));
    invalid=original;invalid.nonce=0;assert(!valid(invalid));
    invalid=original;invalid.recipient=kMaxPlayers;assert(!valid(invalid));
    Inbox inbox;assert(!inbox.receive(original,1,"Guest"));assert(!inbox.receive(original,2,"New guest"));
    assert(inbox.receive(original,2,"Guest"));assert(inbox.items().size()==1);
    assert(!inbox.receive(original,2,"Guest"));
    inbox.ignore(key(original));assert(inbox.items().empty());assert(!inbox.receive(original,2,"Guest"));
    // Reliable retries deduplicate; inbox is bounded under many distinct room offers.
    for(uint32_t n=100;n<160;++n){auto next=original;next.nonce=n;assert(inbox.receive(next,2,"Guest"));}
    assert(inbox.items().size()==kInboxLimit&&inbox.items().back().nonce==159);
    inbox.clear();assert(inbox.items().empty());assert(inbox.receive(original,2,"Guest"));
    auto gift=original;gift.package_size=3*kChunkBytes+7;
    Writer gift_wire;put(gift_wire,gift);Reader gift_reader(gift_wire.b.data(),gift_wire.b.size());assert(get(gift_reader,decoded)&&decoded.package_size==gift.package_size);
    auto oversized=gift;oversized.package_size=kPackageLimit+1;assert(!valid(oversized));
    Download receiver;assert(!receiver.begin(original));assert(receiver.begin(gift));assert(receiver.request().missing==15);
    std::string bytes(gift.package_size,'x');bytes[0]='a';bytes[kChunkBytes]='b';bytes[3*kChunkBytes]='z';
    auto packet=[&](uint32_t index){return PackageChunk{route(gift),index,bytes.substr(index*kChunkBytes,chunk_size(gift.package_size,index))};};
    auto req=receiver.request();Writer rq;put(rq,req);Reader qr(rq.b.data(),rq.b.size());PackageRequest parsed;assert(get(qr,parsed)&&valid(parsed,gift));
    parsed.missing=128;assert(!valid(parsed,gift));parsed= req;parsed.route.recipient=1;assert(!valid(parsed,gift));
    auto first=packet(0);Writer cw;put(cw,first);assert(cw.b.size()+kOuterHeaderBytes<=kMaxDatagramBytes);
    Reader cr(cw.b.data(),cw.b.size());PackageChunk c;assert(get(cr,c)&&valid(c,gift));
    auto spoof=c;spoof.route.sender=3;assert(!receiver.accept(spoof));
    auto bad=packet(3);bad.bytes.push_back('x');assert(!receiver.accept(bad));
    assert(receiver.accept(packet(3)));assert(receiver.accept(packet(1)));assert(receiver.accept(packet(1)));assert(receiver.received()==kChunkBytes+7);
    assert(receiver.request().missing==5);assert(receiver.accept(c));assert(receiver.request().first==2&&receiver.request().missing==1);assert(!receiver.complete());
    assert(receiver.accept(packet(2))&&receiver.complete()&&receiver.bytes()==bytes);
#ifndef _WIN32
    gift.sender=1;gift.recipient=2;loopback_gift(gift,bytes);
#endif
    std::cout<<"Room design offer codec/inbox and selective transfer: PASS\n";
}
