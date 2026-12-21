#include "gallery_store.h"
#include "../../runtime/core/host_file.h"
#include "../../runtime/mods/mod_package.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <cmath>
#include <chrono>
#include <vector>

namespace paint_gallery_service {
namespace mods = eod::mods;
namespace fs = std::filesystem;
namespace {
Reply bad(int status, const std::string& message) { return {status, Json{{"error",message}}}; }
std::string lower(std::string text) { for (auto& c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return text; }
bool hash(const std::string& s) { return s.size()==64 && s.find_first_not_of("0123456789abcdef")==std::string::npos; }
bool alias_valid(const std::string& s) {
    return s.size() >= 3 && s.size() <= 32 && std::all_of(s.begin(),s.end(),[](unsigned char c){
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c=='-' || c=='_';
    });
}
std::string finish_name(const paint_library::ShareMetadata& m) {
    if (!m.pbr) return "classic";
    if (m.paint_effect == 1) return "metallic";
    if (m.paint_effect == 2) return "pearl";
    const auto near=[](float x,float y){return std::abs(x-y)<0.0001f;};
    const auto matches=[&](float roughness,float metallic,float clearcoat){
        return near(m.roughness,roughness)&&near(m.metallic,metallic)&&near(m.clearcoat,clearcoat);
    };
    if(matches(0.28f,0.f,0.65f)) return "solid";
    if(matches(0.82f,0.f,0.f)) return "matte";
    if(matches(0.09f,1.f,0.f)) return "chrome";
    if(matches(0.94f,0.12f,0.f)) return "rust";
    return "custom";
}
constexpr size_t kPreviewLimit=16ull*1024*1024;
void browse_metadata(Json& entry,const paint_library::ShareMetadata& m,const fs::path& preview) {
    entry["finish"]=finish_name(m);entry["pbr"]=m.pbr;entry["roughness"]=m.roughness;
    entry["metallic"]=m.metallic;entry["clearcoat"]=m.clearcoat;entry["paint_effect"]=m.paint_effect;
    entry["preview_sha256"]="";entry["preview_size"]=0;
    std::string png,error;
    if(!preview.empty()&&mods::read_small_file(preview,png,kPreviewLimit,error)&&!png.empty()){
        entry["preview_sha256"]=mods::sha256_hex(png);entry["preview_size"]=png.size();
    }
}
uint64_t likes(const Json& listing) {
    return listing.contains("liked_by") && listing["liked_by"].is_array() ? listing["liked_by"].size():0;
}
Json listing_view(const Json& listing,const std::string& viewer={}) {
    Json public_listing=listing;
    public_listing.erase("owner");
    public_listing.erase("reports");
    public_listing.erase("liked_by");
    public_listing["likes"]=likes(listing);
    public_listing["liked"]=!viewer.empty()&&listing.contains("liked_by")&&
        std::find(listing["liked_by"].begin(),listing["liked_by"].end(),viewer)!=listing["liked_by"].end();
    return public_listing;
}

}
Store::Store(fs::path root, std::string admin_token) : root_(std::move(root)) {
    if (!admin_token.empty()) admin_hash_=mods::sha256_hex(admin_token);
    std::error_code ec; fs::create_directories(root_,ec); if(ec)return;
    db_=Json{{"schema",1},{"creators",Json::array()},{"revisions",Json::object()}};
    if(fs::exists(root_/"gallery.json",ec)) {
        std::string data,err;
        if(!mods::read_small_file(root_/"gallery.json",data,64*1024*1024,err))return;
        auto parsed=Json::parse(data,nullptr,false);
        if(!parsed.is_object() || !parsed.contains("schema") || parsed["schema"]!=1 ||
           !parsed.contains("creators") || !parsed["creators"].is_array() || !parsed.contains("revisions") || !parsed["revisions"].is_object())return;
        db_=std::move(parsed);
    }
    // Older stores have verified packages but no browse metadata. Backfill from
    // those immutable assets without changing visibility or publication rights.
    Json candidate=db_;bool migrated=false;
    if(!candidate.contains("friend_offers")){candidate["friend_offers"]=Json::object();migrated=true;}
    if(!candidate["friend_offers"].is_object())return;
    for(auto& entry:candidate["revisions"]) {
        if(entry.contains("finish")&&entry.contains("byte_size")&&entry.contains("preview_sha256")&&entry.contains("paint_effect"))continue;
        if(!entry.contains("revision")||!entry["revision"].is_string())continue;
        const auto revision=entry["revision"].get<std::string>();if(!hash(revision))continue;
        const auto package=root_/"livery_share/cache"/(revision+".eodlivery");
        paint_library::SharedRevision verified;std::string error;
        if(!paint_library::inspect_revision(host_path_utf8(package),revision,verified,error))continue;
        const auto bytes=fs::file_size(package,ec);if(ec)continue;
        browse_metadata(entry,verified.metadata,root_/"livery_share/cache"/(revision+".preview.png"));
        entry["byte_size"]=bytes;migrated=true;
    }
    if(migrated&&!commit(std::move(candidate)))return;
    ready_=true;
}
bool Store::commit(Json candidate) {
    std::string error;
    if(!mods::write_file_atomic(root_/"gallery.json",candidate.dump(),error))return false;
    db_=std::move(candidate);return true;
}
const Json* Store::creator(const std::string& token) const {
    if(!hash(token))return nullptr;
    const auto digest=mods::sha256_hex(token);
    for(const auto& c:db_["creators"])if(c["token_hash"]==digest)return &c;
    return nullptr;
}
Reply Store::register_creator(const std::string& alias) {
    std::scoped_lock lock(mutex_);
    if(!ready_)return bad(503,"Gallery storage unavailable");
    if(!alias_valid(alias))return bad(400,"Alias must contain 3–32 letters, digits, dashes or underscores");
    for(const auto& c:db_["creators"])if(lower(c["alias"].get<std::string>())==lower(alias))return bad(409,"Alias already used");
    if(db_["creators"].size()>=100000)return bad(503,"Creator capacity reached");
    auto id=mods::random_hex(16),token=mods::random_hex(32);
    Json candidate=db_;
    candidate["creators"].push_back({{"id",id},{"alias",alias},{"token_hash",mods::sha256_hex(token)}});
    if(!commit(std::move(candidate)))return bad(503,"Could not persist account");
    return {201,Json{{"creator_id",id},{"alias",alias},{"token",token}}};
}
Reply Store::identity(const std::string& token) {
    std::scoped_lock lock(mutex_);
    if(!ready_)return bad(503,"Gallery storage unavailable");
    const auto* c=creator(token);if(!c)return bad(401,"Sign in to your creator account");
    return {200,Json{{"creator_id",(*c)["id"]},{"alias",(*c)["alias"]}}};
}
Reply Store::publish(const std::string& token,const std::string& revision,const fs::path& package,const std::string& visibility,bool rights_confirmed) {
    std::scoped_lock lock(mutex_);
    if(!ready_)return bad(503,"Gallery storage unavailable");
    const auto* c=creator(token);if(!c)return bad(401,"Creator account required");
    if(!hash(revision) || (visibility!="public"&&visibility!="unlisted"&&visibility!="private"))return bad(400,"Invalid revision or visibility");
    if(visibility!="private"&&!rights_confirmed)return bad(400,"Confirm that you have permission to share this artwork");
    const auto owner=(*c)["id"].get<std::string>();
    if(db_["revisions"].contains(revision)) {
        const auto& existing=db_["revisions"][revision];
        if(existing["owner"]!=owner)return bad(409,"Revision belongs to another creator");
        if(existing["visibility"]!=visibility)return bad(409,"Revision already has a different visibility");
        return {200,listing_view(existing,owner)};
    }
    if(db_["revisions"].size()>=100000)return bad(503,"Gallery capacity reached");
    size_t count=0;for(const auto& existing:db_["revisions"])if(existing["owner"]==owner)++count;
    if(count>=200)return bad(409,"Your publication limit has been reached");
    paint_library::SharedRevision imported;std::string error;
    if(!paint_library::inspect_revision(host_path_utf8(package),revision,imported,error))return bad(400,error);
    const auto& m=imported.metadata;
    if(m.creator!=(*c)["alias"].get<std::string>())return bad(403,"Package creator does not match signed-in account");
    if(!m.parent_revision.empty()) {
        auto parent=db_["revisions"].find(m.parent_revision);
        if(parent==db_["revisions"].end() || (*parent)["permission"]!="editable_remix" || (*parent)["status"]!="published" ||
           ((*parent)["visibility"]=="private" && (*parent)["owner"]!=owner))return bad(403,"Original revision does not permit remixing");
    }
    if(!m.updates_revision.empty()) {
        auto previous=db_["revisions"].find(m.updates_revision);
        if(previous==db_["revisions"].end()||(*previous)["owner"]!=owner||
           (*previous)["car_stem"]!=m.car_stem||(*previous)["layout"]!=m.vehicle_layout||
           (*previous)["parent_revision"]!=m.parent_revision||(*previous)["version"].get<uint32_t>()>=m.version||
           ((*previous).contains("newer_revision")&&!(*previous)["newer_revision"].get<std::string>().empty()))
            return bad(409,"Publication update must extend your current compatible revision");
        for(const auto& existing:db_["revisions"]) {
            if(existing.contains("updates_revision")&&existing["updates_revision"]==m.updates_revision&&existing["status"]!="declined")
                return bad(409,"An update for this revision is already awaiting review or published");
        }
    } else if(m.version!=1) return bad(400,"New publication begins at version 1");
    paint_library::SharedRevision cached;
    if(!paint_library::cache_revision(host_path_utf8(root_),host_path_utf8(package),revision,cached,error))return bad(400,error);
    // Public and unlisted content wait for a moderation decision; private work
    // is immediately available to the owner without becoming discoverable.
    std::error_code size_ec;const auto byte_size=fs::file_size(package,size_ec);
    if(size_ec)return bad(503,"Could not inspect uploaded package size");
    const auto now=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    Json listing={{"byte_size",byte_size},{"finish",finish_name(m)},{"created_at",now},{"liked_by",Json::array()},{"revision",revision},{"owner",owner},{"creator",m.creator},{"title",m.title},
        {"car_stem",m.car_stem},{"layout",m.vehicle_layout},{"parent_revision",m.parent_revision},
        {"version",m.version},{"visibility",visibility},{"permission",m.permission==paint_library::Permission::EditableRemix?"editable_remix":"baked_only"},
        {"updates_revision",m.updates_revision},{"newer_revision",""},{"tags",m.tags},{"rights_acknowledged",rights_confirmed},
        {"status",visibility=="private"?"published":"pending"},{"reports",Json::array()}};
    browse_metadata(listing,m,cached.preview_path.empty()?fs::path{}:host_path(cached.preview_path));
    auto candidate=db_;candidate["revisions"][revision]=listing;
    if(!commit(std::move(candidate)))return bad(503,"Unable to save listing");
    return {201,listing_view(listing,owner)};
}
Reply Store::list(const std::string& stem,const std::string& layout,const std::string& query,size_t offset,
                  const std::string& creator_filter,const std::string& finish_filter,const std::string& sort,const std::string& token) {
    std::scoped_lock lock(mutex_);
    if(!ready_)return bad(503,"Gallery storage unavailable");
    const std::string finish=lower(finish_filter);
    const std::vector<std::string> finishes={"","classic","solid","metallic","matte","pearl","chrome","rust","custom"};
    if(stem.size()>128 || (!layout.empty()&&!hash(layout)) || query.size()>128 || creator_filter.size()>32 || offset>100000 ||
       std::find(finishes.begin(),finishes.end(),finish)==finishes.end() ||
       (sort!="newest"&&sort!="title"&&sort!="creator"&&sort!="most_liked"))return bad(400,"Invalid search");
    const auto* c=creator(token);const auto viewer=c?(*c)["id"].get<std::string>():std::string{};
    std::vector<const Json*> found;
    const auto q=lower(query),creator_query=lower(creator_filter);
    for(const auto& l:db_["revisions"]) {
        if(l["status"]!="published"||l["visibility"]!="public"||(l.contains("newer_revision")&&!l["newer_revision"].get<std::string>().empty()))continue;
        if((!stem.empty()&&l["car_stem"]!=stem)||(!layout.empty()&&l["layout"]!=layout))continue;
        if(!finish.empty()&&l.value("finish",std::string{})!=finish)continue;
        const auto creator_name=l["creator"].get<std::string>();
        if(!creator_query.empty()&&lower(creator_name).find(creator_query)==std::string::npos)continue;
        auto searchable=l["title"].get<std::string>()+" "+creator_name;
        if(l.contains("tags"))for(const auto& tag:l["tags"])searchable+=" "+tag.get<std::string>();
        if(!q.empty()&&lower(searchable).find(q)==std::string::npos)continue;
        found.push_back(&l);
    }
    std::sort(found.begin(),found.end(),[&](const Json* a,const Json* b){
        if(sort=="title"||sort=="creator"){
            const auto x=lower((*a)[sort].get<std::string>()),y=lower((*b)[sort].get<std::string>());
            if(x!=y)return x<y;
        }
        if(sort=="most_liked"&&likes(*a)!=likes(*b))return likes(*a)>likes(*b);
        const auto x=a->value("created_at",int64_t{}),y=b->value("created_at",int64_t{});
        if(x!=y)return x>y;
        return (*a)["revision"]<(*b)["revision"];
    });
    Json items=Json::array();
    for(size_t i=offset;i<found.size()&&items.size()<48;++i)items.push_back(listing_view(*found[i],viewer));
    return {200,Json{{"items",items},{"total",found.size()},{"offset",offset}}};
}
Reply Store::set_like(const std::string& token,const std::string& revision,bool liked){
    std::scoped_lock lock(mutex_);
    if(!ready_)return bad(503,"Gallery storage unavailable");
    const auto* c=creator(token);if(!c)return bad(401,"Sign in to like a design");
    const auto viewer=(*c)["id"].get<std::string>();
    if(!hash(revision))return bad(400,"Invalid revision");
    auto candidate=db_;auto it=candidate["revisions"].find(revision);
    if(it==candidate["revisions"].end()||(*it)["status"]!="published"||(*it)["visibility"]=="private")return bad(404,"Design unavailable");
    if(!it->contains("liked_by"))(*it)["liked_by"]=Json::array();
    auto& users=(*it)["liked_by"];
    const auto found=std::find(users.begin(),users.end(),viewer);
    if(liked&&found==users.end())users.push_back(viewer);
    else if(!liked&&found!=users.end())users.erase(found);
    else return {200,listing_view(*it,viewer)};
    auto view=listing_view(*it,viewer);
    if(!commit(std::move(candidate)))return bad(503,"Failed to save like");
    return {200,view};
}
Reply Store::own_listings(const std::string& token) {
    std::scoped_lock lock(mutex_);
    const auto* c=creator(token);if(!c)return bad(401,"Creator account required");
    Json items=Json::array();
    for(const auto& listing:db_["revisions"])if(listing["owner"]==(*c)["id"])items.push_back(listing_view(listing,(*c)["id"].get<std::string>()));
    return {200,Json{{"items",items},{"total",items.size()}}};
}
// Friend mailboxes are durable capability-addressed channels derived from
// existing mutually remembered crew secrets. The service stores only a hash of
// the derived capability, and does not send the capability back to clients.
Reply Store::send_friend_offer(const std::string& token,const std::string& channel,const std::string& revision,bool rights_confirmed) {
    std::scoped_lock lock(mutex_);
    const auto* c=creator(token);if(!c)return bad(401,"Creator account required");
    if(!ready_||!hash(channel)||!hash(revision)||!rights_confirmed)return bad(400,"Choose a friend and confirm sharing rights");
    auto listing=db_["revisions"].find(revision);
    if(listing==db_["revisions"].end()||(*listing)["status"]!="published")return bad(404,"Design unavailable");
    const std::string sender=(*c)["id"].get<std::string>();
    if((*listing)["visibility"]=="private"&&(*listing)["owner"]!=sender)return bad(403,"Only the owner can share a private revision");
    const auto mailbox=mods::sha256_hex(channel);
    size_t channel_count=0;
    for(const auto& item:db_["friend_offers"]){
        if(item["channel"]!=mailbox)continue;
        ++channel_count;
        if(item["sender"]==sender&&item["revision"]==revision)return {200,Json{{"status","queued"}}};
    }
    if(channel_count>=64||db_["friend_offers"].size()>=10000)return bad(409,"Friend inbox is full; ask the recipient to review existing offers");
    auto candidate=db_;const auto id=mods::random_hex(16);
    candidate["friend_offers"][id]={{"channel",mailbox},{"sender",sender},{"revision",revision},{"sender_name",(*c)["alias"]}};
    if(!commit(std::move(candidate)))return bad(503,"Unable to save offer");
    return {201,Json{{"status","queued"}}};
}
Reply Store::friend_inbox(const std::string& token,const std::vector<std::string>& channels) {
    std::scoped_lock lock(mutex_);const auto* c=creator(token);if(!c)return bad(401,"Creator account required");
    if(!ready_||channels.size()>12)return bad(400,"Invalid friend inbox request");
    Json items=Json::array();const auto recipient=(*c)["id"].get<std::string>();
    for(size_t index=0;index<channels.size();++index){
        const auto& channel=channels[index];if(!hash(channel))return bad(400,"Invalid friend channel");
        const auto mailbox=mods::sha256_hex(channel);
        for(auto it=db_["friend_offers"].begin();it!=db_["friend_offers"].end();++it){
            const auto& item=it.value();if(item["channel"]!=mailbox||item["sender"]==recipient)continue;
            const auto listing=db_["revisions"].find(item["revision"].get<std::string>());
            if(listing==db_["revisions"].end()||(*listing)["status"]!="published")continue;
            if((*listing)["visibility"]=="private"&&(*listing)["owner"]!=item["sender"])continue;
            items.push_back({{"offer",it.key()},{"channel_index",index},{"sender",item["sender_name"]},{"revision",item["revision"]},
                {"title",(*listing)["title"]},{"car_stem",(*listing)["car_stem"]},{"layout",(*listing)["layout"]},
                {"permission",(*listing)["permission"]},{"byte_size",(*listing)["byte_size"]}});
        }
    }
    return {200,Json{{"items",items}}};
}
Reply Store::dismiss_friend_offer(const std::string& token,const std::string& channel,const std::string& offer) {
    std::scoped_lock lock(mutex_);const auto*c=creator(token);if(!c)return bad(401,"Creator account required");
    if(!hash(channel))return bad(400,"Invalid friend channel");
    auto candidate=db_;auto it=candidate["friend_offers"].find(offer);
    if(it==candidate["friend_offers"].end()||(*it)["channel"]!=mods::sha256_hex(channel)||(*it)["sender"]==(*c)["id"])return bad(404,"Offer unavailable");
    candidate["friend_offers"].erase(it);
    if(!commit(std::move(candidate)))return bad(503,"Unable to update inbox");
    return {200,Json{{"status","dismissed"}}};
}
Reply Store::download_friend_offer(const std::string& token,const std::string& channel,const std::string& offer,fs::path& file) {
    std::scoped_lock lock(mutex_);file.clear();const auto*c=creator(token);if(!c)return bad(401,"Creator account required");
    if(!hash(channel))return bad(400,"Invalid friend channel");
    auto it=db_["friend_offers"].find(offer);
    if(it==db_["friend_offers"].end()||(*it)["channel"]!=mods::sha256_hex(channel)||(*it)["sender"]==(*c)["id"])return bad(404,"Offer unavailable");
    const auto revision=(*it)["revision"].get<std::string>();if(!hash(revision))return bad(404,"Offer unavailable");
    auto listing=db_["revisions"].find(revision);
    if(listing==db_["revisions"].end()||(*listing)["status"]!="published"||((*listing)["visibility"]=="private"&&(*listing)["owner"]!=(*it)["sender"]))return bad(404,"Design unavailable");
    const auto candidate=root_/"livery_share/cache"/(revision+".eodlivery");
    std::error_code ec;if(!fs::is_regular_file(fs::symlink_status(candidate,ec))||ec)return bad(503,"Design asset unavailable");
    file=candidate;return {200,Json{{"revision",revision}}};
}
Reply Store::report(const std::string& token,const std::string& revision,const std::string& reason) {
    std::scoped_lock lock(mutex_);
    const auto* c=creator(token);if(!c)return bad(401,"Sign in to report");
    if(reason!="inappropriate"&&reason!="harassment"&&reason!="attribution"&&reason!="other")return bad(400,"Choose a report reason");
    auto candidate=db_;auto it=candidate["revisions"].find(revision);
    if(it==candidate["revisions"].end()||(*it)["status"]!="published"||(*it)["visibility"]=="private")return bad(404,"Design unavailable");
    for(const auto& report:(*it)["reports"])if(report["creator"]==(*c)["id"])return {200,Json{{"status","received"}}};
    if((*it)["reports"].size()>=10000)return bad(409,"Report limit reached for this design");
    (*it)["reports"].push_back({{"creator",(*c)["id"]},{"reason",reason}});
    if(!commit(std::move(candidate)))return bad(503,"Failed to persist report");
    return {201,Json{{"status","received"}}};
}
Reply Store::unlist(const std::string& token,const std::string& revision) {
    std::scoped_lock lock(mutex_);
    const auto* c=creator(token);if(!c)return bad(401,"Creator account required");
    auto candidate=db_;auto it=candidate["revisions"].find(revision);
    if(it==candidate["revisions"].end()||(*it)["owner"]!=(*c)["id"])return bad(404,"Design unavailable");
    (*it)["visibility"]="private";
    if(!commit(std::move(candidate)))return bad(503,"Failed to update listing");
    return {200,Json{{"status","private"}}};
}
Reply Store::moderate(const std::string& token,const std::string& revision,bool approve) {
    std::scoped_lock lock(mutex_);
    if(admin_hash_.empty()||mods::sha256_hex(token)!=admin_hash_)return bad(403,"Moderator account required");
    auto candidate=db_;auto it=candidate["revisions"].find(revision);
    if(it==candidate["revisions"].end())return bad(404,"Design unavailable");
    (*it)["status"]=approve?"published":"declined";
    const auto predecessor=it->contains("updates_revision")?(*it)["updates_revision"].get<std::string>():std::string{};
    if(!predecessor.empty()&&candidate["revisions"].contains(predecessor)) {
        auto& previous=candidate["revisions"][predecessor];
        if(approve&&(*it)["visibility"]=="public")previous["newer_revision"]=revision;
        if(!approve&&previous.contains("newer_revision")&&previous["newer_revision"]==revision)previous["newer_revision"]="";
    }
    auto view=listing_view(*it);if(!commit(std::move(candidate)))return bad(503,"Failed to persist moderation decision");
    return {200,view};
}
Reply Store::moderation_queue(const std::string& token) {
    std::scoped_lock lock(mutex_);
    if(admin_hash_.empty()||mods::sha256_hex(token)!=admin_hash_)return bad(403,"Moderator account required");
    Json items=Json::array();
    for(const auto& listing:db_["revisions"]){
        if(listing["status"]=="pending"||!listing["reports"].empty())items.push_back(listing);
        if(items.size()>=100)break;
    }
    return {200,Json{{"items",items}}};
}
Reply Store::preview(const std::string& token,const std::string& revision,std::string& png) {
    std::scoped_lock lock(mutex_);png.clear();
    if(!ready_)return bad(503,"Gallery storage unavailable");
    if(!hash(revision))return bad(400,"Invalid revision");
    auto it=db_["revisions"].find(revision);
    if(it==db_["revisions"].end()||(*it)["status"]!="published")return bad(404,"Design unavailable");
    if((*it)["visibility"]=="private") {const auto* c=creator(token);if(!c||(*c)["id"]!=(*it)["owner"])return bad(404,"Design unavailable");}
    const auto digest=it->value("preview_sha256",std::string{});
    const auto size=it->value("preview_size",uint64_t{});
    if(!hash(digest)||size==0||size>kPreviewLimit)return bad(404,"Preview unavailable");
    std::string error;const auto path=root_/"livery_share/cache"/(revision+".preview.png");
    if(!mods::read_small_file(path,png,kPreviewLimit,error)||png.size()!=size||mods::sha256_hex(png)!=digest){
        png.clear();return bad(503,"Preview asset unavailable");
    }
    return {200,Json{{"sha256",digest}}};
}
Reply Store::download(const std::string& token,const std::string& revision,fs::path& file) {
    std::scoped_lock lock(mutex_);file.clear();
    if(!hash(revision))return bad(400,"Invalid revision");
    auto it=db_["revisions"].find(revision);
    if(it==db_["revisions"].end())return bad(404,"Design unavailable");
    if((*it)["status"]!="published")return bad(404,"Design is awaiting review or has been declined");
    if((*it)["visibility"]=="private") {auto* c=creator(token);if(!c||(*c)["id"]!=(*it)["owner"])return bad(404,"Design unavailable");}
    fs::path candidate=root_/"livery_share/cache"/(revision+".eodlivery");
    std::error_code ec;if(!fs::is_regular_file(fs::symlink_status(candidate,ec))||ec)return bad(503,"Design asset unavailable");
    file=std::move(candidate);return {200,Json::object()};
}
} // namespace paint_gallery_service
