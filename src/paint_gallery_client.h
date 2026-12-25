#pragma once
#include "paint_library.h"
#include <memory>
#include <string>
#include <vector>

namespace paint_gallery {
// One JSON POST over the gallery's transport (certificates checked, no redirects) for other parts of the game:
// src/crash_report_upload.cpp. code 0: no answer, see error.
struct Reply { long code = 0; std::string body, error; };
Reply post_json(const std::string& endpoint, const std::string& path, const std::string& api_key, const std::string& json, size_t limit, long timeout_seconds);
enum class State { Offline, Idle, Busy, Ready, Error };
struct Listing {
    std::string revision, title, creator, car_stem, layout, permission, visibility, status, parent_revision;
    uint32_t version = 0;
    std::string newer_revision;
    std::string updates_revision;
    std::string finish;
    uint64_t byte_size = 0, likes = 0;
    bool liked = false;
    std::string preview_path, preview_sha256;
    uint64_t preview_size = 0;
    float roughness = 0.5f, metallic = 0.f, clearcoat = 0.f;
    uint8_t paint_effect = 0;
    bool pbr = false;
};
struct FriendOffer {
    std::string id,channel,sender,revision,title,car_stem,layout,permission;
    uint64_t byte_size=0;
};
class Client {
public:
    static Client& instance();
    ~Client();
    void configure_from_environment(const std::string& user_data_root);
    bool configured() const;
    bool connected() const;
    State state() const;
    // -1 for a non-upload operation, 0–1 for an active publication.
    float upload_progress() const;
    const std::string& creator() const;
    const std::string& error() const;
    const std::string& message() const;
    const std::vector<Listing>& listings() const;
    const paint_library::SharedRevision& downloaded() const;
    void poll();
    bool search(const std::string& stem, const std::string& layout, const std::string& query,
                const std::string& creator_filter = {}, const std::string& finish_filter = {},
                const std::string& sort = "newest");
    size_t total() const;
    bool can_search_more() const;
    bool search_more();
    bool set_like(const std::string& revision, bool liked);
    bool search_own();
    const std::vector<FriendOffer>& friend_offers() const;
    bool send_friend_offer(const std::string& channel,const std::string& revision,bool rights_confirmed);
    bool refresh_friend_offers(const std::vector<std::string>& channels);
    bool dismiss_friend_offer(const FriendOffer& offer);
    bool download_friend_offer(const FriendOffer& offer);
    bool register_creator(const std::string& alias);
    bool publish(const std::string& package, const std::string& revision, const std::string& visibility, bool rights_confirmed = true);
    bool download(const std::string& revision);
    bool report(const std::string& revision, const std::string& reason);
    bool unlist(const std::string& revision);
private:
    Client();
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
} // namespace paint_gallery
