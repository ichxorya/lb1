// gameapi/unk_005b6c50.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "area_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x005b6c50
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b6cf0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b6d00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005b6c50(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's GizObstacle file (GizObstacles_Load 0x5b6d60
// .. GizObstacles_RegisterGizmo 0x5b9cd0); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "gameobject_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GAMEANIMOBJ_s {
  u8 pad0[0x9];
  u8 animated_object_count; // 0x09
  u16 flags;                // 0x0a
  u8 padc[0x18 - 0xc];
  i32 state; // 0x18
  u8 pad1c[0x20 - 0x1c];
  u32 flags20;       // 0x20
  void *object_data; // 0x24
} GAMEANIMOBJ;

typedef struct GIZOBSTACLE_s {
  char name[0x10];        // 0x00
  nuvec_s position;       // 0x10
  nuvec_s position2;      // 0x1c
  nuvec_s v28;            // 0x28
  GAMEANIMOBJ *parts;     // 0x34
  GameObject_s *pusher;   // 0x38
  GameObject_s *object3c; // 0x3c, the object named name40
  char name40[0x10];      // 0x40
  f32 f50;                // 0x50
  f32 f54;                // 0x54
  f32 f58;                // 0x58
  f32 control;            // 0x5c
  f32 f60;                // 0x60
  f32 f64;                // 0x64
  f32 f68;                // 0x68
  f32 f6c;                // 0x6c
  f32 f70;                // 0x70
  f32 f74;                // 0x74
  f32 f78;                // 0x78
  f32 f7c;                // 0x7c
  f32 f80;                // 0x80
  nuvec_s v84;            // 0x84
  u32 flags90;            // 0x90
  i32 i94;                // 0x94
  u8 pad98[0x9c - 0x98];
  u32 i9c;     // 0x9c
  u32 ia0;     // 0xa0
  nuvec_s va4; // 0xa4
  f32 fb0;     // 0xb0
  i16 sb4;     // 0xb4
  i16 sb6;     // 0xb6
  i16 sb8;     // 0xb8
  i16 sba;     // 0xba
  i16 sbc;     // 0xbc, resolved in PostLoad when flags bit 12 is set
  i16 sbe;     // 0xbe
  i16 sfx[2];  // 0xc0
  u8 bc4;      // 0xc4
  u8 bc5;      // 0xc5
  u8 bc6;      // 0xc6
  u8 padc7[0xc8 - 0xc7];
  union {
    u32 flags; // 0xc8
    struct {
      u32 active : 1;            // bit 0
      u32 visible : 1;           // bit 1
      u32 techno_controlled : 1; // bit 2
      u32 push_controlled : 1;   // bit 3
      u32 b4 : 7;
      u32 b11 : 1; // bit 11
      u32 b12 : 1;
      u32 b13 : 1; // bit 13
      u32 b14 : 1; // bit 14
      u32 b15 : 1; // bit 15
      u32 b16 : 1; // bit 16
      u32 b17 : 1; // bit 17
      u32 b18 : 1; // bit 18
      u32 b19 : 1; // bit 19
      u32 b20 : 1; // bit 20
      u32 b21 : 1;
      u32 b22 : 1; // bit 22
    };
  };
} GIZOBSTACLE;

typedef struct GIZOBSTACLESYS_s {
  GIZOBSTACLE *obstacles; // 0x00
  GIZMO **p4;             // 0x04, active gizmos
  u16 count;              // 0x08
  u16 max;                // 0x0a
  u16 active_count;       // 0x0c
  u8 pade[0x10 - 0xe];
  void *pool; // 0x10
} GIZOBSTACLESYS;

typedef struct GIZOBSTACLEPROGRESS_s {
  u32 active[4];  // 0x00
  u32 visible[4]; // 0x10
  u32 a20[4];     // 0x20, flags bit 11
  u32 a30[4];     // 0x30, flags bit 13
  u32 a40[4];     // 0x40, flags bit 14
  u32 a50[4];     // 0x50, flags bit 17
  u32 a60[4];     // 0x60, flags bit 18
  u32 a70[4];     // 0x70, flags bit 19
  u32 a80[4];     // 0x80, flags bit 20
  u32 a90[4];     // 0x90, flags90 bit 21 and f80 > 0
} GIZOBSTACLEPROGRESS;

typedef struct OBSTACLETRIGGER_s {
  i32 type;     // 0x00
  nuvec_s *pos; // 0x04
} OBSTACLETRIGGER;

// GLOBAL: LEGOBATMAN 0x00ab0650
extern OBSTACLETRIGGER GizObstacle_Triggers[16];
// GLOBAL: LEGOBATMAN 0x00ab06d0
extern i32 GizObstacle_TriggerCount;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
void Unk00604f10(void *parts, i32 visible);
void *Unk00603df0(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
void *Unk00603bc0(variptr_u *buf, variptr_u *buf_end, void *pool,
                  struct GAMEANIMSYS_s *anim_sys);
i16 Unk005de820(void *world, i32 id);
void GameAnimSet_Stop(GAMEANIMOBJ *parts);
void Unk00604b00(GAMEANIMOBJ *parts);
void Unk00604b40(GAMEANIMOBJ *parts);

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void GizmoFileReadGameAnimSet(GAMEANIMOBJ *set, void *world,
                              void (*fn)(GAMEANIMOBJ *, u8), u8 version,
                              char *type_name, char *name);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);

// GLOBAL: LEGOBATMAN 0x00ab06e0
extern void (*g_unk00ab06e0)(void *world, GIZOBSTACLE *obstacle);
// GLOBAL: LEGOBATMAN 0x00ab06e8
extern void (*g_unk00ab06e8)(GIZOBSTACLE *obstacle, i32 version);

// FUNCTION: LEGOBATMAN 0x005b6d20
static void Gizobstacle_ReadAnimSetData(GAMEANIMOBJ *object, u8 version) {
  if (object == NULL)
    return;
  u16 fallback;
  u16 *data = (u16 *)object->object_data;
  if (data == NULL) {
    fallback = 0;
    data = &fallback;
  }
  if (version > 7)
    data[0] = EdFileReadShort();
  else if (object->flags20 & 2)
    data[0] |= 1;
}

// FUNCTION: LEGOBATMAN 0x005b6d60
i32 GizObstacles_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  char blowup_name[32];
  char sfx_name[64];
  u8 version = EdFileReadChar();
  sys->count = EdFileReadShort();
  if (sys->count != 0) {
    GIZOBSTACLE *obs = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obs++) {
      EdFileRead(obs->name, 0x10);
      EdFileReadNuVec(&obs->position);
      if (version > 1)
        EdFileReadNuVec(&obs->position2);
      else
        obs->position2 = obs->position;
      obs->f50 = EdFileReadFloat();
      obs->f58 = EdFileReadFloat();
      if (version > 2) {
        EdFileReadNuVec(&obs->v84);
        obs->sb8 = EdFileReadShort();
      } else {
        obs->v84.x = 0.25f;
        obs->v84.y = 0.25f;
        obs->v84.z = 0.25f;
      }
      obs->flags90 = EdFileReadInt();
      if (version >= 12)
        obs->i94 = EdFileReadInt();
      if (version == 6) {
        EdFileReadShort();
        EdFileReadChar();
      }
      obs->bc4 = EdFileReadChar();
      obs->bc5 = EdFileReadChar();
      if (version >= 15) {
        obs->f74 = EdFileReadFloat();
        obs->f70 = EdFileReadFloat();
      }
      if (version >= 17)
        obs->f78 = EdFileReadFloat();
      if (version >= 18)
        obs->f7c = EdFileReadFloat();
      else
        obs->f7c = 1.0f;
      if (version >= 7)
        obs->bc6 = EdFileReadChar();
      else
        obs->bc6 = 0xff;
      GizmoFileReadGameAnimSet(obs->parts, world, Gizobstacle_ReadAnimSetData,
                               version, "GizObstacle", obs->name);
      if (version >= 4)
        obs->f60 = EdFileReadFloat();
      else
        obs->f60 = 1.0f;
      if (version >= 5)
        obs->f64 = EdFileReadFloat();
      else
        obs->f64 = obs->f60;
      if (version >= 8)
        obs->f68 = EdFileReadFloat();
      obs->sbc = -1;
      if (version >= 9) {
        if (version >= 10) {
          i32 len = EdFileReadChar();
          if (len != 0) {
            EdFileRead(blowup_name, len);
            obs->sbc = GizmoBlowupGetNameTableId(blowup_name);
            if (obs->sbc != -1)
              obs->flags |= 0x1000;
          }
        } else {
          obs->sbc = EdFileReadShort();
        }
        obs->sbe = EdFileReadShort();
        obs->sb4 = EdFileReadShort();
        obs->sb6 = EdFileReadShort();
        EdFileReadNuVec(&obs->va4);
      }
      if (version >= 11)
        obs->fb0 = EdFileReadFloat();
      else if (world->area != NULL && (world->area->flags & 1))
        obs->fb0 = 12.0f;
      else
        obs->fb0 = 1.75f;
      obs->sfx[0] = -1;
      obs->sfx[1] = -1;
      if (version >= 13) {
        if (GizmoFileReadName(sfx_name))
          obs->sfx[0] = GetSfxId(sfx_name);
      } else if (g_unk00ab06e0 != NULL) {
        g_unk00ab06e0(world, obs);
      }
      if (version >= 14) {
        if (GizmoFileReadName(sfx_name))
          obs->sfx[1] = GetSfxId(sfx_name);
      }
      if (version >= 16) {
        GizmoFileReadName(obs->name40);
        if (obs->name40 != NULL)
          obs->flags |= 0x200000;
      }
      if (version >= 19) {
        obs->i9c = EdFileReadInt();
        obs->ia0 = EdFileReadInt();
      } else {
        obs->i9c = obs->ia0 = 1;
      }
      if (g_unk00ab06e8 != NULL)
        g_unk00ab06e8(obs, version);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005b7110
void GizObstacles_PostLoad(void *world, void *sys_ptr) {
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    if (obstacle->flags & 0x1000) {
      obstacle->sbc = Unk005de820(world, obstacle->sbc);
      obstacle->flags &= ~0x1000;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005b7170
void GizObstacles_AddLevelSfx(void *world, void *sys_ptr, i32 *sfx_ids,
                              i32 *sfx_count, i32 max_sfx) {
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    if (obstacle->sfx[0] != -1)
      AddLevelSfxFromId(obstacle->sfx[0], sfx_ids, sfx_count, max_sfx);
    if (obstacle->sfx[1] != -1)
      AddLevelSfxFromId(obstacle->sfx[1], sfx_ids, sfx_count, max_sfx);
  }
}

// FUNCTION: LEGOBATMAN 0x005b71f0
void *GizObstacles_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sizeof(GIZOBSTACLESYS));
  sys->max = world->current_level->max_obstacles;
  sys->obstacles = (GIZOBSTACLE *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sys->max * sizeof(GIZOBSTACLE));
  sys->p4 = (GIZMO **)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                      sys->max * sizeof(GIZMO *));
  sys->pool = Unk00603df0(&world->buf104, &world->bufEnd108, 4,
                          (u16)world->current_level->max_obstacle_objects);
  for (i32 i = 0; i < sys->max; i++)
    sys->obstacles[i].parts = (GAMEANIMOBJ *)Unk00603bc0(
        &world->buf104, &world->bufEnd108, sys->pool, world->game_anim_sys);
  world->giz_obstacle_sys = sys;
  return sys;
}

// FUNCTION: LEGOBATMAN 0x005b72c0
static void GizObstacle_SetVisibilityUnk005b72c0(GIZOBSTACLE *obstacle,
                                                 i32 visible) {
  if (obstacle != NULL) {
    Unk00604f10(obstacle->parts, visible);
    obstacle->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005b72f0
void GizmoObstacle_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    GizObstacle_SetVisibilityUnk005b72c0((GIZOBSTACLE *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x005b7330
nuvec_s *GizmoObstacle_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZOBSTACLE *)gizmo->object)->position;
  return NULL;
}

typedef struct OBSTACLEANIMOBJ_s {
  struct OBSTACLEANIMOBJ_s *next; // 0x00
  nuhspecial_s special;           // 0x04
  struct OBSTACLEANIM_s *anim;    // 0x10
  u8 pad14[0x24 - 0x14];
  i16 *object_data; // 0x24
} OBSTACLEANIMOBJ;

int NuSpecialExistsFn(nuhspecial_s *sp);
i32 Unk_SpecialInstanceIx0070f860(nuhspecial_s *sp);
i16 Unk_FindPlatInst005740a0(i32 ix);
extern "C" i32 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *pos);
i32 Unk_GameAnimSetAveragePos00604200(GAMEANIMOBJ *set, nuvec_s *out, i32 a,
                                      i32 b, i32 c);
void GameAnimSet_EvaluateState(GAMEANIMOBJ *set);
void Unk_GameAnimSet00604320(GAMEANIMOBJ *set, nuvec_s *pos, f32 *radius, i32 a,
                             i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x005b7350
static void GizObstacle_Unk005b7350(GIZOBSTACLE *obstacle, i32 mode) {
  obstacle->v28 = obstacle->position;
  obstacle->f6c = 1.0f;
  Unk_GameAnimSet00604320(obstacle->parts, &obstacle->v28, &obstacle->f6c, 0,
                          mode, 1, 1);
}

// FUNCTION: LEGOBATMAN 0x005b7390
static void GizObstacle_ResetUnk005b7390(GIZOBSTACLE *obstacle,
                                         WORLDINFO_s *world) {
  obstacle->control = 1.0f;
  obstacle->flags = (obstacle->flags & 0xffa01ff3) | 3;
  obstacle->f80 = 0.0f;
  if (obstacle->parts == NULL)
    return;
  for (OBSTACLEANIMOBJ *obj = (OBSTACLEANIMOBJ *)obstacle->parts->object_data;
       obj != NULL; obj = obj->next) {
    i16 *data = obj->object_data;
    data[1] = -1;
    if (world->terrain != NULL && !(data[0] & 1) &&
        NuSpecialExistsFn(&obj->special)) {
      data[1] = Unk_FindPlatInst005740a0(
          Unk_SpecialInstanceIx0070f860(&obj->special));
      if (data[1] != -1) {
        obstacle->flags |= 0x8000;
        if (data[0] & 4)
          obstacle->flags |= 0x400000;
      }
    }
    if (data[0] & 2)
      obstacle->flags |= 0x10000;
  }
  obstacle->sba =
      world->scn140 != NULL
          ? (i16)NuPortalWhichRoom(world->scn140, &obstacle->position)
          : -1;
  if (obstacle->flags90 & 2)
    Unk_GameAnimSetAveragePos00604200(obstacle->parts, &obstacle->position2, 0,
                                      1, 1);
  GameAnimSet_EvaluateState(obstacle->parts);
  obstacle->v28 = obstacle->position;
  obstacle->f6c = 1.0f;
  Unk_GameAnimSet00604320(obstacle->parts, &obstacle->v28, &obstacle->f6c, 0, 2,
                          1, 1);
}

// FUNCTION: LEGOBATMAN 0x005b74e0
void GizObstacles_Reset(void *world_ptr, void *sys_ptr, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  GIZOBSTACLEPROGRESS *progress = (GIZOBSTACLEPROGRESS *)progress_ptr;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    GizObstacle_ResetUnk005b7390(obstacle, world);
    if (progress != NULL && i < 0x80) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      obstacle->visible = (progress->visible[word] & bit) != 0;
      obstacle->active = (progress->active[word] & bit) != 0;
      obstacle->b11 = (progress->a20[word] & bit) != 0;
      obstacle->b13 = (progress->a30[word] & bit) != 0;
      obstacle->b14 = (progress->a40[word] & bit) != 0;
      obstacle->b17 = (progress->a50[word] & bit) != 0;
      obstacle->b18 = (progress->a60[word] & bit) != 0;
      obstacle->b19 = (progress->a70[word] & bit) != 0;
      obstacle->b20 = (progress->a80[word] & bit) != 0;
      if ((obstacle->flags90 & 0x200000) && (progress->a90[word] & bit))
        Unk00604f10(obstacle->parts, 0);
    }
  }
  GizObstacle_TriggerCount = 0;
}

// FUNCTION: LEGOBATMAN 0x005b76b0
void GizObstacle_Stop(GIZOBSTACLE *obstacle) {
  if (obstacle != NULL)
    GameAnimSet_Stop(obstacle->parts);
}

i32 GameAnimSet_SetRepeating(GAMEANIMOBJ *set, i32 repeating);
i32 GameAnimSet_Play(GAMEANIMOBJ *set, f32 speed, i32 evaluate_state);

// FUNCTION: LEGOBATMAN 0x005b76d0
void GizObstacle_PlayForwards(GIZOBSTACLE *obstacle) {
  if (obstacle == NULL)
    return;
  GameAnimSet_SetRepeating(obstacle->parts,
                           obstacle->bc4 == 2 && !obstacle->b20);
  if (obstacle->control < 0.0f) {
    GameAnimSet_Play(obstacle->parts, obstacle->control * obstacle->f64, 0);
  } else {
    GameAnimSet_Play(obstacle->parts, obstacle->control * obstacle->f60, 0);
    if (obstacle->bc4 != 4)
      obstacle->f54 = obstacle->f50;
  }
}

// FUNCTION: LEGOBATMAN 0x005b7770
void GizObstacle_PlayBackwards(GIZOBSTACLE *obstacle) {
  if (obstacle == NULL)
    return;
  GameAnimSet_SetRepeating(obstacle->parts,
                           obstacle->bc4 == 2 && !obstacle->b20);
  if (obstacle->control < 0.0f)
    GameAnimSet_Play(obstacle->parts, -obstacle->control * obstacle->f60, 0);
  else
    GameAnimSet_Play(obstacle->parts, -obstacle->control * obstacle->f64, 0);
}

// FUNCTION: LEGOBATMAN 0x005b7800
void GizObstacle_StopLooping(GIZOBSTACLE *obstacle, i32 looping) {
  if (obstacle == NULL)
    return;
  obstacle->b20 = looping;
  GameAnimSet_SetRepeating(obstacle->parts, looping == 0);
}

// GLOBAL: LEGOBATMAN 0x0094176c
extern char *g_unk0094176c;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern char *g_unk00ab364c;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x00960e50
extern i32 g_unk00960e50;
// GLOBAL: LEGOBATMAN 0x00ab06d8
extern i32 (*g_unk00ab06d8)(GIZOBSTACLE *ob, char *o, i32 z);
// GLOBAL: LEGOBATMAN 0x00ab06dc
extern i32 (*g_unk00ab06dc)(GIZOBSTACLE *ob, char *o, i32 z);
extern f32 FRAMETIME;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C" f32 NuFsqrt(f32 f);
void Hint_SetComplete(i32 id);
f32 GameAnimSet_GetCurrentFrame(GAMEANIMOBJ *set);
f32 GameAnimSet_GetStartFrame(GAMEANIMOBJ *set);
f32 GameAnimSet_GetEndFrame(GAMEANIMOBJ *set);
void GameAnimSet_PlayToFrame(GAMEANIMOBJ *set, f32 frame, f32 a, f32 b);
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x005b7840
static i32 FUN_005b7840(GIZOBSTACLE *obstacle, nuvec_s *position) {
  nuvec_s local;
  if (obstacle->bc5 != 5 && obstacle->bc5 != 6)
    return 1;
  NuVecSub(&local, position, &obstacle->position2);
  NuVecRotateY(&local, &local, -(u16)obstacle->sb8);
  if (local.x > obstacle->v84.x)
    return 0;
  if (local.x < -obstacle->v84.x)
    return 0;
  if (local.y > obstacle->v84.y)
    return 0;
  if (local.y < 0.0f)
    return 0;
  if (local.z > obstacle->v84.z)
    return 0;
  if (local.z < -obstacle->v84.z)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005b7900
static i32 FUN_005b7900(GIZOBSTACLE *obstacle, char *object) {
  if ((i8)obstacle->bc6 >= 0) {
    if ((*(u8 *)(object + 0x24d) == 0 &&
         !(*(u32 *)(object + 0x1414) & 0x80000000)) ||
        *(u8 *)(object + 0x251) != obstacle->bc6)
      return 0;
    if (obstacle->b22)
      goto stand_on;
  } else {
  stand_on:
    if ((obstacle->flags90 & 0x10) || obstacle->b22)
      goto check;
  }
  return 1;
check:
  if (*(u8 *)(object + 0x24d) == 0 && !(*(u32 *)(object + 0x1414) & 0x80000000))
    return 0;
  i16 id = *(i16 *)(object + 0x24a);
  if (id >= 0 && obstacle->parts != NULL && (obstacle->flags & 0x8000)) {
    char *node = (char *)obstacle->parts->object_data;
    while (node != NULL) {
      u8 *data = *(u8 **)(node + 0x24);
      if (*(u16 *)(data + 2) == (u16)id)
        return (**(u8 **)(node + 0x24) & 4) ? -1 : 1;
      node = *(char **)node;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b79c0
void GizObstacleUpdate_Proximity(GIZOBSTACLE *obstacle) {
  obstacle->flags &= ~0x400;
  GAMEANIMOBJ *parts;
  i32 state;
  u32 fl = obstacle->flags;
  u32 mask = 0;
  if (*((u8 *)obstacle->parts + 9) != 0 && obstacle->parts->state == 2 &&
      obstacle->bc4 == 0) {
    return;
  }
  f32 ratio;
  f32 acc = 0.0f;
  i32 any = 0;
  f32 rate;
  if (obstacle->f74 != 0.0f) {
    rate = obstacle->f74;
  } else if (obstacle->flags90 & 0x8000) {
    rate = 1.0f;
  } else if (fl & 0x400000) {
    rate = 1.0f;
  } else {
    rate = 0.0f;
  }
  if (!(fl & 0x84000)) {
    f32 dist;
    void *winner = 0;
    char *winObj = 0;
    f32 best = obstacle->f58 * obstacle->f58;
    u8 t = obstacle->bc5;
    if (t == 1 || t == 2 || t == 5 || t == 6) {
      if ((obstacle->flags90 & 0x80000) && (t == 1 || t == 5) &&
          *(i8 *)((char *)g_unk0095f624 + 0x214) != -1 &&
          obstacle->bc6 == 0xff && !(obstacle->flags90 & 0x4435) &&
          !(fl & 0x400000)) {
        dist = NuVecDistSqr((nuvec_s *)((char *)g_unk0095f624 + 0x11c),
                            &obstacle->position2, 0);
        if (dist < best &&
            FUN_005b7840(obstacle,
                         (nuvec_s *)((char *)g_unk0095f624 + 0x11c))) {
          best = dist;
          winner = (char *)g_unk0095f624 + 0x11c;
        }
      }
      if (!(obstacle->flags90 & 1)) {
        OBSTACLETRIGGER *trigger = GizObstacle_Triggers;
        for (i32 i = 0; i < GizObstacle_TriggerCount; i++, trigger++) {
          if (g_unk00ab06d8 &&
              g_unk00ab06d8(obstacle, 0, (i32)&trigger->type)) {
            continue;
          }
          dist = NuVecDistSqr(&obstacle->position2, trigger->pos, 0);
          if (dist < best && FUN_005b7840(obstacle, trigger->pos)) {
            winner = GizObstacle_Triggers[i].pos;
            best = dist;
          }
        }
      }
    }
    char *o = g_unk00ab364c;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o += 0x1648) {
      u32 b = *(u32 *)(o + 0x1fc);
      if (!(b & 1) || !(b & 0x1000) || *(u8 *)(o + 0x257) != 0) {
        continue;
      }
      if (g_unk00960488 != -1 && *(i8 *)(o + 0x9db) == g_unk00960488) {
        continue;
      }
      if (!(*(u8 *)(o + 0x1580) & 1) || (*(u8 *)(o + 0x130c) & 0x20)) {
        continue;
      }
      u8 cl = *(u8 *)(o + 0x24c);
      if (cl != 0xff) {
        mask |= 1 << cl;
      }
      GameObject_s *want = *(GameObject_s **)((char *)obstacle + 0x3c);
      if (want && (char *)want != o) {
        continue;
      }
      u32 d = obstacle->flags90;
      if ((d & 4) && cl == 0xff) {
        continue;
      }
      if ((d & 0x20) && !(b & 0x80)) {
        continue;
      }
      if (*(u64 *)(g_unk0094176c + (*(i8 *)(o + 0x9db) << 4) + 8) & 0x8000) {
        continue;
      }
      if ((d & 0x400) && *(i32 *)(o + 0x1158) == 0) {
        continue;
      }
      if ((d & 0x4000) && !(*(u8 *)(*(char **)(o + 0x54) + 4) & 4)) {
        continue;
      }
      if ((d & 8) && !(*(u32 *)(*(char **)(o + 0x54) + 4) & 0x2000)) {
        continue;
      }
      if (g_unk00ab06d8 && g_unk00ab06d8(obstacle, o, 0)) {
        continue;
      }
      u8 bt = obstacle->bc5;
      if ((bt == 2 || bt == 6) && *(u8 *)(o + 0x24d) == 0 &&
          !(*(u32 *)(o + 0x1414) & 0x80000000) && *(u8 *)(o + 0x131c) != 1) {
        char *node =
            obstacle->parts ? *(char **)((char *)obstacle->parts + 0x24) : 0;
        while (node) {
          i16 idv = ((i16 *)*(char **)(node + 0x24))[1];
          if (idv != -1 && *(i16 *)(o + 0x24a) == idv) {
            break;
          }
          node = *(char **)node;
        }
        if (!node) {
          continue;
        }
      }
      i32 n;
      char *pos = o + 0x19c;
      dist = NuVecDistSqr(&obstacle->position2, (nuvec_s *)pos, 0);
      if (rate > 0.0f) {
        if (!(dist < obstacle->f58 * obstacle->f58)) {
          continue;
        }
        if (!FUN_005b7840(obstacle, (nuvec_s *)pos)) {
          continue;
        }
        n = FUN_005b7900(obstacle, o);
        if (!n) {
          continue;
        }
        if (*(u8 *)(o + 0x24c) != 0xff) {
          mask &= ~(1 << *(u8 *)(o + 0x24c));
        }
        f32 a = *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x124);
        if (obstacle->flags90 & 0x8000) {
          dist = NuFsqrt(dist);
          f32 f = (obstacle->f58 - dist) / obstacle->f58;
          if (f < 0.0f) {
            f = 0.0f;
          } else if (f > 1.0f) {
            f = 1.0f;
          }
          a *= f;
        }
        if (n > 0) {
          acc += a;
          any = 1;
        } else {
          acc -= a;
        }
      } else {
        if (!(dist < obstacle->f58 * obstacle->f58)) {
          continue;
        }
        if (!FUN_005b7840(obstacle, (nuvec_s *)pos) ||
            !FUN_005b7900(obstacle, o)) {
          continue;
        }
        if (g_unk00ab06dc && g_unk00ab06dc(obstacle, o, 0)) {
          continue;
        }
        if (dist < best) {
          best = dist;
          winner = pos;
          winObj = o;
          if (*(u8 *)(o + 0x24c) != 0xff) {
            mask &= ~(1 << *(u8 *)(o + 0x24c));
          }
        } else if ((obstacle->flags90 & 0x2000) && *(u8 *)(o + 0x24c) != 0xff) {
          mask &= ~(1 << *(u8 *)(o + 0x24c));
        }
      }
    }
    if (rate > 0.0f) {
      ratio = acc / rate;
      if (ratio > 1.0f) {
        ratio = 1.0f;
      } else if (ratio < -1.0f) {
        ratio = -1.0f;
      }
      if (ratio >= 1.0f) {
        Hint_SetComplete(g_unk00960e50);
      }
      if (obstacle->f70 > 1.0f &&
          GameAnimSet_GetCurrentFrame(obstacle->parts) >= obstacle->f70 &&
          ratio >= 1.0f) {
        if (obstacle->bc4 == 4) {
          if (obstacle->parts->state == 2) {
            obstacle->flags |= 0x80000;
            obstacle->f54 = obstacle->f50;
          } else {
            ratio = GameAnimSet_GetEndFrame(obstacle->parts);
          }
        } else {
          obstacle->flags |= 0x80000;
        }
      } else {
        f32 mn;
        f32 mx;
        if (obstacle->flags & 0x400000) {
          if ((obstacle->flags90 & 0x100000) && !any) {
            ratio = -1.0f;
          }
          mn = GameAnimSet_GetStartFrame(obstacle->parts);
          mx = GameAnimSet_GetEndFrame(obstacle->parts);
          if (obstacle->f70 > 1.0f) {
            if (obstacle->f70 > mn && obstacle->f70 < mx) {
              mx = obstacle->f70;
            } else if (obstacle->f70 < mn && obstacle->f70 > mx) {
              mx = obstacle->f70;
            }
          }
          f32 mid = (mn + mx) * 0.5;
          ratio = mid + (mx - mid) * ratio;
        } else {
          mn = GameAnimSet_GetStartFrame(obstacle->parts);
          mx = GameAnimSet_GetEndFrame(obstacle->parts);
          if (obstacle->f70 > 1.0f) {
            if (obstacle->f70 > mn && obstacle->f70 < mx) {
              mx = obstacle->f70;
            } else if (obstacle->f70 < mn && obstacle->f70 > mx) {
              mx = obstacle->f70;
            }
          }
          ratio = mn + (mx - mn) * ratio;
        }
      }
      if (!(obstacle->flags & 0x80000)) {
        GameAnimSet_PlayToFrame(obstacle->parts, ratio, obstacle->f60,
                                obstacle->f64);
        return;
      }
    } else {
      if (obstacle->flags90 & 1) {
        if (winner == 0) {
          *(void **)&obstacle->pusher = winObj;
          obstacle->flags |= 0x400;
        }
      } else if (winner != 0 && !((obstacle->flags90 & 0x2000) && mask != 0)) {
        *(void **)&obstacle->pusher = winObj;
        obstacle->flags |= 0x400;
      }
    }
  }
  parts = obstacle->parts;
  state = parts->state;
  if (state == 2 && obstacle->bc4 == 0) {
    return;
  }
  fl = obstacle->flags;
  if (fl & 0x80000) {
    if (state == 2) {
      if (obstacle->f54 > 0.0f) {
        obstacle->f54 -= FRAMETIME;
      }
      if (obstacle->f54 <= 0.0f) {
        obstacle->flags = fl & ~0x80000;
        obstacle->f54 = 0.0f;
      }
      return;
    }
    if (state != 1 || *(f32 *)((char *)parts + 0xc) > 0.0f) {
      GizObstacle_PlayForwards(obstacle);
    }
    obstacle->f54 = obstacle->f50;
    return;
  }
  if (obstacle->bc4 == 4 || state == 0 || state == 2 || state == 4) {
    if (!(fl & 0x22400)) {
      if (obstacle->bc4 == 4 && state == 2 && obstacle->f54 == 0.0f &&
          obstacle->f50 > 0.0f) {
        obstacle->f54 = obstacle->f50;
      }
      if (obstacle->f54 > 0.0f) {
        if (parts->state == 2) {
          obstacle->f54 -= FRAMETIME;
          if (obstacle->f54 <= 0.0f) {
            obstacle->f54 = 0.0f;
            GizObstacle_PlayBackwards(obstacle);
          }
        }
      } else {
        GizObstacle_PlayBackwards(obstacle);
      }
    } else if (state != 1 || *(f32 *)((char *)parts + 0xc) > 0.0f) {
      GizObstacle_PlayForwards(obstacle);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005b8310
void GizObstacleUpdate_NoTrigger(GIZOBSTACLE *obstacle) {
  if ((obstacle->flags90 & 0x800) || obstacle->b13 ||
      obstacle->parts->state != 0) {
    obstacle->b14 = 1;
    GizObstacleUpdate_Proximity(obstacle);
  }
}

void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 unk);

// FUNCTION: LEGOBATMAN 0x005b8350
void Unk_005b8350(void) {}

// FUNCTION: LEGOBATMAN 0x005b8360
void Unk_005b8360(void) {}

// FUNCTION: LEGOBATMAN 0x005b8370
void GizObstacle_ShakeUnk005b8370(void) {
  GameCam_NewShake(g_unk0095f624, 1.0f, 1.0f, 1.0f);
}

typedef struct GIZMOSET_s {
  void *type;    // 0x00
  i32 count;     // 0x04
  i32 max_count; // 0x08
  GIZMO *gizmos; // 0x0c
  void *data;    // 0x10
} GIZMOSET;

struct GIZMOSYS_s {
  GIZMOSET *sets; // 0x00
};

// GLOBAL: LEGOBATMAN 0x0095ff68
extern void (*GizObstacleUpdateFns[])(GIZOBSTACLE *obstacle);
// GLOBAL: LEGOBATMAN 0x0095fd20
extern nuvec_s g_unk0095fd20;
// GLOBAL: LEGOBATMAN 0x00a9602c
extern u32 g_unk00a9602c;
extern i32 obstacle_gizmotype_id;

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
void AddShoveObject(nuhspecial_s *special, i16 platform_id);
i32 IsSfxLooping(i32 id);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *pos);
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
i32 GameAnimSet_JumpToStart(GAMEANIMOBJ *set);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel);

// FUNCTION: LEGOBATMAN 0x005b8390
void GizObstacles_Update(void *world_ptr, void *sys_ptr, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  if (world == NULL || sys == NULL)
    return;
  GIZMOSYS_s *gizmo_sys = world->gizmoSys2b0c;
  if (gizmo_sys == NULL || gizmo_sys->sets == NULL)
    return;
  sys->active_count = 0;
  GIZMOSET *set = &gizmo_sys->sets[obstacle_gizmotype_id];
  GIZMO *gizmo = set->gizmos;
  for (i32 i = 0; i < set->count; i++, gizmo++) {
    GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
    GameObject_s *pusher = obstacle->pusher;
    obstacle->pusher = NULL;
    i32 flickering = 0;
    if (obstacle->flags & 0x200000) {
      obstacle->object3c =
          GetNamedGameObject(g_unk00960894->aiSys2bf8, obstacle->name40);
      obstacle->flags &= ~0x200000;
    }
    if ((obstacle->flags90 & 0x40000) && !(obstacle->parts->flags & 4))
      GameAnimSet_EvaluateState(obstacle->parts);
    if (!(obstacle->flags & 2) || !(obstacle->flags & 5) ||
        obstacle->parts == NULL || (obstacle->flags & 0x40200))
      continue;
    if (obstacle->bc5 == 7) {
      if (obstacle->flags & 8)
        obstacle->pusher = pusher;
      else if (obstacle->bc4 == 1)
        obstacle->control = -1.0f;
      else
        obstacle->control = 0.0f;
      if (obstacle->control != 0.0f)
        GizObstacle_PlayForwards(obstacle);
      else
        GizObstacle_Stop(obstacle);
    } else if (obstacle->techno_controlled && obstacle->control != 0.0f) {
      GizObstacle_PlayForwards(obstacle);
    } else if (obstacle->techno_controlled && obstacle->control == 0.0f) {
      GizObstacle_Stop(obstacle);
    } else if (GizObstacleUpdateFns[obstacle->bc5] != NULL) {
      GizObstacleUpdateFns[obstacle->bc5](obstacle);
    }
    if ((obstacle->parts->flags & 1) || (obstacle->parts->flags & 2) ||
        (obstacle->parts->flags & 4)) {
      GizObstacle_Unk005b7350(obstacle, 2);
      if (obstacle->b16) {
        for (OBSTACLEANIMOBJ *obj =
                 (OBSTACLEANIMOBJ *)obstacle->parts->object_data;
             obj != NULL; obj = obj->next) {
          i16 *data = obj->object_data;
          if (data[0] & 2)
            AddShoveObject(&obj->special, data[1]);
        }
      }
      if (obstacle->control != 0.0f) {
        if (obstacle->sfx[1] != -1) {
          if (obstacle->parts->state == 2 && !(obstacle->parts->flags & 2))
            GameAudio_PlaySfxById(obstacle->sfx[1], &obstacle->v28, 0, 0);
          else if (obstacle->parts->state == 3 &&
                   IsSfxLooping(obstacle->sfx[1]))
            GameAudio_PlaySfxById(obstacle->sfx[1], &obstacle->v28, 0, 0);
        }
        if (obstacle->sfx[0] != -1) {
          if (obstacle->parts->state == 0 && !(obstacle->parts->flags & 2))
            GameAudio_PlaySfxById(obstacle->sfx[0], &obstacle->v28, 0, 0);
          else if (obstacle->parts->state == 1 &&
                   IsSfxLooping(obstacle->sfx[0]))
            GameAudio_PlaySfxById(obstacle->sfx[0], &obstacle->v28, 0, 0);
        }
      }
      if (obstacle->f78 > 0.0f) {
        if (obstacle->flags90 & 0x30000) {
          if ((obstacle->flags90 & 0x10000) && obstacle->parts->state == 0 &&
              !(obstacle->parts->flags & 2))
            GizObstacle_ShakeUnk005b8370();
          if ((obstacle->flags90 & 0x20000) && obstacle->parts->state == 2 &&
              !(obstacle->parts->flags & 2))
            GizObstacle_ShakeUnk005b8370();
        } else {
          GizObstacle_ShakeUnk005b8370();
        }
      }
    }
    if (obstacle->parts->state == 2)
      obstacle->flags &= ~0x20000;
    if (obstacle->bc4 == 0 || obstacle->bc4 == 3 ||
        (obstacle->flags90 & 0x80)) {
      if (((obstacle->parts->flags & 2) ||
           obstacle->parts->animated_object_count == 0) &&
          obstacle->parts->state == 2) {
        if (obstacle->flags90 & 0x200000)
          obstacle->f80 = 2.5f;
        if (obstacle->sbc != -1 || obstacle->sbe != 0) {
          if (obstacle->sbc != -1) {
            if (obstacle->flags90 & 0x200) {
              for (OBSTACLEANIMOBJ *obj =
                       obstacle->parts != NULL
                           ? (OBSTACLEANIMOBJ *)obstacle->parts->object_data
                           : NULL;
                   obj != NULL; obj = obj->next) {
                nuvec_s *pos = NuSpecialGetDrawPos(&obj->special);
                if (pos != NULL)
                  GizmoBlowUpTypeBlowUp(world, obstacle->sbc, pos);
              }
            } else {
              GizmoBlowUpTypeBlowUp(world, obstacle->sbc, &obstacle->v28);
            }
            Unk00604f10(obstacle->parts, 0);
            obstacle->flags |= 0x40000;
          }
          if (obstacle->sbe != 0 &&
              (!(obstacle->flags & 0x800) || (obstacle->flags90 & 0x80))) {
            nuvec_s position;
            nuvec_s direction;
            NuVecAdd(&position, &obstacle->v28, &obstacle->va4);
            NuVecRotateX(&direction, &g_unk0095fd20, (u16)obstacle->sb4);
            NuVecRotateY(&direction, &direction, (u16)obstacle->sb6);
            AddPickups((u16)obstacle->sbe, 0, 0, 0, &position, &direction, 2.0f,
                       -1, obstacle->fb0, 2000000.0f, NULL, 1, 0);
            obstacle->flags |= 0x800;
          }
        }
        if (obstacle->bc4 == 3 && !(obstacle->flags90 & 0x200000)) {
          GameAnimSet_JumpToStart(obstacle->parts);
          GizObstacle_Unk005b7350(obstacle, 2);
          Unk00604f10(obstacle->parts, 1);
          obstacle->flags &= ~0x40000;
        }
      }
      if ((obstacle->flags90 & 0x200000) && obstacle->parts->state == 2 &&
          (obstacle->bc4 == 0 || obstacle->bc4 == 3)) {
        flickering = 1;
        if (obstacle->f80 > 0.0f) {
          obstacle->f80 -= FRAMETIME;
          if (obstacle->f80 < 0.0f) {
            obstacle->f80 = 0.0f;
            if (obstacle->bc4 == 3) {
              GameAnimSet_JumpToStart(obstacle->parts);
              GizObstacle_Unk005b7350(obstacle, 2);
              Unk00604f10(obstacle->parts, 1);
              obstacle->flags &= ~0x40000;
            } else {
              Unk00604f10(obstacle->parts, 0);
            }
          } else {
            Unk00604f10(obstacle->parts, g_unk00a9602c % 6 < 3);
          }
        }
      }
    }
    if (!(obstacle->flags & 0x40000) && !flickering &&
        (obstacle->flags90 & 0x1800))
      sys->p4[sys->active_count++] = gizmo;
    obstacle->control = 1.0f;
    obstacle->flags &= ~0xc;
  }
  GizObstacle_TriggerCount = 0;
}

// FUNCTION: LEGOBATMAN 0x005b8990
void GizObstacles_AddTrigger(nuvec_s *pos, i32 type) {
  if (pos != NULL && GizObstacle_TriggerCount < 16) {
    GizObstacle_Triggers[GizObstacle_TriggerCount].pos = pos;
    GizObstacle_Triggers[GizObstacle_TriggerCount].type = type;
    GizObstacle_TriggerCount++;
  }
}

// FUNCTION: LEGOBATMAN 0x005b89c0
void GizObstacle_SetTechnoControlled(GIZOBSTACLE *obstacle, f32 control) {
  obstacle->techno_controlled = 1;
  obstacle->control = control;
}

// FUNCTION: LEGOBATMAN 0x005b89e0
void GizObstacle_SetPushControlled(GIZOBSTACLE *obstacle, GameObject_s *pusher,
                                   f32 control) {
  if (obstacle->bc4 != 0 || obstacle->parts->state != 2 ||
      (obstacle->flags90 & 0x100)) {
    obstacle->push_controlled = 1;
    obstacle->control = control;
    obstacle->pusher = pusher;
  }
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005b8a20
GIZOBSTACLE *GizObstacle_FindNearest(GIZOBSTACLESYS *sys, nuvec_s *position,
                                     GameObject_s *use_average,
                                     f32 *distance_out, i32 type) {
  nuvec_s average;
  if (sys != NULL) {
    f32 best = 1000000000.0f;
    GIZOBSTACLE *found = NULL;
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
      if ((type == -1 || obstacle->bc5 == type) && obstacle->visible &&
          obstacle->active && !obstacle->b18) {
        f32 distance;
        if (use_average != NULL && obstacle->parts != NULL) {
          if (!Unk_GameAnimSetAveragePos00604200(obstacle->parts, &average, 2,
                                                 1, 0))
            continue;
          distance = NuVecDistSqr(position, &average, NULL);
        } else {
          distance = NuVecDistSqr(position, &obstacle->position, NULL);
        }
        if (distance < best) {
          best = distance;
          found = obstacle;
        }
      }
    }
    if (distance_out != NULL)
      *distance_out = best;
    return found;
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x00ab06e4
extern void (*g_unk00ab06e4)(void *world, GIZOBSTACLE *obstacle);

void GameAnimSet_DrawReflection(GAMEANIMOBJ *set, i32 axis, f32 offset,
                                i32 unk);

// FUNCTION: LEGOBATMAN 0x005b8b20
void GizObstacles_Draw(void *world_ptr, void *sys_ptr, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    if (obstacle->visible &&
        (obstacle->sba < 0 || world->p2ad8[obstacle->sba] != 0) &&
        !obstacle->b18) {
      if (obstacle->flags90 & 0x40)
        GameAnimSet_DrawReflection(obstacle->parts, 2, obstacle->f68, 0);
      if (g_unk00ab06e4 != NULL)
        g_unk00ab06e4(world, obstacle);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005b8bc0
i32 GizObstacles_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_obstacles;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b8be0
void GizObstacles_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                            void *sys_ptr) {
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->obstacles[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->obstacles[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005b8c40
char *GizmoObstacle_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZOBSTACLE *)gizmo->object)->name : NULL;
}

struct OBSTACLEANIM_s {
  u8 pad0[0x4c];
  f32 frame; // 0x4c
};

// FUNCTION: LEGOBATMAN 0x005b8c50
i32 GizmoObstacle_GetOutput(GIZMO *gizmo, i32 output, i32 force) {
  GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
  if (obstacle == NULL)
    return 0;
  if ((obstacle->visible && obstacle->active) || force) {
    switch (output) {
    case 0:
      if (obstacle->parts != NULL && obstacle->parts->state == 2)
        return 1;
      break;
    case 1:
      if (obstacle->parts != NULL && obstacle->parts->state != 0)
        return 1;
      break;
    case 2:
      if (obstacle->parts != NULL && (obstacle->flags & 0x400))
        return 1;
      break;
    case 3:
      if (obstacle->parts != NULL && obstacle->parts->state == 0)
        return 1;
      break;
    case 4:
      if (obstacle->parts != NULL && obstacle->parts->state == 1)
        return 1;
      break;
    case 5:
      if (obstacle->b18)
        return 1;
    case 6: {
      OBSTACLEANIMOBJ *obj = (OBSTACLEANIMOBJ *)obstacle->parts->object_data;
      if (obj != NULL && obj->anim != NULL &&
          obj->anim->frame >= (f32)obstacle->i9c &&
          obj->anim->frame <= (f32)obstacle->ia0)
        return 1;
    } break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b8d90
char *GizmoObstacle_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "AtEnd";
  case 1:
    return "NotAtStart";
  case 2:
    return "Proximity";
  case 3:
    return "AtStart";
  case 4:
    return "PlayingForward";
  case 5:
    return "Destroyed";
  case 6:
    return "WithinActiveFrames";
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005b8df0
i32 GizmoObstacle_GetNumOutputs(GIZMO *gizmo) { return 7; }

// FUNCTION: LEGOBATMAN 0x005b8e00
void *GizObstacles_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZOBSTACLEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005b8e20
void GizObstacles_ClearProgress(void *world, void *progress_ptr) {
  GIZOBSTACLEPROGRESS *progress = (GIZOBSTACLEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->a20, 0, sizeof(progress->a20));
    memset(progress->a30, 0, sizeof(progress->a30));
    memset(progress->a40, 0, sizeof(progress->a40));
    memset(progress->a50, 0, sizeof(progress->a50));
    memset(progress->a60, 0, sizeof(progress->a60));
    memset(progress->a70, 0, sizeof(progress->a70));
    memset(progress->a80, 0, sizeof(progress->a80));
    memset(progress->a90, 0, sizeof(progress->a90));
  }
}

// FUNCTION: LEGOBATMAN 0x005b8ed0
GIZOBSTACLE *GizObstacle_FindByName(GIZOBSTACLESYS *sys, char *name) {
  if (sys != NULL && name != NULL) {
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
      if (NuStrICmp(obstacle->name, name) == 0)
        return obstacle;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005b8f20
void GizObstacle_JumpToStart(GIZOBSTACLE *obstacle) {
  if (obstacle != NULL && obstacle->parts != NULL)
    Unk00604b40(obstacle->parts);
}

// FUNCTION: LEGOBATMAN 0x005b8f40
void GizObstacle_JumpToEnd(GIZOBSTACLE *obstacle) {
  if (obstacle != NULL && obstacle->parts != NULL)
    Unk00604b00(obstacle->parts);
}

// FUNCTION: LEGOBATMAN 0x005b8f60
void GizObstacles_StoreProgress(void *world, void *sys_ptr,
                                void *progress_ptr) {
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  GIZOBSTACLEPROGRESS *progress = (GIZOBSTACLEPROGRESS *)progress_ptr;
  GizObstacles_ClearProgress(world, progress);
  if (progress == NULL)
    return;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    if (i >= 128)
      break;
    i32 word = i / 32;
    u32 bit = 1 << (i & 31);
    if (!obstacle->visible)
      progress->visible[word] &= ~bit;
    if (!obstacle->active)
      progress->active[word] &= ~bit;
    if (obstacle->flags & 0x800)
      progress->a20[word] |= bit;
    if (obstacle->flags & 0x2000)
      progress->a30[word] |= bit;
    if (obstacle->flags & 0x4000)
      progress->a40[word] |= bit;
    if (obstacle->flags & 0x20000)
      progress->a50[word] |= bit;
    if (obstacle->flags & 0x40000)
      progress->a60[word] |= bit;
    if (obstacle->flags & 0x80000)
      progress->a70[word] |= bit;
    if (obstacle->flags & 0x100000)
      progress->a80[word] |= bit;
    if ((obstacle->flags90 & 0x200000) && obstacle->f80 > 0.0f)
      progress->a90[word] |= bit;
  }
}

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

void NewBuzz(nupad_s *pad, f32 duration, i32 flags);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x005b9070
i32 GizObstacles_Hit(void *world, GIZOBSTACLE *obstacle, nuvec_s *position,
                     i32 player, i32 unk) {
  if (!obstacle->visible || !obstacle->active || obstacle->b18)
    return 0;
  if (obstacle->flags90 & 0x800) {
    obstacle->b17 = 1;
    if (player != -1 && (Player[player]->b1fc & 0x80))
      NewBuzz(Player[player]->p112c->pad0, 0.1f, 0);
    return 1;
  }
  if (obstacle->flags90 & 0x1000) {
    if (obstacle->sbc != -1) {
      if (obstacle->flags90 & 0x200) {
        if (obstacle->parts != NULL) {
          for (OBSTACLEANIMOBJ *obj =
                   (OBSTACLEANIMOBJ *)obstacle->parts->object_data;
               obj != NULL; obj = obj->next) {
            nuvec_s *pos = NuSpecialGetDrawPos(&obj->special);
            if (pos != NULL)
              GizmoBlowUpTypeBlowUp((WORLDINFO_s *)world, obstacle->sbc, pos);
          }
        }
      } else {
        GizmoBlowUpTypeBlowUp((WORLDINFO_s *)world, obstacle->sbc,
                              &obstacle->v28);
      }
    }
    Unk00604b00(obstacle->parts);
    GizObstacle_Unk005b7350(obstacle, 2);
    Unk00604f10(obstacle->parts, 0);
    obstacle->b18 = 1;
    if (player != -1 && (Player[player]->b1fc & 0x80))
      NewBuzz(Player[player]->p112c->pad0, 0.1f, 0);
    return 1;
  }
  return 0;
}

// Raw views of what the bolt_hit_plat slot reads.
typedef struct BOLT_s {
  u8 pad0[4];
  GameObject_s *owner; // 0x04
  u8 pad8[0x88 - 8];
  nuvec_s position; // 0x88
  u8 pad94[0xac - 0x94];
  nuvec_s direction; // 0xac
  u8 padb8[0x100 - 0xb8];
  i16 plat_id; // 0x100
  u8 pad102;
  u8 type_id; // 0x103
} BOLT_s;

typedef struct OBSTACLEGIZMOSET_s {
  u32 pad0;
  GIZMO **gizmos; // 0x04
  u32 pad8;
  u16 count; // 0x0c
} OBSTACLEGIZMOSET;

struct BoltTypeKw_s {
  u8 pad0[0x3a];
  u8 b3a; // 0x3a
  u8 pad3b[0x58 - 0x3b];
  u64 flags58; // 0x58
  u8 pad60[0x64 - 0x60];
  f32 near_distance; // 0x64
  f32 mid_distance;  // 0x68
  u16 near_angle;    // 0x6c
  u16 mid_angle;     // 0x6e
  u16 far_angle;     // 0x70
};

struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);

// FUNCTION: LEGOBATMAN 0x005b91a0
i32 GizObstacles_BoltHitPlat(void *world, void *set_ptr, BOLT_s *bolt,
                             u8 *unk) {
  OBSTACLEGIZMOSET *set = (OBSTACLEGIZMOSET *)set_ptr;
  GIZOBSTACLE *obstacle;
  if (set != NULL) {
    for (i32 i = 0; i < set->count; i++) {
      obstacle = (GIZOBSTACLE *)set->gizmos[i]->object;
      if (obstacle->visible && obstacle->active && obstacle->b15 &&
          !obstacle->b18) {
        OBSTACLEANIMOBJ *obj = (OBSTACLEANIMOBJ *)obstacle->parts->object_data;
        if (obj != NULL) {
          for (; obj != NULL; obj = obj->next) {
            if (obj->object_data[1] == bolt->plat_id)
              goto found;
          }
        }
      }
    }
  }
  return 0;
found:
  BoltTypeKw_s *type = BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
  GizObstacles_Hit(world, obstacle, &bolt->position,
                   bolt->owner != NULL ? bolt->owner->b24c : -1, type->b3a);
  return 1;
}

struct bolt_s;
void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal,
                           u8 *processed);
void NewRumble(nupad_s *pad, float strength, i32);
void GameCam_HitJudder(void);
i32 SphereSphereOverlap(nuvec_s *a, f32 radius_a, nuvec_s *b, f32 radius_b);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
float NuVecNorm(nuvec_s *out, nuvec_s *v);

struct GizForceBoltSys {
  u8 pad0[0xc];
  void (*stop_targeting)(GameObject_s *object, nuvec_s *points,
                         i32 a); // 0x0c
};

// GLOBAL: LEGOBATMAN 0x00962094
extern GizForceBoltSys *BoltSys;
// GLOBAL: LEGOBATMAN 0x009ca8c4
extern LEVELDATA_s *g_unk009ca8c4;
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;
// GLOBAL: LEGOBATMAN 0x008510bc
extern f32 g_unk008510bc;
extern char *WORLD;

float NuVecDot(nuvec_s *a, nuvec_s *b);
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

// FUNCTION: LEGOBATMAN 0x005b9260
GIZMO *GizObstacles_GetBestBoltTarget(void *set_ptr, f32 *output_distance,
                                      nuvec_s *output_position,
                                      nuvec_s *output_velocity,
                                      GameObject_s *object, nuvec_s *origin,
                                      nuvec_s *direction, f32 radius,
                                      f32 range_squared, i32 directional,
                                      i32 planar, i32 bolt_id) {
  GIZOBSTACLESYS *set = (GIZOBSTACLESYS *)set_ptr;
  BoltTypeKw_s *type = BoltType_FindByID(bolt_id, (BTWorld_s *)g_unk00960894);
  if (set != NULL && set->pool != NULL && type != NULL) {
    f32 best_distance = 1000000000.0f;
    GIZMO *best = NULL;
    GIZMO *previous = NULL;
    nuvec_s *previous_position = NULL;
    nuvec_s *best_position = NULL;
    nuvec_s aim = *direction;
    nuvec_s minimum;
    nuvec_s maximum;
    minimum.x = origin->x - radius;
    minimum.z = origin->z - radius;
    maximum.x = origin->x + radius;
    maximum.z = origin->z + radius;
    if (directional != 0 && (type->flags58 & 0x20000) != 0) {
      aim.y = 0.0f;
      NuVecNorm(&aim, &aim);
    }
    OBSTACLEGIZMOSET *system = (OBSTACLEGIZMOSET *)set->pool;
    for (i32 index = 0; index < system->count; ++index) {
      GIZMO *gizmo = system->gizmos[index];
      GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
      nuvec_s *target;
      nuvec_s delta;
      f32 distance;
      f32 dot;
      u16 angle;
      if (!obstacle->visible || !obstacle->active || obstacle->b18) {
        continue;
      }
      target = &obstacle->v28;
      if (obstacle->v28.x < minimum.x || obstacle->v28.x > maximum.x ||
          obstacle->v28.z < minimum.z || obstacle->v28.z > maximum.z) {
        continue;
      }
      distance = planar == 0 ? NuVecDistSqr(target, origin, &delta)
                             : NuVecXZDistSqr(target, origin, &delta);
      if (!(distance < range_squared)) {
        continue;
      }
      if (directional == 0) {
        NuVecRotateY(
            &aim, &v001,
            NuAtan2D(obstacle->v28.x - origin->x, obstacle->v28.z - origin->z));
      }
      if ((type->flags58 & 0x20000) != 0) {
        delta.y = 0.0f;
      }
      NuVecNorm(&delta, &delta);
      dot = NuVecDot(&delta, &aim);
      if (distance < type->near_distance && directional != 0) {
        angle = type->near_angle;
      } else if (type->mid_distance > distance) {
        angle = type->mid_angle;
      } else {
        angle = type->far_angle;
      }
      if (!(dot > NuCosApprox(angle))) {
        continue;
      }
      if (distance < best_distance) {
        if (object != NULL && (GameObject_s *)gizmo == object->target1150) {
          previous = gizmo;
          previous_position = target;
        } else {
          best_distance = distance;
          best = gizmo;
          best_position = target;
        }
      }
    }
    if (best != NULL) {
      *output_position = *best_position;
      *output_distance = best_distance;
      output_velocity->x = 0.0f;
      output_velocity->y = 0.0f;
      output_velocity->z = 0.0f;
      return best;
    }
    if (previous != NULL) {
      *output_position = *previous_position;
      *output_distance = 1000000000.0f;
      output_velocity->x = 0.0f;
      output_velocity->y = 0.0f;
      output_velocity->z = 0.0f;
      return previous;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005b95d0
i32 GizObstacles_BoltHit(void *world, void *set_ptr, GameObject_s *attacker,
                         nuvec_s *points, i32 point_count, f32 radius,
                         nuvec_s *minimum, nuvec_s *maximum, BOLT_s *bolt,
                         i32 hit_type, u8 *hit_flags) {
  OBSTACLEGIZMOSET *set = (OBSTACLEGIZMOSET *)set_ptr;
  GIZOBSTACLE *nearest = NULL;
  f32 nearest_distance = g_unk00851344;
  if (set != NULL) {
    for (i32 i = 0; i < set->count; i++) {
      GIZOBSTACLE *obstacle = (GIZOBSTACLE *)set->gizmos[i]->object;
      if (!obstacle->visible || !obstacle->active || obstacle->b18) {
        continue;
      }
      if (((WORLDINFO_s *)world)->current_level == g_unk009ca8c4 &&
          obstacle->b15) {
        continue;
      }
      if (maximum->x < obstacle->v28.x - obstacle->f6c ||
          minimum->x > obstacle->v28.x + obstacle->f6c ||
          maximum->z < obstacle->v28.z - obstacle->f6c ||
          minimum->z > obstacle->v28.z + obstacle->f6c ||
          maximum->y < obstacle->v28.y - obstacle->f6c ||
          minimum->y > obstacle->v28.y + obstacle->f6c) {
        continue;
      }
      for (i32 j = point_count - 1; j >= 0; j--) {
        if (!SphereSphereOverlap(&obstacle->v28, obstacle->f6c, &points[j],
                                 radius)) {
          continue;
        }
        f32 distance = NuVecDistSqr(attacker ? &attacker->v80 : &points[j],
                                    &obstacle->v28, 0);
        if (distance < nearest_distance) {
          nearest_distance = distance;
          nearest = obstacle;
        }
        break;
      }
    }
    if (nearest != NULL) {
      if (hit_type != 2 && hit_type != 7 && bolt != NULL) {
        BoltType_FindByID(bolt->type_id, (BTWorld_s *)WORLD);
        Cheats_CheckFlags(2);
      }
      BoltTypeKw_s *type = BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
      if (GizObstacles_Hit(world, nearest, &bolt->position,
                           bolt->owner != NULL ? bolt->owner->b24c : -1,
                           type->b3a)) {
        if (attacker != NULL) {
          NewRumble(attacker->p112c->pad0, g_unk008510bc, 0);
          GameCam_HitJudder();
        }
      } else {
        nuvec_s normal;
        NuVecSub(&normal, &nearest->v28, &bolt->position);
        NuVecNorm(&normal, &normal);
        Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->direction, &normal,
                              hit_flags);
      }
      if (BoltSys->stop_targeting != NULL) {
        BoltSys->stop_targeting(attacker, points, 1);
      }
      return 1;
    }
  }
  return 0;
}

void GizmoObstacle_Activate(GIZMO *gizmo, i32 active);
i32 GizmoObstacle_ActivateRev(GIZMO *gizmo, i32 value, i32 query);

// GLOBAL: LEGOBATMAN 0x0095ff24
i32 obstacle_gizmotype_id = -1;

struct Unk5b9aaItem {
  char pad[0xbe];
  u16 v;
  char pad1[0xcc - 0xc0];
};
struct Unk5b9aaList {
  Unk5b9aaItem *items;
  char pad[4];
  u16 count;
};
struct Unk5b9aaObj {
  char pad[0x47b4];
  Unk5b9aaList *list;
};

extern char *WORLD;
extern i16 g_unk0096193c;
extern i32 g_unk00aca58c;
extern u8 g_unk00ab0648;

// FUNCTION: LEGOBATMAN 0x005b98a0
i32 Unk5b98a0(void) {
  f32 d = 0.0f;
  f32 limit = 9999.0f;
  char *p = (char *)Obj;
  if (g_unk0096193c == -1 || g_unk00aca58c != 0) {
    return 0;
  }
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, p += 0x1648) {
    if (p != NULL && (*(u8 *)(p + 0x1fc) & 1) && *(u8 *)(p + 0x257) == 0 &&
        *(u8 *)(p + 0x24c) != 0xff &&
        (*(u32 *)(*(char **)(*(char **)(p + 0x54) + 0x24) + 0x13c) &
         0x800000)) {
      GIZOBSTACLE *o =
          GizObstacle_FindNearest(*(GIZOBSTACLESYS **)((char *)WORLD + 0x47b4),
                                  (nuvec_s *)(p + 0x80), NULL, &d, 7);
      if (d < limit) {
        limit = d;
      }
      if ((o != NULL && (*(u8 *)((char *)o + 0xc8) & 1) && limit < 4.0f) ||
          g_unk00ab0648 != 0) {
        g_unk00ab0648 = 0;
        return 1;
      }
    }
  }
  return 0;
}

extern GameObject_s *player;
extern GameObject_s *player2;

// STUB: LEGOBATMAN 0x005b99c0
i32 FUN_005b99c0(void) {
  if (g_unk00960894->giz_obstacle_sys) {
    GIZOBSTACLE *ob = g_unk00960894->giz_obstacle_sys->obstacles;
    for (i32 i = 0; i < g_unk00960894->giz_obstacle_sys->count; i++, ob++) {
      if ((ob->flags & 2) && (ob->flags & 1) && !(ob->flags & 0x40000) &&
          ob->f74 > 1.0f) {
        if ((player != NULL &&
             NuVecDistSqr(&player->position, &ob->position, NULL) < 2.25f) ||
            (player2 != NULL &&
             NuVecDistSqr(&player2->position, &ob->position, NULL) < 2.25f)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b9aa0
i32 FUN_005b9aa0(Unk5b9aaObj *obj) {
  i32 total = 0;
  Unk5b9aaList *list = obj->list;
  if (list != 0) {
    Unk5b9aaItem *it = list->items;
    if (it != 0) {
      i32 n = list->count;
      if (n > 0) {
        do {
          total += it->v;
          it++;
          n--;
        } while (n != 0);
      }
    }
  }
  return total;
}

i32 GameAnimSet_JumpToStart(GAMEANIMOBJ *set);

// FUNCTION: LEGOBATMAN 0x005b9ae0
void GizmoObstacle_Activate(GIZMO *gizmo, i32 activate) {
  if (gizmo == NULL) {
    return;
  }
  GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
  if (activate) {
    if (!(obstacle->flags & 1)) {
      GameAnimSet_JumpToStart(obstacle->parts);
    }
  } else if (obstacle->flags & 1) {
    obstacle->flags |= 0x100000;
    GameAnimSet_SetRepeating(obstacle->parts, 0);
    obstacle->flags &= ~0x100000;
  }
  obstacle->flags &= ~0x400;
  obstacle->active = activate != 0;
  if (activate) {
    obstacle->flags &= ~0x40200;
    GameAnimSet_EvaluateState(obstacle->parts);
  }
}

// FUNCTION: LEGOBATMAN 0x005b9b80
i32 GizmoObstacle_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo == NULL) {
    return 0;
  }
  GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
  if (obstacle == NULL) {
    return 0;
  }
  if ((obstacle->flags & 0x200) &&
      (obstacle->parts->state == 2 || obstacle->parts->state == 1)) {
    obstacle->flags = (obstacle->flags & ~0x200) | 1;
  }
  if (obstacle->flags & 0x2000) {
    obstacle->flags = (obstacle->flags & ~0x200) | 1;
  }
  if (query & 1) {
    if (value == ((obstacle->flags >> 9) & 1) &&
        (!(query & 4) || ((obstacle->flags >> 1) & 1) != value)) {
      return 0;
    }
    if (value == 1 && (obstacle->flags & 0x2000)) {
      return 0;
    }
    return 1;
  }
  if (value) {
    obstacle->flags |= 0x100000;
    GameAnimSet_SetRepeating(obstacle->parts, 0);
    GizObstacle_PlayBackwards(obstacle);
    obstacle->flags = (obstacle->flags & ~0x100001) | 0x200;
    return 1;
  }
  obstacle->flags = (obstacle->flags & ~0x200) | 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005b9c80
void FUN_005b9c80(GIZOBSTACLE *obstacle) {
  if (obstacle->flags90 & 0x800) {
    obstacle->flags |= 0x4000;
    GizObstacleUpdate_Proximity(obstacle);
  } else if (!(obstacle->flags & 0x4000) &&
             (!obstacle->parts->state || obstacle->parts->state == 4)) {
    GizObstacle_PlayForwards(obstacle);
  }
}

// FUNCTION: LEGOBATMAN 0x005b9cd0
ADDGIZMOTYPE *GizObstacles_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00960030
  static char *name = "GizObstacle";
  // GLOBAL: LEGOBATMAN 0x00ab06f0
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZOBSTACLEPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizObstacles_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizObstacles_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = GizObstacles_Update;
  addtype.fns.draw_fn = GizObstacles_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoObstacle_GetGizmoName;
  addtype.fns.get_output_fn = GizmoObstacle_GetOutput;
  addtype.fns.get_output_name_fn = GizmoObstacle_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoObstacle_GetNumOutputs;
  addtype.fns.activate_fn = GizmoObstacle_Activate;
  addtype.fns.activate_rev_fn = GizmoObstacle_ActivateRev;
  addtype.fns.set_visibility_fn = GizmoObstacle_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoObstacle_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = GizObstacles_BoltHitPlat;
  addtype.fns.get_best_bolt_target_fn = (void *)GizObstacles_GetBestBoltTarget;
  addtype.fns.bolt_hit_fn = (void *)GizObstacles_BoltHit;
  addtype.fns.allocate_progress_data_fn = GizObstacles_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizObstacles_ClearProgress;
  addtype.fns.store_progress_fn = GizObstacles_StoreProgress;
  addtype.fns.reset_fn = GizObstacles_Reset;
  addtype.fns.reserve_buffer_space_fn = GizObstacles_ReserveBufferSpace;
  addtype.fns.load_fn = GizObstacles_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizObstacles_PostLoad;
  addtype.fns.add_level_sfx_fn = GizObstacles_AddLevelSfx;
  obstacle_gizmotype_id = type_id;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x005b9e20
void Unk_005b9e20(void) {}
