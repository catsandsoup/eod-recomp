#pragma once

#include <cstddef>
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
    return false;
}

inline bool is_car_livery_batch(const char* batch, std::size_t bytes) {
    // 4SPS records store the original fixed-width texture alias at +8.
    // ModelLoad's per-instance slot remap does not overwrite these bytes.
    if (!batch || bytes < 24 || std::string_view(batch, 4) != "4SPS") return false;
    // Retail groups are stored little endian at +24. Keep the stock
    // material (including its original gloss) on trim sharing the body atlas.
    if (bytes >= 28) {
        const unsigned group=static_cast<unsigned char>(batch[24]) |
            (static_cast<unsigned char>(batch[25])<<8);
        switch(group) {
            case 1: case 10: case 12: case 13: case 17: case 20: case 21: return false;
        }
    }
    const std::string_view name(batch + 8, 16);
    return is_car_livery_surface(name.substr(0, name.find('\0')));
}

} // namespace paint_studio
