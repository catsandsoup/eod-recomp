// native_shaders.hlsl - the native renderer's PS2 look (docs/NATIVE_RENDERER.md, stage R1).
// tools/build_native_shaders.py compiles each entry with DXC to SPIR-V (native_shaders_spv.inc,
// committed). Descriptor set 0: the object's texture and sampler; per-object values are push
// constants.
//
// Values are kept in GS units, as the GS stores them: vertex colours 0..128 (0x80 = 1.0),
// texels and frame buffer bytes 0..255, alpha 0x80 = 1.0. The colour target is the game's
// own frame buffer surface (R8G8B8A8_UNORM holding the GS bytes) and the depth target its
// depth buffer (D32 holding z / 2^bits), so native objects and GS draws test against each other.

struct Object {
    float4 cx, cy, cz, cw;  // model -> clip rows (camera packet maths folded with the surface mapping)
    float4 light;           // model-space light direction x the light scale (VU1 vf12), w: half vector x
    float4 diffuse;         // TOPS+4 rgb (0..128), w: half vector y
    float4 ambient;         // TOPS+5 rgb (0..128), w = vertex alpha (ITOP low byte)
    uint4 mode;             // x flags (below), y alpha reference | FOGCOL << 8, z FIX | F << 8,
                            // w: half vector z (float bits), or the Classic world GS viewport
};
[[vk::push_constant]] Object obj;

// mode.x
#define M_TME 0x1        // textured
#define M_TCC 0x2        // texture alpha used
#define M_TFX_SHIFT 2    // 2 bits: modulate, decal, highlight, highlight2
#define M_ATE 0x10       // alpha test on
#define M_ATST_SHIFT 5   // 3 bits: never, always, less, lequal, equal, gequal, greater, notequal
#define M_AFAIL_DISCARD 0x100  // a failing pixel writes nothing
#define M_CFIX 0x200     // blend factor C = FIX (else As)
#define M_SPEC 0x400     // vertex alpha is the car body highlight (VU1 0x2E0), not ITOP
#define M_FGE 0x800      // GS PRIM.FGE (render flags 0x4D8BC8 bit 3, src/native_fog.cpp)
// stage R5 A2 (docs/NATIVE_RENDERER.md "Stage R5"): the GS texture unit, from the EE state
#define M_TW_SHIFT 12    // 4 bits: log2 TEX0 width
#define M_TH_SHIFT 16    // 4 bits: log2 TEX0 height
#define M_MXL_SHIFT 20   // 3 bits: TEX1.MXL (levels the texture holds beyond the base)
#define M_MMAG 0x800000  // TEX1.MMAG: bilinear at level 0
#define M_MMIN_SHIFT 24  // 3 bits: TEX1.MMIN
#define M_WMS_SHIFT 27   // 2 bits: CLAMP.WMS
#define M_WMT_SHIFT 29   // 2 bits: CLAMP.WMT
#define M_FAILED 0x80000000u  // draw only the pixels that fail the alpha test (AFAIL second pass)
// mode.z bits 16..27 TEX1.K (signed, 1/16), 28..29 TEX1.L, bit 30 TEX1.LCM

[[vk::binding(0, 0)]] Texture2D tex;
[[vk::binding(1, 0)]] SamplerState smp;
[[vk::binding(2, 0)]] Texture2D<float4> authored_material_map;

struct VIn {
    [[vk::location(0)]] float3 p : POSITION;
    [[vk::location(1)]] float2 uv : TEXCOORD0;
    [[vk::location(2)]] int4 n : NORMAL;      // (byte - 128), w = 1 when the vertex has a normal
    [[vk::location(3)]] float4 c : COLOR;     // vertex colour bytes (0x80 = 1.0) when it has none
};
struct VOut {
    float4 pos : SV_Position;
    [[vk::location(0)]] float2 uv : TEXCOORD0;
    [[vk::location(1)]] float4 c : COLOR;     // GS vertex colour 0..128 / alpha
    [[vk::location(2)]] float f : FOG;        // GS fog coefficient F (0..255), Gouraud like RGBA
    [[vk::location(3)]] float w : TEXCOORD1;  // clip w = 1 / GS Q (VU1 div Q, vf0w, w)
    [[vk::location(4)]] float3 paint_normal : TEXCOORD2;
    [[vk::location(5)]] float3 paint_view : TEXCOORD3;  // to the camera, model space
};

VOut classic_vertex(VIn i) {
    VOut o;
    float4 q = float4(i.p, 1);
    o.pos = float4(dot(obj.cx, q), dot(obj.cy, q), dot(obj.cz, q), dot(obj.cw, q));
    float3 rgb;
    if (i.n.w != 0) {
        // VU1 body loop: n = (b - 128) / 128, colour = min(TOPS+5 + max(0, n . vf12) * TOPS+4, 128)
        float3 n = float3(i.n.xyz) / 128.0;
        float d = max(0.0, dot(n, obj.light.xyz));
        rgb = min(obj.ambient.rgb + d * obj.diffuse.rgb, 128.0);
    } else {
        rgb = i.c.rgb * 255.0;  // prelit
    }
    float va = obj.ambient.w;
    if ((obj.mode.x & M_SPEC) && i.n.w != 0) {
        // VU1 0x948: a = max(0, 1152 (n . h) - 1056), h = q17 the model-space half vector
        float3 h = float3(obj.light.w, obj.diffuse.w, asfloat(obj.mode.w));
        va = max(0.0, 1152.0 * dot(float3(i.n.xyz) / 128.0, h) - 1056.0);
    }
    o.c = floor(float4(rgb, va));  // ftoi0
    o.f = (float)((obj.mode.z >> 8) & 0xFF);
    o.uv = i.uv;
    o.w = o.pos.w;
    // The camera is the one model-space point whose clip x, y and w are all 0.
    o.paint_view = float3(0, 1, 0);
    if (obj.mode.x & M_SPEC) {
        const float3 yw = cross(obj.cy.xyz, obj.cw.xyz), wx = cross(obj.cw.xyz, obj.cx.xyz), xy = cross(obj.cx.xyz, obj.cy.xyz);
        const float volume = dot(obj.cx.xyz, yw);
        if (volume != 0.0) o.paint_view = -(obj.cx.w * yw + obj.cy.w * wx + obj.cw.w * xy) / volume - i.p;
    }
    o.paint_normal = i.n.w != 0 ? float3(i.n.xyz) / 128.0 : float3(0, 1, 0);
    return o;
}

VOut vs_main(VIn i) {
    VOut o = classic_vertex(i);
    // The water immediate feed preserves VU1's per-vertex alpha in COLOR.w.
    if (obj.ambient.w < 0.0 && !(obj.mode.x & M_SPEC))
        o.c.a = round(i.c.a * 255.0);
    // Unclipped world draws convert to GS 12.4 XY before interpolating STQ.
    // Snap in the same window space as the GS, retaining the original Z and W.
    if ((obj.mode.w >> 24) == 0x20 && !(obj.mode.x & M_SPEC) && o.pos.w > 0.0) {
        const float2 size = float2(obj.mode.w & 0xFFF, (obj.mode.w >> 12) & 0xFFF);
        const float2 gs_xy = (o.pos.xy / o.pos.w + 1.0) * (size * 0.5) - 0.5;
        const float2 snapped_xy = floor(gs_xy * 16.0) * (1.0 / 16.0);
        o.pos.xy = ((snapped_xy + 0.5) * (2.0 / size) - 1.0) * o.pos.w;
    }
    return o;
}

// VU1 0x02A8 unclipped loop (0x1BD8): take the same ordered FMAC, DIV and
// MULQ steps as the GS reference before converting only XY to 12.4.
float vu_dot(float4 row, float3 p) {
    precise float result = row.x * p.x + row.y * p.y + row.z * p.z + row.w;
    return result;
}

float2 static_queue_xy(float4 clip, float3 p, float4 sx, float4 sy, float4 sw, float4 window) {
    const float w = vu_dot(sw, p);
    if (!(w > 0.0) || !(clip.w > 0.0)) return clip.xy;
    precise float reciprocal = 1.0 / w;
    precise float2 projected = float2(vu_dot(sx, p), vu_dot(sy, p)) * reciprocal;
    const float2 xy = trunc(projected * 16.0) * (1.0 / 16.0) - window.xy;
    return ((xy + 0.5) * window.zw - 1.0) * clip.w;
}

// SignedZeroInfNanPreserve selects the precise mode for this vertex stage
// on Vulkan portability drivers. NoContraction alone does not constrain DIV.
[[vk::ext_extension("SPV_KHR_float_controls"), vk::ext_capability(4466)]]
VOut vs_static_queue(VIn i,
                     [[vk::location(4)]] float4 sx : SCREEN_X,
                     [[vk::location(5)]] float4 sy : SCREEN_Y,
                     [[vk::location(6)]] float4 sw : SCREEN_W,
                     [[vk::location(7)]] float4 window : SCREEN_WINDOW) {
    vk::ext_execution_mode(4461, 32);  // SignedZeroInfNanPreserve 32
    VOut o = classic_vertex(i);
    o.pos.xy = static_queue_xy(o.pos, i.p, sx, sy, sw, window);
    return o;
}

struct POut {
    [[vk::location(0)]] float4 color : SV_Target0;
    [[vk::location(0), vk::index(1)]] float4 factor : SV_Target1;  // dual source: a = blend factor C (GS units / 128)
};

bool alpha_pass(float a, uint atst, float aref) {
    switch (atst) {
    case 0: return false;
    case 1: return true;
    case 2: return a < aref;
    case 3: return a <= aref;
    case 4: return a == aref;
    case 5: return a >= aref;
    case 6: return a > aref;
    default: return a != aref;
    }
}

// GS CLAMP addressing of one texel coordinate (runtime/gs/gs_draw.cpp wrap). The EE's CLAMP_1
// (0x3620A8) has MINU..MAXV = 0, so the region modes address texel 0.
int wrap_coord(int c, int size, uint mode) {
    if (mode == 0) return c & (size - 1);           // REPEAT
    if (mode == 1) return clamp(c, 0, size - 1);    // CLAMP
    return 0;                                       // REGION_CLAMP / REGION_REPEAT with bounds 0
}

uint4 texel(int x, int y, uint lvl) { return (uint4)round(tex.Load(int3(x, y, lvl)) * 255.0); }

// The GS texture unit (runtime/gs/gs_draw.cpp tri_spans / sample): u, v in 1/16 texel, level
// LOD = log2(1 / |Q|) << L + K with the exponent-and-mantissa log2, rounded, at most MXL; MMIN for
// level > 0, MMAG for level 0; bilinear with 4-bit weights, truncated.
float4 gs_sample(float2 uv, float w) {
    const uint m = obj.mode.x;
    const int tw = 1 << ((m >> M_TW_SHIFT) & 15), th = 1 << ((m >> M_TH_SHIFT) & 15);
    const float2 fx = ddx(uv) * float2(tw, th), fy = ddy(uv) * float2(tw, th);
    const float foot = max(dot(fx, fx), dot(fy, fy));  // squared texels per pixel
    int u = (int)floor(uv.x * (float)(tw * 16)), v = (int)floor(uv.y * (float)(th * 16));
    const uint mxl = (m >> M_MXL_SHIFT) & 7, mmin = (m >> M_MMIN_SHIFT) & 7;
    int lvl = 0;
    if (mmin >= 2 && mxl > 0) {
        const float K = (float)((int)(obj.mode.z << 4) >> 20) / 16.0;  // bits 16..27, signed
        float lod;
        if (obj.mode.z & 0x40000000u) {
            lod = K;
        } else {
            float q = 1.0 / w;
            if (q == 0.0) q = 1e-30;
            const float l2 = (float)((int)(asuint(q) & 0x7FFFFFFFu) - (127 << 23)) * (1.0 / 8388608.0);
            lod = -l2 * (float)(1u << ((obj.mode.z >> 28) & 3)) + K;
            // The GS formula sizes the footprint for a 640-wide target: at a higher resolution it
            // picks levels several steps too coarse. Never go coarser than the pixel's real
            // texel footprint (derivatives in texels; draw-uniform control flow).
            lod = min(lod, foot > 0.0 ? 0.5 * log2(foot) : 0.0);
        }
        lvl = lod <= 0.0 ? 0 : (int)(lod + 0.5);
        lvl = min(lvl, (int)mxl);
    }
    const bool bil = lvl > 0 ? (mmin == 1 || mmin == 4 || mmin == 5) : (m & M_MMAG) != 0;
    const int lw = max(1, tw >> lvl), lh = max(1, th >> lvl);
    const uint wms = (m >> M_WMS_SHIFT) & 3, wmt = (m >> M_WMT_SHIFT) & 3;
    u >>= lvl;
    v >>= lvl;
    if (!bil) return (float4)texel(wrap_coord(u >> 4, lw, wms), wrap_coord(v >> 4, lh, wmt), lvl);
    u -= 8;
    v -= 8;
    const int x0 = u >> 4, y0 = v >> 4;
    const uint fu = (uint)(u & 15), fv = (uint)(v & 15), gu = 16 - fu, gv = 16 - fv;
    const int xa = wrap_coord(x0, lw, wms), xb = wrap_coord(x0 + 1, lw, wms);
    const int ya = wrap_coord(y0, lh, wmt), yb = wrap_coord(y0 + 1, lh, wmt);
    const uint4 c00 = texel(xa, ya, lvl), c10 = texel(xb, ya, lvl), c01 = texel(xa, yb, lvl), c11 = texel(xb, yb, lvl);
    return (float4)(((c00 * gu + c10 * fu) * gv + (c01 * gu + c11 * fu) * fv) >> 8);
}

// Projected shadows (stage R5 A3, docs/NATIVE_RENDERER.md "Stage R5"): mode.w bit 31 (never with
// M_SPEC), bit 30 composite, bits 24..29 RenderScale, 12..23 target height, 0..11 target width
// (0x363218); mode.y view x | y << 16, mode.z view w | h << 16 (0x35E300); light.x intensity.
#define S_ON 0x80000000u
#define S_COMPOSITE 0x40000000u

// 0x362E70 TEXA (TA0 = intensity, AEM 1, TA1 0x80) on the PSMCT16 target: a texel whose 5-bit count
// is not 0 has alpha TA0 (its A bit is never set: both passes write A = 0), else 0
uint shadow_texel(int x, int y, int2 size, uint s, uint intensity) {
    x = clamp(x, 0, size.x - 1);
    y = clamp(y, 0, size.y - 1);
    return round(tex.Load(int3(x, y, 0)).a * 255.0) >= 8.0 ? intensity : 0u;
}

POut shadow_ps(VOut i) {
    const uint s = (obj.mode.w >> 24) & 63;
    const float fs = (float)s;
    const float ws = (float)(obj.mode.w & 0xFFF), hs = (float)((obj.mode.w >> 12) & 0xFFF);
    const float vx = (float)(obj.mode.y & 0xFFFF), vy = (float)(obj.mode.y >> 16);
    const float vw = (float)(obj.mode.z & 0xFFFF), vh = (float)(obj.mode.z >> 16);
    const float px = i.pos.x - 0.5, py = i.pos.y - 0.5;  // pixel (RenderScale units)
    POut o;
    if (!(obj.mode.w & S_COMPOSITE)) {
        // 0x362968: the target's Z is the main Z16S through a nearest UV sprite (u = vx + (x + 0.9375)
        // vw / w), complemented ((Cd - Cs), Cd = 0xFFFF); 0x363708 tests GEQUAL: a face is counted
        // where it is behind or on the scene
        const int mx = (int)floor(vx * fs + (px + 0.9375) * vw / ws);
        const int my = (int)floor(vy * fs + (py + 0.9375) * vh / hs);
        const float d = tex.Load(int3(mx, my, 0)).r;
        const uint variant = obj.mode.x & 3;  // diagnostic EOD_NATIVE_SHADOW_TEST: 1 no test, 2 z-pass
        // the VU1 writes 65537 - z (I = 65537 at 0x00B0, 0x0218): counted when z <= scene z + 2
        if (variant == 0 && i.pos.z > d + 2.5 / 65536.0) discard;
        if (variant == 2 && i.pos.z < d - 0.5 / 65536.0) discard;
        // 0x363708: RGB 15 added / 7 subtracted on PSMCT16 = one 5-bit step either way
        o.color = float4(8.0, 8.0, 8.0, 8.0) / 255.0;
        o.factor = float4(0, 0, 0, 1);
        return o;
    }
    // 0x362E70: sprite strips, UV 0..w over the view (u = (x - vx + 0.9375) 16 w / vw), TEX1 0x60
    // (bilinear), TFX modulate with RGBAQ (0, 0, 0, 0x80), ALPHA 0x44: Cd + ((0 - Cd) As >> 7)
    const uint intensity = (uint)obj.light.x;
    const int2 size = int2((int)(ws * fs), (int)(hs * fs));
    const int u = (int)floor((px - vx * fs + 0.9375) * 16.0 * ws / vw) - 8;
    const int v = (int)floor((py - vy * fs + 0.9375) * 16.0 * hs / vh) - 8;
    const int x0 = u >> 4, y0 = v >> 4;
    const uint fu = (uint)(u & 15), fv = (uint)(v & 15), gu = 16 - fu, gv = 16 - fv;
    const uint a00 = shadow_texel(x0, y0, size, s, intensity), a10 = shadow_texel(x0 + 1, y0, size, s, intensity);
    const uint a01 = shadow_texel(x0, y0 + 1, size, s, intensity), a11 = shadow_texel(x0 + 1, y0 + 1, size, s, intensity);
    const uint as = ((a00 * gu + a10 * fu) * gv + (a01 * gu + a11 * fu) * fv) >> 8;
    if (as == 0) discard;
    // blend B_SHADOW: dst (1 - As / 128) - src; src just under half a step makes the unorm rounding a
    // floor, as the GS's arithmetic shift of the negative product is
    o.color = (obj.mode.x & 1) ? float4(1, 1, 1, 1) : float4(0.49, 0.49, 0.49, 0.0) / 255.0;  // 1: diagnostic mask
    o.factor = float4(0, 0, 0, (float)as / 128.0);
    return o;
}

// Opt-in authored car paint in the Classic renderer. Albedo is sRGB reflectance;
// the shader evaluates direct GGX microfacet lighting and a second dielectric
// clearcoat lobe in linear space. The model-space lighting packet supplies the
// light; reflections come from paint_surroundings.
float3 paint_fresnel(float3 f0, float vh) {
    return f0 + (1.0 - f0) * pow(1.0 - saturate(vh), 5.0);
}

float ggx_distribution(float nh, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float d = nh * nh * (a2 - 1.0) + 1.0;
    return a2 / max(3.14159265 * d * d, 1e-6);
}

float smith_mask(float nd, float roughness) {
    float a = roughness * roughness;
    return (2.0 * nd) / max(nd + sqrt(a * a + (1.0 - a * a) * nd * nd), 1e-4);
}

// A bounded mixture of base and flake microfacets. The hash is in authored UV
// space so flakes stay attached to the sheet metal as the camera moves. Fade
// toward the averaged lobe when the projected footprint spans multiple flakes.
float3 flake_normal(float3 n, float2 uv) {
    float2 coord = uv * 1536.0;
    float2 cell = floor(coord);
    float2 random = frac(sin(float2(dot(cell,float2(127.1,311.7)),
                                     dot(cell,float2(269.5,183.3)))) * 43758.5453);
    float phi = 6.2831853 * random.x;
    float radius = 0.20 * sqrt(random.y);
    float3 tangent = normalize(cross(abs(n.y) < 0.98 ? float3(0,1,0) : float3(1,0,0),n));
    float3 bitangent = cross(n,tangent);
    return normalize(n + radius * (cos(phi)*tangent + sin(phi)*bitangent));
}

// Thin dielectric-film spectral interference, approximated at the RGB
// wavelengths. The refracted angle changes optical path length, so the hue
// varies with the incident/view half angle. A bounded contrast term models a
// partially incoherent distribution of pearl platelet thicknesses.
float3 pearl_reflectance(float cosine) {
    const float film_ior = 1.53;
    const float film_nm = 355.0;
    const float transmitted_cosine = sqrt(max(0.0,1.0-(1.0-cosine*cosine)/(film_ior*film_ior)));
    const float optical_path = 2.0*film_ior*film_nm*transmitted_cosine;
    return 0.055 + 0.035*cos(6.2831853*optical_path/float3(650.0,530.0,450.0));
}

// Colour-shift paint: panels facing the viewer show the chosen colour, panels
// turning away move round the hue circle to the second one.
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

// What polished paint and chrome reflect: dark ground, a bright horizon, a sky
// that dims overhead and one long soft light above. Rougher paint blurs it.
float paint_surroundings(float3 r, float roughness) {
    const float blur = 0.03 + 0.75 * roughness;
    const float sky = lerp(1.0, 0.32, smoothstep(0.0, 0.75, r.y));
    const float ground = lerp(0.16, 0.05, saturate(-r.y * 2.0));
    const float strip = smoothstep(0.62 - blur * 0.5, 0.66, r.y) * (1.0 - smoothstep(0.80, 0.84 + blur * 0.5, r.y));
    return lerp(ground, sky, smoothstep(-blur, blur, r.y)) + 1.1 * strip * (1.0 - 0.8 * roughness);
}

float3 authored_paint(float3 albedo_srgb, float3 normal, float3 to_camera, float2 uv) {
    const bool mapped = (obj.mode.x & (1u<<12)) != 0; // authored hardware filtering only
    const float4 mapped_material = mapped ? authored_material_map.Sample(smp,uv) : 0.0.xxxx;
    const float roughness = max(0.05, mapped ? mapped_material.r : float((obj.mode.z >> 16) & 31) / 31.0);
    float metallic = mapped ? mapped_material.g : float((obj.mode.z >> 21) & 31) / 31.0;
    const float coat = mapped ? mapped_material.b : float((obj.mode.z >> 26) & 15) / 15.0;
    const float3 n = normalize(normal);
    const float3 l = normalize(obj.light.xyz + float3(0, 1e-6, 0));
    const float3 view = normalize(to_camera + float3(0, 1e-6, 0));
    const float3 h = normalize(l + view + float3(0, 1e-6, 0));
    const float nl = saturate(dot(n, l));
    const float nv = max(1e-3, saturate(abs(dot(n, view))));  // thin panels are seen from both sides
    const float nh = saturate(dot(n, h));
    const float vh = saturate(dot(view, h));
    uint effect = (obj.mode.x >> M_WMS_SHIFT) & 3u;
    if (mapped) {  // a category, so never read it between two texels
        uint tw, th;
        authored_material_map.GetDimensions(tw, th);
        const uint code = (uint)round(authored_material_map.Load(int3(min(uint2(frac(uv) * float2(tw, th)), uint2(tw - 1, th - 1)), 0)).a * 4.0);
        effect = code == 4u ? 2u : code == 3u ? 3u : code == 2u ? 1u : 0u;
    }
    if (effect == 3u) { albedo_srgb = iridescent_shift(saturate(albedo_srgb), metallic, nv); metallic = 0.45; }
    const float3 base = pow(saturate(albedo_srgb), 2.2);
    const float3 dielectric = effect == 2u ? pearl_reflectance(vh) : float3(0.04,0.04,0.04);
    const float3 f0 = lerp(dielectric, base, metallic);
    const float3 f = paint_fresnel(f0, vh);
    const float ggx = ggx_distribution(nh, roughness) * smith_mask(nv, roughness) *
                      smith_mask(nl, roughness) / max(4.0 * nv * nl, 1e-4);
    const float3 diffuse = (1.0 - metallic) * (1.0 - f) * base / 3.14159265;
    float3 substrate = (diffuse + ggx*f)*nl;
    if (effect == 1u) {
        const float3 fn = flake_normal(n,uv);
        const float fl = saturate(dot(fn,l));
        const float fv = max(1e-3,saturate(dot(fn,view)));
        const float fh = saturate(dot(fn,h));
        const float footprint = max(length(ddx(uv)),length(ddy(uv)))*1536.0;
        const float resolved = 1.0-smoothstep(0.12,0.5,footprint);  // under two pixels each they are noise
        const float flake_roughness = max(0.2,roughness*0.8);
        const float flake = ggx_distribution(fh,flake_roughness)*smith_mask(fv,flake_roughness)*
                            smith_mask(fl,flake_roughness)/max(4.0*fv*fl,1e-4);
        const float averaged_roughness = min(1.0,sqrt(roughness*roughness+0.035));
        const float averaged = ggx_distribution(nh,averaged_roughness)*smith_mask(nv,averaged_roughness)*
                               smith_mask(nl,averaged_roughness)/max(4.0*nv*nl,1e-4);
        const float3 metallic_f = paint_fresnel(lerp(base,float3(0.76,0.76,0.76),0.45),vh);
        const float coverage = metallic*0.32;
        substrate = lerp(substrate,lerp(averaged*nl,flake*fl,resolved)*metallic_f,coverage);
    }
    const float coat_roughness = max(0.08, roughness * 0.4);
    const float coat_f = paint_fresnel(float3(0.04, 0.04, 0.04), vh).r * coat;
    const float coat_ggx = ggx_distribution(nh, coat_roughness) * smith_mask(nv, coat_roughness) *
                           smith_mask(nl, coat_roughness) / max(4.0 * nv * nl, 1e-4);
    const float3 direct = (substrate * (1.0 - coat_f) + coat_ggx * coat_f * nl) *
                          (obj.diffuse.rgb / 128.0) * 3.14159265;
    const float3 mirror = reflect(-view, n);
    const float3 facing_f0 = lerp(effect == 2u ? pearl_reflectance(nv) : float3(0.04,0.04,0.04), base, metallic);
    const float3 facing_f = facing_f0 + (effect == 3u ? 0.0 : 1.0) * (max(1.0 - roughness, facing_f0) - facing_f0) * pow(1.0 - nv, 5.0);
    // Colour-shift paint keeps its colour where other coats turn to white glare.
    const float coat_facing = paint_fresnel(float3(0.04,0.04,0.04), nv).r * coat * (effect == 3u ? 0.35 : 1.0);
    const float3 room = (obj.ambient.rgb + 0.5 * obj.diffuse.rgb) / 128.0;
    const float3 ambient = obj.ambient.rgb / 128.0 * base * (1.0 - metallic) +
                           room * (facing_f * paint_surroundings(mirror, roughness) * (1.0 - coat_facing) +
                                   coat_facing * paint_surroundings(mirror, coat_roughness));
    return pow(saturate(direct + ambient), 1.0 / 2.2);
}

POut ps_main(VOut i) {
    const uint m = obj.mode.x;
    if ((obj.mode.w & S_ON) && !(m & M_SPEC)) return shadow_ps(i);
    float3 v = i.c.rgb;
    float va = i.c.a;
    float3 rgb;
    float a;
    if (m & M_TME) {
        float4 t = (obj.mode.z & 0x80000000u) ? round(tex.Sample(smp, i.uv) * 255.0) : gs_sample(i.uv, i.w);
        const uint tfx = (m >> M_TFX_SHIFT) & 3;
        const bool tcc = (m & M_TCC) != 0;
        if (tfx == 0) {         // modulate
            rgb = floor(t.rgb * v / 128.0);
            a = tcc ? floor(t.a * va / 128.0) : va;
        } else if (tfx == 1) {  // decal
            rgb = t.rgb;
            a = tcc ? t.a : va;
        } else {                // highlight, highlight2
            rgb = floor(t.rgb * v / 128.0) + va;
            a = tcc ? (tfx == 2 ? t.a + va : t.a) : va;
        }
        if ((m & M_SPEC) && (obj.mode.z & 0xC0000000u) == 0xC0000000u)
            rgb = authored_paint(t.rgb / 255.0, i.paint_normal, i.paint_view, i.uv) * 255.0;
    } else {
        rgb = v;
        a = va;
    }
    rgb = min(rgb, 255.0);
    a = min(a, 255.0);
    if (m & M_FGE) {
        // GS fogging after the texture function: C = FOGCOL + (((C - FOGCOL) * F + 128) >> 8)
        // (runtime/gs/gs_pixel_math.h fog_channel, checked against paraLLEl-GS); alpha is unchanged.
        const float3 fog = float3(obj.mode.y >> 8 & 0xFF, obj.mode.y >> 16 & 0xFF, obj.mode.y >> 24 & 0xFF);
        const float F = clamp(floor(i.f), 0.0, 255.0);
        rgb = fog + floor(((rgb - fog) * F + 128.0) / 256.0);
    }
    if (m & M_ATE) {
        const bool pass = alpha_pass(a, (m >> M_ATST_SHIFT) & 7, (float)(obj.mode.y & 0xFF));
        if (m & M_FAILED) {
            if (pass) discard;  // AFAIL second pass: only the failing pixels
        } else if (!pass && (m & M_AFAIL_DISCARD)) {
            discard;
        }
    }
    POut o;
    o.color = float4(rgb / 255.0, a / 255.0);
    const float c = (m & M_CFIX) ? (float)(obj.mode.z & 0xFF) : a;
    o.factor = float4(0, 0, 0, saturate(c / 128.0));
    return o;
}
