#pragma once

#include "native_kit_api.h"

enum NkAssetSearchField {
    NK_ASSET_SEARCH_TEXT,
    NK_ASSET_SEARCH_TAG,
    NK_ASSET_SEARCH_FILE,
    NK_ASSET_SEARCH_PROJECT,
};

struct NkAssetSearchTerm {
    uint8_t field;
    uint8_t excluded;
    const char *value;
};

struct NkAssetSearch;

// The caller supplies case-folded UTF-8 strings. The search owns a copy of its terms.
extern "C" NK_EXPORT NkAssetSearch *nk_asset_search_create(const NkAssetSearchTerm *terms, uint32_t count);

// Returns 1 for a match, 0 for no match, or -1 on failure. Filename patterns test
// the normalized member path, basename, and stem of each supplied source file.
extern "C" NK_EXPORT int nk_asset_search_matches(const NkAssetSearch *search, const char *text,
                                                   const char *category, const char *subtype,
                                                   const char *const *files, uint32_t file_count,
                                                   int project_asset);
extern "C" NK_EXPORT void nk_asset_search_destroy(NkAssetSearch *search);
