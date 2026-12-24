// batman/unk_0040a860.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numath_types.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0040a860
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0040a880
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0040a940
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0040a960
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct VUFNT;
// GLOBAL: LEGOBATMAN 0x00ab39cc
extern VUFNT *InteractiveDisplayQFont3DZ;

// FUNCTION: LEGOBATMAN 0x0040a990
VUFNT *Unk_0040a990(void) { return InteractiveDisplayQFont3DZ; }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0040a860(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

// The rest of this TU is the Mac's Attracto file (saga
// legoapi/gizmos/traps/attracto.cpp, Attractos_Load .. Attractos_RegisterGizmo
// 0x40bf60); callbacks named by their RegisterGizmo slot.

typedef struct ATTRACTO_s {
  numtx_s transform;       // 0x00
  char name[0x10];         // 0x40
  nuvec_s pos;             // 0x50
  u16 angle;               // 0x5c
  u8 capacity;             // 0x5e
  u8 collected_count;      // 0x5f
  i16 platform_id;         // 0x60
  i8 f62;                  // 0x62
  u8 active : 1;           // 0x63
  u8 visible : 1;          // 0x63 bit 1
  u8 filled : 1;           // 0x63 bit 2
  u8 drawn : 1;            // 0x63 bit 3
  nuvec_s active_position; // 0x64
  f32 scale;               // 0x70
  f32 timer;               // 0x74
  u16 ground_angle_z;      // 0x78
  u16 ground_angle_x;      // 0x7a
} ATTRACTO;

typedef struct ATTRACTOPROGRESS_s {
  u8 counts[32];  // 0x00
  u32 visible[1]; // 0x20, bit per attracto
  u32 active[1];  // 0x24
  u32 filled[1];  // 0x28
} ATTRACTOPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

typedef struct GIZMOSYS_s GIZMOSYS;
GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// GLOBAL: LEGOBATMAN 0x0093578c
static char *Attracto_OutputName = "Filled";

extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

// FUNCTION: LEGOBATMAN 0x0040a9a0
i32 Attractos_Load(void *context, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  if (world->attracto_count == 0) {
    i32 version = EdFileReadInt();
    world->attracto_count = EdFileReadInt();
    ATTRACTO *attracto = world->attractos;
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
      EdFileRead(attracto->name, 0x10);
      EdFileReadNuVec(&attracto->pos);
      attracto->angle = EdFileReadShort();
      attracto->capacity = EdFileReadUnsignedChar();
      if (attracto->capacity < 1)
        attracto->capacity = 1;
      else if (attracto->capacity >= 255)
        attracto->capacity = 255;
      if (version == 2) {
        char legacy_name[0x10];
        i32 length = (i8)EdFileReadChar();
        EdFileRead(legacy_name, length);
      }
    }
    return 1;
  }
  return 0;
}

extern "C" i16 NewPlatPickupInst(numtx_s *m, i32 type);

// FUNCTION: LEGOBATMAN 0x0040aab0
void Attractos_InitTerrain(WORLDINFO_s *world) {
  for (i32 i = 0; i < world->attracto_count; i++)
    world->attractos[i].platform_id =
        NewPlatPickupInst(&world->attractos[i].transform, 4);
}

// FUNCTION: LEGOBATMAN 0x0040ab10
void *Attractos_ReserveBufferSpace(void *context) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  world->attractos = NULL;
  world->attracto_count = 0;
  if (world->current_level->max_attractos > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->attractos = (ATTRACTO *)world->buf104.void_ptr;
    world->buf104.addr +=
        world->current_level->max_attractos * sizeof(ATTRACTO);
  }
  return world->attractos;
}

// FUNCTION: LEGOBATMAN 0x0040ab70
void Attracto_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    ATTRACTO *attracto = (ATTRACTO *)gizmo->object;
    attracto->active = active != 0;
  }
}

struct nuhspecial_s;
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" i32 DeletePlatinst(i32 index);
void NuMtxSetIdentity(numtx_s *m);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x0040aba0
void Attracto_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo == NULL || gizmo->object == NULL)
    return;
  ATTRACTO *attracto = (ATTRACTO *)gizmo->object;
  attracto->visible = visible != 0;
  if (attracto->visible && attracto->platform_id == -1) {
    FindPlatInst(NuSpecialGetInstanceix(&g_unk00960894->lev_objs[55].special));
    numtx_s matrix;
    NuMtxSetIdentity(&matrix);
    NuMtxSetRotationY(&matrix, 0);
    NuMtxRotateY(&matrix, attracto->angle);
    NuMtxTranslate(&matrix, &attracto->pos);
    attracto->transform = matrix;
    attracto->platform_id = NewPlatPickupInst(&attracto->transform, 4);
  } else if (!attracto->visible && attracto->platform_id != -1) {
    DeletePlatinst(attracto->platform_id);
    attracto->platform_id = -1;
  }
}

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NewTerrPlatformsOff(void);
struct GameObject_s;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

// GLOBAL: LEGOBATMAN 0x00960964
extern SHARDSYS *ShardSys;

// FUNCTION: LEGOBATMAN 0x0040acb0
static void ResetAttractoUnk0040acb0(ATTRACTO *attracto) {
  attracto->active_position.y = 0.0f;
  attracto->active_position.x = 0.0f;
  attracto->active_position.z = 0.5549f;
  NuVecRotateY(&attracto->active_position, &attracto->active_position,
               attracto->angle);
  NuVecAdd(&attracto->active_position, &attracto->active_position,
           &attracto->pos);
  NewTerrPlatformsOff();
  f32 ground = GameShadow(NULL, &attracto->active_position, g_unk009ca98c, -1);
  attracto->active_position.y = ground;
  if (ground != 2000000.0) {
    attracto->active_position.y = ground + 0.005f;
    FindAnglesZX(&ShadNorm, &attracto->ground_angle_z,
                 &attracto->ground_angle_x);
  }
  attracto->active = 1;
  attracto->visible = 1;
  attracto->filled = 0;
  attracto->drawn = 0;
  attracto->f62 = qrand() / (0xffff / ShardSys->count + 1);
  NuMtxSetRotationY(&attracto->transform, attracto->angle);
  NuMtxTranslate(&attracto->transform, &attracto->pos);
}

// FUNCTION: LEGOBATMAN 0x0040adb0
void Attractos_Reset(void *context, void *unused, void *data) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  ATTRACTOPROGRESS *progress = (ATTRACTOPROGRESS *)data;
  if (world == NULL)
    return;
  ATTRACTO *attracto = world->attractos;
  if (attracto == NULL)
    return;
  for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
    ResetAttractoUnk0040acb0(attracto);
    if (progress != NULL && i < 32) {
      attracto->collected_count = progress->counts[i];
      i32 word = i / 32;
      u32 mask = 1 << (i & 31);
      attracto->visible = (progress->visible[word] & mask) != 0;
      attracto->active = (progress->active[word] & mask) != 0;
      attracto->filled = (progress->filled[word] & mask) != 0;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x00960a28
extern i32 g_unk00960a28;
// GLOBAL: LEGOBATMAN 0x00960a2c
extern i16 g_unk00960a2c[];

f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);
void NuVecMtxTranslate(nuvec_s *out, nuvec_s *v, numtx_s *m);

// FUNCTION: LEGOBATMAN 0x0040ae90
void Attractos_Update(void *context, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  if (world == NULL)
    return;
  ATTRACTO *attracto = world->attractos;
  if (attracto == NULL)
    return;
  for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
    if (attracto->filled) {
      if (attracto->collected_count != 0) {
        if (attracto->timer < 0.1f) {
          attracto->timer += FRAMETIME * 3.0f;
        } else {
          f32 t = attracto->collected_count * 2.25f + g_unk00a96020;
          nuvec_s pos;
          pos.x =
              NuSinApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
              (1.0f -
               NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
          pos.y =
              NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.25f +
              0.38f;
          pos.z =
              NuCosApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
              (1.0f -
               NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
          NuVecMtxTranslate(&pos, &pos, &attracto->transform);
          AddGameDebris(world->p138,
                        g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)],
                        &pos);
          attracto->collected_count--;
          attracto->timer = 0.0f;
        }
      }
    } else if (attracto->timer > 0.0f) {
      attracto->timer -= FRAMETIME;
    }
    f32 target;
    if (g_unk009cabf4 != 0)
      target = 1.0f;
    else if (attracto->active && attracto->visible && !attracto->filled)
      target = 1.0f;
    else
      target = 0.0f;
    if (attracto->scale != target)
      attracto->scale = SeekLinearF(attracto->scale, target, FRAMETIME * 4.0f);
  }
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *out);

// FUNCTION: LEGOBATMAN 0x0040b2e0
ATTRACTO *Attracto_FindNearest(WORLDINFO_s *world, nuvec_s *position,
                               GameObject_s *object, f32 *distance) {
  ATTRACTO *attracto = world->attractos;
  ATTRACTO *nearest = NULL;
  f32 best = 1.0e9f;
  for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
    f32 candidate;
    if (object != NULL) {
      if (!attracto->visible || !attracto->active || attracto->filled)
        continue;
      candidate = NuVecDistSqr(position, &attracto->active_position, NULL);
    } else {
      candidate = NuVecDistSqr(position, &attracto->pos, NULL);
    }
    if (candidate < best) {
      best = candidate;
      nearest = attracto;
    }
  }
  if (distance != NULL)
    *distance = best;
  return nearest;
}

typedef struct GIZBUILDIT_s {
  u8 pad0[0x44];
  f32 step_timer;    // 0x44
  f32 step_duration; // 0x48
  u8 pad4c[0x70 - 0x4c];
  u8 anim_object_count; // 0x70
  u8 pad71[2];
  u8 built_object_count; // 0x73
} GIZBUILDIT;

// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x00a96078
extern f32 g_unk00a96078;

i32 NuSpecialDrawAt(void *special, numtx_s *mtx);
void Unk005b2480(WORLDINFO_s *world, nuvec_s *pos, i32 angle_z, i32 angle_x,
                 f32 scale, f32 alpha, i32 a, i32 b);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void Unk006c3d00(VUFNT *font, char *text, f32 a, f32 b, f32 c, f32 d, f32 e,
                 i32 f, u32 colour, numtx_s *mtx, i32 g);

// FUNCTION: LEGOBATMAN 0x0040b3c0
void Attractos_Draw(void *context, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  LEVEL_OBJECT_RUNTIME_s *lev = world->lev_objs;
  if (lev[55].active == 0)
    return;
  ATTRACTO *attracto = world->attractos;
  if (attracto == NULL)
    return;
  f32 spin = NuFmod(g_unk00a96020, 5.0f);
  f32 phase = NuFmod(g_unk00a96028, 0.5f);
  for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
    attracto->drawn = 0;
    if (!attracto->visible)
      continue;
    numtx_s m = attracto->transform;
    attracto->drawn = NuSpecialDrawAt(&world->lev_objs[55].special, &m);
    if (!attracto->filled && attracto->active && attracto->scale > 0.0f)
      Unk005b2480(world, &attracto->active_position, attracto->ground_angle_z,
                  attracto->ground_angle_x, attracto->scale, 1.0f, -1, -1);
    if (attracto->visible && attracto->active && !attracto->filled) {
      char text[16];
      i32 remaining = attracto->capacity - attracto->collected_count;
      if (remaining >= 10)
        NuSPrintf(text, "%i", remaining);
      else
        NuSPrintf(text, "0%i", remaining);
      numtx_s text_mtx = attracto->transform;
      NuMtxPreRotateY(&text_mtx, 0x8000);
      Unk006c3d00(InteractiveDisplayQFont3DZ, text, 0.0002f, 0.52f, -0.35f,
                  0.75f, 0.75f, 0,
                  ((u8)((g_unk00a96078 * 0.2f + 0.6f) * 128.0f) << 24) |
                      0xffffff,
                  &text_mtx, 0);
    }
    f32 t = g_unk00a96020;
    i32 shard = attracto->f62;
    for (i32 k = 0; k < attracto->collected_count; k++) {
      for (i32 j = 0; j < ShardSys->count; j++) {
        if (world->lev_objs[ShardSys->list[shard]].active != 0)
          break;
        shard++;
        if (shard == ShardSys->count)
          shard = 0;
      }
      if (world->lev_objs[ShardSys->list[shard]].active != 0) {
        nuvec_s pos;
        pos.x = NuSinApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
                (1.0f -
                 NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
        pos.y = NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.25f +
                0.38f;
        pos.z = NuCosApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
                (1.0f -
                 NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
        nuvec_s scale;
        scale.x = scale.y = scale.z = 0.7f;
        if (k == attracto->collected_count - 1 && attracto->timer > 0.0f)
          NuVecScale(
              &scale, &scale,
              1.0f - (NuCosApprox(
                          (i32)(attracto->timer / 0.1f * 16384.0f + 32768.0f)) +
                      1.0f));
        m = attracto->transform;
        NuMtxTranslate(&m, &pos);
        NuMtxPreScale(&m, &scale);
        NuMtxPreRotateZ(&m, (u16)(NuFmod(t, 3.0f) / 3.0f * 65536.0f));
        NuMtxPreRotateX(&m, (u16)(NuFmod(t, 4.0f) * 0.25f * 65536.0f));
        NuSpecialDrawAt(&world->lev_objs[ShardSys->list[shard]].special, &m);
      }
      t += 2.25f;
      shard++;
      if (shard == ShardSys->count)
        shard = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040bbe0
void Attracto_SetBuildItStepTime(GIZBUILDIT *buildit) {
  i32 total = buildit->anim_object_count;
  i32 built = buildit->built_object_count;
  i32 threshold =
      total * 0.5f > (f32)(total - 10) ? total * 0.5f : (f32)(total - 10);
  f32 time = 0.3f;
  buildit->step_duration = time;
  if (built >= threshold)
    built = total - built;
  if (built > 10)
    built = 10;
  else if (built < 0)
    built = 0;
  f32 scale = built / 10.0f + 1.0f;
  time = time / scale;
  buildit->step_timer = buildit->step_duration = time;
}

// FUNCTION: LEGOBATMAN 0x0040bcc0
i32 Attractos_GetMaxGizmos(void *context) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  return world != NULL ? world->current_level->max_attractos : 0;
}

// FUNCTION: LEGOBATMAN 0x0040bce0
void Attractos_AddGizmos(GIZMOSYS *gizmo_sys, i32 type, void *context,
                         void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  for (i32 i = 0; i < world->attracto_count; i++) {
    if (NuStrLen(world->attractos[i].name) != 0)
      AddGizmo(gizmo_sys, type, NULL, &world->attractos[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0040bd60
char *Attracto_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((ATTRACTO *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0040bd80
i32 Attracto_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  return ((ATTRACTO *)gizmo->object)->filled;
}

// FUNCTION: LEGOBATMAN 0x0040bda0
char *Attracto_GetOutputName(GIZMO *gizmo, i32 output) {
  return Attracto_OutputName;
}

// FUNCTION: LEGOBATMAN 0x0040bdb0
i32 Attracto_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x0040bdc0
void *Attractos_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(ATTRACTOPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0040bde0
void Attractos_ClearProgress(void *world, void *data) {
  if (data != NULL) {
    ATTRACTOPROGRESS *progress = (ATTRACTOPROGRESS *)data;
    memset(progress->counts, 0, sizeof(progress->counts));
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
    progress->filled[0] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0040be20
void Attractos_StoreProgress(void *context, void *unused, void *data) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  ATTRACTOPROGRESS *progress = (ATTRACTOPROGRESS *)data;
  if (progress == NULL)
    return;
  memset(progress->counts, 0, sizeof(progress->counts));
  memset(progress->visible, 0xff, 8);
  progress->filled[0] = 0;
  if (world != NULL && world->attractos != NULL) {
    ATTRACTO *attracto = world->attractos;
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
      if (i >= 32)
        break;
      progress->counts[i] = attracto->collected_count;
      i32 word = i / 32;
      u32 mask = 1 << (i & 31);
      if (!attracto->visible)
        progress->visible[word] &= ~mask;
      if (!attracto->active)
        progress->active[word] &= ~mask;
      if (attracto->filled)
        progress->filled[word] |= mask;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040bf00
nuvec_s *Attracto_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((ATTRACTO *)gizmo->object)->pos;
}

// FUNCTION: LEGOBATMAN 0x0040bf20
__declspec(noinline) void Attracto_GetPos_Top(ATTRACTO *attracto,
                                              nuvec_s *position) {
  if (attracto != NULL && position != NULL) {
    *position = attracto->pos;
    position->y = 1.0f + position->y;
  }
}

// FUNCTION: LEGOBATMAN 0x0040bf60
ADDGIZMOTYPE *Attractos_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00935874
  static char *name = "Attracto";
  // GLOBAL: LEGOBATMAN 0x009be5e0
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(ATTRACTOPROGRESS);
  addtype.fns.get_max_gizmos_fn = Attractos_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Attractos_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = Attractos_Update;
  addtype.fns.draw_fn = Attractos_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Attracto_GetGizmoName;
  addtype.fns.get_output_fn = Attracto_GetOutput;
  addtype.fns.get_output_name_fn = Attracto_GetOutputName;
  addtype.fns.get_num_outputs_fn = Attracto_GetNumOutputs;
  addtype.fns.activate_fn = Attracto_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = Attracto_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Attracto_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Attractos_AllocateProgressData;
  addtype.fns.clear_progress_fn = Attractos_ClearProgress;
  addtype.fns.store_progress_fn = Attractos_StoreProgress;
  addtype.fns.reset_fn = Attractos_Reset;
  addtype.fns.reserve_buffer_space_fn = Attractos_ReserveBufferSpace;
  addtype.fns.load_fn = Attractos_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  return &addtype;
}

struct Unk0040c0d0Shard {
  char name[0x10];       // 0x00
  nuvec_s position;      // 0x10
  nuvec_s draw_position; // 0x1c
  f32 screen_x;          // 0x28
  f32 screen_y;          // 0x2c
  char pad30[0x36 - 0x30];
  u16 angle_x; // 0x36
  u16 angle_z; // 0x38
  char pad3a[0x3c - 0x3a];
  u8 active : 1;  // 0x3c
  u8 visible : 1; // 0x3c bit 1
  u8 spinning : 1;
  u8 collected : 1;
  u8 drawn : 1;
  u8 f3c_5 : 1;
  char pad3d[0x54 - 0x3d];
};

// GLOBAL: LEGOBATMAN 0x0009be5dc
extern i32 g_unk009be5dc;
u64 Cheats_CheckFlags(u64 flags);
void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 angle);
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *out);
i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius,
                         f32 scale_y, i32 flags, i32 mask);

// FUNCTION: LEGOBATMAN 0x0040c0d0
static Unk0040c0d0Shard *FUN_0040c0d0(WORLDINFO_s *world, GameObject_s *obj) {
  Unk0040c0d0Shard *shard;
  Unk0040c0d0Shard *nearest;
  Unk0040c0d0Shard *result;
  NUVEC delta;
  NUVEC origin;
  NUVEC target;
  NUVEC ray;
  f32 best;
  i32 index;

  shard = (Unk0040c0d0Shard *)world->shards;
  if (shard == NULL) {
    return NULL;
  }
  i32 all = Cheats_CheckFlags(0x80000000) != 0 && g_unk009be5dc != 0;
  f32 range = Cheats_CheckFlags(0x80000000) != 0 ? 0.25f : 0.15f;
  best = 64.0f;
  nearest = NULL;
  for (index = 0; index < world->shard_count; ++index, ++shard) {
    if (shard->active && shard->visible && shard->drawn && !shard->spinning &&
        !shard->collected) {
      f32 dx;
      f32 dy;
      f32 distance;
      if (all || ((dx = NuFabs(shard->screen_x -
                               *(f32 *)((char *)obj + 0x94c))) < range &&
                  (dy = NuFabs(shard->screen_y - obj->f950)) < range)) {
        distance = NuVecDistSqr(&shard->position, &obj->v80, &delta);
        if (distance < best) {
          best = distance;
          nearest = shard;
        }
      }
    }
  }
  result = nearest;
  if (nearest != NULL) {
    origin.x = obj->v80.x;
    origin.y = ((f64)obj->upper_position.y + (f64)obj->v80.y) * 0.5;
    origin.z = obj->v80.z;
    target.z = 0.0f;
    target.x = 0.0f;
    target.y = 0.05f;
    if (nearest->angle_z != 0) {
      NuVecRotateZ(&target, &target, nearest->angle_z);
    }
    if (nearest->angle_x != 0) {
      NuVecRotateX(&target, &target, nearest->angle_x);
    }
    NuVecAdd(&target, &target, &nearest->position);
    NuVecSub(&ray, &target, &origin);
    if (NewRayCastScaleYMask(&origin, &ray, 0.0f, 1.0f, 0, 0x1f) != 0) {
      result = NULL;
    }
  }
  return result;
}

struct Unk0040c410Target {
  char pad0[0x64];
  f32 x;
  char pad68[4];
  f32 z;
};
struct Unk0040c410Obj {
  char pad0[0x5c];
  f32 x;
  char pad60[4];
  f32 z;
  char pad68[0x9bc - 0x68];
  Unk0040c410Target *target;
  char pad9c0[0x1440 - 0x9c0];
  f32 out_x;
  char pad1444[4];
  f32 out_z;
};

struct Unk0040c390Def {
  char pad0[0x225];
  i8 slot;
};

struct Unk0040c390Inner {
  char pad0[0x24];
  Unk0040c390Def *def;
};

struct Unk0040c390Owner {
  char pad0[0x14];
  i32 slots[1];
};

struct Unk0040c390Obj {
  char pad0[0x50];
  Unk0040c390Owner *owner;
  Unk0040c390Inner *inner;
  char pad58[0x80 - 0x58];
  u32 pos[3];
  char pad8c[0xbc8 - 0x8c];
  u32 slotpos[1][16];
  char padc08[0x1310 - 0xc08];
  u8 flags;
};

// FUNCTION: LEGOBATMAN 0x0040c390
void Unk0040c390(Unk0040c390Obj *obj, u32 *out) {
  out[0] = obj->pos[0];
  out[1] = obj->pos[1];
  out[2] = obj->pos[2];
  if (obj->flags & 0x20) {
    i32 s = obj->inner->def->slot;
    if (s != -1 && obj->owner->slots[s] != 0) {
      u32 *p = obj->slotpos[s];
      out[0] = p[0];
      out[1] = p[1];
      out[2] = p[2];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040c410
i32 Unk_0040c410(Unk0040c410Obj *obj) {
  Unk0040c410Target *t = obj->target;
  obj->out_x = (t->x - obj->x) * 5.0;
  obj->out_z = (t->z - obj->z) * 5.0;
  return 0;
}

struct Unk0040c920Obj {
  char pad0[0x94c];
  f32 screen[3];
  u32 v[3];
};

extern u32 v000[3];
void NuCameraTransformScreenClip(f32 *screen, f32 *world, i32 count,
                                 void *clip);

struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct Unk40c450Obj {
  u16 id;
};
struct Unk40c450World {
  char pad0[0x520c];
  char *list;
  i32 count;
};
struct Unk40c450Sub {
  char pad0[0x14];
  u8 f14;
};
struct Unk40c450Player {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x1fc - 0x8c];
  u8 f1fc;
  char pad1fd[0x1144 - 0x1fd];
  Unk40c450Sub *sub;
  char pad1148[0x15ac - 0x1148];
  u16 f15ac;
};
extern Unk40c450Player *Player[8];
struct Unk40c450Ent {
  char pad0[0x63];
  u8 b0 : 1;
  u8 b1 : 1;
  u8 b2 : 1;
  nuvec_s pos;
  char pad70[0x7c - 0x70];
};

// FUNCTION: LEGOBATMAN 0x0040c450
i32 FUN_0040c450(Unk40c450Obj *o) {
  Unk40c450World *w = (Unk40c450World *)WorldInfo_CurrentlyActive();
  if (o->id == 0x1a3 && w->count != 0) {
    Unk40c450Ent *e = (Unk40c450Ent *)w->list;
    i32 i;
    for (i = 0; i < w->count; i++, e++) {
      if (e->b0 && e->b1 && !e->b2) {
        for (i = 0; i < 8; i++) {
          Unk40c450Player *p = Player[i];
          if (p != 0 && (p->f1fc & 0x80) && p->f15ac != 0 && p->sub != 0 &&
              (p->sub->f14 & 0x80)) {
            if (NuVecDistSqr(&p->pos, &e->pos, 0) < 0.4f * 0.4f) {
              return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}

struct Unk40c550Mtx3 {
  numtx_s from; // 0x00
  numtx_s to;   // 0x40
  numtx_s out;  // 0x80
};
struct Unk40c550Entry {
  u32 f0;
  u32 special; // 0x04, embedded special object
  char pad8[0x24 - 0x8];
  Unk40c550Mtx3 *mtx; // 0x24
};
struct Unk40c550Obj {
  char pad0[0x14];
  Unk40c550Entry **entries; // 0x14
  i32 f18;                  // 0x18
  char pad1c[0x28 - 0x1c];
  nuvec_s pos; // 0x28
  char pad34[0x44 - 0x34];
  f32 step_timer;    // 0x44
  f32 step_duration; // 0x48
  char pad4c[0x70 - 0x4c];
  u8 f70;
  u8 f71;
  u8 f72;
  u8 built_object_count; // 0x73
};

// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;
void NuQuatSlerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos,
                nuvec_s *dir, u32 col, f32 endw, f32 len);
void NuMtxToQuat(numtx_s *m, NUQUAT *q);
void NuQuatToMtx(NUQUAT *quat, numtx_s *out);

// FUNCTION: LEGOBATMAN 0x0040c550
void FUN_0040c550(Unk40c550Obj *obj) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (obj != NULL && obj->f72 && !obj->f71 && obj->f70) {
    f32 len;
    f32 ratio;
    ATTRACTO *nearest;
    Unk40c550Mtx3 *m;
    f32 best;
    nuvec_s a;
    Unk40c550Entry *entry;
    nuvec_s top;
    nuvec_s b;
    nuvec_s d;
    NUQUAT q2;
    numtx_s mtx;
    NUQUAT q1;
    NUQUAT q3;
    numtx_s m1;
    numtx_s m2;
    nuvec_s *p;
    NuMtxSetIdentity(&mtx);
    ratio = 1.0f - obj->step_timer / obj->step_duration;
    entry = obj->entries[obj->built_object_count];
    m = entry->mtx;
    nearest = NULL;
    best = g_unk00851344;
    ATTRACTO *attracto = world->attractos;
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
      f32 dist = NuVecDistSqr(&obj->pos, &attracto->pos, NULL);
      if (dist < best) {
        best = dist;
        nearest = attracto;
      }
    }
    if (nearest != NULL) {
      p = (nuvec_s *)&mtx.m30;
      Attracto_GetPos_Top(nearest, &top);
      a = top;
      if (ratio > 0.0f) {
        m1 = m->from;
        m1.m30 = m1.m31 = m1.m32 = 0.0f;
        m2 = m->to;
        m2.m30 = m2.m31 = m2.m32 = 0.0f;
        NuMtxToQuat(&m1, &q1);
        NuMtxToQuat(&m2, &q2);
        NuQuatSlerp(&q3, &q1, &q2, ratio);
        NuQuatToMtx(&q3, &mtx);
        b = *(nuvec_s *)&m->to.m30;
        p->x = a.x + (b.x - a.x) * ratio;
        p->y = a.y + (b.y - a.y) * ratio;
        p->z = a.z + (b.z - a.z) * ratio;
      }
      if (obj->f18) {
        m->out = mtx;
        return;
      }
      if (ratio > 0.0f) {
        NuLgtLaser(0, 0.0001f, 0.02f, 0.001f, &top, &d,
                   ((i64)(qrand() * 0.0019531548023223877) << 24) | 0xf0, 0.2f,
                   len = NuVecDist(p, &top, &d));
      }
      NuSpecialDrawAt(&entry->special, &mtx);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040c920
static void FUN_0040c920(Unk0040c920Obj *obj) {
  u32 tmp[3];
  Unk0040c390((Unk0040c390Obj *)obj, tmp);
  NuCameraTransformScreenClip(obj->screen, (f32 *)tmp, 1, 0);
  obj->screen[2] = 1.0f;
  obj->v[0] = v000[0];
  obj->v[1] = v000[1];
  obj->v[2] = v000[2];
}

extern f32 f_851364;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk0040c990Obj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x988 - 0x8c];
  f32 f988;
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  u16 w9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 b9db;
  char pad9dc[0x9e4 - 0x9dc];
  u32 flags9e4;
};

// FUNCTION: LEGOBATMAN 0x0040c990
static void FUN_0040c990(Unk0040c990Obj *obj) {
  f32 z = 0.0f;
  obj->f98c = z;
  obj->f998 = f_851364;
  obj->flags9e4 &= ~0x200;
  obj->b9db = 0x52;
  obj->w9d0 = 0x9a;
  obj->f988 = z;
  FUN_0040c920((Unk0040c920Obj *)obj);
  GameAudio_PlaySfx(0xac, &obj->pos, 0, 0);
}

// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
i32 AnimPlaying(void *packet, i32 animation, i32 target, i32 source);
void NewBuzzFrames(void *pad, i32 frames, i32 c);
void Hint_SetComplete(i32 id);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 ObjLandReady(char *obj);
u64 Cheats_CheckFlags(u64 flags);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void Shard_Collect(void *shard, void *obj);
void NewRumble(void *pad, f32 strength, i32 frames);
void KeepPointOnScreen(void *position, void *velocity);
void *AddGameMessage(char *text, nuvec_s *position, f32 scale,
                     nuvec_s *target_position, f32 target_scale, u8 red,
                     u8 green, u8 blue, u32 flags, f32 duration);
void Unk0040f3a0(i32 mode, i32 *a, i32 *b, i32 *c, char *name);
char g_unk008514a4[];

struct Unk0040ca00Pad {
  void *pad;   // 0x00
  u32 held;    // 0x04
  u32 pressed; // 0x08
  char padc[0x2c - 0xc];
  f32 stick_x; // 0x2c
  f32 stick_y; // 0x30
};

struct Unk0040ca00Model {
  char pad0[0xc];
  void **animations; // 0x0c
};

struct Unk0040ca00Def {
  char pad0[0x14];
  u8 f14_0 : 7;
  u8 f14_7 : 1; // 0x14 bit 7
};

struct Unk0040ca00Obj {
  char pad0[8];
  char anim_packet[0x50 - 8]; // 0x08
  Unk0040ca00Model *model;    // 0x50
  char pad54[0x5a - 0x54];
  u16 angle; // 0x5a
  char pad5c[0x80 - 0x5c];
  nuvec_s pos; // 0x80
  char pad8c[0x19c - 0x8c];
  nuvec_s collision_pos; // 0x19c
  char pad1a8[0x1dc - 0x1a8];
  f32 radius; // 0x1dc
  char pad1e0[0x1fc - 0x1e0];
  u8 f1fc_0 : 7;
  u8 f1fc_7 : 1; // 0x1fc bit 7
  char pad1fd[0x24d - 0x1fd];
  u8 b24d; // 0x24d
  char pad24e[0x254 - 0x24e];
  u8 b254; // 0x254
  char pad255[0x94c - 0x255];
  nuvec_s aim;          // 0x94c
  nuvec_s aim_velocity; // 0x958
  char pad964[0x988 - 0x964];
  f32 f988; // 0x988
  f32 f98c; // 0x98c
  char pad990[0x998 - 0x990];
  f32 f998; // 0x998
  char pad99c[0x9bc - 0x99c];
  ATTRACTO *attracto; // 0x9bc
  char pad9c0[0x9d0 - 0x9c0];
  i16 animation; // 0x9d0
  char pad9d2[0x9d9 - 0x9d2];
  u8 b9d9; // 0x9d9
  char pad9da;
  u8 state; // 0x9db
  char pad9dc[0x9e4 - 0x9dc];
  u32 flags9e4; // 0x9e4
  char pad9e8[0x10f8 - 0x9e8];
  f32 f10f8; // 0x10f8
  char pad10fc[0x112c - 0x10fc];
  Unk0040ca00Pad *pad; // 0x112c
  char pad1130[0x1144 - 0x1130];
  Unk0040ca00Def *f1144; // 0x1144
  char pad1148[0x15ac - 0x1148];
  u16 shard_count; // 0x15ac
  char pad15ae[2];
  i16 id; // 0x15b0
};

// STUB: LEGOBATMAN 0x0040ca00
void FUN_0040ca00(WORLDINFO_s *world, Unk0040ca00Obj *obj) {
  i32 held;
  f32 x;
  f32 y;
  f32 distance;
  i32 red;
  i32 green;
  i32 blue;
  if (obj->f1fc_7 && obj->f1144 != NULL && obj->f1144->f14_7) {
    held = 1;
  } else {
    held = 0;
  }
  if (obj->state == 0x53) {
    GameAudio_PlaySfx(0xb1, &obj->pos, 0, 0);
    if (obj->model->animations[obj->animation] == NULL ||
        AnimPlaying(obj->anim_packet, obj->animation, 1, 0)) {
      if (obj->pad->held & g_unk0095f730) {
        obj->f98c += FRAMETIME;
        obj->f998 -= FRAMETIME;
        if (obj->f998 <= 0.0f) {
          if (obj->shard_count > 0 &&
              obj->attracto->collected_count < obj->attracto->capacity) {
            GameAudio_PlaySfx(0xb0, &obj->pos, 0, 0);
            Hint_SetComplete(0x1a3);
            obj->shard_count--;
            obj->attracto->collected_count++;
            obj->f998 = 0.2f;
            obj->attracto->timer = 0.1f;
            NewBuzzFrames(obj->pad->pad, 1, 0);
            if (obj->attracto->collected_count == obj->attracto->capacity) {
              obj->attracto->filled = 1;
              obj->attracto->timer = 0.0f;
              obj->state = 0xff;
            } else if (obj->shard_count == 0) {
              obj->state = 0xff;
            }
          } else {
            obj->state = 0xff;
          }
        }
      } else {
        obj->f998 -= FRAMETIME;
        if (obj->f998 <= 0.0f) {
          obj->state = 0xff;
        }
      }
    }
  } else if (obj->state == 0x52) {
    if (obj->b9d9 == 1) {
      obj->f98c += FRAMETIME;
      if (obj->f98c > 0.25f) {
        obj->f98c = 0.0f;
        obj->state = 0xff;
        obj->b9d9 = 0;
        GameAudio_PlaySfx(0xae, &obj->pos, 0, 0);
      }
    } else if (!(obj->pad->held & g_unk0095f730) && !(obj->f98c < 0.3f)) {
      obj->f98c = 0.0f;
      obj->b9d9 = 1;
    } else {
      if (obj->model->animations[obj->animation] == NULL ||
          AnimPlaying(obj->anim_packet, obj->animation, 1, 0)) {
        obj->f98c += FRAMETIME;
        x = obj->pad->stick_x * 1.25;
        y = obj->pad->stick_y * 1.25;
        if (x != 0.0f || y != 0.0f) {
          obj->flags9e4 |= 0x200;
        }
        if (!(obj->flags9e4 & 0x200)) {
          FUN_0040c920((Unk0040c920Obj *)obj);
        } else {
          if (obj->f98c < 0.25f) {
            f32 scale = obj->f98c * 4.0;
            x *= scale;
            y *= scale;
          }
          obj->aim_velocity.x = SeekValF(obj->aim_velocity.x, x, 10.0f);
          obj->aim_velocity.y = SeekValF(obj->aim_velocity.y, y, 10.0f);
          obj->aim.x += obj->aim_velocity.x * FRAMETIME;
          obj->aim.y += obj->aim_velocity.y * FRAMETIME;
        }
        Unk0040c0d0Shard *shard = FUN_0040c0d0(world, (GameObject_s *)obj);
        if (shard != NULL) {
          obj->angle = NuAtan2D(shard->position.x - obj->pos.x,
                                shard->position.z - obj->pos.z);
          if (ParticlesPerSecond(Cheats_CheckFlags(0x80000000) != 0 ? 10.0f
                                                                    : 3.0f,
                                 FRAMETIME) > 0) {
            Shard_Collect(shard, obj);
          } else {
            shard->f3c_5 = 1;
            NewRumble(obj->pad->pad, qrand() * 1.5259021893143654e-05 * 0.25,
                      0);
          }
        }
      }
      KeepPointOnScreen(&obj->aim, &obj->aim_velocity);
      if (!(Cheats_CheckFlags(0x80000000) != 0 && g_unk009be5dc != 0)) {
        Unk0040f3a0(obj->id, &red, &green, &blue, 0);
        char *msg =
            (char *)AddGameMessage(g_unk008514a4, &obj->aim, 1.0f, 0, 0.0f, red,
                                   green, blue, 0x1080, 0.0f);
        if (msg != NULL && obj->f98c < 0.25f) {
          *(u8 *)(msg + 0xf7) = obj->f98c * 4.0 * *(u8 *)(msg + 0xf7);
        }
      }
      if (obj->f988 > 0.0f) {
        obj->f988 -= FRAMETIME;
      }
      GameAudio_PlaySfx(0xad, &obj->pos, 0, 0);
    }
  } else if (held != 0 && obj->b24d != 0 && ObjLandReady((char *)obj) != 0) {
    f32 reach = obj->radius + 0.25;
    ATTRACTO *attracto = Attracto_FindNearest(world, &obj->collision_pos,
                                              (GameObject_s *)obj, &distance);
    if (attracto != NULL && distance < (f32)(reach * reach) &&
        obj->shard_count > 0 && (obj->pad->pressed & g_unk0095f730)) {
      obj->attracto = attracto;
      obj->f98c = 0.0f;
      obj->state = 0x53;
      obj->animation = 0x9b;
      obj->angle = attracto->angle + 0x8000;
    } else if (obj->b254 != 0 && obj->f10f8 > 0.0f &&
               (obj->pad->pressed & g_unk0095f730)) {
      FUN_0040c990((Unk0040c990Obj *)obj);
    }
  }
}
