// gameapi/gizturret_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numusic/sfx_id.h"
#include "ai/aisys_alloc.h"
#include "area_unk.h"
#include "gizmo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct GIZTURRET_s {
  u32 pad0[2];
  char name[0x10];  // 0x08
  void *parts;      // 0x18
  char *anim1c;     // 0x1c, primary anim object (special at +4)
  char *anim20;     // 0x20, secondary anim object
  nuvec_s position; // 0x24
  nuvec_s v30;      // 0x30
  nuvec_s v3c;      // 0x3c
  nuvec_s v48;      // 0x48
  i32 pitch;        // 0x54
  i32 i58;          // 0x58
  i32 i5c;          // 0x5c
  i32 yaw;          // 0x60
  i32 i64;          // 0x64
  i32 i68;          // 0x68
  i32 i6c;          // 0x6c
  i32 i70;          // 0x70
  nuvec_s v74[4];   // 0x74, muzzle offsets
  numtx_s mtxa4;    // 0xa4, primary relative to secondary
  void *opponent;   // 0xe4
  struct TurretCandidate *controller; // 0xe8
  f32 fec;                            // 0xec
  f32 ff0;                            // 0xf0
  f32 ff4;                            // 0xf4
  f32 fire_cooldown;                  // 0xf8
  f32 ffc;                            // 0xfc
  f32 f100;                           // 0x100
  f32 f104;                           // 0x104
  u32 flags108;                       // 0x108
  i16 s10c;                           // 0x10c
  u8 pad10e[0x110 - 0x10e];
  i16 s110;         // 0x110
  i16 s112;         // 0x112
  nuvec_s v114;     // 0x114
  f32 f120;         // 0x120
  i16 s124;         // 0x124, resolved in PostLoad when flags bit 8 is set
  i16 sfx126;       // 0x126
  i16 s128;         // 0x128
  i16 sfx12a;       // 0x12a
  i8 opponent_type; // 0x12c
  char b12d;        // 0x12d
  u8 b12e;          // 0x12e
  u8 b12f;          // 0x12f
  u8 b130;          // 0x130
  u8 shots;         // 0x131
  u8 fired;         // 0x132
  u8 pad133;
  i16 s134; // 0x134
  u8 pad136[0x138 - 0x136];
  i16 sfx138; // 0x138
  u16 b0 : 1;
  u16 active : 1;  // 0x13a bit 1
  u16 visible : 1; // 0x13a bit 2
  u16 b3 : 1;
  u16 b4 : 1;
  u16 b5 : 1;
  u16 b6 : 1;
  u16 b7 : 1;
  u16 b8 : 1;
  u16 b9 : 1;
  u16 b10 : 1;
  u16 b11 : 1;
  u16 b12 : 1;
  u16 b13 : 1;
} GIZTURRET_s;

typedef struct GIZTURRETSYS_s {
  GIZTURRET_s *turrets; // 0x00
  void *pool;           // 0x04
  u16 count;            // 0x08
  u16 max;              // 0x0a
  i8 opponent_cursor;   // 0x0c
} GIZTURRETSYS_s;

typedef struct GIZTURRETPROGRESS_s {
  u32 active[2];  // 0x00
  u32 visible[2]; // 0x08
  u32 a10[2];     // 0x10
  u32 a18[2];     // 0x18
  u32 a20[2];     // 0x20
  u32 a28[2];     // 0x28
  u8 shots[0x40]; // 0x30
} GIZTURRETPROGRESS;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void Unk00604f10(void *parts, i32 visible);
i16 Unk005de820(void *world, i32 id);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
struct GAMEANIMOBJPOOL_s;
struct GAMEANIMSYS_s;
struct GAMEANIMSET_s;
GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *end,
                                                i32 object_data_size,
                                                i32 capacity);
GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end,
                                  GAMEANIMOBJPOOL_s *object_pool,
                                  GAMEANIMSYS_s *system);

// GLOBAL: LEGOBATMAN 0x00ad1fec
extern char GizTurret_OutputNameBuf[];

typedef struct TURRETANIMOBJ_s {
  struct TURRETANIMOBJ_s *next; // 0x00
  u8 pad4[0x24 - 4];
  u8 *object_data; // 0x24
} TURRETANIMOBJ;

typedef struct TURRETANIMSET_s {
  u8 pad0[0x24];
  TURRETANIMOBJ *objects; // 0x24
} TURRETANIMSET;

// GLOBAL: LEGOBATMAN 0x00967a18
extern u8 g_unk00967a18; // turret file version

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void GizmoFileReadGameAnimSet(void *set, void *world,
                              void (*fn)(TURRETANIMOBJ *, u8), u8 version,
                              char *type_name, char *name);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);
i32 BoltType_FindIDByName(char *name, void *world);

void FUN_006921e0(numtx_s *m, i32 *a);

// FUNCTION: LEGOBATMAN 0x0065fa80
static void Unk_0065fa80(numtx_s *m, i32 x, i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
}

// Keeps the out-of-line copy of Unk_0065fa80; its only known caller
// (GizTurrets_Update, 0x660890) has it inlined.
void Unk_InlineUser_0065fa80(numtx_s *m, i32 *p) {
  Unk_0065fa80(m, p[0], p[1]);
  Unk_0065fa80(m, p[2], p[3]);
}

// FUNCTION: LEGOBATMAN 0x0065fac0
static void GizTurret_ClearUnk0065fac0(GIZTURRET_s *turret) {
  if (turret == NULL)
    return;
  void *parts = turret->parts;
  memset(turret, 0, sizeof(GIZTURRET_s));
  turret->flags108 |= 0x802;
  turret->ffc = 1.0f;
  turret->f100 = 8.0f;
  turret->f104 = 8.0f;
  turret->b0 = 0;
  turret->b11 = 0;
  turret->parts = parts;
  turret->b12f = 1;
  turret->shots = 1;
  turret->sfx12a = -1;
  turret->sfx126 = -1;
  turret->sfx138 = -1;
  turret->b130 = 1;
  turret->s124 = -1;
  turret->b12d = -1;
  if (g_unk00960894->area != NULL && (g_unk00960894->area->flags & 1))
    turret->f120 = 12.0f;
  else
    turret->f120 = 1.75f;
}

// FUNCTION: LEGOBATMAN 0x0065fb80
static void GizTurret_ReadAnimSetData(TURRETANIMOBJ *object, u8 version) {
  if (object == NULL || version <= 2)
    return;
  u32 fallback;
  u8 *data = object->object_data;
  if (data == NULL)
    data = (u8 *)&fallback;
  if (g_unk00967a18 > 4) {
    data[0] = EdFileReadChar();
    data[1] = EdFileReadChar();
  } else {
    data[0] = (u8)EdFileReadShort();
  }
}

// FUNCTION: LEGOBATMAN 0x0065fbc0
i32 GizTurrets_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
  char name[0x100];
  u8 version = EdFileReadChar();
  sys->count = EdFileReadShort();
  if (sys->count == 0)
    return 1;
  GIZTURRET_s *turret = sys->turrets;
  for (i32 i = 0; i < sys->count; i++, turret++) {
    GizTurret_ClearUnk0065fac0(turret);
    EdFileRead(turret->name, 0x10);
    GizmoFileReadGameAnimSet(turret->parts, world, GizTurret_ReadAnimSetData,
                             version, "GizTurret", turret->name);
    EdFileReadNuVec(&turret->position);
    EdFileReadNuVec(&turret->v30);
    EdFileReadNuVec(&turret->v3c);
    EdFileReadNuVec(&turret->v48);
    turret->i58 = EdFileReadInt();
    turret->i5c = EdFileReadInt();
    turret->i64 = EdFileReadInt();
    turret->i68 = EdFileReadInt();
    turret->i6c = EdFileReadInt();
    turret->i70 = EdFileReadInt();
    if (version > 1)
      turret->flags108 = EdFileReadInt();
    turret->b130 = EdFileReadChar();
    for (i32 k = 0; k < turret->b130; k++)
      EdFileReadNuVec(&turret->v74[k]);
    turret->fec = EdFileReadFloat();
    turret->ff0 = EdFileReadFloat();
    turret->ff4 = EdFileReadFloat();
    turret->ffc = EdFileReadFloat();
    turret->f100 = EdFileReadFloat();
    turret->f104 = EdFileReadFloat();
    turret->s10c = EdFileReadShort();
    turret->s110 = EdFileReadShort();
    turret->s112 = EdFileReadShort();
    EdFileReadNuVec(&turret->v114);
    if (version >= 6)
      turret->f120 = EdFileReadFloat();
    else if (world->area != NULL && (world->area->flags & 1))
      turret->f120 = 12.0f;
    else
      turret->f120 = 1.75f;
    turret->b12f = EdFileReadChar();
    if (version > 3) {
      turret->shots = EdFileReadChar();
      turret->s128 = EdFileReadShort();
    }
    if (GizmoFileReadName(name))
      turret->b12d = BoltType_FindIDByName(name, world);
    if (GizmoFileReadName(name))
      turret->sfx12a = GetSfxId(name);
    if (GizmoFileReadName(name))
      turret->sfx126 = GetSfxId(name);
    if (version >= 7 && GizmoFileReadName(name))
      turret->sfx138 = GetSfxId(name);
    if (GizmoFileReadName(name)) {
      turret->s124 = GizmoBlowupGetNameTableId(name);
      if (turret->s124 != -1)
        turret->b8 = 1;
    }
    turret->s134 = EdFileReadShort();
    if (version <= 4) {
      i32 j = 0;
      for (TURRETANIMOBJ *obj = ((TURRETANIMSET *)turret->parts)->objects;
           obj != NULL; obj = obj->next, j++) {
        u8 *d = obj->object_data;
        if (j == 0)
          d[1] = 1;
        else if (j == 1)
          d[1] = 2;
        else if (d[0] & 1)
          d[1] = 3;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0065ff20
void GizTurrets_PostLoad(void *world, void *sys_ptr) {
  GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  GIZTURRET_s *turret = sys->turrets;
  for (i32 i = 0; i < sys->count; i++, turret++) {
    if (turret->b8) {
      turret->s124 = Unk005de820(world, turret->s124);
      turret->b8 = 0;
    }
  }
}

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// FUNCTION: LEGOBATMAN 0x0065ff80
void GizTurrets_AddLevelSfx(void *, void *system_ptr, i32 *sfx_ids,
                            i32 *sfx_count, i32 max_sfx) {
  GIZTURRETSYS_s *system = static_cast<GIZTURRETSYS_s *>(system_ptr);
  if (system != NULL) {
    GIZTURRET_s *turret = system->turrets;
    for (i32 index = 0; index < system->count; ++index, ++turret) {
      if (turret->sfx12a != -1) {
        AddLevelSfxFromId(turret->sfx12a, sfx_ids, sfx_count, max_sfx);
      }
      if (turret->sfx126 != -1) {
        AddLevelSfxFromId(turret->sfx126, sfx_ids, sfx_count, max_sfx);
      }
      if (turret->sfx138 != -1) {
        AddLevelSfxFromId(turret->sfx138, sfx_ids, sfx_count, max_sfx);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00660030
void *GizTurrets_ReserveBufferSpace(WORLDINFO_s *world) {
  GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sizeof(GIZTURRETSYS_s));
  system->max = world->current_level->max_turrets;
  system->turrets = (GIZTURRET_s *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, system->max * sizeof(GIZTURRET_s));
  system->pool = GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108,
                                              4, system->max * 2);
  for (i32 i = 0; i < system->max; ++i) {
    system->turrets[i].parts = GameAnimSet_Create(
        &world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)system->pool,
        world->game_anim_sys);
  }
  *(GIZTURRETSYS_s **)((char *)world + 0x47cc) = system;
  return system;
}

// FUNCTION: LEGOBATMAN 0x006600f0
void GizTurret_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
    turret->active = active != 0;
    if (turret->active) {
      turret->b4 = 0;
      turret->b5 = 0;
      turret->fired = 0;
      turret->b12e = turret->b12f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00660150
i32 GizTurret_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo != NULL && gizmo->object != NULL) {
    GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
    if (query & 1) {
      if (turret->active)
        return value;
      turret->b4 = 0;
      return value == 0;
    }
    turret->active = value == 0;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006601c0
static void GizTurret_SetVisible(GIZTURRET_s *turret, i32 visible) {
  if (turret != NULL) {
    Unk00604f10(turret->parts, visible);
    turret->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006601f0
void GizTurret_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    GizTurret_SetVisible((GIZTURRET_s *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x00660230
nuvec_s *GizTurret_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZTURRET_s *)gizmo->object)->position;
  return NULL;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

struct numtx_s;
extern i32 g_unk00967a1c;
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuVecDistSqr(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void CalculateInterceptVector(nuvec_s *origin, nuvec_s *target,
                              nuvec_s *velocity, f32 speed, nuvec_s *direction,
                              nuvec_s *intercept);
static f32 NuSinApprox(i32 angle);

extern f32 g_unk00851344;
extern i32 HIGHGAMEOBJECT;
extern char *g_unk00ab364c;

struct nugscn_s;
struct nuhspecial_s;
struct TurretResetWorld {
  u8 pad0[0x140];
  nugscn_s *scn140; // 0x140
  u8 pad144[0x2964 - 0x144];
  i32 f2964; // 0x2964
};
struct TurretResetObjData {
  u8 pad0[1];
  u8 kind;  // 0x01
  i16 plat; // 0x02
};
struct TurretResetObj {
  TurretResetObj *next; // 0x00
  int special[3];       // 0x04
  u8 pad10[0x24 - 0x10];
  TurretResetObjData *data; // 0x24
};
struct TurretResetSet {
  u8 pad0[0x24];
  TurretResetObj *objects; // 0x24
};
struct TurretResetView {
  u8 pad0[0x18];
  TurretResetSet *set;   // 0x18
  TurretResetObj *obj1c; // 0x1c
  TurretResetObj *obj20; // 0x20
  nuvec_s position;      // 0x24
  nuvec_s v30;           // 0x30
  nuvec_s v3c;           // 0x3c
  u8 pad48[0xa4 - 0x48];
  u8 mtx[0x40]; // 0xa4
  u8 padE4[0xec - 0xe4];
  f32 fec; // 0xec
  f32 ff0; // 0xf0
  u8 padf4[0x108 - 0xf4];
  u32 flags108; // 0x108
  u8 pad10c[2];
  i16 s10e; // 0x10e
  u8 pad110[0x12e - 0x110];
  u8 b12e; // 0x12e
  u8 b12f; // 0x12f
  u8 pad130[2];
  u8 fired; // 0x132
  u8 pad133[0x13a - 0x133];
  u16 flags13a; // 0x13a
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 NuSpecialGetInstanceix(nuhspecial_s *sp);
extern "C" i32 FindPlatInst(i32 instance);
i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *pos);
i32 GameAnimSet_GetAveragePos(void *set, nuvec_s *position, i32 a, i32 b,
                              i32 c);
void GameAnimSet_EvaluateState(void *set);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
void NuMtxInv(numtx_s *m, numtx_s *m0);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

// FUNCTION: LEGOBATMAN 0x00660250
static void GizTurret_ResetState(TurretResetView *t, TurretResetWorld *world) {
  TurretResetObj *object;
  TurretResetObjData *data;
  numtx_s *primary;
  numtx_s *secondary;

  t->flags13a |= 6;
  t->b12e = t->b12f;
  t->fired = 0;
  memset(&t->obj1c, 0, 8);
  if (t->set == NULL) {
    return;
  }
  for (object = t->set->objects; object != NULL; object = object->next) {
    data = object->data;
    if (data->kind == 1) {
      t->obj1c = object;
    } else if (data->kind == 2) {
      t->obj20 = object;
    }
    data->plat = -1;
    if (world->f2964 != 0 &&
        NuSpecialExistsFn((nuhspecial_s *)object->special)) {
      data->plat = (i16)FindPlatInst(
          NuSpecialGetInstanceix((nuhspecial_s *)object->special));
      if (data->plat != -1) {
        t->flags13a |= 0x200;
      }
    }
  }
  t->s10e = world->scn140 != NULL
                ? NuPortalWhichRoom(world->scn140, &t->position)
                : -1;
  if (t->flags108 & 2) {
    t->v30 = t->position;
    GameAnimSet_GetAveragePos(t->set, &t->v30, 0, 1, 1);
    t->v3c = t->v30;
  }
  if (t->flags108 & 0x800) {
    t->ff0 = t->fec;
    t->v3c = t->v30;
  }
  GameAnimSet_EvaluateState(t->set);
  if (t->obj1c != NULL &&
      NuSpecialExistsFn((nuhspecial_s *)t->obj1c->special) &&
      t->obj20 != NULL &&
      NuSpecialExistsFn((nuhspecial_s *)t->obj20->special)) {
    primary = NuSpecialGetMtx((nuhspecial_s *)t->obj1c->special);
    secondary = NuSpecialGetMtx((nuhspecial_s *)t->obj20->special);
    NuMtxInv((numtx_s *)t->mtx, secondary);
    NuMtxMul((numtx_s *)t->mtx, primary, (numtx_s *)t->mtx);
  }
}

// FUNCTION: LEGOBATMAN 0x00660400
void GizTurrets_ResetAll(TurretResetWorld *world, GIZTURRETSYS_s *system,
                         void *progress_pointer) {
  GIZTURRETPROGRESS *progress = (GIZTURRETPROGRESS *)progress_pointer;
  GIZTURRET_s *turret = system->turrets;
  for (i32 index = 0; index < system->count; ++index, ++turret) {
    GizTurret_ResetState((TurretResetView *)turret, world);
    if (progress != NULL && index < 64) {
      i32 word = index / 32;
      u32 bit = 1 << (index & 31);
      turret->visible = (progress->visible[word] & bit) != 0;
      turret->active = (progress->active[word] & bit) != 0;
      turret->b3 = (progress->a10[word] & bit) != 0;
      turret->b4 = (progress->a18[word] & bit) != 0;
      turret->b5 = (progress->a20[word] & bit) != 0;
      turret->b10 = (progress->a28[word] & bit) != 0;
      if (progress->shots[index] != 0xff) {
        turret->b12e = progress->shots[index];
      }
    }
    TurretResetSet *set = (TurretResetSet *)turret->parts;
    if (set != NULL) {
      for (TurretResetObj *object = set->objects; object != NULL;
           object = object->next) {
        if (object->data->kind == 3) {
          NuSpecialSetVisibility(object->special, turret->b5);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00660580
char *GizTurret_FindTargetObject(void *unused, char *turret) {
  f32 best = g_unk00851344;
  nuvec_s v;
  nuvec_s d;
  char *result = 0;
  char *o;
  i32 i;
  v.x = 0.0f;
  v.y = 0.0f;
  v.z = -1.0f;
  NuVecMtxRotate(&v, &v, (numtx_s *)turret);
  o = g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; i++, o += 0x1648) {
    u32 flags = *(u32 *)(o + 0x1fc);
    if ((flags & 1) && (flags & 0x1000) && *(u8 *)(o + 0x257) == 0 &&
        (*(u8 *)(o + 0x1f8) & 1) && *(u8 *)(o + 0x254) != 0) {
      f32 dist2 =
          NuVecDistSqr((nuvec_s *)(o + 0x80), (nuvec_s *)(turret + 0x30), &d);
      if (dist2 < best) {
        f32 inv = NuFsqrt(dist2);
        if (inv > 0.0f) {
          inv = 1.0f / inv;
        } else {
          inv = 0.0f;
        }
        d.x = d.x * inv;
        d.y = d.y * inv;
        d.z = d.z * inv;
        f32 dot = NuVecDot(&d, &v);
        if (dot > NuSinApprox(g_unk00967a1c + 0x4000)) {
          best = dist2;
          result = o;
        }
      }
    }
  }
  return result;
}

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x0095f624
extern void *GameCam;

// FUNCTION: LEGOBATMAN 0x00660710
void GizTurret_CalculateInterceptVector(nuvec_s *origin, numtx_s *matrix,
                                        nuvec_s *target, nuvec_s *velocity,
                                        f32 speed, nuvec_s *intercept_out,
                                        nuvec_s *velocity_out, u32 fallback) {
  nuvec_s forward = {0.0f, 0.0f, -1.0f};
  NuVecMtxRotate(&forward, &forward, matrix);

  nuvec_s intercept;
  nuvec_s intercept_velocity;
  CalculateInterceptVector(origin, target, velocity, speed, &intercept,
                           &intercept_velocity);

  nuvec_s direction;
  f32 distance = NuVecDistSqr(&intercept, origin, &direction);
  f32 length = NuFsqrt(distance);
  f32 scale;
  if (length > 0.0f) {
    scale = 1.0f / length;
  } else {
    scale = 0.0f;
  }
  direction.x *= scale;
  direction.y *= scale;
  direction.z *= scale;

  f32 dot = NuVecDot(&direction, &forward);
  if (dot > NuSinApprox(g_unk00967a1c + 0x4000) || fallback == 0) {
    if (intercept_out != NULL) {
      *intercept_out = intercept;
    }
    if (velocity_out != NULL) {
      *velocity_out = intercept_velocity;
    }
  } else {
    if (intercept_out != NULL) {
      *intercept_out = forward;
    }
    if (velocity_out != NULL) {
      *velocity_out = *origin;
    }
  }
}

struct TurretPad {
  u8 pad0[4];
  u32 buttons_held;    // 0x04
  u32 buttons_pressed; // 0x08
  u8 padc[0x2c - 0xc];
  f32 input_direction_z; // 0x2c
  f32 input_direction_x; // 0x30
};

struct TurretCandidateData {
  u32 pad0;
  u32 model_flags; // 0x04
};

struct TurretCandidate {
  u8 pad0[0x54];
  TurretCandidateData *data; // 0x54
  u8 pad58[0x68 - 0x58];
  nuvec_s velocity; // 0x68
  u8 pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 b0_6 : 7; // 0x1fc
  u32 player_active : 1;
  u8 pad200[0x254 - 0x200];
  u8 model_draw_result; // 0x254
  u8 pad255[0x112c - 0x255];
  TurretPad *pad; // 0x112c
  u8 pad1130[0x1158 - 0x1130];
  void *rider; // 0x1158
};

struct BTWorld_s;
struct BoltTypeKw_s;
struct BoltObj_s;
struct BOLT_s;
struct TurretUpdateBoltType {
  u8 pad0[0x10];
  f32 speed; // 0x10
  u8 pad14[0x3c - 0x14];
  i32 spread; // 0x3c
};
struct TurretBolt {
  u8 pad0[0xf0];
  unsigned __int64 flags; // 0xf0
};

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
BOLT_s *Bolt_Add(BoltObj_s *owner, nuvec_s *position, numtx_s *matrix,
                 i32 type_id, u32 hit_flags);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 NuSpecialGetOnScreenFn(nuhspecial_s *special);
void NuSpecialUpdate(nuhspecial_s *special);
void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void NuVecInvMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
f32 NuRandFloat(void);
f32 NuAtan2(f32 x, f32 y);
i32 NuAngAdd(i32 a, i32 b);
i32 qrand(void);
u16 SeekRot(u16 current, u16 target, f32 rate);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
i32 IsSfxLooping(i32 id);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 a);

// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x00967a20
extern f32 g_unk00967a20;
// GLOBAL: LEGOBATMAN 0x00967ad0
extern u16 g_unk00967ad0;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00aa0560
extern u16 temp_xrot;
// GLOBAL: LEGOBATMAN 0x00ab0568
extern u16 temp_yrot;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern TurretCandidate *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern TurretCandidate *player2;
// GLOBAL: LEGOBATMAN 0x00ac9ccc
extern i32 g_unk00ac9ccc;

// from saga-pc legoapi/gizturret.cpp
// FUNCTION: LEGOBATMAN 0x00660890
void GizTurrets_Update(void *context, void *system_ptr, f32 frame_time) {
  numtx_s fallback_draw;
  numtx_s fallback_base;
  nuvec_s local_direction;
  numtx_s muzzle_matrix;
  numtx_s direction_matrix;
  nuvec_s direction;
  i32 should_fire;
  GIZTURRETSYS_s *system = static_cast<GIZTURRETSYS_s *>(system_ptr);
  if (system != NULL) {
    GIZTURRET_s *turret = system->turrets;
    for (i32 index = 0; index < system->count; ++index, ++turret) {
      turret->b7 = 0;
      u32 rotation_sound_playing = turret->b11;
      turret->b11 = 0;
      if (turret->visible) {
        if (turret->active) {
          if (!turret->b5) {
            TurretUpdateBoltType *bolt_type =
                (TurretUpdateBoltType *)BoltType_FindByID(turret->b12d,
                                                          (BTWorld_s *)context);
            TurretCandidate *autoaim_target = NULL;
            should_fire = 0;
            numtx_s *primary_draw;
            numtx_s *primary_base;
            numtx_s *secondary_draw;
            numtx_s *secondary_base;
            numtx_s *reference;
            u16 home_yaw = 0;
            if (turret->anim1c != NULL &&
                NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4))) {
              primary_draw =
                  NuSpecialGetDrawMtx((nuhspecial_s *)(turret->anim1c + 4));
              primary_base =
                  NuSpecialGetMtx((nuhspecial_s *)(turret->anim1c + 4));
              if (turret->anim20 != NULL &&
                  NuSpecialExistsFn((nuhspecial_s *)(turret->anim20 + 4))) {
                secondary_base =
                    NuSpecialGetMtx((nuhspecial_s *)(turret->anim20 + 4));
                secondary_draw =
                    NuSpecialGetDrawMtx((nuhspecial_s *)(turret->anim20 + 4));
                reference = secondary_base;
              } else {
                secondary_base = NULL;
                secondary_draw = NULL;
                reference = primary_base;
              }
            } else {
              NuMtxSetTranslation(&fallback_draw, &turret->position);
              NuMtxPreRotateX(&fallback_draw, turret->pitch);
              NuMtxPreRotateY(&fallback_draw, turret->yaw);
              NuMtxSetTranslation(&fallback_base, &turret->position);
              NuMtxPreRotateY(&fallback_base, turret->s128);
              home_yaw = turret->s128;
              primary_draw = &fallback_draw;
              reference = &fallback_base;
              primary_base = NULL;
              secondary_base = NULL;
              secondary_draw = NULL;
            }
            turret->fire_cooldown -= frame_time;
            if (turret->fire_cooldown < 0.0f) {
              turret->fire_cooldown = 0.0f;
            }
            i32 desired_pitch = 0;
            i32 desired_yaw = static_cast<i16>(home_yaw);
            if (turret->controller != NULL) {
              TurretCandidate *controller = turret->controller;
              if (controller->rider != NULL && controller->player_active) {
                TurretPad *pad = controller->pad;
                f32 pitch_rate = -pad->input_direction_x * turret->f100;
                if (pitch_rate < 0.0f) {
                  desired_pitch = turret->i58;
                  pitch_rate = -pitch_rate;
                } else if (pitch_rate > 0.0f) {
                  desired_pitch = turret->i5c;
                } else {
                  desired_pitch = turret->pitch;
                }
                f32 yaw_rate = -pad->input_direction_z * turret->f104;
                if (yaw_rate < 0.0f) {
                  desired_yaw = turret->i64;
                  yaw_rate = -yaw_rate;
                } else if (yaw_rate > 0.0f) {
                  desired_yaw = turret->i68;
                } else {
                  desired_yaw = turret->yaw;
                }
                turret->pitch =
                    SeekRot(turret->pitch, desired_pitch, pitch_rate);
                turret->yaw = SeekRot(turret->yaw, desired_yaw, yaw_rate);
                if (turret->fire_cooldown > 0.0f &&
                    (turret->controller->pad->buttons_pressed &
                     g_unk0095f72c)) {
                  if (turret->fire_cooldown > turret->ffc * g_unk00967a20) {
                    turret->fire_cooldown = turret->ffc * g_unk00967a20;
                  }
                  turret->b6 = 1;
                }
                if (turret->fire_cooldown == 0.0f &&
                    ((turret->controller->pad->buttons_held & g_unk0095f72c) ||
                     (turret->b6))) {
                  should_fire = 1;
                  if (turret->b6) {
                    turret->fire_cooldown = turret->ffc * g_unk00967a20;
                  } else {
                    turret->fire_cooldown = turret->ffc;
                  }
                  turret->b6 = 0;
                  if (turret->flags108 & 0x200) {
                    autoaim_target =
                        (TurretCandidate *)GizTurret_FindTargetObject(
                            turret, (char *)primary_draw);
                  }
                }
              } else {
                turret->pitch = SeekRot(turret->pitch, 0, turret->f100);
                turret->yaw = SeekRot(turret->yaw, desired_yaw, turret->f104);
                turret->b6 = 0;
              }
            } else {
              nuvec_s *target_velocity = NULL;
              nuvec_s *target_position = NULL;
              f32 distance;
              if (!turret->b3) {
                if (turret->b4) {
                  desired_pitch = turret->i6c;
                  desired_yaw = turret->i70;
                } else if ((turret->flags108 & 0xc0) == 0xc0) {
                  if (!((turret->flags108 & 0x100) && turret->anim1c != NULL &&
                        NuSpecialExistsFn(
                            (nuhspecial_s *)(turret->anim1c + 4)) &&
                        !NuSpecialGetOnScreenFn(
                            (nuhspecial_s *)(turret->anim1c + 4)))) {
                    if (turret->fire_cooldown == 0.0f) {
                      turret->fire_cooldown =
                          (NuRandFloat() + 0.5f) * turret->ffc;
                      should_fire = 1;
                    }
                  }
                } else {
                  if (turret->opponent != NULL) {
                    switch (static_cast<i8>(turret->opponent_type)) {
                    case 0: {
                      TurretCandidate *target =
                          static_cast<TurretCandidate *>(turret->opponent);
                      target_position = &target->collision_position;
                      target_velocity = &target->velocity;
                      distance = NuVecDistSqr(target_position, &turret->v3c,
                                              &local_direction);
                      break;
                    }
                    case 1:
                      target_position = reinterpret_cast<nuvec_s *>(
                          static_cast<u8 *>(turret->opponent) + 0x11c);
                      distance = NuVecDistSqr(target_position, &turret->v3c,
                                              &local_direction);
                      break;
                    case 2:
                      target_position =
                          static_cast<nuvec_s *>(turret->opponent);
                      distance = NuVecDistSqr(target_position, &turret->v3c,
                                              &local_direction);
                      break;
                    }
                  } else {
                    // The original performs this initial home seek before the
                    // common aiming seek.
                    turret->pitch = SeekRot(turret->pitch, 0, turret->f100);
                    turret->yaw = SeekRot(turret->yaw, home_yaw, turret->f104);
                    turret->b6 = 0;
                  }
                  if (target_position != NULL) {
                    u32 player_controlled = 0;
                    if (turret->controller != NULL) {
                      player_controlled = 1;
                    }
                    if ((turret->flags108 & 0x200) && target_velocity != NULL &&
                        bolt_type != NULL) {
                      GizTurret_CalculateInterceptVector(
                          (nuvec_s *)&reference->m30, primary_draw,
                          target_position, target_velocity, bolt_type->speed,
                          &direction, NULL, player_controlled);
                    } else {
                      NuVecSub(&direction, target_position,
                               (nuvec_s *)&reference->m30);
                    }
                    if ((turret->flags108 & 0xc0) != 0xc0) {
                      NuVecInvMtxRotate(&local_direction, &direction,
                                        reference);
                      if (!(turret->flags108 & 0x80)) {
                        i32 angle = static_cast<i32>(
                            NuAtan2(-local_direction.x, -local_direction.z) *
                            10430.378f);
                        desired_yaw = NuAngAdd(angle, 0);
                        if (turret->i64 != 0 && desired_yaw > turret->i64) {
                          desired_yaw = turret->i64;
                        } else if (turret->i68 != 0 &&
                                   desired_yaw < turret->i68) {
                          desired_yaw = turret->i68;
                        }
                      }
                      if (!(turret->flags108 & 0x40)) {
                        NuVecRotateY(&local_direction, &local_direction,
                                     -desired_yaw);
                        if (secondary_base != NULL) {
                          local_direction.y -= turret->mtxa4.m31;
                          NuVecInvMtxRotate(&local_direction, &local_direction,
                                            &turret->mtxa4);
                          local_direction.y -= turret->v74[0].y;
                        }
                        f32 length =
                            NuFsqrt(local_direction.x * local_direction.x +
                                    local_direction.z * local_direction.z);
                        i32 angle = static_cast<i32>(
                            NuAtan2(local_direction.y, length) * 10430.378f);
                        desired_pitch = NuAngAdd(angle, 0);
                        if (turret->i58 != 0 && desired_pitch > turret->i58) {
                          desired_pitch = turret->i58;
                        } else if (turret->i5c != 0 &&
                                   desired_pitch < turret->i5c) {
                          desired_pitch = turret->i5c;
                        }
                      }
                    }
                    if (!((turret->flags108 & 0x100) &&
                          turret->anim1c != NULL &&
                          NuSpecialExistsFn(
                              (nuhspecial_s *)(turret->anim1c + 4)) &&
                          !NuSpecialGetOnScreenFn(
                              (nuhspecial_s *)(turret->anim1c + 4)))) {
                      if (distance < turret->ff0 * turret->ff0 &&
                          turret->fire_cooldown == 0.0f) {
                        turret->fire_cooldown =
                            (NuRandFloat() + 0.5f) * turret->ffc;
                        should_fire = 1;
                      }
                    }
                  }
                }
              }
              if (!(turret->anim1c != NULL &&
                    NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4)))) {
                desired_yaw = NuAngAdd(desired_yaw, turret->s128);
              }
              if (turret->flags108 & 0x400) {
                turret->pitch = desired_pitch;
                turret->yaw = desired_yaw;
              } else {
                turret->pitch =
                    SeekRot(turret->pitch, desired_pitch, turret->f100);
                turret->yaw = SeekRot(turret->yaw, desired_yaw, turret->f104);
              }
            }
            if (turret->anim1c != NULL &&
                NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4))) {
              if (secondary_base != NULL) {
                *secondary_draw = *secondary_base;
                if (turret->yaw != 0) {
                  NuMtxPreRotateY(secondary_draw, turret->yaw);
                }
                NuMtxMul(primary_draw, &turret->mtxa4, secondary_draw);
                if (turret->pitch != 0 && !(turret->flags108 & 0x40)) {
                  NuMtxPreRotateX(primary_draw, turret->pitch);
                }
              } else {
                *primary_draw = *primary_base;
                if (turret->yaw != 0) {
                  NuMtxPreRotateY(primary_draw, turret->yaw);
                }
                if (turret->pitch != 0 && !(turret->flags108 & 0x40)) {
                  NuMtxPreRotateX(primary_draw, turret->pitch);
                }
              }
            }
            if (turret->anim1c != NULL) {
              NuSpecialUpdate((nuhspecial_s *)(turret->anim1c + 4));
            }
            if (turret->anim20 != NULL) {
              NuSpecialUpdate((nuhspecial_s *)(turret->anim20 + 4));
            }
            if (turret->sfx126 != -1) {
              nuvec_s *position = (nuvec_s *)&reference->m30;
              if (player != NULL) {
                bool nearby = g_unk00960894->area != NULL &&
                              (g_unk00960894->area->flags & 1);
                if (!nearby) {
                  f32 delta_x = position->x - player->collision_position.x;
                  f32 delta_y = position->y - player->collision_position.y;
                  f32 delta_z = position->z - player->collision_position.z;
                  nearby = delta_x * delta_x + delta_y * delta_y +
                                   delta_z * delta_z <
                               9.0f &&
                           player->model_draw_result != 0;
                  if (!nearby && player2 != NULL) {
                    f32 delta_x = position->x - player2->collision_position.x;
                    f32 delta_y = position->y - player2->collision_position.y;
                    f32 delta_z = position->z - player2->collision_position.z;
                    nearby = delta_x * delta_x + delta_y * delta_y +
                                     delta_z * delta_z <
                                 9.0f &&
                             player2->model_draw_result != 0;
                  }
                }
                // These are absolute differences of unsigned angles, not
                // wrapped rotation differences.
                if (nearby &&
                    (abs((static_cast<u16>(desired_pitch)) -
                         (static_cast<u16>(turret->pitch))) > g_unk00967ad0 ||
                     abs((static_cast<u16>(desired_yaw)) -
                         (static_cast<u16>(turret->yaw))) > g_unk00967ad0)) {
                  if (!rotation_sound_playing || IsSfxLooping(turret->sfx126)) {
                    GameAudio_PlaySfxById(turret->sfx126, position, 0, 0);
                  }
                  turret->b11 = 1;
                }
              }
            }
            if (should_fire && bolt_type != NULL &&
                (MiniCutCam == 0 || turret->b12) &&
                (turret->flags108 & 0x4000) == 0) {
              if (turret->sfx12a != -1) {
                GameAudio_PlaySfxById(turret->sfx12a,
                                      (nuvec_s *)&reference->m30, 0, 0);
                g_unk00ac9ccc = 1;
              }
              i32 scatter_pitch;
              i32 scatter_yaw;
              if (bolt_type->spread != 0) {
                scatter_pitch =
                    (i32)((f64)bolt_type->spread -
                          (f64)bolt_type->spread * NuRandFloat() * 2.0) /
                    2;
                scatter_yaw =
                    (i32)((f64)bolt_type->spread -
                          (f64)bolt_type->spread * NuRandFloat() * 2.0);
              } else {
                scatter_pitch = 0;
                scatter_yaw = 0;
              }
              i32 sound_muzzle;
              if (turret->b130 != 0) {
                sound_muzzle = qrand() / (65535 / turret->b130 + 1);
              } else {
                sound_muzzle = 0;
              }
              turret->b7 = 1;
              for (i32 muzzle = 0; muzzle < turret->b130; ++muzzle) {
                nuvec_s *offset = &turret->v74[muzzle];
                muzzle_matrix = *primary_draw;
                if (offset->x != 0.0f || offset->y != 0.0f ||
                    offset->z != 0.0f) {
                  NuMtxPreRotateY(&muzzle_matrix, 0x8000);
                  NuMtxPreTranslate(&muzzle_matrix, offset);
                }
                direction_matrix = *primary_draw;
                if (turret->flags108 & 0x40) {
                  NuMtxPreRotateX(&direction_matrix, turret->pitch);
                }
                NuMtxPreRotateY(&direction_matrix, 0x8000);
                if (bolt_type->spread != 0) {
                  NuMtxPreRotateX(&direction_matrix, scatter_pitch);
                  NuMtxPreRotateY(&direction_matrix, scatter_yaw);
                }
                if (autoaim_target != NULL) {
                  f32 speed = bolt_type->speed;
                  u32 player_controlled = 0;
                  if (turret->controller != NULL) {
                    player_controlled = 1;
                  }
                  GizTurret_CalculateInterceptVector(
                      (nuvec_s *)&muzzle_matrix.m30, primary_draw,
                      &autoaim_target->collision_position,
                      &autoaim_target->velocity, speed, &direction, NULL,
                      player_controlled);
                  FindAnglesXY(&direction, NULL, NULL);
                  Unk_0065fa80(&direction_matrix, temp_xrot, temp_yrot);
                }
                i32 flags = turret->controller != NULL ? 4 : 2;
                if (muzzle != sound_muzzle) {
                  g_unk00ac9ccc = 1;
                }
                TurretBolt *bolt = (TurretBolt *)Bolt_Add(
                    NULL, (nuvec_s *)&muzzle_matrix.m30, &direction_matrix,
                    turret->b12d, flags);
                if (bolt != NULL && (turret->flags108 & 0x8000)) {
                  bolt->flags |= 0x10;
                }
              }
            }
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00661600
i32 GizTurrets_UpdateHint(void *hint) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  GIZTURRETSYS_s *system = *(GIZTURRETSYS_s **)((char *)world + 0x47cc);
  if (world->area != NULL && (*((u8 *)world->area + 0x7c) & 0x40) != 0) {
    return 0;
  }
  if (g_unk00aca574 != 0) {
    return 0;
  }
  if (system != NULL) {
    GIZTURRET_s *turret = system->turrets;
    for (i32 index = 0; index < system->count; ++index, ++turret) {
      if (turret->active && turret->visible &&
          (turret->flags108 & 0x4000) != 0 && (turret->flags108 & 0x10) == 0 &&
          turret->opponent != NULL &&
          NuVecDistSqr((nuvec_s *)((char *)GameCam + 0x11c), &turret->position,
                       NULL) < 36.0f) {
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006616b0
static i32 GizTurretPointWithinBounds(GIZTURRET_s *turret, nuvec_s *position) {
  nuvec_s local;
  if (turret->flags108 & 1) {
    NuVecSub(&local, position, &turret->v30);
    NuVecRotateY(&local, &local, -(u16)turret->s134);
    if (local.x > turret->v48.x) {
      return 0;
    }
    if (local.x < -turret->v48.x) {
      return 0;
    }
    if (local.y > turret->v48.y) {
      return 0;
    }
    if (local.y < 0.0f) {
      return 0;
    }
    if (local.z > turret->v48.z) {
      return 0;
    }
    if (local.z < -turret->v48.z) {
      return 0;
    }
  }
  return 1;
}

// Keeps GizTurretPointWithinBounds alive, emitted out-of-line with the
// original's convention, until its real caller is matched.
void Unk_InlineUser_006616b0(GIZTURRET_s *turret, nuvec_s *position) {
  GizTurretPointWithinBounds(turret, position);
}

f32 NuVecDistSqr(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern f32 g_unk00851344;

struct TurretApiObject {
  TurretCandidate *owner;
};

// The turret's opponent fields.
struct TurretOpponentView {
  u8 pad0[0xe4];
  TurretCandidate *opponent; // 0xe4
  u8 pade8[0x12c - 0xe8];
  u8 opponent_type; // 0x12c
};

// FUNCTION: LEGOBATMAN 0x00661750
void GizTurrets_OpponentSelection(GIZTURRETSYS_s *system, i32 goody_count,
                                  TurretApiObject **goodies, i32 baddy_count,
                                  TurretApiObject **baddies) {
  f32 selected_distance = g_unk00851344;
  TurretCandidate *selected = NULL;
  GIZTURRET_s *turret;
  TurretApiObject **candidates;
  i32 count;

  if (system == NULL || system->count == 0)
    return;
  if (++system->opponent_cursor >= system->count)
    system->opponent_cursor = 0;
  turret = &system->turrets[system->opponent_cursor];
  if (turret->b0)
    return;
  ((TurretOpponentView *)turret)->opponent = NULL;
  if (!turret->visible || !turret->active || turret->b3 || turret->b4 ||
      turret->b5)
    return;
  if ((turret->flags108 & 4) || turret->b13) {
    count = baddy_count;
    candidates = baddies;
  } else {
    count = goody_count;
    candidates = goodies;
  }
  if (count == 0 || candidates == NULL)
    return;
  for (i32 i = 0; i < count; ++i) {
    TurretCandidate *candidate = candidates[i]->owner;
    if (!(turret->flags108 & 0x4000) &&
        (candidate->data->model_flags & 0x80000))
      continue;
    if ((turret->flags108 & 0x20) && candidate->rider == NULL)
      continue;
    f32 distance =
        NuVecDistSqr(&candidate->collision_position, &turret->v30, NULL);
    if (!(distance < turret->fec * turret->fec))
      continue;
    if (!GizTurretPointWithinBounds(turret, &candidate->collision_position))
      continue;
    if (turret->flags108 & 0x10) {
      if (selected != NULL) {
        u32 droid = candidate->data->model_flags & 0x10;
        if (!droid || (selected->data->model_flags & 0x10)) {
          if (droid != (selected->data->model_flags & 0x10))
            continue;
          if (!(distance < selected_distance))
            continue;
        }
      }
    } else if (turret->flags108 & 8) {
      if (selected != NULL) {
        u32 active = candidate->player_active;
        if (!active || selected->player_active) {
          if (active != selected->player_active)
            continue;
          if (!(distance < selected_distance))
            continue;
        }
      }
    } else if (!(distance < selected_distance)) {
      continue;
    }
    selected = candidate;
    selected_distance = distance;
  }
  if (selected != NULL) {
    ((TurretOpponentView *)turret)->opponent = selected;
    ((TurretOpponentView *)turret)->opponent_type = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00661940
GIZTURRET_s *GizTurret_FindNearest(GIZTURRETSYS_s *system, nuvec_s *position,
                                   GameObject_s *, f32 *distance, i32) {
  if (system != NULL) {
    GIZTURRET_s *nearest = NULL;
    f32 nearest_distance = g_unk00851344;
    GIZTURRET_s *turret = system->turrets;
    for (i32 i = 0; i < system->count; ++i, ++turret) {
      if (!turret->visible)
        continue;
      if (!turret->active)
        continue;
      const f32 current_distance =
          NuVecDistSqr(position, &turret->position, NULL);
      if (current_distance < nearest_distance) {
        nearest = turret;
        nearest_distance = current_distance;
      }
    }
    if (distance != NULL) {
      *distance = nearest_distance;
    }
    return nearest;
  }
  return NULL;
}

struct Unk006619f0Turret {
  char pad0[0x18];
  void *set18;
  char pad1c[0xf4 - 0x1c];
  f32 fF4;
  char padf8[0x108 - 0xf8];
  u32 flags108;
  char pad10c[2];
  u16 s10e;
  char pad110[0x13a - 0x110];
  u8 b13a;
  char pad13b;
};

struct Unk006619f0Sys {
  Unk006619f0Turret *turrets;
  char pad4[4];
  u16 count;
};

struct Unk006619f0World {
  char pad0[0x2ad8];
  char *flags;
};

void GameAnimSet_DrawReflection(void *set, i32 axis, f32 offset, i32 flag);

// FUNCTION: LEGOBATMAN 0x006619f0
void FUN_006619f0(Unk006619f0World *world, Unk006619f0Sys *sys) {
  if (sys != NULL) {
    Unk006619f0Turret *t = sys->turrets;
    for (i32 i = 0; i < sys->count; i++, t++) {
      if (t->b13a & 4) {
        if ((short)t->s10e < 0 || world->flags[(short)t->s10e] != 0) {
          if (t->flags108 & 0x1000) {
            GameAnimSet_DrawReflection(t->set18, 2, t->fF4, 0);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00661a70
i32 GizTurrets_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_turrets;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00661a90
void GizTurrets_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                          void *sys_ptr) {
  GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->turrets[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->turrets[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x00661af0
char *GizTurret_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZTURRET_s *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x00661b10
i32 GizTurret_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
  switch (output) {
  case 0:
    if (turret->b4 || turret->b5)
      return 1;
    break;
  case 1:
    if (turret->b7)
      return 1;
    break;
  case 2:
    if (turret->fired >= turret->shots)
      return 1;
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00661b60
char *GizTurret_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "destroyed";
  case 1:
    return "fired";
  case 2:
    if (gizmo->object != NULL) {
      sprintf(GizTurret_OutputNameBuf, "Fired %d Shots",
              ((GIZTURRET_s *)gizmo->object)->shots);
      return GizTurret_OutputNameBuf;
    }
    break;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00661bb0
i32 GizTurret_GetNumOutputs(GIZMO *gizmo) { return 3; }

// FUNCTION: LEGOBATMAN 0x00661bc0
void *GizTurrets_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZTURRETPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x00661be0
void GizTurrets_ClearProgress(void *world, void *progress_ptr) {
  GIZTURRETPROGRESS *progress = (GIZTURRETPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->a10, 0, sizeof(progress->a10));
    memset(progress->a18, 0, sizeof(progress->a18));
    memset(progress->a20, 0, sizeof(progress->a20));
    memset(progress->a28, 0, sizeof(progress->a28));
    memset(progress->shots, 0xff, sizeof(progress->shots));
  }
}

// FUNCTION: LEGOBATMAN 0x00661c30
GIZTURRET_s *GizTurret_FindByName(GIZTURRETSYS_s *system, char *name) {
  GIZTURRET_s *turret = 0;
  if (system != 0 && name != 0) {
    turret = system->turrets;
    for (i32 i = 0; i < system->count; ++i, ++turret) {
      if (NuStrICmp(turret->name, name) == 0) {
        return turret;
      }
    }
  }
  return turret;
}

#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0065f9d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0065fa70
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0065faa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct GIZAIMESSAGE_s {
  NULISTLNK links;     // 0x00
  char name[0x20];     // 0x08
  f32 value;           // 0x28
  i8 output_values[8]; // 0x2c
  i8 output_count;     // 0x34
  u8 field_0x35;
  u16 flags; // 0x36, bit 0 add as gizmo, bit 1 gizmo added
};

struct GIZAIMESSAGESYS_s {
  i32 count;                // 0x00
  GIZAIMESSAGE_s *messages; // 0x04
  NULISTHDR free_list;      // 0x08
  NULISTHDR active_list;    // 0x10
};

// GLOBAL: LEGOBATMAN 0x00967b98
static char gizaimessage_prefix[5] = "msg_";

extern "C" void NuLinkedListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuLinkedListAppend(NULISTHDR *list, NULISTLNK *node);
i32 NuStrNICmp(const char *a, const char *b, i32 n);
int sprintf(char *buf, const char *fmt, ...);

struct TurretEntryView {
  char pad0[0x10c];
  u16 count;
  char pad1[0x13c - 0x10e];
};
struct TurretListView {
  TurretEntryView *entries;
  char pad0[4];
  u16 num;
};
struct TurretOwnerView {
  char pad0[0x47cc];
  TurretListView *list;
};

struct TurretRecView {
  char pad0[0x12e];
  u8 state;
  char pad12f[0x13a - 0x12f];
  u16 flags;
};
struct TurretSysView {
  TurretRecView *turrets;
  char pad4[4];
  u16 count;
};
struct TurretProgressView {
  u32 enabled[2];
  u32 visible[2];
  u32 reward[2];
  u32 fired[2];
  u32 stopped[2];
  u32 completed[2];
  u8 timers[64];
};

// FUNCTION: LEGOBATMAN 0x00661c80
void GizTurrets_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
  TurretProgressView *progress = (TurretProgressView *)progress_ptr;
  TurretSysView *system = (TurretSysView *)data;
  TurretRecView *record;
  i32 index;
  i32 word;
  u32 bit;
  if (progress == NULL) {
    return;
  }
  memset(progress->enabled, -1, sizeof(progress->enabled));
  memset(progress->visible, -1, sizeof(progress->visible));
  memset(progress->reward, 0, sizeof(progress->reward));
  memset(progress->fired, 0, sizeof(progress->fired));
  memset(progress->stopped, 0, sizeof(progress->stopped));
  memset(progress->completed, 0, sizeof(progress->completed));
  memset(progress->timers, 255, sizeof(progress->timers));

  record = system->turrets;
  for (index = 0; index < system->count; ++index, ++record) {
    if (index >= 64) {
      break;
    }
    word = index / 32;
    bit = 1u << (index & 31);
    if (!(record->flags & 4)) {
      progress->visible[word] &= ~bit;
    }
    if (!(record->flags & 2)) {
      progress->enabled[word] &= ~bit;
    }
    if (record->flags & 8) {
      progress->reward[word] |= bit;
    }
    if (record->flags & 0x10) {
      progress->fired[word] |= bit;
    }
    if (record->flags & 0x20) {
      progress->stopped[word] |= bit;
    }
    if (record->flags & 0x400) {
      progress->completed[word] |= bit;
    }
    progress->timers[index] = record->state;
  }
}

struct Unk661d60Obj {
  Unk661d60Obj *next;
  char pad4[0x20];
  char *data;
};
struct Unk661d60Set {
  char pad0[0x24];
  Unk661d60Obj *objects;
};
struct Unk661d60Pad {
  void *bound_pad;
};
struct Unk661d60Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x112c - 0x200];
  Unk661d60Pad *pad;
};
extern "C" i32 FUN_005ae160(void);
void GameCam_Judder(void *camera, f32 amount, i32 axis, nuvec_s *source);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
void GameAnimSet_SetVisibility(void *set, i32 visibility);
nuvec_s *NuSpecialGetDrawPos(void *sp);
void GizmoBlowUpTypeBlowUp(void *world, i32 type_index, nuvec_s *pos);
void FUN_00604320(void *set, nuvec_s *a, void *b, i32 c, i32 d, i32 e, i32 f);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecRotateX(nuvec_s *out, nuvec_s *v, i32 a);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel);
void Hint_SetComplete(i32 id);
void NewBuzz(void *pad, f32 duration, i32 a);
extern nuvec_s g_unk0095fd20;
extern i32 g_unk00960d98;
extern Unk661d60Player *Player[];

// FUNCTION: LEGOBATMAN 0x00661d60
i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position,
                   i32 player, i32 damage) {
  f32 judder;
  Unk661d60Obj *object;
  nuvec_s centre;
  nuvec_s position;
  nuvec_s direction;
  char *t = (char *)turret;
  if ((*(u16 *)(t + 0x13a) & 2) == 0) {
    return 1;
  }
  if (damage != 0 && (i8)t[0x12e] > 0) {
    if (damage == -1) {
      t[0x12e] = 0;
    } else {
      t[0x12e] = (u8)(t[0x12e] - (u8)damage);
    }
  } else {
    return 0;
  }
  if ((i8)t[0x12e] <= 0) {
    t[0x12e] = 0;
    judder = FUN_005ae160() < 0x8000 ? 0.4f : -0.4f;
    GameCam_Judder(GameCam, judder, 2, NULL);
    NewRumbleAllPlayers(1.0f, 0.0f, 0, 0);
    if (*(u32 *)(t + 0x108) & 0x2000) {
      *(u16 *)(t + 0x13a) |= 0x10;
    } else {
      *(u16 *)(t + 0x13a) |= 0x20;
      GameAnimSet_SetVisibility(*(void **)(t + 0x18), 0);
      Unk661d60Set *set = *(Unk661d60Set **)(t + 0x18);
      if (set != NULL) {
        for (object = set->objects; object != NULL; object = object->next) {
          if (object->data[1] == 3) {
            NuSpecialSetVisibility((char *)object + 4, 1);
          }
        }
      }
    }
    if (*(i16 *)(t + 0x124) != -1) {
      GizmoBlowUpTypeBlowUp(world, *(i16 *)(t + 0x124),
                            NuSpecialGetDrawPos(*(char **)(t + 0x1c) + 4));
    }
    centre = *(nuvec_s *)(t + 0x24);
    FUN_00604320(*(void **)(t + 0x18), &centre, NULL, 0, 2, 1, 1);
    if (*(u16 *)(t + 0x138) != 0xffff) {
      GameAudio_PlaySfxById(*(i16 *)(t + 0x138), &centre, 0, 0);
    }
    if (*(u16 *)(t + 0x10c) != 0 && ((*(u16 *)(t + 0x13a) & 0x400) == 0 ||
                                     (*(u32 *)(t + 0x108) & 0x40000) != 0)) {
      NuVecAdd(&position, &centre, (nuvec_s *)(t + 0x114));
      NuVecRotateX(&direction, &g_unk0095fd20, *(u16 *)(t + 0x110));
      NuVecRotateY(&direction, &direction, *(u16 *)(t + 0x112));
      AddPickups(*(u16 *)(t + 0x10c), 0, 0, 0, &position, &direction, 2.0f, -1,
                 *(f32 *)(t + 0x120), 2000000.0f, NULL, 1, 0);
      *(u16 *)(t + 0x13a) |= 0x400;
    }
    if ((*(u32 *)(t + 0x108) & 0x4000) && !(*(u32 *)(t + 0x108) & 0x10) &&
        g_unk00960d98 != -1) {
      Hint_SetComplete(g_unk00960d98);
    }
  } else if (player != -1 && (Player[player]->flags & 0x80) != 0) {
    NewBuzz(Player[player]->pad->bound_pad, 0.1f, 0);
  }
  return 1;
}

struct TurretTargetSet {
  i32 pad0;
  i32 count; // 0x04
  i32 pad8;
  GIZMO *gizmos; // 0x0c
};
struct TurretTargetBoltType {
  u8 pad0[0x58];
  unsigned __int64 flags; // 0x58
  u8 pad60[0x64 - 0x60];
  f32 near_distance; // 0x64
  f32 mid_distance;  // 0x68
  u16 near_angle;    // 0x6c
  u16 mid_angle;     // 0x6e
  u16 far_angle;     // 0x70
};
struct TurretTargetObject {
  u8 pad0[0x1150];
  GIZMO *collision_target; // 0x1150
};
struct BTWorld_s;
struct BoltTypeKw_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

struct BoltHitPad {
  nupad_s *bound_pad;
};
struct BoltHitOwner {
  u8 pad0[0x1fc];
  u8 flags1fc; // 0x1fc
  u8 pad1fd[0x24c - 0x1fd];
  i8 player_index; // 0x24c
  u8 pad24d[0x112c - 0x24d];
  BoltHitPad *pad; // 0x112c
  u8 pad1130[0x1158 - 0x1130];
  i32 f1158; // 0x1158
};
struct BoltHitBolt {
  u8 pad0[4];
  BoltHitOwner *owner; // 0x04
  u8 pad8[0x88 - 8];
  nuvec_s position; // 0x88
  u8 pad94[0xac - 0x94];
  nuvec_s direction; // 0xac
  u8 padb8[0xf0 - 0xb8];
  unsigned __int64 flags; // 0xf0
  u8 padf8[0x100 - 0xf8];
  u16 platform_id; // 0x100
  u8 pad102;
  u8 type_id; // 0x103
  u8 pad104[0x120 - 0x104];
  nuvec_s normal; // 0x120
};
struct BoltHitBoltType {
  u8 pad0[0x3a];
  u8 damage; // 0x3a
};
struct bolt_s;
void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal,
                           u8 *processed);
void GameCam_HitJudder(void);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);

// FUNCTION: LEGOBATMAN 0x00662020
i32 GizTurrets_BoltHitPlat(void *world, void *system_ptr, BOLT_s *bolt_in,
                           u8 *hit_flags) {
  BoltHitBolt *bolt = (BoltHitBolt *)bolt_in;
  GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)system_ptr;
  if (system != 0) {
    GIZTURRET_s *turret = system->turrets;
    for (i32 index = 0; index < system->count; ++index, ++turret) {
      if (!turret->visible || !turret->active || turret->b4 || turret->b5 ||
          !turret->b9) {
        continue;
      }
      Unk661d60Set *set = (Unk661d60Set *)turret->parts;
      for (Unk661d60Obj *object = set->objects; object != 0;
           object = object->next) {
        if (*(u16 *)(object->data + 2) == bolt->platform_id) {
          BoltHitBoltType *type = (BoltHitBoltType *)BoltType_FindByID(
              bolt->type_id, (BTWorld_s *)world);
          i32 damage;
          if (turret->flags108 & 0x100000) {
            damage = 0;
          } else if ((turret->flags108 & 0x80000) &&
                     !(bolt->flags & 0x400000000ui64)) {
            damage = 0;
          } else if (bolt->owner != 0 && (turret->flags108 & 0x10000) &&
                     bolt->owner->f1158 == 0) {
            damage = 0;
          } else if (bolt->owner != 0 && (turret->flags108 & 0x20000) &&
                     !(bolt->owner->flags1fc & 0x80)) {
            damage = 0;
          } else {
            damage = type->damage;
          }
          if (GizTurrets_Hit(world, turret, &bolt->position,
                             bolt->owner != 0 ? bolt->owner->player_index : -1,
                             damage) != 0) {
            if (bolt->owner != 0 && (bolt->owner->flags1fc & 0x80)) {
              NewRumble(bolt->owner->pad->bound_pad, 0.4f, 0);
              GameCam_HitJudder();
              return 1;
            }
          } else {
            Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->direction,
                                  &bolt->normal, 0);
          }
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006621a0
GIZMO *GizTurrets_GetBestBoltTarget(TurretTargetSet *set, f32 *output_distance,
                                    nuvec_s *output_position,
                                    nuvec_s *output_velocity,
                                    TurretTargetObject *object, nuvec_s *origin,
                                    nuvec_s *direction, f32 radius,
                                    f32 range_squared, i32 directional,
                                    i32 planar, i32 bolt_id) {
  TurretTargetBoltType *type = (TurretTargetBoltType *)BoltType_FindByID(
      bolt_id, (BTWorld_s *)g_unk00960894);
  nuvec_s *previous_position = 0;
  nuvec_s *best_position = 0;
  GIZMO *gizmo;
  GIZTURRET_s *turret;
  nuvec_s *position;
  GIZMO *best;
  GIZMO *previous;
  f32 best_distance;
  nuvec_s direction_copy;
  nuvec_s delta;
  nuvec_s minimum;
  nuvec_s maximum;
  f32 distance;
  f32 dot;
  u16 target_angle;
  i32 index;
  if (set != 0 && type != 0) {
    best_distance = 1000000000.0f;
    best = 0;
    previous = 0;
    direction_copy = *direction;
    minimum.x = origin->x - radius;
    minimum.z = origin->z - radius;
    maximum.x = origin->x + radius;
    maximum.z = origin->z + radius;
    if (directional != 0 && (type->flags & 0x20000) != 0) {
      direction_copy.y = 0.0f;
      NuVecNorm(&direction_copy, &direction_copy);
    }
    gizmo = set->gizmos;
    for (index = 0; index < set->count; ++index, ++gizmo) {
      turret = (GIZTURRET_s *)gizmo->object;
      if (!turret->visible || !turret->active || turret->b4 || turret->b5 ||
          turret->anim1c == 0 || (turret->flags108 & 0x280000)) {
        continue;
      }
      position = NuSpecialGetDrawPos(turret->anim1c + 4);
      if (position == 0) {
        continue;
      }
      if (position->x < minimum.x || position->x > maximum.x ||
          position->z < minimum.z || position->z > maximum.z) {
        continue;
      }
      if (planar == 0) {
        distance = NuVecDistSqr(position, origin, &delta);
      } else {
        distance = NuVecXZDistSqr(position, origin, &delta);
      }
      if (!(distance < range_squared)) {
        continue;
      }
      if (directional == 0) {
        NuVecRotateY(
            &direction_copy, &v001,
            NuAtan2D(position->x - origin->x, position->z - origin->z));
      }
      if ((type->flags & 0x20000) != 0) {
        delta.y = 0.0f;
      }
      NuVecNorm(&delta, &delta);
      dot = NuVecDot(&delta, &direction_copy);
      if (distance < type->near_distance && directional != 0) {
        target_angle = type->near_angle;
      } else if (type->mid_distance > distance) {
        target_angle = type->mid_angle;
      } else {
        target_angle = type->far_angle;
      }
      if (!(dot > NuSinApprox(target_angle + 0x4000)) ||
          !(distance < best_distance)) {
        continue;
      }
      if (object != 0 && gizmo == object->collision_target) {
        previous = gizmo;
        previous_position = position;
      } else {
        best_distance = distance;
        best = gizmo;
        best_position = position;
      }
    }
    if (best != 0) {
      *output_position = *best_position;
      *output_distance = best_distance;
      output_velocity->x = 0.0f;
      output_velocity->y = 0.0f;
      output_velocity->z = 0.0f;
      return best;
    }
    if (previous != 0) {
      *output_position = *previous_position;
      *output_distance = 1000000000.0f;
      output_velocity->x = 0.0f;
      output_velocity->y = 0.0f;
      output_velocity->z = 0.0f;
      return previous;
    }
  }
  return 0;
}

struct BoltHitObject {
  u8 pad0[0x80];
  nuvec_s collision_position; // 0x80
  u8 pad8c[0x112c - 0x8c];
  BoltHitPad *pad; // 0x112c
};
struct GizTurretBoltSys {
  u8 pad0[0xc];
  void (*stop_targeting)(void *object, nuvec_s *points, i32 a); // 0x0c
};
// GLOBAL: LEGOBATMAN 0x00962094
extern GizTurretBoltSys *BoltSys;
struct BTWorld_s;
struct bolt_s;
struct BoltTypeKw_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
i32 SphereSphereOverlap(nuvec_s *a, f32 radius_a, nuvec_s *b, f32 radius_b);
f32 NuSpecialGetOriginRadius(nuhspecial_s *sp);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal,
                           u8 *processed);
void GameCam_HitJudder(void);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);

// FUNCTION: LEGOBATMAN 0x00662530
i32 GizTurrets_BoltHit(void *world, GIZTURRETSYS_s *system,
                       BoltHitObject *object, nuvec_s *points, i32 point_count,
                       f32 radius, nuvec_s *minimum, nuvec_s *maximum,
                       BoltHitBolt *bolt, i32 hit_type, u8 *hit_flags) {
  GIZTURRET_s *turret;
  GIZTURRET_s *best = 0;
  nuvec_s *centre;
  nuvec_s normal;
  f32 turret_radius;
  f32 distance;
  f32 best_distance = 1000000000.0f;
  i32 index;
  i32 point;
  i32 damage;
  if (system != 0) {
    turret = system->turrets;
    for (index = 0; index < system->count; ++index, ++turret) {
      if (!turret->visible || !turret->active || turret->b4 || turret->b5 ||
          turret->anim1c == 0 || turret->b9) {
        continue;
      }
      turret_radius =
          NuSpecialGetOriginRadius((nuhspecial_s *)(turret->anim1c + 4));
      centre = NuSpecialGetDrawPos(turret->anim1c + 4);
      if (maximum->x < centre->x - turret_radius) {
        continue;
      }
      if (minimum->x > centre->x + turret_radius) {
        continue;
      }
      if (maximum->z < centre->z - turret_radius) {
        continue;
      }
      if (minimum->z > centre->z + turret_radius) {
        continue;
      }
      if (maximum->y < centre->y - turret_radius) {
        continue;
      }
      if (minimum->y > centre->y + turret_radius) {
        continue;
      }
      for (point = point_count - 1; point >= 0; --point) {
        if (SphereSphereOverlap(centre, turret_radius, &points[point],
                                radius) != 0) {
          distance = NuVecDistSqr(object != 0 ? &object->collision_position
                                              : &points[point],
                                  centre, 0);
          if (distance < best_distance) {
            best_distance = distance;
            best = turret;
          }
          break;
        }
      }
    }
  }
  if (best != 0) {
    if (best->flags108 & 0x100000) {
      damage = 0;
    } else if ((best->flags108 & 0x80000) && !(bolt->flags & 0x400000000ui64)) {
      damage = 0;
    } else if (hit_type == 2 || hit_type == 7) {
      damage = -1;
    } else {
      damage = 1;
      if (bolt != 0) {
        damage = ((BoltHitBoltType *)BoltType_FindByID(
                      bolt->type_id, (BTWorld_s *)g_unk00960894))
                     ->damage;
        if (Cheats_CheckFlags(2) && (bolt->flags & 3)) {
          damage *= 2;
        }
      }
    }
    BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
    if (GizTurrets_Hit(world, best, &bolt->position,
                       bolt->owner != 0 ? bolt->owner->player_index : -1,
                       damage) != 0) {
      if (object != 0) {
        NewRumble(object->pad->bound_pad, 0.4f, 0);
        GameCam_HitJudder();
      }
    } else {
      NuVecSub(&normal, &best->position, &bolt->position);
      NuVecNorm(&normal, &normal);
      Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->direction, &normal,
                            hit_flags);
    }
    if (BoltSys->stop_targeting != 0) {
      BoltSys->stop_targeting(object, points, 1);
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00662870
i32 GizTurrets_TotalScore(TurretOwnerView *owner) {
  i32 sum = 0;
  TurretListView *l = owner->list;
  if (l != NULL) {
    TurretEntryView *e = l->entries;
    if (e != NULL) {
      i32 n = l->num;
      if (n > 0) {
        do {
          sum += e->count;
          e++;
          n--;
        } while (n != 0);
      }
    }
  }
  return sum;
}

// FUNCTION: LEGOBATMAN 0x00662a00
void Unk_00662a00(void) {}

// from saga legoapi/gizmo/base/gizmessage.cpp
// FUNCTION: LEGOBATMAN 0x006633c0
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *message) {
  char local[32];
  NULISTLNK *node = NULL;
  if (sys != NULL) {
    if (message != NULL) {
      node = &message->links;
    } else if (name != NULL) {
      if (NuStrIStr((char *)name, gizaimessage_prefix) != NULL) {
        sprintf(local, "%s", name);
      } else {
        if (NuStrLen(name) + NuStrLen(gizaimessage_prefix) + 1 >=
            (i32)sizeof(local)) {
          return NULL;
        }
        sprintf(local, "%s%s", gizaimessage_prefix, name);
      }

      for (node = NuListGetHead(&sys->active_list); node != NULL;
           node = NuListGetNext(&sys->active_list, node)) {
        if (NuStrNICmp(local, ((GIZAIMESSAGE_s *)node)->name, sizeof(local)) ==
            0) {
          break;
        }
      }

      if (node == NULL) {
        node = NuListGetHead(&sys->free_list);
        if (node != NULL) {
          NuLinkedListRemove(&sys->free_list, node);
          NuLinkedListAppend(&sys->active_list, node);
          NuStrNCpy(((GIZAIMESSAGE_s *)node)->name, local, sizeof(local));
        }
      }
    }
  }
  return (GIZAIMESSAGE_s *)node;
}

// FUNCTION: LEGOBATMAN 0x00663510
NULISTLNK *QueryGizAIMessage(GIZAIMESSAGESYS_s *sys, GIZAIMESSAGE_s *message) {
  if (message == NULL) {
    return NuListGetHead(&sys->active_list);
  }
  return NuListGetNext(&sys->active_list, &message->links);
}

typedef struct GIZMOSYS_s GIZMOSYS;

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x00967b94
i32 gizaimessage_gizmotype_id = -1;

void AddGizmo(GIZMOSYS *gizmo_sys, i32 type_id, void *a, void *object);

// FUNCTION: LEGOBATMAN 0x00663540
i32 GizAIMessage_GetMaxGizmos(void *world) { return 0x40; }

// FUNCTION: LEGOBATMAN 0x00663550
void GizAIMessage_AddGizmos(GIZMOSYS *gizmo_sys, i32 type_id, void *world,
                            void *unused) {
  if (gizaimessagesys == NULL)
    return;
  GIZAIMESSAGE_s *message =
      (GIZAIMESSAGE_s *)NuListGetHead(&gizaimessagesys->active_list);
  while (message != NULL) {
    if ((message->flags & 1) != 0) {
      AddGizmo(gizmo_sys, gizaimessage_gizmotype_id, NULL, message);
      message->flags |= 2;
    }
    message = (GIZAIMESSAGE_s *)NuListGetNext(&gizaimessagesys->active_list,
                                              &message->links);
  }
}

// FUNCTION: LEGOBATMAN 0x006635b0
char *GizAIMessage_GetName(GIZAIMESSAGE_s *message) {
  return message != NULL ? message->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x006635c0
char *GizAIMessage_GetGizmoName(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return NULL;
  return ((GIZAIMESSAGE_s *)gizmo->object)->name;
}

// FUNCTION: LEGOBATMAN 0x006635e0
i32 GizAIMessage_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
  if (gizmo == NULL || gizmo->object == NULL || (u32)output_index > 7)
    return 0;
  GIZAIMESSAGE_s *message = (GIZAIMESSAGE_s *)gizmo->object;
  return message->value == (f32)message->output_values[output_index];
}

// FUNCTION: LEGOBATMAN 0x00663620
char *GizAIMessage_GetOutputName(GIZMO *gizmo, i32 output_index) {
  // GLOBAL: LEGOBATMAN 0x00ad2114
  static char returnstr[4];
  if (gizmo == NULL || gizmo->object == NULL || (u32)output_index > 7)
    return NULL;
  GIZAIMESSAGE_s *message = (GIZAIMESSAGE_s *)gizmo->object;
  sprintf(returnstr, "%d", (i32)message->output_values[output_index]);
  return returnstr;
}

// FUNCTION: LEGOBATMAN 0x00663660
i32 GizAIMessage_GetNumOutputs(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  return ((GIZAIMESSAGE_s *)gizmo->object)->output_count;
}

// FUNCTION: LEGOBATMAN 0x00663680
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2118
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "Message";
  addtype.prefix = gizaimessage_prefix;
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = GizAIMessage_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizAIMessage_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizAIMessage_GetGizmoName;
  addtype.fns.get_output_fn = GizAIMessage_GetOutput;
  addtype.fns.get_output_name_fn = GizAIMessage_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizAIMessage_GetNumOutputs;
  addtype.fns.activate_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = NULL;
  addtype.fns.clear_progress_fn = NULL;
  addtype.fns.store_progress_fn = NULL;
  addtype.fns.reset_fn = NULL;
  addtype.fns.reserve_buffer_space_fn = NULL;
  addtype.fns.load_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  gizaimessage_gizmotype_id = type_id;
  return &addtype;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gizturret_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

void GizTurrets_Draw(void *world, void *sys, f32 dt);
void GizTurrets_StoreProgress(void *world, void *sys, void *progress);
void GizTurrets_Reset(void *world, void *sys, void *progress);
void *GizTurrets_ReserveBufferSpace(void *world);
i32 GizTurrets_Load(void *world, void *sys);
void GizTurrets_AddLevelSfx(void *world, void *sys, i32 *sfx_ids,
                            i32 *sfx_count, i32 max_sfx);

// GLOBAL: LEGOBATMAN 0x00967a14
i32 turret_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x006628b0
ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00967ad4
  static char *name = "GizTurret";
  // GLOBAL: LEGOBATMAN 0x00ad2010
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZTURRETPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizTurrets_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizTurrets_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = GizTurrets_Update;
  addtype.fns.draw_fn = GizTurrets_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizTurret_GetGizmoName;
  addtype.fns.get_output_fn = GizTurret_GetOutput;
  addtype.fns.get_output_name_fn = GizTurret_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizTurret_GetNumOutputs;
  addtype.fns.activate_fn = GizTurret_Activate;
  addtype.fns.activate_rev_fn = GizTurret_ActivateRev;
  addtype.fns.set_visibility_fn = GizTurret_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizTurret_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = GizTurrets_BoltHitPlat;
  addtype.fns.get_best_bolt_target_fn = (void *)GizTurrets_GetBestBoltTarget;
  addtype.fns.bolt_hit_fn = (void *)GizTurrets_BoltHit;
  addtype.fns.allocate_progress_data_fn = GizTurrets_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizTurrets_ClearProgress;
  addtype.fns.store_progress_fn = GizTurrets_StoreProgress;
  addtype.fns.reset_fn = GizTurrets_Reset;
  addtype.fns.reserve_buffer_space_fn = GizTurrets_ReserveBufferSpace;
  addtype.fns.load_fn = GizTurrets_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizTurrets_PostLoad;
  addtype.fns.add_level_sfx_fn = GizTurrets_AddLevelSfx;
  turret_gizmotype_id = type_id;
  return &addtype;
}

// TCS layout, from saga-pc legoapi/gizmo/base/gizmessage.h
typedef struct gizaimessage_s { // size 0x38
  NULISTLNK links;              // 0x00
  char name[32];                // 0x08
  f32 value;                    // 0x28
  i8 output_values[8];          // 0x2c
  i8 output_count;              // 0x34
  u8 unknown_35;                // 0x35
  u16 flags;                    // 0x36
} GIZAIMESSAGE;

// TCS layout, from saga-pc legoapi/gizmo/base/gizmessage.h
typedef struct gizaimessagesys_s { // size 0x18
  i32 count;                       // 0x00
  GIZAIMESSAGE *messages;          // 0x04
  NULISTHDR free_list;             // 0x08
  NULISTHDR active_list;           // 0x10
} GIZAIMESSAGESYS;

void ResetGizAIMessageSys(GIZAIMESSAGESYS *sys);

// from saga-pc legoapi/gizmessage.cpp
// FUNCTION: LEGOBATMAN 0x00663770
GIZAIMESSAGESYS *CreateGizAIMessageSys(VARIPTR *buffer, VARIPTR *buffer_end,
                                       i32 count) {
  GIZAIMESSAGESYS *sys = (GIZAIMESSAGESYS *)AISysBufferAlloc(
      buffer, buffer_end, sizeof(GIZAIMESSAGESYS));
  if (sys != NULL) {
    memset(sys, 0, sizeof(GIZAIMESSAGESYS));
    sys->messages = (GIZAIMESSAGE *)AISysBufferAlloc(
        buffer, buffer_end, (u32)count * sizeof(GIZAIMESSAGE));
    if (sys->messages != NULL) {
      sys->count = count;
      ResetGizAIMessageSys(sys);
    }
  }
  return sys;
}

// FUNCTION: LEGOBATMAN 0x006637e0
f32 GetGizAIMessageValue(GIZAIMESSAGESYS_s *sys, char const *name,
                         GIZAIMESSAGE_s *out) {
  GIZAIMESSAGE_s *msg = CheckGizAIMessage(sys, name, out);
  if (msg != 0) {
    return msg->value;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00663810
void SetGizAIMessageValue(GIZAIMESSAGESYS_s *sys, char const *name, f32 value,
                          GIZAIMESSAGE_s *out) {
  GIZAIMESSAGE_s *msg = CheckGizAIMessage(sys, name, out);
  if (msg != 0) {
    msg->value = value;
  }
}
