#include "asset_search.h"

#include <algorithm>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

std::u32string codepoints(std::string_view text) {
    std::u32string output;
    output.reserve(text.size());
    for (size_t i = 0; i < text.size();) {
        const auto first = static_cast<unsigned char>(text[i++]);
        if (first < 0x80) {
            output.push_back(first);
            continue;
        }
        const int remaining = first < 0xe0 ? 1 : first < 0xf0 ? 2 : 3;
        char32_t value = first & (0x7f >> (remaining + 1));
        int consumed = 0;
        while (consumed < remaining && i < text.size()) {
            const auto next = static_cast<unsigned char>(text[i]);
            if ((next & 0xc0) != 0x80)
                break;
            value = (value << 6) | (next & 0x3f);
            ++consumed;
            ++i;
        }
        output.push_back(consumed == remaining ? value : U'\ufffd');
    }
    return output;
}

enum class GlobType { Literal, Any, Star, Class };

struct GlobToken {
    GlobType type;
    char32_t literal = 0;
    bool inverted = false;
    std::vector<std::pair<char32_t, char32_t>> ranges{};

    bool matches(char32_t point) const {
        if (type == GlobType::Any)
            return true;
        if (type == GlobType::Literal)
            return point == literal;
        const auto contains = [point](const auto &range) {
            return range.first <= point && point <= range.second;
        };
        return std::any_of(ranges.begin(), ranges.end(), contains) != inverted;
    }
};

GlobToken make_class(std::u32string_view members) {
    GlobToken token{GlobType::Class};
    token.inverted = !members.empty() && members.front() == U'!';
    if (token.inverted)
        members.remove_prefix(1);

    // Split only hyphens that introduce ranges. Leading or trailing hyphens
    // are literal, and a descending range contributes neither endpoint.
    std::vector<std::u32string> chunks;
    for (size_t start = 0, next = 1;;) {
        const size_t dash = members.find(U'-', next);
        if (dash == std::u32string_view::npos || dash + 1 == members.size()) {
            chunks.emplace_back(members.substr(start));
            break;
        }
        chunks.emplace_back(members.substr(start, dash - start));
        start = dash + 1;
        next = dash + 3;
    }
    for (size_t i = chunks.size() - 1; i > 0; --i) {
        auto &left = chunks[i - 1];
        auto &right = chunks[i];
        if (left.back() > right.front()) {
            left.pop_back();
            left.append(right, 1, std::u32string::npos);
            chunks.erase(chunks.begin() + i);
        }
    }
    for (size_t i = 0; i < chunks.size(); ++i) {
        for (char32_t point : chunks[i])
            token.ranges.emplace_back(point, point);
        if (i + 1 < chunks.size())
            token.ranges.emplace_back(chunks[i].back(), chunks[i + 1].front());
    }
    return token;
}

std::vector<GlobToken> compile_glob(std::string_view value) {
    const auto pattern = codepoints(value);
    std::vector<GlobToken> tokens;
    for (size_t i = 0; i < pattern.size(); ++i) {
        const auto point = pattern[i];
        if (point == U'*') {
            if (tokens.empty() || tokens.back().type != GlobType::Star)
                tokens.push_back({GlobType::Star});
        } else if (point == U'?') {
            tokens.push_back({GlobType::Any});
        } else if (point == U'[') {
            auto end = i + 1;
            if (end < pattern.size() && pattern[end] == U'!')
                ++end;
            if (end < pattern.size() && pattern[end] == U']')
                ++end;
            end = pattern.find(U']', end);
            if (end == std::u32string::npos) {
                tokens.push_back({GlobType::Literal, point});
            } else {
                tokens.push_back(make_class(std::u32string_view(pattern).substr(i + 1, end - i - 1)));
                i = end;
            }
        } else {
            tokens.push_back({GlobType::Literal, point});
        }
    }
    return tokens;
}

bool glob_matches(const std::vector<GlobToken> &pattern, std::u32string_view text) {
    size_t point = 0;
    size_t token = 0;
    size_t star = pattern.size();
    size_t star_end = 0;
    while (point < text.size()) {
        if (token < pattern.size() && pattern[token].type == GlobType::Star) {
            star = token++;
            star_end = point;
        } else if (token < pattern.size() && pattern[token].matches(text[point])) {
            ++token;
            ++point;
        } else if (star != pattern.size()) {
            token = star + 1;
            point = ++star_end;
        } else {
            return false;
        }
    }
    while (token < pattern.size() && pattern[token].type == GlobType::Star)
        ++token;
    return token == pattern.size();
}

bool file_matches(const std::vector<GlobToken> &pattern, const char *source) {
    if (!source || !*source)
        return false;
    auto path = codepoints(source);
    std::replace(path.begin(), path.end(), U'\\', U'/');
    const std::u32string_view full(path);
    const auto slash = full.rfind(U'/');
    const auto base = slash == std::u32string_view::npos ? full : full.substr(slash + 1);
    const auto stem = base.substr(0, base.rfind(U'.'));
    return glob_matches(pattern, full) || glob_matches(pattern, base) || glob_matches(pattern, stem);
}

struct SearchTerm {
    uint8_t field;
    bool excluded;
    std::string value;
    std::vector<GlobToken> glob;
};

} // namespace

struct NkAssetSearch {
    std::vector<SearchTerm> terms;
};

NkAssetSearch *nk_asset_search_create(const NkAssetSearchTerm *terms, uint32_t count) {
    if (count && !terms)
        return nullptr;
    try {
        auto search = std::make_unique<NkAssetSearch>();
        search->terms.reserve(count);
        for (uint32_t i = 0; i < count; ++i) {
            if (!terms[i].value || terms[i].field > NK_ASSET_SEARCH_PROJECT)
                return nullptr;
            SearchTerm term{terms[i].field, terms[i].excluded != 0, terms[i].value, {}};
            if (term.field == NK_ASSET_SEARCH_FILE)
                term.glob = compile_glob(term.value);
            search->terms.push_back(std::move(term));
        }
        return search.release();
    } catch (...) {
        return nullptr;
    }
}

int nk_asset_search_matches(const NkAssetSearch *search, const char *text,
                            const char *category, const char *subtype, const char *const *files,
                            uint32_t file_count, int project_asset) {
    if (!search || !text || !category || !subtype || (file_count && !files))
        return -1;
    try {
        for (const auto &term : search->terms) {
            bool matches = false;
            switch (term.field) {
            case NK_ASSET_SEARCH_TEXT:
                matches = std::string_view(text).find(term.value) != std::string_view::npos;
                break;
            case NK_ASSET_SEARCH_TAG:
                matches = term.value == category || term.value == subtype;
                break;
            case NK_ASSET_SEARCH_FILE:
                for (uint32_t i = 0; i < file_count && !matches; ++i)
                    matches = file_matches(term.glob, files[i]);
                break;
            case NK_ASSET_SEARCH_PROJECT:
                matches = project_asset != 0;
                break;
            }
            if (matches == term.excluded)
                return 0;
        }
        return 1;
    } catch (...) {
        return -1;
    }
}

void nk_asset_search_destroy(NkAssetSearch *search) {
    delete search;
}
