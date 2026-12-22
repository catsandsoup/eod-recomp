#pragma once
#include "render/cooked_interior.h"
#include "cooker/retail_formats.h"
#include "core/host_file.h"
#include <algorithm>
#include <bit>
#include <cmath>

namespace native_garage {
inline native::Interior decode_paint_room(const std::filesystem::path& root) {
    using namespace eod::cooker;
    Archive archive;
    DecodedModel model;
    std::string error;
    if (!archive.open(root/"DATA"/"RES"/"PAINTKIT.RES", error)) return {};
    const auto *entry = archive.find("paint.mod");
    if (!entry || !decode_model_file(archive.member_ptr(*entry),entry->size,model,error)) return {};
    native::Interior room;
    Archive ui;
    if (!ui.open(root/"DATA"/"RES"/"UI3D.RES",error)) return {};
    DecodedPart contact;
    contact.texture="shopshad.tex";
    for (int i=0; i<4; ++i) {
        MeshVertex v{};
        v.pos[0]=(i&1)?1.32f:-1.32f;
        v.pos[1]=-.32f;
        v.pos[2]=(i&2)?2.65f:-2.65f;
        v.normal[1]=1;
        v.uv[0]=float(i&1); v.uv[1]=float(i>>1);
        contact.vertices.push_back(v);
    }
    contact.indices={0,2,1,1,2,3};
    model.parts.push_back(std::move(contact));
    for (const auto& part : model.parts) {
        if (part.indices.empty()) continue;
        const bool shadow=part.texture=="shopshad.tex";
        const auto& source=shadow?ui:archive;
        const auto *member=source.find(part.texture);
        DecodedTexture image;
        if (!member || !decode_texture(source.member_ptr(*member),member->size,image,error) ||
            !image.width || !image.height || image.rgba.size()!=size_t(image.width)*image.height*4) return {};
        eod::assets::TextureDesc texture{};
        texture.width=image.width;
        texture.height=image.height;
        texture.mip_levels=1;
        texture.texel_offset=room.texels.size();
        texture.texel_bytes=image.rgba.size();
        texture.alpha=(shadow||part.texture.starts_with("ps-shad")) ? eod::assets::AlphaKind::Blend : image.alpha_kind=="opaque"?eod::assets::AlphaKind::Opaque:eod::assets::AlphaKind::Cutout;
        const auto *bytes=reinterpret_cast<const std::byte*>(image.rgba.data());
        room.texels.insert(room.texels.end(),bytes,bytes+image.rgba.size());
        for (auto index:part.indices) if (index>=part.vertices.size()) return {};
        room.parts.push_back({uint32_t(room.indices.size()),uint32_t(part.indices.size()),
            uint32_t(room.vertices.size()),uint32_t(part.vertices.size()),uint32_t(room.textures.size()),0});
        room.textures.push_back(texture);
        room.indices.insert(room.indices.end(),part.indices.begin(),part.indices.end());
        for (const auto& v:part.vertices) {
            eod::assets::Vertex vertex{};
            std::copy_n(v.pos,3,vertex.p);
            std::copy_n(v.uv,2,vertex.uv);
            std::copy_n(v.color,4,vertex.c);
            for (int i=0;i<3;++i) vertex.n[i]=int8_t(std::clamp(std::round(v.normal[i]*127.f),-127.f,127.f));
            vertex.n[3]=1;
            room.vertices.push_back(vertex);
        }
    }
    return room;
}
inline native::InteriorPlacement paint_room(const std::string& root,const float *pose) {
    static const auto room=decode_paint_room(host_path(root));
    if (room.parts.empty()) return {};
    native::InteriorPlacement placement{&room};
    for (int i=0;i<4;++i) std::copy_n(pose+i*3,3,placement.matrix+i*4);
    // The live chassis already includes suspension height. The extra
    // showroom stand offset would bury the wheels in the concrete.
    placement.matrix[15]=1.f;
    return placement;
}
}
