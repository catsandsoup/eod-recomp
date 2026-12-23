#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace paint_library {

struct DesignSummary {
    std::string car_stem;
    std::string design_id;
    std::string title;
    std::string preview_path;
    std::string creator;
    std::string revision;
    bool baked_only = false;
};

// Original local documents and verified imported designs. Drafts are recovered
// through the editor, rather than presented as applied/published designs.
std::vector<DesignSummary> list_local(const std::string& user_data_root,
                                      const std::string& compatible_stem = {});

enum class Permission { BakedOnly, EditableRemix };
struct ShareMetadata {
    std::string title;
    std::string creator;
    std::string car_stem;
    std::string design_id;
    std::string vehicle_layout;
    std::string parent_revision;
    uint32_t version = 1;
    Permission permission = Permission::BakedOnly;
    bool pbr = false;
    float roughness = 0.5f;
    float metallic = 0.0f;
    float clearcoat = 0.0f;
    std::string updates_revision; // optional previous publication by the same creator
    uint8_t paint_effect = 0; // 0 standard, 1 metallic flakes, 2 pearlescent
    std::vector<std::string> tags;
    std::string part_coats; // design.json "part_coats" object, empty when bumpers and rims are factory
};
struct SharedRevision {
    ShareMetadata metadata;
    std::string revision; // SHA-256 of immutable package bytes
    std::string package_path;
    std::string preview_path; // verified package UV thumbnail, if available
};

// Export a verified immutable revision from an already durable editor document.
// The baked-only package contains no editable source, layer images or metadata
// that could reconstruct the source. This operation does not publish online.
bool export_revision(const std::string& user_data_root, const ShareMetadata& metadata,
                     const std::string& destination, SharedRevision& result, std::string& error);

// Validate and cache a shared revision under its content hash. A repeated import
// is idempotent, and a failed import never overwrites a previous valid revision.
bool cache_revision(const std::string& user_data_root, const std::string& package_path,
                    const std::string& expected_revision, SharedRevision& result, std::string& error);
// A local user-selected package can be verified without requiring a separately
// supplied digest. Remote downloads must use cache_revision's expected hash.
bool cache_local_revision(const std::string& user_data_root, const std::string& package_path,
                          SharedRevision& result, std::string& error);
bool inspect_revision(const std::string& package_path, const std::string& expected_revision,
                      SharedRevision& result, std::string& error);
std::vector<SharedRevision> list_cached(const std::string& user_data_root,
                                        const std::string& compatible_stem = {});

// Install an editable copy only when the source permits remixing. For baked-only
// revisions, this creates a private flattened document and records its origin.
// This operation never changes the active vehicle binding.
bool import_revision(const std::string& user_data_root, const SharedRevision& revision,
                     const std::string& compatible_stem, const std::string& vehicle_layout,
                     DesignSummary& result, std::string& error);

} // namespace paint_library
