// tests/remaster_engine_test.cpp
// Unit tests for the zero-VU/GS Halo 2 Anniversary Remaster engine:
//   - Decompiled EE SceneEnvironment extraction (0x4CD2E8, 0x3DBB3C, 0x3DBB38, 0x3DBB40,
//     0x4CD478, 0x3DC064, 0x4D8B80, 0x4D8B84..8C, 0x3DBF68 + 0x3DBB48)
//   - World Editor editor_environment::Override layering (confirming shadows stay ENABLED!)
//   - EE SceneCamera extraction (0x3E57A8 / 0x3E57CC / 0x4D7C10..2C)
//   - Smooth normal welding & tangent generation
//   - Halo 2 Anniversary AssetRegistry HD .obj injection & retail fallback
//   - 3-Cascade CSM math & Khronos PBR Neutral tone mapper
#include "remaster/asset_registry.h"
#include "remaster/graf_loader.h"
#include "remaster/remaster_renderer.h"
#include "remaster/scene_bridge.h"
#include "render/editor_environment.h"

#undef NDEBUG  // the checks are asserts; a release build would drop them
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <vector>

// Provide g_ram symbol for standalone test linking against scene_bridge.cpp
uint8_t g_ram[32 * 1024 * 1024] = {};

namespace remaster {
uint32_t resolve_entity_alpha_mode(const PbrMaterial &mat,
                                   bool is_vehicle,
                                   bool tex_has_alpha_cutout,
                                   bool tex_has_alpha_blend,
                                   bool tex_has_alpha_additive);
struct CameraObstacleAabb {
    float min_xyz[3] = {0.0f, 0.0f, 0.0f};
    float max_xyz[3] = {0.0f, 0.0f, 0.0f};
};
bool clamp_chase_camera_outside_aabbs(const float target_pos[3],
                                      float cam_pos[3],
                                      const CameraObstacleAabb *boxes,
                                      size_t box_count,
                                      float margin);
struct MinimapBlipProjection {
    float dir_x = 0.0f;
    float dir_z = 1.0f;
    float heading_rad = 0.0f;
    float map_x = 0.0f;
    float map_z = 0.0f;
    bool used_fallback = false;
};
MinimapBlipProjection project_minimap_blip_xz(const float vehicle_pos[3],
                                              const float forward[3],
                                              const float up[3],
                                              const float ref_pos[3],
                                              float map_radius);
} // namespace remaster

namespace {

void wr_u32(std::vector<uint8_t> &ram, uint32_t addr, uint32_t v) {
    std::memcpy(ram.data() + addr, &v, 4);
}
void wr_f32(std::vector<uint8_t> &ram, uint32_t addr, float v) {
    std::memcpy(ram.data() + addr, &v, 4);
}

bool near_f(float a, float b, float eps = 1e-3f) {
    return std::fabs(a - b) <= eps;
}

void test_ee_environment_extraction() {
    std::vector<uint8_t> ram(6 * 1024 * 1024, 0);

    // Populate decompiled EE globals (day track: 0x4CD2E8 stores DOWNWARD light-travel ray with +Y up)
    wr_f32(ram, remaster::ee_addr::kSunDir + 0, -0.3f);
    wr_f32(ram, remaster::ee_addr::kSunDir + 4, -0.8f); // light travels downward (-Y)
    wr_f32(ram, remaster::ee_addr::kSunDir + 8,  0.5f);
    wr_u32(ram, remaster::ee_addr::kSunColor, 0x00FDFEE7u);
    wr_f32(ram, remaster::ee_addr::kSunIntensity, 0.9f);
    wr_u32(ram, remaster::ee_addr::kSunIsDay, 1u);
    wr_u32(ram, remaster::ee_addr::kAmbientColor, 0xFF909090u);
    wr_u32(ram, remaster::ee_addr::kShadowAlpha, 0x80u);
    wr_u32(ram, remaster::ee_addr::kFogColor, 0x00EBC9C9u); // BBGGRR
    wr_f32(ram, remaster::ee_addr::kFogRange + 0, 120.0f);
    wr_f32(ram, remaster::ee_addr::kFogRange + 4, 800.0f);
    wr_f32(ram, remaster::ee_addr::kFogRange + 8, 0.45f);

    const auto env = remaster::extract_environment_from_ram(ram.data(), (uint32_t)ram.size(), nullptr);
    assert(env.is_day);
    assert(!env.editor_override_active);
    assert(env.sun_dir[1] > 0.5f); // unit vector TOWARD sun (+Y is UP)
    assert(near_f(env.shadow_strength, 1.0f));
    assert(near_f(env.fog_start, 120.0f));
    assert(near_f(env.fog_end, 800.0f));
    assert(near_f(env.fog_density, 0.45f));
    // Neutral daylight hemisphere fill: no blue shadow cast (B/R ratio <= 1.22)
    assert(env.ambient_sky[0] > 0.35f && env.ambient_sky[2] / env.ambient_sky[0] < 1.22f);
    assert(env.ambient_ground[0] > env.ambient_ground[2]); // neutral warm-earth ground bounce

    // Apply World Editor override and verify shadows stay ENABLED (shadow_strength == 1.0f)
    editor_environment::Override ov{};
    ov.track = "ANOKA";
    ov.sun_dir = {0.4f, 0.8f, -0.4f};
    ov.sun_color = {1.0f, 0.9f, 0.7f};
    ov.fog_color = {0.5f, 0.6f, 0.8f};
    ov.ambient_intensity = 0.75f;
    ov.fog_start = 200.0f;
    ov.fog_end = 1200.0f;
    ov.fog_density = 0.25f;

    const auto env_ov = remaster::extract_environment_from_ram(ram.data(), (uint32_t)ram.size(), &ov);
    assert(env_ov.editor_override_active);
    assert(near_f(env_ov.shadow_strength, 1.0f));
    assert(near_f(env_ov.ambient_intensity, 0.75f));
    assert(near_f(env_ov.fog_start, 200.0f));

    // Verify FlareSource stadium floodlight extraction (pos at +0x04, +0x08, +0x0C; +Y is UP)
    wr_u32(ram, remaster::ee_addr::kFlareCount, 2u);
    wr_f32(ram, remaster::ee_addr::kFlareArray + 0x04, 10.0f);
    wr_f32(ram, remaster::ee_addr::kFlareArray + 0x08, 20.0f);
    wr_f32(ram, remaster::ee_addr::kFlareArray + 0x0C, 15.0f);
    wr_f32(ram, remaster::ee_addr::kFlareArray + 0x2C + 0x04, -10.0f);
    wr_f32(ram, remaster::ee_addr::kFlareArray + 0x2C + 0x08, 20.0f);
    wr_f32(ram, remaster::ee_addr::kFlareArray + 0x2C + 0x0C, -15.0f);
    std::vector<remaster::DynamicLight> lights;
    remaster::extract_flare_lights_from_ram(ram.data(), (uint32_t)ram.size(), false, lights);
    assert(lights.size() == 2);
    assert(lights[0].dir[1] < 0.0f); // aimed downward (-Y) toward track
    assert(lights[0].radius >= 150.0f);
    assert(lights[0].spot_cos < 0.0f && lights[0].spot_cos > -0.5f); // wide hemispherical downward spread
    assert(lights[0].color[2] >= lights[0].color[0]); // cool-neutral metal halide white (zero orange cast)

    // Verify night ambient & direct session event mask (0x495BE0 + 0x3C = 0x495C1C, struct directly)
    wr_u32(ram, remaster::ee_addr::kSunIsDay, 0u);
    const auto night_env = remaster::extract_environment_from_ram(ram.data(), (uint32_t)ram.size(), nullptr);
    assert(!night_env.is_day);
    assert(night_env.ambient_intensity >= 0.8f);
    assert(night_env.sun_intensity >= 0.7f);
    assert(night_env.sun_color[2] >= night_env.sun_color[0]);
}

void test_smooth_normals_and_csm_and_tonemap() {
    // Two triangles sharing an edge with duplicated vertices (simulating PS2 strip seam)
    std::vector<remaster::PbrVertex> verts(6);
    verts[0].pos[0] = 0; verts[0].pos[1] = 0; verts[0].pos[2] = 0; verts[0].uv[0] = 0; verts[0].uv[1] = 0;
    verts[1].pos[0] = 1; verts[1].pos[1] = 0; verts[1].pos[2] = 0; verts[1].uv[0] = 1; verts[1].uv[1] = 0;
    verts[2].pos[0] = 0; verts[2].pos[1] = 0; verts[2].pos[2] = 1; verts[2].uv[0] = 0; verts[2].uv[1] = 1;
    verts[3].pos[0] = 1; verts[3].pos[1] = 0; verts[3].pos[2] = 0; verts[3].uv[0] = 1; verts[3].uv[1] = 0;
    verts[4].pos[0] = 1; verts[4].pos[1] = 0.5f; verts[4].pos[2] = 1; verts[4].uv[0] = 1; verts[4].uv[1] = 1;
    verts[5].pos[0] = 0; verts[5].pos[1] = 0; verts[5].pos[2] = 1; verts[5].uv[0] = 0; verts[5].uv[1] = 1;
    std::vector<uint32_t> idx = {0, 1, 2, 3, 4, 5};
    remaster::compute_smooth_normals_and_tangents(verts, idx);
    // Coincident vertices 1 and 3 must receive the exact same welded smooth normal
    for (int k = 0; k < 3; ++k) assert(near_f(verts[1].normal[k], verts[3].normal[k], 1e-4f));

    // PBR material ranges: demolition derby paint must be 0.60..0.85, dirt 0.85..0.95, glass/chrome 0.05..0.20
    const auto paint = remaster::classify_pbr_material("car_body_paint", false, true);
    assert(paint.roughness >= 0.60f && paint.roughness <= 0.85f);
    const auto dirt = remaster::classify_pbr_material("an-grs02_dirt", false, false);
    assert(dirt.roughness >= 0.88f && dirt.roughness <= 0.95f && dirt.metallic == 0.0f);
    // Unmatched static world textures (even with 'detail' or 'car' substrings) MUST stay strictly matte (0.92)
    const auto world_unmatched = remaster::classify_pbr_material("an_infield_detail_car", false, false);
    assert(world_unmatched.roughness >= 0.88f && world_unmatched.metallic == 0.0f);
    // Static spotlight cones / bridge glow lights must classify as additive
    const auto beam_cone = remaster::classify_pbr_material("an-lite_cone", false, false);
    assert(beam_cone.alpha_additive);
    const auto chrome = remaster::classify_pbr_material("chrome_bumper", false, true);
    assert(chrome.roughness >= 0.05f && chrome.roughness <= 0.20f);

    // 3-Cascade CSM math (maximum quality covers >= 500m horizon with zero widescreen edge cutoff)
    remaster::SceneCamera cam{};
    cam.pos[0] = 10.0f; cam.pos[1] = -4.0f; cam.pos[2] = 20.0f;
    remaster::SceneEnvironment env{};
    const auto csm = remaster::compute_csm_cascades(cam, env, 2048, true);
    assert(csm.splits[0] < csm.splits[1] && csm.splits[1] < csm.splits[2]);
    assert(csm.splits[2] >= 500.0f);
    for (int c = 0; c < 3; ++c) {
        assert(std::isfinite(csm.view_proj[c][0]));
        assert(near_f(csm.view_proj[c][15], 1.0f));
    }

    // Khronos PBR Neutral tone mapper: preserves midtones, compresses HDR highlights smoothly into [0..1]
    const auto mid = remaster::khronos_pbr_neutral_cpu(0.3f, 0.3f, 0.3f);
    assert(mid[0] > 0.2f && mid[0] < 0.35f);
    const auto bright = remaster::khronos_pbr_neutral_cpu(8.0f, 4.0f, 1.0f);
    assert(bright[0] > 0.85f && bright[0] < 1.0f);
    assert(bright[0] >= bright[1] && bright[1] >= bright[2]);

    // Reversed-Z camera projection: near_z -> 1.0, far_z -> 0.0 for high D32_FLOAT precision
    remaster::SceneCamera rcam{};
    rcam.near_z = 0.35f;
    rcam.far_z = 9200.0f;
    remaster::rebuild_camera_projection(rcam, 1280, 720);
    const float z_near_ndc = (rcam.proj[10] * rcam.near_z + rcam.proj[11]) / rcam.near_z;
    const float z_far_ndc  = (rcam.proj[10] * rcam.far_z  + rcam.proj[11]) / rcam.far_z;
    assert(near_f(z_near_ndc, 1.0f, 1e-5f));
    assert(near_f(z_far_ndc, 0.0f, 1e-5f));
}

void test_asset_registry_injection() {
    auto &reg = remaster::AssetRegistry::instance();
    reg.clear();
    const std::string tmp_root = (std::filesystem::temp_directory_path() / "eod_remaster_test_assets").string();
    std::filesystem::create_directories(tmp_root + "/car/derby");
    {
        std::ofstream obj(tmp_root + "/car/derby/hood.obj");
        obj << "v 0 0 0\nv 2 0 0\nv 0 0 2\nf 1 2 3\n";
    }
    reg.set_remaster_root(tmp_root);

    remaster::CpuMeshData retail_dummy{};
    retail_dummy.asset_id = "car/derby/hood";
    retail_dummy.texture_id = "tex/derby_paint";
    const uint32_t h = reg.register_mesh("car/derby/hood", retail_dummy);
    auto loaded = reg.get_mesh(h);
    assert(loaded != nullptr);
    assert(loaded->vertices.size() == 3); // Loaded from HD .obj override!
    assert(loaded->indices.size() == 3);
    assert(near_f(loaded->vertices[1].pos[0], 2.0f));

    // Verify authored material_table.inc is loaded directly into AssetRegistry (3,000+ entries)
    assert(remaster::AssetRegistry::material_table_entry_count() >= 3000u);

    // Fallback test when no HD file exists
    auto tex = reg.resolve_texture("tex/an-road1");
    assert(tex != nullptr && !tex->has_hd_override && !tex->albedo.pixels.empty());
    reg.clear();
}

void test_fake_shadow_and_driver_bone_skinning() {
    // Bug A: Legacy fake-shadow decal textures must be flagged is_fake_shadow=true
    // so Remaster suppresses them in favor of real-time 3-cascade CSM shadows.
    for (const char *shad_name : {"carshad.tex", "shopshad.tex", "tr-shad.tex",
                                  "st-shad.tex", "sh-shad.tex", "shadow.tex"}) {
        const auto m_world = remaster::classify_pbr_material(shad_name, false, false);
        const auto m_veh = remaster::classify_pbr_material(shad_name, false, true);
        assert(m_world.is_fake_shadow);
        assert(m_veh.is_fake_shadow);
    }
    for (const char *real_name : {"Algar.tex", "Chassis.tex", "an-road1.tex", "Drvr_anm.tex"}) {
        assert(!remaster::classify_pbr_material(real_name, false, false).is_fake_shadow);
        assert(!remaster::classify_pbr_material(real_name, false, true).is_fake_shadow);
    }

    // Bug B: Verify 4SPS reverse-order @150 skinning (TOP + 149 + n - k) and
    // float-biased weight decoding (sk[2] - 32768.0f) + bone matrix math match
    // PS2 VU1 skin_vertices() 1:1.
    std::vector<uint8_t> ram(0x4000, 0);
    auto push_u32 = [&](uint32_t &c, uint32_t v) { wr_u32(ram, c, v); c += 4; };
    auto push_f32 = [&](uint32_t &c, float v) { wr_f32(ram, c, v); c += 4; };

    const uint32_t model_addr = 0x100;
    const uint32_t part_tbl = 0x180;
    const uint32_t part_addr = 0x200;
    wr_u32(ram, model_addr + 0x00, 1u);          // n_parts = 1
    wr_u32(ram, model_addr + 0x04, part_tbl);    // partTable
    wr_u32(ram, part_tbl + 0x00, part_addr);     // part[0]

    std::memcpy(ram.data() + part_addr, "4SPS", 4);
    std::memcpy(ram.data() + part_addr + 0x08, "Drvr_anm.tex", 12);

    uint32_t cur = part_addr + 0x38;
    // UNPACK V1-32 n=1 addr=0 -> nverts = 3
    push_u32(cur, (0x60u << 24) | (1u << 16) | 0u);
    push_u32(cur, 3u);

    // STCYCL cl=3 wl=1; UNPACK V4-32 n=3 addr=2 (positions with w=1.0f)
    push_u32(cur, (0x01u << 24) | (1u << 8) | 3u);
    push_u32(cur, (0x6Cu << 24) | (3u << 16) | 2u);
    const float vpos[3][3] = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
    };
    for (int i = 0; i < 3; ++i) {
        push_f32(cur, vpos[i][0]);
        push_f32(cur, vpos[i][1]);
        push_f32(cur, vpos[i][2]);
        push_f32(cur, 1.0f);
    }

    // UNPACK V4-8 n=3 addr=1 (unit normals pointing +Z, ADC=0)
    push_u32(cur, (0x6Eu << 24) | (3u << 16) | (1u << 14) | 1u);
    for (int i = 0; i < 3; ++i) {
        // raw_data = {128, 128, 255, 0} -> normal (0, 0, +1)
        push_u32(cur, 128u | (128u << 8) | (255u << 16) | (0u << 24));
    }

    // STCYCL cl=1 wl=1; STMOD 1; STROW [0, 0, 0x47000000 (32768.0f), 0x47000000]
    push_u32(cur, (0x01u << 24) | (1u << 8) | 1u);
    push_u32(cur, (0x05u << 24) | 1u);
    push_u32(cur, (0x30u << 24));
    push_u32(cur, 0u);
    push_u32(cur, 0u);
    push_u32(cur, 0x47000000u);
    push_u32(cur, 0x47000000u);

    // UNPACK V4-16 (usn=1) n=3 addr=150:
    // VU1 reads vertex k from TOP + 149 + n - k:
    //   slot 150 -> vertex 2: bone 1 (idx=4) weight 1.0 (256), bone 0 weight 0.0 (0)
    //   slot 151 -> vertex 1: bone 0 (idx=0) weight 0.5 (128), bone 1 (idx=4) weight 0.5 (128)
    //   slot 152 -> vertex 0: bone 0 (idx=0) weight 1.0 (256), bone 1 weight 0.0 (0)
    push_u32(cur, (0x6Du << 24) | (3u << 16) | (1u << 14) | 150u);
    auto push_u16x4 = [&](uint16_t a, uint16_t b, uint16_t c, uint16_t d) {
        push_u32(cur, static_cast<uint32_t>(a) | (static_cast<uint32_t>(b) << 16));
        push_u32(cur, static_cast<uint32_t>(c) | (static_cast<uint32_t>(d) << 16));
    };
    push_u16x4(4u, 0u, 256u, 0u);   // slot 150 -> vertex 2 (100% bone 1; tests 256 -> 1.0f without & 0xFF truncation!)
    push_u16x4(0u, 4u, 128u, 128u); // slot 151 -> vertex 1 (50% bone 0, 50% bone 1)
    push_u16x4(0u, 4u, 256u, 0u);   // slot 152 -> vertex 0 (100% bone 0)

    // MSCAL 0x63 (driver bone skinning)
    push_u32(cur, (0x14u << 24) | 0x63u);
    wr_u32(ram, part_addr + 0x04, cur - part_addr); // part_size

    std::vector<remaster::CpuMeshData> parts;
    const bool decoded = remaster::decode_mrmodel_from_ram(ram.data(), (uint32_t)ram.size(),
                                                           model_addr, "test/driver", true, parts);
    assert(decoded && parts.size() == 1);
    const auto &mesh = parts[0];
    assert(mesh.vertices.size() == 3 && mesh.skin.size() == 3);

    // Verify reverse-order @150 mapping & float-biased weight 1.0f (256/256)
    assert(mesh.skin[0].bone[0] == 0u && near_f(mesh.skin[0].weight[0], 1.0f, 1e-4f));
    assert(mesh.skin[1].bone[0] == 0u && mesh.skin[1].bone[1] == 4u &&
           near_f(mesh.skin[1].weight[0], 0.5f, 1e-4f) && near_f(mesh.skin[1].weight[1], 0.5f, 1e-4f));
    assert(mesh.skin[2].bone[0] == 4u && near_f(mesh.skin[2].weight[0], 1.0f, 1e-4f));

    // Build 2 bone matrices in exact bone_pose.cpp 4-column-vector layout:
    //   Bone 0: identity + translation (+2, +3, +4)
    //   Bone 1: 90 deg rotation around Z (c0=(0,1,0), c1=(-1,0,0), c2=(0,0,1)) + translation (-1, +5, +2)
    remaster::EntityInstance ent{};
    ent.bone_first = 0;
    ent.bone_palette = {
        // Bone 0 (c0, c1, c2, c3)
        1, 0, 0, 0,   0, 1, 0, 0,   0, 0, 1, 0,   2, 3, 4, 1,
        // Bone 1 (c0, c1, c2, c3)
        0, 1, 0, 0,  -1, 0, 0, 0,   0, 0, 1, 0,  -1, 5, 2, 1,
    };

    std::vector<remaster::PbrVertex> posed;
    const bool moved = remaster::apply_entity_skinning_cpu(mesh, ent, posed);
    assert(moved && posed.size() == 3);

    // Vertex 0 (0,0,0), 100% bone 0 -> (2, 3, 4)
    assert(near_f(posed[0].pos[0], 2.0f) && near_f(posed[0].pos[1], 3.0f) && near_f(posed[0].pos[2], 4.0f));
    // Vertex 1 (1,0,0), 50% bone 0 -> (3,3,4), 50% bone 1 -> (-1,6,2) => avg (1.0, 4.5, 3.0)
    assert(near_f(posed[1].pos[0], 1.0f) && near_f(posed[1].pos[1], 4.5f) && near_f(posed[1].pos[2], 3.0f));
    // Vertex 2 (0,1,0), 100% bone 1 -> (-1-1, 0+5, 0+2) = (-2, 5, 2)
    assert(near_f(posed[2].pos[0], -2.0f) && near_f(posed[2].pos[1], 5.0f) && near_f(posed[2].pos[2], 2.0f));
}

void test_gfx_001_to_004_data_proofs() {
    // GFX-001: Vehicle chassis with texture has_alpha_blend=true & mat.alpha_blend=false stays opaque (alpha_mode==0),
    // while explicit vehicle glass mat.alpha_blend=true stays blend (alpha_mode==2).
    {
        remaster::PbrMaterial chassis_mat{};
        chassis_mat.alpha_blend = false;
        chassis_mat.alpha_cutout = false;
        chassis_mat.alpha_additive = false;
        const uint32_t chassis_mode = remaster::resolve_entity_alpha_mode(
            chassis_mat, /*is_vehicle=*/true, /*cutout=*/false, /*blend=*/true, /*additive=*/false);
        assert(chassis_mode == 0u);

        remaster::PbrMaterial glass_mat{};
        glass_mat.alpha_blend = true;
        const uint32_t glass_mode = remaster::resolve_entity_alpha_mode(
            glass_mat, /*is_vehicle=*/true, /*cutout=*/false, /*blend=*/true, /*additive=*/false);
        assert(glass_mode == 2u);

        // Non-vehicle prop with texture has_alpha_blend=true still uses blend (alpha_mode==2)
        const uint32_t prop_mode = remaster::resolve_entity_alpha_mode(
            chassis_mat, /*is_vehicle=*/false, /*cutout=*/false, /*blend=*/true, /*additive=*/false);
        assert(prop_mode == 2u);
        std::printf("GFX-001 proof: vehicle_chassis_alpha_mode=%u vehicle_glass_alpha_mode=%u prop_alpha_mode=%u\n",
                    chassis_mode, glass_mode, prop_mode);
    }

    // GFX-002: scene_bridge night env with kSunIsDay=1 & kSunIntensity=0.20f resolves env.is_day==false & dark night ambient.
    {
        std::vector<uint8_t> ram(6 * 1024 * 1024, 0);
        wr_f32(ram, remaster::ee_addr::kSunDir + 0, 0.0f);
        wr_f32(ram, remaster::ee_addr::kSunDir + 4, -0.8f);
        wr_f32(ram, remaster::ee_addr::kSunDir + 8, 0.6f);
        wr_u32(ram, remaster::ee_addr::kSunColor, 0x00506080u);
        wr_u32(ram, remaster::ee_addr::kSunIsDay, 1u);
        wr_f32(ram, remaster::ee_addr::kSunIntensity, 0.20f);
        wr_u32(ram, remaster::ee_addr::kAmbientColor, 0xFF202838u);

        const auto env = remaster::extract_environment_from_ram(ram.data(), static_cast<uint32_t>(ram.size()), nullptr);
        assert(!env.is_day);
        assert(env.ambient_sky[0] < 0.30f && env.ambient_sky[1] < 0.35f && env.ambient_sky[2] > env.ambient_sky[0]);
        assert(env.ambient_ground[0] < 0.18f && env.ambient_ground[1] < 0.18f);
        assert(env.sun_intensity <= 0.80f);
        std::printf("GFX-002 proof: is_day=%d sun_intensity=%.2f ambient_sky=(%.3f,%.3f,%.3f) ambient_ground=(%.3f,%.3f,%.3f)\n",
                    env.is_day ? 1 : 0, env.sun_intensity,
                    env.ambient_sky[0], env.ambient_sky[1], env.ambient_sky[2],
                    env.ambient_ground[0], env.ambient_ground[1], env.ambient_ground[2]);
    }

    // GFX-003: camera-vs-vehicle AABB collision pushes camera outside box (penetration == 0.0m).
    {
        auto box_penetration = [](const float p[3], const remaster::CameraObstacleAabb &b) -> float {
            const float dx = std::min(p[0] - b.min_xyz[0], b.max_xyz[0] - p[0]);
            const float dy = std::min(p[1] - b.min_xyz[1], b.max_xyz[1] - p[1]);
            const float dz = std::min(p[2] - b.min_xyz[2], b.max_xyz[2] - p[2]);
            if (dx <= 0.0f || dy <= 0.0f || dz <= 0.0f) return 0.0f;
            return std::min(dx, std::min(dy, dz));
        };

        remaster::CameraObstacleAabb bus{};
        bus.min_xyz[0] = -2.0f; bus.min_xyz[1] = 0.0f; bus.min_xyz[2] = -8.0f;
        bus.max_xyz[0] =  2.0f; bus.max_xyz[1] = 3.5f; bus.max_xyz[2] = -4.0f;

        const float target[3] = {0.0f, 1.0f, 0.0f};
        float cam[3] = {0.0f, 1.5f, -6.0f}; // Initially 1.5m inside adjacent bus interior
        const float pen_before = box_penetration(cam, bus);
        assert(pen_before > 1.0f);

        const bool clamped = remaster::clamp_chase_camera_outside_aabbs(target, cam, &bus, 1, 0.25f);
        assert(clamped);
        const float pen_after = box_penetration(cam, bus);
        assert(pen_after == 0.0f);
        assert(cam[2] >= bus.max_xyz[2] + 0.25f);

        // Also verify fallback push-out when target overlaps box
        const float target_in[3] = {0.0f, 1.5f, -5.0f};
        float cam_in[3] = {0.0f, 1.5f, -6.0f};
        const bool clamped_in = remaster::clamp_chase_camera_outside_aabbs(target_in, cam_in, &bus, 1, 0.25f);
        assert(clamped_in);
        const float pen_in_after = box_penetration(cam_in, bus);
        assert(pen_in_after == 0.0f);
        std::printf("GFX-003 proof: pen_before=%.3fm pen_after=%.3fm cam_z=%.3f bus_max_z=%.3f fallback_pen=%.3fm\n",
                    pen_before, pen_after, cam[2], bus.max_xyz[2], pen_in_after);
    }

    // GFX-004: minimap XZ heading/pos stays finite & in-bounds at pitch=89deg, roll=179deg
    // and triggers safe up_xz fallback when |forward_xz| < 1e-3f.
    {
        constexpr float kDegToRad = 3.14159265358979323846f / 180.0f;
        auto eval_pose = [&](float pitch_deg, float roll_deg, float yaw_deg) {
            const float p = pitch_deg * kDegToRad;
            const float r = roll_deg * kDegToRad;
            const float y = yaw_deg * kDegToRad;
            // Forward vector pitched by p around X, then yawed by y around Y
            const float fx0 = 0.0f, fy0 = std::sin(p), fz0 = std::cos(p);
            const float cy = std::cos(y), sy = std::sin(y);
            const float forward[3] = {fx0 * cy + fz0 * sy, fy0, -fx0 * sy + fz0 * cy};
            // Up vector rolled by r around local forward, pitched by p, yawed by y
            const float ux0 = -std::sin(r), uy0 = std::cos(r) * std::cos(p), uz0 = -std::cos(r) * std::sin(p);
            const float up[3] = {ux0 * cy + uz0 * sy, uy0, -ux0 * sy + uz0 * cy};
            const float veh_pos[3] = {180.0f, 12.0f, -95.0f};
            const float ref_pos[3] = {0.0f, 0.0f, 0.0f};
            return remaster::project_minimap_blip_xz(veh_pos, forward, up, ref_pos, 100.0f);
        };

        const auto proj89 = eval_pose(89.0f, 179.0f, 35.0f);
        assert(std::isfinite(proj89.dir_x) && std::isfinite(proj89.dir_z) && std::isfinite(proj89.heading_rad));
        assert(std::isfinite(proj89.map_x) && std::isfinite(proj89.map_z));
        const float hlen89 = std::sqrt(proj89.dir_x * proj89.dir_x + proj89.dir_z * proj89.dir_z);
        const float r89 = std::sqrt(proj89.map_x * proj89.map_x + proj89.map_z * proj89.map_z);
        assert(near_f(hlen89, 1.0f, 1e-4f));
        assert(r89 <= 1.0001f);

        // Degenerate vertical pitch (89.99deg, roll=179deg) where |forward_xz| < 1e-3f -> triggers up_xz fallback
        const auto proj90 = eval_pose(89.99f, 179.0f, 35.0f);
        assert(proj90.used_fallback);
        assert(std::isfinite(proj90.dir_x) && std::isfinite(proj90.dir_z) && std::isfinite(proj90.heading_rad));
        assert(std::isfinite(proj90.map_x) && std::isfinite(proj90.map_z));
        const float hlen90 = std::sqrt(proj90.dir_x * proj90.dir_x + proj90.dir_z * proj90.dir_z);
        const float r90 = std::sqrt(proj90.map_x * proj90.map_x + proj90.map_z * proj90.map_z);
        assert(near_f(hlen90, 1.0f, 1e-4f));
        assert(r90 <= 1.0001f);

        std::printf("GFX-004 proof: p89=(dir=(%.3f,%.3f) h=%.3f map=(%.3f,%.3f) r=%.3f) p89.99_fallback=%d(dir=(%.3f,%.3f) h=%.3f r=%.3f)\n",
                    proj89.dir_x, proj89.dir_z, proj89.heading_rad, proj89.map_x, proj89.map_z, r89,
                    proj90.used_fallback ? 1 : 0, proj90.dir_x, proj90.dir_z, proj90.heading_rad, r90);
    }
}

} // namespace

int main() {
    test_ee_environment_extraction();
    test_smooth_normals_and_csm_and_tonemap();
    test_asset_registry_injection();
    test_fake_shadow_and_driver_bone_skinning();
    test_gfx_001_to_004_data_proofs();
    std::printf("remaster_engine_test: ALL PASSED\n");
    return 0;
}
