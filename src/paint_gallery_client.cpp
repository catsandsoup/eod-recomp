#include "paint_gallery_client.h"
#include "paint_png.h"
#include "core/host_file.h"
#include "mods/mod_package.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"
#include <chrono>
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <future>
#include <functional>
#include <utility>
#include <set>
#include <cmath>
#ifdef EOD_GALLERY_CURL
#include <curl/curl.h>
#elif defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winhttp.h>
#endif
#ifndef EOD_GALLERY_ENDPOINT
#define EOD_GALLERY_ENDPOINT ""
#endif

namespace paint_gallery {
namespace {
namespace fs = std::filesystem;
namespace mods = eod::mods;
using Json = nlohmann::json;
constexpr size_t kMaxPackage = 256ull * 1024 * 1024;
constexpr size_t kMaxJson = 4 * 1024 * 1024;
constexpr size_t kMaxPreview=16ull*1024*1024;
std::string field(const Json& j,const char* name) {
    if(!j.is_object())return {};auto it=j.find(name);return it!=j.end()&&it->is_string()?it->get<std::string>():std::string{};
}
bool valid_hash(const std::string& s){return s.size()==64&&s.find_first_not_of("0123456789abcdef")==s.npos;}
std::string urlencode(const std::string& s){
    const char* hex="0123456789ABCDEF";std::string out;for(unsigned char c:s){
       if((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_'||c=='.'||c=='~')out+=char(c);
       else {out+='%';out+=hex[c>>4];out+=hex[c&15];}
    }return out;
}
bool endpoint_valid(const std::string& s){
    // Authentication is accepted only over HTTPS or an explicit development
    // loopback service. Redirects are disabled to avoid credential forwarding.
    if(s.find_first_of("@?#\r\n\t\\ ")!=s.npos)return false;
    if(s.starts_with("https://"))return s.size()>8 && s[8]!='/';
    const std::string_view local=s.starts_with("http://127.0.0.1:")?"http://127.0.0.1:":
        s.starts_with("http://localhost:")?"http://localhost:":"";
    if(local.empty())return false;
    const auto port=s.substr(local.size(),s.find('/',local.size())-local.size());
    return !port.empty()&&port.size()<=5&&port.find_first_not_of("0123456789")==port.npos;
}
struct Http { long code=0; std::string body,error; };
using Progress = std::atomic<float>;
#ifdef EOD_GALLERY_CURL
struct ResponseBuffer { std::string bytes; size_t limit; };
size_t receive(char* data,size_t unit,size_t count,void* context){
    auto& b=*static_cast<ResponseBuffer*>(context);
    if(count&&unit>SIZE_MAX/count)return 0;
    auto n=unit*count;if(n>b.limit-b.bytes.size())return 0;b.bytes.append(data,n);return n;
}
Http request(const std::string& endpoint,const std::string& token,const std::string& path,
             const std::string& method,const std::string& payload,const char* content_type,size_t limit,Progress* progress=nullptr,long timeout_seconds=90,const std::string& api_key={}){
    Http result;static const bool curl_initialized=curl_global_init(CURL_GLOBAL_DEFAULT)==CURLE_OK;
    if(!curl_initialized){result.error="Could not initialise gallery networking";return result;}
    auto* curl=curl_easy_init();if(!curl){result.error="Could not initialise gallery request";return result;}
    ResponseBuffer buffer{{},limit};curl_slist* headers=nullptr;
    if(!token.empty())headers=curl_slist_append(headers,("Authorization: Bearer "+token).c_str());
    if(content_type)headers=curl_slist_append(headers,(std::string("Content-Type: ")+content_type).c_str());
    if(!api_key.empty())headers=curl_slist_append(headers,("apikey: "+api_key).c_str());
    headers=curl_slist_append(headers,"Expect:");
    const std::string url=endpoint+path;
    curl_easy_setopt(curl,CURLOPT_URL,url.c_str());curl_easy_setopt(curl,CURLOPT_HTTPHEADER,headers);
    curl_easy_setopt(curl,CURLOPT_FOLLOWLOCATION,0L);curl_easy_setopt(curl,CURLOPT_NOSIGNAL,1L);
    curl_easy_setopt(curl,CURLOPT_CONNECTTIMEOUT,8L);curl_easy_setopt(curl,CURLOPT_TIMEOUT,timeout_seconds);
    curl_easy_setopt(curl,CURLOPT_SSL_VERIFYPEER,1L);curl_easy_setopt(curl,CURLOPT_SSL_VERIFYHOST,2L);
    curl_easy_setopt(curl,CURLOPT_PROTOCOLS_STR,"https,http");
    curl_easy_setopt(curl,CURLOPT_WRITEFUNCTION,receive);curl_easy_setopt(curl,CURLOPT_WRITEDATA,&buffer);
    if(progress){
        curl_easy_setopt(curl,CURLOPT_NOPROGRESS,0L);
        curl_easy_setopt(curl,CURLOPT_XFERINFODATA,progress);
        curl_easy_setopt(curl,CURLOPT_XFERINFOFUNCTION,+[](void* data,curl_off_t,curl_off_t,curl_off_t total,curl_off_t sent)->int{
            if(total>0)static_cast<Progress*>(data)->store(std::clamp(float(sent)/float(total),0.f,1.f));return 0;
        });
    }
    if(method!="GET"){
        curl_easy_setopt(curl,CURLOPT_CUSTOMREQUEST,method.c_str());
        curl_easy_setopt(curl,CURLOPT_POSTFIELDS,payload.data());curl_easy_setopt(curl,CURLOPT_POSTFIELDSIZE_LARGE,curl_off_t(payload.size()));
    }
    const CURLcode code=curl_easy_perform(curl);
    if(code!=CURLE_OK)result.error=curl_easy_strerror(code);
    else {curl_easy_getinfo(curl,CURLINFO_RESPONSE_CODE,&result.code);result.body=std::move(buffer.bytes);}
    curl_slist_free_all(headers);curl_easy_cleanup(curl);return result;
}
#elif defined(_WIN32)
struct InternetHandle {
    HINTERNET value=nullptr;
    ~InternetHandle(){if(value)WinHttpCloseHandle(value);}
};
std::wstring wide(const std::string& value){
    if(value.empty())return {};
    const int count=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,value.data(),static_cast<int>(value.size()),nullptr,0);
    if(count<=0)return {};
    std::wstring out(count,L'\0');
    MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,value.data(),static_cast<int>(value.size()),out.data(),count);
    return out;
}
Http request(const std::string& endpoint,const std::string& token,const std::string& path,
             const std::string& method,const std::string& payload,const char* content_type,size_t limit,Progress* progress=nullptr,long timeout_seconds=90,const std::string& api_key={}){
    Http result;
    const auto url=wide(endpoint+path),verb=wide(method);
    URL_COMPONENTS parts{};parts.dwStructSize=sizeof(parts);
    parts.dwHostNameLength=DWORD(-1);parts.dwUrlPathLength=DWORD(-1);parts.dwExtraInfoLength=DWORD(-1);
    if(url.empty()||!WinHttpCrackUrl(url.c_str(),static_cast<DWORD>(url.size()),0,&parts)){
        result.error="Invalid gallery URL";return result;
    }
    const std::wstring host(parts.lpszHostName,parts.dwHostNameLength);
    std::wstring resource=parts.dwUrlPathLength?std::wstring(parts.lpszUrlPath,parts.dwUrlPathLength):std::wstring{};
    if(parts.dwExtraInfoLength)resource.append(parts.lpszExtraInfo,parts.dwExtraInfoLength);
    if(resource.empty())resource=L"/";
    InternetHandle session{WinHttpOpen(L"EOD Paint Gallery/1.0",WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0)};
    if(!session.value){result.error="Unable to open gallery network session";return result;}
    WinHttpSetTimeouts(session.value,std::min(8000L,timeout_seconds*1000L),std::min(8000L,timeout_seconds*1000L),timeout_seconds*1000L,timeout_seconds*1000L);
    InternetHandle connection{WinHttpConnect(session.value,host.c_str(),parts.nPort,0)};
    if(!connection.value){result.error="Unable to connect to the gallery";return result;}
    const DWORD flags=parts.nScheme==INTERNET_SCHEME_HTTPS?WINHTTP_FLAG_SECURE:0;
    InternetHandle req{WinHttpOpenRequest(connection.value,verb.c_str(),resource.c_str(),nullptr,WINHTTP_NO_REFERER,WINHTTP_DEFAULT_ACCEPT_TYPES,flags)};
    if(!req.value){result.error="Unable to create gallery request";return result;}
    DWORD policy=WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    if(!WinHttpSetOption(req.value,WINHTTP_OPTION_REDIRECT_POLICY,&policy,sizeof(policy))){result.error="Unable to restrict gallery redirects";return result;}
    std::wstring headers;
    if(!token.empty())headers+=L"Authorization: Bearer "+wide(token)+L"\r\n";
    if(!api_key.empty())headers+=L"apikey: "+wide(api_key)+L"\r\n";
    if(content_type)headers+=L"Content-Type: "+wide(content_type)+L"\r\n";
    if(payload.size()>MAXDWORD){result.error="Gallery request too large";return result;}
    const auto size=static_cast<DWORD>(payload.size());
    if(!WinHttpSendRequest(req.value,headers.empty()?WINHTTP_NO_ADDITIONAL_HEADERS:headers.c_str(),static_cast<DWORD>(headers.size()),
                           WINHTTP_NO_REQUEST_DATA,0,size,0)){
        result.error="Gallery request failed ("+std::to_string(GetLastError())+")";return result;
    }
    for(DWORD at=0;at<size;){DWORD written=0;const auto n=std::min<DWORD>(65536,size-at);
        if(!WinHttpWriteData(req.value,payload.data()+at,n,&written)||!written){result.error="Interrupted gallery upload";return result;}
        at+=written;if(progress)progress->store(float(at)/float(size));
    }
    if(!WinHttpReceiveResponse(req.value,nullptr)){
        result.error="Gallery request failed ("+std::to_string(GetLastError())+")";return result;
    }
    DWORD status=0,status_size=sizeof(status);
    if(!WinHttpQueryHeaders(req.value,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,WINHTTP_HEADER_NAME_BY_INDEX,&status,&status_size,WINHTTP_NO_HEADER_INDEX)){
        result.error="No gallery response status";return result;
    }
    result.code=status;
    char buffer[65536];
    for(;;){
        DWORD read=0;if(!WinHttpReadData(req.value,buffer,sizeof(buffer),&read)){result.error="Interrupted gallery response";break;}
        if(!read)break;
        if(read>limit-result.body.size()){result.error="Gallery response exceeds the content limit";break;}
        result.body.append(buffer,read);
    }
    return result;
}
#else
Http request(const std::string&,const std::string&,const std::string&,const std::string&,const std::string&,const char*,size_t,Progress* = nullptr,long = 90,const std::string& = {}){return {0,{},"Gallery transport is unavailable in this build"};}
#endif
struct Result {std::vector<FriendOffer> friend_offers;bool replace_inbox=false;std::string dismissed_offer;bool ok=false,connected=false;std::string error,message,creator,token;std::vector<Listing> listings;paint_library::SharedRevision downloaded;bool replace_list=false,append_list=false;size_t total=0,next_offset=0;std::string changed_revision;uint64_t likes=0;bool liked=false;};
Result json_result(Http http,Json& json){
    Result r;r.connected=http.code!=0;
    if(!http.error.empty()){r.error=std::move(http.error);return r;}
    json=Json::parse(http.body,nullptr,false);
    if(http.code<200||http.code>=300){r.error=field(json,"error");if(r.error.empty())r.error="Gallery returned HTTP "+std::to_string(http.code);return r;}
    if(!json.is_object()){r.error="Invalid gallery response";return r;}r.ok=true;return r;
}
Result listing_result(Http response,bool append=false){
    Json j;auto r=json_result(std::move(response),j);
    if(!r.ok)return r;
    if(!j.contains("items")||!j["items"].is_array()){r.ok=false;r.error="Invalid listing response";return r;}
    r.replace_list=true;r.append_list=append;r.total=j.value("total",size_t{});r.next_offset=j.value("offset",size_t{})+j["items"].size();
    for(const auto& i:j["items"]){
        Listing l{field(i,"revision"),field(i,"title"),field(i,"creator"),field(i,"car_stem"),field(i,"layout"),field(i,"permission"),field(i,"visibility"),field(i,"status"),field(i,"parent_revision")};
        if(!valid_hash(l.revision)||!valid_hash(l.layout))continue;
        l.finish=field(i,"finish");l.byte_size=i.value("byte_size",uint64_t{});l.likes=i.value("likes",uint64_t{});l.liked=i.value("liked",false);
        l.preview_sha256=field(i,"preview_sha256");l.preview_size=i.value("preview_size",uint64_t{});
        if(!valid_hash(l.preview_sha256)||!l.preview_size||l.preview_size>kMaxPreview){l.preview_sha256.clear();l.preview_size=0;}
        const auto material=[&](const char* key,float fallback){
            if(!i.contains(key)||!i[key].is_number())return fallback;
            const auto value=i[key].get<float>();return std::isfinite(value)?std::clamp(value,0.f,1.f):fallback;
        };
        l.roughness=material("roughness",0.5f);l.metallic=material("metallic",0);l.clearcoat=material("clearcoat",0);
        l.paint_effect=static_cast<uint8_t>(std::min(3u,i.value("paint_effect",0u)));l.pbr=i.value("pbr",false);
        if(i.contains("version")&&i["version"].is_number_unsigned())l.version=i["version"].get<uint32_t>();
        l.newer_revision=field(i,"newer_revision");l.updates_revision=field(i,"updates_revision");
        r.listings.push_back(std::move(l));
    }
    r.message="Design listings updated";return r;
}
struct PreviewResult {std::string root,revision,digest,path;};
// Reject oversized PNG dimensions before allocating decoded pixels. The full
// decoder then validates PNG chunk CRC, format and bounded decompression.
bool preview_header(std::string_view bytes){
    static constexpr unsigned char signature[]={137,80,78,71,13,10,26,10};
    if(bytes.size()<33||std::memcmp(bytes.data(),signature,sizeof(signature))!=0||bytes.substr(12,4)!="IHDR")return false;
    auto be32=[&](size_t at){uint32_t value=0;for(size_t i=0;i<4;++i)value=(value<<8)|static_cast<uint8_t>(bytes[at+i]);return value;};
    const auto w=be32(16),h=be32(20);return w&&h&&w<=2048&&h<=2048;
}
bool valid_preview(const fs::path& path,std::string_view bytes,const Listing& listing){
    if(bytes.size()!=listing.preview_size||!preview_header(bytes)||mods::sha256_hex(bytes)!=listing.preview_sha256)return false;
    uint32_t w=0,h=0;std::vector<uint8_t> pixels;
    return paint_png::read_png_rgba(host_path_utf8(path),w,h,pixels)&&w<=2048&&h<=2048;
}
PreviewResult load_preview(const std::string& root,const std::string& endpoint,const std::string& token,const Listing& listing){
    PreviewResult result{root,listing.revision,listing.preview_sha256,{}};
    if(!valid_hash(listing.revision)||!valid_hash(listing.preview_sha256)||!listing.preview_size||listing.preview_size>kMaxPreview)return result;
    const auto dir=host_path(root)/"livery_share"/"gallery_previews";
    const auto path=dir/(listing.preview_sha256+".png");
    std::error_code ec;fs::create_directories(dir,ec);if(ec)return result;
    std::string bytes,error;
    if(mods::read_small_file(path,bytes,kMaxPreview,error)&&valid_preview(path,bytes,listing)){
        result.path=host_path_utf8(path);return result;
    }
    auto response=request(endpoint,token,"/v1/previews/"+listing.revision,"GET",{},nullptr,kMaxPreview,nullptr,10);
    if(response.code!=200||!response.error.empty()||response.body.size()!=listing.preview_size||
       !preview_header(response.body)||mods::sha256_hex(response.body)!=listing.preview_sha256)return result;
    const auto stage=dir/("stage-"+mods::random_hex(8)+".png");
    if(!mods::write_file_atomic(stage,response.body,error))return result;
    const bool valid=valid_preview(stage,response.body,listing);
    fs::remove(stage,ec);
    if(valid&&mods::write_file_atomic(path,response.body,error))result.path=host_path_utf8(path);
    return result;
}

}
struct Client::Impl {
    std::string root,endpoint,alias,token,error,message;
    State state=State::Offline;bool connected=false;
    std::vector<Listing> listings;
    std::vector<FriendOffer> friend_offers;
    size_t total=0,next_offset=0;std::string public_search_path;
    paint_library::SharedRevision downloaded;
    std::future<Result> task;
    std::future<PreviewResult> preview_task;
    std::set<std::string> preview_attempted;
    void poll_previews(){
        if(preview_task.valid()){
            if(preview_task.wait_for(std::chrono::milliseconds(0))!=std::future_status::ready)return;
            auto result=preview_task.get();
            if(result.root==root&&!result.path.empty())for(auto& listing:listings)
                if(listing.revision==result.revision&&listing.preview_sha256==result.digest)listing.preview_path=result.path;
        }
        if(endpoint.empty()||state==State::Offline)return;
        for(const auto& listing:listings){
            if(listing.status!="published"||listing.preview_sha256.empty()||!listing.preview_path.empty())continue;
            if(!preview_attempted.insert(listing.revision+listing.preview_sha256).second)continue;
            preview_task=std::async(std::launch::async,[root=root,endpoint=endpoint,token=token,listing]{
                try{return load_preview(root,endpoint,token,listing);}catch(...){return PreviewResult{};}
            });
            break;
        }
    }
    std::shared_ptr<Progress> upload;
    bool start(std::function<Result(std::string,std::string,std::string)> worker){
        if(state==State::Busy||state==State::Offline)return false;
        state=State::Busy;error.clear();message.clear();
        upload.reset();
        task=std::async(std::launch::async,[worker=std::move(worker),endpoint=endpoint,token=token,root=root]() mutable {
            try{return worker(std::move(endpoint),std::move(token),std::move(root));}
            catch(const std::exception& e){Result r;r.error=e.what();return r;}
        });return true;
    }
};
Client::Client():impl_(std::make_unique<Impl>()){}
Client::~Client()=default;
Client& Client::instance(){static Client value;return value;}
void Client::configure_from_environment(const std::string& root){
    auto& d=*impl_;if(d.root==root||d.state==State::Busy)return;
    d.root=root;d.connected=false;d.alias.clear();d.token.clear();d.listings.clear();d.friend_offers.clear();d.preview_attempted.clear();d.public_search_path.clear();d.total=d.next_offset=0;d.downloaded={};d.error.clear();d.message.clear();
    const char* env=std::getenv("EOD_GALLERY_ENDPOINT");d.endpoint=env?env:EOD_GALLERY_ENDPOINT;
    while(!d.endpoint.empty()&&d.endpoint.back()=='/')d.endpoint.pop_back();
#if !defined(EOD_GALLERY_CURL) && !defined(_WIN32)
    d.endpoint.clear();
#endif
    if(!endpoint_valid(d.endpoint)){d.endpoint.clear();d.state=State::Offline;return;}
    d.state=State::Idle;
    std::string data,error;if(mods::read_small_file(host_path(root)/"gallery_account.json",data,4096,error)){
        const auto account=Json::parse(data,nullptr,false);
        if(field(account,"endpoint")==d.endpoint&&valid_hash(field(account,"token"))){d.alias=field(account,"alias");d.token=field(account,"token");}
    }
}
bool Client::configured()const{return !impl_->endpoint.empty();}
bool Client::connected()const{return impl_->connected;}
State Client::state()const{return impl_->state;}
float Client::upload_progress()const{return impl_->state==State::Busy&&impl_->upload?impl_->upload->load():-1.f;}
const std::string& Client::creator()const{return impl_->alias;}
const std::string& Client::error()const{return impl_->error;}
const std::string& Client::message()const{return impl_->message;}
const std::vector<Listing>& Client::listings()const{return impl_->listings;}
const std::vector<FriendOffer>& Client::friend_offers()const{return impl_->friend_offers;}
size_t Client::total()const{return impl_->total;}
bool Client::can_search_more()const{return !impl_->public_search_path.empty()&&impl_->next_offset<impl_->total;}
const paint_library::SharedRevision& Client::downloaded()const{return impl_->downloaded;}
void Client::poll(){
    auto& d=*impl_;d.poll_previews();if(d.state!=State::Busy||!d.task.valid()||d.task.wait_for(std::chrono::milliseconds(0))!=std::future_status::ready)return;
    auto r=d.task.get();d.connected=r.connected;d.state=r.ok?State::Ready:State::Error;d.error=std::move(r.error);d.message=std::move(r.message);
    if(r.replace_inbox)d.friend_offers=std::move(r.friend_offers);
    if(!r.dismissed_offer.empty())d.friend_offers.erase(std::remove_if(d.friend_offers.begin(),d.friend_offers.end(),[&](const auto& item){return item.id==r.dismissed_offer;}),d.friend_offers.end());
    if(r.replace_list){
        d.next_offset=r.next_offset;d.total=r.total;
        if(r.append_list){
            for(auto& item:r.listings){
                auto old=std::find_if(d.listings.begin(),d.listings.end(),[&](const auto& l){return l.revision==item.revision;});
                if(old==d.listings.end())d.listings.push_back(std::move(item));else {if(item.preview_sha256==old->preview_sha256)item.preview_path=old->preview_path;*old=std::move(item); }
            }
        }else d.listings=std::move(r.listings);
    }
    if(!r.changed_revision.empty())for(auto& listing:d.listings)if(listing.revision==r.changed_revision){listing.likes=r.likes;listing.liked=r.liked;}
    if(!r.downloaded.revision.empty())d.downloaded=std::move(r.downloaded);
    if(r.ok&&!r.token.empty()){
        d.alias=std::move(r.creator);d.token=std::move(r.token);std::string err;
        const auto path=host_path(d.root)/"gallery_account.json";std::error_code ec;fs::create_directories(path.parent_path(),ec);
        if(ec||!mods::write_file_atomic(path,Json{{"endpoint",d.endpoint},{"alias",d.alias},{"token",d.token}}.dump(),err)){
            d.state=State::Error;d.error="Account created, but credentials could not be saved locally";return;
        }
#ifndef _WIN32
        fs::permissions(path,fs::perms::owner_read|fs::perms::owner_write,fs::perm_options::replace,ec);
#endif
    }
}
bool Client::search(const std::string& stem,const std::string& layout,const std::string& query,
                    const std::string& creator_filter,const std::string& finish_filter,const std::string& sort){
    const auto path="/v1/listings?stem="+urlencode(stem)+"&layout="+urlencode(layout)+"&query="+urlencode(query)+
        "&creator="+urlencode(creator_filter)+"&finish="+urlencode(finish_filter)+"&sort="+urlencode(sort);
    const bool started=impl_->start([path](std::string endpoint,std::string token,std::string){
        return listing_result(request(endpoint,token,path,"GET",{},nullptr,kMaxJson));
    });
    if(started){impl_->public_search_path=path;impl_->listings.clear();impl_->preview_attempted.clear();impl_->total=impl_->next_offset=0;}
    return started;
}
bool Client::search_more(){
    if(!can_search_more())return false;
    const auto path=impl_->public_search_path+"&offset="+std::to_string(impl_->next_offset);
    return impl_->start([path](std::string endpoint,std::string token,std::string){
        return listing_result(request(endpoint,token,path,"GET",{},nullptr,kMaxJson),true);
    });
}
bool Client::set_like(const std::string& revision,bool liked){
    if(impl_->token.empty()||!valid_hash(revision))return false;
    return impl_->start([=](std::string endpoint,std::string token,std::string){
        Json j;auto r=json_result(request(endpoint,token,"/v1/likes","POST",Json{{"revision",revision},{"liked",liked}}.dump(),"application/json",kMaxJson),j);
        if(r.ok){r.changed_revision=field(j,"revision");r.likes=j.value("likes",uint64_t{});r.liked=j.value("liked",false);r.message=r.liked?"Design liked":"Like removed";}
        return r;
    });
}
bool Client::search_own(){
    if(impl_->token.empty())return false;
    const bool started=impl_->start([](std::string endpoint,std::string token,std::string){
        return listing_result(request(endpoint,token,"/v1/creator/listings","GET",{},nullptr,kMaxJson));
    });
    if(started){impl_->listings.clear();impl_->preview_attempted.clear();impl_->public_search_path.clear();impl_->total=impl_->next_offset=0;}
    return started;
}
bool Client::register_creator(const std::string& alias){
    return impl_->start([=](std::string endpoint,std::string,std::string){Json j;auto r=json_result(request(endpoint,{},"/v1/creators","POST",Json{{"alias",alias}}.dump(),"application/json",kMaxJson),j);
        if(r.ok){r.creator=field(j,"alias");r.token=field(j,"token");if(r.creator.empty()||!valid_hash(r.token)){r.ok=false;r.error="Invalid creator account receipt";}else r.message="Creator account registered";}return r;});
}
bool Client::publish(const std::string& package,const std::string& revision,const std::string& visibility,bool rights_confirmed){
    if(impl_->token.empty()||!valid_hash(revision)||(!rights_confirmed&&visibility!="private"))return false;
    auto progress=std::make_shared<Progress>(0.f);
    const bool started=impl_->start([=](std::string endpoint,std::string token,std::string){Result r;std::string bytes,error;
        if(!mods::read_small_file(host_path(package),bytes,kMaxPackage,error)){r.error=error;return r;}
        if(mods::sha256_hex(bytes)!=revision){r.error="Package revision changed before upload";return r;}
        Json j;r=json_result(request(endpoint,token,"/v1/revisions?revision="+revision+"&visibility="+urlencode(visibility)+"&rights_ack="+(rights_confirmed?"1":"0"),"POST",bytes,"application/octet-stream",kMaxJson,progress.get()),j);
        if(r.ok)r.message=field(j,"status")=="pending"?"Upload received; awaiting moderation":"Revision published";return r;});
    if(started)impl_->upload=std::move(progress);return started;
}
bool Client::download(const std::string& revision){
    if(!valid_hash(revision))return false;
    return impl_->start([=](std::string endpoint,std::string token,std::string root){Result r;auto http=request(endpoint,token,"/v1/revisions/"+revision,"GET",{},nullptr,kMaxPackage);
        r.connected=http.code!=0;if(!http.error.empty()){r.error=std::move(http.error);return r;}
        if(http.code!=200){auto j=Json::parse(http.body,nullptr,false);r.error=field(j,"error");if(r.error.empty())r.error="Download unavailable";return r;}
        if(mods::sha256_hex(http.body)!=revision){r.error="Downloaded revision hash mismatch";return r;}
        auto path=host_path(root)/"livery_share"/("download-"+mods::random_hex(8)+".eodlivery");std::error_code ec;fs::create_directories(path.parent_path(),ec);
        if(ec||!mods::write_file_atomic(path,http.body,r.error))return r;
        r.ok=paint_library::cache_revision(root,host_path_utf8(path),revision,r.downloaded,r.error);fs::remove(path,ec);
        if(r.ok)r.message="Verified design downloaded to local library";return r;});
}
bool Client::send_friend_offer(const std::string& channel,const std::string& revision,bool rights_confirmed){
    if(impl_->token.empty()||!valid_hash(channel)||!valid_hash(revision)||!rights_confirmed)return false;
    return impl_->start([=](std::string endpoint,std::string token,std::string){
        Json j;auto r=json_result(request(endpoint,token,"/v1/friend-offers/send","POST",Json{{"channel",channel},{"revision",revision},{"rights",rights_confirmed}}.dump(),"application/json",kMaxJson),j);
        if(r.ok)r.message="Friend offer queued for their next visit";return r;
    });
}
bool Client::refresh_friend_offers(const std::vector<std::string>& channels){
    if(impl_->token.empty()||channels.size()>12||std::any_of(channels.begin(),channels.end(),[](const auto& v){return !valid_hash(v);}))return false;
    return impl_->start([=](std::string endpoint,std::string token,std::string){
        Json j;auto r=json_result(request(endpoint,token,"/v1/friend-offers/inbox","POST",Json{{"channels",channels}}.dump(),"application/json",kMaxJson),j);
        if(!r.ok)return r;
        if(!j.contains("items")||!j["items"].is_array()){r.ok=false;r.error="Invalid friend inbox";return r;}
        for(const auto& i:j["items"]){
            const auto index=i.value("channel_index",channels.size());
            FriendOffer offer{field(i,"offer"),index<channels.size()?channels[index]:std::string{},field(i,"sender"),field(i,"revision"),field(i,"title"),field(i,"car_stem"),field(i,"layout"),field(i,"permission"),i.value("byte_size",uint64_t{})};
            if(offer.id.size()==32&&valid_hash(offer.channel)&&valid_hash(offer.revision)&&valid_hash(offer.layout))r.friend_offers.push_back(std::move(offer));
        }
        r.replace_inbox=true;r.message="Friend inbox updated";return r;
    });
}
bool Client::dismiss_friend_offer(const FriendOffer& offer){
    if(impl_->token.empty()||offer.id.size()!=32||!valid_hash(offer.channel))return false;
    return impl_->start([=](std::string endpoint,std::string token,std::string){
        Json j;auto r=json_result(request(endpoint,token,"/v1/friend-offers/dismiss","POST",Json{{"channel",offer.channel},{"offer",offer.id}}.dump(),"application/json",kMaxJson),j);
        if(r.ok){r.dismissed_offer=offer.id;r.message="Friend offer dismissed";}return r;
    });
}
bool Client::download_friend_offer(const FriendOffer& offer){
    if(impl_->token.empty()||offer.id.size()!=32||!valid_hash(offer.channel)||!valid_hash(offer.revision))return false;
    return impl_->start([=](std::string endpoint,std::string token,std::string root){
        Result r;auto http=request(endpoint,token,"/v1/friend-offers/accept","POST",Json{{"channel",offer.channel},{"offer",offer.id}}.dump(),"application/json",kMaxPackage);
        r.connected=http.code!=0;if(!http.error.empty()){r.error=std::move(http.error);return r;}
        if(http.code!=200){r.error=field(Json::parse(http.body,nullptr,false),"error");if(r.error.empty())r.error="Friend gift unavailable";return r;}
        if(mods::sha256_hex(http.body)!=offer.revision){r.error="Downloaded friend revision hash mismatch";return r;}
        auto path=host_path(root)/"livery_share"/("friend-download-"+mods::random_hex(8)+".eodlivery");std::error_code ec;fs::create_directories(path.parent_path(),ec);
        if(ec||!mods::write_file_atomic(path,http.body,r.error))return r;
        r.ok=paint_library::cache_revision(root,host_path_utf8(path),offer.revision,r.downloaded,r.error);fs::remove(path,ec);
        if(r.ok)r.message="Verified friend design downloaded; review in Shared With Me";return r;
    });
}
bool Client::report(const std::string& revision,const std::string& reason){if(impl_->token.empty()||!valid_hash(revision))return false;
    return impl_->start([=](std::string endpoint,std::string token,std::string){Json j;auto r=json_result(request(endpoint,token,"/v1/reports","POST",Json{{"revision",revision},{"reason",reason}}.dump(),"application/json",kMaxJson),j);if(r.ok)r.message="Report received";return r;});}
bool Client::unlist(const std::string& revision){if(impl_->token.empty()||!valid_hash(revision))return false;
    return impl_->start([=](std::string endpoint,std::string token,std::string){Json j;auto r=json_result(request(endpoint,token,"/v1/unlist","POST",Json{{"revision",revision}}.dump(),"application/json",kMaxJson),j);if(r.ok)r.message="Listing made private";return r;});}
Reply post_json(const std::string& endpoint, const std::string& path, const std::string& api_key, const std::string& json, size_t limit, long timeout_seconds) {
    if (!endpoint_valid(endpoint)) return {0, {}, "Not a safe address"};
    Http r = request(endpoint, {}, path, "POST", json, "application/json", limit, nullptr, timeout_seconds, api_key);
    return {r.code, std::move(r.body), std::move(r.error)};
}
} // namespace paint_gallery
