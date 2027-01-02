// layered_vfs.h - Live hot-mountable 5-layer virtual filesystem for Eve of Destruction.
#pragma once

#include <array>
#include <functional>
#include <memory>
#include <cstdint>
#include <shared_mutex>
#include <string>
#include <vector>

namespace eod::vfs {

struct CustomMap;

enum class Layer : uint8_t {
    RetailBase = 0,
    ActiveProfile = 1,
    ServerSession = 2,
    ServerSessionCars = 3,
    EphemeralPie = 4,
};

constexpr size_t kLayerCount = 5;

class LayeredVfs {
  public:
    LayeredVfs() = default;
    ~LayeredVfs() = default;

    LayeredVfs(const LayeredVfs &) = delete;
    LayeredVfs &operator=(const LayeredVfs &) = delete;

    // Live hot-mount (or atomically replace) a host directory at the specified layer.
    // Returns false if root_dir is empty or does not refer to an existing directory.
    bool mount(Layer layer, const std::string &root_dir, const std::string &tag = "",
               std::shared_ptr<const CustomMap> map = {});
    std::shared_ptr<const CustomMap> current_map() const;

    // Live hot-mount (or atomically replace) an ordered stack of host directories at one layer; roots[0] is the
    // highest priority and is searched first. Returns false (and leaves the layer unchanged) if roots is empty
    // or any root is not an existing directory. mount() == mount_stack() with one root plus the CustomMap.
    bool mount_stack(Layer layer, const std::vector<std::string> &roots, const std::string &tag = "");

    // Cleanly unmount a layer (e.g. ServerSession on disconnect, EphemeralPie on PIE stop).
    void unmount(Layer layer);

    // Unmount all layers.
    void clear();

    bool is_mounted(Layer layer) const;
    std::string layer_root(Layer layer) const;  // highest-priority root of the layer
    std::string layer_tag(Layer layer) const;

    // Case-insensitive resolution from EphemeralPie (4) down to RetailBase (0).
    // Rejects path traversal (".."), absolute paths, drive prefixes, and root escapes.
    bool resolve(const std::string &rel_path, std::string &out_host_path) const;

    // Case-insensitive resolution across overlay layers only: EphemeralPie (4) -> ActiveProfile (1).
    bool resolve_overlay_only(const std::string &rel_path, std::string &out_host_path) const;

    // Case-insensitive resolution against RetailBase (0) only.
    bool resolve_retail_base(const std::string &rel_path, std::string &out_host_path) const;

#ifdef EOD_DEV_ASSET_STREAM
    // Dev-only lazy single-file VFS cache hook (compiled out 100% when EOD_DEV_ASSET_STREAM=OFF).
    // Never fetches retail ISOs, never shows password menus, and fails open on missing .PSS/music.
    using DevAssetFetchFn = std::function<bool(const std::string &rel_path, const std::string &dest_host_path)>;
    void set_dev_asset_stream(const std::string &cache_dir, DevAssetFetchFn fetcher);
    void clear_dev_asset_stream();
    static bool is_dev_stream_fail_open_media(const std::string &rel_path);
#endif

  private:
    bool mount_roots(Layer layer, const std::vector<std::string> &roots, const std::string &tag,
                     std::shared_ptr<const CustomMap> map);

    struct MountSlot {
        bool mounted = false;
        std::vector<std::string> roots;            // highest priority first
        std::vector<std::string> canonical_roots;  // parallel to roots
        std::string tag;
        std::shared_ptr<const CustomMap> map;
    };

    bool resolve_range(const std::string &rel_path, int top_layer, int bottom_layer,
                       std::string &out_host_path) const;

    mutable std::shared_mutex mutex_;
    std::array<MountSlot, kLayerCount> layers_{};
#ifdef EOD_DEV_ASSET_STREAM
    std::string dev_stream_cache_dir_;
    DevAssetFetchFn dev_stream_fetcher_;
#endif
};

// Process-wide hot-mountable VFS singleton used by IOP FILEIO and editor/netplay hooks.
LayeredVfs &global_vfs();

}  // namespace eod::vfs
