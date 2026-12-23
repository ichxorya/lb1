// nu2api/nu3d, file unknown: HLSLShaderBuilder (RTTI vtable 0x86f85c; Mac
// HLSLShaderBuilder::*), buildHeader overloads.

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0069ae20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct ShaderMtlVertexBits {
  u32 unk0 : 8;
  u32 has_diffuse : 1;
  u32 unk9 : 7;
  u32 skin_a : 1;
  u32 skin_b : 1;
  u32 raw : 1;
  u32 group : 1;
  u32 unk20 : 2;
  u32 skin_alt : 1;
  u32 unk23 : 1;
  u32 water : 1;
  u32 plant : 1;
  u32 unk26 : 2;
  u32 fast_blend : 1;
  u32 unk29 : 3;
};

struct ShaderMtlLayerBits {
  u32 normal_map : 1;
  u32 parallax_map : 1;
  u32 fresnel : 1;
  u32 phong : 1;
  u32 aniso : 1;
  u32 envmap_cube : 1;
  u32 unk6 : 3;
  u32 water : 1;
  u32 refraction : 1;
  u32 unk11 : 2;
  u32 vertex_fetch : 1;
  u32 vtf_normal : 1;
  u32 shinemap : 1;
  u32 unk16 : 1;
  u32 gooch : 1;
  u32 car_paint : 1;
  u32 diffuse_env : 1;
  u32 reflectivity2 : 1;
  u32 dapple : 1;
  u32 wind : 1;
  u32 unk23 : 2;
  u32 aniso_flip : 1;
  u32 lightmapped : 1;
  u32 unk27 : 1;
  u32 fractal : 1;
  u32 refracted_glass : 1;
  u32 lego : 1;
  u32 prelight_fx : 1;
};

struct ShaderMtlSelectorBits {
  u32 plant_wind : 1;
  u32 wind_only : 1;
  u32 lightmap_smooth : 1;
  u32 diffuse_env_specular : 1;
  u32 diffuse_env_fresnel : 1;
  u32 smooth_specular : 1;
  u32 modulate_ambient : 1;
  u32 fractal_bump : 1;
  u32 dont_receive_shadow : 1;
  u32 fresnel_edge_alpha : 1;
  u32 fresnel_centre_alpha : 1;
  u32 swizzle_normal_maps : 1;
  u32 fresnel_fin_alpha : 1;
  u32 unk13 : 4;
  u32 flip_parallax : 1;
  u32 lightmap_uv_set : 2;
  u32 unk20 : 12;
};

struct ShaderMtlFilterDesc {
  u8 pad0[0x4];
  i32 diffuse_tids[4]; // 0x4
  u8 pad14[0x34 - 0x14];
  i32 lightmap_tids[2]; // 0x34
  u8 pad3c[0x44 - 0x3c];
  u8 blend_ops[3]; // 0x44
  u8 pad47;
  i32 specular_tid; // 0x48
  u8 pad4c[0x90 - 0x4c];
  f32 fresnel; // 0x90
  u8 pad94[0xa8 - 0x94];
  u8 lightmap_uv;        // 0xa8, one-based
  u8 sampler_indices[6]; // 0xa9, one-based
  u8 padaf[0x13c - 0xaf];
  union { // 0x13c
    u32 vertex_flags;
    ShaderMtlVertexBits vertex;
  };
  u8 pad140[0x1b4 - 0x140];
  u8 shadow_layers : 4; // 0x1b4
  u8 point_lights : 3;
  u8 spot_lights : 1;
  u8 pad1b5[0x1b8 - 0x1b5];
  union { // 0x1b8
    u32 layer_flags;
    ShaderMtlLayerBits layer;
  };
  ShaderMtlSelectorBits selector; // 0x1bc
  u8 pad1c0[0x1e4 - 0x1c0];
  i32 extra_texture;       // 0x1e4
  i32 environment_texture; // 0x1e8
};

struct ShaderMtlFilterMtl {
  u8 pad0[0x40];
  u32 attributes; // 0x40
};

struct ShaderMtlFilterView {
  ShaderMtlFilterDesc *descriptor; // 0x0
  ShaderMtlFilterMtl *material;    // 0x4
  i32 profile;                     // 0x8
  u8 flags;                        // 0xc
  u8 padd[0x10 - 0xd];
  u8 variant10;     // 0x10
  u8 unk11;         // 0x11
  u8 normal_path;   // 0x12
  u8 motion_path;   // 0x13
  u8 depth_path;    // 0x14
  u8 deferred_path; // 0x15
  u8 variant16;     // 0x16
  u8 blended_path;  // 0x17
  i8 target_count;  // 0x18
  u8 pad19[3];
  i32 parameter; // 0x1c
  bool LacksVariantAndLayerFlag12() const;

  u8 HasAniso() const {
    return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.aniso;
  }
  u8 HasEnvmapCube() const {
    return variant10 != 0 ? 0 : descriptor->layer.envmap_cube;
  }
  u8 HasShinemap() const {
    return variant10 != 0 ? 0 : descriptor->layer.shinemap;
  }
  u8 HasWater() const { return variant10 != 0 ? 0 : descriptor->layer.water; }
  u8 HasVertexFetch() const {
    return variant10 != 0 ? 0 : descriptor->layer.vertex_fetch;
  }
  u8 HasVtfNormal() const {
    return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.vtf_normal;
  }
  u8 HasGooch() const {
    return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.gooch;
  }
  u8 HasCarPaint() const {
    return variant10 != 0 ? 0 : descriptor->layer.car_paint;
  }
  u8 HasDiffuseEnv() const {
    return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.diffuse_env;
  }
  // Always false on PC (0x69a1f0, 0x69a2c0).
  bool HasNoExtraLayer() const { return false; }
  bool HasNoExtraLighting() const { return false; }
  u8 HasDapple() const { return variant10 != 0 ? 0 : descriptor->layer.dapple; }
  u8 HasFractal() const {
    return variant10 != 0 ? 0 : descriptor->layer.fractal;
  }
  u8 HasLego() const { return variant10 != 0 ? 0 : descriptor->layer.lego; }
  u8 HasPrelightFx() const {
    return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.prelight_fx;
  }
  u8 HasDiffuseEnvFresnel() const {
    return variant10 != 0 ? 0 : descriptor->selector.diffuse_env_fresnel;
  }
  u8 HasSmoothSpecular() const {
    return variant10 != 0 ? 0 : descriptor->selector.smooth_specular;
  }
  u8 ModulatesAmbient() const {
    return variant10 != 0 ? 0 : descriptor->selector.modulate_ambient;
  }
  u8 HasFractalBump() const {
    return variant10 != 0 ? 0 : descriptor->selector.fractal_bump;
  }
  u8 HasFresnelEdgeAlpha() const {
    return variant10 != 0 ? 0 : descriptor->selector.fresnel_edge_alpha;
  }
  u8 HasFresnelCentreAlpha() const {
    return variant10 != 0 ? 0 : descriptor->selector.fresnel_centre_alpha;
  }
  u8 HasFresnelFinAlpha() const {
    return variant10 != 0 ? 0 : descriptor->selector.fresnel_fin_alpha;
  }
  u8 FlipsParallax() const {
    return variant10 != 0 ? 0 : descriptor->selector.flip_parallax;
  }
  u32 GetPointLightCount() const {
    return variant10 != 0 ? 0 : descriptor->point_lights;
  }
  u32 GetSpotLightCount() const {
    return variant10 != 0 ? 0 : descriptor->spot_lights;
  }
  u8 HasFresnel() const {
    if (variant10 == 0 && descriptor->layer.fresnel) {
      return descriptor->fresnel < 1.0f;
    }
    return 0;
  }
  u8 HasRefractedGlass() const {
    if (variant10 == 0 && descriptor->layer.refracted_glass && profile > 1) {
      return 1;
    }
    return 0;
  }
  u8 HasRefractedGlassSm11() const {
    if (variant10 == 0 && descriptor->layer.refracted_glass && profile == 1) {
      return 1;
    }
    return 0;
  }
  u8 HasSmoothLightmap() const {
    if (variant10 == 0 && descriptor->layer.lightmapped &&
        (descriptor->selector.lightmap_smooth || (flags & 0x40)) &&
        descriptor->lightmap_uv > 0) {
      return 1;
    }
    return 0;
  }
  u8 IsVariantOrLayerFlag12() const {
    if (variant10 == 0 && variant16 == 0 &&
        !(descriptor->layer_flags & 0x1000)) {
      return 0;
    }
    return 1;
  }
  bool HasLayerVertexFlag8() const {
    if (variant10 != 0 && descriptor->shadow_layers == 0) {
      return false;
    }
    return descriptor->vertex.has_diffuse;
  }
  bool HasSpecular() const {
    return variant10 == 0 ? descriptor->specular_tid > parameter : false;
  }
  u8 IsAlphaBlended() const { return (material->attributes & 0xf) != 0; }
  u8 HasWind() const { return descriptor->layer.wind; }
  u8 HasPlantWind() const { return descriptor->selector.plant_wind; }
  u8 HasWindOnly() const { return descriptor->selector.wind_only; }
  u8 ReceivesShadow() const {
    return !descriptor->selector.dont_receive_shadow;
  }
  u8 SwizzlesNormalMaps() const {
    return descriptor->selector.swizzle_normal_maps;
  }
  bool HasVertexRaw() const { return descriptor->vertex.raw; }
  bool HasVertexGroup() const { return descriptor->vertex.group; }
  bool HasWaterCoefAmplitude() const { return descriptor->vertex.water; }
  bool HasVertexPlant() const { return descriptor->vertex.plant; }
  u8 HasVertexFastBlend() const { return descriptor->vertex.fast_blend; }
};

#define SHADER_FILTER_LAYER_BIT(filter, bit)                                   \
  ((filter)->variant10 == 0 ? ((filter)->descriptor->layer_flags >> (bit)) & 1 \
                            : 0)

// The tests below keep the names they have where their own copies are matched
// (unk_00693240.cpp, unk_006935c0.cpp, unk_00699f00.cpp).
class PC_SHADER_MATERIAL_FILTER {
public:
  ShaderMtlFilterDesc *desc;

  bool HasVertexSkin() {
    return (desc->vertex.skin_a || desc->vertex.skin_b) &&
           !desc->vertex.skin_alt;
  }
  bool HasVertexSkinAlt() {
    return (desc->vertex.skin_a || desc->vertex.skin_b) &&
           desc->vertex.skin_alt;
  }
  bool HasLayer(i32 layer);
  i32 HasEnoughLayers(i32 layer);
};

struct LayerCheck {
  bool Check(i32 idx);
};

struct Unk_0069a060 : ShaderMtlFilterView {
  u8 FUN_0069a060() {
    return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.aniso_flip;
  }
};

struct Unk_0069a180 : ShaderMtlFilterView {
  u8 FUN_0069a180() {
    return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.refraction;
  }
};

struct Unk_0069a1b0 : ShaderMtlFilterView {
  u8 FUN_0069a1b0() {
    return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.phong;
  }
};

struct Unk_0069a240 : ShaderMtlFilterView {
  u8 FUN_0069a240() {
    return variant10 != 0 ? 0 : descriptor->selector.diffuse_env_specular;
  }
};

struct Unk_0069a130 : ShaderMtlFilterView {
  u8 FUN_0069a130() {
    if (variant10 == 0) {
      u32 v = descriptor->layer_flags;
      if ((v & 0x20) && (v & 0x8000)) {
        return 1;
      }
    }
    return 0;
  }
};

struct Unk_0069a310 : ShaderMtlFilterView {
  u8 FUN_0069a310() {
    if (variant10 == 0 && descriptor->layer.lightmapped &&
        !descriptor->selector.lightmap_smooth && !(flags & 0x40) &&
        descriptor->lightmap_uv > 0) {
      return 1;
    }
    return 0;
  }
};

// GLOBAL: LEGOBATMAN 0x009d0ea4
extern i32 g_unk009d0ea4; // display adapter's PCI vendor id
// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;

// FUNCTION: LEGOBATMAN 0x0069ae40
bool ShaderMtlFilterView::LacksVariantAndLayerFlag12() const {
  i32 flagged = variant10 != 0 || variant16 != 0 ||
                (descriptor->layer_flags & 0x1000) != 0;
  return (u8)flagged == 0;
}

struct nushadermtldesc_s;
struct numtl_s;

class PreInterpretor {
public:
  void addSymbol(char const *name, char const *value, bool constant);

  u8 pad0[0xa64];
  i32 profile; // 0xa64, shader model: 1 = 1.1, 2 = 2.0, 3 = 2.x, 4 = 3.0
};

struct ShaderParserNode;
struct VirtualStackAllocator;

class ShaderCompilerBufferAllocator {
public:
  void Resize(i32 size);
  char *GetData() { return buffer; }
  void Clear() { length = 0; }
  void SetLength(i32 new_length) {
    if (capacity < new_length) {
      Resize(new_length);
    }
    length = new_length;
  }

  char *buffer; // 0x0
  i32 length;   // 0x4
  i32 capacity; // 0x8
};

class ShaderCompilerParser { // size 0x45c
public:
  ShaderCompilerParser();
  ~ShaderCompilerParser();
  void SetIncludeDirectories(const char *src);
  ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset,
                          u8 emit, VirtualStackAllocator *memory);

  u8 data[0x45c];
};

extern "C" struct NUDATHDR *NuDatGet(void);
extern "C" void *NuDatSet(void *header);
int NuFileOpen(char *path, int mode);
__int64 NuFileOpenSize(int id);
int NuFileRead(int file, void *buf, int size);
void NuFileClose(int file);
bool ShaderNextDirectory(const char *list, i32 *position, char *entry);
// Stand-in for 0x0069a950 (lives in unk_00699f00.cpp), diagnostics compiled
// out: the varargs keep the calls.
static void Unk_0069a950(...) {}

class ShaderBuilderGen {
public:
  u8 pad4[0x100];
  char include_directories[0x100]; // 0x104
  u8 pad204[4];
  ShaderParserNode *parsed_source; // 0x208
  u8 pad20c[0xca0 - 0x20c];
  ShaderCompilerBufferAllocator source_buffer; // 0xca0
  u8 padcac[0xcb0 - 0xcac];
  u8 parser_memory[4]; // 0xcb0

  bool LoadFile(const char *name);

  ShaderParserNode *ParseFile(const char *filename,
                              ShaderCompilerBufferAllocator *input, i32 offset,
                              VirtualStackAllocator *memory);
  virtual void Vfn0();
  virtual void Vfn1();
  virtual void Vfn2();
  virtual void Vfn3();
  virtual void Vfn4();
  // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
  virtual void buildHeader(ShaderMtlDescFilter const *filter,
                           PreInterpretor &interp);
  virtual void buildHeader(nushadermtldesc_s const *desc,
                           PreInterpretor &interp);
};

class HLSLShaderBuilder : public ShaderBuilderGen {
public:
  // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
  virtual void buildHeader(ShaderMtlDescFilter const *filter,
                           PreInterpretor &interp);
  virtual void buildHeader(nushadermtldesc_s const *desc,
                           PreInterpretor &interp);
};

class ShaderBuildView {
public:
  void *compile(void *a, void *b, void *c, i32 flags, void *d);
  char pad0[0x208];
  void *result;
  char pad20c[0xca0 - 0x20c];
  char buf_ca0[0x10];
  char buf_cb0[4];
  bool compileInto(void *a, void *b);
};

// FUNCTION: LEGOBATMAN 0x0069ae80
bool ShaderBuildView::compileInto(void *a, void *b) {
  result = compile(a, b, buf_ca0, 0x10400, buf_cb0);
  return result != 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_compiler.cpp
// FUNCTION: LEGOBATMAN 0x0069aec0
ShaderParserNode *
ShaderBuilderGen::ParseFile(const char *filename,
                            ShaderCompilerBufferAllocator *input, i32 offset,
                            VirtualStackAllocator *memory) {
  char directory[0x100];
  char path[0x100];
  i32 position = 0;
  int file = 0;
  void *dat = NuDatGet();
  i32 size;
  NuDatSet(0);
  do {
    if (!ShaderNextDirectory(include_directories, &position, directory)) {
      break;
    }
    sprintf(path, "%s\\%s", directory, filename);
    file = NuFileOpen(path, 0);
  } while (file == 0);
  NuDatSet(dat);
  if (file == 0) {
    Unk_0069a950(path, include_directories);
  }
  size = (i32)NuFileOpenSize(file);
  if (size <= 0) {
    Unk_0069a950();
    return 0;
  }
  input->Clear();
  input->SetLength(offset + size);
  NuFileRead(file, input->GetData() + offset, size);
  NuFileClose(file);
  memset(input->GetData(), ' ', offset);
  for (i32 i = 0; i < offset; i += 100) {
    input->GetData()[i] = '\n';
  }
  ShaderCompilerParser parser;
  parser.SetIncludeDirectories(directory);
  return parser.Parse(input, offset, 1, memory);
}

// The filter overload, called non-virtually from HLSLShaderBuilder's
// (0x69c830): describes the material to the shader preprocessor.
// FUNCTION: LEGOBATMAN 0x0069b0a0
void ShaderBuilderGen::buildHeader(ShaderMtlDescFilter const *filter_,
                                   PreInterpretor &interp) {
  ShaderMtlFilterView *filter = (ShaderMtlFilterView *)filter_;
  const ShaderMtlFilterDesc *desc = filter->descriptor;
  u8 used_uvs[4] = {0, 0, 0, 0};
  const char *uv_functions[4] = {"FUNC_UVSET_0", "FUNC_UVSET_1", "FUNC_UVSET_2",
                                 "FUNC_UVSET_3"};
  const char *uv_names[4] = {"varying_uvSet0", "varying_uvSet1",
                             "varying_uvSet2", "varying_uvSet3"};
  const char *vertex_uvs[4] = {"vs_uvSet0", "vs_uvSet1", "vs_uvSet2",
                               "vs_uvSet3"};
  const char *combine[5] = {"DISABLE", "COMBINE_OVER", "COMBINE_ADD",
                            "COMBINE_SUBTRACT", "COMBINE_MULTIPLY"};
  const char *numbers[17] = {"0", "1",  "2",  "3",  "4",  "5",  "6",  "7", "8",
                             "9", "10", "11", "12", "13", "14", "15", "16"};
  const i32 profile = interp.profile;
  if (profile == 4) {
    interp.addSymbol("VERTEX_SHADER_VERSION", "30", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "30", false);
  } else if (profile == 3) {
    interp.addSymbol("VERTEX_SHADER_VERSION", "21", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "21", false);
  } else if (profile == 2) {
    interp.addSymbol("VERTEX_SHADER_VERSION", "20", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "20", false);
  } else if (profile == 1) {
    interp.addSymbol("VERTEX_SHADER_VERSION", "11", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "11", false);
  } else {
    interp.addSymbol("VERTEX_SHADER_VERSION", "0", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "0", false);
  }
  interp.addSymbol("BUILD_EFFECT", NULL, false);
  if (filter->IsAlphaBlended()) {
    interp.addSymbol("ALPHA_BLENDED", NULL, false);
  }
  if (!filter->IsVariantOrLayerFlag12() && !filter->HasPrelightFx()) {
    interp.addSymbol("INCORPORATE_VERTEX_COLOURS", NULL, false);
  }
  bool nvidia_profile = profile == 4 && g_unk009d0ea4 == 0x10de;
  interp.addSymbol("BACKBUFFER_INVERTED", NULL, false);
  if (g_unk009d0ea4 == 0x1002) {
    interp.addSymbol("ATI", NULL, false);
  }
  interp.addSymbol("ADJUSTED_LIGHTING_SUPPORTED", NULL, false);
  if (filter->HasVtfNormal()) {
    used_uvs[desc->sampler_indices[5] - 1] = 1;
    interp.addSymbol(uv_functions[desc->sampler_indices[5] - 1],
                     "UVSET_ANIMATION", false);
    interp.addSymbol("VTF_NORMAL_UVSET", uv_names[desc->sampler_indices[5] - 1],
                     true);
    interp.addSymbol("FUNC_fs_computeVTFNormal", "VTF_SURFACE_NORMAL_MAP",
                     false);
  }
  if (filter->HasLego()) {
    interp.addSymbol("LEGO", NULL, false);
  }
  if (nvidia_profile) {
    if (filter->HasWind() && filter->HasVertexPlant()) {
      if (filter->HasCarPaint()) {
        interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_PLANT2", false);
      } else {
        interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_PLANT", false);
      }
      interp.addSymbol("WIND", NULL, false);
    }
    if (filter->HasPlantWind() && filter->HasVertexPlant()) {
      interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_PLANT2", false);
      interp.addSymbol("WIND", NULL, false);
    }
    if (filter->HasWindOnly() && filter->HasVertexPlant()) {
      interp.addSymbol("WIND", NULL, false);
    }
  }
  if (filter->HasVertexFastBlend()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_FAST_BLEND", false);
  } else if (nvidia_profile && filter->HasVertexFetch()) {
    used_uvs[desc->sampler_indices[5] - 1] = 1;
    interp.addSymbol(uv_functions[desc->sampler_indices[5] - 1],
                     "UVSET_ANIMATION", false);
    interp.addSymbol("VERTEX_FETCH_UVSET",
                     vertex_uvs[desc->sampler_indices[5] - 1], true);
    interp.addSymbol("FUNC_pipePosition", "VERTEX_FETCH_DISPLACEMENT", false);
  } else if (filter->HasRefractedGlass() &&
             ((PC_SHADER_MATERIAL_FILTER *)filter)->HasVertexSkin()) {
    interp.addSymbol("FUNC_pipePosition",
                     "VERTEX_TRANSFORM_REFRACTED_GLASS_SKINNING", false);
    interp.addSymbol("FUNC_computeNormal", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeTangent", "VERTEX_TRANSFORM_SKINNING", false);
  } else if (filter->HasRefractedGlass() || filter->HasRefractedGlassSm11()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_REFRACTED_GLASS",
                     false);
  } else if (filter->HasWater()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_WATER", false);
  } else if (filter->HasVertexRaw()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_RAW", false);
  } else if (((PC_SHADER_MATERIAL_FILTER *)filter)->HasVertexSkin()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeNormal", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeTangent", "VERTEX_TRANSFORM_SKINNING", false);
  } else if (((PC_SHADER_MATERIAL_FILTER *)filter)->HasVertexSkinAlt()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeNormal", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeTangent", "VERTEX_TRANSFORM_SKINNING", false);
  }
  if (filter->HasVertexGroup()) {
    interp.addSymbol("VERTEX_GROUP", NULL, false);
  }
  if (filter->HasWaterCoefAmplitude()) {
    interp.addSymbol("FUNC_WATERCOEF", "WATERCOEF_AMPLITUDE", true);
  }
  if (SHADER_FILTER_LAYER_BIT(filter, 1)) {
    used_uvs[desc->sampler_indices[0] - 1] = 1;
    interp.addSymbol("SURFACE_UVSET", uv_names[desc->sampler_indices[0] - 1],
                     true);
    interp.addSymbol("SURFACE_TYPE", "SURFACE_PARALLAX_MAP", false);
  } else if (SHADER_FILTER_LAYER_BIT(filter, 0)) {
    used_uvs[desc->sampler_indices[0] - 1] = 1;
    interp.addSymbol("SURFACE_UVSET", uv_names[desc->sampler_indices[0] - 1],
                     true);
    interp.addSymbol("SURFACE_TYPE", "SURFACE_NORMAL_MAP", false);
  } else {
    interp.addSymbol("SURFACE_TYPE", "SURFACE_SMOOTH", false);
  }
  if (SHADER_FILTER_LAYER_BIT(filter, 1) &&
      filter->descriptor->lightmap_tids[1] > filter->parameter) {
    interp.addSymbol("SURFACE_TYPE2", "SURFACE_PARALLAX_MAP", false);
    interp.addSymbol("LAYER1_UVSET", uv_names[desc->sampler_indices[2] - 1],
                     true);
  } else if (SHADER_FILTER_LAYER_BIT(filter, 0) &&
             filter->descriptor->lightmap_tids[1] > filter->parameter) {
    interp.addSymbol("SURFACE_TYPE2", "SURFACE_NORMAL_MAP", false);
    interp.addSymbol("LAYER1_UVSET", uv_names[desc->sampler_indices[2] - 1],
                     true);
  } else {
    interp.addSymbol("SURFACE_TYPE2", "SURFACE_SMOOTH", false);
  }
  if (filter->HasLayerVertexFlag8()) {
    interp.addSymbol("LAYER0_COLORSET", "0", false);
  }
  if (((PC_SHADER_MATERIAL_FILTER *)filter)->HasLayer(0)) {
    interp.addSymbol("COMBINE_OP_0", "COMBINE_BASE", false);
    if (((LayerCheck *)filter)->Check(0)) {
      interp.addSymbol("LAYER0_UVSET", "varying_uvSet0", true);
      used_uvs[0] = 1;
      if (filter->descriptor->extra_texture > 0 &&
          filter->descriptor->environment_texture > 0) {
        interp.addSymbol("TEXTURE_ANIMATION_MAP", NULL, false);
      }
    } else {
      interp.addSymbol("LAYER0_DIFFUSEENABLE", NULL, false);
    }
  }
  if (((PC_SHADER_MATERIAL_FILTER *)filter)->HasLayer(1)) {
    interp.addSymbol("COMBINE_OP_1", combine[desc->blend_ops[0]], true);
    if ((u8)((PC_SHADER_MATERIAL_FILTER *)filter)->HasEnoughLayers(1)) {
      interp.addSymbol("LAYER1_ALPHA", NULL, false);
      interp.addSymbol("LAYER1_COLORSET", "varying_colorSet1", true);
    }
    if (((LayerCheck *)filter)->Check(1)) {
      interp.addSymbol("LAYER1_UVSET", uv_names[desc->sampler_indices[2] - 1],
                       true);
      used_uvs[desc->sampler_indices[2] - 1] = 1;
    } else {
      interp.addSymbol("LAYER1_DIFFUSEENABLE", NULL, false);
    }
  }
  if (((PC_SHADER_MATERIAL_FILTER *)filter)->HasLayer(2)) {
    interp.addSymbol("COMBINE_OP_2", combine[desc->blend_ops[1]], true);
    if ((u8)((PC_SHADER_MATERIAL_FILTER *)filter)->HasEnoughLayers(2)) {
      interp.addSymbol("LAYER2_ALPHA", NULL, false);
      interp.addSymbol("LAYER1_COLORSET", "varying_colorSet1", true);
    }
    if (((LayerCheck *)filter)->Check(2)) {
      interp.addSymbol("LAYER2_UVSET", uv_names[desc->sampler_indices[3] - 1],
                       true);
      used_uvs[desc->sampler_indices[3] - 1] = 1;
    } else {
      interp.addSymbol("LAYER2_DIFFUSEENABLE", NULL, false);
    }
  }
  if (((PC_SHADER_MATERIAL_FILTER *)filter)->HasLayer(3)) {
    interp.addSymbol("COMBINE_OP_3", combine[desc->blend_ops[2]], true);
    if ((u8)((PC_SHADER_MATERIAL_FILTER *)filter)->HasEnoughLayers(3)) {
      interp.addSymbol("LAYER3_ALPHA", NULL, false);
      interp.addSymbol("LAYER1_COLORSET", "varying_colorSet1", true);
    }
    if (((LayerCheck *)filter)->Check(3)) {
      interp.addSymbol("LAYER3_UVSET", uv_names[desc->sampler_indices[4] - 1],
                       true);
      used_uvs[desc->sampler_indices[4] - 1] = 1;
    } else {
      interp.addSymbol("LAYER3_DIFFUSEENABLE", NULL, false);
    }
  }
  if (filter->HasSmoothSpecular()) {
    interp.addSymbol("SMOOTH_SPECULAR", NULL, false);
  }
  if (filter->HasDiffuseEnv() && ((Unk_0069a240 *)filter)->FUN_0069a240()) {
    interp.addSymbol("DIFFUSE_ENV_SPECULAR", NULL, false);
    if (filter->HasDiffuseEnvFresnel()) {
      interp.addSymbol("DIFFUSE_ENV_FRESNEL", NULL, false);
    }
  }
  if (!filter->IsVariantOrLayerFlag12()) {
    if (filter->HasDiffuseEnv()) {
      interp.addSymbol("DIFFUSE_ENV", NULL, false);
    }
    if (filter->ModulatesAmbient()) {
      interp.addSymbol("MODULATE_AMB_INC", NULL, false);
    }
    if (filter->HasGooch()) {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_GOOCH", false);
    } else if (filter->HasAniso()) {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_ANISO", false);
      if (((Unk_0069a060 *)filter)->FUN_0069a060()) {
        interp.addSymbol("ANISO_FLIP", NULL, false);
      }
    } else if (!filter->HasNoExtraLighting()) {
      if (((Unk_0069a1b0 *)filter)->FUN_0069a1b0()) {
        interp.addSymbol("LIGHTING_STAGE", "LIGHTING_PHONG", false);
      } else {
        interp.addSymbol("LIGHTING_STAGE", "LIGHTING_LAMBERT", false);
      }
    }
  } else if (filter->HasPrelightFx()) {
    interp.addSymbol("PRELIGHT_FX", NULL, false);
    if (((Unk_0069a1b0 *)filter)->FUN_0069a1b0() || filter->HasAniso()) {
      interp.addSymbol("PRELIGHT_FX_LIVE_SPECULAR", NULL, false);
    }
    if (filter->HasGooch()) {
      interp.addSymbol("LIGHTING_STAGE", "DISABLE", false);
    } else if (filter->HasAniso()) {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_ANISO", false);
      if (((Unk_0069a060 *)filter)->FUN_0069a060()) {
        interp.addSymbol("ANISO_FLIP", NULL, false);
      }
    } else if (((Unk_0069a1b0 *)filter)->FUN_0069a1b0()) {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_PHONG", false);
    } else {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_LAMBERT", false);
    }
  } else {
    interp.addSymbol("LIGHTING_STAGE", "DISABLE", false);
  }
  if (filter->HasCarPaint() && !filter->HasWind() &&
      !filter->HasSmoothLightmap()) {
    interp.addSymbol("CAR_PAINT", NULL, false);
  }
  interp.addSymbol("LIGHTING_LIGHTS_COUNT", "3", false);
  if (filter->GetPointLightCount()) {
    interp.addSymbol("DYNAMIC_POINT_LIGHTS", NULL, false);
    interp.addSymbol("g_pointLightCount", numbers[filter->GetPointLightCount()],
                     true);
  }
  if (filter->GetSpotLightCount()) {
    interp.addSymbol("DYNAMIC_SPOT_LIGHTS", NULL, false);
    interp.addSymbol("g_spotLightCount", numbers[filter->GetSpotLightCount()],
                     true);
  }
  if (filter->HasSmoothLightmap() || ((Unk_0069a310 *)filter)->FUN_0069a310()) {
    if (profile == 1) {
      if (desc->selector.lightmap_uv_set <= 0) {
        interp.addSymbol("LIGHTMAP_UVSET", uv_names[desc->lightmap_uv - 1],
                         true);
        used_uvs[desc->lightmap_uv - 1] = 1;
      } else {
        interp.addSymbol("LIGHTMAP_UVSET",
                         uv_names[desc->selector.lightmap_uv_set], true);
        used_uvs[desc->selector.lightmap_uv_set] = 1;
      }
    } else {
      interp.addSymbol("LIGHTMAP_UVSET", uv_names[desc->lightmap_uv - 1], true);
    }
    bool smooth = false;
    if (((Unk_0069a310 *)filter)->FUN_0069a310() && !g_unk0094c0bb) {
      smooth = true;
    }
    if (filter->HasSmoothLightmap() || smooth) {
      interp.addSymbol("LIGHTMAP_STAGE", "LIGHTMAP_SMOOTH", false);
    } else if (((Unk_0069a310 *)filter)->FUN_0069a310()) {
      interp.addSymbol("LIGHTMAP_STAGE", "LIGHTMAP_DIRECTIONAL", false);
    }
  } else {
    interp.addSymbol("LIGHTMAP_STAGE", "DISABLE", false);
  }
  bool environment = false;
  if (filter->HasEnvmapCube() || filter->HasLego() ||
      filter->HasRefractedGlass() || filter->HasRefractedGlassSm11()) {
    environment = true;
    if (profile <= 1) {
      interp.addSymbol("ENVMAP_STAGE", "ENVMAP_CUBE_SM11", false);
    } else {
      interp.addSymbol("ENVMAP_STAGE", "ENVMAP_CUBE", false);
    }
    if (filter->HasRefractedGlass() || filter->HasRefractedGlassSm11()) {
      interp.addSymbol("SPECULAR_STAGE", "SPECULAR_PHONG", false);
    }
  } else if (filter->HasShinemap()) {
    environment = true;
    interp.addSymbol("ENVMAP_STAGE", "PS2_SHINEMAP", false);
  } else if (((Unk_0069a130 *)filter)->FUN_0069a130()) {
    environment = true;
    interp.addSymbol("ENVMAP_STAGE", "ENVMAP_SPHERE", false);
  }
  bool lighting = ((Unk_0069a1b0 *)filter)->FUN_0069a1b0() ||
                  filter->HasAniso() || filter->HasNoExtraLayer() ||
                  filter->HasNoExtraLighting() ||
                  filter->HasDiffuseEnvFresnel() ||
                  ((Unk_0069a240 *)filter)->FUN_0069a240();
  if (environment || lighting) {
    if (profile != 1) {
      interp.addSymbol("REFLECTIVITY_STAGE", NULL, false);
    }
    if (filter->HasSpecular()) {
      interp.addSymbol("SPECULAR_UVSET", uv_names[desc->sampler_indices[1] - 1],
                       true);
      used_uvs[desc->sampler_indices[1] - 1] = 1;
    } else {
      interp.addSymbol("SPECULAR_SPECULARENABLE", NULL, false);
    }
    if (SHADER_FILTER_LAYER_BIT(filter, 20) &&
        filter->descriptor->lightmap_tids[0] > filter->parameter) {
      interp.addSymbol("REFLECTIVITY_STAGE2", NULL, false);
      interp.addSymbol("LAYER1_UVSET", uv_names[desc->sampler_indices[2] - 1],
                       true);
    } else if (SHADER_FILTER_LAYER_BIT(filter, 20) &&
               filter->descriptor->lightmap_tids[0] <= filter->parameter) {
      interp.addSymbol("REFLECTIVITY_STAGE2", NULL, false);
      interp.addSymbol("SPECULAR_SPECULARENABLE2", NULL, false);
    }
  }
  if ((filter->HasFresnelCentreAlpha() || filter->HasFresnelFinAlpha() ||
       environment || lighting || ((Unk_0069a180 *)filter)->FUN_0069a180()) &&
      filter->HasFresnel()) {
    interp.addSymbol("FRESNEL_STAGE", "YES", false);
  } else {
    interp.addSymbol("FRESNEL_STAGE", "DISABLE", false);
  }
  if (filter->HasFresnelEdgeAlpha()) {
    interp.addSymbol("FRESNEL_EDGE_ALPHA", NULL, false);
  }
  if (filter->HasFresnelFinAlpha()) {
    interp.addSymbol("FRESNEL_FIN_ALPHA", NULL, false);
  }
  if (filter->HasFresnelCentreAlpha()) {
    interp.addSymbol("FRESNEL_CENTRE_ALPHA", NULL, false);
  }
  if (((Unk_0069a180 *)filter)->FUN_0069a180()) {
    if (filter->HasWater()) {
      if (profile == 1) {
        interp.addSymbol("REFRACTION_STAGE", "REFRACTION_WATER_SM11", false);
      } else {
        interp.addSymbol("REFRACTION_STAGE", "REFRACTION_WATER", false);
      }
    } else if (filter->HasRefractedGlass()) {
      interp.addSymbol("REFRACTION_STAGE", "REFRACTION_GLASS", false);
    } else if (filter->HasRefractedGlassSm11()) {
      interp.addSymbol("REFRACTION_STAGE", "REFRACTION_GLASS_SM11", false);
    } else {
      interp.addSymbol("REFRACTION_STAGE", "REFRACTION_DEFAULT", false);
    }
    interp.addSymbol("HORIZONTAL_ONLY_REFRACTION", NULL, false);
  } else {
    interp.addSymbol("REFRACTION_STAGE", "DISABLE", false);
  }
  i32 uv_count = 0;
  for (i32 i = 0; i < 4; ++i) {
    if (used_uvs[i]) {
      interp.addSymbol(uv_functions[i], "UVSET_ANIMATION", false);
      uv_count = i + 1;
    }
  }
  interp.addSymbol("UVSET_COUNT", numbers[uv_count], false);
  if (!filter->ReceivesShadow()) {
    interp.addSymbol("DONT_RECEIVE_SHADOW", NULL, false);
  }
  if (filter->deferred_path) {
    interp.addSymbol("DEFERRED_MATERIAL", NULL, false);
    interp.addSymbol("ALBEDO_OUTPUT", "2", true);
  }
  if (filter->normal_path) {
    interp.addSymbol("NORMAL_OUTPUT", "1", true);
    if (!(filter->descriptor->vertex_flags & 0xc)) {
      interp.addSymbol("NORMAL_OUTPUT_IS_NULL", NULL, false);
    }
  }
  if (filter->HasSmoothLightmap() || ((Unk_0069a310 *)filter)->FUN_0069a310() ||
      filter->HasPrelightFx() || filter->IsVariantOrLayerFlag12()) {
    interp.addSymbol("DONT_SELF_SHADOW", NULL, false);
  }
  if (filter->motion_path) {
    interp.addSymbol("MOTION_OUTPUT", "2", true);
  }
  if (filter->depth_path) {
    interp.addSymbol("DEPTHRT_OUTPUT", "3", true);
  }
  if (filter->blended_path) {
    interp.addSymbol("MRT_ALPHABLEND", NULL, false);
  }
  if (filter->variant10) {
    interp.addSymbol("RENDER_FOR_SHADOW", NULL, false);
    interp.addSymbol("DEPTHRT_OUTPUT", "0", true);
  }
  interp.addSymbol("RENDER_TARGET_COUNT",
                   numbers[filter->target_count < 1 ? 1 : filter->target_count],
                   true);
  if (filter->motion_path &&
      (((PC_SHADER_MATERIAL_FILTER *)filter)->HasVertexSkin() ||
       ((PC_SHADER_MATERIAL_FILTER *)filter)->HasVertexSkinAlt())) {
    interp.addSymbol("HACK_MOTION_VECTOR_NULL", NULL, false);
  }
  interp.addSymbol("COLOR_FACTOR", "1.0", true);
  if (!filter->HasVertexRaw() && filter->variant10 == 0 && profile != 1) {
    interp.addSymbol("FOG_STAGE", "FOG_VERTEX_PLANAR_EXPONENTIAL2", false);
  }
  if (filter->FlipsParallax()) {
    interp.addSymbol("FLIP_PARALLAX", NULL, false);
  }
  if (filter->HasDapple()) {
    interp.addSymbol("DAPPLE", NULL, false);
  }
  if (filter->HasFractal()) {
    interp.addSymbol("FRACTAL", NULL, false);
    if (g_unk009d0ea4 != 0x1002 && filter->HasFractalBump()) {
      interp.addSymbol("FRACTAL_BUMP", NULL, false);
    }
  }
  interp.addSymbol("_WINPC", NULL, false);
  if (filter->SwizzlesNormalMaps()) {
    interp.addSymbol("SWIZZLE_NORMAL_MAPS", NULL, false);
  }
  interp.addSymbol("SWIZZLE_PARALLAX_MAPS", NULL, false);
  interp.addSymbol("PACKED_NORMAL", NULL, false);
  interp.addSymbol("PACKED_TANGENT", NULL, false);
  interp.addSymbol("PACKED_TANGENT2", NULL, false);
  interp.addSymbol("PACKED_VECTOR", NULL, false);
  interp.addSymbol("SKIN_WORLD", NULL, false);
}

// FUNCTION: LEGOBATMAN 0x0069c710
bool ShaderBuilderGen::LoadFile(const char *name) {
  parsed_source = ParseFile(name, &source_buffer, 0x10400,
                            (VirtualStackAllocator *)parser_memory);
  return parsed_source != NULL;
}

struct ShaderBlob;

struct ShaderBlobVtbl {
  void *pad[2];
  void(__stdcall *Release)(ShaderBlob *self);
  void *(__stdcall *GetData)(ShaderBlob *self);
  i32(__stdcall *GetSize)(ShaderBlob *self);
};

struct ShaderBlob {
  ShaderBlobVtbl *vtbl;
};

struct ShaderCompiler;

struct ShaderCompilerVtbl {
  void *pad[2];
  void(__stdcall *Release)(ShaderCompiler *self);
  void *pad2[56];
  void(__stdcall *Run)(ShaderCompiler *self, i32 a, ShaderBlob **out, i32 b);
};

struct ShaderCompiler {
  ShaderCompilerVtbl *vtbl;
};

i32 __stdcall ShaderCreateBlob(i32 size, ShaderBlob **out);
i32 __stdcall ShaderAssemble(const char *src, i32 len, i32 a, i32 b, i32 c,
                             ShaderCompiler **out, i32 d);

// FUNCTION: LEGOBATMAN 0x0069c750
i32 __stdcall ShaderBlob_Compile(const char *src, i32 len, void *dest,
                                 i32 unused) {
  ShaderBlob *blob;
  ShaderCompiler *compiler;
  ShaderCreateBlob(0x80, &blob);
  ShaderAssemble(src, len, 0, 0, 0, &compiler, 0);
  compiler->vtbl->Run(compiler, 0, &blob, 0);
  i32 size = blob->vtbl->GetSize(blob);
  NuMemCpy(dest, blob->vtbl->GetData(blob), size);
  blob->vtbl->Release(blob);
  if (compiler)
    compiler->vtbl->Release(compiler);
  return size;
}

// FUNCTION: LEGOBATMAN 0x0069c7f0
void HLSLShaderBuilder::buildHeader(nushadermtldesc_s const *desc,
                                    PreInterpretor &interp) {
  ShaderMtlDescFilter filter(desc, 0, 0, 0);
  buildHeader(&filter, interp);
}

// FUNCTION: LEGOBATMAN 0x0069c830
void HLSLShaderBuilder::buildHeader(ShaderMtlDescFilter const *filter,
                                    PreInterpretor &interp) {
  ShaderBuilderGen::buildHeader(filter, interp);
  interp.addSymbol("BUILD_VERTEX_SHADER", 0, false);
  interp.addSymbol("BUILD_PIXEL_SHADER", 0, false);
  interp.addSymbol("HLSL_LANGUAGE", 0, false);
  interp.addSymbol("COLOR_FACTOR", "2.0", true);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0069c7f0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}
