// gameapi/sfx_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

typedef struct WORLDINFO_s {
  unsigned char pad0[0x80];
  char config_file[0x84]; // 0x80
  variptr_u buf104;       // 0x104
  variptr_u bufEnd108;    // 0x108
  unsigned char pad10c[0x140 - 0x10c];
  struct nugscn_s *scn140; // 0x140
  unsigned char pad144[0x2af4 - 0x144];
  void *rtl_set; // 0x2af4
  unsigned char pad2af8[0x52fc - 0x2af8];
  struct PUZZLE_s *puzzle; // 0x52fc
} WORLDINFO;

i32 NuFileExists(char *name);
void SpecialSfxLoad(char *path, WORLDINFO *world);

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

#include "../nu2api/numath/numtx.h"

void AddVariableShotDebrisEffectTimed5(i32, NUVEC *, NUVEC *, NUVEC *, i32, f32,
                                       NUMTX *, NUMTX *, u16, i8);

extern f32 debris_time_increment;

#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx_inline_unk.h"

struct SfxMtxEntry {
  char pad0[0x40];
  f32 mtx[16];
  char pad80[0xc0 - 0x80];
  f32 mtx2[16];
  char pad100[0x182 - 0x100];
  u16 f182;
  char pad184[0x2f9 - 0x184];
  u8 f2f9;
  char pad2fa[0x300 - 0x2fa];
  f32 f300;
  char pad304[0x330 - 0x304];
};
extern SfxMtxEntry *g_unk00a28cc0;
void DebFreeInstantly(i32 *handle);

void DebrisSetup2(VARIPTR *, VARIPTR, VARIPTR *, VARIPTR, char *, i32, i32, i32,
                  i32);

struct SpVec3 {
  f32 x, y, z;
};
struct SpPart {
  SpVec3 position;
  f32 start;
  SpVec3 momentum;
  f32 inv;
};
struct SpChunk {
  char hdr[0x20];
  SpPart p[32];
};
struct SpKey;
struct SpEff;
struct SpKey {
  char pad0[0x80];
  NUMTX emitter;
  char padc0[0x100 - 0xc0];
  SpChunk *chunks[32];
  char pad180[6];
  i16 count;
  char pad188[2];
  i16 cursor;
  char pad18c[0x19c - 0x18c];
  SpVec3 epos;
  SpVec3 mom;
  char pad1b4[0x1c4 - 0x1b4];
  void (*adjuster)(SpKey *, SpEff *, SpPart *);
  char pad1c8[0x324 - 0x1c8];
  f32 epoch;
};
struct SpEff {
  char pad0[0x2e];
  u8 particle_type;
  char pad2f[0x48 - 0x2f];
  f32 mbase, mrx, rsx, rsy;
  f32 ex, ey, ez;
  char pad64[0xa4 - 0x64];
  f32 lifetime;
  char pada8[0x2a8 - 0xa8];
  i32 native_data;
  char pad2ac[0x410 - 0x2ac];
  i8 trail_count;
  char pad411[3];
  f32 trail_time;
};
float NuRandFloatSeeded(unsigned int *seed);
void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m);
void FUN_006eea60(SpEff *);
extern i32 g_unk_0095dedc;

#include "../nu2api/numusic/debris_types.h"

// FUNCTION: LEGOBATMAN 0x005798d0
// from saga-pc gameapi/gameliball.cpp
SpPart *GenDebIndexSpheroid(SpKey *key, SpEff *effect, float time) {
  i32 trail;
  SpPart *particle;
  NUVEC vector;
  i32 angle_y;
  f64 random;
  f32 sine;
  i32 angle_z;
  NUMTX scale;
  SpPart *trail_particle;
  if (key->cursor >= key->count) {
    key->cursor = 0;
  }
  if (effect->particle_type == 7) {
    particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
  } else {
    particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
  }
  ++key->cursor;
  particle->start = time;
  key->epoch = time;
  particle->inv = 64.0f / effect->lifetime;

  vector.x = NuFsqrt(NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc));
  vector.y = vector.z = 0.0f;
  angle_y =
      (i32)(NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 65536.0f);
  random = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc);
  sine = random + random - 1.0f;
  angle_z = (i16)NuASin(sine);
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);

  NuMtxCopyInline((f32 *)&scale, (f32 *)&vumtx_identity);
  scale.m00 = effect->ex;
  scale.m11 = effect->ey;
  scale.m22 = effect->ez;
  FUN_006928c0(&vector, &vector, &scale);
  FUN_006928c0(&vector, &vector, &key->emitter);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  random = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc);
  vector.x = (random + random) * effect->mrx - effect->mrx;
  random = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc);
  vector.y = (random + random) * effect->rsx - effect->rsx + effect->mbase;
  random = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc);
  vector.z = (random + random) * effect->rsy - effect->rsy;
  FUN_006928c0(&vector, &vector, &key->emitter);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->adjuster != 0) {
    key->adjuster(key, effect, particle);
  }
  particle->position.x = key->epos.x + particle->position.x;
  particle->position.y = key->epos.y + particle->position.y;
  particle->position.z = key->epos.z + particle->position.z;
  particle->momentum.x = key->mom.x + particle->momentum.x;
  particle->momentum.y = key->mom.y + particle->momentum.y;
  particle->momentum.z = key->mom.z + particle->momentum.z;

  for (trail = 0; trail < effect->trail_count; ++trail) {
    if (key->cursor >= key->count) {
      key->cursor = 0;
    }
    if (effect->particle_type == 7) {
      trail_particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
    } else {
      trail_particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
    }
    ++key->cursor;
    *trail_particle = *particle;
    trail_particle->start += (f32)(trail + 1) * effect->trail_time;
  }

  if (effect->native_data == 0) {
    FUN_006eea60(effect);
  }
  return particle;
}

void FUN_0055bb40();
// GLOBAL: LEGOBATMAN 0x00a28c74
static volatile i32 g_unk00a28c74 = 0;
// GLOBAL: LEGOBATMAN 0x00a0f7e0
extern i32 freechunkcontrolsptr;
// GLOBAL: LEGOBATMAN 0x009eae88
extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;
// GLOBAL: LEGOBATMAN 0x009f7890
extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];
// GLOBAL: LEGOBATMAN 0x0095dec4
extern i32 debrischunks;
// GLOBAL: LEGOBATMAN 0x0095dec8
extern i32 debrischunksglass;
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control,
                            DEBRIS_CHUNK_CONTROL **stack);

// Stand-in for 0x0055ba40 (lives in nu2api/numusic/sfx_unk.cpp): its visible
// body gives GenDebIndexBounceY its stack slots.
i32 SolveQuadratic(f32 a, f32 b, f32 c, f32 *first, f32 *second) {
  f64 four_ac;
  f64 b_squared;
  f32 root;
  if (a == 0.0f) {
    if (b == 0.0f) {
      return 0;
    }
    *first = *second = -c / b;
    return 1;
  }
  four_ac = 4.0 * a * c;
  b_squared = (f64)b * b;
  if (four_ac > b_squared) {
    return 0;
  }
  if (four_ac == b_squared) {
    *first = *second = -b / (a * 2.0f);
    return 1;
  }
  root = NuFsqrt(b_squared - four_ac);
  *first = (-b - root) / (a * 2.0f);
  *second = (root - b) / (a * 2.0f);
  return 1;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: LEGOBATMAN 0x00579bf0
DEBRISPARTICLE *GenDebIndexBounceY(DEBRISKEY *key, DEBRIS_INFO *effect,
                                   float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  debris_particle_chunk_s *chunk =
      key->particle_chunks[key->particle_cursor / 32];
  DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NUVEC vector;
  vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.x -
             effect->emitter_random_extent.x;
  vector.y = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.y -
             effect->emitter_random_extent.y;
  vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.z -
             effect->emitter_random_extent.z;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->momentum_random_x -
             effect->momentum_random_x;
  vector.y = (NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                  effect->rotor_speed_x -
              effect->rotor_speed_x) +
             effect->momentum_base;
  vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->rotor_speed_y -
             effect->rotor_speed_y;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;

  f32 first;
  f32 second;
  if (SolveQuadratic(effect->gravity, particle->momentum.y,
                     particle->position.y - key->collision_plane, &first,
                     &second)) {
    if (MAX(first, second) > 0.0f &&
        MAX(first, second) < effect->particle_lifetime) {
      FUN_0055bb40();
      if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
        freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            MAX(first, second) + time;
        freechunkcontrols[freechunkcontrolsptr]->active = 5;
        freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
        freechunkcontrols[freechunkcontrolsptr]->effect_index =
            key->effect_index;
        freechunkcontrols[freechunkcontrolsptr]->rotation_y = 0;
        freechunkcontrols[freechunkcontrolsptr]->frame = 0;
        freechunkcontrols[freechunkcontrolsptr]->collision_plane =
            key->collision_plane;
        freechunkcontrols[freechunkcontrolsptr]->restitution =
            key->reflection_scale;
        freechunkcontrols[freechunkcontrolsptr]->particle_index =
            key->particle_cursor % 32;
        freechunkcontrols[freechunkcontrolsptr]->collision_time =
            MAX(first, second);
        AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                               &debris_chunk_control_stack[0]);
        ++freechunkcontrolsptr;
      }
      g_unk00a28c74 = 0;
    }
  }
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  ++key->particle_cursor;
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  if (effect->native_data == NULL) {
    FUN_006eea60((SpEff *)effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0057a000
DEBRISPARTICLE *GenDebIndexBounceXZ(DEBRISKEY *key, DEBRIS_INFO *effect,
                                    float time) {
  NUVEC normal = {1.0f, 0.0f, 0.0f};
  DEBRIS_INFO *effect_local = effect;

  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  debris_particle_chunk_s *chunk =
      key->particle_chunks[key->particle_cursor / 32];
  DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect_local->particle_lifetime;

  NUVEC vector;
  vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.x -
             effect->emitter_random_extent.x;
  vector.y = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.y -
             effect->emitter_random_extent.y;
  vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.z -
             effect->emitter_random_extent.z;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->momentum_random_x -
             effect->momentum_random_x;
  vector.y = (NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                  effect->rotor_speed_x -
              effect->rotor_speed_x) +
             effect->momentum_base;
  vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->rotor_speed_y -
             effect->rotor_speed_y;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;

  NuVecRotateY(&normal, &normal, key->reflection_y);
  NUVEC plane_position;
  NuVecScale(&plane_position, &normal, key->collision_plane);
  NUVEC end_position;
  NUVEC *mom = &particle->momentum;
  NUVEC *pos = &particle->position;
  end_position.x = pos->x + mom->x * effect->particle_lifetime;
  end_position.y = 0.0f;
  end_position.z = pos->z + mom->z * effect->particle_lifetime;
  NUVEC start_delta;
  NUVEC end_delta;
  NuVecSub(&start_delta, &plane_position, &particle->position);
  NuVecSub(&end_delta, &plane_position, &end_position);
  f32 start_distance = start_delta.x * normal.x + start_delta.z * normal.z;
  f32 end_distance = normal.x * end_delta.x + normal.z * end_delta.z;
  if ((start_distance < 0.0f && end_distance > 0.0f) ||
      (start_distance > 0.0f && end_distance < 0.0f)) {
    f32 collision_time = (0.0f - start_distance) /
                         (end_distance - start_distance) *
                         effect->particle_lifetime;
    FUN_0055bb40();
    if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          collision_time + time;
      freechunkcontrols[freechunkcontrolsptr]->active = 6;
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      freechunkcontrols[freechunkcontrolsptr]->effect_index = key->effect_index;
      freechunkcontrols[freechunkcontrolsptr]->rotation_y = key->reflection_y;
      freechunkcontrols[freechunkcontrolsptr]->frame = 0;
      freechunkcontrols[freechunkcontrolsptr]->collision_plane =
          key->collision_plane;
      freechunkcontrols[freechunkcontrolsptr]->restitution =
          key->reflection_scale;
      freechunkcontrols[freechunkcontrolsptr]->particle_index =
          key->particle_cursor % 32;
      freechunkcontrols[freechunkcontrolsptr]->collision_time = collision_time;
      AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                             &debris_chunk_control_stack[0]);
      ++freechunkcontrolsptr;
    }
    g_unk00a28c74 = 0;
  }
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  ++key->particle_cursor;
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  if (effect->native_data == NULL) {
    FUN_006eea60((SpEff *)effect);
  }
  return particle;
}

// Local view of the debris materials (NUMTL).
struct CopyMtl {
  u8 pad0[0x40];
  union {
    u32 attr;
    struct {
      u32 alpha_mode : 4;
      u32 filter_mode : 2;
      u32 attrib6 : 2;
      u32 u_address : 2;
      u32 v_address : 2;
      u32 cull_mode : 2;
      u32 z_mode : 2;
      u32 lighting : 2;
      u32 vertex_colour : 1;
      u32 attrib19 : 1;
      u32 alpha_test : 3;
      u32 attrib23 : 9;
    };
  };
  union {
    u32 flags;
    struct {
      u32 alpha_fail : 2;
      u32 flags2 : 30;
    };
  };
  u8 pad48[0x54 - 0x48];
  f32 dx, dy, dz;      // 0x54
  f32 transform_scale; // 0x60
  u8 pad64[0x70 - 0x64];
  f32 opacity; // 0x70
  i16 tex;     // 0x74
  u16 prio;    // 0x76
  u8 pad78[0x99 - 0x78];
  u8 material_kind; // 0x99
  u8 pad9a[0x1f0 - 0x9a];
  u32 vertex_format; // 0x1f0
};
CopyMtl *NuMtlCreate3D(i32 count);
CopyMtl *NuMtlCreateEx3D(i32 count, u32 plane);
void NuMtlUpdate(CopyMtl *mtl);
CopyMtl *CreateCopyMat(CopyMtl *source, i32 enable_uv_mode, i32 alpha_mode,
                       i32 depth_mode, i32 filter_mode);
i32 NuTexRead(char *path, variptr_u *buf, variptr_u buf_end);

// The copy of CreateCopyMat (0x55cd50) that is inlined into DebrisSetup2.
static __forceinline CopyMtl *
CreateCopyMatInline(CopyMtl *source, i32 enable_uv_mode, i32 alpha_mode,
                    i32 depth_mode, i32 filter_mode) {
  CopyMtl *material;
  CopyMtl *original = source;
  if (source == NULL) {
    return NULL;
  }
  material = NuMtlCreate3D(1);
  material->dx = 1.0f;
  material->dy = 1.0f;
  material->dz = 1.0f;
  material->opacity = 0.999f;
  material->attr =
      (material->attr & 0xffff2fc0) |
      ((((((u32)depth_mode & 3) << 10) | ((u32)filter_mode & 3)) | 0x200)
       << 4) |
      ((u32)alpha_mode & 15);
  if (enable_uv_mode != 0) {
    material->flags |= 4;
  }
  material->attr = (material->attr & 0xfffff5ff) | 0x500;
  material->tex = original->tex;
  material->prio = original->prio;
  material->flags = (material->flags & 0xfffffffd) | 1;
  NuMtlUpdate(material);
  return material;
}

static __forceinline CopyMtl *
CreateAlphaBlendTexture(variptr_u *buffer, variptr_u buffer_end, char *name,
                        i32 disable_depth_write, i32 alpha_mode,
                        i32 sort_priority, i32 depth_mode) {
  i32 texture_id = NuTexRead(name, buffer, buffer_end);
  buffer->addr = (buffer->addr + 15) & ~15;
  CopyMtl *material = NuMtlCreate3D(1);
  material->dx = 1.0f;
  material->dy = 1.0f;
  material->dz = 1.0f;
  material->opacity = 0.999f;
  material->cull_mode = 2;
  material->z_mode = depth_mode;
  material->lighting = 2;
  material->alpha_mode = alpha_mode;
  if (disable_depth_write != 0) {
    material->flags |= 4;
  }
  material->tex = (i16)texture_id;
  material->prio = (u16)sort_priority;
  NuMtlUpdate(material);
  return material;
}

struct DebCollEntry {
  i32 key_index;
  i32 flags;
};

// GLOBAL: LEGOBATMAN 0x00a28c8c
extern u32 debris_trash_space;
// GLOBAL: LEGOBATMAN 0x00a28c94
extern i32 debris_setup_called;
// GLOBAL: LEGOBATMAN 0x00a28c98
extern i32 DebrisArenaInitialized;
// GLOBAL: LEGOBATMAN 0x00a28cb0
extern i32 maxdebkeys;
// GLOBAL: LEGOBATMAN 0x00a28cb4
extern i32 debinf_count_a28cb4;
// GLOBAL: LEGOBATMAN 0x00a0f9d0
extern DEBRIS_CHUNK_CONTROL *debris_chunk_controls;
// GLOBAL: LEGOBATMAN 0x00a28cc0
extern DEBRISKEY *debkeydata;
// GLOBAL: LEGOBATMAN 0x00a28ca0
extern i16 *freedebkeys;
// GLOBAL: LEGOBATMAN 0x00a28cbc
extern DEBRIS_INFO *effecttypes;
// GLOBAL: LEGOBATMAN 0x00a28cb8
extern DEBRIS_INFO **debtab;
// GLOBAL: LEGOBATMAN 0x00a28cac
extern struct debris_part_header_s **DmaDebTypes;
// GLOBAL: LEGOBATMAN 0x0095ded8
extern i32 EDPP_MAX_DMADEBTYPES;
// GLOBAL: LEGOBATMAN 0x009f7a50
extern DebCollEntry *spherecolldata;
// GLOBAL: LEGOBATMAN 0x00a28b10
extern DebCollEntry *toruscolldata;
struct DebScale;
// GLOBAL: LEGOBATMAN 0x00a28cc8
extern DebScale *debscale;
// GLOBAL: LEGOBATMAN 0x0095ded4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOBATMAN 0x0095da90
extern DEBRIS_INFO DebrisNullEffect;
// GLOBAL: LEGOBATMAN 0x009f7980
extern i32 numspherecolldata;
// GLOBAL: LEGOBATMAN 0x009e818c
extern i32 numtoruscolldata;
// GLOBAL: LEGOBATMAN 0x00a29558
extern i32 edpp_types_used;
// GLOBAL: LEGOBATMAN 0x009f79c0
extern CopyMtl *DebMat[];
// GLOBAL: LEGOBATMAN 0x009eaeec
extern i32 freeDmaDebType;
// GLOBAL: LEGOBATMAN 0x00a28c6c
extern i32 debris_suspended;
// GLOBAL: LEGOBATMAN 0x00a0f880
extern NUMTX xzfacingmtx;
// GLOBAL: LEGOBATMAN 0x00a28b14
extern DEBRIS_RENDER_CHUNK *ParticleChunkToRender;
// GLOBAL: LEGOBATMAN 0x009e89b0
extern debris_particle_chunk_s **freedebchunksglass;
// GLOBAL: LEGOBATMAN 0x009e89b4
extern debris_particle_chunk_s **freedebchunks;

void NuRegisterEndFrameCallBackFn(void (*callback)(void));
void DebrisProcessTimeSlip(void);
void DebrisTrashableSetup(VARIPTR *buffer, VARIPTR *end);
void NuMtxSetIdentity(NUMTX *m);
void NuMtxRotateX(NUMTX *m, i32 a);

// STUB: LEGOBATMAN 0x0057a450
void DebrisSetup2(VARIPTR *buffer, VARIPTR buffer_end, VARIPTR *trash_buffer,
                  VARIPTR trash_end, char *texture_name, i32 chunk_count,
                  i32 glass_chunk_count, i32 key_count, i32 effect_count) {
  i32 i;
  i32 texture_id;
  if (debris_trash_space == 0) {
    debrischunks = chunk_count;
    debrischunksglass = glass_chunk_count;
  }
  debris_setup_called = 1;
  maxdebkeys = key_count;
  debinf_count_a28cb4 = effect_count;
  DebrisArenaInitialized = 1;
  NuRegisterEndFrameCallBackFn(DebrisProcessTimeSlip);
  buffer->addr = (buffer->addr + 15) & ~15;
  debris_chunk_controls = (DEBRIS_CHUNK_CONTROL *)buffer->addr;
  buffer->addr +=
      (debrischunks + debrischunksglass) * 2 * sizeof(DEBRIS_CHUNK_CONTROL);
  freechunkcontrols = (DEBRIS_CHUNK_CONTROL **)buffer->addr;
  buffer->addr +=
      (debrischunks + debrischunksglass) * 2 * sizeof(DEBRIS_CHUNK_CONTROL *);
  freedebchunks = (debris_particle_chunk_s **)buffer->addr;
  buffer->addr += debrischunks * sizeof(debris_particle_chunk_s *);
  freedebchunksglass = (debris_particle_chunk_s **)buffer->addr;
  buffer->addr += debrischunksglass * sizeof(debris_particle_chunk_s *);
  ParticleChunkToRender = (DEBRIS_RENDER_CHUNK *)buffer->addr;
  buffer->addr +=
      (debrischunks + debrischunksglass) * sizeof(DEBRIS_RENDER_CHUNK);
  buffer->addr = (buffer->addr + 15) & ~15;
  debkeydata = (DEBRISKEY *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(DEBRISKEY);
  freedebkeys = (i16 *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(i16);
  effecttypes = (DEBRIS_INFO *)buffer->addr;
  buffer->addr += debinf_count_a28cb4 * sizeof(DEBRIS_INFO);
  debtab = (DEBRIS_INFO **)buffer->addr;
  buffer->addr += debinf_count_a28cb4 * sizeof(DEBRIS_INFO *);
  DmaDebTypes = (struct debris_part_header_s **)buffer->addr;
  buffer->addr += EDPP_MAX_DMADEBTYPES * sizeof(void *);
  spherecolldata = (DebCollEntry *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(DebCollEntry);
  toruscolldata = (DebCollEntry *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(DebCollEntry);
  debscale = (DebScale *)buffer->addr;
  buffer->addr += EDPP_SCALE_TYPES * 12;
  memset(freedebkeys, 0, maxdebkeys * sizeof(i16));
  memset(debkeydata, 0, maxdebkeys * sizeof(DEBRISKEY));
  memset(effecttypes, 0, debinf_count_a28cb4 * sizeof(DEBRIS_INFO));
  memset(debtab, 0, debinf_count_a28cb4 * sizeof(DEBRIS_INFO *));
  memset(debscale, 0, EDPP_SCALE_TYPES * sizeof(u32));
  for (i = 0; i < maxdebkeys; ++i) {
    spherecolldata[i].key_index = i;
    spherecolldata[i].flags = 3;
    toruscolldata[i].key_index = i;
    toruscolldata[i].flags = 3;
  }
  effecttypes[0] = DebrisNullEffect;
  debtab[0] = effecttypes;
  numspherecolldata = maxdebkeys;
  numtoruscolldata = maxdebkeys;
  edpp_types_used = 1;
  DebMat[0] =
      CreateAlphaBlendTexture(buffer, buffer_end, texture_name, 1, 2, 256, 0);
  texture_id = DebMat[0]->tex;
  DebMat[0]->z_mode = 1;
  DebMat[0]->alpha_test = 1;
  NuMtlUpdate(DebMat[0]);
  DebMat[1] = CreateCopyMat(DebMat[0], 1, 0, 3, 0);
  DebMat[2] = CreateCopyMat(DebMat[0], 1, 1, 1, 1);
  DebMat[3] = CreateCopyMat(DebMat[0], 1, 3, 1, 1);
  DebMat[4] = CreateCopyMatInline(DebMat[0], 0, 1, 1, 1);
  DebMat[5] = CreateCopyMatInline(DebMat[0], 0, 2, 1, 1);
  DebMat[6] = CreateCopyMatInline(DebMat[0], 0, 0, 0, 1);
  DebMat[0]->vertex_format |= 0x100000;
  DebMat[1]->vertex_format |= 0x100000;
  DebMat[2]->vertex_format |= 0x100000;
  DebMat[3]->vertex_format |= 0x100000;
  DebMat[4]->vertex_format |= 0x100000;
  DebMat[5]->vertex_format |= 0x100000;
  DebMat[6]->vertex_format |= 0x100000;
  DebMat[6]->tex = texture_id;
  DebMat[5]->tex = texture_id;
  DebMat[4]->tex = texture_id;
  DebMat[3]->tex = texture_id;
  DebMat[2]->tex = texture_id;
  DebMat[1]->tex = texture_id;
  DebMat[0]->tex = texture_id;
  DebMat[7] = NuMtlCreateEx3D(1, 2);
  DebMat[7]->dx = 1.0f;
  DebMat[7]->dy = 1.0f;
  DebMat[7]->dz = 1.0f;
  DebMat[7]->cull_mode = 2;
  DebMat[7]->z_mode = 1;
  DebMat[7]->filter_mode = 0;
  DebMat[7]->lighting = 2;
  DebMat[7]->vertex_colour = 1;
  DebMat[7]->u_address = 1;
  DebMat[7]->v_address = 1;
  DebMat[7]->opacity = 0.999f;
  DebMat[7]->alpha_mode = 1;
  DebMat[7]->alpha_fail = 1;
  DebMat[7]->tex = 1;
  DebMat[7]->prio = 128;
  DebMat[7]->vertex_format |= 0x100000;
  DebMat[7]->transform_scale = 0.25f;
  DebMat[7]->material_kind = 0x97;
  NuMtlUpdate(DebMat[7]);
  DebMat[8] = CreateCopyMatInline(DebMat[0], 0, 6, 0, 1);
  DebMat[10] = CreateCopyMatInline(DebMat[2], 0, 1, 1, 1);
  DebMat[11] = CreateCopyMatInline(DebMat[3], 0, 3, 1, 1);
  DebMat[12] = CreateCopyMat(DebMat[0], 1, 2, 1, 1);
  DebMat[13] = CreateCopyMat(DebMat[0], 1, 1, 1, 1);
  DebMat[14] = CreateCopyMat(DebMat[0], 1, 3, 1, 1);
  DebMat[12]->vertex_format |= 0x100000;
  DebMat[13]->vertex_format |= 0x100000;
  DebMat[14]->vertex_format |= 0x100000;
  DebMat[14]->tex = texture_id;
  DebMat[13]->tex = texture_id;
  DebMat[12]->tex = texture_id;
  for (i = 0; debtab[i] != NULL; ++i) {
    if (debtab[i]->frame_divisor == 0) {
      debtab[i]->frame_divisor = 1;
    }
    debtab[i]->animation_rate.rate =
        (f32)(debtab[i]->texture_frames * 60.0 / debtab[i]->frame_divisor);
    debtab[i]->animation_rate.packed_rate =
        (debtab[i]->animation_rate.packed_rate & 0xfffff800) +
        (((u16)debtab[i]->texture_frames * (debtab[i]->texture_rows - 1)) &
         0x3ff);
    debtab[i]->alpha_keys[0].value /= debtab[i]->particle_lifetime;
    debtab[i]->texture_u0 += 524288.0;
    debtab[i]->texture_u1 += 524288.0;
    debtab[i]->texture_v0 += 524288.0;
    debtab[i]->texture_v1 += 524288.0;
  }
  for (i = 0; i < debinf_count_a28cb4; ++i) {
    effecttypes[i].native_data = NULL;
  }
  freeDmaDebType = 0;
  if (debris_suspended == 0) {
    if (trash_buffer != NULL) {
      DebrisTrashableSetup(trash_buffer, &trash_end);
    } else {
      DebrisTrashableSetup(buffer, &buffer_end);
    }
  }
  for (i = 0; i < maxdebkeys; ++i) {
    freedebkeys[i] = (i16)i;
  }
  for (i = 0; i < maxdebkeys; ++i) {
    debkeydata[i].finite = 0;
    debkeydata[i].particle_cursor = 0;
    debkeydata[i].emitter_rotation_x = 0;
    debkeydata[i].emitter_rotation_y = 0;
    debkeydata[i].finite_count = 0;
    debkeydata[i].effect_index = 0;
    debkeydata[i].allocation_index = -1;
  }
  NuMtxSetIdentity(&xzfacingmtx);
  NuMtxRotateX(&xzfacingmtx, -0x4000);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057af30
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name,
                 i32 chunk_count, i32 key_count, i32 effect_count) {
  DebrisSetup2(buffer, buffer_end, buffer, buffer_end, texture_name,
               chunk_count, 0x20, key_count, effect_count);
}

// GLOBAL: LEGOBATMAN 0x009f79a4
extern DEBRIS_RENDER_CHUNK *ParticleChunkRenderStack[];
// GLOBAL: LEGOBATMAN 0x00a0f9c4
extern i32 freedebchkptrg;
// GLOBAL: LEGOBATMAN 0x00a0f9d4
extern i32 freedebchkptr;
// GLOBAL: LEGOBATMAN 0x00a28c78
extern f32 globaltime;
// GLOBAL: LEGOBATMAN 0x00a28c7c
extern f32 panelglobaltime;
void FUN_0055d150(DEBRIS_RENDER_CHUNK *chunk, DEBRIS_RENDER_CHUNK **stack);
void LinkDmaParticalSets(debris_particle_chunk_s **chunks, i32 count);

// FUNCTION: LEGOBATMAN 0x0057af60
void DebReAlloc2(DEBRISKEY *key) {
  DEBRIS_INFO *effect = debtab[key->effect_index];
  i32 extra = key->previous_allocated_chunk_count - key->allocated_chunk_count;
  i32 i;
  i32 j;
  i32 panel_time;
  if (extra == 0) {
    return;
  }
  if (extra > 0) {
    if (effect->particle_type == 7) {
      if (freedebchkptrg + extra >= debrischunksglass) {
        return;
      }
      for (i = 0; i < extra; ++i) {
        key->particle_chunks[key->allocated_chunk_count + i] =
            freedebchunksglass[freedebchkptrg + i];
        for (j = 0; j < 12; ++j) {
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
      }
      if (key->allocated_chunk_count == 0) {
        for (i = 0; i < debrischunks + debrischunksglass; ++i) {
          if (ParticleChunkToRender[i].particle_chunk == NULL) {
            ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[i].effect = effect;
            ParticleChunkToRender[i].key = key;
            ParticleChunkToRender[i].render_priority = key->render_priority;
            if (key->visible != 0) {
              FUN_0055d150(&ParticleChunkToRender[i],
                           &ParticleChunkRenderStack[effect->time_group]);
            }
            break;
          }
        }
      }
      key->allocated_chunk_count += extra;
      if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
      } else {
        key->particle_count += 12;
      }
      freedebchkptrg += extra;
      LinkDmaParticalSets(key->particle_chunks, key->allocated_chunk_count);
    } else {
      if (freedebchkptr + extra >= debrischunks) {
        return;
      }
      for (i = 0; i < extra; ++i) {
        key->particle_chunks[key->allocated_chunk_count + i] =
            freedebchunks[freedebchkptr + i];
        for (j = 0; j < 32; ++j) {
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
      }
      if (key->allocated_chunk_count == 0) {
        for (i = 0; i < debrischunksglass + debrischunks; ++i) {
          if (ParticleChunkToRender[i].particle_chunk == NULL) {
            ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[i].effect = effect;
            ParticleChunkToRender[i].key = key;
            ParticleChunkToRender[i].render_priority = key->render_priority;
            if (key->visible != 0) {
              FUN_0055d150(&ParticleChunkToRender[i],
                           &ParticleChunkRenderStack[effect->time_group]);
            }
            break;
          }
        }
      }
      key->allocated_chunk_count += extra;
      if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
      } else {
        key->particle_count += 32;
      }
      freedebchkptr += extra;
      LinkDmaParticalSets(key->particle_chunks, key->allocated_chunk_count);
    }
    return;
  }
  if (freechunkcontrolsptr - extra > (debrischunks + debrischunksglass) * 2) {
    return;
  }
  FUN_0055bb40();
  for (i = extra; i < 0; ++i) {
    freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
        key->particle_chunks[key->allocated_chunk_count + i];
    if (effect->particle_type == 7) {
      freechunkcontrols[freechunkcontrolsptr]->active = 7;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->active = 0;
    }
    if (effect->time_group == 4) {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          debtab[key->effect_index]->trail_count *
              debtab[key->effect_index]->trail_time +
          (debtab[key->effect_index]->particle_lifetime + panelglobaltime);
      panel_time = 1;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          debtab[key->effect_index]->trail_count *
              debtab[key->effect_index]->trail_time +
          (debtab[key->effect_index]->particle_lifetime + globaltime);
      panel_time = 0;
    }
    AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                           &debris_chunk_control_stack[panel_time]);
    ++freechunkcontrolsptr;
  }
  g_unk00a28c74 = 0;
  if (extra == -key->allocated_chunk_count) {
    for (i = 0; i < debrischunksglass + debrischunks; ++i) {
      if (ParticleChunkToRender[i].particle_chunk == key->particle_chunks[0]) {
        ParticleChunkToRender[i].effect = debtab[key->effect_index];
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
        ParticleChunkToRender[i].position.x = key->position.x;
        ParticleChunkToRender[i].position.y = key->position.y;
        ParticleChunkToRender[i].position.z = key->position.z;
        ParticleChunkToRender[i].render_priority = key->render_priority;
        break;
      }
    }
  } else {
    LinkDmaParticalSets(
        &key->particle_chunks[key->allocated_chunk_count + extra], -extra);
    for (i = 0; i < debrischunksglass + debrischunks; ++i) {
      if (ParticleChunkToRender[i].particle_chunk == NULL) {
        ParticleChunkToRender[i].particle_chunk =
            key->particle_chunks[key->allocated_chunk_count + extra];
        ParticleChunkToRender[i].effect = debtab[key->effect_index];
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
        ParticleChunkToRender[i].position.x = key->position.x;
        ParticleChunkToRender[i].position.y = key->position.y;
        ParticleChunkToRender[i].position.z = key->position.z;
        ParticleChunkToRender[i].render_priority = key->render_priority;
        if (key->visible != 0) {
          FUN_0055d150(
              &ParticleChunkToRender[i],
              &ParticleChunkRenderStack[debtab[key->effect_index]->time_group]);
        }
        break;
      }
    }
  }
  for (i = extra; i < 0; ++i) {
    key->particle_chunks[key->allocated_chunk_count + i] = NULL;
  }
  key->allocated_chunk_count = key->previous_allocated_chunk_count;
  key->particle_count = key->previous_particle_count;
  if (key->previous_particle_count != 0) {
    LinkDmaParticalSets(key->particle_chunks,
                        key->previous_allocated_chunk_count);
  }
}

// FUNCTION: LEGOBATMAN 0x0057b880
void DebReAlloc(DEBRISKEY *key, i32 particle_count) {
  DEBRIS_INFO *effect = debtab[key->effect_index];
  key->previous_particle_count = (i16)particle_count;
  if (effect->particle_type == 7) {
    key->previous_allocated_chunk_count = (i16)((particle_count + 11) / 12);
  } else {
    key->previous_allocated_chunk_count = (i16)((particle_count + 31) / 32);
  }
  if (key->previous_allocated_chunk_count > 32) {
    key->previous_allocated_chunk_count = 32;
    key->previous_particle_count = effect->particle_type == 7 ? 0x180 : 0x400;
  }
  if (key->previous_allocated_chunk_count == key->allocated_chunk_count) {
    key->particle_count = key->previous_particle_count;
  } else if (key->previous_allocated_chunk_count != 0 &&
             key->allocated_chunk_count == 0) {
    DebReAlloc2(key);
  }
}

void FUN_0055bb80(i32 index);
void FUN_0055d780(i32 *handle);
void RemoveDebrisEffectFromStack(DEBRISKEY *key);

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
void RemoveAnyChunkControls(debris_particle_chunk_s *chunk);
// GLOBAL: LEGOBATMAN 0x00a28cc4
extern DEBRISKEY *debris_keystack;

static __forceinline void DebGetLockInline() {
  while (g_unk00a28c74 != 0)
    Sleep(1);
  g_unk00a28c74 = 1;
}

static inline void DebReleaseLockInline() { g_unk00a28c74 = 0; }

// The bodies of AddChunkControlToStack and RemoveDebrisEffectFromStack as
// DebFree inlines them.
static inline void AddChunkControlInline(DEBRIS_CHUNK_CONTROL *control,
                                         DEBRIS_CHUNK_CONTROL **stack) {
  while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
    stack = &(*stack)->next;
  }
  control->next = *stack;
  *stack = control;
}

static inline void RemoveDebrisEffectInline(DEBRISKEY *key) {
  if (key->next == NULL) {
    debris_keystack = key->previous;
    if (debris_keystack != NULL) {
      debris_keystack->next = NULL;
    }
  } else {
    key->next->previous = key->previous;
    if (key->previous != NULL) {
      key->previous->next = key->next;
    }
  }
  key->next = NULL;
  key->previous = NULL;
}

// FUNCTION: LEGOBATMAN 0x0057b940
void DebFree(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 linked;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  if (*handle == -1) {
    return;
  }
  FUN_0055bb80(*handle);
  for (i = freedebkeyptr; i < maxdebkeys; ++i) {
    if (freedebkeys[i] == *handle) {
      debkeydata[*handle].allocation_locked = 0;
      *handle = -1;
      return;
    }
  }
  if (debkeydata[*handle].effect_index == 0) {
    debkeydata[*handle].allocation_locked = 0;
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  if (debkeydata[*handle].allocated_chunk_count != 0) {
    DebGetLockInline();
    for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
      RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
          debkeydata[*handle].particle_chunks[i];
      if (effect->particle_type == 7) {
        freechunkcontrols[freechunkcontrolsptr]->active = 7;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->active = 0;
      }
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      if (effect->time_group == 4) {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            debtab[debkeydata[*handle].effect_index]->trail_count *
                debtab[debkeydata[*handle].effect_index]->trail_time +
            (debtab[debkeydata[*handle].effect_index]->particle_lifetime +
             panelglobaltime);
        panel_time = 1;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            debtab[debkeydata[*handle].effect_index]->trail_count *
                debtab[debkeydata[*handle].effect_index]->trail_time +
            (debtab[debkeydata[*handle].effect_index]->particle_lifetime +
             globaltime);
        panel_time = 0;
      }
      control = freechunkcontrols[freechunkcontrolsptr];
      AddChunkControlInline(control, &debris_chunk_control_stack[panel_time]);
      ++freechunkcontrolsptr;
    }
    DebReleaseLockInline();
    for (i = 0; i < debrischunks + debrischunksglass; ++i) {
      if (ParticleChunkToRender[i].particle_chunk ==
          debkeydata[*handle].particle_chunks[0]) {
        ParticleChunkToRender[i].effect = effect;
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation =
            debkeydata[*handle].effect_orientation;
        ParticleChunkToRender[i].position.x = debkeydata[*handle].position.x;
        ParticleChunkToRender[i].position.y = debkeydata[*handle].position.y;
        ParticleChunkToRender[i].position.z = debkeydata[*handle].position.z;
        break;
      }
    }
  }
  linked = 0;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] == *handle) {
      linked = 1;
      effect->particle_keys[i] = -1;
    }
  }
  if (linked == 0) {
    RemoveDebrisEffectInline(&debkeydata[*handle]);
  }
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    debkeydata[*handle].particle_chunks[i] = NULL;
  }
  debkeydata[*handle].allocated_chunk_count = 0;
  debkeydata[*handle].effect_index = 0;
  debkeydata[*handle].allocation_index = -1;
  freedebkeys[--freedebkeyptr] = (i16)*handle;
  debkeydata[*handle].allocation_locked = 0;
  *handle = -1;
}

// FUNCTION: LEGOBATMAN 0x0057be20
void DebFreeInstantly(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 linked;
  if (*handle == -1) {
    return;
  }
  FUN_0055bb80(*handle);
  for (i = freedebkeyptr; i < maxdebkeys; ++i) {
    if (freedebkeys[i] == *handle) {
      debkeydata[*handle].allocation_locked = 0;
      *handle = -1;
      return;
    }
  }
  if (debkeydata[*handle].effect_index == 0) {
    debkeydata[*handle].allocation_locked = 0;
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  FUN_0055d780(handle);
  linked = 0;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] == *handle) {
      linked = 1;
      effect->particle_keys[i] = -1;
    }
  }
  if (linked == 0) {
    RemoveDebrisEffectFromStack(&debkeydata[*handle]);
  }
  debkeydata[*handle].effect_index = 0;
  debkeydata[*handle].allocation_index = -1;
  freedebkeys[--freedebkeyptr] = (i16)*handle;
  debkeydata[*handle].allocation_locked = 0;
  *handle = -1;
}

// FUNCTION: LEGOBATMAN 0x0057bf70
void DebrisKeyFree(DEBRISKEY *key) {
  i32 handle = key->allocation_index;
  DebFree(&handle);
}

// FUNCTION: LEGOBATMAN 0x0057bf90
void DebFreeAllCreatedEffects(void) {
  i32 i;
  for (i = 0; i < g_unk00a28cb0; ++i) {
    SfxMtxEntry *key = &g_unk00a28cc0[i];
    if (key->f182 != 0 && key->f2f9 != 0) {
      i32 handle = i;
      DebFreeInstantly(&handle);
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057bff0
void DebFreeAllPanelEffects(void) {
  i32 j;
  for (j = 0; j < maxdebkeys; ++j) {
    if (debkeydata[j].effect_index != 0 &&
        debtab[debkeydata[j].effect_index]->time_group == 4) {
      i32 key = j;
      DebFreeInstantly(&key);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0057c050
void SfxResetEntryMtx(i32 index, i16 rot_z, i16 rot_y) {
  if (index != -1) {
    NuMtxCopyInline(g_unk00a28cc0[index].mtx, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(g_unk00a28cc0[index].mtx, rot_z);
    NuMtxRotateYInline(g_unk00a28cc0[index].mtx, rot_y);
    g_unk00a28cc0[index].f300 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0057c0b0
void SfxResetEntryMtx3(i32 index, i16 rot_z, i16 rot_y, i16 rot_x) {
  if (index != -1) {
    NuMtxCopyInline((f32 *)((u8 *)&g_unk00a28cc0[index] + 0x80),
                    (f32 *)&vumtx_identity);
    NuMtxRotateZInline((f32 *)((u8 *)&g_unk00a28cc0[index] + 0x80), rot_z);
    NuMtxRotateYInline((f32 *)((u8 *)&g_unk00a28cc0[index] + 0x80), rot_y);
    NuMtxRotateXInline((f32 *)((u8 *)&g_unk00a28cc0[index] + 0x80), rot_x);
    g_unk00a28cc0[index].f300 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0057c130
void SfxSetEntryMtx(i32 index, u8 val, i16 rot_x, i16 rot_y) {
  if (index != -1) {
    *((u8 *)&g_unk00a28cc0[index] + 0x2fa) = val;
    NuMtxCopyInline(g_unk00a28cc0[index].mtx2, (f32 *)&vumtx_identity);
    NuMtxRotateXInline(g_unk00a28cc0[index].mtx2, rot_x);
    NuMtxRotateYInline(g_unk00a28cc0[index].mtx2, rot_y);
  }
}

extern i32 debinf_count_a28cb4;
extern DEBRIS_INFO *g_debrisInfo_a28cbc;

typedef struct DebScale {
  i32 base_effect_index;   // 0x0
  i32 scaled_effect_index; // 0x4
  f32 scale;               // 0x8
} DebScale;

// GLOBAL: LEGOBATMAN 0x00a28cc8
extern DebScale *debscale;
// GLOBAL: LEGOBATMAN 0x0095ded4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOBATMAN 0x00a29558
extern i32 edpp_types_used;
extern "C" void Unk_00557d00(const char *fmt, ...);
void DebrisReScale(i32 effect_index, f32 scale);

// FUNCTION: LEGOBATMAN 0x0057c1a0
i32 CreateScaledEffect(i32 effect_index, f32 requested_scale) {
  i32 i;
  i32 result;
  i32 closest_index;
  f32 ratio;
  f32 distance;
  f32 closest_distance;
  char shortened[16];
  i32 scans;
  result = 0;
  scans = 0;
  if (effect_index < 1) {
    return -1;
  }
  if (effect_index > debinf_count_a28cb4) {
    return -1;
  }
  if (debtab[effect_index] == NULL) {
    return -1;
  }
  if (debtab[effect_index]->scale != 1.0f) {
    effect_index = debtab[effect_index]->base_effect_index;
    if (debtab[effect_index] == NULL) {
      return -1;
    }
  }
  if (requested_scale > (f64)0.9f && requested_scale < 1.1f) {
    result = effect_index;
  }
  if (requested_scale < 0.01f) {
    requested_scale = 0.01f;
  }
  if (result == 0) {
    for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
      if (debscale[i].base_effect_index == effect_index &&
          debscale[i].scale == requested_scale) {
        result = debscale[i].scaled_effect_index;
      }
      if (result != 0) {
        if (debtab[result] != NULL && debtab[result]->base_effect_index ==
                                          debscale[i].base_effect_index) {
          break;
        }
        debscale[i].scale = 0.0f;
        result = 0;
      }
      ++scans;
    }
    if (result == 0) {
      ratio = requested_scale / debtab[effect_index]->scale;
      if (ratio <= 1.0f) {
        ratio = 1.0f - ratio;
      } else {
        ratio = ratio - 1.0;
      }
      closest_index = effect_index;
      closest_distance = ratio;
      for (i = 1; i < debinf_count_a28cb4; ++i) {
        if (debtab[i] != NULL && debtab[i]->base_effect_index == effect_index) {
          ratio = NuFdiv(requested_scale, debtab[i]->scale);
          distance = ratio <= 1.0f ? 1.0f - ratio : ratio - 1.0;
          if (distance < closest_distance) {
            closest_distance = distance;
            closest_index = i;
          }
        }
      }
      if (closest_index != 0 && closest_distance < (f64)0.1f) {
        result = closest_index;
      } else {
        for (i = 1; i < debinf_count_a28cb4; ++i) {
          if (debtab[i] == NULL) {
            result = i;
            debtab[result] = &g_debrisInfo_a28cbc[result];
            *debtab[result] = *debtab[effect_index];
            debtab[result]->native_data = NULL;
            for (i = 0; i < 8; ++i) {
              debtab[result]->particle_keys[i] = -1;
            }
            DebrisReScale(result, requested_scale);
            if (debtab[result]->time_group == 4) {
              debtab[result]->last_render_time = panelglobaltime;
            } else {
              debtab[result]->last_render_time = globaltime;
            }
            debtab[result]->scale = requested_scale;
            debtab[result]->base_effect_index = effect_index;
            if (strlen(debtab[effect_index]->name) <= 12) {
              sprintf(debtab[result]->name, "%s%03d",
                      debtab[effect_index]->name, result);
            } else {
              sprintf(shortened, "%s", debtab[effect_index]->name);
              shortened[12] = 0;
              sprintf(debtab[result]->name, "%s%03d", shortened, result);
            }
            ++edpp_types_used;
            for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
              if (debscale[i].scale == 0.0f) {
                debscale[i].base_effect_index = effect_index;
                debscale[i].scale = requested_scale;
                debscale[i].scaled_effect_index = result;
                break;
              }
            }
            break;
          }
        }
        if (result == 0) {
          Unk_00557d00((const char *)debtab[effect_index], (f64)requested_scale,
                       scans);
          result = closest_index;
        }
      }
    }
  }
  return result;
}

void DebrisReColour(i32 index, i32 r, i32 g, i32 b);

// FUNCTION: LEGOBATMAN 0x0057c640
i32 FUN_0057c640(i32 effect_index, i32 r, i32 g, i32 b) {
  i32 result;
  i32 i;
  char shortened[16];
  DEBRIS_INFO *copy;

  if (effect_index < 1) {
    return -1;
  }
  if (effect_index > debinf_count_a28cb4) {
    return -1;
  }
  if (debtab[effect_index] == NULL) {
    return -1;
  }
  if (debtab[effect_index]->base_effect_index != 0) {
    effect_index = debtab[effect_index]->base_effect_index;
    if (debtab[effect_index] == NULL) {
      return -1;
    }
  }
  result = 0;
  for (i = 1; i < debinf_count_a28cb4; ++i) {
    if (debtab[i] == NULL) {
      result = i;
      debtab[i] = &g_debrisInfo_a28cbc[i];
      *debtab[i] = *debtab[effect_index];
      debtab[i]->native_data = NULL;
      debtab[i]->particle_keys[0] = -1;
      debtab[i]->particle_keys[1] = -1;
      debtab[i]->particle_keys[2] = -1;
      debtab[i]->particle_keys[3] = -1;
      debtab[i]->particle_keys[4] = -1;
      debtab[i]->particle_keys[5] = -1;
      debtab[i]->particle_keys[6] = -1;
      debtab[i]->particle_keys[7] = -1;
      DebrisReColour(i, r, g, b);
      copy = debtab[i];
      if (copy->time_group == 4) {
        copy->last_render_time = panelglobaltime;
      } else {
        copy->last_render_time = globaltime;
      }
      debtab[i]->base_effect_index = effect_index;
      if (strlen(debtab[effect_index]->name) <= 12) {
        sprintf(debtab[i]->name, "%s%03d", debtab[effect_index]->name, i);
      } else {
        sprintf(shortened, "%s", debtab[effect_index]->name);
        shortened[12] = 0;
        sprintf(debtab[i]->name, "%s%03d", shortened, i);
      }
      ++edpp_types_used;
      break;
    }
  }
  if (result == 0) {
    Unk_00557d00(debtab[effect_index]->name);
    result = effect_index;
  }
  return result;
}

// GLOBAL: LEGOBATMAN 0x00a28c6c
extern i32 debris_suspended;
// GLOBAL: LEGOBATMAN 0x0095deb8
extern i32 update_debris_enabled;
// GLOBAL: LEGOBATMAN 0x00a28cd4
extern i32 forced_debris_thinning;
// GLOBAL: LEGOBATMAN 0x0095dee4
extern f32 debris_thinning_level;
// GLOBAL: LEGOBATMAN 0x009e89a4
extern i32 freedebkeyptr;
// GLOBAL: LEGOBATMAN 0x00a28cb0
extern i32 maxdebkeys;
// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX g_mtx_identity_9696f0;
void FUN_0055bbe0(i32 index);
f32 CameraEmitterDistance(NUVEC *position);
f32 NuFmin(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 flag);
void NuVecAddScale(NUVEC *out, NUVEC *a, NUVEC *b, f32 k);
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control,
                                 DEBRIS_CHUNK_CONTROL **stack);
i32 DebAlloc(void);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
extern DEBRISGENERATOR g_gensorttab_95deec[];
extern DEBRISMOMENTUMADJUSTER g_gencodetab_95df20[];

#define DEB5_RETURN()                                                          \
  {                                                                            \
    g_debrisInfo_a28cbc[effect_index].disabled = 0;                            \
    return;                                                                    \
  }

// FUNCTION: LEGOBATMAN 0x0057c890
void AddVariableShotDebrisEffectTimed5(i32 effect_index, NUVEC *position,
                                       NUVEC *momentum, NUVEC *position_delta,
                                       i32 count, f32 duration,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 render_priority, i8 timed_flags) {
  DEBRIS_INFO *effect;
  f32 distance = 1.0f;
  f32 thinning;
  f32 emission_interval;
  f32 rate;
  f32 now;
  f32 end_time;
  f32 emission_time;
  f64 first_emission_time;
  f32 emission_epoch;
  i32 panel_time;
  i32 emission_count;
  i32 i;
  i32 j;
  i32 particle;
  i32 particle_count;
  i32 particle_key_slot;
  DEBRISKEY *key;
  i32 required_chunks;
  i32 new_chunk_count;
  i32 new_key_index;
  DEBRISPARTICLE *generated;
  i32 chunk_index;
  DEBRIS_CHUNK_CONTROL *control;
  DEBRIS_CHUNK_CONTROL **stack;
  debris_particle_chunk_s *last_chunk;

  if (debris_suspended != 0 || update_debris_enabled == 0 ||
      effect_index == -1 || effect_index == 0 ||
      effect_index >= debinf_count_a28cb4) {
    return;
  }
  FUN_0055bbe0(effect_index);
  effect = debtab[effect_index];
  if (effect == NULL) {
    DEB5_RETURN();
  }
  if (count == -1) {
    count = effect->frequency;
  }
  if (count <= 0) {
    DEB5_RETURN();
  }
  if (effect->time_group != 4) {
    distance = CameraEmitterDistance(position);
    if (distance < effect->cut_on ||
        (effect->clip_extent > 0.0f && effect->clip_extent <= distance)) {
      DEB5_RETURN();
    }
  }
  thinning = forced_debris_thinning != 0
                 ? debris_thinning_level
                 : NuFmin(effect->thinning, debris_thinning_level);
  rate = NuFdiv((f32)count, thinning);
  if (rate < 4.0f) {
    thinning = NuFmax(1.0f, NuFdiv((f32)count, 4.0f));
  }
  rate = NuFdiv((f32)count, thinning);
  emission_interval = NuFdiv(1.0f, rate);
  if (emitter_orientation == NULL) {
    emitter_orientation = &g_mtx_identity_9696f0;
  }
  if (particle_orientation == NULL) {
    particle_orientation = &g_mtx_identity_9696f0;
  }
  if (effect->time_group == 4) {
    now = panelglobaltime;
    panel_time = 1;
  } else {
    now = globaltime;
    panel_time = 0;
  }
  end_time = now + duration;
  emission_epoch = (i32)NuFdiv(now, emission_interval) * emission_interval;
  first_emission_time = emission_epoch + emission_interval;
  emission_count = 0;
  emission_time = first_emission_time;
  i = 0;
  while (emission_time <= end_time && ++i < 100) {
    ++emission_count;
    emission_time += emission_interval;
  }
  if (emission_count == 0) {
    DEB5_RETURN();
  }
  particle_count = emission_count * (effect->trail_count + 1);
  key = NULL;
  particle_key_slot = -1;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] != -1) {
      key = &debkeydata[effect->particle_keys[i]];
      if (effect->particle_type == 7) {
        if (key->particle_count + particle_count <= 0x180) {
          particle_key_slot = i;
          break;
        }
      } else if (key->particle_count + particle_count <= 0x400) {
        particle_key_slot = i;
        break;
      }
    } else if (freedebkeyptr < maxdebkeys) {
      new_key_index = DebAlloc();
      effect->particle_keys[i] = (i16)new_key_index;
      key = &debkeydata[(i16)new_key_index];
      key->effect_index = (i16)effect_index;
      key->finite_count = 0;
      key->generator = g_gensorttab_95deec[effect->generator_type];
      key->momentum_adjuster =
          g_gencodetab_95df20[effect->momentum_adjustment_type];
      key->effect_orientation = *particle_orientation;
      key->effect_orientation.m30 = 0.0f;
      key->effect_orientation.m31 = 0.0f;
      key->effect_orientation.m32 = 0.0f;
      DebrisEmitterPos(effect->particle_keys[i], 0.0f, 0.0f, 0.0f);
      key->render_priority = render_priority;
      key->timed_flags = timed_flags;
      particle_key_slot = i;
      break;
    }
  }
  if (key == NULL) {
    DEB5_RETURN();
  }
  key->cutoff_distance = distance;
  if (effect->particle_type == 7) {
    if (particle_count + key->particle_count >
        key->allocated_chunk_count * 12) {
      if (key->allocated_chunk_count < 0) {
        key->allocated_chunk_count = 0;
      }
      required_chunks = (particle_count + key->particle_count + 11) / 12;
      new_chunk_count = required_chunks - key->allocated_chunk_count;
      if (freedebchkptrg + new_chunk_count >= debrischunksglass) {
        DEB5_RETURN();
      }
      if (required_chunks > 32) {
        DEB5_RETURN();
      }
      for (i = 0; i < new_chunk_count; ++i) {
        key->particle_chunks[key->allocated_chunk_count] =
            freedebchunksglass[freedebchkptrg];
        ++freedebchkptrg;
        for (particle = 0; particle < 12; ++particle) {
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .inverse_lifetime = 32768.0f;
        }
        ++key->allocated_chunk_count;
      }
      key->allocated_chunk_count = (i16)required_chunks;
      LinkDmaParticalSets(key->particle_chunks, required_chunks);
      if (required_chunks == new_chunk_count) {
        for (j = 0; j < debrischunks + debrischunksglass; ++j) {
          if (NULL == ParticleChunkToRender[j].particle_chunk) {
            ParticleChunkToRender[j].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[j].effect = effect;
            ParticleChunkToRender[j].key = key;
            ParticleChunkToRender[j].render_priority = render_priority;
            FUN_0055d150(&ParticleChunkToRender[j],
                         &ParticleChunkRenderStack[effect->time_group]);
            break;
          }
        }
      }
    }
  } else {
    if (particle_count + key->particle_count >
        key->allocated_chunk_count * 32) {
      if (key->allocated_chunk_count < 0) {
        key->allocated_chunk_count = 0;
      }
      required_chunks = (particle_count + key->particle_count + 31) / 32;
      new_chunk_count = required_chunks - key->allocated_chunk_count;
      if (freedebchkptr + new_chunk_count >= debrischunks) {
        DEB5_RETURN();
      }
      if (required_chunks > 32) {
        DEB5_RETURN();
      }
      for (i = 0; i < new_chunk_count; ++i) {
        key->particle_chunks[key->allocated_chunk_count] =
            freedebchunks[freedebchkptr];
        ++freedebchkptr;
        for (particle = 0; particle < 32; ++particle) {
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .inverse_lifetime = 32768.0f;
        }
        ++key->allocated_chunk_count;
      }
      key->allocated_chunk_count = (i16)required_chunks;
      LinkDmaParticalSets(key->particle_chunks, required_chunks);
      if (required_chunks == new_chunk_count) {
        for (j = 0; j < debrischunksglass + debrischunks; ++j) {
          if (NULL == ParticleChunkToRender[j].particle_chunk) {
            ParticleChunkToRender[j].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[j].effect = effect;
            ParticleChunkToRender[j].key = key;
            ParticleChunkToRender[j].render_priority = render_priority;
            FUN_0055d150(&ParticleChunkToRender[j],
                         &ParticleChunkRenderStack[effect->time_group]);
            break;
          }
        }
      }
    }
  }
  key->particle_count += (i16)particle_count;
  if (momentum != NULL) {
    key->momentum.x = momentum->x;
    key->momentum.y = momentum->y;
    key->momentum.z = momentum->z;
  } else {
    key->momentum.x = 0.0f;
    key->momentum.y = 0.0f;
    key->momentum.z = 0.0f;
  }
  DebrisEmitterOrientationMtx(effect->particle_keys[particle_key_slot],
                              emitter_orientation);
  key->emission_epoch = emission_epoch;
  i = 0;
  emission_time = first_emission_time;
  while (emission_time <= end_time && ++i < 100) {
    if (position_delta != NULL) {
      NuVecAddScale(&key->emission_position, position, position_delta,
                    emission_time - end_time);
    } else {
      key->emission_position.x = position->x;
      key->emission_position.y = position->y;
      key->emission_position.z = position->z;
    }
    key->emission_time = emission_time;
    generated = key->generator(key, effect, emission_time);
    if (effect->process_spheres != 0 && i == 1 && generated != NULL) {
      DebrisProcessSpheres(generated, emission_time, effect, key, 1);
    }
    emission_time = emission_interval + key->emission_epoch;
  }
  FUN_0055bb40();
  if (key->controlled_chunk_count < key->allocated_chunk_count) {
    for (chunk_index = key->controlled_chunk_count;
         chunk_index < key->allocated_chunk_count; ++chunk_index) {
      if (freechunkcontrolsptr < (debrischunks + debrischunksglass) * 2) {
        freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
            key->particle_chunks[chunk_index];
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            now + effect->particle_lifetime +
            (f32)effect->trail_count * effect->trail_time;
        freechunkcontrols[freechunkcontrolsptr]->active = 1;
        freechunkcontrols[freechunkcontrolsptr]->owner = key;
        AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                               &debris_chunk_control_stack[panel_time]);
        ++freechunkcontrolsptr;
        ++key->controlled_chunk_count;
      }
    }
  }
  if (key->controlled_chunk_count == key->allocated_chunk_count) {
    stack = &debris_chunk_control_stack[panel_time];
    control = *stack;
    if (control != NULL) {
      last_chunk = key->particle_chunks[key->allocated_chunk_count - 1];
      do {
        if (control->particle_chunk == last_chunk) {
          RemoveChunkControlFromStack(control, stack);
          control->expiry_time = now + effect->particle_lifetime +
                                 (f32)effect->trail_count * effect->trail_time;
          AddChunkControlToStack(control, stack);
          break;
        }
        control = control->next;
      } while (control != NULL);
    }
  }
  g_unk00a28c74 = 0;
  key->previous_particle_count = key->particle_count;
  key->previous_allocated_chunk_count = key->allocated_chunk_count;
  DEB5_RETURN();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d450
void AddVariableShotDebrisEffectMtx4(i32 effect, NUVEC *position,
                                     NUVEC *momentum, i32 count,
                                     NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation, u16 priority,
                                     i8 flags) {
  AddVariableShotDebrisEffectTimed5(
      effect, position, momentum, NULL, count * 30, debris_time_increment,
      emitter_orientation, particle_orientation, priority, flags);
}

void AddVariableShotDebrisEffectTimed1(i32, NUVEC *, i32, f32, i16, i16,
                                       NUMTX *);

i32 CreateScaledEffect(i32, f32);

struct DebrisTabEntry {
  char pad0[0x2e];
  i8 particle_type;
};
extern DebrisTabEntry **g_unk00a28cb8;

// FUNCTION: LEGOBATMAN 0x0057d4a0
void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation) {
  u16 priority;
  if (effect < 0 || g_unk00a28cb8[effect] == NULL) {
    return;
  }
  switch (g_unk00a28cb8[effect]->particle_type) {
  case 2:
    priority = 40000;
    break;
  case 3:
    priority = 30000;
    break;
  case 7:
    priority = 10000;
    break;
  default:
    priority = 20000;
    break;
  }
  AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count,
                                    time, emitter_orientation,
                                    particle_orientation, priority, 0);
}

// FUNCTION: LEGOBATMAN 0x0057d520
void AddVariableShotDebrisEffectMtx3(i32 effect, NUVEC *position,
                                     NUVEC *momentum, i32 count,
                                     NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation) {
  u16 priority;
  if (effect < 0 || g_unk00a28cb8[effect] == NULL) {
    return;
  }
  switch (g_unk00a28cb8[effect]->particle_type) {
  case 2:
    priority = 40000;
    break;
  case 3:
    priority = 30000;
    break;
  case 7:
    priority = 10000;
    break;
  default:
    priority = 20000;
    break;
  }
  AddVariableShotDebrisEffectTimed5(
      effect, position, momentum, NULL, count * 30, debris_time_increment,
      emitter_orientation, particle_orientation, priority, 0);
}

extern nuvec_s nuvec_zero;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d5a0
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, z_rotation);
  NuMtxRotateYInline(m, y_rotation);
  AddVariableShotDebrisEffectTimed3(effect, position, (NUVEC *)&nuvec_zero,
                                    count, time, (NUMTX *)m,
                                    particle_orientation);
}

// FUNCTION: LEGOBATMAN 0x0057d600
void AddVariableShotDebrisEffectRot(i32 effect, NUVEC *position, i32 count,
                                    i16 rot_z, i16 rot_y,
                                    NUMTX *particle_orientation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, rot_z);
  NuMtxRotateYInline(m, rot_y);
  AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&nuvec_zero, count,
                                  (NUMTX *)m, particle_orientation);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d660
void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                 i16 z_rotation, i16 y_rotation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, z_rotation);
  NuMtxRotateYInline(m, y_rotation);
  AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&nuvec_zero, count,
                                  (NUMTX *)m, NULL);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d6b0
i32 AddScaledVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                      f32 time, i16 z_rotation, i16 y_rotation,
                                      f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation,
                                      y_rotation, NULL);
  }
  return scaled;
}

void AddVariableShotDebrisEffectTimed3(i32, NUVEC *, NUVEC *, i32, f32, NUMTX *,
                                       NUMTX *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d700
i32 AddScaledVariableShotDebrisEffect1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *orientation, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation,
                                      y_rotation, orientation);
  }
  return scaled;
}

extern nuvec_s nuvec_zero;

// FUNCTION: LEGOBATMAN 0x0057d750
i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count,
                                       f32 time, NUMTX *emitter,
                                       NUMTX *particle, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed3(scaled, position, &nuvec_zero, count,
                                      time, emitter, particle);
  }
  return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d7a0
i32 AddScaledVariableShotDebrisEffect3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed3(scaled, position, momentum, count, time,
                                      emitter_orientation,
                                      particle_orientation);
  }
  return scaled;
}

// FUNCTION: LEGOBATMAN 0x0057d7f0
i32 AddScaledVariableShotDebrisEffect4(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 priority, i8 flags, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed5(scaled, position, momentum, NULL, count,
                                      time, emitter_orientation,
                                      particle_orientation, priority, flags);
  }
  return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d850
i32 AddScaledVariableShotDebrisEffect5(i32 effect, NUVEC *position,
                                       NUVEC *momentum, NUVEC *position_delta,
                                       i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 priority, i8 flags, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed5(
        scaled, position, momentum, position_delta, count, time,
        emitter_orientation, particle_orientation, priority, flags);
  }
  return scaled;
}

void FUN_0055bbe0(i32 index);
void FUN_0055bb80(i32 index);
i32 DebAlloc(void);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisStartOffset(i32 handle, f32 offset);

static inline void DebrisReflectionOrientation(i32 handle, i16 x, i16 y,
                                               f32 plane, f32 scale) {
  if (handle != -1) {
    debkeydata[handle].reflection_x = x;
    debkeydata[handle].reflection_y = y;
    debkeydata[handle].collision_plane = plane;
    debkeydata[handle].reflection_scale = scale;
  }
}

static inline void DebrisSetTrigger(i32 handle, i32 first, i32 second,
                                    f32 third) {
  if (handle != -1) {
    debkeydata[handle].trigger_first = first;
    debkeydata[handle].trigger_second = second;
    debkeydata[handle].switch_variable = third;
  }
}

static inline void AddDebrisEffectToStack(DEBRISKEY *key) {
  if (debris_keystack != NULL) {
    debris_keystack->next = key;
  }
  key->previous = debris_keystack;
  debris_keystack = key;
}

// FUNCTION: LEGOBATMAN 0x0057d8b0
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z) {
  i32 i;
  DEBRIS_INFO *effect;
  i32 newly_allocated;
  i32 key_index;
  f32 now;
  newly_allocated = 0;
  if (effect_index == -1 || effect_index == 0 ||
      effect_index >= debinf_count_a28cb4) {
    return;
  }
  FUN_0055bbe0(effect_index);
  effect = debtab[effect_index];
  if (effect == NULL) {
    g_debrisInfo_a28cbc[effect_index].disabled = 0;
    return;
  }

  if (*handle == -1) {
    *handle = DebAlloc();
    newly_allocated = 1;
  }
  key_index = *handle;
  if (key_index == -1) {
    g_debrisInfo_a28cbc[effect_index].disabled = 0;
    return;
  }

  now = effect->time_group == 4 ? panelglobaltime : globaltime;
  FUN_0055bb80(key_index);
  debkeydata[key_index].effect_index = (i16)(effect_index);
  debkeydata[key_index].finite = 0;
  DebrisStartOffset(key_index, effect->emission_start_offset);
  debkeydata[key_index].generator = g_gensorttab_95deec[effect->generator_type];
  debkeydata[key_index].momentum_adjuster =
      g_gencodetab_95df20[effect->momentum_adjustment_type];
  debkeydata[key_index].finite_count = 0;
  debkeydata[key_index].emitter_rotation_x = 0;
  debkeydata[key_index].emitter_rotation_y = 0;
  debkeydata[key_index].sphere_index = 0;
  debkeydata[key_index].sphere_next_time = 0.0f;
  for (i = 0; i < debtab[effect_index]->process_spheres; ++i) {
    debkeydata[key_index].process_spheres[i].time = -1.0f;
  }
  debkeydata[key_index].emission_position.x = 0.0f;
  debkeydata[key_index].emission_position.y = 0.0f;
  debkeydata[key_index].emission_position.z = 0.0f;
  debkeydata[key_index].momentum.x = 0.0f;
  debkeydata[key_index].momentum.y = 0.0f;
  debkeydata[key_index].momentum.z = 0.0f;
  debkeydata[key_index].emitter_momentum.x = 0.0f;
  debkeydata[key_index].emitter_momentum.y = 0.0f;
  debkeydata[key_index].emitter_momentum.z = 0.0f;
  debkeydata[key_index].portal_room = -1;
  debkeydata[key_index].orientation_flags = 7;
  debkeydata[key_index].gscene = NULL;
  debkeydata[key_index].orientation_dirty = 0.0f;
  debkeydata[key_index].cutoff_distance = 999999.0f;
  debkeydata[key_index].process_collision_sound = 0;
  debkeydata[key_index].last_update_time = now;
  debkeydata[key_index].runtime_created = 1;
  debkeydata[key_index].user_data = NULL;
  debkeydata[key_index].custom_facing = 0;
  if (debkeydata[key_index].emission_end_time < now) {
    debkeydata[key_index].emission_epoch =
        debkeydata[key_index].emission_end_time;
  } else {
    debkeydata[key_index].emission_epoch = now;
  }
  debkeydata[key_index].emission_disabled = 0;

  switch (effect->particle_type) {
  case 3:
    debkeydata[key_index].render_priority = 40000;
    break;
  case 7:
    debkeydata[key_index].render_priority = 20000;
    break;
  case 2:
    debkeydata[key_index].render_priority = 50000;
    break;
  default:
    debkeydata[key_index].render_priority = 30000;
    break;
  }
  for (i = 0; i < 4; ++i) {
    debkeydata[key_index].collision_timers[i] = 9999;
    if (effect->sound_data[i * 3] != -1 && effect->sound_data[i * 3] != 9998) {
      if (effect->sound_data[i * 3 + 1] == 4 ||
          effect->sound_data[i * 3 + 1] == 3) {
        debkeydata[key_index].collision_timers[i] = 1;
      }
      debkeydata[key_index].process_collision_sound = 1;
    }
  }
  DebrisEmitterPos(key_index, x, y, z);
  SfxResetEntryMtx3(key_index, 0, 0, 0);
  SfxResetEntryMtx(key_index, 0, 0);
  DebrisReflectionOrientation(key_index, 0, 0, 0, 0.9f);
  DebrisSetTrigger(key_index, 0, -1, 0);
  if (newly_allocated) {
    AddDebrisEffectToStack(debkeydata + key_index);
  }
  debkeydata[key_index].allocation_locked = 0;
  g_debrisInfo_a28cbc[effect_index].disabled = 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00674bd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

class ThingManager {
public:
  ThingManager();
  virtual ~ThingManager() {}
  char pad[0x114];
};

class SfxThingManager : public ThingManager {
public:
  SfxThingManager();
  virtual ~SfxThingManager();
};

// GLOBAL: LEGOBATMAN 0x00ad2a50
extern SfxThingManager *g_sfxThingManager;

// FUNCTION: LEGOBATMAN 0x00674bf0
SfxThingManager::SfxThingManager() { g_sfxThingManager = this; }

// FUNCTION: LEGOBATMAN 0x00674c10
SfxThingManager::~SfxThingManager() { g_sfxThingManager = 0; }

// FUNCTION: LEGOBATMAN 0x00674c30
void Unk_00674c30(void) {}

// FUNCTION: LEGOBATMAN 0x00674c40
void Unk_00674c40(void) {}

// FUNCTION: LEGOBATMAN 0x00674c50
void SfxThingManager_Create(void) { g_sfxThingManager = new SfxThingManager(); }

// SYNTHETIC: LEGOBATMAN 0x00674cd0 SfxThingManager::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00674d00
void Unk_00674d00(void) {}

struct Unk675ab0B {
  char pad0[0x24];
  char *p24;
};
struct Unk675ab0Obj {
  char pad0[0x50];
  int *p50;
  Unk675ab0B *p54;
};

i32 RotDiff(u16 current, u16 target);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x006756d0
static void Unk_006756d0(char *obj, NUVEC *in, NUVEC *out) {
  NUVEC a;
  NUVEC b;
  NUVEC c;
  i32 d = RotDiff(*(u16 *)(obj + 0x15aa), *(u16 *)(obj + 0x246));
  a = *in;
  NuVecSub(&b, &a, (NUVEC *)(obj + 0x5c));
  NuVecRotateY(&c, &b, -d);
  NuVecAdd(&c, &c, (NUVEC *)(obj + 0x8c));
  NuVecSub(&b, &a, &c);
  NuVecScale(&b, &b, 1.0f / FRAMETIME);
  out->x -= b.x;
  out->z -= b.z;
}

// FUNCTION: LEGOBATMAN 0x00675ab0
int FUN_00675ab0(Unk675ab0Obj *obj, void **out, int *flags, f32 *vals,
                 int count) {
  int n = 0;
  int j = 0;
  int off = 0x38;
  do {
    if (n >= count)
      break;
    char *d = obj->p54->p24;
    int idx = d[j + 0x30];
    if (idx == -1)
      break;
    if (obj->p50[idx + 5] != 0) {
      out[n] = (char *)obj + idx * 64 + 0xbc8;
      if (flags)
        flags[n] = (unsigned char)obj->p54->p24[j + 0x34];
      if (vals)
        vals[n] = *(f32 *)(obj->p54->p24 + off);
      n++;
    }
    j++;
    off += 4;
  } while (off < 0x48);
  return n;
}

struct Obj0065cc10;
// GLOBAL: LEGOBATMAN 0x009605a8
extern i32 g_unk009605a8;
// GLOBAL: LEGOBATMAN 0x009605ac
extern i32 g_unk009605ac;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;
// GLOBAL: LEGOBATMAN 0x0093648c
extern u16 g_unk0093648c;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
f32 NuVecNorm(NUVEC *out, NUVEC *v);
i32 ClimbType_Allowed(void *obj, u32 type);
f32 Obj_GetAnimSpeed(Obj0065cc10 *obj);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" void PlatOnOff(i32 index, i32 enabled);
void FUN_00643e20(char *obj, f32 *out, f32 *add);
void PushAway(NUVEC *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);

// Vehicle/beast/cannon contact pass: gathers up to 8 contact points (the held
// object, the grabbed item, the linked object's hit points) and pushes the
// object away from each one with a ray cast.
// STUB: LEGOBATMAN 0x00675b60
int FUN_00675b60(char *obj, i32 a2, i32 a3, i32 a4) {
  f32 vals[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  i32 kind[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  i32 flags[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  void *ptrs[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  void *list2[3] = {obj, 0, 0};
  i32 count2 = 1;
  i32 n = 0;
  NUVEC v, d, nrm, hit;
  NUVEC hold_pos;
  f32 t = 0.0f;

  if (*(u8 *)(obj + 0x258) == 0 || *(u8 *)(obj + 0x254) == 0)
    return 0;
  signed char hold = *(signed char *)(obj + 0x9db);
  if (hold != -1 && (hold == g_unk009605a8 || hold == g_unk009605ac))
    return 0;
  if (a3 != 0) {
    if (!(*(u8 *)(obj + 0x1fc) & 0x80))
      return 0;
    if (g_unk00960574 == -1 || hold != g_unk00960574)
      return 0;
    signed char s =
        *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x214);
    if (s == -1 || (*(i32 **)(obj + 0x50))[s + 5] == 0)
      return 0;
    vals[0] = 0.075f;
    ptrs[0] = obj + s * 64 + 0xbc8;
    flags[0] = 1;
    n = 1;
  } else if (a2 != 0) {
    FUN_00643e20(obj, (f32 *)&hit, (f32 *)&nrm);
    vals[0] = 0.1f;
    ptrs[0] = &hold_pos;
    flags[0] = 1;
    n = 1;
  } else {
    if (a4 != 0 || ((*(u8 *)(obj + 0x1fc) & 0x80) && g_unk00960528 != -1 &&
                    hold == g_unk00960528 && *(u8 *)(obj + 0x9d9) != -1)) {
      char *held = *(char **)(obj + 0x9a8);
      if (held != 0 && (*(u8 *)(held + 0x1310) & 0x20)) {
        signed char s = *(
            signed char *)(*(char **)(*(char **)(held + 0x54) + 0x24) + 0x214);
        if (s != -1 && (*(i32 **)(held + 0x50))[s + 5] != 0) {
          vals[0] = 0.125f;
          ptrs[0] = held + s * 64 + 0xbc8;
          flags[0] = 3;
          n = 1;
        }
      }
      list2[1] = held;
      count2 = 2;
    }
  }
  if ((*(u8 *)(obj + 0x1fc) & 0x80) &&
      *(u16 *)(obj + 0x15b0) == g_unk0093648c && g_unk00aca588 != 0) {
    if (*(u8 **)(obj + 0x114c) != 0 && (*(u8 **)(obj + 0x114c))[0] != 0 &&
        *(f32 *)(*(u8 **)(obj + 0x114c) + 8) >= 0.4f) {
      for (i32 k = 0; k < (*(u8 **)(obj + 0x114c))[0]; k++) {
        if (n < 8) {
          ptrs[n] = *(u8 **)(obj + 0x114c) + (n * 3 + 15) * 4;
          vals[n] = 0.0f;
          flags[n] = 2;
          kind[n] = 1;
          n++;
        }
      }
    }
  }
  if (*(i32 *)(obj + 0x1164) != 0 && *(void **)(obj + 0x1160) != 0)
    list2[count2++] = *(void **)(obj + 0x1160);
  n += FUN_00675ab0((Unk675ab0Obj *)obj, ptrs + n, flags + n, vals + n, 8 - n);
  if (n <= 0)
    return 0;
  for (i32 i = 0; i < n; i++) {
    if ((f32)kind[i] <= 0.0f)
      kind[i] = 3;
    char *p = (char *)ptrs[i];
    if (p == 0)
      continue;
    i32 mode = 1;
    if (*(u16 *)(obj + 0x15bc) != 0xffff) {
      signed char s =
          *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x222);
      if (s != -1 && (*(i32 **)(obj + 0x50))[s + 5] != 0)
        mode = 0x21;
    }
    PushAway((NUVEC *)p, vals[i], 0, 0, 0, (i32)list2, count2, 2.0f, mode);
    if (flags[i] == 0)
      continue;
    if (!(*(u8 *)(obj + 0x1fc) & 0x80) && !(*(u32 *)(obj + 0x1414) & 0x400) &&
        !(*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x14c) &
          0x1000)) {
      if (*(i32 *)(obj + 0x1164) != 2 || *(i32 *)(obj + 0x1160) == 0)
        continue;
    }
    bool flat;
    if (flags[i] == 1) {
      v = *(NUVEC *)(obj + 0x80);
      if (*(f32 *)(obj + 0x21c) != 2000000.0) {
        f32 half = vals[i] * 0.5;
        if (*(f32 *)(obj + 0x21c) > ((NUVEC *)p)->y - half)
          continue;
      }
      flat = false;
    } else {
      v.x = *(f32 *)(obj + 0x80);
      v.y = flags[i] == 4 ? ((NUVEC *)p)->y : *(f32 *)(obj + 0x84);
      flat = true;
      v.z = *(f32 *)(obj + 0x88);
    }
    NuVecSub(&d, (NUVEC *)p, &v);
    if (flat)
      d.y = 0.0f;
    NuVecNorm(&nrm, &d);
    NuVecScale(&nrm, &nrm, vals[i]);
    NuVecAdd(&d, &d, &nrm);
    u16 plat = *(u16 *)(obj + 0x15bc);
    if (plat != 0xffff)
      PlatOnOff((i16)plat, 0);
    if (NewRayCastScaleYMask(&v, &d, 0.0f, 1.0f, 0, g_unk009623b4 | 0x1f)) {
      NuVecAdd(&hit, &v, &d);
      t = (f32)kind[i];
      if (a3 != 0) {
        if (ClimbType_Allowed(obj, NewRayCastGetImpactTerrainType()) != 0)
          continue;
        t = Obj_GetAnimSpeed((Obj0065cc10 *)obj) /
            *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0) * 1.25;
      }
      char *who = obj;
      if (*(i32 *)(obj + 0x1164) == 2 && *(char **)(obj + 0x1160) != 0)
        who = *(char **)(obj + 0x1160);
      PushAway(&hit, 10.0f, 0, 0, (i32)who, 0, 0, t, 0x41);
    }
    plat = *(u16 *)(obj + 0x15bc);
    if (plat != 0xffff)
      PlatOnOff((i16)plat, 1);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00676300
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00676320
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006763c0
static f32 NuCosApprox(i32 angle);

void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005797f0
void PlaySfxById(i32 sfx_id, nuvec_s *position) {
  PlaySfxByIdEx(sfx_id, position, 1.0f, 1.0f);
}

// PlaySfxByIdEx with pitch 1 (Mac PlaySfxByIdAndSetVolume)
// FUNCTION: LEGOBATMAN 0x00579810
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume) {
  PlaySfxByIdEx(sfx_id, position, volume, 1.0f);
}

// PlaySfxByIdEx with volume 1 (Mac PlaySfxByIdAndSetPitch)
// FUNCTION: LEGOBATMAN 0x00579840
void PlaySfxByIdAndSetPitch(i32 sfx_id, nuvec_s *position, f32 pitch) {
  PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
}

// FUNCTION: LEGOBATMAN 0x00579870
void PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, nuvec_s *position, f32 volume,
                                     f32 pitch) {
  PlaySfxByIdEx(sfx_id, position, volume, pitch);
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005798a0
void PlaySfx(char *name, struct nuvec_s *position) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxById(sfx_id, position);
  }
}

// FUNCTION: LEGOBATMAN 0x00675430
void LoadSpecialSfxFile(WORLDINFO *world) {
  char path[256];
  sprintf(path, "%s.sfx", world->config_file);
  if (NuFileExists(path)) {
    SpecialSfxLoad(path, world);
  }
}

NUFPAR *NuFParCreate(char *file);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 CharIDFromName(char *name);
i32 ActionFromName(char *name);

typedef struct CHARPIVOT_s {
  i16 action;       // 0x00
  i16 locator;      // 0x02
  f32 start_frame;  // 0x04
  f32 end_frame;    // 0x08
  i16 character_id; // 0x0c
  u16 pad;
} CHARPIVOT;

// GLOBAL: LEGOBATMAN 0x00ad2a54
static CHARPIVOT *CharPivot;

#include "anim_unk.h"

void FUN_00631040(char *obj, i32 mode, f32 *out);

struct Unk6757a0Ctx {
  char pad0[0xa8];
  f32 fa8;
  char padac[4];
  f32 fb0;
  char padb4[0x13c - 0xb4];
  u32 flags;
  char pad140[0x20c - 0x140];
  signed char loc0;
  signed char loc1;
  char pad20e[0x230 - 0x20e];
  u8 state;
};
struct Unk6757a0Data {
  char pad0[0x24];
  Unk6757a0Ctx *ctx;
};
// FUNCTION: LEGOBATMAN 0x006757a0
void FUN_006757a0(char *obj, NUVEC *out) {
  NUVEC a;
  NUVEC b;
  f32 bb[12];
  i32 s;
  f32 t;
  i32 k;
  if (*(u16 *)(obj + 0x246) == *(u16 *)(obj + 0x15aa)) {
    return;
  }
  s = 0;
  if (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->state != 0 &&
      (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->flags & 0x200000) != 0) {
    FUN_00631040(obj, 0, bb);
    b.x = (bb[0] + bb[3]) * 0.5;
    s = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->state;
    b.z = (bb[2] + bb[5]) * 0.5;
    a.x = (bb[6] + bb[9]) * 0.5;
    a.z = (bb[8] + bb[11]) * 0.5;
  } else {
    k = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->loc0;
    if (k != -1) {
      if (*(i32 *)(*(char **)(obj + 0x50) + 0x14 + k * 4) == 0) {
        return;
      }
      if ((obj[0x1310] & 0x20) == 0) {
        return;
      }
      a.x = *(f32 *)(obj + k * 0x40 + 0xbc8);
      s = 2;
      a.z = *(f32 *)(obj + k * 0x40 + 0xbd0);
      b = a;
      k = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->loc1;
      if (k != -1 && *(i32 *)(*(char **)(obj + 0x50) + 0x14 + k * 4) != 0) {
        b.x = *(f32 *)(obj + k * 0x40 + 0xbc8);
        s = 4;
        b.z = *(f32 *)(obj + k * 0x40 + 0xbd0);
      }
    }
  }
  if (s != 0) {
    if (s == 1) {
      t = 0.5f;
    } else if (s == 2) {
      t = 0.0f;
    } else if (s == 3) {
      t = 1.0f;
    } else {
      t = (NuFsqrt(*(f32 *)(obj + 0x68) * *(f32 *)(obj + 0x68) +
                   *(f32 *)(obj + 0x70) * *(f32 *)(obj + 0x70)) -
           ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fa8) /
          (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fb0 -
           ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fa8);
      t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
      if (s == 5) {
        t = 1.0f - t;
      }
    }
    a.x = t * (b.x - a.x) + a.x;
    a.z = a.z + (b.z - a.z) * t;
    Unk_006756d0(obj, &a, out);
  }
  if (s == 0) {
    if (CharPivot != 0) {
      CHARPIVOT *e = CharPivot;
      if (e->character_id != -1) {
        for (;;) {
          if (*(i16 *)(obj + 0x15b0) == e->character_id) {
            if (e->action == -1) {
              break;
            }
            f32 *f = AnimPlaying((ANIMPACKET_s *)(obj + 8), e->action, 1, 1);
            if (f != 0 && *f >= e->start_frame && *f <= e->end_frame) {
              break;
            }
          }
          e++;
          if (e->character_id == -1) {
            return;
          }
        }
        if (e->locator == -1) {
          u16 v = *(u16 *)(obj + 0x15aa);
          *(u16 *)(obj + 0x246) = v;
          *(u16 *)(obj + 0x5a) = v;
          *(u16 *)(obj + 0x58) = v;
          return;
        }
        if (*(i32 *)(*(char **)(obj + 0x50) + 0x14 + e->locator * 4) != 0 &&
            (obj[0x1310] & 0x20) != 0) {
          Unk_006756d0(obj, (NUVEC *)(obj + e->locator * 0x40 + 0xbc8), out);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006754c0
void CharPivot_Init(char *file, VARIPTR *buf) {
  i32 count = 0;
  CharPivot = 0;
  if (file == 0)
    return;
  NUFPAR *parser = NuFParCreate(file);
  if (parser == 0)
    return;
  buf->addr = (buf->addr + 3) & ~3;
  CharPivot = (CHARPIVOT *)buf->addr;
  while (NuFParGetLine(parser)) {
    CharPivot[count].start_frame = 0.0f;
    CharPivot[count].end_frame = 0.0f;
    CharPivot[count].character_id = -1;
    CharPivot[count].action = -1;
    CharPivot[count].locator = -1;
    while (NuFParGetWord(parser)) {
      if (NuStrICmp(parser->word_buf, "character") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].character_id = CharIDFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "action") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].action = ActionFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "locator") == 0) {
        i32 locator = NuFParGetInt(parser);
        if (locator >= 0 && locator < 20)
          CharPivot[count].locator = locator;
      } else if (NuStrICmp(parser->word_buf, "start_frame") == 0) {
        CharPivot[count].start_frame = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "end_frame") == 0) {
        CharPivot[count].end_frame = NuFParGetFloat(parser);
      }
    }
    if (CharPivot[count].character_id != -1 && CharPivot[count].action != -1)
      count++;
  }
  NuFParDestroy(parser);
  if (count > 0) {
    CharPivot[count].character_id = -1;
    buf->addr += (count + 1) * sizeof(CHARPIVOT);
  } else {
    CharPivot = 0;
  }
}

#include "../nu2api/nu3d/nuhspecial.h"

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index);

// Slot order from the PC vtable at 0x0085d75c (src/batman/worldmap_unk.cpp).
class InteractiveDisplay {
public:
  virtual void InitializePerm(char *name, variptr_u *buffer,
                              variptr_u *buffer_end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);   // 1
  virtual void ActivateLevel(WORLDINFO_s *world);     // 2
  virtual void DumpLevel(WORLDINFO_s *world);         // 3
  virtual i32 GetDoesLevelLoadRender() const;         // 4
  virtual const char *GetClassNameA() const;          // 5
  virtual i32 GetUsesStrobePattern() const;           // 6
  virtual i32 GetUsesWhiteNoise() const;              // 7
  virtual i32 GetUsesInterlacePattern() const;        // 8
  virtual i32 GetUsesOverlayTexture() const;          // 9
  virtual void Update(f32 dt);                        // 10
  virtual void Render();                              // 11
  virtual i32 ShouldUpdate() const;                   // 12
  virtual i32 IsVisible() const;                      // 13
  virtual i32 RenderWhenPaused() const;               // 14
  virtual i32 IsCameraTarget() const;                 // 15
  virtual i32 IsInteractiveMode() const;              // 16

  u8 pad4[0x10 - 4];
  char level_name[0x224 - 0x10]; // 0x10
  u8 pad224[0x340 - 0x224];
  i32 i340; // 0x340
  u8 pad344[4];
  i32 i348; // 0x348
  f32 f34c; // 0x34c
  f32 f350; // 0x350
  u8 pad354[0x8b0 - 0x354];
  i32 i8b0; // 0x8b0
  u8 pad8b4[0x8bc - 0x8b4];
  f32 f8bc; // 0x8bc
  f32 f8c0; // 0x8c0
  u8 pad8c4[0x8f4 - 0x8c4];
  f32 f8f4; // 0x8f4
  u8 pad8f8[0x930 - 0x8f8];
  f32 f930; // 0x930
  f32 f934; // 0x934
  f32 f938; // 0x938
  u8 pad93c[0x958 - 0x93c];
};

class WorldMapBase : public InteractiveDisplay {
public:
  virtual f32 Slot17();                     // 17
  virtual void InitializeItems(char *name); // 18
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  // 22: name of the i-th pointer special
  virtual char *GetPointerSpecialName(WORLDINFO_s *world, int pointer) const;
  void InitializeLevel(WORLDINFO_s *world);
  void InitializePerm(char *name, variptr_u *buffer, variptr_u *buffer_end);

  nugscn_s *pointer_scene; // 0x958
  void *pointer_mtls[3];   // 0x95c
  void *p968[3];           // 0x968
  void *material;          // 0x974
};

class DynamicMaterialManager {
public:
  void *GetMaterial(char const *a, char const *b, int c);
};

// GLOBAL: LEGOBATMAN 0x00ad2af8
extern DynamicMaterialManager g_dynamicMaterialManager;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00968c74
extern f32 g_unk00968c74;

struct PUZZLE_s {
  u8 pad0[8];
  nuhspecial_s pieces[9]; // 0x08
};

// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x00ad2a58
extern nuhspecial_s g_puzzleTarget;
// GLOBAL: LEGOBATMAN 0x00ad2a64
extern nuhspecial_s g_puzzleGlow;

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

// FUNCTION: LEGOBATMAN 0x006763f0
void Puzzle_PreLoad(void *world_ptr, void *unused) {
  char name[0x20];
  WORLDINFO *world = (WORLDINFO *)world_ptr;
  if (world != NULL && world->puzzle != NULL) {
    i32 i = 0;
    nuhspecial_s *piece = world->puzzle->pieces;
    for (; i < 9; i++, piece++) {
      sprintf(name, "Ac_%d", i + 1);
      if (NuSpecialFind(world->scn140, piece, name, 1))
        NuSpecialSetVisibility(piece, 0);
    }
    if (!NuSpecialExistsFn(&g_puzzleTarget))
      NuSpecialFind(things_scene, &g_puzzleTarget, "Ac_Target", 0);
    if (!NuSpecialExistsFn(&g_puzzleGlow))
      NuSpecialFind(things_scene, &g_puzzleGlow, "Ac_Glow", 0);
  }
}

extern f32 g_unk00968a6c;

struct Unk6764f0Obj {
  char pad0[0x50];
  f32 f50;
  u16 f54;
  char pad56[0xc];
  u8 b62[9];
};

// FUNCTION: LEGOBATMAN 0x006764d0
void Unk_006764d0(void *unused, Unk6764f0Obj *o) {
  if (o != NULL) {
    for (i32 i = 0; i < 9; i++)
      o->b62[i] = (u8)i;
  }
}

// FUNCTION: LEGOBATMAN 0x006764f0
void Unk_006764f0(void *unused, Unk6764f0Obj *o) {
  if (o != NULL) {
    for (i32 i = 0; i < 9; i++) {
      o->b62[i] = (u8)i;
    }
  }
  o->f50 = g_unk00968a6c;
  o->f54 |= 4;
}

struct Unk676750Obj {
  char pad0[0x62];
  signed char b62[9];
  char pad6b[0x8a - 0x6b];
  signed char f8a;
  i32 Check();
};

struct Unk676520Obj {
  u8 pad0[0x62];
  u8 grid[9]; // 0x62
  u8 pad6b[0x8a - 0x6b];
  u8 b8a;
  u8 pad8b;
  u8 b8c;
  u8 b8d;
  u8 b8e;
  u8 b8f;
  u8 pad90;
  u8 b91;
};

// FUNCTION: LEGOBATMAN 0x00676520
static void Unk_FindGridEight(Unk676520Obj *o) {
  if (o != NULL) {
    int row, col, idx = 0;
    for (row = 0; row < 3; row++) {
      for (col = 0; col < 3; col++) {
        if (o->grid[idx] == 8) {
          o->b8a = idx;
          o->b8d = row;
          o->b8f = row;
          o->b8c = col;
          o->b8e = col;
          o->b91 = 0xff;
          return;
        }
        idx++;
      }
    }
  }
}

// Keeps Unk_FindGridEight alive and static until its caller (0x006789c0) is in
// this file.
void Unk_InlineUser_00676520(Unk676520Obj *o) { Unk_FindGridEight(o); }

struct PuzzleItemView0094 {
  char pad0[0x10];
  nuvec_s pos10;
  char pad1c[0x34 - 0x1c];
  nuvec_s pos34;
  char pad40[0x54 - 0x40];
  u16 flags54;
  char pad56[0x94 - 0x56];
};
struct PuzzleSysView0094 {
  PuzzleItemView0094 *items;
  i32 count;
};
struct PuzzleWorldInfoView {
  char pad0[0x52fc];
  PuzzleSysView0094 *puzzle;
};
struct PuzzleWorldView {
  char pad0[0x52fc];
  PuzzleSysView0094 *puzzle;
};
struct PuzzleObjView {
  char pad0[0x19c];
  nuvec_s pos19c;
};
extern PuzzleWorldView *WORLD;
WORLDINFO *WorldInfo_CurrentlyActive(void);
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;

// FUNCTION: LEGOBATMAN 0x00676580
PuzzleItemView0094 *FUN_00676580(PuzzleWorldInfoView *info, nuvec_s *pos,
                                 f32 *dist_out, nuvec_s *pos_out) {
  f32 best = g_unk00851344;
  PuzzleItemView0094 *found = 0;
  if (info->puzzle == 0 || info->puzzle->items == 0) {
    return 0;
  }
  PuzzleItemView0094 *item = info->puzzle->items;
  for (i32 i = 0; i < info->puzzle->count; i++, item++) {
    f32 d = NuVecDistSqr(pos, &item->pos10, 0);
    if (d < best) {
      best = d;
      found = item;
    }
  }
  if (dist_out != 0) {
    *dist_out = best;
  }
  if (pos_out != 0 && found != 0) {
    NuVecDistSqr(pos, &found->pos10, 0);
    *pos_out = found->pos10;
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x00676650
static PuzzleItemView0094 *FUN_00676650(char *obj) {
  PuzzleWorldInfoView *info =
      (PuzzleWorldInfoView *)WorldInfo_CurrentlyActive();
  if (info == 0 || info->puzzle == 0 || info->puzzle->items == 0) {
    return 0;
  }
  PuzzleItemView0094 *it = info->puzzle->items;
  if (it == 0) {
    return 0;
  }
  f32 best = *(f32 *)(obj + 0xac) * 2.5;
  i32 i;
  i32 found = -1;
  best = best * best;
  for (i = 0; i < WORLD->puzzle->count; i++) {
    if (!(it->flags54 & 4) && (it->flags54 & 1) && (it->flags54 & 2)) {
      f32 d = NuVecXZDistSqr(&((PuzzleObjView *)obj)->pos19c, &it->pos34, 0);
      if (d < best) {
        best = d;
        found = i;
      }
    }
    it++;
  }
  if (found != -1) {
    return &WORLD->puzzle->items[found];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00676740
static void Unk_00676740(PuzzleItemView0094 *item) { item->flags54 |= 4; }

// Keeps Unk_00676740 alive until its callers are in this file.
void Unk_InlineUser_00676740(PuzzleItemView0094 *item) { Unk_00676740(item); }

// FUNCTION: LEGOBATMAN 0x00676750
i32 Unk676750Obj::Check() {
  if (this == 0) {
    return 0;
  }
  for (i32 i = 0; i < 9; i++) {
    if (i != f8a && b62[i] != i) {
      return 0;
    }
  }
  return 1;
}

struct Unk676780Obj {
  char pad0[0x50];
  f32 f50;
  char pad54[0x62 - 0x54];
  signed char grid[9]; // 0x62
  char pad6b[0x8a - 0x6b];
  signed char f8a;
  signed char f8b;
  signed char f8c;
  signed char f8d;
  signed char f8e;
  signed char f8f;
  signed char f90;
  signed char f91;
};

extern i32 g_unk00968a7c; // declared with its GLOBAL note further down

// Moves the cursor of the sliding puzzle one step (dir 0..3) and swaps the
// piece under it with the picked one. The original takes obj in eax, dir in
// esi (/GL register convention); the same-file caller is Unk_PuzzleShuffle.
// FUNCTION: LEGOBATMAN 0x00676780
static void Unk_PuzzleStep(Unk676780Obj *o, i32 dir) {
  if (o == NULL) {
    return;
  }
  signed char oldc = o->f8c;
  signed char oldb = o->f8d;
  if (g_unk00968a7c != 0) {
    if (dir == 0) {
      o->f8c = o->f8c - 1 > 0 ? o->f8c - 1 : 0;
      goto moved;
    }
    if (dir == 1) {
      o->f8c = o->f8c + 1 < 2 ? o->f8c + 1 : 2;
      goto moved;
    }
    if (dir == 2) {
      o->f8d = o->f8d - 1 > 0 ? o->f8d - 1 : 0;
      goto moved;
    }
    if (dir == 3) {
      o->f8d = o->f8d + 1 < 2 ? o->f8d + 1 : 2;
      goto moved;
    }
    return;
  } else {
    if (dir == 0) {
      o->f8c = o->f8c + 1 < 2 ? o->f8c + 1 : 2;
    } else if (dir == 1) {
      o->f8c = o->f8c - 1 > 0 ? o->f8c - 1 : 0;
    } else if (dir == 2) {
      o->f8d = o->f8d + 1 < 2 ? o->f8d + 1 : 2;
    } else if (dir == 3) {
      o->f8d = o->f8d - 1 > 0 ? o->f8d - 1 : 0;
    } else {
      return;
    }
  }
moved:
  if (o->f8c == oldc && o->f8d == oldb) {
    return;
  }
  o->f8e = oldc;
  i32 idx = o->f8d * 3 + o->f8c;
  o->f8f = oldb;
  o->f91 = o->grid[idx];
  o->f90 = o->f8a;
  o->f8b = idx;
  o->grid[o->f8b] = o->grid[o->f8a];
  o->grid[o->f90] = o->f91;
  o->f91 = -1;
  o->f50 = 0.0f;
}

struct Unk678170Target {
  char pad0[0x34];
  f32 f34;
  char pad38[4];
  f32 f3c;
};
struct Unk678170Obj {
  char pad0[0x5c];
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x9bc - 0x68];
  Unk678170Target *target;
  char pad9c0[0x1440 - 0x9c0];
  f32 f1440;
  char pad1444[4];
  f32 f1448;
};

struct Unk6768e0Obj {
  u8 pad0[0x62];
  u8 dst[9];
  u8 src[4][9];
};

// FUNCTION: LEGOBATMAN 0x006768e0
static void Unk_CopySlot(Unk6768e0Obj *o, u32 slot) {
  if (o != NULL && slot <= 3) {
    o->dst[0] = o->src[slot][0];
    o->dst[1] = o->src[slot][1];
    o->dst[2] = o->src[slot][2];
    o->dst[3] = o->src[slot][3];
    o->dst[4] = o->src[slot][4];
    o->dst[5] = o->src[slot][5];
    o->dst[6] = o->src[slot][6];
    o->dst[7] = o->src[slot][7];
    o->dst[8] = o->src[slot][8];
  }
}

// The reverse of Unk_CopySlot: stores the 9 bytes at +0x62 into slot `slot`.
// FUNCTION: LEGOBATMAN 0x00676940
static void Unk_StoreSlot(Unk6768e0Obj *o, u32 slot) {
  if (o != NULL && slot <= 3) {
    o->src[slot][0] = o->dst[0];
    o->src[slot][1] = o->dst[1];
    o->src[slot][2] = o->dst[2];
    o->src[slot][3] = o->dst[3];
    o->src[slot][4] = o->dst[4];
    o->src[slot][5] = o->dst[5];
    o->src[slot][6] = o->dst[6];
    o->src[slot][7] = o->dst[7];
    o->src[slot][8] = o->dst[8];
  }
}

int qrand(void);

// Random walk of the puzzle cursor: `count` steps, saving the first three
// layouts after the cursor has moved.
// FUNCTION: LEGOBATMAN 0x006769a0
static void Unk_PuzzleShuffle(Unk676780Obj *o, i32 count) {
  Unk676780Obj *p = o;
  i32 saved = 0;
  i32 i;
  if (count > 0 && p != NULL) {
    for (i = 0; i < count; i++) {
      Unk_PuzzleStep(p, qrand() / 21846);
      if (saved < 3 && i > 0) {
        Unk_StoreSlot((Unk6768e0Obj *)p, saved);
        saved++;
      }
    }
  }
}

#define SF_AT(p, o, T) (*(T *)((char *)(p) + (o)))

struct GAMECAMERA_s;
struct GameObject_s;
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct Unk0062bf50;
struct Unk0062c450Obj;
struct Unk0062c450Target;
struct Unk5f10f0View;
bool IsUnk0062bf50Clear(Unk0062bf50 *p);
Unk0062c450Target *FUN_0062c450(Unk0062c450Obj *o);
__int64 GetUnk5f10f0(Unk5f10f0View *p);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
void Hint_SetComplete(i32 id);
i32 ObjLandReady(char *obj);
void FUN_0062c880(char *obj, i32 item, i32 flag);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern GAMECAMERA_s *GameCam;
extern nuvec_s v000;
struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(NUVEC *position, f32 radius);
f32 NuVecMagXZ(nuvec_s *v0);

// GLOBAL: LEGOBATMAN 0x00960564
extern i32 g_unk00960564;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x00968a70
extern f32 g_unk00968a70;
// GLOBAL: LEGOBATMAN 0x00968a74
extern f32 g_unk00968a74;
// GLOBAL: LEGOBATMAN 0x00960e20
extern i32 g_unk00960e20;
// GLOBAL: LEGOBATMAN 0x00960e24
extern i32 g_unk00960e24;
// GLOBAL: LEGOBATMAN 0x00960e28
extern i32 g_unk00960e28;
// GLOBAL: LEGOBATMAN 0x00961ac8
extern i16 g_unk00961ac8;
// GLOBAL: LEGOBATMAN 0x00ad2a70
extern u8 g_unk00ad2a70;

// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;
// GLOBAL: LEGOBATMAN 0x00968a78
extern f32 g_unk00968a78;
// GLOBAL: LEGOBATMAN 0x00968a7c
extern i32 g_unk00968a7c;

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s g_unkab056c;

// Steps the puzzle `obj` is using (its part at +0x9bc): moves the cursor with
// the pad, then slides the picked piece / plays the solve animation.
// STUB: LEGOBATMAN 0x00676a00
static void FUN_00676a00(char *obj, char *part) {
  nuvec_s delta = g_unkab056c;
  char *pad;
  i32 left, right, up, down;
  u32 flags;
  if (obj == NULL || part == NULL) {
    return;
  }
  if (SF_AT(part, 0x54, u8) & 1) {
    NuVecSub((NUVEC *)&delta, (NUVEC *)(part + 0x34), (NUVEC *)(part + 0x10));
    AIAntinodeCreateSingleFrame((NUVEC *)(part + 0x10), NuVecMagXZ(&delta));
  }
  pad = SF_AT(obj, 0x112c, char *);
  left = ((SF_AT(pad, 0x10, u32) & g_unk0095f748) ||
          (SF_AT(pad, 8, u32) & g_unk0095f748))
             ? 1
             : 0;
  right = ((SF_AT(pad, 0x10, u32) & g_unk0095f74c) ||
           (SF_AT(pad, 8, u32) & g_unk0095f74c))
              ? 1
              : 0;
  if (left && right) {
    left = 0;
    right = 0;
  }
  up = ((SF_AT(pad, 0x10, u32) & g_unk0095f740) ||
        (SF_AT(pad, 8, u32) & g_unk0095f740))
           ? 1
           : 0;
  down = ((SF_AT(pad, 0x10, u32) & g_unk0095f744) ||
          (SF_AT(pad, 8, u32) & g_unk0095f744))
             ? 1
             : 0;
  if (up && down) {
    up = 0;
    down = 0;
  }
  flags = SF_AT(part, 0x54, u16);
  switch ((flags >> 6) & 0xf) {
  case 0:
    if (SF_AT(part, 0x50, f32) <= 0.0f) {
      i8 ox = SF_AT(part, 0x8c, i8);
      i8 oy = SF_AT(part, 0x8d, i8);
      if (g_unk00968a7c != 0) {
        if (left) {
          SF_AT(part, 0x8c, i8) = (i8)(ox - 1 <= 0 ? 0 : ox - 1);
        } else if (right) {
          SF_AT(part, 0x8c, i8) = (i8)(ox + 1 < 2 ? ox + 1 : 2);
        } else if (up) {
          SF_AT(part, 0x8d, i8) = (i8)(oy - 1 <= 0 ? 0 : oy - 1);
        } else if (down) {
          SF_AT(part, 0x8d, i8) = (i8)(oy + 1 < 2 ? oy + 1 : 2);
        } else {
          return;
        }
      } else {
        if (left) {
          SF_AT(part, 0x8c, i8) = (i8)(ox + 1 < 2 ? ox + 1 : 2);
        } else if (right) {
          SF_AT(part, 0x8c, i8) = (i8)(ox - 1 <= 0 ? 0 : ox - 1);
        } else if (up) {
          SF_AT(part, 0x8d, i8) = (i8)(oy + 1 < 2 ? oy + 1 : 2);
        } else if (down) {
          SF_AT(part, 0x8d, i8) = (i8)(oy - 1 <= 0 ? 0 : oy - 1);
        } else {
          return;
        }
      }
      if (SF_AT(part, 0x8c, i8) == ox && SF_AT(part, 0x8d, i8) == oy) {
        return;
      }
      SF_AT(part, 0x50, f32) = g_unk00968a6c;
      SF_AT(part, 0x8e, i8) = ox;
      SF_AT(part, 0x8f, i8) = oy;
      SF_AT(part, 0x91, u8) = SF_AT(
          part, 0x62 + SF_AT(part, 0x8d, i8) * 3 + SF_AT(part, 0x8c, i8), u8);
      SF_AT(part, 0x90, u8) = SF_AT(part, 0x8a, u8);
      SF_AT(part, 0x8b, u8) =
          (u8)(SF_AT(part, 0x8d, i8) * 3 + SF_AT(part, 0x8c, i8));
    } else {
      f32 t = SF_AT(part, 0x50, f32) - FRAMETIME;
      SF_AT(part, 0x50, f32) = t;
      if (!(flags & 4)) {
        if (t <= 0.0f) {
          SF_AT(part, 0x62 + SF_AT(part, 0x90, i8), u8) = SF_AT(part, 0x91, u8);
          SF_AT(part, 0x8a, u8) = SF_AT(part, 0x8b, u8);
          SF_AT(part, 0x62 + SF_AT(part, 0x8b, i8), u8) = 0xff;
          SF_AT(part, 0x50, f32) = 0.0f;
          SF_AT(part, 0x91, u8) = 0xff;
          if (((Unk676750Obj *)part)->Check()) {
            SF_AT(part, 0x54, u16) |= 4;
            SF_AT(part, 0x50, f32) = g_unk00968a6c;
          }
        }
      } else {
        if (t <= 0.0f) {
          SF_AT(part, 0x50, f32) = 0.0f;
          SF_AT(part, 0x54, u16) = flags & 0xfffe;
        }
      }
    }
    break;
  case 1:
    switch ((flags >> 5) & 1) {
    case 1:
      if (SF_AT(part, 0x50, f32) > 0.0f) {
        f32 t = SF_AT(part, 0x50, f32) - FRAMETIME;
        SF_AT(part, 0x50, f32) = t;
        if (t <= g_unk00968a78 * 0.5) {
          u8 sel = SF_AT(part, 0x8b, u8);
          if (sel != 0xff) {
            u8 bit = (u8)(1 << sel);
            if (!(g_unk00ad2a70 & bit)) {
              g_unk00ad2a70 |= bit;
              GameAudio_PlaySfx(0xa2, (nuvec_s *)(part + 0x10), 0, 0);
            }
          }
        }
        if (SF_AT(part, 0x50, f32) <= 0.0f) {
          u8 sel = SF_AT(part, 0x8b, u8);
          if (sel == 0xff) {
            SF_AT(part, 0x50, f32) = g_unk00968a78;
            SF_AT(part, 0x8b, u8) = 0;
          } else {
            sel++;
            SF_AT(part, 0x8b, u8) = sel;
            if (sel == ((SF_AT(part, 0x54, u16) >> 10) & 0xf)) {
              SF_AT(part, 0x54, u16) =
                  (SF_AT(part, 0x54, u16) & 0x3fdf) | 0x4000;
              SF_AT(part, 0x8b, u8) = 0;
              SF_AT(part, 0x50, f32) = g_unk00968a70 * 0.5;
              SF_AT(part, 0x8c, u8) = 1;
              SF_AT(part, 0x8d, u8) = 1;
            } else {
              SF_AT(part, 0x50, f32) = g_unk00968a78;
            }
          }
        }
      } else {
        SF_AT(part, 0x54, u16) = flags & 0xffdf;
        SF_AT(part, 0x50, f32) = 0.0f;
        SF_AT(part, 0x8b, u8) = 0;
      }
      break;
    case 0:
      if (!(flags & 0x4000)) {
        if (left) {
          i32 ox = SF_AT(part, 0x8c, i8);
          SF_AT(part, 0x8c, i8) = (i8)(ox - 1 <= 0 ? 0 : ox - 1);
          if (ox != SF_AT(part, 0x8c, i8)) {
            GameAudio_PlaySfx(0xa6, (nuvec_s *)(part + 0x10), 0, 0);
          }
        } else if (right) {
          i32 ox = SF_AT(part, 0x8c, i8);
          SF_AT(part, 0x8c, i8) = (i8)(ox + 1 < 2 ? ox + 1 : 2);
          if (ox != SF_AT(part, 0x8c, i8)) {
            GameAudio_PlaySfx(0xa6, (nuvec_s *)(part + 0x10), 0, 0);
          }
        } else if (up) {
          i32 oy = SF_AT(part, 0x8d, i8);
          SF_AT(part, 0x8d, i8) = (i8)(oy - 1 <= 0 ? 0 : oy - 1);
          if (oy != SF_AT(part, 0x8d, i8)) {
            GameAudio_PlaySfx(0xa6, (nuvec_s *)(part + 0x10), 0, 0);
          }
        } else if (down) {
          i32 oy = SF_AT(part, 0x8d, i8);
          SF_AT(part, 0x8d, i8) = (i8)(oy + 1 < 2 ? oy + 1 : 2);
          if (oy != SF_AT(part, 0x8d, i8)) {
            GameAudio_PlaySfx(0xa6, (nuvec_s *)(part + 0x10), 0, 0);
          }
        }
      }
      if (SF_AT(part, 0x50, f32) > 0.0f) {
        SF_AT(part, 0x50, f32) -= FRAMETIME;
      }
      if (SF_AT(part, 0x50, f32) <= 0.0f) {
        u32 f = SF_AT(part, 0x54, u16);
        if (f & 0x4000) {
          f &= 0xbfff;
          SF_AT(part, 0x54, u16) = (u16)f;
        }
        f = SF_AT(part, 0x54, u16);
        if (f & 0x10) {
          SF_AT(part, 0x50, f32) = g_unk00968a70;
          SF_AT(part, 0x54, u16) = (u16)((f & 0xffef) | 0x20);
          SF_AT(part, 0x58, u16) = 0;
          SF_AT(part, 0x56, u16) = 0;
          SF_AT(part, 0x8b, u8) = 0xff;
          g_unk00ad2a70 = 0;
        } else if (f & 8) {
          i32 sel = SF_AT(part, 0x8b, i8);
          SF_AT(part, 0x50, f32) = g_unk00968a70;
          SF_AT(part, 0x54, u16) = (u16)((f & 0xfff7) | 0x8000);
          SF_AT(part, 0x58, u16) |= 1 << SF_AT(part, 0x86 + sel, i8);
        } else {
          SF_AT(part, 0x50, f32) = 0.0f;
        }
      }
      if (SF_AT(part, 0x50, f32) == 0.0f && (SF_AT(part, 0x54, u16) & 0x8000)) {
        SF_AT(part, 0x54, u16) = (SF_AT(part, 0x54, u16) & 0xfffe) | 4;
      }
      break;
    }
    break;
  }
}

struct Unk676fc0Part {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1c[0x34];
  f32 f50;       // 0x50
  u16 b0 : 1;    // 0x54
  u16 b1 : 1;    // 0x54 bit 1
  u16 b2 : 1;    // 0x54 bit 2
  u16 b3 : 1;    // 0x54 bit 3
  u16 b4 : 1;    // 0x54 bit 4
  u16 b5 : 1;    // 0x54 bit 5
  u16 state : 4; // 0x54 bits 6-9
  u16 count : 4; // 0x54 bits 10-13
  u16 b14 : 2;   // 0x54 bits 14-15
  u16 f56;       // 0x56
  u16 f58;       // 0x58
  char pad5a[0x2c];
  i8 cells[5]; // 0x86
  i8 step;     // 0x8b
  i8 x;        // 0x8c
  i8 y;        // 0x8d
};

// Sliding-puzzle player state machine: grabs the puzzle (the character that
// matches g_unk00960564 is the one currently at it), steps its pieces and
// lets go again.
// STUB: LEGOBATMAN 0x00676fc0
void FUN_00676fc0(char *obj, i32 hold) {
  nuvec_s vec = v000;
  WORLDINFO *world;
  u32 a;
  u32 b;
  u32 had;
  world = WorldInfo_CurrentlyActive();
  if (obj == NULL || world == NULL || g_unk00960564 == -1) {
    return;
  }
  b = SF_AT(SF_AT(obj, 0x112c, char *), 8, u32) & g_unk0095f72c;
  a = SF_AT(SF_AT(obj, 0x112c, char *), 8, u32) & g_unk0095f728;
  had = (SF_AT(obj, 0x1418, u32) >> 0x14) & 1;
  SF_AT(obj, 0x1418, u32) &= 0xffefffff;
  if (SF_AT(obj, 0x9db, i8) == g_unk00960564) {
    Unk676fc0Part *part;
    if ((PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) & 0x100000) !=
        0) {
      i32 slot;
      if (Unk_005f40d0((u8 *)obj, 0x100000, 0, 1, 0) == NULL) {
        SF_AT(obj, 0x9db, u8) = 0xff;
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
        return;
      }
      slot = SF_AT(obj, 0x9d0, i16);
      if (SF_AT(SF_AT(SF_AT(obj, 0x50, char *), 0xc, char *), slot * 4, i32) !=
              0 &&
          AnimPlaying((ANIMPACKET_s *)(obj + 8), slot, 1, 0) == NULL) {
        return;
      }
      SF_AT(obj, 0x98c, f32) += FRAMETIME;
      part = SF_AT(obj, 0x9bc, Unk676fc0Part *);
      if (part != NULL && (!part->b2 || part->b0) &&
          (SF_AT(SF_AT(obj, 0x112c, char *), 8, u32) & g_unk0095f734) == 0) {
        if (hold == 0 && b == 0 && a == 0) {
          FUN_00676a00(obj, (char *)part);
        } else {
          switch (part->state) {
          case 0:
            if (part->b5 < 3) {
              Unk_CopySlot((Unk6768e0Obj *)part, 2 - part->b5);
              SF_AT(obj, 0x9bc, Unk676fc0Part *)->b5 -= 1;
            } else {
              Unk_006764f0(world, (Unk6764f0Obj *)part);
            }
            break;
          case 1:
            if ((hold != 0 || a != 0 || b != 0) && part->f50 == 0.0f) {
              Unk676fc0Part *puzzle = SF_AT(obj, 0x9bc, Unk676fc0Part *);
              i32 cell = puzzle->y * 3 + puzzle->x;
              if (cell == puzzle->cells[puzzle->step]) {
                puzzle->f50 = g_unk00968a74;
                puzzle->f56 |= 1 << cell;
                if (puzzle->step == (i8)(puzzle->count - 1)) {
                  puzzle->b3 = 1;
                  GameAudio_PlaySfx(0xa5, &puzzle->pos, 0, 0);
                } else {
                  GameAudio_PlaySfx(0xa3, &puzzle->pos, 1, 0);
                  puzzle->step += 1;
                }
              } else {
                puzzle->b4 = 1;
                GameAudio_PlaySfx(0xa4, &puzzle->pos, 0, 0);
                puzzle->f50 = g_unk00968a70;
              }
            }
            break;
          }
        }
      } else {
        SF_AT(obj, 0x9ed, u8) |= 1;
        SF_AT(obj, 0x9db, u8) = 0xff;
        if (part != NULL) {
          part->b4 = 0;
          part->b5 = 1;
          part->f58 = 0;
          part->f56 = 0;
          part->step = -1;
          g_unk00ad2a70 = 0;
          part->f50 = g_unk00968a74;
        }
      }
      part = SF_AT(obj, 0x9bc, Unk676fc0Part *);
      if (part != NULL && part->b2) {
        Hint_SetComplete(g_unk00960e28);
      }
      if (SF_AT(obj, 0x9db, i8) == -1) {
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
      }
      return;
    }
    SF_AT(obj, 0x9db, u8) = 0xff;
    GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    return;
  }
  if (((i32 (*)(char *, i32))IsUnk0062bf50Clear)(obj, 0x1f) != 0) {
    PuzzleItemView0094 *item = FUN_00676650(obj);
    if (item != NULL) {
      FUN_0062c880(obj, (i32)item, 0x1f);
    }
  }
  if (SF_AT(obj, 0xb64, i32) != 0 && SF_AT(obj, 0xb82, u8) == 0x1f) {
    char *target = (char *)FUN_0062c450((Unk0062c450Obj *)obj);
    if (target != NULL) {
      SF_AT(obj, 0x1418, u32) |= 0x100000;
      if (had == 0) {
        Unk_005f40d0((u8 *)obj, 0x100000, 0, 1, 0);
      }
      if (hold != 0 && SF_AT(obj, 0x24d, u8) != 0 && ObjLandReady(obj) != 0 &&
          (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) &
           0x100000) != 0) {
        if ((GetUnk5f10f0((Unk5f10f0View *)obj) & 0x100000) == 0) {
          Unk_005f40d0((u8 *)obj, 0x100000, 0, 1, 1);
          return;
        }
        SF_AT(obj, 0x9db, u8) = (u8)g_unk00960564;
        SF_AT(obj, 0x9bc, char *) = target;
        SF_AT(obj, 0x9d0, i16) = g_unk00961ac8;
        SF_AT(obj, 0x98c, f32) = 0.0f;
        NuVecSub((NUVEC *)&vec, (NUVEC *)(target + 0x10),
                 (NUVEC *)(obj + 0x80));
        SF_AT(obj, 0x5a, u16) = (u16)NuAtan2D(vec.x, vec.z);
        Hint_SetComplete(g_unk00960e20);
        Hint_SetComplete(g_unk00960e24);
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
      } else {
        SF_AT(obj, 0x1310, u32) |= 0x100;
      }
    }
  }
}

struct PuzzleItem {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1c[0x34 - 0x1c];
  nuvec_s target; // 0x34
  char pad40[0x50 - 0x40];
  f32 timer;       // 0x50
  u16 active : 1;  // 0x54
  u16 visible : 1; // 0x54 bit 1
  u16 solved : 1;  // 0x54 bit 2
  u16 b3 : 1;      // 0x54 bit 3
  u16 failed : 1;  // 0x54 bit 4
  u16 showing : 1; // 0x54 bit 5
  u16 type : 4;    // 0x54 bits 6-9
  u16 length : 4;  // 0x54 bits 10-13
  u16 fade_in : 1; // 0x54 bit 14
  u16 finish : 1;  // 0x54 bit 15
  u16 pressed;     // 0x56, one bit per cell
  u16 lit;         // 0x58, one bit per cell
  u16 x_rotation;  // 0x5a
  u16 y_rotation;  // 0x5c
  u16 target_xrot; // 0x5e
  u16 target_zrot; // 0x60
  i8 grid[9];      // 0x62
  char pad6b[0x86 - 0x6b];
  i8 sequence[4];  // 0x86
  i8 empty_cell;   // 0x8a
  i8 step;         // 0x8b
  i8 column;       // 0x8c
  i8 row;          // 0x8d
  i8 old_column;   // 0x8e
  i8 old_row;      // 0x8f
  i8 old_cell;     // 0x90
  i8 moving_piece; // 0x91
  char pad92[2];
};
struct PuzzleSys {
  PuzzleItem *items;
  i32 count;
  nuhspecial_s pieces[9]; // 0x08
};

extern nuvec_s v001;
extern f32 g_unk00a96020;
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void FUN_00691da0(numtx_s *m, nuvec_s *s);
void NuMtxPreScaleU(numtx_s *m, f32 s);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
void NuRndrBoundingBox(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix,
                       u32 colour);
void SetLevelLights(void *set, f32 scale);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

// Draws the puzzles: type 1 is the "repeat the sequence" board (cells glow),
// the others are the sliding puzzle (the empty cell is outlined).
// FUNCTION: LEGOBATMAN 0x006774c0
void Puzzles_Draw(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO *world = (WORLDINFO *)world_ptr;
  nuvec_s min = v000;
  nuvec_s max = v000;
  nuvec_s pos = v000;
  nuvec_s piece_pos = v000;
  nuvec_s dest_pos = v000;
  nuvec_s offset = v000;
  nuvec_s scale = v001;
  PuzzleSys *sys = (PuzzleSys *)world->puzzle;
  PuzzleItem *item = sys->items;
  numtx_s mtx;
  numtx_s box_mtx;
  numtx_s glow_mtx;
  nuhspecial_s *special;
  f32 width;
  f32 height;
  f32 left;
  f32 drop;
  f32 size;
  f32 blend;
  f32 pulse;
  f32 alpha;
  i16 cell;
  i32 row;
  i32 column;
  i32 i;
  NuFmod(g_unk00a96020, 5.0f);
  for (i = 0; i < sys->count; i++, item++) {
    if (item->visible) {
      NuSpecialGetBounds(sys->pieces, &min, &max);
      width = max.x - min.x;
      height = max.y - min.y;
      pos = v000;
      left = 0.0f - width;
      pos.y += height;
      size = width * 6.56168f;
      switch (item->type) {
      default:
        cell = 0;
        offset.x = width;
        drop = -height;
        offset.y = drop;
        for (row = 0; row < 3; row++) {
          pos.x = left;
          for (column = 0; column < 3; column++) {
            special = &sys->pieces[item->grid[cell]];
            if (item->moving_piece != -1 &&
                item->grid[cell] == item->moving_piece) {
              piece_pos.x = (item->old_column - 1) * width;
              piece_pos.y = item->old_row * drop + height;
              blend = 1.0 -
                      (NuCosApprox(-(
                           i32)((1.0f - item->timer * (1.0f / g_unk00968a6c)) *
                                -32768.0)) +
                       1.0) *
                          0.5;
              NuVecSub(&piece_pos, &piece_pos, &pos);
              dest_pos = piece_pos;
              NuVecScale(&piece_pos, &piece_pos, blend);
              NuVecSub(&dest_pos, &dest_pos, &piece_pos);
              NuVecAdd(&piece_pos, &piece_pos, &pos);
              NuVecAdd(&dest_pos, &dest_pos, &pos);
            } else {
              dest_pos = pos;
              piece_pos = pos;
            }
            NuMtxSetRotationX(&mtx, item->x_rotation);
            NuMtxRotateY(&mtx, item->y_rotation);
            NuMtxTranslate(&mtx, &item->pos);
            if (item->moving_piece != -1) {
              if (item->grid[cell] == item->moving_piece) {
                if (!item->solved && item->active) {
                  box_mtx = mtx;
                  NuMtxPreTranslate(&box_mtx, &dest_pos);
                  NuRndrBoundingBox(&min, &max, &box_mtx, 0xff10cfcf);
                }
                box_mtx = mtx;
                NuMtxPreTranslate(&mtx, &piece_pos);
                NuSpecialDrawAt(special, &mtx);
              } else if (cell != item->empty_cell) {
                box_mtx = mtx;
                NuMtxPreTranslate(&mtx, &piece_pos);
                NuSpecialDrawAt(special, &mtx);
              }
            } else if (cell == item->empty_cell) {
              if (!item->solved && item->active) {
                box_mtx = mtx;
                NuMtxPreTranslate(&box_mtx, &dest_pos);
                NuRndrBoundingBox(&min, &max, &box_mtx, 0xff10cfcf);
              }
            } else {
              NuMtxPreTranslate(&mtx, &piece_pos);
              NuSpecialDrawAt(special, &mtx);
            }
            if (cell == 8) {
              special = &sys->pieces[8];
              NuMtxSetRotationX(&mtx, item->x_rotation);
              NuMtxRotateY(&mtx, item->y_rotation);
              NuMtxTranslate(&mtx, &item->pos);
              if (item->solved && item->active) {
                blend =
                    1.0 -
                    (NuCosApprox(-(i32)(item->timer * (1.0f / g_unk00968a6c) *
                                        -32768.0)) +
                     1.0) *
                        0.5;
                offset.z = (max.z - min.z) * blend + 0.0;
              } else if (item->solved && !item->active) {
                offset.z = 0.0f;
              } else {
                offset.z += (max.z - min.z) * 0.5;
              }
              NuMtxPreTranslate(&mtx, &offset);
              NuSpecialDrawAt(special, &mtx);
            }
            pos.x += width;
            cell++;
          }
          pos.y -= height;
        }
        break;
      case 1:
        cell = 0;
        for (row = 0; row < 3; row++) {
          pos.x = left;
          for (column = 0; column < 3; column++) {
            special = &sys->pieces[cell];
            NuMtxSetRotationX(&mtx, item->x_rotation);
            NuMtxRotateY(&mtx, item->y_rotation);
            NuMtxTranslate(&mtx, &item->pos);
            NuMtxPreTranslate(&mtx, &pos);
            alpha = 0.0f;
            if (item->showing) {
              if (item->step != -1 && cell == item->sequence[item->step]) {
                f32 magnitude;
                alpha = NuCosApprox(
                    -(i32)(item->timer * (1.0f / g_unk00968a78) * -32768.0));
                *(i32 *)&magnitude = *(i32 *)&alpha & 0x7fffffff; // NuFabs
                alpha = (1.0f - magnitude) * 0.75 + 0.0;
              }
            } else if (item->pressed & (1 << cell)) {
              if (item->failed) {
                if (item->timer > 0.0f) {
                  f32 magnitude;
                  alpha = NuCosApprox(
                      -(i32)(item->timer * (1.0f / g_unk00968a70) * -32768.0));
                  *(i32 *)&magnitude = *(i32 *)&alpha & 0x7fffffff; // NuFabs
                  alpha = 1.0f - (1.0f - magnitude);
                }
              } else if (item->lit & (1 << cell)) {
                if (item->finish) {
                  if (item->timer > 0.0f) {
                    alpha = (1.0 - (NuCosApprox(-(i32)(item->timer *
                                                       (1.0f / g_unk00968a70) *
                                                       -32768.0)) +
                                    1.0) *
                                       0.5) *
                                0.75 +
                            0.0;
                  }
                } else {
                  alpha += 0.75;
                }
              } else if (item->timer > 0.0f) {
                alpha =
                    (1.0 - (1.0 - (NuCosApprox(-(i32)(item->timer *
                                                      (1.0f / g_unk00968a74) *
                                                      -32768.0)) +
                                   1.0) *
                                      0.5)) *
                        0.75 +
                    0.0;
              } else {
                alpha += 0.75;
                item->lit |= 1 << cell;
              }
            } else if (item->failed) {
              if (item->timer > 0.0f) {
                f32 magnitude;
                alpha = NuCosApprox(
                    -(i32)(item->timer * (1.0f / g_unk00968a70) * -32768.0));
                *(i32 *)&magnitude = *(i32 *)&alpha & 0x7fffffff; // NuFabs
                alpha = 1.0f - (1.0f - magnitude);
              }
            }
            if (item->failed) {
              SetLevelLights(world->rtl_set, alpha);
            }
            NuSpecialDrawAt(special, &mtx);
            if (alpha != 0.0f) {
              scale.y = scale.x = scale.z = size;
              glow_mtx = mtx;
              FUN_00691da0(&glow_mtx, &scale);
              scale.x = scale.y = 0.0f;
              scale.z = -0.0005f;
              NuMtxPreTranslate(&glow_mtx, &scale);
              if (item->failed) {
                if ((item->pressed & (1 << cell)) &&
                    item->timer >= g_unk00968a70 * 0.5) {
                  alpha *= 0.75;
                  NuSpecialDrawAtAlpha(&g_puzzleGlow, &glow_mtx, alpha);
                }
              } else {
                NuSpecialDrawAtAlpha(&g_puzzleGlow, &glow_mtx, alpha);
              }
            }
            pos.x += width;
            cell++;
          }
          pos.y -= height;
        }
        SetLevelLights(world->rtl_set, 1.0f);
        if (item->active) {
          pos = v000;
          pos.x -= width;
          pos.y += height;
          pos.x += item->column * width;
          pos.y -= item->row * height;
          NuMtxSetRotationX(&mtx, item->x_rotation);
          NuMtxRotateY(&mtx, item->y_rotation);
          NuMtxTranslate(&mtx, &item->pos);
          NuMtxPreTranslate(&mtx, &pos);
          NuMtxPreScaleU(&mtx, size);
          if (item->finish) {
            if (item->timer > 0.0f) {
              pulse = 1.0 -
                      (NuCosApprox(-(i32)(item->timer * (1.0f / g_unk00968a70) *
                                          -32768.0)) +
                       1.0) *
                          0.5;
            } else {
              pulse = 0.0f;
            }
          } else if (item->showing && !item->fade_in) {
            pulse = 0.0f;
          } else if (item->fade_in) {
            pulse =
                1.0 -
                (NuCosApprox((i32)(item->timer * (1.0 / (g_unk00968a70 * 0.5)) *
                                       16384.0 +
                                   32768.0)) +
                 1.0);
          } else if (item->failed) {
            pulse = NuCosApprox(
                        (i32)(item->timer * (1.0f / g_unk00968a70) * 16384.0 +
                              32768.0)) +
                    1.0;
          } else {
            pulse = 1.0f;
          }
          if (NuSpecialExistsFn(&g_puzzleTarget)) {
            NuMtxPreScaleU(&mtx, pulse);
            NuSpecialDrawAt(&g_puzzleTarget, &mtx);
          }
        }
        break;
      }
      if (item->active && !item->solved) {
        FloorTarget_Draw(world, &item->target, item->target_xrot,
                         item->target_zrot, 1.0f, 1.0f, -1, -1);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00678170
i32 FUN_00678170(Unk678170Obj *o) {
  Unk678170Target *t = o->target;
  o->f1440 = (t->f34 - o->f5c) * 5.0;
  o->f1448 = (t->f3c - o->f64) * 5.0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00679ca0
void WorldMapBase::InitializePerm(char *name, variptr_u *buffer,
                                  variptr_u *buffer_end) {
  f8c0 = 1.0f;
  f8bc = 1.0f;
  f8f4 = 2.0f;
  f934 = 0.5f;
  f930 = 0.5f;
  f938 = 0.0f;
  i348 = 0;
  i8b0 = 0;
  InitializeItems(name);
  InteractiveDisplay::InitializePerm(name, buffer, buffer_end);
  material = g_dynamicMaterialManager.GetMaterial(NULL, NULL, 2);
  f34c = 0.005f;
  if (g_unk009c5a00)
    f350 = g_unk00968c74;
  else
    f350 = g_unk00968c74 * 0.5;
  pointer_scene = NULL;
  memset(pointer_mtls, 0, sizeof(pointer_mtls) + sizeof(p968));
  i340 = 1;
}

// FUNCTION: LEGOBATMAN 0x00678ef0
void WorldMapBase::InitializeLevel(WORLDINFO_s *world) {
  nuhspecial_s special;
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    pointer_scene = NULL;
    memset(pointer_mtls, 0, sizeof(pointer_mtls));
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    pointer_scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff/interactivedisplay/worldmap/map_pointers/map_pointers.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    for (i32 i = 0; i < 3; i++) {
      NuSpecialFind(pointer_scene, &special, GetPointerSpecialName(world, i),
                    0);
      if (NuSpecialExistsFn(&special))
        pointer_mtls[i] = NuSpecialGetMtl(&special, 0);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_sfx_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}

// Keeps Unk_PuzzleShuffle alive and static until its caller is in this
// file.
void Unk_InlineUser_006769a0(Unk676780Obj *o, i32 count) {
  Unk_PuzzleShuffle(o, count);
}
