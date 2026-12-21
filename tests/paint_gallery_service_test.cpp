#include "paint_gallery_client.h"
#include "paint_library.h"
#include "../runtime/ui/paint_gallery_preferences.h"
#include "../tools/native_gallery/gallery_http.h"
#include "core/host_file.h"
#include "mods/mod_package.h"
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <thread>

namespace fs=std::filesystem;
namespace mods=eod::mods;
using namespace paint_gallery;
using namespace paint_gallery_service;
namespace {
int failures=0;
#define CHECK(x) do{if(!(x)){std::cerr<<__LINE__<<": "<<#x<<'\n';++failures;}}while(false)
struct Temp{fs::path dir=fs::temp_directory_path()/("eod-gallery-test-"+mods::random_hex(8));Temp(){fs::create_directories(dir);}~Temp(){std::error_code ec;fs::remove_all(dir,ec);}};
struct RunningServer{httplib::Server server;std::thread thread;~RunningServer(){server.stop();if(thread.joinable())thread.join();}};
const unsigned char rgba_png[]={137,80,78,71,13,10,26,10,0,0,0,13,73,72,68,82,0,0,0,1,0,0,0,1,8,6,0,0,0,31,21,196,137,0,0,0,13,73,68,65,84,120,156,99,248,207,192,240,31,0,5,0,1,255,137,153,61,29,0,0,0,0,73,69,78,68,174,66,96,130};
void png(const fs::path& p){std::ofstream f(p,std::ios::binary);f.write(reinterpret_cast<const char*>(rgba_png),sizeof(rgba_png));}
bool wait(Client& c){for(int i=0;i<1000;++i){c.poll();if(c.state()!=State::Busy){if(c.state()==State::Error)std::cerr<<c.error()<<'\n';return c.state()==State::Ready;}std::this_thread::sleep_for(std::chrono::milliseconds(10));}return false;}
bool await_preview(Client& c,const std::string& revision){
    for(int i=0;i<1000;++i){
        c.poll();for(const auto& l:c.listings())if(l.revision==revision&&!l.preview_path.empty())return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }return false;
}
}
int main(){
    Temp temp;const std::string admin=mods::random_hex(32);
    Store store(temp.dir/"server",admin);CHECK(store.ready());
    RunningServer running;configure_routes(running.server,store,temp.dir/"server");
    const int port=running.server.bind_to_any_port("127.0.0.1");CHECK(port>0);if(port<=0)return 1;
    running.thread=std::thread([&]{running.server.listen_after_bind();});
    const auto endpoint="http://127.0.0.1:"+std::to_string(port);
#ifdef _WIN32
    _putenv_s("EOD_GALLERY_ENDPOINT",endpoint.c_str());
#else
    setenv("EOD_GALLERY_ENDPOINT",endpoint.c_str(),1);
#endif
    const auto root=temp.dir/"player";fs::create_directories(root);
    auto& client=Client::instance();client.configure_from_environment(host_path_utf8(root));
    CHECK(client.configured()&&!client.connected());
    CHECK(client.register_creator("DerbyFan"));CHECK(wait(client));CHECK(client.creator()=="DerbyFan"&&client.connected());
    CHECK(store.register_creator("derbyfan").status==409);
    auto dir=root/"liveries/car/design1";fs::create_directories(dir);
    {std::ofstream f(dir/"design.json");f<<R"({"car_stem":"car","design_id":"design1","title":"Racing 65","width":1,"height":1,"pbr":true,"roughness":0.3,"metallic":0.7,"clearcoat":0.8,"paint_effect":2,"layers":[]})";}
    png(dir/"albedo.png");png(dir/"preview.png");
    auto layout=mods::sha256_hex("test layout");
    paint_library::ShareMetadata metadata{"Racing 65",client.creator(),"car","design1",layout,{},1,paint_library::Permission::BakedOnly};
    metadata.tags={"derby","team"};
    paint_library::SharedRevision package;std::string err;const auto file=root/"share.eodlivery";
    CHECK(paint_library::export_revision(host_path_utf8(root),metadata,host_path_utf8(file),package,err));CHECK(package.metadata.pbr&&package.metadata.paint_effect==2);
    CHECK(!client.publish(host_path_utf8(file),package.revision,"public",false));
    CHECK(client.publish(host_path_utf8(file),package.revision,"public"));CHECK(wait(client));CHECK(client.message().find("awaiting moderation")!=std::string::npos);
    CHECK(client.search_own());CHECK(wait(client));CHECK(client.listings().size()==1&&client.listings().front().status=="pending");
    CHECK(client.search("car",layout,"Racing"));CHECK(wait(client));CHECK(client.listings().empty());
    std::string preview;
    CHECK(store.preview("",package.revision,preview).status==404&&preview.empty());
    CHECK(store.moderate("not-authorized",package.revision,true).status==403);
    CHECK(store.moderate(admin,package.revision,true).status==200);
    CHECK(client.search("car",layout,"Racing"));CHECK(wait(client));CHECK(client.listings().size()==1);
    CHECK(store.preview("",package.revision,preview).status==200&&preview.size()==sizeof(rgba_png));
    CHECK(await_preview(client,package.revision));
    CHECK(client.listings().front().preview_sha256==mods::sha256_hex(preview));
    CHECK(client.listings().front().preview_size==preview.size()&&client.listings().front().paint_effect==2);
    const auto preview_path=host_path(client.listings().front().preview_path);
    CHECK(fs::is_regular_file(preview_path));CHECK(paint_library::list_cached(host_path_utf8(root)).empty());
    CHECK(client.downloaded().revision.empty());
    // Corrupt the independent cached thumbnail and refresh: the digest check
    // forces a fresh validated preview without implicitly downloading a design.
    {std::ofstream broken(preview_path,std::ios::binary|std::ios::trunc);broken<<"invalid";}
    CHECK(client.search("car",layout,"Racing"));CHECK(wait(client));CHECK(await_preview(client,package.revision));
    std::string repaired;CHECK(mods::read_small_file(preview_path,repaired,1024,err)&&repaired==preview);
    CHECK(paint_library::list_cached(host_path_utf8(root)).empty());

    CHECK(client.search("car",layout,"team"));CHECK(wait(client));CHECK(client.listings().size()==1);
    CHECK(client.search("car",layout,"","derbyf","pearl","title"));CHECK(wait(client));
    CHECK(client.total()==1&&!client.can_search_more()&&client.listings().size()==1);
    CHECK(client.listings().front().finish=="pearl"&&client.listings().front().byte_size==fs::file_size(file));
    CHECK(client.search("car",layout,"","another_creator","","newest"));CHECK(wait(client));CHECK(client.listings().empty());
    CHECK(client.search("car",layout,"","","chrome","creator"));CHECK(wait(client));CHECK(client.listings().empty());
    CHECK(client.search("car",layout,"","","pearl","most_liked"));CHECK(wait(client));CHECK(client.listings().size()==1);
    CHECK(store.set_like("",package.revision,true).status==401);
    CHECK(client.set_like(package.revision,true));CHECK(wait(client));CHECK(client.listings().front().liked&&client.listings().front().likes==1);
    CHECK(client.set_like(package.revision,true));CHECK(wait(client));CHECK(client.listings().front().likes==1);
    CHECK(client.set_like(package.revision,false));CHECK(wait(client));CHECK(!client.listings().front().liked&&client.listings().front().likes==0);
    const auto another=store.register_creator("OtherDriver");CHECK(another.status==201);
    const auto token=another.body["token"].get<std::string>();
    CHECK(store.set_like(token,package.revision,true).status==200);
    CHECK(client.search("car",layout,"","","","most_liked"));CHECK(wait(client));
    CHECK(client.listings().front().likes==1&&!client.listings().front().liked);
    // Multiple live publications demonstrate alphabetical and actual like-count order.
    auto alternate_metadata=metadata;alternate_metadata.title="Alpha Derby";
    paint_library::SharedRevision alternate;const auto alternate_file=root/"alternate.eodlivery";
    CHECK(paint_library::export_revision(host_path_utf8(root),alternate_metadata,host_path_utf8(alternate_file),alternate,err));
    CHECK(client.publish(host_path_utf8(alternate_file),alternate.revision,"public"));CHECK(wait(client));
    CHECK(store.moderate(admin,alternate.revision,true).status==200);
    CHECK(client.search("car",layout,"","","","title"));CHECK(wait(client));
    CHECK(client.listings().size()==2&&client.listings().front().revision==alternate.revision);
    CHECK(client.search("car",layout,"","","","most_liked"));CHECK(wait(client));
    CHECK(client.listings().size()==2&&client.listings().front().revision==package.revision);
    CHECK(client.unlist(alternate.revision));CHECK(wait(client));
    CHECK(client.search("car",layout,"","","","most_liked"));CHECK(wait(client));
    CHECK(client.listings().size()==1&&client.listings().front().revision==package.revision);

    CHECK(!store.list("car",layout,"",0).body["items"][0].contains("liked_by"));
    auto favorites=paint_gallery_preferences::load_favorites(host_path_utf8(root));CHECK(favorites.empty());
    CHECK(paint_gallery_preferences::set_favorite(host_path_utf8(root),favorites,package.revision,true,err));
    CHECK(paint_gallery_preferences::load_favorites(host_path_utf8(root)).contains(package.revision));
    CHECK(paint_gallery_preferences::load(host_path_utf8(root)).empty());
    CHECK(paint_gallery_preferences::set_favorite(host_path_utf8(root),favorites,package.revision,false,err));
    CHECK(paint_gallery_preferences::load_favorites(host_path_utf8(root)).empty());

    CHECK(client.search("car",mods::sha256_hex("other layout"),""));CHECK(wait(client));CHECK(client.listings().empty());
    CHECK(client.download(package.revision));CHECK(wait(client));CHECK(client.downloaded().revision==package.revision&&client.downloaded().metadata.paint_effect==2);
    paint_library::DesignSummary imported;CHECK(paint_library::import_revision(host_path_utf8(root),client.downloaded(),"car",layout,imported,err));CHECK(imported.baked_only);
    CHECK(client.report(package.revision,"attribution"));CHECK(wait(client));
    // Updating a listing pins old content, and the new revision becomes
    // discoverable only after moderation. Old bytes remain downloadable.
    metadata.version=2;metadata.updates_revision=package.revision;metadata.title="Racing 65 updated";
    paint_library::SharedRevision update;const auto file2=root/"update.eodlivery";
    CHECK(paint_library::export_revision(host_path_utf8(root),metadata,host_path_utf8(file2),update,err));
    CHECK(client.publish(host_path_utf8(file2),update.revision,"public"));CHECK(wait(client));
    CHECK(client.search("car",layout,"Racing"));CHECK(wait(client));CHECK(client.listings().size()==1&&client.listings().front().revision==package.revision);
    CHECK(store.moderate(admin,update.revision,true).status==200);
    CHECK(client.search("car",layout,"Racing"));CHECK(wait(client));CHECK(client.listings().size()==1&&client.listings().front().revision==update.revision);
    CHECK(client.download(package.revision));CHECK(wait(client));CHECK(client.downloaded().revision==package.revision);
    CHECK(client.search_own());CHECK(wait(client));CHECK(client.listings().size()==3);
    bool update_link=false;for(const auto& l:client.listings())if(l.revision==package.revision&&l.newer_revision==update.revision)update_link=true;CHECK(update_link);
    CHECK(client.unlist(update.revision));CHECK(wait(client));CHECK(client.search("car",layout,""));CHECK(wait(client));CHECK(client.listings().empty());
    CHECK(client.search_own());CHECK(wait(client));CHECK(client.listings().size()==3);
    fs::path download;CHECK(store.download("",update.revision,download).status==404);
    CHECK(store.preview("",update.revision,preview).status==404&&preview.empty());
    // Real offline friend mailbox: sender and recipient never share a live
    // room. A private revision is visible only through their mutual capability.
    const auto channel=mods::sha256_hex("friend-capability-fixture");
    const auto wrong=mods::sha256_hex("different-friend");
    CHECK(!client.send_friend_offer(channel,update.revision,false));
    CHECK(client.send_friend_offer(channel,update.revision,true));CHECK(wait(client));
    CHECK(client.refresh_friend_offers({channel}));CHECK(wait(client));CHECK(client.friend_offers().empty());
    const auto receiver_root=temp.dir/"receiver";fs::create_directories(receiver_root);
    client.configure_from_environment(host_path_utf8(receiver_root));
    CHECK(client.register_creator("FriendDriver"));CHECK(wait(client));
    CHECK(client.refresh_friend_offers({wrong}));CHECK(wait(client));CHECK(client.friend_offers().empty());
    CHECK(client.refresh_friend_offers({channel}));CHECK(wait(client));CHECK(client.friend_offers().size()==1);
    if(!client.friend_offers().empty()){
        const auto offer=client.friend_offers().front();CHECK(offer.revision==update.revision&&offer.sender=="DerbyFan");
        CHECK(!fs::exists(receiver_root/"liveries/garage_bindings.json"));
        auto forged=offer;forged.channel=wrong;CHECK(client.download_friend_offer(forged));CHECK(!wait(client));
        CHECK(client.download_friend_offer(offer));CHECK(wait(client));CHECK(client.downloaded().revision==update.revision);
        CHECK(client.dismiss_friend_offer(offer));CHECK(wait(client));CHECK(client.friend_offers().empty());
        CHECK(!fs::exists(receiver_root/"liveries/garage_bindings.json"));
    }
    Store reopened(temp.dir/"server",admin);CHECK(reopened.ready());CHECK(reopened.list("car",layout,"",0).body["total"]==0);
    // The imported design is merely an available local design until explicit Apply.
    CHECK(!fs::exists(root/"liveries/garage_bindings.json"));
    if(failures)std::cerr<<failures<<" failure(s)\n";else std::cout<<"Native gallery: authenticated publish, moderation, search, compatible download, report and unlist passed over loopback\n";
    return failures?1:0;
}
