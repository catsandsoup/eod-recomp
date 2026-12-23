#pragma once

#include "added_car_files.h"
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string_view>

namespace paint_studio {

// Body textures in the retail CAR models are aliases for a selected numeric
// CT.RES livery. Their names survive in the model batch header, even though
// ModelLoad resolves each instance's texture slot through a remap table.
// 0x10000 in the 4SPS group is not sufficient: some body parts omit it and
// some engine detail parts carry it. The bus has two independent body
// atlases and needs a multi-atlas layout before it can use a single canvas.
inline bool is_car_livery_surface(std::string_view texture) {
    static constexpr std::string_view kBodyTextures[] = {
        "algar.tex", "amby.tex", "ariel.tex", "arrow.tex", "bandimer.tex",
        "caravel.tex", "courier.tex", "cruiser.tex", "desio.tex", "digit.tex",
        "dirtcar.tex", "durand.tex", "fillmore.tex", "gisarme.tex", "gizmo.tex",
        "guerrero.tex", "hearse.tex", "jagger.tex", "junker.tex", "limo.tex",
        "marmot.tex", "mira.tex", "muscle.tex", "ocey.tex", "olympia.tex",
        "palo.tex", "pojeep.tex", "police.tex", "pony.tex", "taxi.tex", "vaquero.tex"
    };
    // Retail names are ASCII; avoid allocating in the hot render queue.
    const auto lower = [](char ch) { return ch >= 'A' && ch <= 'Z' ? char(ch + 'a' - 'A') : ch; };
    for (const auto alias : kBodyTextures) {
        if (texture.size() != alias.size()) continue;
        bool matches = true;
        for (std::size_t i = 0; i < alias.size(); ++i)
            matches &= lower(texture[i]) == alias[i];
        if (matches) return true;
    }
    return added_car::is_body_texture(texture);
}

// Rim artwork is group 8 of these shared wheel atlases; the tyre is group 0 of
// the same texture. The order is the Rim* order of PaintPart.
inline constexpr std::string_view kTyreTextures[] = {"comtire.tex", "tire.tex", "mustire.tex", "bustire.tex"};

// The cabin every car shares (seats, doors, carpet, dash) and the driver's own
// view of it; the hearse and the bus have one each. Interior* order of PaintPart.
inline constexpr std::string_view kInteriorTextures[] = {"all_intr.tex", "interior.tex", "bintr.tex", "dash.tex", "dpanel.tex"};

enum class PaintPart : uint8_t { None, Body, FrontBumper, RearBumper, Rim0, Rim1, Rim2, Rim3,
                                 Interior0, Interior1, Interior2, Interior3, Interior4, Count };
// Rims and cabins are lit without the body gloss pass.
constexpr bool is_unglossed(PaintPart part) { return part >= PaintPart::Rim0; }
constexpr bool same_texture(std::string_view name, std::string_view lower) {
    if (name.size() != lower.size()) return false;
    for (std::size_t i = 0; i < lower.size(); ++i)
        if ((name[i] >= 'A' && name[i] <= 'Z' ? char(name[i] + 'a' - 'A') : name[i]) != lower[i]) return false;
    return true;
}

inline bool is_car_livery_batch(const char* batch, std::size_t bytes) {
    // 4SPS records store the original fixed-width texture alias at +8.
    // ModelLoad's per-instance slot remap does not overwrite these bytes.
    if (!batch || bytes < 24 || std::string_view(batch, 4) != "4SPS") return false;
    // Retail groups are stored little endian at +24. Keep the stock
    // material (including its original gloss) on trim sharing the body atlas:
    // 12/13 front and rear bumper, 20/21 underside. The nose (1), tail (10)
    // and window frames (17) are body-coloured panels and take paint.
    if (bytes >= 28) {
        const unsigned group=static_cast<unsigned char>(batch[24]) |
            (static_cast<unsigned char>(batch[25])<<8);
        switch(group) {
            case 12: case 13: case 20: case 21: return false;
        }
    }
    const std::string_view name(batch + 8, 16);
    return is_car_livery_surface(name.substr(0, name.find('\0')));
}

// Which separately painted part of a car a 4SPS batch draws. Bumpers and rims
// have textures of their own because front and rear bumpers share texels on
// many cars, and the wheel atlases are shared by every car.
inline PaintPart classify_paint_batch(const char* batch, std::size_t bytes) {
    if (is_car_livery_batch(batch, bytes)) return PaintPart::Body;
    if (!batch || bytes < 28 || std::string_view(batch, 4) != "4SPS") return PaintPart::None;
    const unsigned group=static_cast<unsigned char>(batch[24]) |
        (static_cast<unsigned char>(batch[25])<<8);
    std::string_view name(batch + 8, 16);
    name = name.substr(0, name.find('\0'));
    for (std::size_t n = 0; n < std::size(kInteriorTextures); ++n)
        if (same_texture(name, kInteriorTextures[n])) return static_cast<PaintPart>(static_cast<unsigned>(PaintPart::Interior0) + n);
    if (group != 8 && group != 12 && group != 13) return PaintPart::None;
    if (group != 8) return !is_car_livery_surface(name) ? PaintPart::None :
        group == 12 ? PaintPart::FrontBumper : PaintPart::RearBumper;
    for (std::size_t n = 0; n < 4; ++n)
        if (same_texture(name, kTyreTextures[n])) return static_cast<PaintPart>(static_cast<unsigned>(PaintPart::Rim0) + n);
    return PaintPart::None;
}

} // namespace paint_studio
