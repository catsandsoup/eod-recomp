// The menu's 3D car: one lit model on a dark studio floor, drawn into the page's hero picture.
struct Scene {
    float4 clip[4];    // world -> clip, rows
    float4 light[3];   // world -> key light map (x, y, depth), rows
    float4 eye;
    float4 ground;     // floor height, half width, half length, middle along the car
    float4 view;       // picture size, shadow map size, world size of one shadow texel
};
struct Draw {
    float4 material;   // roughness, metallic, clear coat, effect (1 flakes, 2 pearl, 3 iridescent)
    float4 mode;       // 0 solid, 1 see-through; body paint; the finish is in finish_map; unused
};
[[vk::push_constant]] Draw draw;
[[vk::binding(0, 0)]] Texture2D<float4> albedo_map;
[[vk::binding(1, 0)]] SamplerState albedo_sampler;
[[vk::binding(2, 0)]] Texture2D<float4> finish_map;
[[vk::binding(0, 1)]] ConstantBuffer<Scene> scene;
[[vk::binding(1, 1)]] Texture2D<float> shadow_map;

struct Surface {
    float4 pos : SV_Position;
    [[vk::location(0)]] float3 world : TEXCOORD0;
    [[vk::location(1)]] float3 normal : TEXCOORD1;
    [[vk::location(2)]] float2 uv : TEXCOORD2;
};

float4 to_clip(float3 w) {
    const float4 p = float4(w, 1);
    return float4(dot(scene.clip[0], p), dot(scene.clip[1], p), dot(scene.clip[2], p), dot(scene.clip[3], p));
}

Surface vs_menu_model([[vk::location(0)]] float3 position : POSITION, [[vk::location(1)]] float3 normal : NORMAL,
                      [[vk::location(2)]] float2 uv : TEXCOORD0) {
    Surface o;
    o.pos = to_clip(position);
    o.world = position;
    o.normal = normal;
    o.uv = uv;
    return o;
}

float4 vs_menu_shadow([[vk::location(0)]] float3 position : POSITION) : SV_Position {
    const float4 p = float4(position, 1);
    return float4(dot(scene.light[0], p), dot(scene.light[1], p), dot(scene.light[2], p), 1);
}

float4 vs_menu_backdrop(uint vertex : SV_VertexID) : SV_Position {
    return float4(vertex == 1 ? 3.0 : -1.0, vertex == 2 ? 3.0 : -1.0, 1.0, 1.0);
}

float dither(float2 p) { return (frac(52.9829189 * frac(dot(floor(p), float2(0.06711056, 0.00583715)))) - 0.5) / 255.0; }

float4 ps_menu_backdrop(float4 pos : SV_Position) : SV_Target0 {
    const float2 at = pos.xy / scene.view.xy;
    const float3 base = lerp(float3(0.106, 0.090, 0.094), float3(0.063, 0.061, 0.078), smoothstep(0.0, 0.55, at.y));
    const float2 d = float2((at.x - 0.5) / 0.46, (at.y - 1.0) / 0.52);
    return float4(lerp(base, float3(0.165, 0.193, 0.238), exp(-dot(d, d))) + dither(pos.xy), 1);
}

// 0 in the key light's shadow, 1 lit
float lit(float3 world, float3 normal) {
    const float4 p = float4(world + normal * scene.view.w * 2.5, 1);
    const float2 uv = float2(dot(scene.light[0], p) * 0.5 + 0.5, 0.5 - dot(scene.light[1], p) * 0.5);
    const float depth = dot(scene.light[2], p) - 0.0012;
    const float size = scene.view.z;
    float sum = 0;
    for (int y = -1; y <= 1; ++y)
        for (int x = -1; x <= 1; ++x) {
            const float2 t = uv * size + float2(x, y) * 2.0 - 0.5, f = frac(t);
            const int2 a = clamp(int2(floor(t)), 0, int(size) - 2);
            const float s00 = depth < shadow_map.Load(int3(a, 0)) ? 1.0 : 0.0;
            const float s10 = depth < shadow_map.Load(int3(a + int2(1, 0), 0)) ? 1.0 : 0.0;
            const float s01 = depth < shadow_map.Load(int3(a + int2(0, 1), 0)) ? 1.0 : 0.0;
            const float s11 = depth < shadow_map.Load(int3(a + int2(1, 1), 0)) ? 1.0 : 0.0;
            sum += lerp(lerp(s00, s10, f.x), lerp(s01, s11, f.x), f.y);
        }
    return sum / 9.0;
}

float4 ps_menu_floor(Surface i) : SV_Target0 {
    const float2 p = float2(i.world.x / (scene.ground.y + 0.22), (i.world.z - scene.ground.w) / (scene.ground.z + 0.22));
    const float2 q = p * p;
    const float under = saturate(1.0 - sqrt(dot(q, q)));          // soft, dark right under the car
    const float cast = (1.0 - lit(i.world, float3(0, 1, 0))) * 0.5;
    const float a = 1.0 - (1.0 - 0.82 * smoothstep(0.0, 0.42, under)) * (1.0 - cast);
    return float4(0.012, 0.012, 0.016, a);
}

// The studio the bodywork mirrors: a long ceiling light, two tall side lights, dark elsewhere.
float3 studio(float3 r, float rough) {
    const float soft = 0.06 + rough * 0.9;
    float3 c = lerp(float3(0.010, 0.011, 0.014), float3(0.050, 0.055, 0.066), saturate(r.y * 0.5 + 0.5));
    if (r.y > 0.02) {
        const float2 up = r.xz / r.y;
        c += float3(1.75, 1.70, 1.62) * smoothstep(soft, -soft, abs(up.x + 0.35) - 0.46) * smoothstep(soft, -soft, abs(up.y) - 2.3);
    }
    const float tall = smoothstep(soft, -soft, abs(r.y - 0.26) - 0.17);
    c += float3(0.95, 0.80, 0.62) * tall * smoothstep(soft, -soft, abs(r.z - 0.38) - 0.34) * step(0.0, -r.x);
    c += float3(0.50, 0.66, 0.98) * tall * smoothstep(soft, -soft, abs(r.z + 0.10) - 0.42) * step(0.0, r.x);
    return c / (1.0 + rough * 1.6);
}

float ggx(float nh, float rough) {
    const float a = max(0.0025, rough * rough * rough * rough), d = nh * nh * (a - 1.0) + 1.0;
    return a / (3.14159265 * d * d);
}

// As iridescent_shift in native_shaders.hlsl.
float3 iridescent_shift(float3 rgb, float turn, float facing) {
    const float high = max(rgb.r, max(rgb.g, rgb.b)), range = high - min(rgb.r, min(rgb.g, rgb.b));
    float hue = 0.0;
    if (range > 1e-4) {
        hue = high == rgb.r ? (rgb.g - rgb.b) / range : high == rgb.g ? 2.0 + (rgb.b - rgb.r) / range : 4.0 + (rgb.r - rgb.g) / range;
        hue /= 6.0;
    }
    const float t = smoothstep(0.12, 0.8, 1.0 - facing);
    hue = frac(hue + 1.0 + t * (turn > 0.5 ? turn - 1.0 : turn));
    const float saturation = lerp(high > 1e-4 ? range / high : 0.0, 0.85, t);
    const float value = max(high, 0.55 * t);
    return value * lerp(1.0.xxx, saturate(abs(frac(hue + float3(0.0, 2.0 / 3.0, 1.0 / 3.0)) * 6.0 - 3.0) - 1.0), saturation);
}

float4 ps_menu_model(Surface i, bool front : SV_IsFrontFace) : SV_Target0 {
    const float4 t = albedo_map.Sample(albedo_sampler, i.uv);
    if (draw.mode.x < 0.5 ? t.a < 0.5 : t.a < 0.03 || t.a >= 0.98) discard;
    const bool paint = draw.mode.y > 0.5;
    float4 finish = draw.material;
    if (draw.mode.z > 0.5) {
        uint w, h;
        finish_map.GetDimensions(w, h);
        finish.xyz = finish_map.Sample(albedo_sampler, i.uv).xyz;
        // the effect is a category, so never read it between two texels
        const uint code = (uint)round(finish_map.Load(int3(min(uint2(frac(i.uv) * float2(w, h)), uint2(w - 1, h - 1)), 0)).a * 4.0);
        finish.w = code == 4u ? 2.0 : code == 3u ? 3.0 : code == 2u ? 1.0 : 0.0;
    }
    const float rough = clamp(finish.x, 0.08, 1.0), coat = saturate(finish.z);
    float metal = saturate(finish.y);
    float3 albedo = pow(saturate(t.rgb), 2.2);
    const float3 v = normalize(scene.eye.xyz - i.world);
    float3 n = normalize(i.normal);
    if (dot(n, v) < 0) n = normalize(n - 2.0 * dot(n, v) * v * 0.98);   // sheet metal seen from behind
    const float3 smooth = n;                                           // the lacquer lies smooth over the flakes
    if (finish.w > 0.5 && finish.w < 1.5) {                            // metal flakes, gone where one is smaller than a pixel
        const float3 cell = floor(i.world * 260.0);
        const float3 h = frac(sin(float3(dot(cell, float3(127.1, 311.7, 74.7)), dot(cell, float3(269.5, 183.3, 246.1)), dot(cell, float3(113.5, 271.9, 124.6)))) * 43758.5453);
        const float across = max(length(ddx(i.world)), length(ddy(i.world))) * 260.0;
        n = normalize(n + (h - 0.5) * 0.06 * (1.0 - smoothstep(0.2, 0.7, across)));
    }
    const float nv = saturate(dot(n, v)) + 1e-4;
    if (finish.w > 2.5) {                                              // iridescent: metallic holds the second colour
        albedo = pow(saturate(iridescent_shift(saturate(t.rgb), metal, nv)), 2.2);
        metal = 0.45;
    } else if (finish.w > 1.5) {                                       // pearl
        const float3 shift = 0.5 + 0.5 * cos(6.2831853 * (float3(0.0, 0.33, 0.67) + nv * 0.9));
        albedo = lerp(albedo, albedo * 0.55 + shift * 0.30, 0.45);
    }
    const float3 key = normalize(float3(-0.42, 0.86, 0.46)), rim = normalize(float3(0.55, 0.42, -0.72));
    const float sun = lit(i.world, n);
    const float low = saturate((i.world.y - scene.ground.x) / 0.55);
    const float open = lerp(0.42, 1.0, sun) * lerp(0.45 + 0.55 * saturate(n.y * 0.5 + 0.5), 1.0, low);
    const float3 sky = lerp(float3(0.11, 0.12, 0.15), float3(0.42, 0.43, 0.46), saturate(n.y * 0.5 + 0.5)) * open;
    const float3 head = float3(0.34, 0.33, 0.32) * nv * open;           // a little light from where you stand
    const float3 warm = float3(2.05, 1.95, 1.80) * saturate(dot(n, key)) * sun;
    const float3 cool = float3(0.42, 0.55, 0.80) * saturate(dot(n, rim)) * low;
    float3 c = albedo * (1.0 - metal * 0.85) * (sky + head + warm + cool);

    const float3 f0 = lerp(float3(0.04, 0.04, 0.04), albedo, metal);
    const float fall = pow(1.0 - nv, 5.0);
    const float3 r = reflect(-v, n);
    const float3 fresnel = f0 + (max(float3(1, 1, 1) * (1.0 - rough), f0) - f0) * fall;
    c += studio(r, rough) * fresnel * open * (paint ? 1.0 : 0.6);
    const float nh = saturate(dot(n, normalize(v + key))), nr = saturate(dot(n, normalize(v + rim)));
    const float shine = 0.25 / max(0.12, nv);
    const float spot = max(rough, finish.w > 0.5 && finish.w < 1.5 ? 0.34 : 0.16);   // flakes scatter it, they are no mirrors
    c += fresnel * shine * (warm * ggx(nh, spot) + cool * ggx(nr, spot));
    if (coat > 0.0) {
        const float facing = saturate(dot(smooth, v)) + 1e-4;
        const float f = (0.04 + 0.96 * pow(1.0 - facing, 5.0)) * coat;
        c = c * (1.0 - f) + studio(reflect(-v, smooth), 0.03) * f * open
            + warm * f * 0.25 / max(0.12, facing) * min(ggx(saturate(dot(smooth, normalize(v + key))), 0.2), 30.0);
    }
    c = 1.0 - exp(-c * 1.35);
    return float4(pow(saturate(c), 1.0 / 2.2) + dither(i.pos.xy), draw.mode.x < 0.5 ? 1.0 : t.a);
}
