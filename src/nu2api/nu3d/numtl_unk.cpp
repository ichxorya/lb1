// nu2api/nu3d/numtl_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nucore/common.h"
#include "../nucore/nuthread.h"
#include "../numath/nufloat.h"
#include "../numath/nutrig.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include <string.h>

typedef struct numtl_s {
  unsigned char pad0[0x1d0];
  // NUSHADERMTLDESC shader is at 0xb4 (saga-pc nu2api/nu3d/numtl.h);
  // animation_offsets sits at 0x11c inside it.
  f32 animation_offsets[4][2]; // 0x1d0
  unsigned char pad1[0x2c0 - 0x1f0];
  u16 version; // 0x2c0, bumped by NuMtlUpdate
  u16 filler5;
} NUMTL;

extern "C" void NuMtlUpdatePS(NUMTL *mtl);

#if 0
typedef int32_t i32;
typedef i32 NUCOLOUR32;

struct nushaderobject_s {
    NUSHADEROBJECTGLSL glsl;
    NUSHADERUSAGEMASK *usage_mask;
    i32 last_uniform_frame;   // 0x20
    void *last_light_packet;  // 0x24
    void *last_camera_packet; // 0x28
    GLSLParameter parameters[NUSHADEROBJECT_PARAMETERS_COUNT];
    // Present in both serialized objects and the original manager slot stride.
    u8 unknown_0x304[4];
};
typedef nushaderobject_s NUSHADEROBJECT;

struct nushaderobjectglsl_s {
    NUSHADEROBJECTBASE base;
    GLuint program;
    GLuint vertex_shader;
    GLuint fragment_shader;
};
typedef struct nushaderobjectglsl_s NUSHADEROBJECTGLSL;

struct GLSLParameter {
    i16 location;
    union {
        u8 element_count_and_setter;
        struct {
            u8 setter_class : 2;
            u8 element_count : 6;
        };
    };
    u8 array_size;
    u8 semantic;
    union {
        u8 type_and_flags;
        struct {
            u8 parameter_type : 4;
            u8 flags : 4;
        };
    };
    u8 reserved[2];

#ifdef __cplusplus
    void setElementsMatrix(i32 first_element, i32 count, const f32 *values) __attribute__((weak));
#endif
};

typedef struct nushadermtldesc_s {
    u32 flags; // 0x000

    i32 diffuse_map_tex_id[4];   // 0x004
    NUCOLOUR32 diffuse_color[4]; // 0x014

    f32 unknown_24;         // 0x024
    u8 unknown_28[0x0c];    // 0x028..0x033
    i32 lightmap_tex_id[2]; // 0x034
    u8 unknown_3c[0x08];    // 0x03C..0x043

    u8 blend_op2;  // 0x044 (0xff = no shader retrieval)
    u8 blend_op3;  // 0x045
    u8 blend_op4;  // 0x046
    u8 unknown_47; // 0x047

    i32 specular_map_tid;   // 0x048
    i32 normal_map_tid;     // 0x04C
    i32 envmap_cubic_tid;   // 0x050
    i32 shine_map_ps2_tid;  // 0x054
    i32 vtf_height_map_tid; // 0x058
    i32 vtf_normal_map_tid; // 0x05C

    u8 unknown_60[0x48]; // 0x060..0x0A7
    u8 unknown_a8;       // 0x0A8 (texture-count-ish, forced >= 1)
    u8 unknown_a9[0x63]; // 0x0A9..0x10B

    i32 tex_anim_data[4];       // 0x10C
    f32 tex_anim_offsets[4][2]; // 0x11C

    NUVERTEXDESCRIPTOR vtx_desc; // 0x13C

    union {
        struct {
            i16 shader_id;         // 0x140 - assigned by NuMtlUpdatePS
            i16 shader_variant_id; // 0x142 (-1 when unvarianted)
        };
        i16 shader_ids[2];
    };

    NUTEXANIMDATA tex_anim_desc[4]; // 0x144
    u8 unknown_194[4];              // 0x194..0x197
    i32 unknown_198;                // 0x198

    u8 unknown_19c[0x18]; // 0x19C..0x1B3
    u8 unknown_1b4;       // 0x1B4
    u8 filler_1b5[3];     // 0x1B5..0x1B7

    u8 flagsbits_1b8; // 0x1B8 (bitfield dword, accessed per-byte)
    u8 byte4;         // 0x1B9 (legacy name: alpha-test select bits)
    u8 flagsbits_1ba; // 0x1BA
    u8 flagsbits_1bb; // 0x1BB

    u32 field_1bc;        // 0x1BC
    u8 unknown_1c0[0x24]; // 0x1C0..0x1E3
    i32 field_1e4;        // 0x1E4
    i32 field_1e8;        // 0x1E8
    u8 unknown_1ec[0x1C]; // 0x1EC..0x207
} NUSHADERMTLDESC;

typedef struct nuvertexdescriptor_s {
    union {
        struct {
            u32 has_position : 1;

            u32 unknown_0_2 : 1;

            u32 has_normal : 1;
            u32 has_packed_normal : 1;
            u32 has_tangent : 1;
            u32 has_packed_tangent : 1;
            u32 has_binormal : 1;
            u32 has_packed_binormal : 1;

            u32 has_diffuse : 1;

            u32 unknown_1_2_4 : 2;
            u32 tex_coord_mode : 3;
            u32 unknown_1_64 : 1;
            u32 unknown_1_128 : 1;

            u32 unknown_2_1 : 1;
            u32 unknown_2_2 : 1;

            u32 has_no_transform : 1;

            u32 unknown_2_8 : 1;
            u32 unknown_2_16 : 1;
            u32 unknown_2_32 : 1;
            u32 unknown_2_64 : 1;
            u32 unknown_2_128 : 1;

            u32 unknown_3_1_2_3 : 3;
            u32 has_half_uvs : 1;
        };

        u32 flags;
    };
} NUVERTEXDESCRIPTOR;

struct nushaderobjectbase_s {
    i32 field0;
    i32 field1;
    u32 key;
    i32 field3;
};
typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;

typedef struct nutexanimdata_s {
    NUTEXANIM_MODE u_mode;
    NUTEXANIM_MODE v_mode;
    u8 padding_02[2];
    f32 u_amplitude;
    f32 v_amplitude;
    f32 u_frequency;
    f32 v_frequency;
} NUTEXANIMDATA;

enum NUTEXANIM_MODE : u8 {
    NUTEXANIM_MODE_NONE = 0,
    NUTEXANIM_MODE_LINEAR = 2,
    NUTEXANIM_MODE_SINE = 3,
    NUTEXANIM_MODE_COSINE = 4,
};

void NuShaderManagerReleaseShader(Unk00693010Shader *shader);

extern "C" NUSHADEROBJECT *NuShaderManagerGetShaderById(i32 id);

extern "C" void *NuShaderManagerRetrieveShader(NUSHADERMTLDESC *desc, void *mtl);

extern "C" void *NuShaderManagerRetrieveShaderVariant(NUSHADERMTLDESC *desc, void *mtl, i32 variant);

NuVertexFormatPS *NuGetVertexDeclaration(NUVERTEXDESCRIPTOR vtx_desc);

#endif

struct Unk00693010Shader;
void NuShaderManagerReleaseShader(Unk00693010Shader *shader);
char *Unk_006930b0(u32 index);
extern "C" void *NuShaderManagerRetrieveShader(const void *desc,
                                               const void *material);
extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc,
                                                      const void *material,
                                                      i32 variant);
i32 FUN_007a46d0(i32 a, i32 b);

class CD3DCore {
public:
  i32 FUN_0052bac0();
  i32 FUN_0052bae0();
  void FUN_0052bb00(char a, char b, i32 mode);
};
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCore g_d3dCoreGrab;

struct MtlShaderFlags1f0 {
  u32 lo : 11;
  u32 tex_units : 3;
  u32 mid : 4;
  u32 is_2d : 1;
  u32 hi : 13;
};

// The fields of the material that NuMtlUpdatePS reads.
struct MtlUpdateView {
  char pad00[0x3c];
  i32 f3c;
  u32 flags40;
  u32 flags44;
  char pad48[0x74 - 0x48];
  i16 tex_id;
  char pad76[0x15c - 0x76];
  u8 b15c;
  char pad15d[0x1f0 - 0x15d];
  MtlShaderFlags1f0 flags1f0;
  i16 shader_id;
  i16 shader_variant_id;
  char pad1f8[0x270 - 0x1f8];
  u32 flags270;
  char pad274[0x2bc - 0x274];
  i32 f2bc;
};

// FUNCTION: LEGOBATMAN 0x006ef910
extern "C" void NuMtlUpdatePS(NUMTL *material) {
  MtlUpdateView *mtl = (MtlUpdateView *)material;
  if (mtl->tex_id > 0) {
    if (mtl->b15c <= 0) {
      mtl->b15c = 1;
    }
    if (mtl->flags1f0.tex_units <= 0) {
      mtl->flags1f0.tex_units = 1;
    }
  }
  if ((mtl->flags44 & 0x800000) && mtl->f3c == 0) {
    mtl->flags1f0.is_2d = 1;
  }
  if (mtl->shader_id > 0) {
    NuShaderManagerReleaseShader(
        (Unk00693010Shader *)Unk_006930b0(mtl->shader_id));
  }
  if (mtl->shader_variant_id > 0) {
    NuShaderManagerReleaseShader(
        (Unk00693010Shader *)Unk_006930b0(mtl->shader_variant_id));
  }
  if (mtl->flags270 & 0x2000) {
    mtl->flags40 &= 0xffff3fff;
  }
  if ((mtl->flags44 & 0x800000) && mtl->f3c == 0) {
    mtl->shader_id =
        *(i16 *)NuShaderManagerRetrieveShader((char *)mtl + 0xb4, mtl);
  } else {
    i16 *a = (i16 *)NuShaderManagerRetrieveShaderVariant(
        (char *)mtl + 0xb4, mtl, g_d3dCoreGrab.FUN_0052bac0());
    i16 *b = (i16 *)NuShaderManagerRetrieveShaderVariant(
        (char *)mtl + 0xb4, mtl, g_d3dCoreGrab.FUN_0052bae0());
    mtl->shader_id = *a;
    mtl->shader_variant_id = *b;
  }
  mtl->f2bc = FUN_007a46d0(*(i32 *)&mtl->flags1f0, 0);
}

void NuMtlAnimateShaderMtlTextures(f32 frame_time);

void NuDisplayListAnimateMtls(f32 frame_time);

extern f32 FrameMaterialAnimationSpeed;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006efa40
void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v) {
  mtl->animation_offsets[layer][0] = u;
  mtl->animation_offsets[layer][1] = v;
}

extern f32 FrameShaderMaterialAnimationTime;
extern i32 FrameShaderMaterialFirstCall;
struct UnkAnimMtl {
  char pad[0x1d0];
  f32 animation_offsets[4][2];
};
struct UnkAnimGScene {
  char pad[0x158];
  i32 shader_texture_animation_enabled;
};
struct UnkAnimDisplay {
  char pad[0x4c];
  i32 material_count;
  UnkAnimMtl **display_materials;
  char pad2[0x24];
  UnkAnimGScene *gscene;
};
struct UnkAnimSceneList {
  i32 count;
  UnkAnimDisplay *scenes[1];
};
extern UnkAnimSceneList PCDisplaySceneList;

struct MtlShaderDescBlob {
  u32 w[0x82];
};
struct MtlColourView {
  char pad0[0x54];
  f32 r, g, b;
  char pad60[0xb4 - 0x60];
  MtlShaderDescBlob desc;
};

// FUNCTION: LEGOBATMAN 0x006efa60
void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src) {
  mtl->desc = *src;
  f64 k = 255.0;
  f64 r = mtl->desc.w[5] & 0xff;
  f64 g = (mtl->desc.w[5] >> 8) & 0xff;
  f64 b = (mtl->desc.w[5] >> 16) & 0xff;
  mtl->r = (f32)(r / k);
  mtl->g = (f32)(g / k);
  mtl->b = (f32)(b / k);
}

// FUNCTION: LEGOBATMAN 0x006efac0
void NuMtlAnimateShaderMtlTextures(f32 frame_time) {
  i32 i;
  FrameShaderMaterialAnimationTime += frame_time;
  if (FrameShaderMaterialFirstCall != 0) {
    for (i = 0; i < PCDisplaySceneList.count; ++i) {
      UnkAnimDisplay *scene = PCDisplaySceneList.scenes[i];
      if (scene->gscene->shader_texture_animation_enabled != 0) {
        i32 j;
        for (j = 0; j < scene->material_count; ++j) {
          UnkAnimMtl *material = scene->display_materials[j];
          i32 layer;
          for (layer = 0; layer < 4; ++layer) {
            material->animation_offsets[layer][0] = 0.0f;
            material->animation_offsets[layer][1] = 0.0f;
          }
        }
      }
    }
    FrameShaderMaterialFirstCall = 0;
  }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006efb50
void NuMtlAnimate(f32 frame_time) {
  NuDisplayListAnimateMtls(frame_time * FrameMaterialAnimationSpeed);
  NuMtlAnimateShaderMtlTextures(frame_time);
}

#include "../numath/nuvec.h"

struct PS {
  u32 d[9];
};
struct MtlView {
  union {
    u16 flags;
    struct {
      i16 in_use : 1;
      i16 flag_02 : 1;
      i16 flag_04 : 1;
      i16 flag_08 : 1;
      i16 sort_layer : 8;
    };
  };
  u16 unknown_002;
  PS print_stream;
  u32 r28, r2c;
  MtlView *next;
  u32 r34, r38;
  void *display_list;
  char pad[0x2c4 - 0x40];
};

struct Unk006efb80Obj {
  char pad0[0x74];
  i16 s74;
  char pad76[0xb8 - 0x76];
  i32 f_b8;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006efb80
i32 Unk006efb80Obj::Get() {
  if (s74 != 0)
    return s74;
  return f_b8;
}

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
static i32 g_unk_depth_mode;
static void FUN_006e5b20(i32 mode) {
  g_unk_depth_mode = mode;
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 1:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 2:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    break;
  case 3:
    PCDeviceSetRenderState(7, 0);
    break;
  }
}
extern u8 g_unk0094e324;
extern i32 g_unk009d6b64;
// Stand-in for 0x006e5bb0 (lives in pc/nutex_pc.cpp): gives FUN_006efba0 its
// register convention.
static void FUN_006e5bb0(i32 mode, u32 arg) {
  if (g_unk0094e324 != 0 && g_unk009d6b64 == mode && mode != 10) {
    return;
  }
  PCDeviceSetRenderState(0xce, 0);
  switch (mode) {
  case 0:
  case 15:
    PCDeviceSetRenderState(0x1b, 0);
    break;
  case 1:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    break;
  case 2:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 2);
    break;
  case 3:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 3);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 2);
    break;
  case 10:
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, arg);
    PCDeviceSetRenderState(0x19, 7);
    break;
  }
  g_unk009d6b64 = mode;
}
void FUN_00692d10(i32 a, void *b);
extern u32 g_unk009a21c4[4];
extern u32 g_unk00b109c0[4];
extern i32 g_unk029dcd9c;
extern f32 g_unk009a195c;

struct Unk006efba0Mtl {
  char pad0[0x40];
  u32 attribs;
  char pad44[0x1f0 - 0x44];
  u32 f1f0;
};

// FUNCTION: LEGOBATMAN 0x006efba0
void FUN_006efba0(Unk006efba0Mtl *m) {
  FUN_006e5b20((m->attribs >> 14) & 3);
  if (m->f1f0 & 0x100000) {
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, 2);
    PCDeviceSetRenderState(0x19, 5);
  } else {
    switch ((m->attribs >> 20) & 7) {
    case 5: {
      PCDeviceSetRenderState(0xf, 1);
      u32 a = ((m->attribs >> 23) & 0xff) * 2;
      if (a >= 0xff) {
        a = 0xff;
      }
      PCDeviceSetRenderState(0x18, a);
      PCDeviceSetRenderState(0x19, 7);
      break;
    }
    case 0:
    case 1:
      PCDeviceSetRenderState(0xf, 0);
      break;
    default:
      PCDeviceSetRenderState(0xf, 1);
      PCDeviceSetRenderState(0x18, 0);
      PCDeviceSetRenderState(0x19, 5);
      break;
    }
  }
  u32 flags = m->attribs;
  FUN_006e5bb0(flags & 0xf, (flags >> 23) & 0xff);
  switch ((m->attribs >> 12) & 3) {
  case 2:
    PCDeviceSetRenderState(0x16, 1);
    break;
  case 1:
    if (g_unk029dcd9c != 0) {
      PCDeviceSetRenderState(0x16, 3);
    } else {
      PCDeviceSetRenderState(0x16, 2);
    }
    break;
  case 0:
    if (g_unk029dcd9c != 0) {
      PCDeviceSetRenderState(0x16, 2);
    } else {
      PCDeviceSetRenderState(0x16, 3);
    }
    break;
  }
  g_unk00b109c0[0] = g_unk009a21c4[0];
  g_unk00b109c0[1] = g_unk009a21c4[1];
  g_unk00b109c0[2] = g_unk009a21c4[2];
  g_unk00b109c0[3] = g_unk009a21c4[3];
  FUN_00692d10(0x37, g_unk009a21c4);
  g_unk009a195c = -1.0f;
}

// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;

struct Unk006efcf0Obj {
  u8 pad0[0x40];
  u8 f40; // 0x40
  u8 pad41[0x9c - 0x41];
  u32 f9c; // 0x9c
  u8 pada0[0x130 - 0xa0];
  f32 f130; // 0x130
  u8 pad134[0x1b4 - 0x134];
  f32 f1b4; // 0x1b4
  u8 pad1b8[0x1f4 - 0x1b8];
  i16 f1f4; // 0x1f4
  u8 pad1f6[0x26e - 0x1f6];
  u8 f26e; // 0x26e
  u8 pad26f;
  u32 f270; // 0x270
};

// STUB: LEGOBATMAN 0x006efcf0
void FUN_006efcf0(Unk006efcf0Obj *obj) {
  char *mtl = Unk_006930b0(obj->f1f4);
  char a = (obj->f9c & 0xffffff) != 0;

  if ((obj->f270 & 0x2000) != 0) {
    g_d3dCoreGrab.FUN_0052bb00(1, 1, 0);
    g_d3dCoreGrab.FUN_0052bb00(1, 1, 1);
    g_d3dCoreGrab.FUN_0052bb00(1, 1, 3);
    g_d3dCoreGrab.FUN_0052bb00(1, 1, 4);
  } else if ((obj->f40 & 0xf) == 0) {
    g_d3dCoreGrab.FUN_0052bb00(a, 0, 0);
    g_d3dCoreGrab.FUN_0052bb00((~*(u32 *)(mtl + 0x5ac) & 2) >> 1, 0, 1);
    u32 x = (~*(u32 *)(mtl + 0x5ac) & 8) >> 3;
    g_d3dCoreGrab.FUN_0052bb00(x, x, 3);
    u32 y = (*(u32 *)(mtl + 0x5ac) & 0x20) >> 5;
    g_d3dCoreGrab.FUN_0052bb00(y, y, 4);
  } else if ((obj->f26e & 1) != 0) {
    g_d3dCoreGrab.FUN_0052bb00(a, 1, 0);
    g_d3dCoreGrab.FUN_0052bb00(1, 0, 1);
    g_d3dCoreGrab.FUN_0052bb00(1, 1, 3);
    g_d3dCoreGrab.FUN_0052bb00(1, 1, 4);
  } else {
    g_d3dCoreGrab.FUN_0052bb00(a, 1, 0);
    g_d3dCoreGrab.FUN_0052bb00((~*(u32 *)(mtl + 0x5ac) & 2) >> 1, 0, 1);
    g_d3dCoreGrab.FUN_0052bb00((~*(u32 *)(mtl + 0x5ac) & 8) >> 3, 1, 3);
    g_d3dCoreGrab.FUN_0052bb00((*(u32 *)(mtl + 0x5ac) & 0x20) >> 5, 1, 4);
  }
  if (g_unk0094c0bb != 0) {
    u32 f = obj->f270;
    if ((f & 0x100000) != 0) {
      PCDeviceSetRenderState(0x34, 0);
      return;
    }
    i32 v = (i32)(obj->f130 / 100.0 * 15.0 + 0.5);
    i32 lvl = v > 0xf ? 0xf : v;
    if (obj->f1b4 > 0.0f) {
      if (obj->f1b4 > 0.6666667f) {
        lvl |= 0x30;
      } else if (obj->f1b4 > 1.0f / 3.0f) {
        lvl |= 0x20;
      } else {
        lvl |= 0x10;
      }
    }
    u32 y = (f >> 0x16) & 1;
    if (y != 0) {
      lvl |= 0x40;
    }
    if ((f & 0x100) != 0) {
      lvl |= 0x80;
    }
    if ((obj->f40 & 0xf) != 0 && y == 0) {
      PCDeviceSetRenderState(0x34, 0);
      return;
    }
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0x37, 3);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x39, lvl);
    PCDeviceSetRenderState(0x3a, -1);
    PCDeviceSetRenderState(0x3b, -1);
  } else {
    PCDeviceSetRenderState(0x34, 0);
    if ((obj->f270 & 0x100) != 0) {
      g_d3dCoreGrab.FUN_0052bb00(0, 0, 0);
    } else {
      g_d3dCoreGrab.FUN_0052bb00(0, 1, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f0050
void fun_00601630(MtlView *material, MtlView *source) {
  u16 in_use = material->in_use;
  u16 flag_02 = material->flag_02;
  u16 flag_04 = material->flag_04;
  u16 flag_08 = material->flag_08;
  u16 sort_layer = material->sort_layer;
  u16 unknown_002 = material->unknown_002;
  PS print_stream = material->print_stream;
  u32 r28 = material->r28;
  u32 r2c = material->r2c;
  MtlView *next = material->next;
  u32 r34 = material->r34;
  u32 r38 = material->r38;
  void *display_list = material->display_list;
  *material = *source;
  material->in_use = in_use;
  material->flag_02 = flag_02;
  material->flag_04 = flag_04;
  material->flag_08 = flag_08;
  material->sort_layer = sort_layer;
  material->unknown_002 = unknown_002;
  material->print_stream = print_stream;
  material->r28 = r28;
  material->r2c = r2c;
  material->next = next;
  material->r34 = r34;
  material->r38 = r38;
  material->display_list = display_list;
}

// FUNCTION: LEGOBATMAN 0x006f01e0
void Unk_006f01e0(void) {}

// The fog part of the render state that starts at g_rndr_state_global_id.
struct RenderStateFogView {
  i32 global_id; // 0x00
  u8 pad04[0x0e - 4];
  u16 fog_id; // 0x0e
  u8 pad10[0x240 - 0x10];
  i32 fog_packet;    // 0x240
  i32 fog_enabled;   // 0x244
  f32 fog_near;      // 0x248
  f32 fog_far;       // 0x24c
  i32 fog_colour;    // 0x250
  f32 fog_density;   // 0x254
  f32 fog_value_258; // 0x258
  f32 fog_value_25c; // 0x25c
};

// GLOBAL: LEGOBATMAN 0x00b102d4
extern RenderStateFogView g_rndr_fog_state;

static inline void NuRndrStateSetFogEnabled(i32 enabled) {
  g_rndr_fog_state.fog_enabled = enabled;
  ++g_rndr_fog_state.global_id;
  ++g_rndr_fog_state.fog_id;
  g_rndr_fog_state.fog_packet = 0;
}

static inline void NuRndrStateSetFogState(f32 near_distance, f32 far_distance,
                                          i32 colour, f32 density, f32 h,
                                          f32 i) {
  g_rndr_fog_state.fog_near = near_distance;
  g_rndr_fog_state.fog_far = far_distance;
  g_rndr_fog_state.fog_colour = colour;
  g_rndr_fog_state.fog_density = density;
  g_rndr_fog_state.fog_value_258 = h;
  g_rndr_fog_state.fog_value_25c = i;
  g_rndr_fog_state.fog_packet = 0;
  ++g_rndr_fog_state.global_id;
  ++g_rndr_fog_state.fog_id;
}

// FUNCTION: LEGOBATMAN 0x006f0220
void FUN_006f0220(f32 a, f32 b, i32 c, i32 d, i32 e, i32 f, f32 g, f32 h,
                  f32 i) {
  NuRndrStateSetFogEnabled(1);
  NuRndrStateSetFogState(a, b, c, g, h, i);
}

struct StartupMtl {
  char pad0[0x40];
  u32 word;
  u32 word2;
  char pad48[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b;
  char pad60[0x70 - 0x60];
  f32 opacity;
  u16 tex_id;
  u16 sort_priority;
};
__declspec(noinline) NUMTL *NuMtlCreate(i32 count);
__declspec(noinline) void NuMtlUpdate(NUMTL *mtl);
extern StartupMtl *PCStartupMaterial1;
extern StartupMtl *PCStartupMaterial2;
// FUNCTION: LEGOBATMAN 0x006f0300
void NuRndrInitStartupMaterials(void) {
  PCStartupMaterial1 = (StartupMtl *)(StartupMtl *)NuMtlCreate(1);
  PCStartupMaterial1->diffuse_b = PCStartupMaterial1->diffuse_g =
      PCStartupMaterial1->diffuse_r = 1.0f;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x1000u) | 0x2000u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x8000u) | 0x4000u;
  PCStartupMaterial1->opacity = 0.999f;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & 0xfffffff1u) | 1u;
  PCStartupMaterial1->word2 = (PCStartupMaterial1->word2 & ~2u) | 1u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x200u) | 0x100u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x800u) | 0x400u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x10000u) | 0x20000u;
  PCStartupMaterial1->tex_id = 0;
  PCStartupMaterial1->sort_priority = 0x100;
  NuMtlUpdate((NUMTL *)PCStartupMaterial1);

  PCStartupMaterial2 = (StartupMtl *)(StartupMtl *)NuMtlCreate(1);
  PCStartupMaterial2->diffuse_b = PCStartupMaterial2->diffuse_g =
      PCStartupMaterial2->diffuse_r = 1.0f;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x1000u) | 0x2000u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x8000u) | 0x4000u;
  PCStartupMaterial2->opacity = 0.999f;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & 0xfffffff2u) | 2u;
  PCStartupMaterial2->word2 = (PCStartupMaterial2->word2 & ~2u) | 1u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x200u) | 0x100u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x800u) | 0x400u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x10000u) | 0x20000u;
  PCStartupMaterial2->tex_id = 0;
  PCStartupMaterial2->sort_priority = 0x100;
  NuMtlUpdate((NUMTL *)PCStartupMaterial2);
}

// FUNCTION: LEGOBATMAN 0x006f04e0
i32 Unk_006f04e0(void) { return 0; }

// Scene upload buffer (nugscn_dlist.cpp): start / cursor / end of the
// temporary read buffer.
// GLOBAL: LEGOBATMAN 0x029dcdd8
extern u8 *g_unk029dcdd8;
// GLOBAL: LEGOBATMAN 0x029dcddc
extern u8 *g_unk029dcddc;
// GLOBAL: LEGOBATMAN 0x029dcde0
extern u8 *g_unk029dcde0;
// GLOBAL: LEGOBATMAN 0x009a1e70
extern i32 g_unk009a1e70;
// GLOBAL: LEGOBATMAN 0x00b109a8
extern u32 g_unkb109a8;
// GLOBAL: LEGOBATMAN 0x00b109ac
extern void **g_unkb109ac;
// GLOBAL: LEGOBATMAN 0x00b109b0
extern u32 g_unkb109b0;
// GLOBAL: LEGOBATMAN 0x00b109b4
extern void **g_unkb109b4;
// GLOBAL: LEGOBATMAN 0x00b109b8
extern u32 g_unkb109b8;
// GLOBAL: LEGOBATMAN 0x00b109bc
extern void **g_unkb109bc;
// GLOBAL: LEGOBATMAN 0x0094c074
extern i32 g_unk0094c074;

struct Unk6f0520Buf;
struct Unk6f0520BufVtbl {
  void *pad0[11];
  i32(__stdcall *Lock)(Unk6f0520Buf *self, u32 offset, u32 size, void **data,
                       u32 flags);
  i32(__stdcall *Unlock)(Unk6f0520Buf *self);
};
struct Unk6f0520Buf {
  Unk6f0520BufVtbl *vtbl;
};
struct Unk6f0520Entry {
  u8 pad0[0x2c];
  u32 flags; // 0x2c
  u8 pad30[0x44 - 0x30];
  u32 size; // 0x44
};
struct Unk6f0520Scene {
  u8 pad0[4];
  u32 count;              // 0x04
  Unk6f0520Entry **items; // 0x08
};
struct Unk6f0520Hdr {
  i32 width;
  u32 words[4];
  u32 size; // 0x14
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern i32 NuFileRead(i32 file, void *buf, i32 size);
extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);
void Unk_006e40e0(void);
extern void Unk_006e40c0(void *a);
extern "C" void PCDeviceUnk005313f0(u32 a, u32 b, u32 c);
extern "C" void PCDeviceCreateTextureFromMemoryEx(
    const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage,
    i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
    void *information, void *palette, void **resource);
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, void **resource,
                                          struct HANDLE *shared_handle);
extern void FUN_006e6920(Unk6f0520Entry *info, void *tex, u32 size, void **out);

// STUB: LEGOBATMAN 0x006f0520
i32 FUN_006f0520(VARIPTR *cursor, VARIPTR end, i32 file, void *a4,
                 Unk6f0520Scene *scene) {
  i32 section_size = 0;
  i32 bytes_read;
  u32 i;
  Unk6f0520Hdr hdr;
  u32 &size = hdr.words[0];
  u8 *data;
  void *&locked = *(void **)&hdr.words[1];
  if (g_unk029dcdd8 == 0) {
    g_unk029dcdd8 =
        (u8 *)NuMemAllocFn(g_unk009a1e70,
                           "c:\\tt\\legobatman1_clean\\batman_"
                           "resub2\\nu2api\\nu3d\\pc\\nugscn_dlist.cpp",
                           0x49);
    g_unk029dcde0 = g_unk029dcdd8 + g_unk009a1e70;
  }
  g_unk029dcddc = g_unk029dcdd8;
  g_unkb109a8 = 0;
  g_unkb109ac = 0;
  g_unkb109b0 = 0;
  g_unkb109b4 = 0;
  g_unkb109b8 = 0;
  g_unkb109bc = 0;
  bytes_read = NuFileRead(file, &section_size, 4);
  if (scene != 0) {
    *(u16 *)&g_unkb109b8 = (u16)scene->count;
    g_unkb109bc = (void **)g_unk029dcddc;
    g_unk029dcddc += scene->count * 4;
    memset(g_unkb109bc, 0, scene->count * 4);
    if (scene->count != 0) {
      i = 0;
      do {
        Unk6f0520Entry *entry = scene->items[i];
        data = g_unk029dcddc;
        g_unk029dcddc += entry->size;
        bytes_read += NuFileRead(file, data, entry->size);
        if (entry->flags & 8) {
          g_unkb109bc[i] = 0;
          BeginUnk009d58f4Section();
          PCDeviceUnk005313f0((u32)data, entry->size, (u32)&g_unkb109bc[i]);
          EndUnk009d58f4Section();
          i += 5;
        } else {
          g_unkb109bc[i] = 0;
          FUN_006e6920(entry, data, entry->size, &g_unkb109bc[i]);
        }
        g_unk029dcddc -= entry->size;
        i++;
      } while (i != scene->count);
    }
  } else {
    bytes_read += NuFileRead(file, &g_unkb109b8, 2);
    g_unkb109bc = (void **)g_unk029dcddc;
    g_unk029dcddc += (u16)g_unkb109b8 * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    memset(g_unkb109bc, 0, (u16)g_unkb109b8 * 4);
    for (i = 0; i != (u16)g_unkb109b8; i++) {
      bytes_read += NuFileRead(file, &hdr, 0x18);
      if (hdr.size == 0) {
        g_unkb109bc[i] = 0;
        if (hdr.width < 0) {
          g_unkb109bc[i + 1] = 0;
          g_unkb109bc[i + 2] = 0;
          g_unkb109bc[i + 3] = 0;
          g_unkb109bc[i + 4] = 0;
          g_unkb109bc[i + 5] = 0;
          i += 5;
        }
      } else if (hdr.width == 0) {
        Unk_006e40e0();
        g_unkb109bc[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += hdr.size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          Unk_006e40c0(a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, hdr.size);
        if (hdr.width < 0) {
          hdr.width = -hdr.width;
          BeginUnk009d58f4Section();
          PCDeviceUnk005313f0((u32)data, hdr.size, (u32)&g_unkb109bc[i]);
          EndUnk009d58f4Section();
          g_unkb109bc[i + 1] = 0;
          g_unkb109bc[i + 2] = 0;
          g_unkb109bc[i + 3] = 0;
          g_unkb109bc[i + 4] = 0;
          g_unkb109bc[i + 5] = 0;
          i += 5;
        } else {
          i32 skip = 0;
          if (g_unk0094c074 == 0)
            skip = 1;
          g_unkb109bc[i] = 0;
          BeginUnk009d58f4Section();
          PCDeviceCreateTextureFromMemoryEx(data, hdr.size, -3, -3, -1, 0, 0, 1,
                                            -1, ((skip & 0x1f) << 26) | 5, 0, 0,
                                            0, &g_unkb109bc[i]);
          EndUnk009d58f4Section();
          if (g_unkb109bc[i] == 0) {
            Unk_006e40c0(a4);
            return -1;
          }
        }
        g_unk029dcddc -= hdr.size;
      }
    }
  }
  bytes_read += NuFileRead(file, &g_unkb109a8, 2);
  g_unkb109ac = (void **)g_unk029dcddc;
  g_unk029dcddc += (u16)g_unkb109a8 * 4;
  if (g_unk029dcddc >= g_unk029dcde0) {
    Unk_006e40c0(a4);
    return -1;
  }
  if ((u16)g_unkb109a8 != 0) {
    for (i = 0; i != (u16)g_unkb109a8; i++) {
      size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        Unk_006e40e0();
        g_unkb109ac[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          Unk_006e40c0(a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, size);
        BeginUnk009d58f4Section();
        PCDeviceCreateVertexBuffer(size, 0, 0, 1, &g_unkb109ac[i]);
        ((Unk6f0520Buf *)g_unkb109ac[i])
            ->vtbl->Lock((Unk6f0520Buf *)g_unkb109ac[i], 0, 0, &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)g_unkb109ac[i])
            ->vtbl->Unlock((Unk6f0520Buf *)g_unkb109ac[i]);
        EndUnk009d58f4Section();
        g_unk029dcddc -= size;
      }
    }
  }
  bytes_read += NuFileRead(file, &g_unkb109b0, 2);
  g_unkb109b4 = (void **)g_unk029dcddc;
  g_unk029dcddc += (u16)g_unkb109b0 * 4;
  if (g_unk029dcddc >= g_unk029dcde0) {
    Unk_006e40c0(a4);
    return -1;
  }
  if ((u16)g_unkb109b0 != 0) {
    for (i = 0; i != (u16)g_unkb109b0; i++) {
      size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        Unk_006e40e0();
        g_unkb109b4[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          Unk_006e40c0(a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, size);
        BeginUnk009d58f4Section();
        PCDeviceCreateIndexBuffer(size, 0, 0x65, 1, &g_unkb109b4[i], 0);
        ((Unk6f0520Buf *)g_unkb109b4[i])
            ->vtbl->Lock((Unk6f0520Buf *)g_unkb109b4[i], 0, 0, &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)g_unkb109b4[i])
            ->vtbl->Unlock((Unk6f0520Buf *)g_unkb109b4[i]);
        EndUnk009d58f4Section();
        g_unk029dcddc -= size;
      }
    }
  }
  section_size += 4;
  if (bytes_read < section_size) {
    i32 n = section_size - bytes_read;
    if (n != 0) {
      do {
        NuFileRead(file, &size, 1);
        n--;
      } while (n != 0);
    }
  }
  return section_size;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727670
extern "C" void NuRndrAnglesBetweenPoints(NUVEC *direction, f32 *pitch,
                                          f32 *yaw) {
  *yaw = (f32)NuAtan2D(direction->x, direction->z);
  *pitch = (f32)NuAtan2D(-direction->y, NuFsqrt(direction->x * direction->x +
                                                direction->z * direction->z));
}

// FUNCTION: LEGOBATMAN 0x007276e0
void FUN_007276e0(NUVEC *v, f32 a, f32 b) {
  i32 ia = (i32)a;
  f32 sA = NuSinApprox(ia);
  f32 cA = NuSinApprox(ia + 0x4000);
  i32 ib = (i32)b;
  f32 sB = NuSinApprox(ib);
  f32 cB = NuSinApprox(ib + 0x4000);
  f32 t = v->y * sA + v->z * cA;
  v->y = v->y * cA - v->z * sA;
  v->z = t * cB - v->x * sB;
  v->x = v->x * cB + t * sB;
}

extern NUVEC g_NumtlUnk_29f1968[8];

// FUNCTION: LEGOBATMAN 0x00727790
void FUN_00727790(NUVEC *direction) {
  NUVEC angles; // x = pitch, y = yaw
  f32 length;
  i32 i;
  NuRndrAnglesBetweenPoints(direction, &angles.x, &angles.y);
  if (angles.x < 8192.0f) {
    angles.x = 8192.0f;
  }
  length = NuFsqrt(direction->x * direction->x + direction->y * direction->y +
                   direction->z * direction->z);
  direction->x = 0.0f;
  direction->y = 0.0f;
  direction->z = length;
  FUN_007276e0(direction, angles.x, angles.y);
  for (i = 0; i < 8; i++) {
    i32 angle = i * 0x10000 / 8;
    g_NumtlUnk_29f1968[i].x = NuSinApprox(angle + 0x4000);
    g_NumtlUnk_29f1968[i].y = -NuSinApprox(angle);
    g_NumtlUnk_29f1968[i].z = 0.0f;
    FUN_007276e0(&g_NumtlUnk_29f1968[i], angles.x, angles.y);
  }
}

// Shadow-volume packet queued per instance; a new sequence starts a new caster.
struct Unk29e6960Packet {
  NUMTX matrix;    // 0x00
  char *ellipses;  // 0x40
  char *cylinders; // 0x44
  void **edges;    // 0x48
  NUVEC direction; // 0x4c
  f32 pad58;
  f32 near_value;    // 0x5c
  f32 far_value;     // 0x60
  u8 ellipse_count;  // 0x64
  u8 cylinder_count; // 0x65
  u8 edge_count;     // 0x66
  u8 sequence;       // 0x67
};

// GLOBAL: LEGOBATMAN 0x029e6960
extern Unk29e6960Packet g_unk029e6960[];
// GLOBAL: LEGOBATMAN 0x029f4630
extern i32 g_unk029f4630;
// GLOBAL: LEGOBATMAN 0x029f2b14
extern i32 g_unk029f2b14;
// GLOBAL: LEGOBATMAN 0x029f3d50
extern NUVEC g_unk029f3d50;
extern const f32 g_unk008514d0;

struct Unk7258f0Cyl;
struct Unk7272d0Face;
struct nuvec4_s;
void FUN_007258f0(Unk7258f0Cyl *cylinder, NUMTX *matrix, NUVEC *offset);
void FUN_00726b80(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value,
                  f32 far_value);
void FUN_007272d0(NUMTX *matrix, Unk7272d0Face *face, nuvec4_s *verts,
                  NUVEC *light);

// FUNCTION: LEGOBATMAN 0x00727880
void FUN_00727880() {
  NUVEC offset;
  f32 near_value;
  f32 far_value;
  f32 distance;
  f32 low;
  f32 high;
  i32 visible = 0;
  g_unk029f2b14 = 0;
  i32 sequence = -1;
  i32 mode = 1;
  for (i32 i = 0; i < g_unk029f4630; i++) {
    if (g_unk029e6960[i].sequence != sequence) {
      sequence = g_unk029e6960[i].sequence;
      low = 10000000.0f;
      high = -10000000.0f;
      near_value = g_unk029e6960[i].near_value;
      far_value = g_unk029e6960[i].far_value;
      distance = (g_unk029e6960[i].matrix.m30 - g_unk029f3d50.x) *
                     (g_unk029e6960[i].matrix.m30 - g_unk029f3d50.x) +
                 (g_unk029e6960[i].matrix.m31 - g_unk029f3d50.y) *
                     (g_unk029e6960[i].matrix.m31 - g_unk029f3d50.y) +
                 (g_unk029e6960[i].matrix.m32 - g_unk029f3d50.z) *
                     (g_unk029e6960[i].matrix.m32 - g_unk029f3d50.z);
      if (distance >= far_value * far_value) {
        visible = 0;
        continue;
      }
      visible = 1;
      if (g_unk029e6960[i].direction.x >= 65536.0f) {
        offset.x = 0.0f;
        offset.y = g_unk008514d0;
        offset.z = 0.0f;
        FUN_00727790(&offset);
        offset.y = -4.0f;
        if (mode != 5 && g_unk029e6960[i].direction.z == 0.0f) {
          mode = 5;
        }
        low = g_unk029e6960[i].direction.y;
        high = g_unk029e6960[i].direction.z;
      } else {
        offset.x = g_unk029e6960[i].direction.x;
        offset.y = g_unk029e6960[i].direction.y;
        offset.z = g_unk029e6960[i].direction.z;
        if (mode != 1) {
          mode = 1;
        }
        FUN_00727790(&offset);
        offset.x *= 4.0;
        offset.y *= 4.0;
        offset.z *= 4.0;
      }
      if (distance > near_value * near_value) {
        distance = NuFsqrt(distance);
      }
    } else if (visible == 0) {
      continue;
    }
    if (g_unk029e6960[i].cylinders != NULL) {
      for (i32 j = 0; j < g_unk029e6960[i].cylinder_count; j++) {
        FUN_007258f0((Unk7258f0Cyl *)(g_unk029e6960[i].cylinders + j * 0x40),
                     &g_unk029e6960[i].matrix, &offset);
      }
    }
    if (g_unk029e6960[i].ellipses != NULL) {
      for (i32 j = 0; j < g_unk029e6960[i].ellipse_count; j++) {
        FUN_00726b80((NUVEC *)(g_unk029e6960[i].ellipses + j * 0x30),
                     &g_unk029e6960[i].matrix, &offset, low, high);
      }
    }
    if (g_unk029e6960[i].edges != NULL) {
      for (i32 j = 0; j < g_unk029e6960[i].edge_count; j++) {
        FUN_007272d0(&g_unk029e6960[i].matrix,
                     (Unk7272d0Face *)g_unk029e6960[i].edges[0],
                     (nuvec4_s *)g_unk029e6960[i].edges[1], &offset);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00727b40
void NuMtlUpdate(NUMTL *mtl) {
  NuMtlUpdatePS(mtl);
  mtl->version++;
}

// GLOBAL: LEGOBATMAN 0x029f8ef0
extern NuDynamicLight g_dynamicLights[20];
// GLOBAL: LEGOBATMAN 0x029df970
extern unsigned char g_dynamicLightUsed[20];

// GLOBAL: LEGOBATMAN 0x029f4640
i32 numtl_renderplane;

// An empty function (0x006fceb0 is a lone `ret`), see nutexanm_gen.cpp.
static void NuErrorUnk006fceb0(...) {}

// Keeps the calls to the empty hook alive.
void Unk_HookUser_006fceb0(void *p) { NuErrorUnk006fceb0(p); }

struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
extern i32 g_unk029f45f4;
// GLOBAL: LEGOBATMAN 0x029f44ac
extern i32 g_unk029f44ac;
// GLOBAL: LEGOBATMAN 0x029f44b0
extern NUMTL_PS **g_unk029f44b0;

extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;

// The word at NUMTL_PS +0x1f0.
struct MtlPSFlags1f0 {
  u32 lo : 18;
  u32 is_2d : 1;
  u32 hi : 13;
};

// An entry of the material pool at 0x029ee864.
struct MtlPoolEntry {
  u16 in_use : 1;
  u16 rest : 15;
  u8 pad2[0x30 - 2];
  MtlPoolEntry *next; // 0x30
  u8 pad34[0x3c - 0x34];
  void *display_list; // 0x3c
  u32 attribs;        // 0x40
  u32 attribs2;       // 0x44
  u8 pad48[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b; // 0x54
  u8 pad60[0x70 - 0x60];
  f32 opacity; // 0x70
  u8 pad74[0x1f0 - 0x74];
  MtlPSFlags1f0 flags1f0; // 0x1f0
  u8 pad1f4[0x2c4 - 0x1f4];
};

// STUB: LEGOBATMAN 0x00727b60
static __declspec(noinline) NUMTL_PS *FUN_00727b60(i32 is_3d, i32 count,
                                                   u32 plane) {
  MtlPoolEntry *mtl = NULL;
  MtlPoolEntry *next = mtl;
  i32 i;
  for (i = 0; i < count; ++i) {
    i32 planebits = (plane & 0xff) << 4;
    i32 j;
    mtl = NULL;
    for (j = 0; j < g_unk029f189c; ++j) {
      if ((((MtlPoolEntry *)g_unk029ee864)[j].in_use) == 0 &&
          ((MtlPoolEntry *)g_unk029ee864)[j].display_list == NULL) {
        mtl = &((MtlPoolEntry *)g_unk029ee864)[j];
        break;
      }
    }
    if (mtl == NULL) {
      NuErrorUnk006fceb0();
    }
    memset(mtl, 0, sizeof(*mtl));
    mtl->diffuse_r = 1.0f;
    mtl->diffuse_g = 1.0f;
    mtl->diffuse_b = 1.0f;
    mtl->opacity = 1.0f;
    mtl->attribs = (mtl->attribs & 0xbf9e2fd0) | 0x3f962010;
    mtl->attribs2 |= 0x10;
    *(u16 *)mtl = (*(u16 *)mtl & 0xf00f) | planebits | 5;
    if (is_3d != 0) {
      NuThreadCriticalSectionBegin(g_unk029f45f4);
      if (g_unk029f44ac == 0x80) {
        NuErrorUnk006fceb0();
      } else {
        g_unk029f44b0[g_unk029f44ac++] = (NUMTL_PS *)mtl;
        NuThreadCriticalSectionEnd(g_unk029f45f4);
      }
    } else {
      mtl->attribs2 |= 0x800000;
    }
    mtl->flags1f0.is_2d = is_3d == 0;
    mtl->next = next;
    next = mtl;
  }
  NuMtlCreatePS((NUMTL_PS *)mtl, is_3d);
  return (NUMTL_PS *)mtl;
}

// FUNCTION: LEGOBATMAN 0x00727cc0
static NUMTL_PS *FUN_00727cc0(i32 unused, u32 *pool, i32 is_3d) {
  NUMTL_PS *m = (NUMTL_PS *)((*pool + 0xf) & ~0xf);
  *pool = ((*pool + 0xf) & ~0xf) + 0x2c4;
  memset(m, 0, 0x2c4);
  u8 *b = (u8 *)m;
  *(f32 *)(b + 0x54) = 1.0f;
  *(f32 *)(b + 0x58) = 1.0f;
  *(f32 *)(b + 0x5c) = 1.0f;
  *(f32 *)(b + 0x70) = 1.0f;
  *(u32 *)(b + 0x40) = (*(u32 *)(b + 0x40) & 0xbf9e2fd0) | 0x3f962010;
  *(u32 *)(b + 0x44) |= 0x10;
  *(i16 *)b &= ~4;
  if (is_3d != 0) {
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    if (g_unk029f44ac == 0x80) {
      NuErrorUnk006fceb0();
    } else {
      g_unk029f44b0[g_unk029f44ac] = m;
      g_unk029f44ac++;
      NuThreadCriticalSectionEnd(g_unk029f45f4);
    }
  } else {
    *(u32 *)(b + 0x44) |= 0x800000;
  }
  ((MtlPSFlags1f0 *)(b + 0x1f0))->is_2d = is_3d == 0;
  NuMtlCreatePS(m, is_3d);
  return m;
}

// Keeps FUN_00727cc0 alive and static until its callers (0x00727e10,
// 0x00727e80) are in this file.
void Unk_InlineUser_00727cc0(i32 a, u32 *pool) {
  FUN_00727cc0(a, pool, 1);
  FUN_00727cc0(a, pool, 0);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727d90
NUMTL *NuMtlCreate(i32 count) {
  return (NUMTL *)FUN_00727b60(0, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727db0
NUMTL *NuMtlCreateEx(i32 count, u32 plane) {
  return (NUMTL *)FUN_00727b60(0, count, plane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727dd0
NUMTL *NuMtlCreate3D(i32 count) {
  return (NUMTL *)FUN_00727b60(1, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727df0
NUMTL *NuMtlCreateEx3D(i32 count, u32 plane) {
  return (NUMTL *)FUN_00727b60(1, count, plane);
}

// FUNCTION: LEGOBATMAN 0x00727ea0
extern f32 g_unk_009a7284;
void SetUnk009a7284(f32 v) { g_unk_009a7284 = v; }

// FUNCTION: LEGOBATMAN 0x00727f20
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane) {
  if (render_plane >= 0x18 || render_plane < 0)
    NuErrorUnk006fceb0();
  i32 previous_render_plane = numtl_renderplane;
  numtl_renderplane = render_plane;
  return previous_render_plane;
}

// from saga nu2api/nu3d/nu3d_includes.cpp
typedef struct nugscn_s NUGSCN;
typedef struct nunativetex_s {
  i32 width;
  i32 height;
  u8 checksum[16];
  i32 ref_count;
  void *image_data;
  u32 size;
  i32 platform;
} NUNATIVETEX;
// GLOBAL: LEGOBATMAN 0x029f1884
static NUNATIVETEX **g_unk029f1884 = 0;

extern int g_unk_009a7280;

// FUNCTION: LEGOBATMAN 0x00727f40
void SetUnk009a7280(int v) { g_unk_009a7280 = v; }

#include <stddef.h>
// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;
// GLOBAL: LEGOBATMAN 0x029f1aac
static i32 *g_unk029f1aac = 0;
// GLOBAL: LEGOBATMAN 0x029e6510
extern i32 g_unk029e6510;
void NuTexUpdateSize(NUNATIVETEX *tex);

struct nulst_s;
struct nulstnode_s;
nulstnode_s *NuLstGetNext(nulst_s *list, nulstnode_s *node);
void NuLstFree(nulstnode_s *node);
struct Unk71fe90Obj;
void FUN_0071fe90(Unk71fe90Obj *obj);
extern struct nulst_s *g_unk029f4644;
struct MtlFlags {
  short in_use : 1;
};
struct MtlVarRec {
  MtlFlags *material;
  void *original;
};

struct Unk728050Obj {
  char pad[0x1f0];
  int key;
};
struct Unk728050Node {
  Unk728050Obj *obj;
  void *tag;
};
void FUN_00727f80(Unk728050Obj *a, void *b);

nulstnode_s *NuLstAlloc(nulst_s *list);
struct Unk727f80Mtl {
  char pad0[0x28];
  i32 f28;
  i32 f2c;
  char pad1[0x1f0 - 0x30];
  i32 key;
  i16 s1f4;
  i16 s1f6;
  char pad2[0x2bc - 0x1f8];
  i32 f2bc;
  i16 s2c0;
};
struct Unk727f80Node {
  Unk727f80Mtl *mtl;
  Unk727f80Mtl *src;
  i32 key;
};
i32 FUN_007a46d0(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00727f80
static void FUN_00727f80(Unk728050Obj *a, void *b) {
  Unk727f80Mtl *src = (Unk727f80Mtl *)b;
  Unk727f80Node *node = (Unk727f80Node *)NuLstAlloc(g_unk029f4644);
  Unk727f80Mtl *m = (Unk727f80Mtl *)FUN_00727b60(1, 1, numtl_renderplane);
  node->mtl = m;
  node->src = src;
  node->key = ((Unk727f80Mtl *)a)->key;
  i32 t2c = node->mtl->f2c;
  i32 t28 = node->mtl->f28;
  *node->mtl = *src;
  if (src->key != ((Unk727f80Mtl *)a)->key) {
    node->mtl->s1f4 = 0;
    node->mtl->s1f6 = 0;
    node->mtl->key = ((Unk727f80Mtl *)a)->key;
  }
  node->mtl->f2c = t2c;
  node->mtl->f28 = t28;
  *(u16 *)node->mtl |= 1;
  node->mtl->f2bc = FUN_007a46d0(node->mtl->key, 0);
  Unk727f80Mtl *u = node->mtl;
  NuMtlUpdatePS((NUMTL *)u);
  u->s2c0 += 1;
}

// FUNCTION: LEGOBATMAN 0x00728050
Unk728050Obj *FUN_00728050(Unk728050Obj *a, void *b) {
  for (;;) {
    Unk728050Node *n = (Unk728050Node *)NuLstGetNext(g_unk029f4644, 0);
    while (n != 0) {
      if (n->tag == b && n->obj->key == a->key) {
        return n->obj;
      }
      n = (Unk728050Node *)NuLstGetNext(g_unk029f4644, (nulstnode_s *)n);
    }
    FUN_00727f80(a, b);
  }
}

// FUNCTION: LEGOBATMAN 0x007280b0
void NuMtlDestroy(MtlFlags *material) {
  material->in_use = 0;
  FUN_0071fe90((Unk71fe90Obj *)material);
  MtlVarRec *entry = (MtlVarRec *)NuLstGetNext(g_unk029f4644, 0);
  while (entry != 0) {
    MtlVarRec *next =
        (MtlVarRec *)NuLstGetNext(g_unk029f4644, (nulstnode_s *)entry);
    if (entry->original == material) {
      entry->material->in_use = 0;
      FUN_0071fe90((Unk71fe90Obj *)entry->material);
      NuLstFree((nulstnode_s *)entry);
    }
    entry = next;
  }
}

#include <string.h>
extern "C" void NuTexInitExPS(VARIPTR *buffer);

// FUNCTION: LEGOBATMAN 0x00728110
void NuMtlInitDefault(char *m) {
  if (m == 0) {
    return;
  }
  memset(m, 0, 0x208);
  *(u32 *)(m + 0x1b8) |= 0x1000;
  *(f32 *)(m + 0x24) = 1.0f;
  *(u32 *)m = 0x1000;
  *(i32 *)(m + 0x14) = -1;
  *(u32 *)(m + 0x13c) |= 0x101;
  *(i32 *)(m + 0x10c) = -1;
  *(i32 *)(m + 0x110) = -1;
  *(i32 *)(m + 0x114) = -1;
  *(i32 *)(m + 0x118) = -1;
}

// FUNCTION: LEGOBATMAN 0x00728170
void NuTexInitEx(VARIPTR *buffer, i32 count) {
  NUNATIVETEX **list;
  i32 *order;
  u32 a;
  g_unk029ee878 = count;
  a = buffer->addr + 3;
  list = (NUNATIVETEX **)(a & ~3u);
  g_unk029f1884 = list;
  buffer->addr = (a & ~3u) + count * sizeof(*list);
  memset(list, 0, count * sizeof(*list));
  a = buffer->addr + 3;
  order = (i32 *)(a & ~3u);
  g_unk029f1aac = order;
  buffer->addr = (a & ~3u) + count * sizeof(*order);
  memset(order, 0, count * sizeof(*order));
  g_unk029e6510 = 0;
  NuTexInitExPS(buffer);
}

// FUNCTION: LEGOBATMAN 0x00728220
i32 Unk_AddNativeTex(NUNATIVETEX *tex) {
  if (tex == NULL) {
    return 0;
  }
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == NULL) {
      i32 *ids = g_unk029f1aac;
      g_unk029f1884[i] = tex;
      i32 n = g_unk029e6510;
      ids[i] = n;
      g_unk029e6510 = n + 1;
      NuTexUpdateSize(tex);
      return i + 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00728280
i32 NuTexGetWidth(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  return tex->width;
}

// FUNCTION: LEGOBATMAN 0x007282a0
i32 NuTexGetHeight(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  return tex->height;
}

// FUNCTION: LEGOBATMAN 0x007282c0
NUNATIVETEX *NuTextureGetDimensions(i32 tex_id) {
  if (tex_id <= 0)
    return 0;
  return g_unk029f1884[tex_id - 1];
}

// FUNCTION: LEGOBATMAN 0x007282e0
void NuTexAddReference(i32 tex_id, NUGSCN *scene) {
  if (tex_id <= 0)
    return;
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  if (tex != 0) {
    tex->ref_count++;
  }
}

struct Unk00731760Scene {
  i32 *table;
  i32 count;
  NUNATIVETEX **texs;
};

// FUNCTION: LEGOBATMAN 0x00728340
int FUN_00728340(Unk00731760Scene *scene, int id) {
  i32 index;
  i32 byte;
  i32 same;
  i32 tid = id;
  id = 0;
  u32 latest = 0;
  i32 slot = tid & 0x3fff;
  if ((tid & 0x4000) == 0) {
    return scene->table[tid];
  }
  for (index = 0; index != g_unk029ee878; ++index) {
    NUNATIVETEX *texture = g_unk029f1884[index];
    if (texture == NULL || texture->ref_count < 0) {
      continue;
    }
    same = 1;
    for (byte = 0; byte < 16; ++byte) {
      if (texture->checksum[byte] != scene->texs[slot]->checksum[byte]) {
        same = 0;
        break;
      }
    }
    if (same && (u32)g_unk029f1aac[index] > latest) {
      id = index + 1;
      latest = g_unk029f1aac[index];
    }
  }
  if (id != 0) {
    NuTexAddReference(id, 0);
    scene->table[slot] = id;
  }
  return id;
}

void NuTexUnk006e61e0(NUNATIVETEX *tex);

static inline void NuTexRemoveReference(i32 tex_id) {
  NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
  if (tex != 0) {
    --tex->ref_count;
  }
}

static inline i32 NuTexGetRefCount(i32 tex_id) {
  NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
  if (tex != 0) {
    return tex->ref_count;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00728460
void NuTexRelease(i32 tex_id) {
  i32 index = tex_id - 1;
  if (NuTexGetRefCount(tex_id) <= 0) {
    NuTexUnk006e61e0(g_unk029f1884[index]);
    g_unk029f1884[index] = 0;
  } else {
    NUNATIVETEX *texture = g_unk029f1884[index];
    if (texture != 0) {
      --texture->ref_count;
    }
  }
}

struct nueffecttex_s;
extern i32 g_unk009d0a10;
extern i32 g_unk009d0a14;
extern void Unk_006e4790(i32 a, i32 b);
extern i32 Unk_006e47a0(void);
extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
struct Unk006fa630Src;
extern i32 FUN_006fa630(nueffecttex_s *src);

// FUNCTION: LEGOBATMAN 0x007284b0
void FUN_007284b0(i32 a, i32 b) {
  Unk_006e4790(a, b);
  i32 w = g_unk009d0a10;
  i32 h = g_unk009d0a14;
  BeginUnk009d58f4Section();
  nueffecttex_s *tex = NuEffectTexCreate2D(w, h, 1, 1, 1);
  EndUnk009d58f4Section();
  Unk_006e47a0();
  FUN_006fa630(tex);
}

// Copied float by float (fld/fstp), not as dwords.
struct Vec4Copy007287d0 {
  f32 x, y, z, w;
  Vec4Copy007287d0 &operator=(const Vec4Copy007287d0 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};

// FUNCTION: LEGOBATMAN 0x007287d0
void FUN_007287d0(Vec4Copy007287d0 *dst, Vec4Copy007287d0 *src, i32 n) {
  Vec4Copy007287d0 *end = src + n;
  while (src < end) {
    *dst++ = *src++;
  }
}

// FUNCTION: LEGOBATMAN 0x0072b040
void NuDynamicLight::destroy(NuDynamicLight *light) {
  for (int i = 0; i < 20; i++) {
    if (&g_dynamicLights[i] == light) {
      g_dynamicLightUsed[i] = 0;
    }
  }
}

#include "../numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
  NUVEC4 translation;       // 0x00
  NUVEC4 rotation;          // 0x10
  NUVEC4 scale;             // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

extern ANI3_BUFFER *globalbuffer;

extern i32 MaxAnimJoints;

void buildBitCountTable(void);

struct Unk6eaf10;
void FUN_006eaf10(Unk6eaf10 *o);

struct Unk72b080Buf {
  char pad0[8];
  Unk6eaf10 *f8;
  char padc[4];
  u8 *f10;
  u8 *f14;
  char pad18[0x44 - 0x18];
};

struct Unk72b080 {
  char pad0[0x160];
  f32 minv[4];
  f32 maxv[4];
  char pad180[0x284 - 0x180];
  Unk72b080Buf *bufs[2];
  Unk6eaf10 *srcs[2];
  char pad294[0x2cc - 0x294];
  i32 f2cc;
  void Init(u32 *mem, u32 end);
};

// FUNCTION: LEGOBATMAN 0x0072b080
void Unk72b080::Init(u32 *mem, u32 end) {
  f2cc = 0;
  u8 *hdr = (u8 *)((*mem + 0xf) & 0xfffffff0);
  *mem = ((*mem + 0xf) & 0xfffffff0) + 0x20;
  u8 *base = (u8 *)((*mem + 0xf) & 0xfffffff0);
  *mem = ((*mem + 0xf) & 0xfffffff0) + 0x88;
  for (i32 i = 0; i < 2; i++, hdr += 0x10, base += 0x44) {
    bufs[i] = (Unk72b080Buf *)base;
    hdr[0] = 0x8d;
    *(u32 *)(hdr + 4) = 0;
    hdr[1] = 1;
    memset(bufs[i], 0, 0x44);
    bufs[i]->f10 = hdr;
    bufs[i]->f14 = hdr;
    bufs[i]->f8 = srcs[i];
    Unk72b080Buf *bf = bufs[i];
    FUN_006eaf10(bf->f8);
    bf->f14 = bf->f10;
  }
  minv[0] = 3.402823466e+38f;
  minv[1] = 3.402823466e+38f;
  minv[2] = 3.402823466e+38f;
  minv[3] = 3.402823466e+38f;
  maxv[0] = -3.402823466e+38f;
  maxv[1] = -3.402823466e+38f;
  maxv[2] = -3.402823466e+38f;
  maxv[3] = -3.402823466e+38f;
}

struct Unk005909e0Obj {
  void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};
struct Unk005909b0Obj {
  void Fn();
};
Unk005909e0Obj *Unk_00590970(i32 key);

// GLOBAL: LEGOBATMAN 0x029f3e98
extern i32 g_unk029f3e98;
// GLOBAL: LEGOBATMAN 0x029f557c
extern i32 g_unk029f557c;
// GLOBAL: LEGOBATMAN 0x029f82b0
extern f32 g_unk029f82b0[16];
// GLOBAL: LEGOBATMAN 0x00897c08
extern i32 g_unk00897c08;

struct Unk0072bd40Obj {
  u8 pad0[0x10];
  i32 count; // 0x10
  u8 pad14[0x30 - 0x14];
  void *buf30[2]; // 0x30
  i32 f38;
  i32 f3c; // 0x3c
  u8 pad40[4];
  void *f44; // 0x44
  u8 pad48[0x74 - 0x48];
  u32 flags74;                // 0x74
  struct Unk0072bd40Src *p78; // 0x78
};

struct Unk0072bd40Src {
  u8 pad0[0x12c];
  void *f12c;
};

// FUNCTION: LEGOBATMAN 0x0072bd40
void FUN_0072bd40(Unk0072bd40Obj *obj) {
  __declspec(align(16)) f32 m[16];
  i32 n;
  i32 sz;
  Unk005909e0Obj *o;

  if (g_unk029f3e98 != 0) {
    g_unk029f82b0[0] = 5.0f;
    g_unk029f82b0[1] = 5.0f;
    g_unk029f82b0[2] = -10.0f;
    g_unk029f82b0[3] = 1.0f;
    g_unk029f82b0[4] = -5.0f;
    g_unk029f82b0[6] = -5.0f;
    g_unk029f82b0[8] = -5.0f;
    g_unk029f82b0[9] = -5.0f;
    g_unk029f82b0[10] = -5.0f;
    g_unk029f82b0[13] = -5.0f;
    g_unk029f82b0[5] = 5.0f;
    g_unk029f82b0[12] = 5.0f;
    g_unk029f82b0[7] = 1.0f;
    g_unk029f82b0[11] = 1.0f;
    g_unk029f82b0[15] = 1.0f;
    g_unk029f82b0[14] = -10.0f;
    n = (obj->count + 7) / 8;
    sz = (((obj->count + 7) / 8) * 2 + 0xf) & ~0xf;
    {
      f32 *s = (f32 *)&g_unk009a6fd0;
      m[0] = s[0];
      m[1] = s[1];
      m[2] = s[2];
      m[3] = s[3];
      m[4] = s[4];
      m[5] = s[5];
      m[6] = s[6];
      m[7] = s[7];
      m[8] = s[8];
      m[9] = s[9];
      m[10] = s[10];
      m[11] = s[11];
      m[12] = s[12];
      m[13] = s[13];
      m[14] = s[14];
      m[15] = s[15];
    }
    o = Unk_00590970(g_unk029f557c);
    o->Add((i32)obj->buf30[(obj->flags74 >> 15) & 1], sz, 0, &obj->f3c, 4, 1,
           1);
    o->Add((i32)((Unk0072bd40Src *)obj->p78)->f12c, n, 0, &obj->count, 4, 1, 0);
    o->Add((i32)obj->f44, obj->f3c << 5, 0x100, &m, 0x40, 1, 0);
    o->Add((i32)g_unk029f82b0, 0x40, 0, &g_unk00897c08, 4, 1, 0);
    ((Unk005909b0Obj *)o)->Fn();
  }
}

struct Unk72b170Mtx {
  f32 m[16];
};
struct Unk72b170V4 {
  f32 x, y, z, w;
};
struct Unk72b170V3 {
  f32 x, y, z;
};

// GLOBAL: LEGOBATMAN 0x00adf718
extern i32 g_unk00adf718;
// GLOBAL: LEGOBATMAN 0x009a782c
extern f32 g_unk009a782c;
// GLOBAL: LEGOBATMAN 0x009a7828
extern f32 g_unk009a7828;

Unk72b170Mtx *NuMtxMulH(Unk72b170Mtx *dst, Unk72b170Mtx *a, Unk72b170Mtx *b);
void NuMtxInvH(Unk72b170Mtx *mi, Unk72b170Mtx *m0);
void NuMtxInv(Unk72b170Mtx *m, Unk72b170Mtx *m0);
void FUN_00707cb0(Unk72b170V3 *light, Unk72b170V3 *cam, Unk72b170Mtx *basis,
                  Unk72b170Mtx *inverse);
f32 NuVecMtxTransformH(Unk72b170V3 *out, Unk72b170V3 *v, Unk72b170Mtx *m);
void NuMtxGetPerspectiveD3D(Unk72b170Mtx *mtx, f32 *fovy, f32 *aspect,
                            f32 *znear, f32 *zfar);
f32 NuVecDot(Unk72b170V3 *a, Unk72b170V3 *b);
void NuVecNeg(Unk72b170V3 *out, Unk72b170V3 *v);
void NuMtxSetTranslation(Unk72b170Mtx *m, Unk72b170V3 *v);
void NuMtxSetFrustumBlend(Unk72b170Mtx *m, f32 left, f32 right, f32 bottom,
                          f32 top, f32 znear, f32 zfar);
void PostShadowProjectBounds(i32 count, Unk72b170V4 *v, Unk72b170V3 *offset,
                             f32 scale, f32 *xmin, f32 *xmax, f32 *ymin,
                             f32 *ymax);

// STUB: LEGOBATMAN 0x0072b170
void FUN_0072b170(char *out, char *light, char *set) {
  Unk72b170Mtx combined, combined_inv, orig_inv, cap_inv, basis, basis_inv,
      basis_copy, translation, frustum, step1, step2, axis;
  Unk72b170V4 corners[10], projected[10];
  Unk72b170V3 minimum, maximum;

  NuMtxMulH(&combined, (Unk72b170Mtx *)set, (Unk72b170Mtx *)(set + 0x40));
  {
    Unk72b170Mtx t = combined;
    NuMtxInvH(&combined_inv, &t);
  }
  NuMtxInv(&orig_inv, (Unk72b170Mtx *)set);
  {
    Unk72b170Mtx t = orig_inv;
    NuMtxInvH(&cap_inv, (Unk72b170Mtx *)(light + 0x60));
    Unk72b170Mtx c = cap_inv;
    FUN_00707cb0((Unk72b170V3 *)&t.m[8], (Unk72b170V3 *)&c.m[8], &basis,
                 &basis_inv);
  }
  FUN_007287d0((Vec4Copy007287d0 *)corners, (Vec4Copy007287d0 *)(set + 0xe0),
               8);
  {
    f32 *dir = (f32 *)(light + 0x20);
    Unk72b170V3 tmp;
    tmp.x = dir[0] * 200.0;
    tmp.y = dir[1] * 200.0;
    tmp.z = dir[2] * 200.0;
    corners[8].x = cap_inv.m[12] + tmp.x;
    corners[8].y = cap_inv.m[13] + tmp.y;
    corners[8].z = cap_inv.m[14] + tmp.z;
    corners[8].w = cap_inv.m[15];
    tmp.x = dir[0] * 200.0;
    tmp.y = dir[1] * 200.0;
    tmp.z = dir[2] * 200.0;
    corners[9].x = cap_inv.m[12] - tmp.x;
    corners[9].y = cap_inv.m[13] - tmp.y;
    corners[9].z = cap_inv.m[14] - tmp.z;
    corners[9].w = cap_inv.m[15];
  }
  minimum.x = minimum.y = minimum.z = 3.402823466e38f;
  maximum.x = maximum.y = maximum.z = -3.402823466e38f;
  for (i32 i = 0; i < 10; i++) {
    __declspec(align(16)) Unk72b170V4 r;
    Unk72b170V3 b;
    basis_copy = basis;
    NuVecMtxTransformH((Unk72b170V3 *)&r, (Unk72b170V3 *)&corners[i],
                       &basis_copy);
    projected[i] = r;
    b.z = minimum.z > r.z ? r.z : minimum.z;
    b.y = minimum.y > r.y ? r.y : minimum.y;
    b.x = minimum.x > r.x ? r.x : minimum.x;
    minimum = b;
    b.z = maximum.z < r.z ? r.z : maximum.z;
    b.y = maximum.y < r.y ? r.y : maximum.y;
    b.x = maximum.x < r.x ? r.x : maximum.x;
    maximum = b;
  }
  if (g_unk00adf718) {
    f32 *bx = (f32 *)(set + 0x160);
    Unk72b170V3 box[8];
    for (i32 k = 0; k < 8; k++) {
      box[k].x = bx[(k & 1) ? 4 : 0];
      box[k].y = bx[(k & 2) ? 5 : 1];
      box[k].z = bx[(k & 4) ? 6 : 2];
    }
    Unk72b170V3 bmin, bmax;
    bmin.x = bmin.y = bmin.z = 3.402823466e38f;
    bmax.x = bmax.y = bmax.z = -3.402823466e38f;
    for (i32 k = 0; k < 8; k++) {
      Unk72b170V3 o;
      NuVecMtxTransformH(&o, &box[k], &basis);
      Unk72b170V3 n;
      n.z = bmin.z > o.z ? o.z : bmin.z;
      n.y = bmin.y > o.y ? o.y : bmin.y;
      n.x = bmin.x > o.x ? o.x : bmin.x;
      bmin = n;
      n.z = bmax.z < o.z ? o.z : bmax.z;
      n.y = bmax.y < o.y ? o.y : bmax.y;
      n.x = bmax.x < o.x ? o.x : bmax.x;
      bmax = n;
    }
    Unk72b170V3 n;
    n.z = minimum.z < bmin.z ? bmin.z : minimum.z;
    n.y = minimum.y < bmin.y ? bmin.y : minimum.y;
    n.x = minimum.x < bmin.x ? bmin.x : minimum.x;
    minimum = n;
    n.z = maximum.z > bmax.z ? bmax.z : maximum.z;
    n.y = maximum.y > bmax.y ? bmax.y : maximum.y;
    n.x = maximum.x > bmax.x ? bmax.x : maximum.x;
    maximum = n;
  }
  f32 fovy, aspect, near_plane, far_plane;
  NuMtxGetPerspectiveD3D((Unk72b170Mtx *)(light + 0xa0), &fovy, &aspect,
                         &near_plane, &far_plane);
  far_plane = maximum.z - minimum.z;
  f32 dot =
      NuVecDot((Unk72b170V3 *)&orig_inv.m[8], (Unk72b170V3 *)&cap_inv.m[8]);
  u32 bits = *(u32 *)&dot & 0x7fffffff;
  f32 absolute = *(f32 *)&bits;
  f32 distance = NuFsqrt(near_plane * far_plane) + near_plane;
  distance = *(f32 *)(set + 0xd0) * distance / (f32)(1.0f - absolute);
  Unk72b170V3 camera_position, transformed, shift, offset;
  camera_position.x = cap_inv.m[12];
  camera_position.y = cap_inv.m[13];
  camera_position.z = cap_inv.m[14];
  NuVecMtxTransformH(&transformed, &camera_position, &basis);
  shift.x = transformed.x;
  shift.y = (minimum.y + maximum.y) * 0.5;
  shift.z = minimum.z - distance;
  NuVecNeg(&offset, &shift);
  f32 xmin, xmax, ymin, ymax;
  PostShadowProjectBounds(10, projected, &offset, distance, &xmin, &xmax, &ymin,
                          &ymax);
  NuMtxSetTranslation(&translation, &offset);
  f32 far_distance = maximum.z - minimum.z + distance;
  NuMtxSetFrustumBlend(&frustum, xmin, xmax, ymin, ymax, distance,
                       far_distance);
  if (g_unk00adf718) {
    shift.x = (maximum.x + minimum.x) * 0.5;
    NuVecNeg(&offset, &shift);
    NuMtxSetTranslation(&translation, &offset);
    f32 wx = maximum.y - minimum.y;
    f32 wz = maximum.x - minimum.x;
    NuMtxSetFrustumBlend(&frustum, wz * g_unk009a782c * 0.5,
                         -(wz * g_unk009a782c) * 0.5, wx * g_unk009a7828 * 0.5,
                         -(wx * g_unk009a7828) * 0.5, distance, far_distance);
  }
  axis.m[0] = 1.0f;
  axis.m[1] = 0.0f;
  axis.m[2] = 0.0f;
  axis.m[3] = 0.0f;
  axis.m[4] = 0.0f;
  axis.m[5] = 0.0f;
  axis.m[6] = -1.0f;
  axis.m[7] = 0.0f;
  axis.m[8] = 0.0f;
  axis.m[9] = 1.0f;
  axis.m[10] = 0.0f;
  axis.m[11] = 0.0f;
  axis.m[12] = 0.0f;
  axis.m[13] = 0.0f;
  axis.m[14] = 0.0f;
  axis.m[15] = 1.0f;
  NuMtxMulH(&step1, &basis, &translation);
  NuMtxMulH(&step2, &step1, &frustum);
  NuMtxMulH(&combined_inv, &step2, &axis);
  *(Unk72b170Mtx *)(out + 0x10) = combined_inv;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072c1c0
void NuAnimInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
  ANI3_BUFFER *header;
  buildBitCountTable();
  MaxAnimJoints = max_joints;

  header = (ANI3_BUFFER *)((buffer->addr + 15u) & ~15u);
  buffer->addr = ((buffer->addr + 15u) & ~15u) + sizeof(ANI3_BUFFER);
  header->joints = (ANI3_JOINT *)((buffer->addr + 15u) & ~15u);
  buffer->addr =
      ((buffer->addr + 15u) & ~15u) + (u32)max_joints * sizeof(ANI3_JOINT);
  header->joint_flags = buffer->u8_ptr;
  buffer->addr += (u32)max_joints;
  header->max_joints = (i16)max_joints;
  header->joint_count = 0;
  globalbuffer = header;
}

#include <stddef.h>

// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;

// FUNCTION: LEGOBATMAN 0x00728430
i32 NuTexRegisterDimensions(NUNATIVETEX *tex) {
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == NULL) {
      g_unk029f1884[i] = tex;
      return i + 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x029f4644
extern struct nulst_s *g_unk029f4644;

struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);

// FUNCTION: LEGOBATMAN 0x00727f50
void NuMtlInitOverride(int count, VARIPTR *buffer, VARIPTR *end) {
  g_unk029f4644 = NuLstCreateBuff(count, 0xc, buffer, *end, 0x10);
}

extern i32 g_unk029f3ee0;
void FUN_0070b740(void *a, u32 base, u32 extra);

struct AnimFixHdr0072c390 {
  u32 magic;
  i16 curve_count;
  i16 node_count;
  char pad8[4];
  u32 curves;      // 0x0c
  u32 curve_types; // 0x10
  u32 node_flags;  // 0x14
};
struct AnimFixKeys0072c390 {
  u32 key_mask;
  u32 key_offsets;
  u32 key_data;
};
static inline void AnimFixReloc0072c390(u32 &value, u32 delta) {
  value = value != 0 ? value + delta : 0;
}

struct Fix0072c220C {
  int w0;
  u32 w4;
  u32 *w8;
  char c;
};
struct Fix0072c220B {
  int cnt;
  char pad4[4];
  u32 *arr;
};
struct Fix0072c220A {
  char pad0[4];
  u32 w4;
  i32 cnt;
  u32 *tab;
};

// FUNCTION: LEGOBATMAN 0x0072c220
Fix0072c220A *FUN_0072c220(Fix0072c220A *a, u32 base) {
  if (g_unk029f3ee0 == 0) {
    buildBitCountTable();
  }
  if (a != NULL) {
    a = (Fix0072c220A *)((u32)a + base);
  } else {
    a = 0;
  }
  a->w4 = a->w4 ? a->w4 + base : 0;
  a->tab = a->tab ? (u32 *)((u32)a->tab + base) : 0;
  if (a->tab != NULL) {
    for (i32 i = 0; i < a->cnt; i++) {
      u32 *t = &a->tab[i];
      *t = a->tab[i] ? *t + base : 0;
      if (a->tab[i] != 0) {
        Fix0072c220B *b = (Fix0072c220B *)a->tab[i];
        b->arr = b->arr ? (u32 *)((u32)b->arr + base) : 0;
        if (b->arr != NULL) {
          for (i32 j = 0; j < b->cnt; j++) {
            u32 *u = &b->arr[j];
            *u = b->arr[j] ? *u + base : 0;
            if (b->arr[j] != 0) {
              Fix0072c220C *c = (Fix0072c220C *)b->arr[j];
              c->w4 = c->w4 ? c->w4 + base : 0;
              c->w8 = c->w8 ? (u32 *)((u32)c->w8 + base) : 0;
              if (c->w8 != NULL) {
                for (i32 k = 0; k < c->c; k++) {
                  u32 *v = &c->w8[k];
                  *v = c->w8[k] ? *v + base : 0;
                  if (c->w8[k] != 0) {
                    u32 *d = (u32 *)c->w8[k];
                    d[1] = d[1] ? d[1] + base : 0;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return a;
}

// FUNCTION: LEGOBATMAN 0x0072c390
AnimFixHdr0072c390 *FUN_0072c390(AnimFixHdr0072c390 *data, u32 delta,
                                 i32 external_delta, u32 flags) {
  AnimFixHdr0072c390 *anim;
  AnimFixKeys0072c390 **slot;
  i32 curve_count;
  i32 curve_index;

  if (g_unk029f3ee0 == 0) {
    buildBitCountTable();
  }
  data = data != NULL ? (AnimFixHdr0072c390 *)((u32)data + delta) : NULL;
  anim = data;
  if (anim != NULL) {
    if ((anim->magic & 0xffffff00) == 0x414e4900) {
      if (external_delta != 0) {
        FUN_0070b740(anim, delta, flags);
      } else {
        FUN_0070b740(anim, (u32)anim, flags);
      }
      return anim;
    }
    anim->curves = anim->curves != 0 ? anim->curves + delta : 0;
    anim->curve_types = anim->curve_types != 0 ? anim->curve_types + delta : 0;
    anim->node_flags = anim->node_flags != 0 ? anim->node_flags + delta : 0;
    curve_count = anim->node_count * anim->curve_count;
    for (curve_index = 0; curve_index < curve_count; ++curve_index) {
      if (*((u8 *)(anim->curve_types + (u32)curve_index)) != 0) {
        slot = &((AnimFixKeys0072c390 **)anim->curves)[curve_index];
        AnimFixReloc0072c390(*(u32 *)slot, delta);
        AnimFixKeys0072c390 *keys = *slot;
        keys->key_mask = (*slot)->key_mask ? keys->key_mask + delta : 0;
        keys = *slot;
        keys->key_offsets =
            keys->key_offsets != 0 ? keys->key_offsets + delta : 0;
        keys = *slot;
        keys->key_data = keys->key_data != 0 ? keys->key_data + delta : 0;
      }
    }
  }
  return anim;
}
