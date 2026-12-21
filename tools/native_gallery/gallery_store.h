#pragma once
#include "../../src/paint_library.h"
#include "../editor/third_party/nlohmann/json.hpp"
#include <filesystem>
#include <mutex>
#include <string>
#include <vector>

namespace paint_gallery_service {
using Json = nlohmann::json;
struct Reply { int status = 200; Json body = Json::object(); };
// Single-writer durable metadata store; immutable verified livery packages are
// stored independently by SHA-256. All authorization is evaluated server-side.
class Store {
public:
    explicit Store(std::filesystem::path root, std::string admin_token = {});
    bool ready() const { return ready_; }
    Reply register_creator(const std::string& alias);
    Reply identity(const std::string& token);
    Reply publish(const std::string& token, const std::string& version_hash,
                  const std::filesystem::path& package, const std::string& visibility, bool rights_confirmed);
    Reply list(const std::string& stem, const std::string& layout, const std::string& query, size_t offset,
               const std::string& creator_filter = {}, const std::string& finish_filter = {},
               const std::string& sort = "newest", const std::string& token = {});
    Reply set_like(const std::string& token, const std::string& revision, bool liked);
    Reply own_listings(const std::string& token);
    Reply send_friend_offer(const std::string& token,const std::string& channel,const std::string& revision,bool rights_confirmed);
    Reply friend_inbox(const std::string& token,const std::vector<std::string>& channels);
    Reply dismiss_friend_offer(const std::string& token,const std::string& channel,const std::string& offer);
    Reply download_friend_offer(const std::string& token,const std::string& channel,const std::string& offer,std::filesystem::path& file);
    Reply report(const std::string& token, const std::string& revision, const std::string& reason);
    Reply unlist(const std::string& token, const std::string& revision);
    Reply moderate(const std::string& admin_token, const std::string& revision, bool approved);
    Reply moderation_queue(const std::string& admin_token);
    Reply preview(const std::string& token, const std::string& revision, std::string& png);
    Reply download(const std::string& token, const std::string& revision, std::filesystem::path& file);
private:
    std::filesystem::path root_;
    std::mutex mutex_;
    Json db_;
    std::string admin_hash_;
    bool ready_ = false;
    const Json* creator(const std::string& token) const;
    bool commit(Json candidate);
};
}
