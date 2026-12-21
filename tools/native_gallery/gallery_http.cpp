#include "gallery_http.h"
#include "../../runtime/core/host_file.h"
#include "../../runtime/mods/mod_package.h"
#include <httplib.h>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <charconv>

namespace {
using namespace paint_gallery_service;
namespace fs=std::filesystem;
constexpr size_t kMaxPackage=256ull*1024*1024;
void respond(httplib::Response& response,Reply reply){response.status=reply.status;response.set_content(reply.body.dump(),"application/json");}
std::string token(const httplib::Request& req){auto value=req.get_header_value("Authorization");return value.starts_with("Bearer ")?value.substr(7):std::string{};}
std::string param(const httplib::Request& req,const char* key){return req.has_param(key)?req.get_param_value(key):std::string{};}
Json body(const httplib::Request& req){if(req.body.size()>4096)return {};return Json::parse(req.body,nullptr,false);}
std::string field(const Json& j,const char* key){if(!j.is_object())return {};auto it=j.find(key);return it!=j.end()&&it->is_string()?it->get<std::string>():std::string{};}
Reply bad(int status,const std::string& err){return {status,Json{{"error",err}}};}
struct TemporaryFile{fs::path path;~TemporaryFile(){std::error_code ec;fs::remove(path,ec);}};
}
namespace paint_gallery_service {
void configure_routes(httplib::Server& server, Store& store, const std::filesystem::path& root) {
    server.set_payload_max_length(kMaxPackage);server.set_read_timeout(30);server.set_write_timeout(60);
    server.set_default_headers({{"Cache-Control","no-store"},{"X-Content-Type-Options","nosniff"}});
    server.Get("/v1/health",[](const auto&,auto& res){respond(res,{200,Json{{"status","ready"}}});});
    server.Post("/v1/creators",[&](const auto& req,auto& res){respond(res,store.register_creator(field(body(req),"alias")));});
    server.Get("/v1/creator",[&](const auto& req,auto& res){respond(res,store.identity(token(req)));});
    server.Get("/v1/creator/listings",[&](const auto& req,auto& res){respond(res,store.own_listings(token(req)));});
    server.Get("/v1/listings",[&](const auto& req,auto& res){
        size_t offset=0;auto raw=param(req,"offset");if(!raw.empty()){auto p=std::from_chars(raw.data(),raw.data()+raw.size(),offset);if(p.ec!=std::errc()||p.ptr!=raw.data()+raw.size()){respond(res,bad(400,"Invalid offset"));return;}}
        const auto sort=param(req,"sort");
        respond(res,store.list(param(req,"stem"),param(req,"layout"),param(req,"query"),offset,
            param(req,"creator"),param(req,"finish"),sort.empty()?"newest":sort,token(req)));
    });
    server.Post("/v1/revisions",[&store,root](const auto& req,auto& res){
        auto identity=store.identity(token(req));if(identity.status!=200){respond(res,std::move(identity));return;}
        const auto rev=param(req,"revision");if(rev.size()!=64||rev.find_first_not_of("0123456789abcdef")!=rev.npos||req.body.empty()){respond(res,bad(400,"Invalid package upload"));return;}
        const TemporaryFile file{root/("upload-"+eod::mods::random_hex(12)+".eodlivery")};
        std::string error;if(!eod::mods::write_file_atomic(file.path,req.body,error)){respond(res,bad(503,"Could not stage upload"));return;}
        respond(res,store.publish(token(req),rev,file.path,param(req,"visibility"),param(req,"rights_ack")=="1"));
    });
    server.Get(R"(/v1/previews/([a-f0-9]{64}))",[&](const auto& req,auto& res){
        std::string png;auto reply=store.preview(token(req),req.matches[1].str(),png);
        if(reply.status!=200){respond(res,std::move(reply));return;}
        res.set_header("ETag","\""+field(reply.body,"sha256")+"\"");
        res.set_content(std::move(png),"image/png");
    });
    server.Get(R"(/v1/revisions/([a-f0-9]{64}))",[&](const auto& req,auto& res){
        fs::path file;auto reply=store.download(token(req),req.matches[1].str(),file);
        if(reply.status!=200){respond(res,std::move(reply));return;}
        std::string bytes,error;if(!eod::mods::read_small_file(file,bytes,kMaxPackage,error)){respond(res,bad(503,"Asset unavailable"));return;}
        res.set_header("ETag","\""+req.matches[1].str()+"\"");res.set_content(std::move(bytes),"application/octet-stream");
    });
    server.Post("/v1/friend-offers/send",[&](const auto& req,auto& res){
        auto j=body(req);respond(res,store.send_friend_offer(token(req),field(j,"channel"),field(j,"revision"),j.is_object()&&j.contains("rights")&&j["rights"]==true));
    });
    server.Post("/v1/friend-offers/inbox",[&](const auto& req,auto& res){
        auto j=body(req);std::vector<std::string> channels;
        if(!j.is_object()||!j.contains("channels")||!j["channels"].is_array()||j["channels"].size()>12){respond(res,bad(400,"Invalid friend channels"));return;}
        for(const auto& item:j["channels"]){if(!item.is_string()){respond(res,bad(400,"Invalid friend channel"));return;}channels.push_back(item.template get<std::string>());}
        respond(res,store.friend_inbox(token(req),channels));
    });
    server.Post("/v1/friend-offers/dismiss",[&](const auto& req,auto& res){auto j=body(req);respond(res,store.dismiss_friend_offer(token(req),field(j,"channel"),field(j,"offer")));});
    server.Post("/v1/friend-offers/accept",[&](const auto& req,auto& res){
        auto j=body(req);fs::path file;auto reply=store.download_friend_offer(token(req),field(j,"channel"),field(j,"offer"),file);
        if(reply.status!=200){respond(res,std::move(reply));return;}
        std::string bytes,error;if(!eod::mods::read_small_file(file,bytes,kMaxPackage,error)){respond(res,bad(503,"Asset unavailable"));return;}
        res.set_content(std::move(bytes),"application/octet-stream");
    });
    server.Post("/v1/likes",[&](const auto& req,auto& res){
        auto j=body(req);if(!j.is_object()||!j.contains("liked")||!j["liked"].is_boolean()){respond(res,bad(400,"Invalid like selection"));return;}
        respond(res,store.set_like(token(req),field(j,"revision"),j["liked"].template get<bool>()));
    });
    server.Post("/v1/reports",[&](const auto& req,auto& res){auto j=body(req);respond(res,store.report(token(req),field(j,"revision"),field(j,"reason")));});
    server.Post("/v1/unlist",[&](const auto& req,auto& res){respond(res,store.unlist(token(req),field(body(req),"revision")));});
    server.Post("/v1/moderation",[&](const auto& req,auto& res){auto j=body(req);auto status=field(j,"status");if(status!="published"&&status!="declined"){respond(res,bad(400,"Invalid moderation decision"));return;}respond(res,store.moderate(token(req),field(j,"revision"),status=="published"));});
    server.Get("/v1/moderation",[&](const auto& req,auto& res){respond(res,store.moderation_queue(token(req)));});
}
}
