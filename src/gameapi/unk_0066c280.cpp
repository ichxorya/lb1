// gameapi/unk_0066c280.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x0066c280
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0066c2a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0066c280(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's Teleport file (saga
// legoapi/gizmos/transport/teleport.cpp, Teleports_Load ..
// Teleport_RegisterGizmo 0x66dcb0).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "area_unk.h"
#include <stddef.h>

typedef struct TELEPORT_s {
  char name[0x10]; // 0x00
  u8 pad10[0x40 - 0x10];
  nuvec_s v40; // 0x40
  nuvec_s v4c; // 0x4c
  nuvec_s v58; // 0x58
  nuvec_s v64; // 0x64
  nuvec_s v70; // 0x70
  nuvec_s v7c; // 0x7c
  f32 f88;     // 0x88
  f32 f8c;     // 0x8c
  f32 f90;     // 0x90
  f32 f94;     // 0x94
  f32 f98;     // 0x98
  f32 f9c;     // 0x9c
  u8 pada0[0xaa - 0xa0];
  u16 saa;        // 0xaa
  u16 sac;        // 0xac
  u16 sae;        // 0xae
  u8 visible : 1; // 0xb0
  u8 enabled : 1; // 0xb0 bit 1
  u8 active : 1;  // 0xb0 bit 2, occupied
  u8 padb1[0xb4 - 0xb1];
  nuhspecial_s special_b4; // 0xb4
  nuhspecial_s special_c0; // 0xc0
  nuhspecial_s special_cc; // 0xcc
  nuhspecial_s special_d8; // 0xd8
  u16 rot[4];              // 0xe4
  numtx_s mtx[2];          // 0xec
  u16 s16c;                // 0x16c
  u16 s16e;                // 0x16e
  u16 s170;                // 0x170
  u16 s172;                // 0x172
  f32 f174;                // 0x174
} TELEPORT;

typedef struct TELEPORTPROGRESS_s {
  u32 enabled[1]; // 0x00
  u32 visible[1]; // 0x04
} TELEPORTPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// GLOBAL: LEGOBATMAN 0x00967e74
static char *Teleport_Prefix = "TLT_";
// GLOBAL: LEGOBATMAN 0x00967e78
static i32 g_unk00967e78 = 2;
// GLOBAL: LEGOBATMAN 0x00967e7c
static char *Teleport_OutputNames[2] = {"Occupied", "Not Occupied"};
// GLOBAL: LEGOBATMAN 0x00967e84
i32 teleport_gizmotype_id = -1;

// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" u16 EdFileReadUnsignedShort(void);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

extern f32 g_unk00851344;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

static inline f32 TeleMin(f32 a, f32 b) {
  if (a <= b) {
    return a;
  }
  return b;
}

// FUNCTION: LEGOBATMAN 0x0066c2c0
TELEPORT *Teleport_FindNearest(char *world, nuvec_s *pos, f32 *out_dist,
                               nuvec_s *out_pos) {
  f32 best = g_unk00851344;
  TELEPORT *found = NULL;
  TELEPORT *t = *(TELEPORT **)(world + 0x4790);
  i32 i;
  for (i = 0; i < *(i32 *)(world + 0x4794); i++) {
    f32 d = NuVecDistSqr(pos, &t->v70, 0);
    f32 d2 = NuVecDistSqr(pos, &t->v7c, 0);
    if (d2 < d) {
      d = d2;
    }
    if (d < best) {
      best = d;
      found = t;
    }
    t++;
  }
  if (out_dist) {
    *out_dist = best;
  }
  if (out_pos && found) {
    f32 a = NuVecDistSqr(pos, &found->v70, 0);
    f32 b = NuVecDistSqr(pos, &found->v7c, 0);
    if (b < a) {
      *out_pos = found->v7c;
    } else {
      *out_pos = found->v70;
    }
  }
  return found;
}

static inline void ReadString(char *s) {
  i32 len = EdFileReadChar();
  EdFileRead(s, len);
}

// FUNCTION: LEGOBATMAN 0x0066c3e0
i32 Teleports_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char name[0x40];
  if (world->teleport_count == 0) {
    EdFileReadInt();
    i32 count = EdFileReadInt();
    TELEPORT *t = world->teleports;
    world->teleport_count = 0;
    for (i32 i = 0; i < count; i++) {
      i32 failed = 0;
      ReadString(t->name);
      ReadString(name);
      if (!NuSpecialFind(things_scene, &t->special_c0, name, 0))
        failed = 1;
      ReadString(name);
      if (!NuSpecialFind(things_scene, &t->special_cc, name, 0))
        failed = 1;
      ReadString(name);
      if (!NuSpecialFind(things_scene, &t->special_d8, name, 0))
        failed = 1;
      EdFileReadNuVec(&t->v40);
      EdFileReadNuVec(&t->v64);
      t->f88 = EdFileReadFloat();
      t->f8c = EdFileReadFloat();
      t->f90 = EdFileReadFloat();
      t->f94 = EdFileReadFloat();
      t->f98 = EdFileReadFloat();
      t->f9c = EdFileReadFloat();
      t->saa = EdFileReadUnsignedShort();
      t->sac = EdFileReadUnsignedShort();
      t->sae = EdFileReadUnsignedShort();
      if (g_unk00967e78 >= 2) {
        EdFileReadNuVec(&t->v70);
        EdFileReadNuVec(&t->v7c);
      } else {
        t->v70 = t->v40;
        t->v7c = t->v64;
      }
      if (!failed) {
        world->teleport_count++;
        t++;
      }
    }
    for (i32 j = 0; j < world->teleport_count; j++) {
      TELEPORT *p = world->teleports;
      p->visible = 1;
      if (p->f90 > 0.0f)
        p->sae |= 2;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0066c640
void *Teleports_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->teleports = NULL;
  world->teleport_count = 0;
  if (world->current_level->max_teleports > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->teleports = (TELEPORT *)world->buf104.void_ptr;
    world->buf104.addr +=
        world->current_level->max_teleports * sizeof(TELEPORT);
  }
  return world->teleports;
}

// FUNCTION: LEGOBATMAN 0x0066c690
void *Teleports_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TELEPORTPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0066c6b0
void Teleports_ClearProgress(void *world, void *progress_ptr) {
  TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->enabled[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x0066c6d0
void Teleports_StoreProgress(void *world_ptr, void *unused,
                             void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Teleports_ClearProgress(NULL, progress);
  if (world != NULL && world->teleports != NULL) {
    TELEPORT *teleport = world->teleports;
    for (i32 i = 0; i < world->teleport_count; i++, teleport++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i % 32);
      if (!teleport->visible)
        progress->visible[word] &= ~bit;
      if (!teleport->enabled)
        progress->enabled[word] &= ~bit;
    }
  }
}

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NewTerrPlatformsOff(void);
struct GameObject_s;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm;

static __forceinline void Teleport_SetOffset(nuvec_s *v) {
  v->x = v->y = 0.0f;
  v->z = 0.3f;
}

#define TELEPORT_RESET_END(pos, mid, side, angle, x_rot, z_rot)                \
  {                                                                            \
    Teleport_SetOffset(&v);                                                    \
    NuVecRotateY(&v, &v, angle);                                               \
    NuVecAdd(&side, &mid, &v);                                                 \
    NuVecSub(&pos, &mid, &v);                                                  \
    NewTerrPlatformsOff();                                                     \
    f32 h = GameShadow(NULL, &pos, 0.2f, -1);                                  \
    f32 d = NuFabs(h - pos.y);                                                 \
    if (h != 2000000.0f && d < 0.2f) {                                         \
      pos.y = h + 0.005f;                                                      \
      FindAnglesZX(&ShadNorm, &x_rot, &z_rot);                                 \
    } else {                                                                   \
      x_rot = z_rot = 0;                                                       \
    }                                                                          \
  }

// STUB: LEGOBATMAN 0x0066c770
void Teleports_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
  TELEPORT *t = world->teleports;
  if (t == NULL)
    return;
  for (i32 i = 0; i < world->teleport_count; i++, t++) {
    t->active = 0;
    t->visible = 1;
    t->enabled = 1;
    for (i32 k = 0; k < 2; k++) {
      t->rot[k] = t->rot[k + 2] = 0;
    }
    nuvec_s v;
    TELEPORT_RESET_END(t->v40, t->v70, t->v4c, t->saa, t->s16c, t->s170);
    TELEPORT_RESET_END(t->v64, t->v7c, t->v58, t->sac, t->s16e, t->s172);
    t->f174 = 0.0f;
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i % 32);
      t->visible = (progress->visible[word] & bit) != 0;
      t->enabled = (progress->enabled[word] & bit) != 0;
    }
  }
}

void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void Unk005b2480(WORLDINFO_s *world, nuvec_s *pos, i32 rx, i32 rz, f32 scale,
                 f32 alpha, i32 a, i32 b);
// GLOBAL: LEGOBATMAN 0x00967f30
extern nuvec_s g_unk00967f30;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s g_unkab056c;

// STUB: LEGOBATMAN 0x0066ca00
void FUN_0066ca00(WORLDINFO_s *world) {
  TELEPORT *t = world->teleports;
  if (t != NULL) {
    i32 i;
    EnableShadowMapRendering(0);
    for (i = 0; i < world->teleport_count; i++, t++) {
      if (t->visible) {
        i32 k;
        g_unk00967f30.y = t->f94;
        for (k = 0; k < 2; k++) {
          numtx_s m;
          nuvec_s p;
          NuMtxSetTranslation(&m, &(&t->v70)[k]);
          NuMtxPreRotateY(&m, (&t->saa)[k]);
          NuSpecialDrawAt(&t->special_c0, &m);
          m = t->mtx[k];
          *(u32 *)&m.m30 = *(u32 *)&g_unkab056c.x;
          *(u32 *)&m.m31 = *(u32 *)&g_unkab056c.y;
          *(u32 *)&m.m32 = *(u32 *)&g_unkab056c.z;
          NuMtxRotateY(&m, (&t->saa)[k]);
          p = (&t->v70)[k];
          p.x = g_unk00967f30.x + p.x;
          p.y = g_unk00967f30.y + p.y;
          p.z = g_unk00967f30.z + p.z;
          NuMtxTranslate(&m, &p);
          NuSpecialDrawAt(&(&t->special_cc)[k], &m);
        }
        if (t->f174 > 0.0f) {
          Unk005b2480(world, &t->v40, t->s16c, t->s170, t->f174, 1.0f, -1, -1);
          if ((*(u8 *)&t->sae & 1) == 0) {
            Unk005b2480(world, &t->v64, t->s16e, t->s172, t->f174, 1.0f, -1,
                        -1);
          }
        }
      }
    }
    ResetShadowMapRendering();
  }
}

extern WORLDINFO_s *WORLD;

i32 NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
// GLOBAL: LEGOBATMAN 0x00ad2614
extern i32 g_unk00ad2614;

struct TpFindObj {
  u8 pad0[0xac];
  f32 radius; // 0xac
  u8 padb0[0x19c - 0xb0];
  nuvec_s pos; // 0x19c
};

// FUNCTION: LEGOBATMAN 0x0066cc20
TELEPORT *FUN_0066cc20(TpFindObj *object, f32 range, TELEPORT *only) {
  TELEPORT *t = WORLD->teleports;
  if (t == NULL) {
    return NULL;
  }
  TELEPORT *best = NULL;
  f32 radius_sq = object->radius * 2.0f;
  radius_sq *= radius_sq;
  f32 best_dist = 100000000.0f;
  for (i32 i = 0; i < WORLD->teleport_count; i++, t++) {
    if (only != NULL) {
      t = only;
      i = WORLD->teleport_count;
    }
    if (t->active || !t->enabled) {
      continue;
    }
    if (NuSpecialExistsFn(&t->special_b4)) {
      nuinstanim_s *anim = NuSpecialGetInstAnim(&t->special_b4);
      if (anim != NULL) {
        if ((anim->flags50 & 1) || anim->ltime == 1.0f) {
          continue;
        }
      } else if (NuSpecialGetVisibilityFn(&t->special_b4)) {
        continue;
      }
    }
    i32 range_flag = t->sae & 2;
    f32 dist = NuVecDistSqr(&object->pos, &t->v40, 0);
    if ((range != 0.0f ? dist < range : dist < (f64)(0.35f * 0.35f)) &&
        (best == NULL || dist < best_dist)) {
      best_dist = dist;
      best = t;
      g_unk00ad2614 = 0;
    }
    if (t->sae & 1) {
      continue;
    }
    dist = NuVecDistSqr(&object->pos, &t->v64, 0);
    if (((range != 0.0f && dist < range) ||
         (range_flag ? dist < (f64)(0.35f * 0.35f) : dist < radius_sq)) &&
        (best == NULL || dist < best_dist)) {
      best_dist = dist;
      best = t;
      g_unk00ad2614 = 1;
    }
  }
  return best;
}

struct TeleportE8 {
  char pad0[0xe8];
  i32 f_e8;
  char pad1[0x178 - 0xec];
};

struct Obj0066ce30Inner {
  char pad0[0xae];
  u8 fae;
};
struct Obj0066ce30 {
  char pad0[0x9bc];
  Obj0066ce30Inner *p9bc;
  char pad1[0x9da - 0x9c0];
  u8 f9da;
  char pad2[0x9e4 - 0x9db];
  u32 f9e4;
};

// FUNCTION: LEGOBATMAN 0x0066ce30
static void FUN_0066ce30(Obj0066ce30 *o, i32 *a, i32 *b) {
  if (o->p9bc->fae & 4) {
    if (o->f9e4 & 0x400) {
      *a = 0;
      *b = 3;
    } else {
      *a = 3;
      *b = 0;
    }
  } else if (o->f9e4 & 0x400) {
    if (o->f9da > 0) {
      *a = 2;
      *b = 3;
    } else {
      *a = 0;
      *b = 1;
    }
  } else {
    if (o->f9da > 0) {
      *a = 1;
      *b = 0;
    } else {
      *a = 3;
      *b = 2;
    }
  }
}

struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// GLOBAL: LEGOBATMAN 0x00851400
extern const f32 g_unk00851400;

// FUNCTION: LEGOBATMAN 0x0066cec0
static void FUN_0066cec0(char *o, i32 to, i32 from) {
  if ((*(i32 ***)(o + 0x50))[3][*(i16 *)(o + 0x9d0)] != 0) {
    f32 speed =
        AnimSpeedZ(*(CHARACTERMODEL_s **)(o + 0x50), *(i16 *)(o + 0x9d0));
    if (speed != 0.0f) {
      *(f32 *)(o + 0x998) =
          NuVecXZDist((nuvec_s *)(*(char **)(o + 0x9bc) + to * 12 + 0x40),
                      (nuvec_s *)(*(char **)(o + 0x9bc) + from * 12 + 0x40),
                      0) /
          NuFabs(speed);
      return;
    }
  }
  if (*(u8 *)(*(char **)(o + 0x9bc) + 0xae) & 4)
    *(f32 *)(o + 0x998) = g_unk00851400;
  else
    *(f32 *)(o + 0x998) = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0066cf70
void Teleports_ClearE8(WORLDINFO_s *world) {
  TeleportE8 *t = (TeleportE8 *)world->teleports;
  if (t != NULL) {
    for (i32 i = 0; i < WORLD->teleport_count; i++, t++) {
      t->f_e8 = 0;
    }
  }
}

extern i32 g_unk00960544;
extern i32 g_unk009cabf4;
extern f32 FRAMETIME;
extern i32 HIGHGAMEOBJECT;
extern char *GAMEOBJECTS_unk;
extern "C++" u16 SeekRot(u16 cur, u16 tgt, f32 rate);
extern f32 SeekLinearF(f32 cur, f32 tgt, f32 step);
extern i32 NuSpecialExistsFn(void *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern void NuMtxPreRotateX(numtx_s *m, i32 a);

static inline void SpinPanel(u16 *rot, nuhspecial_s *sp, numtx_s *m) {
  *rot = SeekRot(*rot, rot[2], 5.0f);
  if (NuSpecialExistsFn(sp)) {
    *m = *NuSpecialGetDrawMtx(sp);
    NuMtxPreRotateX(m, *rot);
  }
}

// FUNCTION: LEGOBATMAN 0x0066cfc0
void FUN_0066cfc0(WORLDINFO_s *world) {
  TELEPORT *t = world->teleports;
  if (t != NULL) {
    for (i32 i = 0; i < WORLD->teleport_count; i++, t++) {
      for (i32 j = 0; j < 2; j++) {
        SpinPanel(&t->rot[j], &(&t->special_cc)[j], &t->mtx[j]);
      }
      if (g_unk00960544 != -1 && t->active) {
        i32 k;
        for (k = 0; k < HIGHGAMEOBJECT; k++) {
          char *o = GAMEOBJECTS_unk + k * 0x1648;
          if ((o[0x1fc] & 1) && o[0x9db] == g_unk00960544)
            break;
        }
        if (k == HIGHGAMEOBJECT)
          t->active = 0;
      }
      f32 target;
      if (g_unk009cabf4)
        target = 1.0f;
      else if (t->visible && t->enabled && !t->active)
        target = 1.0f;
      else
        target = 0.0f;
      if (t->f174 != target)
        t->f174 = SeekLinearF(t->f174, target, (f32)(FRAMETIME * 4.0));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0066d180
void Unk_0066d180(void) {}

struct GameObject_s;
struct ANIMPACKET_s;
struct nupad_s;
struct Unk0062bf50;
struct Unk0062c540Obj;
struct Unk0062c540Target;
// GLOBAL: LEGOBATMAN 0x009604a4
extern i32 g_unk009604a4;
// GLOBAL: LEGOBATMAN 0x00960dc0
extern i32 g_unk00960dc0;
// GLOBAL: LEGOBATMAN 0x00960dc4
extern i32 g_unk00960dc4;
// GLOBAL: LEGOBATMAN 0x00961a48
extern i16 g_unk00961a48;
// GLOBAL: LEGOBATMAN 0x00960544
extern i32 g_unk00960544;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *g_unk0095f624;
i32 SuperWeirdo(GameObject_s *object);
i32 NuAtan2D(f32 dx, f32 dy);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);
i32 CurrentAnim(ANIMPACKET_s *packet);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void PlayGruntSfx(GameObject_s *object);
bool IsUnk0062bf50Clear(Unk0062bf50 *p);
Unk0062c540Target *FUN_0062c540(Unk0062c540Obj *o);
void FUN_0062c880(char *obj, i32 item, i32 flag);
void FUN_004013ca(void *a, void *b, i32 c);
i32 Unk_objInNetWaitContext004019ba(void *obj, i32 context);
i32 ObjLandReady(char *obj);
void Hint_SetComplete(i32 id);
char *FUN_0066cc20(char *o, f32 d, void *t);
extern nuvec_s g_unkab056c;

#define O66D(T, off) (*(T *)(o + (off)))

// FUNCTION: LEGOBATMAN 0x0066d190
void FUN_0066d190(char *o, i32 arg2) {
  char *p;
  i32 start, end;
  f32 blend;
  if (!(*(u32 *)(O66D(char *, 0x54) + 4) & 0x40000)) {
    p = O66D(char *, 0x1144);
    if (p == 0 || !(*(u32 *)(p + 0x14) & 0x400)) {
      if (SuperWeirdo((GameObject_s *)o) == 0)
        return;
    }
  }
  if (O66D(i8, 0x9db) == g_unk00960544) {
    if (O66D(u8, 0x9d9) == 0) {
      u32 rot = (~(O66D(u32, 0x9e4) << 5) & 0x8000) | 0x4000;
      i32 i;
      for (i = 0; i < 2; i++) {
        if (NuSpecialExistsFn(O66D(char *, 0x9bc) + (i * 3 + 0x33) * 4) != 0) {
          f32 height =
              O66D(f32, 0x1a0) - *(f32 *)(O66D(char *, 0x9bc) + i * 12 + 0x74);
          f32 dy = NuFabs(height);
          if ((f64)dy < (f64)0.4f &&
              (f64)NuVecXZDistSqr(
                  (nuvec_s *)(o + 0x80),
                  (nuvec_s *)(O66D(char *, 0x9bc) + i * 12 + 0x70),
                  0) < (f64)(0.35f * 0.35f)) {
            *(u16 *)(O66D(char *, 0x9bc) + i * 2 + 0xe8) =
                i == 0 ? -(u16)rot : (u16)rot;
            if (!(O66D(u16, 0x9c8) & (1 << i))) {
              O66D(u16, 0x9c8) |= (u16)(1 << i);
              GameAudio_PlaySfx(0x99, (nuvec_s *)(o + 0x80), 0, 0);
              NewBuzzFrames(*O66D(nupad_s **, 0x112c), 2, 0);
            }
          } else if ((O66D(u16, 0x9c8) & (1 << i)) &&
                     !(O66D(u16, 0x9cc) & (1 << i))) {
            O66D(u16, 0x9cc) |= (u16)(1 << i);
            GameAudio_PlaySfx(0x9a, (nuvec_s *)(o + 0x80), 0, 0);
            NewBuzzFrames(*O66D(nupad_s **, 0x112c), 1, 0);
          }
        }
      }
    }
    switch (O66D(u8, 0x9d9)) {
    case 1: {
      blend = O66D(f32, 0x98c) - FRAMETIME;
      O66D(f32, 0x98c) = blend;
      if (blend <= 0.0f) {
        char *t;
        char *pa;
        char *pb;
        blend = 1.0f;
        O66D(u8, 0x9d9) = 0;
        FUN_0066ce30((Obj0066ce30 *)o, &start, &end);
        FUN_0066cec0(o, start, end);
        O66D(f32, 0x98c) = O66D(f32, 0x998);
        t = O66D(char *, 0x9bc);
        pa = t + start * 12 + 0x40;
        pb = t + end * 12 + 0x40;
        O66D(u16, 0x5a) = O66D(u16, 0x58) = O66D(u16, 0x246) = (u16)NuAtan2D(
            *(f32 *)pb - *(f32 *)pa, *(f32 *)(pb + 8) - *(f32 *)(pa + 8));
      } else {
        blend = (f32)(1.0 - (f64)blend * 0.5);
      }
      {
        i32 ia, ib;
        if (O66D(u32, 0x9e4) & 0x400) {
          ia = 1;
          ib = ia + 1;
        } else {
          ia = 2;
          ib = 1;
        }
        char *t = O66D(char *, 0x9bc);
        char *pa = t + ia * 12 + 0x40;
        char *pb = t + ib * 12 + 0x40;
        O66D(f32, 0x5c) = (*(f32 *)pb - *(f32 *)pa) * blend + *(f32 *)pa;
        O66D(f32, 0x60) =
            (*(f32 *)(pb + 4) - *(f32 *)(pa + 4)) * blend + *(f32 *)(pa + 4);
        O66D(f32, 0x64) =
            (*(f32 *)(pb + 8) - *(f32 *)(pa + 8)) * blend + *(f32 *)(pa + 8);
        *(nuvec_s *)(o + 0x68) = g_unkab056c;
      }
      break;
    }
    case 0: {
      i32 done = 0;
      char *t;
      char *pa;
      char *pb;
      nuvec_s tgt;
      if (O66D(i32 ***, 0x50)[3][O66D(i16, 0x9d0)] == 0 ||
          CurrentAnim((ANIMPACKET_s *)(o + 8)) == O66D(i16, 0x9d0)) {
        blend = O66D(f32, 0x98c) - FRAMETIME;
        O66D(f32, 0x98c) = blend;
        if (blend <= 0.0f) {
          O66D(f32, 0x98c) = 0.0f;
          O66D(i8, 0x9db) = (i8)0xff;
          done = 1;
          FUN_004013ca(o, o + 0x80, 0);
        }
      }
      blend = 1.0f - O66D(f32, 0x98c) / O66D(f32, 0x998);
      FUN_0066ce30((Obj0066ce30 *)o, &start, &end);
      t = O66D(char *, 0x9bc);
      pa = t + start * 12 + 0x40;
      pb = t + end * 12 + 0x40;
      tgt.x = (*(f32 *)(pb) - *(f32 *)(pa)) * blend + *(f32 *)(pa);
      tgt.y = (*(f32 *)(pb + 4) - *(f32 *)(pa + 4)) * blend + *(f32 *)(pa + 4);
      tgt.z = (*(f32 *)(pb + 8) - *(f32 *)(pa + 8)) * blend + *(f32 *)(pa + 8);
      SeekVec((nuvec_s *)(o + 0x5c), (nuvec_s *)(o + 0x5c), &tgt, 10.0f);
      *(nuvec_s *)(o + 0x68) = g_unkab056c;
      O66D(f32, 0x60) += blend * 0.0025f;
      if (done) {
        t = O66D(char *, 0x9bc);
        if (!(*(u8 *)(t + 0xae) & 4) && O66D(u8, 0x9da) == 0) {
          i32 idx = (O66D(u32, 0x9e4) & 0x400) ? 1 : 2;
          u32 m;
          O66D(u8, 0x9da) = 1;
          O66D(i8, 0x9db) = (i8)g_unk00960544;
          O66D(u8, 0x9d9) = 1;
          O66D(f32, 0x98c) = 2.0f;
          pa = t + idx * 12 + 0x40;
          *(nuvec_s *)(o + 0x8c) = *(nuvec_s *)pa;
          *(nuvec_s *)(o + 0x5c) = *(nuvec_s *)pa;
          GameCam_Blend(g_unk0095f624, 0.5f, 0.0f, 1);
          m = ~(O66D(u32, 0x9e4) >> 10) & 1;
          if (O66D(u16, 0x9cc) & (1 << m))
            return;
          O66D(u16, 0x9cc) |= 1 << m;
        } else {
          O66D(u8, 0x24d) = 0;
          O66D(f32, 0x6c) = -0.1f;
          *(u8 *)(t + 0xb0) &= 0xfb;
          if (O66D(u16, 0x9cc) == 3)
            return;
        }
        GameAudio_PlaySfx(0x9a, (nuvec_s *)(o + 0x80), 0, 0);
        NewBuzzFrames(*O66D(nupad_s **, 0x112c), 1, 0);
      }
      break;
    }
    }
  } else {
    char *tgt;
    Unk0062c540Target *target;
    if (O66D(i8, 0x24d) == 0 || O66D(u8, 0x257) != 0)
      return;
    if (!(O66D(u8, 0x1fc) & 0x80) && O66D(u8, 0x1420) != 3)
      return;
    if (!ObjLandReady(o)) {
      if (g_unk009604a4 == -1 || O66D(i8, 0x9db) != g_unk009604a4) {
        if (!Unk_objInNetWaitContext004019ba(o, g_unk00960544))
          return;
      }
    }
    if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)((Unk0062bf50 *)o,
                                                          0x23)) {
      char *r = FUN_0066cc20(o, 0.0f, 0);
      if (r)
        FUN_0062c880(o, (i32)r, 0x23);
    }
    target = FUN_0062c540((Unk0062c540Obj *)o);
    if (!target)
      return;
    tgt = FUN_0066cc20(o, 0.0f, target);
    if (!tgt)
      return;
    if (Unk_objInNetWaitContext004019ba(o, g_unk00960544)) {
      f32 rem = O66D(f32, 0x98c) - FRAMETIME;
      O66D(f32, 0x98c) = rem;
      if (rem <= 0.0f) {
        O66D(i8, 0x9db) = (i8)0xff;
        O66D(i32, 0x9c4) = 0;
      }
    }
    if (!arg2 && !(Unk_objInNetWaitContext004019ba(o, g_unk00960544) &&
                   O66D(i32, 0x9c4))) {
      if (O66D(u8, 0x1fc) & 0x80)
        O66D(u32, 0x1310) |= 0x80;
      return;
    }
    {
      char *t;
      char *pa;
      char *pb;
      O66D(i8, 0x9db) = (i8)g_unk00960544;
      O66D(char *, 0x9bc) = tgt;
      *(u8 *)(tgt + 0xb0) |= 4;
      struct Bits66d {
        u32 pad : 10;
        u32 b10 : 1;
      };
      ((Bits66d *)&O66D(u32, 0x9e4))->b10 = g_unk00ad2614 == 0;
      PlayGruntSfx((GameObject_s *)o);
      GameCam_Blend(0, 0.5f, 0.0f, 1);
      if (O66D(u8, 0x1fc) & 0x80) {
        Hint_SetComplete(g_unk00960dc0);
        Hint_SetComplete(g_unk00960dc4);
      }
      O66D(i16, 0x9d0) = g_unk00961a48;
      O66D(u8, 0x9d9) = 0;
      O66D(u8, 0x9da) = 0;
      FUN_0066ce30((Obj0066ce30 *)o, &start, &end);
      FUN_0066cec0(o, start, end);
      O66D(f32, 0x98c) = O66D(f32, 0x998);
      t = O66D(char *, 0x9bc);
      pa = t + start * 12 + 0x40;
      pb = t + end * 12 + 0x40;
      O66D(u16, 0x5a) = (u16)NuAtan2D(*(f32 *)pb - *(f32 *)pa,
                                      *(f32 *)(pb + 8) - *(f32 *)(pa + 8));
      *(nuvec_s *)(o + 0x68) = g_unkab056c;
      O66D(u16, 0x9c8) = 0;
      O66D(u16, 0x9cc) = 0;
    }
  }
}
#undef O66D

extern i32 g_unk00960544;

struct ClearFlagInner {
  char pad0[0xb0];
  u8 low : 2;
  u8 bit2 : 1;
};

struct ClearFlagObj {
  char pad0[0x9bc];
  ClearFlagInner *inner;
  char pad1[0x9db - 0x9c0];
  char id;
};

// FUNCTION: LEGOBATMAN 0x0066d9c0
void ClearInnerFlag4(ClearFlagObj *o) {
  if (g_unk00960544 != -1 && o->id == g_unk00960544) {
    if (o->inner && o->inner->bit2) {
      o->inner->bit2 = 0;
    }
  }
}

// Partial view of a player object; only the fields FUN_0066da00 touches.
struct Unk0066da00Data {
  u32 u0;
  u32 flags; // 0x04
};

struct Unk0066da00Obj {
  u8 pad0[0x54];
  Unk0066da00Data *data; // 0x54
  u8 pad58[0x1fc - 0x58];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x1310 - 0x200];
  u8 flags1310; // 0x1310
};

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00ab3988
extern i32 g_unk00ab3988;

// FUNCTION: LEGOBATMAN 0x0066da00
i32 FUN_0066da00(i16 *id) {
  if (WORLD->area != NULL && (WORLD->area->flags & 0x40) != 0) {
    return 0;
  }
  if (*id == g_unk00960dc4) {
    if (WORLD->teleport_count != 0) {
      for (i32 i = 0; i < g_unk00ab3988; i++) {
        Unk0066da00Obj *o = (Unk0066da00Obj *)Player[i];
        if (o != NULL && (o->flags1fc & 1) != 0 &&
            (o->flags1fc & 0x1000) != 0 && (o->flags1fc & 0x80) != 0 &&
            (o->data->flags & 0x40000) == 0 &&
            FUN_0066cc20((TpFindObj *)o, 0.0f, NULL) != NULL) {
          return 1;
        }
      }
    }
  } else if (WORLD->teleport_count > 0) {
    if ((Player[0] != NULL &&
         (((Unk0066da00Obj *)Player[0])->flags1310 & 0x80) != 0) ||
        (Player[1] != NULL &&
         (((Unk0066da00Obj *)Player[1])->flags1310 & 0x80) != 0)) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0066dad0
i32 Teleport_ActivateRev(GIZMO *gizmo, i32 activate, i32 flags) {
  if (gizmo == NULL)
    return 0;
  TELEPORT *teleport = (TELEPORT *)gizmo->object;
  if (teleport == NULL)
    return 0;
  if ((flags & 1) != 0 && teleport->enabled != activate)
    return 0;
  if (activate != 0)
    teleport->enabled = 0;
  else if (teleport->enabled == 0)
    teleport->enabled = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0066db30
void Teleport_Activate(GIZMO *gizmo, i32 activate) {
  TELEPORT *teleport = (TELEPORT *)gizmo->object;
  if (activate != 0) {
    teleport->active = 0;
    teleport->enabled = 1;
  } else {
    teleport->enabled = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0066db60
i32 Teleport_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  return world != NULL ? world->current_level->max_teleports : 0;
}

// FUNCTION: LEGOBATMAN 0x0066db80
void Teleport_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL && world->teleports != NULL) {
    for (i32 i = 0; i < world->teleport_count; i++)
      AddGizmo(gizmo_sys, type_id, NULL, &world->teleports[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0066dbe0
char *Teleport_GetGizmoName(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return (char *)gizmo->object;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0066dc00
i32 Teleport_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL) {
    TELEPORT *teleport = (TELEPORT *)gizmo->object;
    switch (output_index) {
    case 0:
      if (teleport->active)
        return 1;
      break;
    case 1:
      if (!teleport->active)
        return 1;
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0066dc40
char *Teleport_GetOutputName(GIZMO *gizmo, i32 output_index) {
  if ((u32)output_index <= 1)
    return Teleport_OutputNames[output_index];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0066dc60
i32 Teleport_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x0066dc70
void Teleport_SetVisibility(GIZMO *gizmo, i32 visible) {
  ((TELEPORT *)gizmo->object)->visible = visible;
}

// FUNCTION: LEGOBATMAN 0x0066dc90
i32 Teleport_GetVisibility(GIZMO *gizmo) {
  if (gizmo != NULL && ((TELEPORT *)gizmo->object)->visible)
    return 1;
  return 0;
}

void Teleports_Draw(void *world, void *unused, f32 dt);
void Teleports_Reset(void *world, void *unused, void *progress);
i32 Teleports_Load(void *world, void *unused);

// FUNCTION: LEGOBATMAN 0x0066dcb0
ADDGIZMOTYPE *Teleport_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2618
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "Teleport";
  addtype.prefix = Teleport_Prefix;
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = Teleport_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Teleport_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = Teleports_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Teleport_GetGizmoName;
  addtype.fns.get_output_fn = Teleport_GetOutput;
  addtype.fns.get_output_name_fn = Teleport_GetOutputName;
  addtype.fns.get_num_outputs_fn = Teleport_GetNumOutputs;
  addtype.fns.activate_fn = Teleport_Activate;
  addtype.fns.activate_rev_fn = Teleport_ActivateRev;
  addtype.fns.set_visibility_fn = Teleport_SetVisibility;
  addtype.fns.get_visibility_fn = Teleport_GetVisibility;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Teleports_AllocateProgressData;
  addtype.fns.clear_progress_fn = Teleports_ClearProgress;
  addtype.fns.store_progress_fn = Teleports_StoreProgress;
  addtype.fns.reset_fn = Teleports_Reset;
  addtype.fns.reserve_buffer_space_fn = Teleports_ReserveBufferSpace;
  addtype.fns.load_fn = Teleports_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  teleport_gizmotype_id = type_id;
  return &addtype;
}
