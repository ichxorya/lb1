// gameapi/parts_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "gamelib/terrain_init.h"
#include <stddef.h>

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_types.h"
#include "gameapi_types.h"

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count);

#include "../nu2api/numath/numtx.h"

#include "../nu2api/numusic/debris_types.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct edpp_particle_s { // size 0x58
  NUVEC position;                // 0x00
  i32 effect_index;              // 0x0c
  i32 instance_id;               // 0x10
  i16 rotation_z;                // 0x14
  i16 rotation_y;                // 0x16
  i16 emitter_rotation_z;        // 0x18
  i16 emitter_rotation_y;        // 0x1a
  i16 emitter_rotation_x;        // 0x1c
  u8 unknown_01e[2];             // 0x1e
  f32 start_offset;              // 0x20
  char name[16];                 // 0x24
  i32 switch_type;               // 0x34
  i32 switch_id;                 // 0x38
  f32 switch_variable;           // 0x3c
  i16 reflection_rotation_z;     // 0x40
  i16 reflection_rotation_y;     // 0x42
  f32 reflection_offset;         // 0x44
  f32 reflection_bounce;         // 0x48
  i16 render_group;              // 0x4c
  u16 render_priority;           // 0x4e
  i8 dynamic_priority;           // 0x50
  i8 page;                       // 0x51
  i8 detail_levels;              // 0x52
  i8 facing_mode;                // 0x53
  i16 facing_rotation_x;         // 0x54
  i16 facing_rotation_y;         // 0x56
} EDPP_PARTICLE;

void DebrisSetRoomID(i32, struct NUGSCN_s *);

extern struct NUGSCN_s *EdppPageScenes[8];

void DebrisSetFacing(i32, u8, i16, i16);

void DebrisReflectionOrientation(i32, i16, i16, f32, f32);

void DebrisSetTrigger(i32, i32, i32, f32);

void DebrisStartOffsetEx(struct debris_key_s *, f32);

void DebrisEmitterOrientation(i32, i16, i16, i16);

void DebrisOrientation(i32, i16, i16);

extern struct debris_key_s *debkeydata;

void AddDebrisEffect(i32 *, i32, f32, f32, f32);

extern EDPP_PARTICLE edpp_ptls[512];

#include <string.h>

// TCS layout, from saga-pc gameapi/edtools/edanim_internal.h

void edanimSoundPlace(i32 sound_index, NUVEC *position);

extern i32 edanim_sound_type;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057dd20
void AddRotatedDebrisEffect(i32 *handle, i32 effect, f32 x, f32 y, f32 z,
                            i16 rotation_x, i16 rotation_y) {
  AddDebrisEffect(handle, effect, x, y, z);
  DebrisEmitterOrientation(*handle, rotation_x, rotation_y, 0);
}

struct Unk57faSlot {
  i32 id;
  char pad4[0x2d0 - 4];
  i8 owner;
  char pad2d1[3];
};
extern i32 g_unk009f7a10[8];
extern Unk57faSlot g_slots_009f7aa0[64];
extern i32 g_unk00a28cec;
extern i32 g_unk00a28ab8[8];
extern i32 g_unk00a0f8cc[8];

struct DebrisKeyView {
  char pad0[0x186];
  u16 previous_particle_count;
  char pad188[6];
  u16 particle_count;
  char pad190[0x1c8 - 0x190];
  DebrisKeyView *previous;
};
extern DebrisKeyView *g_unk00a28cc4;
void FUN_0057af60(DebrisKeyView *key);

struct DsKey {
  char pad0[0x40];
  NUMTX effect_orientation;
  char pad80[0x100 - 0x80];
  void *chunks[32];
  char pad180[2];
  u16 effect_index;
  char pad184[4];
  i16 chunk_count;
  char pad18a[6];
  NUVEC position;
  char pad19c[0x300 - 0x19c];
  f32 dirty;
  char pad304[0x330 - 0x304];
};
struct DsCtl {
  void *chunk;
  char pad4[0xc];
  DsCtl *next;
};
struct DsEff {
  char pad0[0x2f1];
  u8 group;
  char pad2f2[0x3d0 - 0x2f2];
  i16 keys[8];
};
struct DsChunk {
  void *chunk;
  char pad4[4];
  void *key;
  NUMTX effect_orientation;
  char pad4c[0x64 - 0x4c];
};
extern DsKey *g_unk00a28cc0;
extern DsEff **g_unk00a28cb8;
extern DsCtl *g_unk009f7890[2];
extern i32 g_unk00a0f7e0;
extern DsCtl **g_unk009eae88;
extern DsChunk *g_unk00a28b14;
extern i32 g_unk0095dec4;
extern i32 g_unk0095dec8;
void DebReAlloc(DsKey *key, i32 particle_count);
void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

// GLOBAL: LEGOBATMAN 0x008513fc
extern f32 g_unk008513fc;
extern f32 globaltime;
extern f32 panelglobaltime;
extern f32 debris_time_increment;
extern f32 debris_thinning_level;
extern i32 forced_debris_thinning;
f32 NuFmin(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite);

// from saga-pc gameapi/gameliball.cpp DebrisPopulateInstance
// FUNCTION: LEGOBATMAN 0x0057dd70
void FUN_0057dd70(i32 handle, f32 duration) {
  if (duration < 0.0f || handle == -1)
    return;
  DEBRISKEY *key = (DEBRISKEY *)g_unk00a28cc0 + handle;
  DEBRIS_INFO *effect = ((DEBRIS_INFO **)g_unk00a28cb8)[key->effect_index];
  if (effect->frequency == 0.0)
    return;
  if (duration == 0.0f)
    duration = effect->particle_lifetime;
  f32 end_time;
  f32 emission_time;
  if (effect->time_group == 4) {
    end_time = panelglobaltime + debris_time_increment;
    emission_time = panelglobaltime - duration;
  } else {
    end_time = globaltime + debris_time_increment;
    emission_time = globaltime - duration;
  }
  // Set only when chunks are (re)allocated, yet read below either way.
  f32 thin;
  if (key->previous_allocated_chunk_count == 0) {
    thin = forced_debris_thinning != 0
               ? debris_thinning_level
               : NuFmin(effect->thinning, debris_thinning_level);
    f32 frequency = (f32)effect->frequency;
    if (NuFdiv(frequency, thin) < g_unk008513fc)
      thin = NuFmax(1.0f, NuFdiv(frequency, g_unk008513fc));
    DebReAlloc((DsKey *)key, (i32)NuFdiv((f32)effect->max_particles, thin));
  }
  key->finite = 1;
  if (key->allocated_chunk_count <= 0)
    return;
  f32 interval = 1.0f / ((f32)effect->frequency / thin);
  key->emission_epoch = emission_time;
  f32 time = emission_time + interval;
  i32 count = 0;
  while (time < end_time && ++count < 1000) {
    DEBRISPARTICLE *particle = key->generator(key, effect, time);
    if (effect->process_spheres != 0 && particle != 0)
      DebrisProcessSpheres(particle, time, effect, key, 0);
    time = key->emission_epoch + interval;
  }
}

// FUNCTION: LEGOBATMAN 0x0057dfd0
void DebrisShift(NUMTX *transform) {
  i32 i;
  for (i = 0; i < g_unk00a28cb0; ++i) {
    DsKey *key = &g_unk00a28cc0[i];
    i32 slot;
    i32 found;
    i32 group;
    if (key->effect_index == 0) {
      continue;
    }
    found = 0;
    for (slot = 0; slot < 8; ++slot) {
      if (i == g_unk00a28cb8[(i16)key->effect_index]->keys[slot]) {
        found = 1;
        break;
      }
    }
    group = g_unk00a28cb8[(i16)key->effect_index]->group == 4;
    if (found) {
      if (key->chunk_count != 0) {
        i32 chunk;
        for (chunk = 0; chunk < key->chunk_count; ++chunk) {
          DsCtl *control;
          for (control = g_unk009f7890[group]; control != NULL;
               control = control->next) {
            if (control->chunk == key->chunks[chunk]) {
              DsCtl **pp = &g_unk009f7890[group];
              while (*pp != NULL) {
                if (*pp == control) {
                  *pp = control->next;
                  break;
                }
                pp = &(*pp)->next;
              }
              control->next = NULL;
              g_unk009eae88[--g_unk00a0f7e0] = control;
              break;
            }
          }
        }
        key->chunk_count = 0;
      }
      DebReAlloc(&g_unk00a28cc0[i], 0);
    } else {
      NuMtxMulR(&g_unk00a28cc0[i].effect_orientation, transform,
                &g_unk00a28cc0[i].effect_orientation);
      NuVecMtxTransform(&g_unk00a28cc0[i].position, &g_unk00a28cc0[i].position,
                        transform);
      g_unk00a28cc0[i].dirty = 0.0f;
    }
  }
  for (i = 0; i < g_unk0095dec4 + g_unk0095dec8; ++i) {
    if (g_unk00a28b14[i].chunk != NULL && g_unk00a28b14[i].key == NULL) {
      NuMtxMulR(&g_unk00a28b14[i].effect_orientation, transform,
                &g_unk00a28b14[i].effect_orientation);
      NuVecMtxTransform((NUVEC *)((char *)&g_unk00a28b14[i] + 0x4c),
                        (NUVEC *)((char *)&g_unk00a28b14[i] + 0x4c), transform);
    }
  }
}

struct DebEffectView {
  char pad0[0x2f2];
  u8 collision_flags;
};
struct DebKeyView2 {
  char pad0[0x182];
  i16 effect_index;
  u8 finite;
  char pad185[0x1c8 - 0x185];
  DebKeyView2 *previous;
  char pad1cc[0x32a - 0x1cc];
  i16 allocation_index;
};
extern DebKeyView2 *debris_keystack;
extern DebEffectView **debtab;
struct PtEff {
  char pad0[0x38];
  f32 clip_extent;
  f32 sound_range;
  f32 sound_range_override;
  char pad44[0x3e0 - 0x44];
  i32 sound_data[12];
};
extern u8 debris_object_switches[];
extern NUVEC *Unk_a28c9c_camera;

struct SOUNDINFO_00558580 {
  char pad0[4];
  i32 sfx_id : 15;
  char pad1[0x38];
};
extern char *g_soundInfo;
extern u16 g_sfxBits[];

// Stand-in for 0x00558580 (lives in nu2api/gamelib/crc_unk.c): keeps the
// caller's x87 stack live across the call.
static __declspec(noinline) void SetSfxBitOnByIndex(i32 index) {
  i32 sfx_id;
  i32 word;
  if (index >= 0 && g_soundInfo != 0) {
    sfx_id = ((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id;
    if ((u32)sfx_id <= 0x63f) {
      word = sfx_id / 16;
      if (word < 100) {
        g_sfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
      }
    }
  }
}
void PlaySfxByIdEx(i32 sfx, NUVEC *pos, f32 volume, f32 pitch);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

#include "../nu2api/numath/numtx_inline_unk.h"

struct DdChunk {            // size 0x64
  void *particle_chunk;     // 0x00
  struct DdEffect *effect;  // 0x04
  DEBRISKEY *key;           // 0x08
  NUMTX effect_orientation; // 0x0c
  NUVEC position;           // 0x4c
  char pad58[0x5c - 0x58];
  DdChunk *next; // 0x5c
  char pad60[4];
};
struct DdEffect {
  char name[16];
  u8 unused10;
  i8 unused11;
  u8 cutscene_only; // 0x12
  char pad13[0x2c - 0x13];
  u8 generator_type; // 0x2c
  char pad2d;
  i8 particle_type; // 0x2e
  char pad2f[0x38 - 0x2f];
  f32 clip_extent; // 0x38
  f32 sound_range; // 0x3c
  f32 pad40;
  f32 camera_cutoff_radius; // 0x44
  char pad48[0x140 - 0x48];
  f32 particle_parameter_a; // 0x140
  f32 particle_parameter_b; // 0x144
  char pad148[0x2a8 - 0x148];
  void *native_data;    // 0x2a8
  f32 last_render_time; // 0x2ac
  char pad2b0[0x2f3 - 0x2b0];
  u8 use_explicit_clip_box; // 0x2f3
  char pad2f4[0x2f8 - 0x2f4];
  NUVEC particle_box; // 0x2f8
  char pad304[0x3d0 - 0x304];
  i16 particle_keys[8]; // 0x3d0
  char pad3e0[0x412 - 0x3e0];
  u8 camera_facing; // 0x412
};
struct DdMaterial {
  char pad0[0x74];
  i16 texture_id;
};

extern i32 debris_suspended;
extern DdMaterial *DebMat[];
extern i16 debris_rt;
extern DdChunk *ParticleChunkRenderStack[];
extern i32 DebrisCutSceneMode;
extern i32 DebrisSuspendDrawObjectSwitch;
extern i32 freeDmaDebType;
extern i32 EDPP_MAX_DMADEBTYPES;
extern i32 *edbits_editor_enabled;
extern i32 edbits_editmode;
extern i32 g_renderingDebris;
extern f32 debris_render_scale;
extern f32 debris_render_global_time;
extern f32 debris_render_panel_time;
extern NUMTX xzfacingmtx;
extern NUVEC *Unk_a28c9c_camera;
void DebrisFreeOldestDmaDebTypeTable(void);
void FUN_006eea60(DdEffect *effect);
void DebrisDrawCalculateClipBoxes(DdEffect *, DEBRISKEY *);
i32 NuPortalClipTest(struct NUGSCN_s *, NUVEC *, f32, i16);
i32 FUN_006f2490(NUVEC *, NUVEC *, NUMTX *, f32, i32);
void NuMtxTranslate(NUMTX *matrix, NUVEC *translation);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
NUMTX *NuCameraGetAxes2(void);
void FUN_006ee540(NUMTX *);
void NuMtxPreScaleX(NUMTX *matrix, f32 scale_x);
void FUN_006fb1e0(void *, void *, DdMaterial *, f32, NUMTX *, i32, f32, f32,
                  f32, f32);
void NuRndrSetDebBox(NUVEC *);
void NuTimeBarSlotBegin(i32 bar, i32 slot, const char *name);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

// STUB: LEGOBATMAN 0x0057e1d0
void DebrisDraw(i32 unused, i32 pass) {
  DdChunk *chunk;
  NUMTX matrix;
  NUVEC position;
  NUVEC minimum;
  NUVEC maximum;
  i32 drawn = 0;
  if (debris_suspended != 0) {
    return;
  }
  NuTimeBarSlotBegin(0, 12, "deb");
  DebMat[7]->texture_id = debris_rt;
  for (chunk = ParticleChunkRenderStack[pass]; chunk != NULL;
       chunk = chunk->next) {
    DdEffect *effect;
    DEBRISKEY *key;
    f32 render_time;
    if (chunk->particle_chunk == NULL) {
      continue;
    }
    effect = chunk->effect;
    key = chunk->key;
    if (DebrisCutSceneMode != 0 && effect->cutscene_only != 0) {
      continue;
    }
    if (DebrisSuspendDrawObjectSwitch != -1 && key != NULL &&
        key->trigger_second == DebrisSuspendDrawObjectSwitch) {
      continue;
    }
    if (effect->native_data == NULL) {
      if (freeDmaDebType == EDPP_MAX_DMADEBTYPES) {
        DebrisFreeOldestDmaDebTypeTable();
      }
      FUN_006eea60(effect);
      if (effect->native_data == NULL) {
        continue;
      }
    }
    if (key != NULL) {
      i32 assigned = 0;
      i32 visible = 1;
      i32 i;
      for (i = 0; i < 8; ++i) {
        if (effect->particle_keys[i] != -1 &&
            &debkeydata[effect->particle_keys[i]] == key) {
          assigned = 1;
          break;
        }
      }
      if (!assigned && effect->sound_range > 0.0f &&
          effect->use_explicit_clip_box == 0 &&
          key->cutoff_distance > effect->sound_range) {
        visible = 0;
      }
      if (key->draw_enabled == 0) {
        visible = 0;
      }
      if (pass != 4 && visible && effect->generator_type == 0 &&
          effect->use_explicit_clip_box == 0 && !assigned) {
        if (key->clip_radius == 0.0f || *edbits_editor_enabled != 0) {
          DebrisDrawCalculateClipBoxes(effect, key);
        }
        if (edbits_editmode == 0 && key->gscene != NULL &&
            key->portal_room != -1) {
          if (NuPortalClipTest(key->gscene, &key->position, key->clip_radius,
                               key->portal_room) == 0) {
            visible = 0;
          }
        }
        minimum = key->clip_min;
        maximum = key->clip_max;
        if (FUN_006f2490(&minimum, &maximum, &key->clip_matrix, 0.0f, 0) == 0) {
          continue;
        }
      }
      if (!visible) {
        continue;
      }
      NuMtxCopyInline((f32 *)&matrix, (f32 *)&key->effect_orientation);
      position.x = key->position.x;
      position.y = key->position.y;
      position.z = key->position.z;
    } else {
      f32 distance = !Unk_a28c9c_camera
                         ? 0.0f
                         : NuVecDist(&chunk->position, Unk_a28c9c_camera, NULL);
      if (effect->sound_range > 0.0f && effect->use_explicit_clip_box == 0 &&
          distance > effect->sound_range) {
        continue;
      }
      matrix = chunk->effect_orientation;
      position.x = chunk->position.x;
      position.y = chunk->position.y;
      position.z = chunk->position.z;
    }
    drawn = 1;
    NuMtxTranslate(&matrix, &position);
    if (pass == 4) {
      NuMtxMulVU0(&matrix, &matrix, NuCameraGetAxes2());
      render_time = debris_render_panel_time;
      effect->last_render_time = panelglobaltime;
    } else {
      render_time = debris_render_global_time;
      effect->last_render_time = globaltime;
    }
    if (key != NULL && key->custom_facing != 0) {
      FUN_006ee540(&key->particle_orientation);
    } else if (effect->camera_facing != 0) {
      FUN_006ee540(&xzfacingmtx);
    } else {
      FUN_006ee540(NULL);
    }
    NuMtxPreScaleX(&matrix, debris_render_scale);
    if (effect->particle_type == 7) {
      FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                   DebMat[chunk->effect->particle_type], render_time, &matrix,
                   4, effect->particle_parameter_a,
                   effect->particle_parameter_b, effect->clip_extent,
                   effect->camera_cutoff_radius);
    } else if (effect->use_explicit_clip_box != 0) {
      NuRndrSetDebBox(&effect->particle_box);
      FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                   DebMat[chunk->effect->particle_type], render_time, &matrix,
                   6, effect->particle_parameter_a,
                   effect->particle_parameter_b, effect->clip_extent,
                   effect->camera_cutoff_radius);
    } else {
      FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                   DebMat[chunk->effect->particle_type], render_time, &matrix,
                   0, effect->particle_parameter_a,
                   effect->particle_parameter_b, effect->clip_extent,
                   effect->camera_cutoff_radius);
    }
  }
  if (drawn != 0) {
    g_renderingDebris = g_renderingDebris == 0;
  }
  NuTimeBarSlotEnd(0, 12);
}

// from saga gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057e6a0
void DebrisProcessTriggers(void) {
  i32 last_switch_change;
  PtEff *effect;
  DEBRISKEY *next;
  f32 shift;
  f32 range;
  f32 volume;
  DEBRISKEY *key;
  i32 i;
  i32 switch_changes[32][2];
  last_switch_change = -1;
  for (key = (DEBRISKEY *)debris_keystack; key != NULL; key = next) {
    next = key->previous;
    effect = ((PtEff **)debtab)[key->effect_index];
    switch (key->trigger_first) {
    case 1:
      if (key->finite == 2) {
        continue;
      }
      if (key->trigger_second != -1) {
        switch (debris_object_switches[key->trigger_second]) {
        case 0:
          key->finite = 0;
          break;
        case 1:
          key->finite = 1;
          break;
        case 2:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 3;
          key->finite = 2;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        case 3:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        case 4:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          key->finite = 2;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        }
      }
      if (key->finite != 2) {
        continue;
      }
      DebrisStartOffsetEx(key, 0.0f);
      key->emission_disabled = 0;
      shift = key->emission_time - globaltime;
      key->emission_time -= shift;
      key->emission_end_time -= shift;
      key->emission_epoch = globaltime;
      if (key->process_collision_sound == 0) {
        continue;
      }
      volume = 0.0f;
      key->cutoff_distance =
          Unk_a28c9c_camera ? NuVecDist(&key->position, Unk_a28c9c_camera, NULL)
                            : 0.0f;
      range = effect->sound_range_override == 0.0f
                  ? (effect->sound_range == 0.0f ? effect->clip_extent
                                                 : effect->sound_range)
                  : effect->sound_range_override;
      if (range > key->cutoff_distance) {
        for (i = 0; i < 4; ++i) {
          if (effect->sound_data[i * 3] != -1 &&
              effect->sound_data[i * 3] != 0x270e) {
            SetSfxBitOnByIndex(effect->sound_data[i * 3]);
          }
        }
        volume = (range - key->cutoff_distance) / range;
      }
      if (range > key->cutoff_distance) {
        for (i = 0; i < 4; ++i) {
          if (effect->sound_data[i * 3] != -1 &&
              effect->sound_data[i * 3] != 0x270e &&
              effect->sound_data[i * 3 + 1] == 1) {
            PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                          1.0f);
          }
        }
      }
      break;
    }
  }
  for (i = 0; i <= last_switch_change; ++i) {
    debris_object_switches[switch_changes[i][0]] = (u8)switch_changes[i][1];
  }
}

// FUNCTION: LEGOBATMAN 0x0057e920
void DebrisProcessAllocation(void) {
  DebrisKeyView *key = g_unk00a28cc4;
  while (key != 0) {
    DebrisKeyView *next = key->previous;
    if (key->particle_count != key->previous_particle_count) {
      FUN_0057af60(key);
    }
    key = next;
  }
}

extern f32 debris_time_increment;
extern f32 debris_thinning_level;
extern i32 forced_debris_thinning;
extern i32 debris_render_group;
extern i32 debris_detail_level;
extern u32 debrisseed;
extern char *g_soundInfo;
extern u16 g_sfxBits[];
f32 NuFmin(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);
f32 NuRandFloatSeeded(u32 *seed);
void FUN_0057b940(i32 *handle);
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite);

// The inlined form of 0x00558580 (see the stand-in above).
static inline void SetSfxBitInline(i32 index) {
  if (index >= 0 && g_soundInfo != NULL) {
    i32 sfx_id = (i32)(*(u32 *)(g_soundInfo + index * 0x40 + 4) << 17) >> 17;
    if ((u32)sfx_id <= 0x63f) {
      i32 word = sfx_id / 16;
      if (word < 100) {
        g_sfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
      }
    }
  }
}

// from saga-pc gameapi/gameliball.cpp DebrisProcessGeneration
// FUNCTION: LEGOBATMAN 0x0057e960
void FUN_0057e960(void) {
  DEBRISKEY *next;
  DEBRIS_INFO *effect;
  f32 now;
  f32 sound_range;
  f32 volume;
  f32 emission_interval;
  f32 emission_time;
  f32 pause;
  f32 thin;
  i32 transitions;
  DEBRISPARTICLE *particle;
  DEBRISKEY *key;
  i32 i;
  i32 emission;
  for (key = (DEBRISKEY *)debris_keystack; key != NULL; key = next) {
    emission_interval = 0.0f;
    pause = 0.0f;
    volume = 1.0f;
    emission = 0;
    next = key->previous;
    effect = ((DEBRIS_INFO **)debtab)[key->effect_index];
    if (effect->time_group == 4) {
      now = panelglobaltime;
    } else {
      now = globaltime;
    }
    if (effect->status == 0) {
      key->finite = 0;
    }
    if (effect->status == 2) {
      key->finite = 1;
    }
    if (key->status == 0) {
      key->finite = 0;
    }
    if (key->status == 2) {
      key->finite = 1;
    }
    if (key->emission_disabled != 0) {
      continue;
    }
    f32 distance;
    if (Unk_a28c9c_camera == NULL) {
      distance = 0.0f;
    } else {
      distance = NuVecDist(&key->position, Unk_a28c9c_camera, NULL);
    }
    key->cutoff_distance = distance;
    if (key->finite != 0) {
      if (distance < effect->cut_on ||
          (effect->clip_extent > 0.0f && effect->clip_extent < distance)) {
        if (effect->use_explicit_clip_box == 0 && effect->time_group != 4) {
          key->finite = 0;
        }
      }
      if (debris_render_group != 0 && key->render_group != 0 &&
          key->render_group != debris_render_group) {
        key->finite = 0;
      }
      if ((debris_detail_level & (i8)key->orientation_flags) == 0) {
        key->finite = 0;
      }
    }
    sound_range = effect->sound_range_override == 0.0f
                      ? (effect->sound_range == 0.0f ? effect->clip_extent
                                                     : effect->sound_range)
                      : effect->sound_range_override;
    if (sound_range > key->cutoff_distance) {
      for (i = 0; i < 4; ++i) {
        i32 sfx = effect->sound_data[i * 3];
        if (sfx != -1 && sfx != 0x270e) {
          SetSfxBitInline(sfx);
        }
      }
      volume = (sound_range - key->cutoff_distance) / sound_range;
    }
    if (key->process_collision_sound != 0 && key->finite != 0 &&
        sound_range > key->cutoff_distance) {
      for (i = 0; i < 4; ++i) {
        if (effect->sound_data[i * 3] != -1 &&
            effect->sound_data[i * 3] != 0x270e &&
            effect->sound_data[i * 3 + 1] == 4) {
          PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                        1.0f);
        }
      }
    }
    if (forced_debris_thinning != 0) {
      thin = debris_thinning_level;
    } else {
      thin = NuFmin(effect->thinning, debris_thinning_level);
    }
    {
      if (NuFdiv((f32)effect->frequency, thin) < 4.0f) {
        thin = NuFmax(1.0f, NuFdiv((f32)effect->frequency, 4.0f));
      }
    }
    if (key->finite != 0 && key->previous_allocated_chunk_count == 0) {
      DebReAlloc((DsKey *)key, (i32)NuFdiv((f32)effect->max_particles, thin));
    }
    key->emission_position.x =
        key->emitter_momentum.x * (now - key->last_update_time);
    key->emission_position.y =
        key->emitter_momentum.y * (now - key->last_update_time);
    key->emission_position.z =
        key->emitter_momentum.z * (now - key->last_update_time);
    if (effect->frequency > 0.0) {
      emission_interval = NuFdiv(1.0f, NuFdiv((f32)effect->frequency, thin));
    }
    emission_time = emission_interval + key->emission_epoch;
    while (emission_time < now + debris_time_increment && ++emission < 100) {
      transitions = 0;
      while (emission_time >= key->emission_end_time &&
             key->emission_time <= emission_time && ++transitions < 100) {
        pause = 0.0f;
        if (key->emission_time >= key->emission_end_time) {
          key->emission_end_time =
              effect->emission_period + key->emission_time +
              NuRandFloatSeeded(&debrisseed) * effect->emission_period_random;
          if (key->process_collision_sound != 0 && key->finite != 0 &&
              key->cutoff_distance < sound_range) {
            for (i = 0; i < 4; ++i) {
              if (effect->sound_data[i * 3] != -1 &&
                  effect->sound_data[i * 3] != 0x270e &&
                  effect->sound_data[i * 3 + 1] == 1) {
                PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                              1.0f);
              }
            }
          }
        } else {
          key->previous_emission_time = key->emission_time;
          pause = effect->emission_pause + NuRandFloatSeeded(&debrisseed) *
                                               effect->emission_pause_random;
          key->emission_time = pause + key->emission_end_time;
          if (key->finite == 2) {
            key->finite = 0;
          }
          if (key->finite_count > 0) {
            if (--key->finite_count == 0) {
              i32 handle = key->allocation_index;
              FUN_0057b940(&handle);
              key->process_collision_sound = 0;
              emission_time = emission_time + 99999.0;
            }
          }
          if (key->finite_count < 0 && ++key->finite_count == 0) {
            key->status = 0;
            key->finite = 0;
          }
          if (key->process_collision_sound != 0 && key->finite != 0 &&
              key->cutoff_distance < sound_range) {
            for (i = 0; i < 4; ++i) {
              if (effect->sound_data[i * 3] != -1 &&
                  effect->sound_data[i * 3] != 0x270e &&
                  effect->sound_data[i * 3 + 1] == 2) {
                PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                              1.0f);
              }
            }
          }
        }
      }
      if (pause > 0.0f) {
        emission_time = key->emission_time - emission_interval;
      } else if (key->allocated_chunk_count > 0 && key->finite != 0) {
        particle = (DEBRISPARTICLE *)key->generator(key, effect, emission_time);
        if (effect->process_spheres != 0 && emission == 1 && particle != NULL) {
          DebrisProcessSpheres(particle, emission_time, effect, key, 0);
        }
        if (key->process_collision_sound != 0 &&
            key->cutoff_distance < sound_range) {
          for (i = 0; i < 4; ++i) {
            if (effect->sound_data[i * 3] != -1 &&
                effect->sound_data[i * 3] != 0x270e &&
                effect->sound_data[i * 3 + 1] == 3) {
              PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                            1.0f);
            }
          }
        }
      }
      key->emission_epoch = emission_time;
      emission_time += emission_interval;
    }
    if (key->finite == 0) {
      if (key->status != 0 && key->trigger_second == -1 &&
          key->cutoff_distance >= effect->cut_on &&
          (effect->clip_extent == 0.0f ||
           key->cutoff_distance <= effect->clip_extent) &&
          (debris_render_group == 0 || key->render_group == 0 ||
           key->render_group == debris_render_group) &&
          (debris_detail_level & (i8)key->orientation_flags) != 0) {
        key->finite = 1;
      }
      if (key->finite == 0 && key->previous_allocated_chunk_count != 0) {
        DebReAlloc((DsKey *)key, 0);
      }
    }
  }
}

struct DebCollEntry {
  i32 key_index;
  i32 flags;
};
extern DebCollEntry *spherecolldata;
extern DebCollEntry *toruscolldata;
void FUN_0055bb80(i32 index);
extern volatile i32 g_unk00a28c74;
extern struct debris_chunk_control_s **freechunkcontrols;
extern i32 freechunkcontrolsptr;
extern struct debris_chunk_control_s *debris_chunk_control_stack[2];
extern i32 debrischunks;
extern i32 debrischunksglass;
extern DEBRIS_RENDER_CHUNK *ParticleChunkToRender;
void FUN_0055bb40();
void RemoveAnyChunkControls(struct debris_particle_chunk_s *chunk);
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control,
                            DEBRIS_CHUNK_CONTROL **stack);
void RemoveChunkFromRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                                DEBRIS_RENDER_CHUNK **stack);

// Stand-in for 0x0055d780 (lives in numusic/sfx_unk.cpp): gives
// DebFreeInstantly below the knowledge that the handle's address is not kept.
__declspec(noinline) static void FUN_0055d780(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  if (debkeydata[*handle].effect_index == 0) {
    return;
  }
  effect = (DEBRIS_INFO *)debtab[debkeydata[*handle].effect_index];
  if (debkeydata[*handle].allocated_chunk_count == 0) {
    return;
  }
  FUN_0055bb40();
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
    freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
        debkeydata[*handle].particle_chunks[i];
    if (effect->particle_type == 7) {
      freechunkcontrols[freechunkcontrolsptr]->active = 9;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->active = 2;
    }
    freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
    if (effect->time_group == 4) {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time = panelglobaltime;
      panel_time = 1;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time = globaltime;
      panel_time = 0;
    }
    control = freechunkcontrols[freechunkcontrolsptr];
    AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    ++freechunkcontrolsptr;
  }
  g_unk00a28c74 = 0;
  for (i = 0; i < debrischunks + debrischunksglass; ++i) {
    if (ParticleChunkToRender[i].particle_chunk ==
        debkeydata[*handle].particle_chunks[0]) {
      if (debkeydata[*handle].visible != 0) {
        RemoveChunkFromRenderStack(
            &ParticleChunkToRender[i],
            (DEBRIS_RENDER_CHUNK *
                 *)&ParticleChunkRenderStack[effect->time_group]);
      }
      ParticleChunkToRender[i].particle_chunk = NULL;
      ParticleChunkToRender[i].effect = NULL;
    }
  }
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    debkeydata[*handle].particle_chunks[i] = NULL;
  }
  debkeydata[*handle].particle_count = 0;
  debkeydata[*handle].allocated_chunk_count = 0;
  debkeydata[*handle].previous_particle_count = 0;
  debkeydata[*handle].previous_allocated_chunk_count = 0;
  debkeydata[*handle].controlled_chunk_count = 0;
  debkeydata[*handle].particle_cursor = 0;
}
void RemoveDebrisEffectFromStack(debris_key_s *key);
i32 DebrisSingleCollisionCheckScaleYFlag(i32 key_index, void *position,
                                         f32 radius, f32 scale, i32 flag);
i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32 key_index, void *position,
                                              f32 radius, f32 scale, i32 flag);

// Stand-in for 0x0057be20 (lives in sfx_unk.cpp): DebrisPreCheckCollisions
// needs the body in this file, so that VC8 knows the handle's address is not
// kept.
__declspec(noinline) void DebFreeInstantly(i32 *handle) {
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
  effect = (DEBRIS_INFO *)debtab[debkeydata[*handle].effect_index];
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

// FUNCTION: LEGOBATMAN 0x0057f230
i32 DebrisPreCheckCollisions(void *position, f32 radius) {
  DebKeyView2 *key = debris_keystack;
  numspherecolldata = 0;
  numtoruscolldata = 0;
  while (key != NULL) {
    i32 effect_index = key->effect_index;
    i32 key_index = key->allocation_index;
    DebKeyView2 *previous = key->previous;
    if (debtab[effect_index] == NULL) {
      DebFreeInstantly(&key_index);
      key->allocation_index = -1;
    }
    if (key->finite != 0) {
      if (DebrisSingleCollisionCheckScaleYFlag(key_index, position, radius,
                                               1.0f, 3) != 0) {
        spherecolldata[numspherecolldata].key_index = key_index;
        spherecolldata[numspherecolldata++].flags =
            debtab[effect_index]->collision_flags;
      }
      if (DebrisSingleTorusCollisionCheckScaleYFlag(key_index, position, radius,
                                                    1.0f, 3) != 0) {
        toruscolldata[numtoruscolldata].key_index = key_index;
        toruscolldata[numtoruscolldata++].flags =
            debtab[effect_index]->collision_flags;
      }
    }
    key = previous;
  }
  return numspherecolldata + numtoruscolldata;
}

extern i32 g_unk00a28ce8;
extern i32 g_unk00a28ccc;
extern i32 g_unk0095da8c;
extern i32 g_unk00a0f9c4;
int NuTexUnk006e6220(int a, int b);
int NuTexUnk006e6230(int a);
void NuTexUnk006e6240(int a);
void FUN_00713aa0(int a, int b, int c);
void FUN_0057e1d0(int a, int b);
void Unk_0067dca0(int a);
void NuRndrEndScene(void);

// FUNCTION: LEGOBATMAN 0x0057f370
void FUN_0057f370(i32 flicker) {
  if (g_unk00a28ce8 != 0) {
    int h = NuTexUnk006e6230(NuTexUnk006e6220(g_unk00a28ccc, 0));
    g_unk0095da8c = h;
    // Both arms are the same call: only a branch here keeps the argument pops
    // above apart from this call's.
    if (flicker != 0) {
      FUN_00713aa0(1, 2, 1);
    } else {
      FUN_00713aa0(1, 2, 1);
    }
    if (g_unk00a0f9c4 > 0) {
      FUN_0057e1d0(0, 2);
    }
    Unk_0067dca0(h);
    NuRndrEndScene();
    NuTexUnk006e6240(g_unk0095da8c);
  }
}

// FUNCTION: LEGOBATMAN 0x0057f3e0
void FUN_0057f3e0(void) {
  if (g_unk00a28ce8 != 0) {
    int h = NuTexUnk006e6230(NuTexUnk006e6220(g_unk00a28ccc, 0));
    g_unk0095da8c = h;
    FUN_00713aa0(1, 2, 1);
    if (g_unk00a0f9c4 > 0) {
      FUN_0057e1d0(0, 2);
    }
    Unk_0067dca0(h);
    NuRndrEndScene();
    NuTexUnk006e6240(g_unk0095da8c);
  }
}

#include "../nu2api/nu3d/nuspecial.h"
struct PortalRefOut;
struct RiaScene;
struct LpPlatform {
  char pad0[0x40];
  void *scene_object; // 0x40
  char pad44[6];
  i16 instance_index; // 0x4a
  char pad4c[8];
  f32 bounce_impulse;  // 0x54
  f32 bounce_offset;   // 0x58
  f32 bounce_velocity; // 0x5c
  f32 bounce_spring;   // 0x60
  f32 bounce_damping;  // 0x64
  char pad68[4];
};
struct LpTerrain {
  char pad0[0x68];
  LpPlatform *platforms; // 0x68
  char pad6c[0xa48c - 0x6c];
  i32 max_platforms; // 0xa48c
};
extern struct TERRAIN_SET *CurrentTerrain;
#define CurrentTerrain_x ((LpTerrain *)CurrentTerrain)
void NuGScnGetSpecial(PortalRefOut *out, RiaScene *scene, i32 idx);
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
i32 NuGScnFindSpecialByName(char *name, struct NUGSCN_s *scene);
extern i32 edanim_params_used;
extern i32 edanim_next_param;
extern i32 edbits_anim_page;
extern i32 edanim_page_on[8];
extern RiaScene *edanim_page_scene[8];
extern void *edanim_page_terrain[8];
extern i32 edanim_nearest;
extern i32 edanim_nearest_param_id;
extern i32 edanim_particle_mode;
extern "C" void EdFileReadNuVec(NUVEC *out);
extern "C" i16 EdFileReadShort(void);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileSetReadWrongEndianess(i32 value);
extern "C" i32 EdFileClose(void);

static i32 EdAnimFindFreePage(void) {
  i32 i;
  for (i = 0; i < 8; ++i) {
    if (!edanim_page_on[i]) {
      return i;
    }
  }
  return -1;
}

static __inline i32 LpFindPlat(i32 instance) {
  i32 i;
  i32 found;
  if (instance == -1) {
    return -1;
  }
  found = -1;
  for (i = 0; i < CurrentTerrain_x->max_platforms; i++) {
    LpPlatform *platform = &CurrentTerrain_x->platforms[i];
    if (platform->scene_object != NULL &&
        platform->instance_index == instance) {
      found = i;
      break;
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x0057f450
i32 edanimLoadPage(char *path, struct NUGSCN_s *scene, void *terrain) {
  i32 page;
  i32 version;
  i32 count;
  i32 slot;
  i32 index;
  i32 item;
  i32 extra;
  i32 interval;
  i32 instance;
  f32 impulse;
  f32 spring;
  f32 damping;
  char name[20];
  char discarded_name[16];
  NUVEC discarded_position;
  nuhspecial_s special;
  i32 found;
  if (scene == NULL) {
    return -1;
  }
  page = EdAnimFindFreePage();
  if (page != -1) {
    EdFileSetMedia(1);
    if (EdFileOpen(path, 0)) {
      EdFileSetReadWrongEndianess(1);
      version = EdFileReadInt();
      if (version > 6) {
        EdFileSetReadWrongEndianess(0);
        EdFileClose();
        return -1;
      }
      count = EdFileReadInt();
      if (count + edanim_params_used > 64) {
        count = 64 - edanim_params_used;
      }
      slot = 0;
      for (index = 0; index < count; ++index) {
        while (AnimParams[slot].instance_id != -1 && slot < 64) {
          ++slot;
        }
        if (slot >= 64) {
          continue;
        }
        EdFileRead(name, 20);
        AnimParams[slot].instance_id = NuGScnFindSpecialByName(name, scene);
        AnimParams[slot].effect_count = EdFileReadInt();
        if (version >= 2) {
          AnimParams[slot].sound_count = EdFileReadInt();
        } else {
          AnimParams[slot].sound_count = 0;
        }
        AnimParams[slot].control_mode = EdFileReadInt();
        AnimParams[slot].control_switch = EdFileReadInt();
        AnimParams[slot].control_distance = EdFileReadFloat();
        AnimParams[slot].switch_delay = EdFileReadFloat();
        extra = 0;
        if (AnimParams[slot].effect_count > 8) {
          extra = 8 - AnimParams[slot].effect_count;
          AnimParams[slot].effect_count = 8;
        }
        for (item = 0; item < AnimParams[slot].effect_count; ++item) {
          EdFileRead(AnimParams[slot].effect_names[item], 16);
          AnimParams[slot].effect_ids[item] = -1;
          if (version < 5) {
            interval = EdFileReadInt();
            if (interval > 0) {
              AnimParams[slot].effect_intervals[item] = interval * 60;
            } else if (interval < 0) {
              AnimParams[slot].effect_intervals[item] = -60 / interval;
            } else {
              AnimParams[slot].effect_intervals[item] = 0;
            }
          } else {
            AnimParams[slot].effect_intervals[item] =
                version == 5 ? (i32)EdFileReadFloat() : EdFileReadInt();
          }
          AnimParams[slot].effect_flags[item] = EdFileReadInt();
          EdFileReadNuVec((NUVEC *)AnimParams[slot].effect_positions[item]);
          if (version >= 3) {
            AnimParams[slot].effect_angles[item] = EdFileReadShort();
            AnimParams[slot].effect_angle_ranges[item] = EdFileReadShort();
          } else {
            AnimParams[slot].effect_angles[item] = 0;
            AnimParams[slot].effect_angle_ranges[item] = 0;
          }
        }
        for (item = 0; item < extra; ++item) {
          EdFileRead(discarded_name, 16);
          EdFileReadInt();
          EdFileReadInt();
          EdFileReadNuVec(&discarded_position);
          if (version >= 3) {
            EdFileReadShort();
            EdFileReadShort();
          }
        }
        AnimParams[slot].previous_time = 0.99f;
        if (version >= 2) {
          extra = 0;
          if (AnimParams[slot].sound_count > 8) {
            extra = 8 - AnimParams[slot].sound_count;
            AnimParams[slot].sound_count = 8;
          }
          for (item = 0; item < AnimParams[slot].sound_count; ++item) {
            EdFileRead(AnimParams[slot].sound_names[item], 16);
            AnimParams[slot].sound_ids[item] = -1;
            AnimParams[slot].sound_flags[item] = EdFileReadInt();
            AnimParams[slot].sound_values[item] = EdFileReadFloat();
            EdFileReadNuVec(&AnimParams[slot].sound_positions[item]);
          }
          for (item = 0; item < extra; ++item) {
            EdFileRead(discarded_name, 16);
            EdFileReadInt();
            EdFileReadFloat();
            EdFileReadNuVec(&discarded_position);
          }
        }
        NuGScnGetSpecial((PortalRefOut *)&special, (RiaScene *)scene,
                         AnimParams[slot].instance_id);
        instance = NuSpecialGetInstanceix(&special);
        AnimParams[slot].platform_id = LpFindPlat(instance);
        if (version >= 4) {
          AnimParams[slot].bounce_impulse = EdFileReadFloat();
          AnimParams[slot].bounce_spring = EdFileReadFloat();
          AnimParams[slot].bounce_damping = EdFileReadFloat();
        } else {
          AnimParams[slot].bounce_impulse = 0;
          AnimParams[slot].bounce_spring = 0;
          AnimParams[slot].bounce_damping = 0;
        }
        if (AnimParams[slot].platform_id != -1) {
          item = AnimParams[slot].platform_id;
          impulse = AnimParams[slot].bounce_impulse;
          spring = AnimParams[slot].bounce_spring;
          damping = AnimParams[slot].bounce_damping;
          if (item >= 0 && item < CurrentTerrain_x->max_platforms) {
            if (CurrentTerrain_x->platforms[item].bounce_impulse == 0.0f) {
              CurrentTerrain_x->platforms[item].bounce_offset = 0.0f;
              CurrentTerrain_x->platforms[item].bounce_velocity = 0.0f;
            }
            CurrentTerrain_x->platforms[item].bounce_impulse = impulse;
            CurrentTerrain_x->platforms[item].bounce_spring = spring;
            CurrentTerrain_x->platforms[item].bounce_damping = damping;
          }
        }
        AnimParams[slot].page = (i8)page;
        ++edanim_params_used;
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      edanim_page_on[page] = 1;
      g_unk009f78a0[page] = (i32)terrain;
      edanim_page_scene[page] = (RiaScene *)scene;
      edbits_anim_page = page;
      edanim_next_param = count;
      edanim_particle_mode = 0;
      edanim_nearest = -1;
      edanim_nearest_param_id = -1;
      return page;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0057fa30
i32 FUN_0057fa30(char *path, struct NUGSCN_s *scene) {
  return edanimLoadPage(path, scene, (void *)-1);
}

// FUNCTION: LEGOBATMAN 0x0057fa50
void FUN_0057fa50(i32 page) {
  i32 count;
  i32 i;
  if (g_unk009f7a10[page] != 0) {
    g_unk009f7a10[page] = 0;
  }
  count = g_unk00a28cec;
  for (i = 0; i < 64; i++) {
    if (g_slots_009f7aa0[i].owner == page) {
      g_slots_009f7aa0[i].id = -1;
      count--;
    }
  }
  g_unk00a28cec = count;
  g_unk00a28ab8[page] = 0;
  g_unk009f78a0[page] = -1;
  g_unk00a0f8cc[page] = 0;
}

#include "../nu2api/nu3d/nuspecial.h"

struct PortalRefOut;
struct RiaScene;
void NuGScnGetSpecial(PortalRefOut *out, RiaScene *scene, i32 idx);
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" void PlatInstBounce(i32 index, f32 impulse, f32 spring, f32 damping);
extern i32 edanim_params_used;
extern i32 edanim_next_param;
extern RiaScene *edbits_base_scene;
extern i32 edbits_anim_page;
extern i32 edanim_page_used[8];
extern i32 edanim_page_on[8];
extern RiaScene *edanim_page_scene[8];

// Flags and lap time of nuinstanim_s, read as one dword here.
struct EdAnimInstView {
  u8 pad0[0x4c];
  f32 ltime; // 0x4c
  u32 flags; // 0x50
};

i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore);
float edanimPlayerAnimDistance(i32 parameter_index);
void edanimParticleDestroy(i32 parameter_index, i32 particle_index);
void edanimSoundDestroy(i32 parameter_index, i32 sound_index);
void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
void NuMtxInvRSS(numtx_s *inverse, numtx_s *matrix);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuMtxRotateZ(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
extern numtx_s numtx_identity;
extern NUVEC nuvec_zero;
// GLOBAL: LEGOBATMAN 0x009eaeac
extern i32 edanim_sound_mode;
// GLOBAL: LEGOBATMAN 0x00a29588
extern i32 g_unk00a29588;

static f32 EdAnimFabs(f32 value) {
  f32 result;
  *(u32 *)&result = *(u32 *)&value & 0x7fffffff;
  return result;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057fac0
void edanimUpdateObjects(f32 elapsed) {
  EdAnimInstView *animation;
  nuhspecial_s special;
  i32 index;
  i32 particle_index;
  i32 sound_index;
  i32 play;

  for (index = 0; index < 64; ++index) {
    if (AnimParams[index].instance_id == -1 ||
        edanim_page_on[AnimParams[index].page] == 0) {
      continue;
    }
    animation = NULL;
    if (edanim_page_scene[AnimParams[index].page] != NULL) {
      NuGScnGetSpecial((PortalRefOut *)&special,
                       edanim_page_scene[AnimParams[index].page],
                       AnimParams[index].instance_id);
      animation = (EdAnimInstView *)NuSpecialGetInstAnim(&special);
      NuSpecialGetInstanceix(&special);
    }
    if (animation != NULL) {
      switch (AnimParams[index].control_mode) {
      case 1:
        animation->flags &= ~1;
        if (AnimParams[index].control_switch != -1 &&
            debris_object_switches[AnimParams[index].control_switch] != 0) {
          animation->flags |= 1;
        }
        break;
      case 2:
        animation->flags &= ~8;
        if (AnimParams[index].control_switch != -1 &&
            debris_object_switches[AnimParams[index].control_switch] != 0 &&
            (animation->flags & 1) == 0) {
          animation->ltime = 1.0f;
          animation->flags = (animation->flags & ~6U) | 1;
        }
        break;
      case 3:
        animation->flags |= 8;
        if (AnimParams[index].control_switch != -1 &&
            debris_object_switches[AnimParams[index].control_switch] != 0) {
          animation->flags |= 1;
        }
        break;
      case 4:
        if (edanimPlayerAnimDistance(index) <
            AnimParams[index].control_distance) {
          animation->flags |= 1;
        } else {
          animation->flags &= ~1;
        }
        break;
      case 5:
        animation->flags &= ~8;
        if (edanimPlayerAnimDistance(index) <
                AnimParams[index].control_distance &&
            (animation->flags & 1) == 0) {
          animation->ltime = 1.0f;
          animation->flags = (animation->flags & ~6U) | 1;
        }
        break;
      case 6:
        animation->flags |= 8;
        if (edanimPlayerAnimDistance(index) <
            AnimParams[index].control_distance) {
          animation->flags |= 1;
        }
        break;
      case 10:
        animation->ltime = 1.0f;
        animation->flags &= ~1;
        break;
      case 11:
        animation->flags |= 1;
        break;
      case 12:
        animation->flags |= 9;
        break;
      }
      if (index == edanim_nearest_param_id &&
          (edanim_particle_mode != 0 || edanim_sound_mode != 0)) {
        animation->ltime = 1.0f;
      }
    }
    if (NuSpecialGetVisibilityFn(&special) != 0) {
      for (particle_index = 0; particle_index < AnimParams[index].effect_count;
           ++particle_index) {
        if (AnimParams[index].effect_ids[particle_index] != -1 &&
            debtab[AnimParams[index].effect_ids[particle_index]] != NULL) {
          if (AnimParams[index].effect_flags[particle_index] == 0 ||
              (animation != NULL && (animation->flags & 1) != 0)) {
            NUMTX matrix;
            NUVEC position;
            NUMTX orientation;
            NuMtxInvRSS(&matrix, NuSpecialGetMtx(&special));
            NuMtxMul(&matrix, &matrix, NuSpecialGetDrawMtx(&special));
            position =
                *(NUVEC *)AnimParams[index].effect_positions[particle_index];
            NuVecMtxTransform(&position, &position, &matrix);
            orientation = numtx_identity;
            NuMtxRotateZ(&orientation,
                         AnimParams[index].effect_angles[particle_index]);
            NuMtxRotateY(&orientation,
                         AnimParams[index].effect_angle_ranges[particle_index]);
            NuMtxMul(&matrix, &orientation, &matrix);
            AddVariableShotDebrisEffectTimed3(
                AnimParams[index].effect_ids[particle_index], &position,
                &nuvec_zero, AnimParams[index].effect_intervals[particle_index],
                elapsed, &matrix, &numtx_identity);
          }
        } else if (AnimParams[index].effect_names[particle_index][0] != 0) {
          i8 page = g_unk009f78a0[AnimParams[index].page];
          AnimParams[index].effect_ids[particle_index] =
              LookupDebrisEffectPageIgnore(
                  AnimParams[index].effect_names[particle_index], page, 0);
          if (AnimParams[index].effect_ids[particle_index] == -1) {
            edanimParticleDestroy(index, particle_index);
            --particle_index;
          }
        }
      }
      for (sound_index = 0; sound_index < AnimParams[index].sound_count;
           ++sound_index) {
        if (AnimParams[index].sound_ids[sound_index] != -1) {
          play = -1;
          if (AnimParams[index].sound_flags[sound_index] == 1) {
            if ((i32)(g_unk00a29588 + elapsed) /
                    (i32)AnimParams[index].sound_values[sound_index] >
                g_unk00a29588 /
                    (i32)AnimParams[index].sound_values[sound_index]) {
              play = AnimParams[index].sound_ids[sound_index];
            }
          } else if (animation != NULL) {
            if (animation->ltime >=
                    AnimParams[index].sound_values[sound_index] &&
                AnimParams[index].sound_values[sound_index] >
                    AnimParams[index].previous_time) {
              play = AnimParams[index].sound_ids[sound_index];
            }
            if ((animation->flags & 0x10) != 0 &&
                animation->ltime <=
                    AnimParams[index].sound_values[sound_index] &&
                AnimParams[index].sound_values[sound_index] <
                    EdAnimFabs(AnimParams[index].previous_time)) {
              play = AnimParams[index].sound_ids[sound_index];
            }
          }
          if (play != -1) {
            NUMTX matrix;
            NUVEC position;
            NuMtxInvRSS(&matrix, NuSpecialGetMtx(&special));
            NuMtxMul(&matrix, &matrix, NuSpecialGetDrawMtx(&special));
            // Uses the completed particle-loop index.
            position = AnimParams[index].sound_positions[particle_index];
            NuVecMtxTransform(&position, &position, &matrix);
          }
        } else if (AnimParams[index].sound_names[sound_index][0] != 0) {
          AnimParams[index].sound_ids[sound_index] = -1;
          edanimSoundDestroy(index, sound_index);
          --sound_index;
        }
      }
    }
    if (animation != NULL) {
      if ((animation->flags & 0x10) != 0) {
        AnimParams[index].previous_time = -animation->ltime;
      } else {
        AnimParams[index].previous_time = animation->ltime;
      }
    }
  }
  g_unk00a29588 += (i32)elapsed;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580130
i32 edanimParamCreate(i32 instance_id) {
  i32 start;
  i32 index;
  i32 found;
  nuhspecial_s special;
  if (edanim_params_used == 64) {
    return -1;
  }
  start = edanim_next_param;
  found = 1;
  while (AnimParams[edanim_next_param].instance_id != -1) {
    edanim_next_param++;
    if (edanim_next_param > 64) {
      edanim_next_param = 0;
    }
    if (edanim_next_param == start) {
      found = 0;
      break;
    }
  }
  if (found != 0) {
    AnimParams[edanim_next_param].instance_id = instance_id;
    AnimParams[edanim_next_param].effect_count = 0;
    NuGScnGetSpecial((PortalRefOut *)&special, edbits_base_scene, instance_id);
    AnimParams[edanim_next_param].platform_id =
        FindPlatInst(NuSpecialGetInstanceix(&special));
    AnimParams[edanim_next_param].bounce_impulse = 0.0f;
    AnimParams[edanim_next_param].bounce_spring = 0.0f;
    AnimParams[edanim_next_param].bounce_damping = 0.0f;
    if (AnimParams[edanim_next_param].platform_id != -1) {
      PlatInstBounce(AnimParams[edanim_next_param].platform_id,
                     AnimParams[edanim_next_param].bounce_impulse,
                     AnimParams[edanim_next_param].bounce_spring,
                     AnimParams[edanim_next_param].bounce_damping);
    }
    AnimParams[edanim_next_param].page = (i8)edbits_anim_page;
    edanim_page_used[edbits_anim_page] = 1;
    edanim_page_on[edbits_anim_page] = 1;
    if (!edanim_page_scene[edbits_anim_page]) {
      edanim_page_scene[edbits_anim_page] = edbits_base_scene;
    }
    index = edanim_next_param++;
    ++edanim_params_used;
    return index;
  }
  return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580290
void edanimSoundCreate(NUVEC *position) {
  i32 index = AnimParams[edanim_nearest_param_id].sound_count;
  if (index != 8 && edanim_sound_type != -1) {
    edanimSoundPlace(index, position);
    AnimParams[edanim_nearest_param_id].sound_ids[index] = edanim_sound_type;
    AnimParams[edanim_nearest_param_id].sound_flags[index] = 1;
    strcpy(AnimParams[edanim_nearest_param_id].sound_names[index], NULL);
    AnimParams[edanim_nearest_param_id].sound_values[index] = 50.0f;
    ++AnimParams[edanim_nearest_param_id].sound_count;
  }
}

void edgraStartPage(i8 page);

extern i32 edgra_page_vectors_valid[8];

extern i32 edgra_page_calculate_done[8];

void NuFadeObjInit(void);

void NuWindInit(void);

extern i32 edgra_units_used;

struct EdgraClumpView { // size 0x50
  i32 special_index;    // 0x00
  i32 element_count;    // 0x04
  NUVEC position;       // 0x08
  f32 size;             // 0x14
  f32 wind;             // 0x18
  i32 flags;            // 0x1c
  f32 bend_height;      // 0x20
  u8 page;              // 0x24
  u8 area_shape;        // 0x25
  u8 distribution;      // 0x26
  u8 kind;              // 0x27
  i32 seed;             // 0x28
  f32 min_model_size;   // 0x2c
  f32 max_model_size;   // 0x30
  i16 rotation_z;       // 0x34
  i16 rotation_y;       // 0x36
  f32 near_distance;    // 0x38
  f32 far_distance;     // 0x3c
  i16 individual_index; // 0x40
  u8 follow_terrain;    // 0x42
  u8 follow_slope;      // 0x43
  f32 terrain_offset;   // 0x44
  void *matrices;       // 0x48
  NUVEC *vector_buffer; // 0x4c
};
struct EdgraIndividualView { // size 0x20
  NUVEC position;            // 0x00
  f32 scale;                 // 0x0c
  i16 rotation_z;            // 0x10
  i16 rotation_y;            // 0x12
  u8 unknown_14[0xc];        // 0x14
};
extern EdgraClumpView *GrassClumps;
extern void *CurTerr;

struct FadeSource;
struct FadeMtx;
struct FadeGrpFull;
struct NuWSrc;
struct NuWMtx;
struct NuWNewGrp;
FadeGrpFull *NuFadeObjCreateMtx(FadeSource *source, FadeMtx *matrices,
                                i16 count, f32 near_distance, f32 far_distance,
                                i32 flags);
NuWNewGrp *NuWindCreateMtx(NuWSrc *source, NuWMtx *matrices, i16 count,
                           f32 value20, f32 value24, i32 flags,
                           f32 near_distance, f32 far_distance);
void FUN_00561840(i8 page, i32 arg);
extern void *edgra_page_terrain[8];

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580330
void edgraStartPage(i8 page) {
  i32 i;
  void *saved_terrain;
  nuhspecial_s special;
  if (!edgra_page_used[page] || !edgra_page_scene[page] ||
      edgra_page_on[page]) {
    return;
  }
  saved_terrain = CurTerr;
  CurTerr = edgra_page_terrain[page];
  if (!edgra_page_calculate_done[page]) {
    if (edgra_page_vectors_valid[page] == 0) {
      FUN_00561840(page, 1);
      edgra_page_vectors_valid[page] = 1;
    } else {
      FUN_00561840(page, 0);
    }
    edgra_page_calculate_done[page] = 1;
  }
  for (i = 0; i < EdgraMaxClumps; ++i) {
    if (GrassClumps[i].element_count && GrassClumps[i].page == (u8)page) {
      i32 count = GrassClumps[i].element_count;
      if (edgra_units_used + count > 0x3000) {
        count = 0x3000 - edgra_units_used;
      }
      if (count > 0) {
        special.scene = (nugscn_s *)edgra_page_scene[page];
        if (special.scene->display_list == NULL) {
          special.special =
              &special.scene->specials[GrassClumps[i].special_index];
          special.display_special = NULL;
        } else {
          special.special = NULL;
          special.display_special =
              &special.scene->display_list
                   ->specials[GrassClumps[i].special_index];
        }
        if (GrassClumps[i].kind == 2 || GrassClumps[i].kind == 3) {
          NuFadeObjCreateMtx((FadeSource *)&special,
                             (FadeMtx *)GrassClumps[i].matrices, (i16)count,
                             GrassClumps[i].near_distance,
                             GrassClumps[i].far_distance, GrassClumps[i].flags);
        } else {
          NuWindCreateMtx((NuWSrc *)&special, (NuWMtx *)GrassClumps[i].matrices,
                          (i16)count, GrassClumps[i].wind,
                          GrassClumps[i].bend_height, GrassClumps[i].flags,
                          GrassClumps[i].near_distance,
                          GrassClumps[i].far_distance);
        }
        edgra_units_used += count;
      }
    }
  }
  edgra_page_on[page] = 1;
  CurTerr = saved_terrain;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580520
void edgraStopPage(i8 page) {
  i32 i;
  if (edgra_page_on[page]) {
    edgra_page_on[page] = 0;
    edgra_units_used = 0;
    NuWindInit();
    NuFadeObjInit();
    for (i = 0; i < 8; ++i) {
      if (edgra_page_on[i]) {
        edgra_page_on[i] = 0;
        edgraStartPage((i8)i);
      }
    }
  }
}

extern void *edgra_page_matrix_stack[8];

// FUNCTION: LEGOBATMAN 0x00580580
void edgraClearPage(i8 page) {
  i32 i;
  edgraStopPage(page);
  for (i = 0; i < EdgraMaxClumps; ++i) {
    if (GrassClumps[i].element_count && GrassClumps[i].page == (u8)page) {
      if (GrassClumps[i].kind == 3) {
        IndGrassClumpsUsed[GrassClumps[i].individual_index] = 0;
        --edgra_ind_clumps_used;
      }
      GrassClumps[i].element_count = 0;
      --edgra_clumps_used;
    }
  }
  edgra_page_used[page] = 0;
  edgra_page_scene[page] = NULL;
  edgra_page_matrix_stack[page] = NULL;
  edgra_page_vectors_valid[page] = 0;
  edgra_page_calculate_done[page] = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580620
void edgraInitAllClumps(void) {
  i32 page;
  edgra_units_used = 0;
  NuWindInit();
  NuFadeObjInit();
  for (page = 0; page < 8; ++page) {
    edgra_page_on[page] = 0;
  }
  for (page = 0; page < 8; ++page) {
    if (edgra_page_used[page]) {
      edgra_page_calculate_done[page] = 0;
      edgra_page_vectors_valid[page] = 0;
      edgraStartPage((i8)page);
    }
  }
}

extern i32 edbits_editmode;
extern void *edgra_mtxbuffer;
extern void *edgra_vecbuffer;
extern void *edgra_free_vecbuffer;
extern f32 edgra_global_fadein;
extern f32 edgra_global_fadeout;
extern i32 edgra_last_clump_in_buffer;
extern i32 edgra_clumpthin;
extern i32 edgra_elementthin;
extern i32 EdgraMaxIndividualClumps;
extern i32 EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
extern EdgraIndividualView *IndGrassClumps;

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileSetReadWrongEndianess(i32 value);
extern "C" i32 EdFileReadInt(void);
extern "C" i32 EdFileClose(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
i32 edbitsFindSpecialByName(char *name, struct nugscn_s *scene);

static inline EdgraIndividualView *GetIndGrassClumpInline(i32 clump,
                                                          i32 element) {
  return &IndGrassClumps[clump * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                         element];
}

static __inline i32 EdVersionOk(i32 version) {
  if (version > 9) {
    return 0;
  }
  if (version < 1) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00580690
i32 edgraLoadPage(char *path, struct nugscn_s *scene, void *terrain,
                  VARIPTR *buffer) {
  i32 page;
  i32 version;
  i32 clump_count;
  i32 matrix_count;
  i32 slot;
  i32 file_index;
  u32 matrix_base;
  u32 vector_cursor;
  page = -1;
  for (slot = 0; slot < 8; ++slot) {
    if (edgra_page_used[slot] == 0) {
      page = slot;
      break;
    }
  }
  if (page == -1) {
    return -1;
  }
  matrix_base = edbits_editmode == 1 && edgra_mtxbuffer != NULL
                    ? (u32)edgra_mtxbuffer
                    : buffer->addr;
  matrix_base = (matrix_base + 15) & ~15u;
  edgra_page_matrix_stack[page] = (void *)matrix_base;
  EdFileSetMedia(1);
  if (EdFileOpen(path, 0)) {
    EdFileSetReadWrongEndianess(1);
    version = EdFileReadInt();
    if (EdVersionOk(version)) {
      if (version >= 9) {
        edgra_global_fadein = EdFileReadFloat();
        edgra_global_fadeout = EdFileReadFloat();
      } else {
        edgra_global_fadein = 15.0f;
        edgra_global_fadeout = 25.0f;
      }
      clump_count = EdFileReadInt();
      if (clump_count + edgra_clumps_used > EdgraMaxClumps) {
        clump_count = EdgraMaxClumps - edgra_clumps_used;
      }
      matrix_count = version >= 8 ? EdFileReadInt() : 0x3000;
      vector_cursor = edbits_editmode == 1 && edgra_vecbuffer != NULL
                          ? (u32)edgra_vecbuffer
                          : matrix_base + matrix_count * 64;
      slot = 0;
      for (file_index = 0; file_index < clump_count; ++file_index) {
        EdgraClumpView *clump;
        char name[20];
        i32 skipped_individuals;
        i32 individual;
        i32 element;
        while (GrassClumps[slot].element_count != 0 && slot < EdgraMaxClumps) {
          ++slot;
        }
        clump = &GrassClumps[slot];
        EdFileRead(name, sizeof(name));
        clump->special_index = edbitsFindSpecialByName(name, scene);
        clump->element_count = EdFileReadInt();
        clump->position.x = EdFileReadFloat();
        clump->position.y = EdFileReadFloat();
        clump->position.z = EdFileReadFloat();
        clump->size = EdFileReadFloat();
        clump->wind = EdFileReadFloat();
        if (version >= 2) {
          clump->flags = EdFileReadInt();
        } else {
          clump->flags = 1;
        }
        if (version >= 3) {
          clump->bend_height = EdFileReadFloat();
        } else {
          clump->bend_height = 1.0f;
        }
        clump->page = (u8)page;
        if (version >= 5) {
          clump->area_shape = (u8)EdFileReadChar();
          clump->distribution = (u8)EdFileReadChar();
        } else {
          clump->area_shape = 1;
          clump->distribution = 1;
        }
        if (version >= 6) {
          clump->kind = (u8)EdFileReadChar();
        } else {
          clump->kind = 1;
        }
        if (version >= 4) {
          clump->seed = EdFileReadInt();
          clump->min_model_size = EdFileReadFloat();
          clump->max_model_size = EdFileReadFloat();
        } else {
          clump->seed = 0;
          clump->min_model_size = 0.2f;
          clump->max_model_size = 1.7625f;
        }
        if (version >= 5) {
          clump->rotation_z = EdFileReadShort();
          clump->rotation_y = EdFileReadShort();
        } else {
          clump->rotation_z = 0;
          clump->rotation_y = 0;
        }
        if (version >= 6) {
          clump->near_distance = EdFileReadFloat();
          clump->far_distance = EdFileReadFloat();
        } else {
          clump->near_distance = 15.0f;
          clump->far_distance = 25.0f;
        }
        if (version >= 7) {
          clump->follow_terrain = (u8)EdFileReadChar();
          clump->follow_slope = (u8)EdFileReadChar();
          clump->terrain_offset = EdFileReadFloat();
        } else if (clump->kind == 1) {
          clump->follow_terrain = 0;
          clump->terrain_offset = 0.0f;
          clump->follow_slope = 0;
          clump->far_distance = clump->near_distance = 20.0f;
        } else if (clump->kind == 2) {
          clump->follow_terrain = 1;
          clump->follow_slope = 1;
          clump->terrain_offset = 0.05f;
        } else if (clump->kind == 3) {
          clump->follow_terrain = 0;
          clump->follow_slope = 0;
          clump->terrain_offset = 0.0f;
        }
        if (version >= 6 && clump->kind == 3) {
          individual = 0;
          skipped_individuals = 0;
          if (edgra_ind_clumps_used == EdgraMaxIndividualClumps) {
            skipped_individuals = clump->element_count;
            clump->element_count = 0;
          } else {
            while (IndGrassClumpsUsed[individual] != 0) {
              ++individual;
            }
            clump->individual_index = (i16)individual;
            IndGrassClumpsUsed[individual] = 1;
            if (clump->element_count > EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP) {
              skipped_individuals =
                  clump->element_count - EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
              clump->element_count = EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
            }
          }
          for (element = 0; element < clump->element_count; ++element) {
            GetIndGrassClumpInline(individual, element)->position.x =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->position.y =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->position.z =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->scale =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->rotation_z =
                EdFileReadShort();
            GetIndGrassClumpInline(individual, element)->rotation_y =
                EdFileReadShort();
          }
          for (element = 0; element < skipped_individuals; ++element) {
            EdFileReadFloat();
            EdFileReadFloat();
            EdFileReadFloat();
            EdFileReadFloat();
            EdFileReadShort();
            EdFileReadShort();
          }
        }
        clump->vector_buffer = (NUVEC *)vector_cursor;
        if (version >= 8) {
          edgra_page_vectors_valid[page] = 1;
          for (element = 0; element < clump->element_count; ++element) {
            clump->vector_buffer[element].x = EdFileReadFloat();
            clump->vector_buffer[element].y = EdFileReadFloat();
            clump->vector_buffer[element].z = EdFileReadFloat();
          }
        } else {
          edgra_page_vectors_valid[page] = 0;
        }
        if (clump->element_count < 4) {
          clump->element_count = 4;
        }
        if (clump->special_index == -1) {
          clump->element_count = 0;
        }
        if (file_index % edgra_clumpthin != 0 && edbits_editmode == 0) {
          clump->element_count = 0;
        } else if (edgra_elementthin != 1 && edbits_editmode == 0) {
          clump->element_count =
              (edgra_elementthin - 1 + clump->element_count) /
              edgra_elementthin;
        }
        if (clump->element_count > 0) {
          ++edgra_clumps_used;
          vector_cursor += clump->element_count * sizeof(NUVEC);
          edgra_last_clump_in_buffer = slot;
          edgra_free_vecbuffer = (void *)vector_cursor;
        }
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      {
        void *saved_terrain = CurTerr;
        if (edgra_page_vectors_valid[page]) {
          CurTerr = terrain;
          FUN_00561840(page, 0);
          CurTerr = saved_terrain;
        }
      }
      if (edbits_editmode != 1 || edgra_vecbuffer == NULL) {
        buffer->addr = vector_cursor;
      }
      return page;
    }
    EdFileSetReadWrongEndianess(0);
    EdFileClose();
    return -1;
  }
  return -1;
}

// GLOBAL: LEGOBATMAN 0x00851130
extern const f64 g_unk00851130;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580ce0
static void UpdateTotalPtls(DEBRIS_INFO *effect) {
  f32 active = 0.0f;
  f32 elapsed = 0.0f;
  if (effect->particle_lifetime > g_unk00851130) {
    f64 emission =
        (f64)effect->emission_period_random + effect->emission_period;
    do {
      f32 remaining = effect->particle_lifetime - elapsed;
      if (remaining < emission) {
        active += remaining;
        elapsed += remaining;
      } else {
        active += emission;
        elapsed += emission;
      }
      remaining = effect->particle_lifetime - elapsed;
      if (remaining < effect->emission_pause) {
        elapsed += remaining;
      } else {
        elapsed += effect->emission_pause;
      }
    } while (elapsed < effect->particle_lifetime);
  }
  f32 ratio = active / elapsed;
  effect->max_particles =
      (i16)(i32)(effect->frequency * ratio * effect->particle_lifetime);
  if (effect->max_particles < 1) {
    effect->max_particles = 1;
  }
  effect->max_particles =
      (i16)(effect->max_particles * (i16)(effect->trail_count + 1));
  for (i32 i = 0; i < 512; ++i) {
    i32 id = edpp_ptls[i].instance_id;
    if (id != -1 && id != 99999) {
      if (((DEBRIS_INFO **)debtab)[debkeydata[id].effect_index] == effect) {
        DebReAlloc((DsKey *)&debkeydata[id], effect->max_particles);
      }
    }
  }
}

extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" char EdFileReadChar(void);
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
void FileLoadSingleEffectType(DEBRIS_INFO *destination, i32 version,
                              i8 category);
extern i32 edpp_page_used[8];
extern i32 edpp_instances_used;
extern i32 EDPP_MAX_TYPES;
// GLOBAL: LEGOBATMAN 0x00a2954c
extern i32 EdppUseMemcard;
// GLOBAL: LEGOBATMAN 0x00a29558
extern i32 edpp_types_used;
// GLOBAL: LEGOBATMAN 0x00a29554
extern i32 edpp_num_orphans;
// GLOBAL: LEGOBATMAN 0x00a28d10
extern i32 EdppTypesError;
// GLOBAL: LEGOBATMAN 0x00a28cbc
extern DEBRIS_INFO *effecttypes;

// FUNCTION: LEGOBATMAN 0x00580e30
i32 edppLoadPage(char *path, i8 flag, struct NUGSCN_s *scene) {
  i32 page;
  i32 n;
  i32 version;
  i32 requested;
  i32 skipped = 0;
  i8 original_flag = flag;
  i32 type_index;
  DEBRIS_INFO discarded;
  i32 page_index = -1;
  if (flag == 6) {
    flag = 1;
  } else if (flag == 0) {
    page_index = 0;
  } else if (flag == 5) {
    page_index = 1;
  }
  if (page_index == -1) {
    for (page = 2; page < 8; ++page) {
      if (edpp_page_used[page] == 0) {
        page_index = page;
        break;
      }
    }
    if (page_index == -1) {
      return -1;
    }
  }
  if (EdppUseMemcard) {
    EdFileSetMedia(2);
  } else {
    EdFileSetMedia(1);
  }
  if (EdFileOpen(path, 0) == 0) {
    return -1;
  }
  type_index = 1;
  EdFileSetReadWrongEndianess(1);
  version = EdFileReadInt();
  switch (version < 5) {
  case 0:
    if (version <= 42) {
      edpp_page_used[page_index] = 1;
      EdppPageScenes[page_index] = scene;

      requested = EdFileReadInt();
      if (requested + edpp_types_used > EDPP_MAX_TYPES) {
        skipped = requested + edpp_types_used - EDPP_MAX_TYPES;
        requested = EDPP_MAX_TYPES - edpp_types_used;
        EdppTypesError = 300;
      }
      for (n = 0; n < requested; n++) {
        while (((DEBRIS_INFO **)debtab)[type_index] != NULL) {
          type_index++;
        }
        FileLoadSingleEffectType(&effecttypes[type_index], version, flag);
        effecttypes[type_index].page = (u8)page_index;
        effecttypes[type_index].native_data = NULL;
        effecttypes[type_index].last_render_time = 0.0f;
        ((DEBRIS_INFO **)debtab)[type_index] = &effecttypes[type_index];
        UpdateTotalPtls(((DEBRIS_INFO **)debtab)[type_index]);
        edpp_types_used++;
      }
      for (n = 0; n < skipped; ++n) {
        FileLoadSingleEffectType(&discarded, version, flag);
      }

      if (original_flag == 1 || original_flag == 2) {
        i32 index;
        i32 instances = EdFileReadInt();
        if (instances + edpp_instances_used > 512) {
          instances = 512 - edpp_instances_used;
        }
        edpp_num_orphans = 0;
        index = 0;
        for (n = 0; n < instances; ++n) {
          while (edpp_ptls[index].instance_id != -1) {
            ++index;
          }
          edpp_ptls[index].page = (i8)page_index;
          edpp_ptls[index].position.x = EdFileReadFloat();
          edpp_ptls[index].position.y = EdFileReadFloat();
          edpp_ptls[index].position.z = EdFileReadFloat();
          if (version < 7) {
            edpp_ptls[index].rotation_z = 0;
            edpp_ptls[index].rotation_y = 0;
            edpp_ptls[index].emitter_rotation_z = (i16)EdFileReadInt();
            edpp_ptls[index].emitter_rotation_y = (i16)EdFileReadInt();
          } else {
            edpp_ptls[index].rotation_z = EdFileReadShort();
            edpp_ptls[index].rotation_y = EdFileReadShort();
            edpp_ptls[index].emitter_rotation_z = EdFileReadShort();
            edpp_ptls[index].emitter_rotation_y = EdFileReadShort();
          }
          if (version >= 22) {
            edpp_ptls[index].emitter_rotation_x = EdFileReadShort();
          } else {
            edpp_ptls[index].emitter_rotation_x = 0;
          }
          if (version >= 34) {
            edpp_ptls[index].start_offset = EdFileReadFloat();
          } else if (version >= 8) {
            edpp_ptls[index].start_offset = (f32)(EdFileReadInt() / 60.0);
          } else {
            edpp_ptls[index].start_offset = 0.0f;
          }
          EdFileRead(edpp_ptls[index].name, 16);
          edpp_ptls[index].instance_id = 99999;
          edpp_ptls[index].effect_index = LookupDebrisEffectPageOnly(
              edpp_ptls[index].name, (char)page_index);
          if (edpp_ptls[index].effect_index == -1) {
            ++edpp_num_orphans;
          }
          if (version >= 9) {
            edpp_ptls[index].switch_type = EdFileReadInt();
            edpp_ptls[index].switch_id = EdFileReadInt();
            edpp_ptls[index].switch_variable = EdFileReadFloat();
          } else {
            edpp_ptls[index].switch_type = 0;
            edpp_ptls[index].switch_id = -1;
            edpp_ptls[index].switch_variable = 0.0f;
          }
          if (version >= 12) {
            edpp_ptls[index].reflection_rotation_z = EdFileReadShort();
            edpp_ptls[index].reflection_rotation_y = EdFileReadShort();
            edpp_ptls[index].reflection_offset = EdFileReadFloat();
          } else {
            edpp_ptls[index].reflection_rotation_z = 0;
            edpp_ptls[index].reflection_rotation_y = 0;
            edpp_ptls[index].reflection_offset = 0.0f;
          }
          if (version >= 13) {
            edpp_ptls[index].reflection_bounce = EdFileReadFloat();
          } else {
            edpp_ptls[index].reflection_bounce = 0.9f;
          }
          if (version >= 15) {
            edpp_ptls[index].render_group = EdFileReadShort();
          } else {
            edpp_ptls[index].render_group = 0;
          }
          if (version >= 27) {
            edpp_ptls[index].render_priority = EdFileReadUnsignedShort();
            edpp_ptls[index].dynamic_priority = EdFileReadChar();
          } else {
            edpp_ptls[index].render_priority = 20000;
            if (edpp_ptls[index].effect_index != -1) {
              u8 particle_type =
                  ((DEBRIS_INFO **)debtab)[edpp_ptls[index].effect_index]
                      ->particle_type;
              if (particle_type == 2) {
                edpp_ptls[index].render_priority = 40000;
              } else if (particle_type == 3) {
                edpp_ptls[index].render_priority = 30000;
              } else if (particle_type == 0) {
                edpp_ptls[index].render_priority = 20000;
              } else if (particle_type == 7) {
                edpp_ptls[index].render_priority = 10000;
              }
            }
            edpp_ptls[index].dynamic_priority = 0;
          }
          if (version >= 36) {
            edpp_ptls[index].detail_levels = EdFileReadChar();
          } else {
            edpp_ptls[index].detail_levels = 7;
          }
          if (version >= 38) {
            edpp_ptls[index].facing_mode = EdFileReadChar();
            edpp_ptls[index].facing_rotation_x = EdFileReadShort();
            edpp_ptls[index].facing_rotation_y = EdFileReadShort();
          } else {
            edpp_ptls[index].facing_mode = 0;
            edpp_ptls[index].facing_rotation_x = 0;
            edpp_ptls[index].facing_rotation_y = 0;
          }
          ++edpp_instances_used;
        }
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      return page_index;
    }
  }
  EdFileSetReadWrongEndianess(0);
  EdFileClose();
  return -1;
}

i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore);
struct DebKeyView {
  char pad0[0x2d0];
  i32 switch_type;
  i32 switch_id;
  f32 switch_variable;
  i16 refl_z;
  i16 refl_y;
  f32 refl_offset;
  f32 refl_bounce;
  char pad2e8[0x330 - 0x2e8];
};
static __forceinline void DebSetTriggerInline(i32 id, i32 type, i32 switch_id,
                                              f32 variable) {
  if (id != -1) {
    ((DebKeyView *)debkeydata)[id].switch_type = type;
    ((DebKeyView *)debkeydata)[id].switch_id = switch_id;
    ((DebKeyView *)debkeydata)[id].switch_variable = variable;
  }
}

static __forceinline void DebReflectionInline(i32 id, i16 z, i16 y, f32 offset,
                                              f32 bounce) {
  if (id != -1) {
    ((DebKeyView *)debkeydata)[id].refl_z = z;
    ((DebKeyView *)debkeydata)[id].refl_y = y;
    ((DebKeyView *)debkeydata)[id].refl_offset = offset;
    ((DebKeyView *)debkeydata)[id].refl_bounce = bounce;
  }
}

// FUNCTION: LEGOBATMAN 0x005813b0
void FUN_005813b0(void) {
  for (i32 i = 0; i < 512; i++) {
    if (edpp_ptls[i].instance_id == -1) {
      continue;
    }
    edpp_ptls[i].instance_id = -1;
    edpp_ptls[i].effect_index =
        LookupDebrisEffectPageIgnore(edpp_ptls[i].name, 0, 0);
    AddDebrisEffect(&edpp_ptls[i].instance_id, edpp_ptls[i].effect_index,
                    edpp_ptls[i].position.x, edpp_ptls[i].position.y,
                    edpp_ptls[i].position.z);
    if (edpp_ptls[i].instance_id != -1) {
      debkeydata[edpp_ptls[i].instance_id].runtime_created = 0;
      DebrisOrientation(edpp_ptls[i].instance_id, edpp_ptls[i].rotation_z,
                        edpp_ptls[i].rotation_y);
      DebrisEmitterOrientation(
          edpp_ptls[i].instance_id, edpp_ptls[i].emitter_rotation_z,
          edpp_ptls[i].emitter_rotation_y, edpp_ptls[i].emitter_rotation_x);
      DebrisStartOffsetEx(&debkeydata[edpp_ptls[i].instance_id],
                          edpp_ptls[i].start_offset);
      DebSetTriggerInline(edpp_ptls[i].instance_id, edpp_ptls[i].switch_type,
                          edpp_ptls[i].switch_id, edpp_ptls[i].switch_variable);
      DebReflectionInline(
          edpp_ptls[i].instance_id, edpp_ptls[i].reflection_rotation_z,
          edpp_ptls[i].reflection_rotation_y, edpp_ptls[i].reflection_offset,
          edpp_ptls[i].reflection_bounce);
      DebrisSetFacing(edpp_ptls[i].instance_id, edpp_ptls[i].facing_mode,
                      edpp_ptls[i].facing_rotation_x,
                      edpp_ptls[i].facing_rotation_y);
      if (edpp_ptls[i].instance_id != -1) {
        debkeydata[edpp_ptls[i].instance_id].render_group =
            edpp_ptls[i].render_group;
      }
      DebrisSetRoomID(edpp_ptls[i].instance_id,
                      EdppPageScenes[edpp_ptls[i].page]);
    } else {
      edpp_ptls[i].instance_id = 99999;
    }
    g_unk00a0fa1c[edpp_ptls[i].page] = 1;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581590
void edppStartSingleEffect(i32 index) {
  if (edpp_ptls[index].instance_id != -1) {
    return;
  }
  AddDebrisEffect(&edpp_ptls[index].instance_id, edpp_ptls[index].effect_index,
                  edpp_ptls[index].position.x, edpp_ptls[index].position.y,
                  edpp_ptls[index].position.z);
  if (edpp_ptls[index].instance_id == -1) {
    return;
  }
  debkeydata[edpp_ptls[index].instance_id].runtime_created = 0;
  DebrisOrientation(edpp_ptls[index].instance_id, edpp_ptls[index].rotation_z,
                    edpp_ptls[index].rotation_y);
  DebrisEmitterOrientation(
      edpp_ptls[index].instance_id, edpp_ptls[index].emitter_rotation_z,
      edpp_ptls[index].emitter_rotation_y, edpp_ptls[index].emitter_rotation_x);
  DebrisStartOffsetEx(&debkeydata[edpp_ptls[index].instance_id],
                      edpp_ptls[index].start_offset);
  DebrisSetTrigger(edpp_ptls[index].instance_id, edpp_ptls[index].switch_type,
                   edpp_ptls[index].switch_id,
                   edpp_ptls[index].switch_variable);
  DebrisReflectionOrientation(
      edpp_ptls[index].instance_id, edpp_ptls[index].reflection_rotation_z,
      edpp_ptls[index].reflection_rotation_y,
      edpp_ptls[index].reflection_offset, edpp_ptls[index].reflection_bounce);
  DebrisSetFacing(edpp_ptls[index].instance_id, edpp_ptls[index].facing_mode,
                  edpp_ptls[index].facing_rotation_x,
                  edpp_ptls[index].facing_rotation_y);
  if (edpp_ptls[index].instance_id != -1) {
    debkeydata[edpp_ptls[index].instance_id].render_group =
        edpp_ptls[index].render_group;
  }
  DebrisSetRoomID(edpp_ptls[index].instance_id,
                  EdppPageScenes[edpp_ptls[index].page]);
  debkeydata[edpp_ptls[index].instance_id].orientation_flags =
      (u8)edpp_ptls[index].detail_levels;
}

#define EDPP_SHELVED 99999

void DebFreeInstantly(i32 *);

i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore);
void DebFree(i32 *);
extern i32 g_unk00a29564;

struct Unk581730Eff {
  char pad0[0x34];
  f32 f34;
  f32 f38;
};

// STUB: LEGOBATMAN 0x00581730
void FUN_00581730(i32 count) {
  i32 i;
  i32 end;
  if (count < 1) {
    i = 0;
    end = 0x200;
  } else {
    i = g_unk00a29564;
    end = i + count;
    if (end >= 0x200) {
      end = 0x200;
      g_unk00a29564 = 0;
    } else {
      g_unk00a29564 = end;
    }
  }
  for (; i < end; i++) {
    if (edpp_ptls[i].instance_id != -1 &&
        g_unk00a0fa1c[edpp_ptls[i].page] != 0 &&
        edpp_ptls[i].effect_index != -1 &&
        ((i32 *)debtab)[edpp_ptls[i].effect_index] != 0) {
      Unk581730Eff *e = 0;
      f32 dist = 0.0f;
      if (g_unk009e8954[edpp_ptls[i].page] != 0) {
        if (Unk_a28c9c_camera != 0) {
          dist = NuVecDist(&edpp_ptls[i].position, Unk_a28c9c_camera, 0);
        }
        e = ((Unk581730Eff **)debtab)[edpp_ptls[i].effect_index];
      }
      if (edpp_ptls[i].instance_id == 99999) {
        if (g_unk009e8954[edpp_ptls[i].page] == 0 ||
            (dist >= e->f34 && !(e->f38 > 0.0f && dist > e->f38))) {
          edpp_ptls[i].instance_id = -1;
          edppStartSingleEffect(i);
          if (edpp_ptls[i].instance_id == -1) {
            edpp_ptls[i].instance_id = 99999;
          }
        }
      } else if (g_unk009e8954[edpp_ptls[i].page] != 0) {
        if (dist < e->f34 || (e->f38 > 0.0f && e->f38 < dist)) {
          DebFree(&edpp_ptls[i].instance_id);
          edpp_ptls[i].instance_id = 99999;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005818d0
void FUN_005818d0(i32 page) {
  for (i32 i = 0; i < 512; i++) {
    if (edpp_ptls[i].instance_id != -1 && edpp_ptls[i].page == (i8)page) {
      edpp_ptls[i].effect_index =
          LookupDebrisEffectPageIgnore(edpp_ptls[i].name, page, 0);
    }
  }
  g_unk00a0fa1c[(i8)page] = 1;
  FUN_00581730(-1);
}

// GLOBAL: LEGOBATMAN 0x009e8954
extern i32 g_unk009e8954[];
// GLOBAL: LEGOBATMAN 0x009e89a8
extern i32 g_unk009e89a8;

// FUNCTION: LEGOBATMAN 0x00581930
void Unk_00581930(i32 page) {
  g_unk009e8954[(i8)page] = 1;
  g_unk009e89a8 = 1;
  FUN_005818d0(page);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581960
void edppPtlShelve(i32 index) {
  if (edpp_ptls[index].instance_id != -1 &&
      edpp_ptls[index].instance_id != EDPP_SHELVED) {
    DebFreeInstantly(&edpp_ptls[index].instance_id);
    edpp_ptls[index].instance_id = EDPP_SHELVED;
  }
}

extern i32 edpp_instances_used;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005819a0
void edppPtlDestroy(i32 index) {
  if (edpp_ptls[index].instance_id != -1) {
    if (edpp_ptls[index].instance_id != EDPP_SHELVED) {
      DebFreeInstantly(&edpp_ptls[index].instance_id);
    }
    --edpp_instances_used;
    edpp_ptls[index].instance_id = -1;
  }
}

extern i32 g_unk009eae90;
extern i32 g_unk00a29558;
void FUN_0055dab0(void *effect);

struct Unk5819e0Eff {
  char pad0[0x11];
  i8 page;
};
extern i32 EDPP_MAX_TYPES;

// FUNCTION: LEGOBATMAN 0x005819e0
void FUN_005819e0(i8 page) {
  g_unk00a0fa1c[page] = 0;
  g_unk009e8954[page] = 0;
  g_unk009e89a8 = 0;
  for (i32 i = 0; i < 8; i++) {
    if (g_unk009e8954[i] != 0) {
      g_unk009e89a8 = 1;
      break;
    }
  }
  for (i32 i = 0; i < 512; i++) {
    if (edpp_ptls[i].instance_id != -1 && edpp_ptls[i].instance_id != 99999) {
      if (edpp_ptls[i].page == page) {
        DebFreeInstantly(&edpp_ptls[i].instance_id);
        edpp_ptls[i].instance_id = 99999;
      } else if (edpp_ptls[i].effect_index > 0 &&
                 ((Unk5819e0Eff **)debtab)[edpp_ptls[i].effect_index] != 0 &&
                 ((Unk5819e0Eff **)debtab)[edpp_ptls[i].effect_index]->page ==
                     page) {
        DebFreeInstantly(&edpp_ptls[i].instance_id);
        edpp_instances_used--;
        edpp_ptls[i].instance_id = -1;
      }
    }
  }
  for (i32 e = 1; e < EDPP_MAX_TYPES; e++) {
    if (((Unk5819e0Eff **)debtab)[e] != 0 &&
        ((Unk5819e0Eff **)debtab)[e]->page == page) {
      for (i32 k = 0; k < g_unk00a28cb0; k++) {
        if (debkeydata[k].effect_index == e) {
          i32 key = k;
          DebFreeInstantly(&key);
        }
      }
      FUN_0055dab0(debtab[e]);
    }
  }
}

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

struct PageFreeLock {
  char pad0[0x13];
  char disabled;
  char pad14[0x428 - 0x14];
};
struct PageFreeEff {
  char pad0[0x11];
  i8 page;
  char pad12[0x2a8 - 0x12];
  i32 slot;
};
struct PageFreeKey {
  char pad0[0x182];
  i16 effect_index;
  char pad184[0x330 - 0x184];
};
extern i32 edpp_page_used[8];
extern i32 g_unk00a28cb4;
extern PageFreeEff **g_pf_debtab;
extern PageFreeLock *g_pf_lock;
extern PageFreeKey *g_pf_keys;
extern i32 g_unk009eaeec;
extern i32 *g_unk00a28cac;

// FUNCTION: LEGOBATMAN 0x00581b20
void FUN_00581b20(i8 page) {
  i32 i;
  i32 k;
  i32 key;
  g_unk00a0fa1c[page] = 0;
  edpp_page_used[page] = 0;
  for (i = 0; i < 512; i++) {
    if (edpp_ptls[i].page == page && edpp_ptls[i].instance_id != -1) {
      if (edpp_ptls[i].instance_id != 99999) {
        DebFreeInstantly(&edpp_ptls[i].instance_id);
      }
      g_unk00a29550--;
      edpp_ptls[i].instance_id = -1;
    }
  }
  for (i = 1; i < g_unk00a28cb4; i++) {
    if (g_pf_debtab[i] != 0 && g_pf_debtab[i]->page == page) {
      if (g_pf_lock[i].disabled != 0) {
        do {
          Sleep(1);
        } while (g_pf_lock[i].disabled != 0);
      }
      g_pf_lock[i].disabled = 1;
      for (k = 0; k < g_unk00a28cb0; k++) {
        if (g_pf_keys[k].effect_index == i) {
          key = k;
          DebFreeInstantly(&key);
        }
      }
      FUN_0055dab0(g_pf_debtab[i]);
      if (g_pf_debtab[i]->slot != 0) {
        g_unk009eaeec--;
        g_unk00a28cac[g_unk009eaeec] = g_pf_debtab[i]->slot;
        g_pf_debtab[i]->slot = 0;
      }
      g_pf_debtab[i] = 0;
      g_unk00a29558--;
      g_pf_lock[i].disabled = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00581ca0
void FUN_00581ca0(i32 a) {
  if (edpp_ptls[g_unk009eae90].effect_index == a) {
    g_unk009eae90 = -1;
  }
  FUN_0055dab0(debtab[a]);
  i32 page = LookupDebrisEffectPageIgnore((char *)debtab[a], 1, a);
  for (i32 i = 0; i < 512; i++) {
    if (edpp_ptls[i].effect_index == a) {
      if (page == -1) {
        if (edpp_ptls[i].instance_id != page) {
          if (edpp_ptls[i].instance_id != EDPP_SHELVED) {
            DebFreeInstantly(&edpp_ptls[i].instance_id);
          }
          edpp_instances_used--;
          edpp_ptls[i].instance_id = -1;
        }
      } else {
        i32 id = edpp_ptls[i].instance_id;
        if (id != -1 && id != EDPP_SHELVED) {
          debkeydata[id].effect_index = (i16)page;
        }
        edpp_ptls[i].effect_index = page;
      }
    }
  }
  for (i32 i = 0; i < g_unk00a28cb0; i++) {
    if (debkeydata[i].effect_index == a) {
      if (page == -1) {
        i32 k = i;
        DebFreeInstantly(&k);
      } else {
        debkeydata[i].effect_index = (i16)page;
      }
    }
  }
  debtab[a] = 0;
  g_unk00a29558--;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581dd0
void *terraininit(i32 level_num, void *buffer, void *buffer_end, i32 options,
                  char *path, void *scene, i32 group) {
  return TerrainInitEx(level_num, buffer, buffer_end, options, path, scene,
                       group, 0x1000, 0xc00, 0x100);
}

void NewTerrainScaleYMask(NUVEC *, NUVEC *, u8 *, i32, f32, f32, f32, i32, i32,
                          i32);

struct TpPlatform {
  NUMTX previous_matrix; // 0x00
  NUMTX *scene_object;   // 0x40
  char pad44[0x6c - 0x44];
};
struct TpTerrain {
  char pad0[0x68];
  TpPlatform *platforms; // 0x68
  char pad6c[0x154 - 0x6c];
  i32 removed_platform_count; // 0x154
  i16 removed_platforms[1];   // 0x158
  char pad15a[0xa48c - 0x15a];
  i32 max_platforms; // 0xa48c
};
extern struct TERRAIN_SET *CurrentTerrain;
#define CT ((TpTerrain *)CurrentTerrain)
// GLOBAL: LEGOBATMAN 0x00a0fa4c
static i32 curPickInst;
// GLOBAL: LEGOBATMAN 0x009f78f0
static i32 curSphereter;
extern "C" i32 DeletePlatinst(i32 index);

// FUNCTION: LEGOBATMAN 0x00581e10
void TerrainPlatformOldUpdate(void) {
  i32 i;
  i32 j;
  if (CurrentTerrain == NULL) {
    return;
  }
  curPickInst = 0;
  for (i = 0; i < CT->removed_platform_count; ++i) {
    DeletePlatinst(CT->removed_platforms[i]);
  }
  CT->removed_platform_count = 0;
  curSphereter = 0;
  for (j = 0; j < CT->max_platforms; ++j) {
    if (CT->platforms[j].scene_object != NULL) {
      CT->platforms[j].previous_matrix = *CT->platforms[j].scene_object;
    }
  }
}

// Local views of terrain.c's types for NewTerrainScaleYMask.
struct SyShape {
  char pad0[0x48];
  NUVEC normals[2]; // 0x48
  u8 material[2];   // 0x60
  u8 flags;         // 0x62
  u8 normal_flags;  // 0x63
};
struct SyQuery {
  u32 flags;                      // 0x00
  NUVEC start_position;           // 0x04
  NUVEC start_movement;           // 0x10
  NUVEC position;                 // 0x1c
  NUVEC movement;                 // 0x28
  u8 scan_result;                 // 0x34
  u8 shape_adjusted;              // 0x35
  i16 object_index;               // 0x36
  f32 radius;                     // 0x38
  f32 horizontal_movement_length; // 0x3c
  u8 *hit_flags;                  // 0x40
  char pad44[0x50 - 0x44];
  f32 collision_radius;         // 0x50
  f32 collision_radius_sq;      // 0x54
  f32 inverse_collision_radius; // 0x58
  f32 object_scale;             // 0x5c
  f32 object_scale_sq;          // 0x60
  f32 inverse_object_scale;     // 0x64
  f32 inverse_object_scale_sq;  // 0x68
  i16 terrain_group_index;      // 0x6c
  char pad6e[0x88 - 0x6e];
  u8 hit_type; // 0x88
  char pad89[0x8c - 0x89];
  void *scan_list;  // 0x8c
  SyShape *surface; // 0x90
  char pad94[0x98 - 0x94];
  f32 hit_time;                   // 0x98
  f32 unclamped_hit_time;         // 0x9c
  f32 separation_epsilon;         // 0xa0
  f32 compare_epsilon;            // 0xa4
  NUVEC movement_normal;          // 0xa8
  NUVEC impact_normal;            // 0xb4
  NUVEC platform_position;        // 0xc0
  NUVEC platform_normal;          // 0xcc
  NUVEC previous_movement_normal; // 0xd8
  char pade4[0x148 - 0xe4];
  i16 scan_list_storage[(0x948 - 0x148) / 2]; // 0x148
};
struct SyGroup {
  char pad0[0x2c];
  i32 chunk_type;  // 0x2c
  i16 scene_index; // 0x30
  i16 field_0x32;
  f32 radius; // 0x34
};
struct SyPlatform {
  NUMTX previous_matrix; // 0x00
  NUMTX *scene_object;   // 0x40
  char pad44[0x48 - 0x44];
  i16 terrain_group_index; // 0x48
  char pad4a[0x4c - 0x4a];
  u32 rotating : 1; // 0x4c
  u32 hit : 1;
  char pad50[0x6c - 0x50];
};
struct SyTrackSlot {
  void *id;
  i16 platform_index; // 0x04
  u8 flags;           // 0x06
  u8 pad7;
  i16 platform_contact_state; // 0x08
  i16 wall_contact_state;     // 0x0a
  NUVEC impact_normal;        // 0x0c
};
struct SyImpactRecord {
  NUVEC position;
  NUVEC normal;    // 0x0c
  u8 material[2];  // 0x18
  u8 flags;        // 0x1a
  u8 normal_flags; // 0x1b
};
struct SyTerrain {
  SyGroup *groups; // 0x00
  char pad4[0x68 - 4];
  SyPlatform *platforms; // 0x68
  char pad6c[0x198 - 0x6c];
  SyTrackSlot track_slots[64]; // 0x198
};
struct SyLastImpact {
  NUVEC position;
  f32 hit_type;
};
#define SY_TERRAIN ((SyTerrain *)CurrentTerrain)

// The statics below are terrain.c's; static here too because the original
// keeps TerI in a register across the float stores, which an extern blocks.
// GLOBAL: LEGOBATMAN 0x009e9564
static SyQuery *TerI;
// GLOBAL: LEGOBATMAN 0x00a0f7e8
static SyShape TerrPolyInfo;
// Not static: the original keeps the TerrImpactPos loads below its store.
// GLOBAL: LEGOBATMAN 0x009e9530
extern i16 TerrImpact;
// GLOBAL: LEGOBATMAN 0x009f7800
static i32 plathitid;
// GLOBAL: LEGOBATMAN 0x009f7a54
static i32 TerrPolyObj;
// GLOBAL: LEGOBATMAN 0x00a0f9c8
static SyShape *TerrPoly;
// GLOBAL: LEGOBATMAN 0x009e894f
static u8 TerrWallInfo;
// GLOBAL: LEGOBATMAN 0x009e9538
static i32 PlatCrush;
// GLOBAL: LEGOBATMAN 0x009e89c4
extern i32 terrhitflags;
// GLOBAL: LEGOBATMAN 0x00a28b08
static i16 castnum;
// GLOBAL: LEGOBATMAN 0x00a29578
static SyImpactRecord *TerImpactData;
// GLOBAL: LEGOBATMAN 0x00a0fa40
static i32 *TerImpactDataCount;
// GLOBAL: LEGOBATMAN 0x00a0fa3c
static i32 TerImpactDataMax;
// GLOBAL: LEGOBATMAN 0x009eaee8
static u8 TerrWallTab[4];
// GLOBAL: LEGOBATMAN 0x009eae94
extern "C" NUVEC TerrWallNorm;
// GLOBAL: LEGOBATMAN 0x00a0f7d0
static SyLastImpact TerrLastImpact;
// GLOBAL: LEGOBATMAN 0x00a0f8c8
static SyTrackSlot *CurTrackInfo;
// GLOBAL: LEGOBATMAN 0x00a0fa48
static SyShape **TerrOverRideScan;
// GLOBAL: LEGOBATMAN 0x009e8980
static i32 platinrange;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" NUVEC ShadNorm;
// GLOBAL: LEGOBATMAN 0x00a0f8c0
static i32 TerrShapeAdjCnt;
// GLOBAL: LEGOBATMAN 0x00a0f874
static f32 wallover;
// GLOBAL: LEGOBATMAN 0x009e81b8
extern NUVEC TerrImpactPos;
// GLOBAL: LEGOBATMAN 0x00a0fa10
extern NUVEC TerrImpactNormal;

extern "C" void *NuScratchAlloc32(i32 size);
extern "C" void NuScratchRelease(void);
void ScanTerrain(i32 scan_type, i32 terrain_mask, i32 scan_flags);
i32 PlatformChecks(i32 count, NUVEC *movement);
extern "C" void DerotateMovementVector(void);
extern "C" i32 HitTerrain(void);
extern "C" void TerrainImpactNorm(void);
extern "C" void StorePlatImpact(void);
// Stand-in for 0x0056fcb0 (lives in gameapi/gamelib/terrain.c): its visible
// body lets NewTerrainScaleYMask keep TerI in esi across the call.
__declspec(noinline) static void NewTerrStoreAnyInfo(void) {
  SyQuery *query = TerI;
  if (query->surface == NULL || query->terrain_group_index == -1)
    return;
  if (query->surface->material[0] != 0)
    TerrPolyInfo.material[0] = query->surface->material[0];
  if (query->surface->material[1] != 0)
    TerrPolyInfo.material[1] = query->surface->material[1];
  if (query->surface->flags != 0)
    TerrPolyInfo.flags = query->surface->flags;
  if (query->surface->normal_flags != 0)
    TerrPolyInfo.normal_flags = query->surface->normal_flags;
}
i32 TerrainPlatformEmbedded(NUVEC *movement);
extern "C" i32 TerrShapeSideStep(NUVEC *position, NUVEC *movement,
                                 u8 *hit_flags);
// GLOBAL: LEGOBATMAN 0x00a0f870
static f32 TerrWallDeflectYScale;
// The five functions below are stand-ins for TerrainImpact's callees (they
// live in gameapi/gamelib/terrain.c): an extern call there would make TerI
// look clobbered to NewTerrainScaleYMask.
__declspec(noinline) static SyTrackSlot *SyAllocTerrId(void) {
  SyTerrain *terrain = SY_TERRAIN;
  i32 i;
  if (terrain == NULL)
    return NULL;
  for (i = 0; i < 64; i++) {
    if (terrain->track_slots[i].id == NULL)
      return &terrain->track_slots[i];
  }
  return NULL;
}
// SyFullDeflect and SyPlatformConnect are not static: a register convention
// would change PlatformChecks' pushes.
__declspec(noinline) void SyFullDeflect(NUVEC *normal, NUVEC *movement,
                                        NUVEC *result) {
  f32 deflection = (-movement->y * normal->y) + (-movement->x * normal->x) +
                   (-movement->z * normal->z) + 0.0003f;
  result->x = normal->x * deflection + movement->x;
  result->y = normal->y * deflection + movement->y;
  result->z = normal->z * deflection + movement->z;
}
__declspec(noinline) static void
SyFullDeflectSmallY(NUVEC *normal, NUVEC *movement, NUVEC *result) {
  f32 deflection = (-movement->y * normal->y) + (-movement->x * normal->x) +
                   (-movement->z * normal->z) + 0.0003f;
  result->x = normal->x * deflection + movement->x;
  result->y = normal->y * deflection * TerrWallDeflectYScale + movement->y;
  result->z = normal->z * deflection + movement->z;
}
__declspec(noinline) static void SyTerrainMoveImpactData(void) {
  SyQuery *query = TerI;
  switch (query->hit_type) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
    if (query->terrain_group_index != -1) {
      NewTerrStoreAnyInfo();
      TerrPoly = &TerrPolyInfo;
      TerrPolyObj = query->terrain_group_index;
    }
    break;
  }
}
__declspec(noinline) void SyPlatformConnect(char *track_id,
                                            NUVEC *position_delta,
                                            NUVEC *movement_delta,
                                            i32 platform_index) {
  if (CurTrackInfo != NULL) {
    CurTrackInfo->flags |= 1;
    CurTrackInfo->platform_index = (i16)platform_index;
    CurTrackInfo->platform_contact_state = 4;
  } else {
    CurTrackInfo = SyAllocTerrId();
    if (CurTrackInfo != NULL) {
      CurTrackInfo->id = track_id;
      CurTrackInfo->flags |= 1;
      CurTrackInfo->platform_index = (i16)platform_index;
      CurTrackInfo->platform_contact_state = 4;
      position_delta->y = 0.0f;
      movement_delta->y = 0.0f;
    }
  }
  castnum = SY_TERRAIN->platforms[platform_index].terrain_group_index;
}
// Stand-in for 0x00570060 (lives in gameapi/gamelib/terrain.c): its visible
// body lets NewTerrainScaleYMask keep TerI in esi across the calls.
__declspec(noinline) static void TerrainImpact(NUVEC *position, NUVEC *movement,
                                               u8 *hit_flags) {
  f32 walkable_normal_y = 0.0f;
  SyTrackSlot *track;
  SyQuery *query;
  SyTerrainMoveImpactData();

  query = TerI;
  if (query->hit_type != 0) {
    SyShape *surface = query->surface;
    if (surface != NULL) {
      walkable_normal_y = query->movement_normal.x * surface->normals[0].x +
                          query->movement_normal.y * surface->normals[0].y +
                          query->movement_normal.z * surface->normals[0].z;
    } else {
      walkable_normal_y = 0.707f;
    }

    if (query->terrain_group_index != -1 &&
        SY_TERRAIN->groups[query->terrain_group_index].chunk_type == 1) {
      if ((query->hit_type & 15) > 1 && walkable_normal_y < (f64)0.95f) {
        walkable_normal_y = 0.98f;
      } else {
        walkable_normal_y = 0.707f;
      }
    } else if (query->shape_adjusted != 0) {
      walkable_normal_y = 1.1f;
    } else {
      walkable_normal_y = -1.1f;
    }

    if (query->terrain_group_index >= 0 &&
        ((surface->normal_flags >> 2) & 0x1f) == 1) {
      query->position.x += query->movement_normal.x * (f64)0.0015f;
      query->position.z += query->movement_normal.z * (f64)0.0015f;
      walkable_normal_y = 1.1f;
    }
    if (wallover != 0.0f) {
      walkable_normal_y = wallover;
    }
  }

  switch (query->hit_type) {
  case 0:
    hit_flags[0] = 0;
    position->x = query->movement.x + query->position.x;
    position->y =
        (query->movement.y + query->position.y) * query->object_scale -
        query->collision_radius * query->object_scale;
    position->z = query->movement.z + query->position.z;
    query->flags &= ~1u;
    break;
  case 2:
  case 3:
  case 4:
    if (!(query->terrain_group_index >= 0 &&
          ((query->surface->normal_flags >> 2) & 0x1f) == 1)) {
      walkable_normal_y = 0.707f;
    }
  case 1:
    query->hit_time -= query->separation_epsilon;
    if (query->hit_time < 0.0f) {
      query->hit_time = 0.0f;
    }

    query->position.x += TerI->movement.x * query->hit_time;
    query->position.y += query->movement.y * query->hit_time;
    query->position.z += query->movement.z * query->hit_time;
    query->movement.x -= query->movement.x * query->hit_time;
    query->movement.y -= query->movement.y * query->hit_time;
    query->movement.z -= query->movement.z * query->hit_time;

    if (query->impact_normal.y < walkable_normal_y) {
      hit_flags[0] = 0;
      terrhitflags |= 1;
      if (!(query->terrain_group_index != -1 &&
            SY_TERRAIN->groups[query->terrain_group_index].chunk_type == 1)) {
        terrhitflags |= 16;
      }

      query->position.x += query->movement_normal.x * (f64)0.0006f;
      query->position.z += query->movement_normal.z * (f64)0.0006f;
      query->movement.x += query->movement_normal.x * (f64)0.0006f;
      query->movement.z += query->movement_normal.z * (f64)0.0006f;
      movement->x += query->movement_normal.x * (f64)0.0009f;
      movement->z += query->movement_normal.z * (f64)0.0009f;

      SyFullDeflect(&query->movement_normal, &query->movement,
                    &query->movement);
      SyFullDeflectSmallY(&query->impact_normal, movement, movement);

      track = CurTrackInfo;
      if (track == NULL) {
        track = SyAllocTerrId();
        CurTrackInfo = track;
        track->id = query->hit_flags;
        track->flags = 0;
        track->platform_index = 0;
        track->platform_contact_state = 0;
      }
      track->wall_contact_state = 4;
      track->impact_normal = query->impact_normal;
      TerrWallNorm = query->impact_normal;
    } else {
      SyFullDeflect(&query->movement_normal, &query->movement,
                    &query->movement);
      SyFullDeflect(&query->impact_normal, movement, movement);

      terrhitflags |= 2;
      hit_flags[0] = 1;
      hit_flags[1] = 1;
      query->position.y += query->movement_normal.y * (f64)0.0003f;

      if (query->terrain_group_index != -1 &&
          SY_TERRAIN->groups[query->terrain_group_index].chunk_type == 1) {
        SY_TERRAIN
            ->platforms[SY_TERRAIN->groups[query->terrain_group_index]
                            .scene_index]
            .hit = 1;
      }
    }
    query->flags &= ~1u;
    break;
  case 18:
  case 19:
  case 20:
    walkable_normal_y = 0.707f;
  case 17: {
    NUVEC response_normal = query->movement_normal;
    if ((query->flags & 1) != 0) {
      if (response_normal.x * query->previous_movement_normal.x +
              response_normal.y * query->previous_movement_normal.y +
              response_normal.z * query->previous_movement_normal.z <
          0.0) {
        NUVEC corrected_normal;
        f32 correction_alignment;
        SyFullDeflect(&response_normal, &query->previous_movement_normal,
                      &corrected_normal);
        correction_alignment = corrected_normal.x * response_normal.x +
                               corrected_normal.y * response_normal.y +
                               corrected_normal.z * response_normal.z;
        if (correction_alignment > 0.25f) {
          response_normal.x = corrected_normal.x / correction_alignment;
          response_normal.y = corrected_normal.y / correction_alignment;
          response_normal.z = corrected_normal.z / correction_alignment;
        }
      }
    }

    if (query->impact_normal.y < walkable_normal_y) {
      f64 contact_push = (f64)0.0035f - query->unclamped_hit_time * (f64)1.05f;
      f64 movement_push;
      query->position.x += response_normal.x * contact_push;
      query->position.y += response_normal.y * contact_push;
      query->position.z += response_normal.z * contact_push;
      movement_push = (f64)0.0035f - query->unclamped_hit_time * (f64)0.35f;
      query->movement.x += response_normal.x * movement_push;
      query->movement.y += response_normal.y * movement_push;
      query->movement.z += response_normal.z * movement_push;
      hit_flags[0] = 1;

      SyFullDeflect(&response_normal, &query->movement, &query->movement);
      SyFullDeflectSmallY(&query->impact_normal, movement, movement);

      track = CurTrackInfo;
      if (track == NULL) {
        track = SyAllocTerrId();
        CurTrackInfo = track;
        track->id = query->hit_flags;
        track->flags = 0;
        track->platform_index = 0;
        track->platform_contact_state = 0;
      }
      track->wall_contact_state = 4;
      track->impact_normal = query->impact_normal;
    } else {
      f64 contact_push;
      contact_push = (f64)0.0035f - query->unclamped_hit_time * (f64)1.05f;
      query->position.x += response_normal.x * contact_push;
      query->position.y += response_normal.y * contact_push;
      query->position.z += response_normal.z * contact_push;
      query->position.y += response_normal.y * (f64)0.01f;
      query->movement.y += response_normal.y * (f64)0.01f;

      SyFullDeflect(&response_normal, &query->movement, &query->movement);
      SyFullDeflect(&query->impact_normal, movement, movement);
    }
    query->flags |= 1;
    query->previous_movement_normal = query->movement_normal;
    break;
  }
  }

  if (query->hit_type != 0 && query->hit_type < 16 &&
      (query->terrain_group_index != -1 &&
       SY_TERRAIN->groups[query->terrain_group_index].chunk_type == 1) &&
      query->impact_normal.y >= walkable_normal_y) {
    SyPlatformConnect(
        (char *)query->hit_flags, &query->movement, movement,
        SY_TERRAIN->groups[query->terrain_group_index].scene_index);
  }

  if (TerImpactData != NULL && *TerImpactDataCount < TerImpactDataMax &&
      query->hit_type != 0) {
    TerImpactData[*TerImpactDataCount].position.x =
        query->position.x - query->movement_normal.x * query->collision_radius;
    TerImpactData[*TerImpactDataCount].position.y =
        (query->position.y -
         query->movement_normal.y * query->collision_radius) *
        query->object_scale;
    TerImpactData[*TerImpactDataCount].position.z =
        query->position.z - query->movement_normal.z * query->collision_radius;
    TerImpactData[*TerImpactDataCount].normal = query->movement_normal;
    if (TerI->surface != NULL) {
      TerImpactData[*TerImpactDataCount].material[0] =
          TerI->surface->material[0];
      TerImpactData[*TerImpactDataCount].material[1] =
          TerI->surface->material[1];
      TerImpactData[*TerImpactDataCount].flags = TerI->surface->flags;
      TerImpactData[*TerImpactDataCount].normal_flags =
          TerI->surface->normal_flags;
    } else if (TerrWallInfo != 0) {
      TerImpactData[*TerImpactDataCount].material[0] = TerrWallTab[0];
      TerImpactData[*TerImpactDataCount].material[1] = TerrWallTab[1];
      TerImpactData[*TerImpactDataCount].flags = 0;
      TerImpactData[*TerImpactDataCount].normal_flags = 0;
    }
    ++*TerImpactDataCount;
  }
}
// Takes the stand-in's address so it keeps the original's stack convention.
void *Unk_AddrUser_00570060(void) { return (void *)TerrainImpact; }

static inline SyTrackSlot *SyScanTerrId(void *id) {
  i32 i;
  if (CurrentTerrain == NULL)
    return NULL;
  for (i = 0; i < 64; i++) {
    if (SY_TERRAIN->track_slots[i].id == id)
      return &SY_TERRAIN->track_slots[i];
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x0095df74
static f32 TerConTol = 0.1f;
// GLOBAL: LEGOBATMAN 0x009f7a58
extern NUMTX tertempmat;
// GLOBAL: LEGOBATMAN 0x009e956c
extern nuvec4_s tertempvec4;

extern "C" void FullDeflect(NUVEC *normal, NUVEC *movement, NUVEC *result);
extern "C" i32 FullDeflectTest(NUVEC *normal, NUVEC *movement, NUVEC *result);
extern "C" void PlatformConnect(char *track_id, NUVEC *position_delta,
                                NUVEC *movement_delta, i32 platform_index);
extern "C" i32 TerrainImpactPlatform(u8 *hit_flags);
extern "C" i32 TerrainPlatformMoveCheck(NUVEC *position, NUVEC *normal,
                                        i32 platform_index, i32 resolve_impact,
                                        i32 keep_embedded_disabled);
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m);

// Stand-in for 0x0056f9e0 (lives in gameapi/gamelib/terrain.c): its visible
// body lets PlatformChecks keep TerI in ebx across the call.
__declspec(noinline) i32 SyFullDeflectTest(NUVEC *normal, NUVEC *movement,
                                           NUVEC *result) {
  f32 deflection = (-movement->y * normal->y) + (-movement->x * normal->x) +
                   (-movement->z * normal->z) + 0.0003f;
  result->x = normal->x * deflection + movement->x;
  result->y = normal->y * deflection + movement->y;
  result->z = normal->z * deflection + movement->z;
  return deflection > 0.0f;
}

// Stand-in for 0x005708d0 (lives in gameapi/gamelib/terrain.c): its visible
// body shows PlatformChecks that the flag bytes do not escape, so their slot
// is shared.
__declspec(noinline) i32 SyTerrainImpactPlatform(u8 *hit_flags) {
  SyTerrainMoveImpactData();

  switch (TerI->hit_type) {
  case 0:
    hit_flags[0] = 0;
    TerI->position.x += TerI->movement.x;
    TerI->position.y += TerI->movement.y;
    TerI->position.z += TerI->movement.z;
    return 0;
  case 1:
  case 2:
  case 3:
  case 4:
    TerI->hit_time -= TerI->separation_epsilon;
    if (TerI->hit_time < 0.0f) {
      TerI->hit_time = 0.0f;
    }

    TerI->position.x += TerI->movement.x * TerI->hit_time;
    TerI->position.y += TerI->movement.y * TerI->hit_time;
    TerI->position.z += TerI->movement.z * TerI->hit_time;

    if (TerI->impact_normal.y < 0.707f) {
      hit_flags[0] = 0;
      return 0;
    }

    hit_flags[0] = 1;
    hit_flags[1] = 1;
    TerI->position.y += TerI->movement_normal.y * 0.004f;
    return 0;
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
    return 1;
  }
  return 1;
}

static f32 DebrisFabs(f32 f) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

// FUNCTION: LEGOBATMAN 0x00581ec0
i32 PlatformChecks(i32 count, NUVEC *movement) {
  if (TerI->scan_list == NULL || *(i16 *)TerI->scan_list == 0 ||
      CurTrackInfo == NULL || CurTrackInfo->platform_contact_state == 0 ||
      TerConTol == 0.0f) {
    return count;
  }
  NUVEC4 points[2];
  f32 dist;
  f32 dist2;
  u8 flags[2];
  SyQuery *old_query = TerI;
  SyQuery *query = (SyQuery *)NuScratchAlloc32(sizeof(SyQuery));
  TerI = query;
  i16 *output = (i16 *)query->scan_list_storage;
  i16 *input = (i16 *)old_query->scan_list;
  while (*input > 0) {
    i32 remaining = output[0] = input[0];
    output[1] = input[1];
    output += 2;
    input += 2;
    for (; remaining > 0; --remaining) {
      *output++ = *input++;
      *output++ = *input++;
    }
  }
  output[0] = 0;
  output[1] = 0;
  TerI->collision_radius = old_query->collision_radius;
  TerI->object_scale = old_query->object_scale;
  TerI->inverse_object_scale_sq = old_query->inverse_object_scale_sq;
  TerI->inverse_collision_radius = old_query->inverse_collision_radius;
  TerI->separation_epsilon = old_query->separation_epsilon;
  TerI->inverse_object_scale = old_query->inverse_object_scale;
  TerI->compare_epsilon = old_query->compare_epsilon;
  TerI->collision_radius_sq = old_query->collision_radius_sq;
  TerI->object_scale_sq = old_query->object_scale_sq;
  TerI->platform_position = old_query->position;
  if (CurTrackInfo != NULL && (CurTrackInfo->flags & 1)) {
    if (SY_TERRAIN->platforms[CurTrackInfo->platform_index].rotating) {
      NuMtxInvRSS(
          &tertempmat,
          &SY_TERRAIN->platforms[CurTrackInfo->platform_index].previous_matrix);
      tertempvec4.x = old_query->position.x -
                      SY_TERRAIN->platforms[CurTrackInfo->platform_index]
                          .previous_matrix.m30;
      tertempvec4.y = (old_query->position.y - TerI->collision_radius) *
                          TerI->object_scale -
                      SY_TERRAIN->platforms[CurTrackInfo->platform_index]
                          .previous_matrix.m31;
      tertempvec4.z = old_query->position.z -
                      SY_TERRAIN->platforms[CurTrackInfo->platform_index]
                          .previous_matrix.m32;
      tertempvec4.w = 1.0f;
      NuVec4MtxTransformVU0(&tertempvec4, &tertempvec4, &tertempmat);
      NuVec4MtxTransformVU0(
          &tertempvec4, &tertempvec4,
          SY_TERRAIN->platforms[CurTrackInfo->platform_index].scene_object);
      TerI->platform_position.x = tertempvec4.x;
      const f64 height = tertempvec4.y * TerI->inverse_object_scale;
      TerI->platform_position.y = height + TerI->collision_radius;
      TerI->platform_position.z = tertempvec4.z;
    } else {
      TerI->platform_position.x +=
          SY_TERRAIN->platforms[CurTrackInfo->platform_index]
              .scene_object->m30 -
          SY_TERRAIN->platforms[CurTrackInfo->platform_index]
              .previous_matrix.m30;
      TerI->platform_position.y +=
          (SY_TERRAIN->platforms[CurTrackInfo->platform_index]
               .scene_object->m31 -
           SY_TERRAIN->platforms[CurTrackInfo->platform_index]
               .previous_matrix.m31) *
          old_query->inverse_object_scale;
      TerI->platform_position.z +=
          SY_TERRAIN->platforms[CurTrackInfo->platform_index]
              .scene_object->m32 -
          SY_TERRAIN->platforms[CurTrackInfo->platform_index]
              .previous_matrix.m32;
    }
  }
  TerI->position = TerI->platform_normal = TerI->platform_position;
  TerI->movement.x = 0.0f;
  TerI->movement.z = 0.0f;
  const f32 tolerance = TerConTol;
  TerI->position.y += tolerance;
  TerI->movement.y = tolerance * -2.0;
  DerotateMovementVector();
  dist = TerI->separation_epsilon;
  TerI->separation_epsilon = 0.0f;
  HitTerrain();
  StorePlatImpact();
  TerI->separation_epsilon = dist;
  TerrainImpactNorm();
  SyTerrainImpactPlatform(flags);
  if (TerI->hit_type != 0) {
    ShadNorm = TerI->impact_normal;
  }
  TerI->platform_position.y = TerI->position.y - TerI->collision_radius;
  TerI = old_query;
  if (query->hit_type == 0) {
    NuScratchRelease();
    return count;
  }
  if (DebrisFabs(query->platform_normal.y - query->platform_position.y -
                 TerI->collision_radius) > TerConTol * 0.5) {
    NuScratchRelease();
    return count;
  }
  if (query->movement_normal.y < 0.707f) {
    NuScratchRelease();
    return count;
  }
  SyGroup *group = &SY_TERRAIN->groups[query->terrain_group_index];
  i32 platform_index = group->scene_index;
  if (movement->y > TerConTol * 0.5 &&
      movement->y >
          TerConTol * 0.5 +
              SY_TERRAIN->platforms[platform_index].scene_object->m31 -
              SY_TERRAIN->platforms[platform_index].previous_matrix.m31) {
    NuScratchRelease();
    return count;
  }
  if (query->movement_normal.y >= 0.707f && query->terrain_group_index >= 0 &&
      group->chunk_type == 1) {
    SY_TERRAIN->platforms[group->scene_index].hit = 1;
  }
  TerI->platform_position.x = query->platform_position.x;
  if (SY_TERRAIN->platforms[CurTrackInfo->platform_index].rotating) {
    TerI->platform_position.y =
        TerI->collision_radius + query->platform_position.y;
  } else {
    TerI->platform_position.y =
        TerI->collision_radius + query->platform_position.y + (f64)0.0025f;
  }
  const f32 platform_z = query->platform_position.z;
  TerI->platform_position.z = platform_z;
  points[0].x = TerI->platform_position.x - TerI->position.x;
  points[0].y = TerI->platform_position.y - TerI->position.y;
  points[0].z = platform_z - TerI->position.z;
  points[0].w = NuFsqrt(points[0].x * points[0].x + points[0].y * points[0].y +
                        points[0].z * points[0].z);
  points[0].x = NuFdiv(points[0].x, points[0].w);
  points[0].y = NuFdiv(points[0].y, points[0].w);
  points[0].z = NuFdiv(points[0].z, points[0].w);
  points[1].x = TerI->position.x;
  points[1].y = TerI->position.y;
  points[1].z = TerI->position.z;
  i32 clear = TerrainPlatformMoveCheck(
      &TerI->platform_position, &TerI->platform_normal, platform_index, 1, 0);
  if (TerI->hit_type != 0 && TerI->terrain_group_index >= 0) {
    SyGroup *hit_group = &SY_TERRAIN->groups[TerI->terrain_group_index];
    if (hit_group->chunk_type == 1) {
      CurTrackInfo->platform_index = hit_group->scene_index;
    }
    if (TerI->platform_normal.y * points[0].y +
            TerI->platform_normal.x * points[0].x +
            TerI->platform_normal.z * points[0].z <
        -(f64)0.7f) {
      clear = 1;
    }
  }
  --count;
  if (clear == 0 && count > 0) {
    dist = (TerI->position.x - points[1].x) * points[0].x +
           (TerI->position.y - points[1].y) * points[0].y +
           (TerI->position.z - points[1].z) * points[0].z;
    if (dist < points[0].w &&
        SyFullDeflectTest(&TerI->platform_normal, (NUVEC *)&points[0],
                          &TerI->platform_position)) {
      dist2 = points[0].x * TerI->platform_position.x +
              points[0].y * TerI->platform_position.y +
              points[0].z * TerI->platform_position.z;
      if (dist2 > 0.0f) {
        dist2 = (points[0].w - dist) / dist2;
        if (dist2 < (f64)0.8f) {
          TerI->platform_position.x =
              TerI->platform_position.x * dist2 + TerI->position.x;
          TerI->platform_position.y =
              TerI->platform_position.y * dist2 + TerI->position.y;
          TerI->platform_position.z =
              TerI->platform_position.z * dist2 + TerI->position.z;
        }
      }
    }
  } else if (clear != 0) {
    TerrPoly = query->surface;
    TerI->position = TerI->platform_position;
    if (movement->y < 0.0f) {
      SyFullDeflect(&ShadNorm, &TerI->movement, &TerI->movement);
      SyFullDeflect(&ShadNorm, movement, movement);
    } else {
      TerI->movement.y *= (f64)0.75f;
    }
    TerI->hit_flags[1] = 1;
    SyPlatformConnect(
        (char *)old_query->hit_flags, &old_query->movement, movement,
        SY_TERRAIN->groups[query->terrain_group_index].scene_index);
  }
  NuScratchRelease();
  TerI = old_query;
  return count;
}

struct AtGroup {
  NUVEC origin; // 0x00
  char padc[0x2c - 0xc];
  i32 chunk_type;  // 0x2c
  i16 scene_index; // 0x30
  i16 pad32;
  f32 radius; // 0x34
};
struct AtPlatform {
  NUMTX previous_matrix;   // 0x00
  NUMTX *scene_object;     // 0x40
  i32 field_0x44;          // 0x44
  i16 terrain_group_index; // 0x48
  i16 scene_object_index;  // 0x4a
  u32 rotating : 1;        // 0x4c
  u32 hit : 1;
  i16 bounce_frames; // 0x50
  i16 pad52;
  f32 bounce_impulse;  // 0x54
  f32 bounce_offset;   // 0x58
  f32 bounce_velocity; // 0x5c
  f32 bounce_spring;   // 0x60
  f32 bounce_damping;  // 0x64
  u32 *instance_flags; // 0x68
};
struct AtTerrain {
  AtGroup *groups; // 0x00
  char pad4[0x68 - 4];
  AtPlatform *platforms;          // 0x68
  i16 active_platform_groups[96]; // 0x6c
  i32 active_platform_count;      // 0x12c
  char pad130[0x14c - 0x130];
  i16 group_count; // 0x14c
  u16 file_version;
  i32 group_index_count;      // 0x150
  i32 removed_platform_count; // 0x154
  i16 removed_platforms[32];  // 0x158
  char pad198[0x1b9a - 0x198];
  i16 platform_cell_group_count; // 0x1b9a
  char pad1b9c[0x1bb4 - 0x1b9c];
  i16 *group_indices; // 0x1bb4
  char pad1bb8[0xa484 - 0x1bb8];
  i32 max_group_indices; // 0xa484
  i32 max_groups;        // 0xa488
  i32 max_platforms;     // 0xa48c
};
#define AT ((AtTerrain *)CurrentTerrain)

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x005826a0
extern "C" i32 AddMSituExtraTerrRot(i32 source_index, NUMTX *matrix,
                                    NUMTX *previous, i32 rotating,
                                    AtTerrain *source) {
  AtTerrain *terrain;
  AtGroup *group;
  i32 index;
  i32 i;

  if (source == NULL) {
    return -1;
  }
  if (CurrentTerrain == NULL) {
    CurrentTerrain = (struct TERRAIN_SET *)source;
    for (i = 0; i < AT->removed_platform_count; ++i) {
      DeletePlatinst(AT->removed_platforms[i]);
    }
    AT->removed_platform_count = 0;
    curSphereter = 0;
  }
  terrain = AT;
  if (terrain->group_index_count >= terrain->max_group_indices) {
    return -1;
  }
  if (terrain->group_count >= terrain->max_groups) {
    return -1;
  }
  if (matrix == NULL) {
    return -1;
  }
  if (previous == NULL && rotating) {
    return -1;
  }
  if (source->removed_platform_count >= 32) {
    return -1;
  }
  if (source_index >= source->group_count) {
    return -1;
  }
  index = -1;
  for (i = 0; i < terrain->max_platforms; ++i) {
    if (terrain->platforms[i].scene_object == NULL) {
      index = i;
      break;
    }
  }
  if (index == -1) {
    return -1;
  }

  group = &terrain->groups[terrain->group_count];
  *group = source->groups[source_index];
  group->scene_index = index;
  group->chunk_type = 1;
  AT->platforms[index].scene_object = matrix;
  if (rotating) {
    AT->platforms[index].previous_matrix = *previous;
    AT->platforms[index].rotating = 1;
  } else {
    if (previous != NULL) {
      AT->platforms[index].previous_matrix.m30 = previous->m30;
      AT->platforms[index].previous_matrix.m31 = previous->m31;
      AT->platforms[index].previous_matrix.m32 = previous->m32;
    } else {
      AT->platforms[index].previous_matrix.m30 = matrix->m30;
      AT->platforms[index].previous_matrix.m31 = matrix->m31;
      AT->platforms[index].previous_matrix.m32 = matrix->m32;
    }
    AT->platforms[index].rotating = 0;
  }
  group->origin.x = matrix->m30;
  group->origin.y = matrix->m31;
  group->origin.z = matrix->m32;
  AT->platforms[index].terrain_group_index = AT->group_count;
  AT->platforms[index].scene_object_index = 0;
  AT->platforms[index].instance_flags = NULL;
  AT->group_indices[AT->group_index_count] = AT->group_count;
  AT->group_index_count++;
  AT->platforms[index].bounce_impulse = 0.0f;
  AT->platforms[index].bounce_offset = 0.0f;
  AT->platforms[index].bounce_velocity = 0.0f;
  AT->platforms[index].bounce_damping = 0.0f;
  AT->platforms[index].bounce_spring = 0.0f;
  AT->platforms[index].hit = 0;
  if (AT->active_platform_count < 96) {
    AT->active_platform_groups[AT->active_platform_count] = AT->group_count;
    AT->active_platform_count++;
  }
  AT->group_count++;
  AT->platform_cell_group_count++;
  AT->removed_platforms[AT->removed_platform_count] = index;
  AT->removed_platform_count++;
  return index;
}
#undef AT

typedef union SyFloatBits {
  f32 value;
  u32 bits;
} SyFloatBits;

#define SY_FABS_STORE(destination, source)                                     \
  do {                                                                         \
    SyFloatBits storage;                                                       \
    u32 bits;                                                                  \
    storage.value = (source);                                                  \
    bits = storage.bits;                                                       \
    bits &= 0x7fffffff;                                                        \
    storage.bits = bits;                                                       \
    (destination) = storage.value;                                             \
  } while (0)

// FUNCTION: LEGOBATMAN 0x005829c0
void NewTerrainScaleYMask(NUVEC *position, NUVEC *movement, u8 *hit_flags,
                          i32 object_index, f32 radius, f32 collision_radius,
                          f32 object_scale, i32 embedded_retry, i32 scan_flags,
                          i32 terrain_mask) {
  u8 *info = TerrPolyInfo.material;
  info[0] = 0;
  info[1] = 0;
  info[2] = 0;
  info[3] = 0;
  TerrImpact = 0;
  plathitid = -1;
  TerrPolyObj = -1;
  TerrPoly = 0;
  TerrWallInfo = 0;
  PlatCrush = 0;
  terrhitflags = 0;
  castnum = -1;

  if (CurrentTerrain == NULL) {
    TerImpactData = 0;
    return;
  }

  TerrLastImpact.hit_type = 0.0f;
  CurTrackInfo = SyScanTerrId(hit_flags);
  TerrOverRideScan = 0;

  TerI = (SyQuery *)NuScratchAlloc32(sizeof(SyQuery));
  TerI->object_scale = object_scale;
  TerI->object_scale_sq = object_scale * object_scale;
  f32 inverse = NuFdiv(1.0f, object_scale);
  TerI->inverse_object_scale = inverse;
  TerI->inverse_object_scale_sq = inverse * inverse;
  TerI->collision_radius = collision_radius;
  inverse = NuFdiv(1.0f, collision_radius);
  TerI->inverse_collision_radius = inverse;
  TerI->collision_radius_sq = collision_radius * collision_radius;

  TerI->start_position.x = TerI->position.x = position->x;
  TerI->start_position.y = TerI->position.y =
      collision_radius * object_scale + position->y;
  TerI->start_position.z = TerI->position.z = position->z;
  TerI->start_movement.x = TerI->movement.x = movement->x;
  TerI->start_movement.y = TerI->movement.y = movement->y;
  TerI->start_movement.z = TerI->movement.z = movement->z;
  TerI->flags &= ~1u;
  TerI->radius = radius;
  TerI->separation_epsilon = 0.005f;
  TerI->object_index = (i16)object_index;
  TerI->hit_flags = hit_flags;
  TerI->compare_epsilon = 0.000005f;
  TerI->scan_result = 0;
  castnum = -1;
  if (scan_flags != 0) {
    scan_flags = 0x40;
  } else {
    scan_flags = 0;
  }
  ScanTerrain(1, terrain_mask, scan_flags);

  if (hit_flags[1] != 0) {
    f32 absolute_x;
    SY_FABS_STORE(absolute_x, movement->x);
    if (absolute_x < radius) {
      f32 absolute_y;
      SY_FABS_STORE(absolute_y, movement->y);
      if (absolute_y < radius) {
        f32 absolute_z;
        SY_FABS_STORE(absolute_z, movement->z);
        if (absolute_z < radius && platinrange == 0) {
          NuScratchRelease();
          terrhitflags |= 2;
          ShadNorm.x = 0.0f;
          ShadNorm.y = 1.0f;
          ShadNorm.z = 0.0f;
          TerrShapeAdjCnt = 0;
          TerImpactData = 0;
          return;
        }
      }
    }
  }

  TerI->position.y = TerI->inverse_object_scale * TerI->position.y;
  TerI->movement.y = TerI->inverse_object_scale * TerI->movement.y;
  hit_flags[0] = 0;
  hit_flags[1] = 0;

  i32 resolved;
  i32 scan_count = PlatformChecks(6, movement);
  do {
    DerotateMovementVector();
    HitTerrain();
    TerrainImpactNorm();
    StorePlatImpact();

    resolved = 0;
    if (TerI->hit_type > 16 && TerI->terrain_group_index != -1 &&
        SY_TERRAIN->groups[TerI->terrain_group_index].chunk_type == 1) {
      --scan_count;
      NewTerrStoreAnyInfo();
      NUVEC before = TerI->position;
      i32 embedded = TerrainPlatformEmbedded(movement);
      if (embedded == 0 &&
          (before.x != TerI->position.x || before.y != TerI->position.y ||
           before.z != TerI->position.z)) {
        resolved = 1;
      }
    }

    if (resolved == 0) {
      --scan_count;
      if (TerI->hit_type != 0 && TerI->terrain_group_index >= 0) {
        ShadNorm = TerI->impact_normal;

        SyShape *surface = TerI->surface;
        f32 wall_limit;
        if (surface != NULL) {
          wall_limit = surface->normals[0].y * TerI->movement_normal.y +
                       surface->normals[0].x * TerI->movement_normal.x +
                       surface->normals[0].z * TerI->movement_normal.z;
        } else {
          wall_limit = 0.707f;
        }

        if (SY_TERRAIN->groups[TerI->terrain_group_index].chunk_type == 1) {
          wall_limit = (TerI->hit_type & 15) > 1 && (f64)0.95f > wall_limit
                           ? 0.98f
                           : 0.707f;
        } else {
          wall_limit = TerI->shape_adjusted != 0 ? 1.1f : -1.1f;
        }

        if (wallover != 0.0f) {
          wall_limit = wallover;
        }
        if ((TerI->hit_type & 15) != 1) {
          wall_limit = 0.707f;
        }
        if (surface != NULL && TerI->terrain_group_index >= 0 &&
            (surface->normal_flags & 0x7c) == 4) {
          TerI->position.x += TerI->movement_normal.x * (f64)0.001f;
          TerI->position.z += TerI->movement_normal.z * (f64)0.001f;
          wall_limit = 1.1f;
        }

        if (TerI->impact_normal.y >= wall_limit &&
            SY_TERRAIN->groups[TerI->terrain_group_index].chunk_type == 1) {
          SY_TERRAIN
              ->platforms[SY_TERRAIN->groups[TerI->terrain_group_index]
                              .scene_index]
              .hit = 1;
        }
      }

      if (TerrShapeAdjCnt != 0) {
        if (TerrShapeSideStep(position, movement, hit_flags) != 0) {
          TerrainImpact(position, movement, hit_flags);
        }
      } else {
        TerrainImpact(position, movement, hit_flags);
      }

      TerrLastImpact.position.x =
          TerI->position.x - TerI->movement_normal.x * TerI->collision_radius;
      TerrLastImpact.position.y =
          (TerI->position.y -
           TerI->movement_normal.y * TerI->collision_radius) *
          TerI->object_scale;
      TerrLastImpact.position.z =
          TerI->position.z - TerI->movement_normal.z * TerI->collision_radius;
      TerrLastImpact.hit_type = (f32)(i32)TerI->hit_type;
    }

    if (TerI->hit_type != 0) {
      TerrImpact = TerI->surface == NULL ? 2 : 1;
      TerrImpactPos.x =
          TerI->position.x - TerI->movement_normal.x * TerI->collision_radius;
      TerrImpactPos.y = (TerI->position.y -
                         TerI->movement_normal.y * TerI->collision_radius) *
                        TerI->object_scale;
      TerrImpactPos.z =
          TerI->position.z - TerI->movement_normal.z * TerI->collision_radius;
      TerrImpactNormal = TerI->impact_normal;
    }
  } while (TerI->hit_type != 0 && scan_count > 0 &&
           TerI->movement_normal.y * TerI->movement_normal.y +
                   TerI->movement_normal.x * TerI->movement_normal.x +
                   TerI->movement_normal.z * TerI->movement_normal.z <=
               1.5);

  if (TerI->hit_type != 0) {
    position->x = TerI->position.x;
    position->y = TerI->position.y * TerI->object_scale -
                  TerI->collision_radius * TerI->object_scale;
    position->z = TerI->position.z;
  } else if (scan_count > 3 && hit_flags[0] == 0 && hit_flags[1] == 0 &&
             embedded_retry != 0) {
    TerI->position.x = position->x;
    TerI->position.y = TerI->inverse_object_scale * position->y +
                       TerI->collision_radius + (f64)0.003f;
    TerI->position.z = position->z;
    TerI->movement.x = 0.0f;
    TerI->movement.y = -0.007f;
    TerI->movement.z = 0.0f;
    DerotateMovementVector();
    HitTerrain();
    if (TerI->hit_type != 0 && (TerI->terrain_group_index < 0 ||
                                (TerI->surface->normal_flags & 0x7c) != 4)) {
      TerrainImpactNorm();
      ShadNorm = TerI->impact_normal;
      TerI->start_movement.x = movement->x;
      TerI->start_movement.y = movement->y;
      TerI->start_movement.z = movement->z;
      TerrainImpact(position, movement, hit_flags);
      position->x = TerI->position.x;
      position->y = TerI->position.y * TerI->object_scale -
                    TerI->collision_radius * TerI->object_scale;
      position->z = TerI->position.z;
      movement->x = TerI->start_movement.x;
      movement->y = TerI->start_movement.y;
      movement->z = TerI->start_movement.z;
    }
  }

  NuScratchRelease();
  TerrShapeAdjCnt = 0;
  TerImpactData = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583180
extern "C" void NewTerrainScaleY(NUVEC *position, NUVEC *movement,
                                 u8 *hit_flags, i32 object_index, f32 radius,
                                 f32 collision_radius, f32 object_scale,
                                 i32 embedded_retry, i32 scan_flags) {
  NewTerrainScaleYMask(position, movement, hit_flags, object_index, radius,
                       collision_radius, object_scale, embedded_retry,
                       scan_flags, 0);
}

i32 NewRayCastScaleYMask(NUVEC *, NUVEC *, f32, f32, i32, u32);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005831d0
extern "C" i32 NewRayCastScaleY(NUVEC *position, NUVEC *movement, f32 radius,
                                f32 scale_y, i32 scan_flags) {
  return NewRayCastScaleYMask(position, movement, radius, scale_y, scan_flags,
                              0);
}

struct Fse2Eff {
  char pad0[0x38];
  f32 clip_extent;
  f32 sound_range;
  f32 sound_range_override;
  char pad44[0x2f1 - 0x44];
  u8 time_group;
  char pad2f2[0x3e0 - 0x2f2];
  i32 sound_data[12];
};
struct Fse2Key {
  char pad0[0x184];
  u8 finite;
  char pad185[0x1d4 - 0x185];
  i32 finite_count;
  u16 emission_disabled;
  char pad1da[0x1e0 - 0x1da];
  f32 emission_time;
  f32 emission_end_time;
  char pad1e8[0x2f5 - 0x1e8];
  u8 process_collision_sound;
  char pad2f6[0x31c - 0x2f6];
  f32 cutoff_distance;
  f32 pad320;
  f32 emission_epoch;
  char pad328[0x330 - 0x328];
};
extern i32 debris_suspended;
extern i32 update_debris_enabled;
extern void *g_unk_00a28c9c;
extern char *g_unk_00a28cc0;
// Takes the stand-in's address so it keeps the original's stack convention.
void *Unk_AddrUser_00558580(void) { return (void *)SetSfxBitOnByIndex; }
void PlaySfxByIdEx(i32 sfx, NUVEC *pos, f32 volume, f32 pitch);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void DebrisEmitterMomentum(i32 handle, f32 x, f32 y, f32 z);
void DebrisParticleMomentum(i32 handle, f32 x, f32 y, f32 z);

#define KEY(h) (((Fse2Key *)debkeydata)[h])
#define EFF(e) (((Fse2Eff **)debtab)[e])

// FUNCTION: LEGOBATMAN 0x00583200
void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count) {
  i32 sound;
  f32 now;
  f32 offset;
  f32 range;
  f32 volume;
  if (!debris_suspended && update_debris_enabled) {
    f32 y;
    f32 emission_time;
    y = position->y;
    AddDebrisEffect(handle, effect, position->x, y, position->z);
    if (*handle == -1) {
      return;
    }
    KEY(*handle).finite_count = count;
    now = EFF(effect)->time_group == 4 ? panelglobaltime : globaltime;
    KEY(*handle).emission_disabled = 0;
    emission_time = KEY(*handle).emission_time;
    offset = emission_time - now;
    KEY(*handle).emission_time -= offset;
    KEY(*handle).emission_end_time -= offset;
    KEY(*handle).emission_epoch = KEY(*handle).pad320;
    KEY(*handle).finite = 1;
    KEY(*handle).cutoff_distance =
        g_unk_00a28c9c == 0
            ? 0.0f
            : NuVecDist(position, (NUVEC *)g_unk_00a28c9c, NULL);
    if (KEY(*handle).process_collision_sound != 0) {
      volume = 0.0f;
      if (EFF(effect)->sound_range_override == 0.0f) {
        if (EFF(effect)->sound_range == 0.0f) {
          range = EFF(effect)->clip_extent;
        } else {
          range = EFF(effect)->sound_range;
        }
      } else {
        range = EFF(effect)->sound_range_override;
      }
      if (KEY(*handle).cutoff_distance < range) {
        for (sound = 0; sound < 4; ++sound) {
          if (EFF(effect)->sound_data[sound * 3] != -1 &&
              EFF(effect)->sound_data[sound * 3] != 0x270e) {
            SetSfxBitOnByIndex(EFF(effect)->sound_data[sound * 3]);
          }
        }
        volume = (range - KEY(*handle).cutoff_distance) / range;
      }
      if (KEY(*handle).cutoff_distance < range) {
        for (sound = 0; sound < 4; ++sound) {
          if (EFF(effect)->sound_data[sound * 3] != -1 &&
              EFF(effect)->sound_data[sound * 3] != 0x270e &&
              EFF(effect)->sound_data[sound * 3 + 1] == 1) {
            PlaySfxByIdEx(EFF(effect)->sound_data[sound * 3], position, volume,
                          1.0f);
          }
        }
      }
    }
    if (emitter_momentum != NULL) {
      DebrisEmitterMomentum(*handle, emitter_momentum->x, emitter_momentum->y,
                            emitter_momentum->z);
    }
    if (particle_momentum != NULL) {
      DebrisParticleMomentum(*handle, particle_momentum->x,
                             particle_momentum->y, particle_momentum->z);
    }
  }
}

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x005834f0
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, NUVEC *position,
                               i32 count) {
  AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
}

i32 CreateScaledEffect(i32 effect_index, f32 requested_scale);

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x00583520
void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position,
                                     NUVEC *orientation, NUVEC *momentum,
                                     i32 count, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddFiniteShotDebrisEffect2(key, scaled, position, orientation, momentum,
                               count);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583560
void AddFiniteShotDebrisEffectUserData(i32 *handle, i32 effect, NUVEC *position,
                                       i32 count, void *user_data) {
  AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
  if (*handle != -1) {
    debkeydata[*handle].user_data = user_data;
  }
}

extern struct TERRAIN_SET *CurrentTerrain;

extern i32 g_unk0095deb8, g_unk0095debc;
extern f32 g_unk0095dec0;
extern i32 g_unk00a28c6c, g_unk00a28c88;
extern f32 g_unk00a28c78, g_unk00a28c7c, g_unk00a28c80, g_unk00a28c84;
void FUN_0055e860(i32 a);
void FUN_0057e6a0(void);
void FUN_0057e960(void);
void FUN_005835b0(void);

struct Unk5835b0Eff {
  char pad0[0x2a8];
  i32 slot;
  f32 age;
  char pad2b0[0x2f1 - 0x2b0];
  u8 kind;
  char pad2f2[0x424 - 0x2f2];
  i32 f424;
};
#define DT ((Unk5835b0Eff **)debtab)
extern i32 g_unk0095e060, g_unk009eaeec, g_unk00a2958c, EDPP_MAX_TYPES;
extern i32 *g_unk00a28cac;
void FUN_00581ca0(i32 a);

// FUNCTION: LEGOBATMAN 0x005835b0
void FUN_005835b0(void) {
  g_unk00a2958c++;
  if (g_unk00a2958c > 5) {
    i32 i = g_unk0095e060;
    if ((DT[i] != 0 ? (g_unk00a2958c = 0, 1) : (g_unk00a2958c = 0, 0)) &&
        DT[i]->slot != 0) {
      f32 lim = DT[i]->kind == 4 ? g_unk00a28c7c : g_unk00a28c78;
      if (lim > DT[i]->age + 5.0) {
        g_unk009eaeec--;
        g_unk00a28cac[g_unk009eaeec] = DT[i]->slot;
        DT[i]->slot = 0;
        if (DT[i]->f424 != 0) {
          FUN_00581ca0(i);
          i = g_unk0095e060;
        }
      }
    }
    i++;
    g_unk0095e060 = i;
    if (i >= EDPP_MAX_TYPES) {
      g_unk0095e060 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005836a0
void FUN_005836a0(i32 a) {
  if (g_unk0095deb8 && g_unk0095debc && !g_unk00a28c6c) {
    g_unk00a28c7c += g_unk0095dec0;
    g_unk00a28c84 += g_unk0095dec0;
    FUN_0055e860(1);
    if (!a) {
      if (g_unk009e89a8) {
        FUN_00581730(0x10);
      }
      g_unk00a28c78 += g_unk0095dec0;
      g_unk00a28c88++;
      g_unk00a28c80 += g_unk0095dec0;
      FUN_005835b0();
      FUN_0057e6a0();
      DebrisProcessAllocation();
      FUN_0057e960();
      a = 0;
      FUN_0055e860(a);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583760
void NewTerrain(NUVEC *position, NUVEC *movement, u8 *hit_flags,
                i32 object_index, f32 radius, f32 collision_radius,
                i32 scan_flags) {
  if (CurrentTerrain != NULL) {
    NewTerrainScaleYMask(position, movement, hit_flags, object_index, radius,
                         collision_radius, 1.0f, 0, scan_flags, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005837b0
void Unk_005837b0(void) {}
