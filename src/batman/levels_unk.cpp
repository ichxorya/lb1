// batman/, per-level files unknown: small level Init/Reset functions.

#include "../gameapi/area_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct TRENCHRUN_s {
  GameObject_s *objects[3];
  NUVEC position;
  u8 reserved_0x18[8];
};

// GLOBAL: LEGOBATMAN 0x009ceacc
TRENCHRUN_s trenchrun;

// GLOBAL: LEGOBATMAN 0x009cecf4
extern NuDynamicLight *g_unk_009cecf4;

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value;
};
extern GIZAIMESSAGE_s *g_unk009ca264;
struct Unk00503f10View {
  char pad0[0x28];
  f32 value;
};

struct Unk503870Entry {
  u8 flag;
  u8 pad[7];
};
extern Unk503870Entry g_unk009ce874[];
extern i32 g_unk009ce9ec;
extern i32 g_unk009cea00;
extern u16 g_unk0093644c;
void FUN_004e07b0(u16 *a, NUVEC *b, f32 *c, i32 n, i32 d, i32 e);

extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern Unk00503f10View *g_unk009ca268;
extern nuhspecial_s g_unk009ce908;
extern nuhspecial_s g_unk009ce8f8;
extern nuhspecial_s g_unk009ce9e0;
extern nuhspecial_s g_unk009ce914;
extern numtx_s g_unk009ce9a0;
extern numtx_s g_unk009ce920;
extern nuvec_s g_unk009ce978;
extern GIZAIMESSAGE_s *g_unk009ce8c0;
extern GIZAIMESSAGE_s *g_unk009ce984;
extern f32 g_unk009ce904;
extern f32 g_unk009ce8dc;
extern f32 g_unk009ce8d8;
extern f32 g_unk009ce8d4;
extern i32 g_unk009ce8f0;
extern i32 g_unk009ce8f4;
extern i32 g_unk009ce8ec;
extern u32 g_unk009ce870[];
extern GameObject_s *g_unk009ce7a0;
// GLOBAL: LEGOBATMAN 0x009ce990
static i32 g_unk009ce990;
extern void *g_unk009ce988;
// GLOBAL: LEGOBATMAN 0x009ce98c
static GameObject_s *g_unk009ce98c;
extern i16 g_unk009364a0;
extern u16 g_unk009364fc;
i32 NuSpecialExistsFn(nuhspecial_s *special);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
extern "C" void NuMtxSetIdentity(numtx_s *m);
extern "C" void NuMtxGetTranslation(numtx_s *m, nuvec_s *t);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only);

// FUNCTION: LEGOBATMAN 0x00502e70
void Unk_00502e70(void) {}

struct GameObject_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" i32 FindPlatInst(i32 instance);
extern char *g_unk507d70_boss;
extern char *g_unk009c9fd4;
// GLOBAL: LEGOBATMAN 0x009c9fd8
extern GameObject_s *g_unk009c9fd8;
extern GIZMOBLOWUP_s *g_unk009ca23c;
// GLOBAL: LEGOBATMAN 0x009ca26c
extern GIZAIMESSAGE_s *g_unk009ca26c;
// GLOBAL: LEGOBATMAN 0x009ca270
extern GIZAIMESSAGE_s *g_unk009ca270;
// GLOBAL: LEGOBATMAN 0x009ca274
extern GIZAIMESSAGE_s *g_unk009ca274;
// GLOBAL: LEGOBATMAN 0x009ce7b8
extern nuhspecial_s g_unk009ce7b8;
// GLOBAL: LEGOBATMAN 0x009ce7c4
extern nuhspecial_s g_unk009ce7c4;
// GLOBAL: LEGOBATMAN 0x009ce7d0
extern i32 g_unk009ce7d0;
// GLOBAL: LEGOBATMAN 0x009ce7d4
extern i32 g_unk009ce7d4;
// GLOBAL: LEGOBATMAN 0x009ce7d8
extern i32 g_unk009ce7d8;
// GLOBAL: LEGOBATMAN 0x009ce7dc
extern i32 g_unk009ce7dc;

struct BoltSlotFind;
BoltSlotFind *Bolt_Find(i32 type, nuvec_s *pos, void *owner);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
float SeekLinearF(float current, float target, float step);
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" void FUN_004015eb(WORLDINFO_s *w, char *op, nuvec_s *a, nuvec_s *b,
                             f32 f);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
struct Unk4b5ed0Obj;
struct Unk4b5ed0Vec;
void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, Unk4b5ed0Vec *out);
void FUN_006921e0(numtx_s *m, i32 *a);
extern f32 FRAMETIME;

struct Unk004fdce0Bolt {
  u8 pad0[0x100];
  i16 platform; // 0x100
};
struct Unk502e80Slot {
  nuvec_s pos;
  u8 pad[0x40 - 12];
};
struct Unk502e80Data {
  u8 pad0[0x1f0];
  i8 slot; // 0x1f0
};
struct Unk502e80Mid {
  u8 pad0[0x24];
  Unk502e80Data *data;
};

extern Unk004fdce0Bolt *g_unk009ce7b0;
extern nuvec_s *g_unk009ce7ec;
// GLOBAL: LEGOBATMAN 0x009ce7f0
extern nuvec_s g_unk009ce7f0;
// GLOBAL: LEGOBATMAN 0x009ce808
extern nuvec_s g_unk009ce808;
extern f32 g_unk009ce814[];
// GLOBAL: LEGOBATMAN 0x009ce854
extern f32 g_unk009ce854;
// GLOBAL: LEGOBATMAN 0x00aa0560
extern u16 temp_xrot;
// GLOBAL: LEGOBATMAN 0x00ab0568
extern u16 temp_yrot;

// Stand-in for 0x00502690 (lives in unk_005026c0.cpp): gives
// FortBloxHero_C_Update its register convention.
static __declspec(noinline) void FUN_00502690(numtx_s *m, i32 x, i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
}

// FUNCTION: LEGOBATMAN 0x00502e80
void FortBloxHero_C_Update(WORLDINFO_s *world) {
  if (g_unk009ca264 != 0 && g_unk009ca264->value == 1.0f) {
    g_unk009ce7b0 = (Unk004fdce0Bolt *)Bolt_Find(-1, 0, g_unk507d70_boss);
    if (g_unk009ce7b0 != 0 && g_unk009ce7b0->platform != 0 &&
        (g_unk009ce7d0 != 0 || g_unk009ce7d8 != 0) &&
        (g_unk009ce7b0->platform == g_unk009ce7d0 ||
         g_unk009ce7b0->platform == g_unk009ce7d8)) {
      g_unk009ca264->value = 2.0f;
      g_unk009ce7ec = NuSpecialGetDrawPos(&g_unk009ce7b8);
      NuSpecialGetRadius(&g_unk009ce7b8, &g_unk009ce808, &g_unk009ce854);
      NuVecSub(&g_unk009ce7f0, (nuvec_s *)((u8 *)g_unk009ca23c + 0x58),
               g_unk009ce7ec);
      NuVecNorm(&g_unk009ce7f0, &g_unk009ce7f0);
      NuVecScale(&g_unk009ce7f0, &g_unk009ce7f0, g_unk009ce854);
      FindAnglesXY(&g_unk009ce7f0, 0, 0);
      FUN_00502690((numtx_s *)g_unk009ce814, temp_xrot, temp_yrot);
    }
  }
  if (g_unk009ca268 != 0 && g_unk009ca268->value == 1.0f) {
    g_unk009ce7b0 = (Unk004fdce0Bolt *)Bolt_Find(-1, 0, g_unk507d70_boss);
    if (g_unk009ce7b0 != 0 && g_unk009ce7b0->platform != 0 &&
        g_unk009ce7d4 != 0 && g_unk009ce7b0->platform == g_unk009ce7d4) {
      g_unk009ca268->value = 2.0f;
      g_unk009ce7ec = NuSpecialGetDrawPos(&g_unk009ce7c4);
      NuSpecialGetRadius(&g_unk009ce7b8, &g_unk009ce808, &g_unk009ce854);
      NuVecSub(&g_unk009ce7f0, (nuvec_s *)((u8 *)(&g_unk009ca23c)[1] + 0x58),
               g_unk009ce7ec);
      NuVecNorm(&g_unk009ce7f0, &g_unk009ce7f0);
      NuVecScale(&g_unk009ce7f0, &g_unk009ce7f0, g_unk009ce854);
      FindAnglesXY(&g_unk009ce7f0, 0, 0);
      FUN_00502690((numtx_s *)g_unk009ce814, temp_xrot, temp_yrot);
    }
  }
  if (g_unk009c9fd4 == 0) {
    g_unk009c9fd4 =
        (char *)GetNamedGameObject(world->aiSys2bf8, (char *)"TheRiddler");
  }
  if (g_unk009ca270 != 0 && g_unk009ca270->value == 0.0f &&
      g_unk009ca274 != 0 && g_unk009ca274->value == 0.0f) {
    g_unk009ce7dc = 0;
  } else {
    g_unk009ce7dc = 1;
  }
  if (g_unk009c9fd4 != 0 && g_unk009ca270 != 0 && g_unk009ca274 != 0) {
    if (g_unk009ca270->value == 1.0f || g_unk009ca274->value == 1.0f) {
      *(f32 *)(g_unk009c9fd4 + 0x11d4) = SeekLinearF(
          *(f32 *)(g_unk009c9fd4 + 0x11d4), 1.0f, (f32)(FRAMETIME * 5.0));
      if (g_unk009ce7dc != 0) {
        *(u16 *)(g_unk009c9fd4 + 0x1644) += FRAMETIME * 196608.0;
        f32 dist = NuVecDist(&((GameObject_s *)g_unk009c9fd4)->v80,
                             &g_unk009c9fd8->v80, 0);
        nuvec_s from;
        nuvec_s to;
        i8 s = (*(Unk502e80Mid **)(g_unk009c9fd4 + 0x54))->data->slot;
        if (s != -1) {
          from = ((Unk502e80Slot *)(g_unk009c9fd4 + 0xbc8))[s].pos;
        }
        GetUnk4b5ed0Pos((Unk4b5ed0Obj *)g_unk009c9fd8, (Unk4b5ed0Vec *)&to);
        FUN_004015eb(world, g_unk009c9fd4, &from, &to, dist);
      } else {
        *(u16 *)(g_unk009c9fd4 + 0x1644) += FRAMETIME * 65536.0;
      }
    } else {
      *(f32 *)(g_unk009c9fd4 + 0x11d4) = SeekLinearF(
          *(f32 *)(g_unk507d70_boss + 0x11d4), 0.0f, (f32)(FRAMETIME * 5.0));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00503420
void FortBloxHero_C_Reset(WORLDINFO_s *world) {
  NuSpecialFind(g_unk00960894->scn140, &g_unk009ce7b8, "Mirror1base", 0);
  g_unk009ce7d0 = FindPlatInst(NuSpecialGetInstanceix(&g_unk009ce7b8));
  NuSpecialFind(g_unk00960894->scn140, &g_unk009ce7b8, "Mirror", 0);
  g_unk009ce7d8 = FindPlatInst(NuSpecialGetInstanceix(&g_unk009ce7b8));
  g_unk009ce7dc = 0;
  NuSpecialFind(g_unk00960894->scn140, &g_unk009ce7c4, "Mirror1", 0);
  g_unk009ce7d4 = FindPlatInst(NuSpecialGetInstanceix(&g_unk009ce7c4));
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "FiringAtMirror1", 0);
  g_unk009ca268 = (Unk00503f10View *)CheckGizAIMessage(gizaimessagesys,
                                                       "FiringAtMirror2", 0);
  g_unk009ca26c = CheckGizAIMessage(gizaimessagesys, "BossPhase", 0);
  g_unk009ca270 = CheckGizAIMessage(gizaimessagesys, "ShouldBeControlled", 0);
  g_unk009ca274 = CheckGizAIMessage(gizaimessagesys, "MoreControlled", 0);
  g_unk507d70_boss = (char *)GetNamedGameObject(world->aiSys2bf8, "BankLaser1");
  g_unk009c9fd4 = (char *)GetNamedGameObject(world->aiSys2bf8, "BobRiddler");
  g_unk009c9fd8 = GetNamedGameObject(world->aiSys2bf8, "CheeseMonkey");
  g_unk009ca23c = GizmoBlowUp_FindByName(world, "Core1");
  (&g_unk009ca23c)[1] = GizmoBlowUp_FindByName(world, "Core2");
}

// FUNCTION: LEGOBATMAN 0x00503610
static void StreetsChase_Reset(WORLDINFO_s *world) {
  g_unk009ce8c0 = CheckGizAIMessage(gizaimessagesys, "msgOpenRoadblock", 0);
  g_unk009ce984 = CheckGizAIMessage(gizaimessagesys, "Onspotlight", 0);
  NuSpecialFind(world->scn140, &g_unk009ce908, "helicopter", 0);
  NuSpecialFind(world->scn140, &g_unk009ce8f8, "helicopter_spotlight", 0);
  NuSpecialFind(world->scn140, &g_unk009ce9e0, "exit_terr_dummy", 0);
  NuSpecialFind(world->scn140, &g_unk009ce914, "signal", 0);
  if (NuSpecialExistsFn(&g_unk009ce914)) {
    NuSpecialSetVisibility(&g_unk009ce914, 0);
  }
  if (NuSpecialExistsFn(&g_unk009ce908)) {
    g_unk009ce9a0 = *NuSpecialGetDrawMtx(&g_unk009ce908);
  } else {
    NuMtxSetIdentity(&g_unk009ce9a0);
  }
  if (NuSpecialExistsFn(&g_unk009ce8f8)) {
    g_unk009ce920 = *NuSpecialGetDrawMtx(&g_unk009ce8f8);
  } else {
    NuMtxSetIdentity(&g_unk009ce920);
  }
  NuMtxGetTranslation(&g_unk009ce9a0, &g_unk009ce978);
  g_unk009ce904 = 0.0f;
  g_unk009ce8dc = 0.0f;
  g_unk009ce8d8 = 0.0f;
  g_unk009ce8d4 = 0.0f;
  g_unk009ce8f0 = 0;
  g_unk009ce9ec = 0;
  g_unk009ce8f4 = 0;
  memset(g_unk009ce870, 0, 0x50);
  g_unk009ce8ec = -1;
  GameObject_s *o = Obj;
  for (i32 i = 0; i < 0x40; i++, o++) {
    if (o != NULL && (o->flags1fc & 1) && (o->flags1fc & 0x1000)) {
      if (*(u16 *)((char *)o + 0x15b0) == g_unk009364fc) {
        o->flags140c |= 0x400000;
        g_unk009ce7a0 = o;
      }
      if (NuStrICmp(*(char **)((char *)o->p54 + 8), "policeTruckCab") == 0) {
        *(u32 *)((char *)o + 0x1580) &= ~0x10u;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00503870
void FUN_00503870(void) {
  f32 a[10];
  u16 b[10];
  u8 c[12];
  i32 i;

  if (g_unk009ce9ec != 0) {
    g_unk009cea00 = 0;
    for (i = 0; i < g_unk009ce9ec; i++) {
      b[i] = g_unk0093644c;
      a[i] = 1.0f;
      if (g_unk009ce874[i].flag == 0) {
        g_unk009cea00++;
      }
    }
    FUN_004e07b0(b, (NUVEC *)c, a, g_unk009cea00, 0, 0);
  }
}
struct FactoryObsInfo {
  char pad0[0xa];
  u8 flag;
};
struct FactoryObs {
  char pad0[0x34];
  FactoryObsInfo *info;
  char pad38[0xc8 - 0x38];
  u32 flags;
};
FactoryObs *GizObstacle_FindByName(GIZOBSTACLESYS_s *sys, char *name);
void *AIAntinodeCreateSingleFrame(NUVEC *position, f32 radius);
// GLOBAL: LEGOBATMAN 0x009ca128
FactoryObs *g_fa0;
// GLOBAL: LEGOBATMAN 0x009ca12c
FactoryObs *g_fa1;
// GLOBAL: LEGOBATMAN 0x009ca130
static FactoryObs *g_fa2;
// GLOBAL: LEGOBATMAN 0x009ca134
static FactoryObs *g_fa3;

// FUNCTION: LEGOBATMAN 0x00503940
void Unk_00503940(WORLDINFO_s *world) {
  g_unk009ce990 = 0;
  StreetsChase_Reset(world);
}

// FUNCTION: LEGOBATMAN 0x00503970
void StreetsChase_C_Reset(WORLDINFO_s *world) {
  g_unk009ce990 = 2;
  g_fa0 = GizObstacle_FindByName(world->giz_obstacle_sys, "HARLQUIN_PAD");
  g_fa1 = GizObstacle_FindByName(world->giz_obstacle_sys, "JOKER_PAD");
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "isitHarley", 0);
  g_unk009ca268 =
      (Unk00503f10View *)CheckGizAIMessage(gizaimessagesys, "isitJoker", 0);
  if (g_fa0 != 0) {
    g_fa0->flags |= 0x4000;
  }
  if (g_fa1 != 0) {
    g_fa1->flags |= 0x4000;
  }
  StreetsChase_Reset(world);
}

// FUNCTION: LEGOBATMAN 0x00503a40
void StreetsChase_D_Reset(WORLDINFO_s *world) {
  g_unk009ce988 = AIPathFindLocator(world->aiSys2bf8, "Boss");
  g_unk009ce98c = FindGameObject(g_unk009364a0, 1, 0, 0, 0);
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "DeactivateHits", 0);
  g_unk009ce990 = 3;
  StreetsChase_Reset(world);
}

extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void _AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position, i32 a,
                                        nuvec_s *velocity, i32 count, f32 time,
                                        void *matrix, i32 b, i32 c, i32 d);

struct Unk503ad0Mtx {
  f32 m[12];
  nuvec_s t;
  f32 w;
};
struct Unk503ad0Obj {
  char pad0[0xb98];
  Unk503ad0Mtx mtx[1];
};
static inline nuvec_s *Unk503ad0Set(nuvec_s *d, Unk503ad0Obj *o, i32 i) {
  d->x = o->mtx[i].t.x;
  d->y = o->mtx[i].t.y;
  d->z = o->mtx[i].t.z;
  return d;
}

// FUNCTION: LEGOBATMAN 0x00503ac0
void Unk_00503ac0(void) {}

// FUNCTION: LEGOBATMAN 0x00503ad0
void StreetsChase_VanParticles(char *obj, i32 idx) {
  f32 ab[2];
  u16 v = *(u16 *)(obj + 0x15b0);
  if (v == g_unk0093644c) {
    ab[0] = *(f32 *)(obj + 0x22c) * 10.0;
    ab[1] = *(f32 *)(obj + 0x22c) * 20.0;
    if (ab[0] > 20.0f) {
      ab[0] = 20.0f;
    }
  } else if (v == (u16)g_unk009364a0) {
    ab[0] = 10.0f;
    ab[1] = 20.0f;
  } else {
    if (ab[0] > 20.0f) {
      ab[0] = 20.0f;
    }
  }
  if (ab[1] > 60.0) {
    ab[1] = 60.0f;
  }
  numtx_s m;
  nuvec_s pos;
  NuMtxSetRotationX(&m, 0x4000);
  NuMtxRotateY(&m, *(u16 *)(obj + 0x246));
  _AddVariableShotDebrisEffectTimed5(
      *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0xa00),
      Unk503ad0Set(&pos, (Unk503ad0Obj *)obj, idx), 0, (nuvec_s *)(obj + 0x68),
      (i32)ab[0], FRAMETIME, &m, 0, 0x4e20, 0);
  _AddVariableShotDebrisEffectTimed5(
      *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x9ec), &pos,
      0, (nuvec_s *)(obj + 0x68), (i32)ab[1], FRAMETIME, &m, 0, 0x4e20, 0);
}

struct PlayerView_0060cfb0;
extern PlayerView_0060cfb0 *Player[];
extern GIZMOBLOWUP_s *g_unk009ca23c;
extern u16 g_unk00936540;
extern u32 g_unk0095f72c;
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00503ca0
void WayneVillainD_Reset(WORLDINFO_s *wi) {
  g_unk009ca23c = GizmoBlowUp_FindByName(wi, "Electrode1");
  (&g_unk009ca23c)[1] = GizmoBlowUp_FindByName(wi, "Electrode11");
  (&g_unk009ca23c)[2] = GizmoBlowUp_FindByName(wi, "Electrode21");
  (&g_unk009ca23c)[3] = GizmoBlowUp_FindByName(wi, "Electrode31");
  (&g_unk009ca23c)[4] = GizmoBlowUp_FindByName(wi, "Electrode41");
  (&g_unk009ca23c)[5] = GizmoBlowUp_FindByName(wi, "Electrode51");
  (&g_unk009ca23c)[6] = GizmoBlowUp_FindByName(wi, "Electrode61");
  (&g_unk009ca23c)[7] = GizmoBlowUp_FindByName(wi, "Electrode71");
}

// FUNCTION: LEGOBATMAN 0x00503d50
void FUN_00503d50(void) {
  for (char **pp = (char **)Player; (i32)pp < (i32)((char **)Player + 2);
       pp++) {
    if (*pp != NULL && *(u8 *)(*pp + 0x257) == 0 &&
        (*(u32 *)(*pp + 0x1fc) & 0x1000) &&
        *(u16 *)(*pp + 0x15b0) == g_unk00936540 &&
        (*(u32 *)(*(char **)(*pp + 0x112c) + 4) & g_unk0095f72c)) {
      for (i32 i = 0; i < 8; i++) {
        if ((&g_unk009ca23c)[i] != NULL) {
          f32 dist;
          nuvec_s dir;
          nuvec_s d;
          dist = NuVecDist((nuvec_s *)((char *)(&g_unk009ca23c)[i] + 0x58),
                           (nuvec_s *)(*pp + 0x80), &d);
          dir.x = NuSinApprox(*(u16 *)(*pp + 0x5a));
          dir.z = NuSinApprox(*(u16 *)(*pp + 0x5a) + 0x4000);
          dir.y = 0.0f;
          if (dist < *(f32 *)((char *)(&g_unk009ca23c)[i] + 0xb4) + 0.1f &&
              NuVecDot(&dir, &d) > 0.0f) {
            GizmoBlowupBlowup((&g_unk009ca23c)[i], 3, -1, 10, 0, 0);
            break;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00503ee0
void WayneVillainE_Update(WORLDINFO_s *world) {
  if (g_unk009ca264 == 0) {
    g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "Disco_Complete", 0);
  }
}

// FUNCTION: LEGOBATMAN 0x00503f10
i32 WayneVillainE_DiscoOn(void) {
  Unk00503f10View *m = (Unk00503f10View *)g_unk009ca264;
  if (m != NULL && m->value == 1.0f) {
    return 1;
  }
  return 0;
}

struct Unk504740V3 {
  f32 x, y, z;
};
struct Unk504740Obj {
  char pad0[0x3c8];
  u8 idx;
};
struct Unk504740Part {
  char pad0[0x30];
  Unk504740V3 pos;
  char pad3c[0xd4 - 0x3c];
  Unk504740Obj *obj;
};
struct Unk504740Loc {
  char pad0[0x10];
  Unk504740V3 pos;
};
AILOCATOR_s *GetPlantLocator(char *name);
void GameCam_HitJudder(void);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void PlaySfx(char *name, nuvec_s *position);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);

#define FACT_ACT(o) ((o) && ((o)->flags & 1) && ((o)->flags & 2))

// FUNCTION: LEGOBATMAN 0x00503f40
void Factory_A_Update(WORLDINFO_s *world) {
  if (g_fa0 == 0) {
    g_fa0 = GizObstacle_FindByName(world->giz_obstacle_sys, "obstavle8");
  }
  if (g_fa1 == 0) {
    g_fa1 = GizObstacle_FindByName(world->giz_obstacle_sys, "G_Icecream");
  }
  if (g_fa2 == 0) {
    g_fa2 = GizObstacle_FindByName(world->giz_obstacle_sys, "DomeB");
  }
  if (g_fa3 == 0) {
    g_fa3 = GizObstacle_FindByName(world->giz_obstacle_sys, "obstGFloor");
  }
  if ((FACT_ACT(g_fa0) && (g_fa0->info->flag & 1)) ||
      (FACT_ACT(g_fa1) && (g_fa1->info->flag & 1)) ||
      (FACT_ACT(g_fa2) && (g_fa2->info->flag & 1)) ||
      (FACT_ACT(g_fa3) && (g_fa3->info->flag & 1))) {
    NUVEC pos;
    pos.x = -3.28f;
    pos.y = -3.5f;
    pos.z = -0.95f;
    AIAntinodeCreateSingleFrame(&pos, 1.01f);
  }
}

// STUB: LEGOBATMAN 0x00504740
void PartImpact_Seed(Unk504740Part *part) {
  Unk504740Obj *o = part->obj;
  char *base = (char *)WorldInfo_CurrentlyActive()->aiSys2bf8;
  char *e = *(char **)(base + 0x224) + o->idx * 0xa8;
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
  Unk504740V3 *pp = &part->pos;
  PlaySfx("GreenManGrow", (nuvec_s *)pp);
  Unk504740Loc *loc = (Unk504740Loc *)GetPlantLocator(e);
  Unk504740V3 p;
  p.y = pp->y + 0.5;
  p.x = pp->x;
  p.z = pp->z;
  p.y = GameShadow(0, (nuvec_s *)&p, 2.0f, 0);
  if (p.y != 1000000000.0) {
    loc->pos = p;
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)&p);
  }
}

struct Unk504850Spec {
  char pad0[8];
  u8 count;
  char pad9[0x24 - 9];
  char *items;
};
struct Unk504850Giz {
  char pad0[0x10];
  Unk504850Spec *spec;
};
struct Unk504850Msg {
  char pad0[0x28];
  f32 value;
};
struct GIZBUILDIT;
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
struct Unk00503f10View;
extern Unk00503f10View *g_unk009ca268;
extern Unk504850Giz *g_unk009c9fc0;
extern Unk504850Giz *g_unk009c9fc4;
extern Unk504850Giz *g_unk009c9fc8;
void GizBuildit_SetVisibility(GIZBUILDIT *buildit, i32 visible);
#define UNK504850_SHOW(G)                                                      \
  if (((Unk504850Msg *)g_unk009ca268)->value < 2.0f) {                         \
    i32 i;                                                                     \
    for (i = 0; i < (G)->spec->count; i++) {                                   \
      NuSpecialSetVisibility((G)->spec->items + i * 0x28 + 4, 1);              \
    }                                                                          \
  } else {                                                                     \
    GizBuildit_SetVisibility((GIZBUILDIT *)(G), 1);                            \
  }

// FUNCTION: LEGOBATMAN 0x00504850
void PartKill_BlackSeed(void *part, i32 a2) {
  PlaySfx("Inflate_Short", (nuvec_s *)((char *)part + 0x30));
  if (((Unk504850Msg *)g_unk009ca264)->value == 0.0f) {
    UNK504850_SHOW(g_unk009c9fc0)
  } else if (((Unk504850Msg *)g_unk009ca264)->value == 1.0f) {
    UNK504850_SHOW(g_unk009c9fc4)
  } else {
    UNK504850_SHOW(g_unk009c9fc8)
  }
}

// FUNCTION: LEGOBATMAN 0x00504a40
void PartImpact_BlackSeed(Unk504740Part *part) {
  Unk504740Obj *o = part->obj;
  char *e = *(char **)((char *)WorldInfo_CurrentlyActive()->aiSys2bf8 + 0x224) +
            o->idx * 0xa8;
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
  Unk504740V3 *pp = &part->pos;
  PlaySfx("GreenManGrow", (nuvec_s *)pp);
  if (((Unk504850Msg *)g_unk009ca264)->value == 0.0f) {
    UNK504850_SHOW(g_unk009c9fc0)
  } else if (((Unk504850Msg *)g_unk009ca264)->value == 1.0f) {
    UNK504850_SHOW(g_unk009c9fc4)
  } else {
    UNK504850_SHOW(g_unk009c9fc8)
  }
  Unk504740Loc *loc = (Unk504740Loc *)GetPlantLocator(e);
  Unk504740V3 p = *pp;
  p.y += 0.5;
  p.y = GameShadow(0, (nuvec_s *)&p, 2.0f, 0);
  if (p.y != 1000000000.0) {
    loc->pos = p;
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)&p);
  }
}

// FUNCTION: LEGOBATMAN 0x00509140
void Unk_DestroyLight_00509140(void *) {
  if (g_unk_009cecf4 != NULL) {
    NuDynamicLight::destroy(g_unk_009cecf4);
  }
}

struct Unk509160State {
  nuvec_s pos; // 0x00
  char pad0c[0x50 - 0xc];
  f32 f50;
  char pad54[8];
  u16 h60; // 0x5c
  u16 h62; // 0x5e
  char pad60[0x10];
};
// GLOBAL: LEGOBATMAN 0x009cec88
extern Unk509160State g_unk009cec88;
struct Unk509160Light {
  i32 mode;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[0x29];
  f32 f30;
  f32 f34;
  char pad38[0x10];
  NUVEC pos;
};
struct Unk5103a0Obj;
Unk5103a0Obj *FUN_0072afd0(void);
extern Unk509160Light *g_unk009cecf4_light;

// FUNCTION: LEGOBATMAN 0x00509160
void FUN_00509160(void) {
  NUVEC v;
  memset(&g_unk009cec88, 0, 0x70);
  g_unk009cec88.f50 = 10.0f;
  g_unk009cec88.h62 |= 3;
  g_unk009cec88.h60 = 0xc000;
  if (g_unk_009cecf4 != NULL) {
    NuDynamicLight::destroy(g_unk_009cecf4);
  }
  v.x = 0.0f;
  v.y = 0.0f;
  v.z = 2.0f;
  g_unk009cecf4_light = (Unk509160Light *)FUN_0072afd0();
  g_unk009cecf4_light->b5 = 1;
  g_unk009cecf4_light->b6 = 0;
  g_unk009cecf4_light->mode = 1;
  NUVEC *p = &g_unk009cecf4_light->pos;
  *p = v;
  Unk509160Light *l = g_unk009cecf4_light;
  l->f30 = 1.0f;
  l->f34 = 1.5f;
}

struct Fun509410Part {
  char pad0[0x30];
  f32 x, y, z;
  char pad1[0x44];
  f32 f80, f84, f88;
  char pad2[0x74];
  f32 f100, f104;
  char pad3[0x40];
  u32 flags148;
  char pad4[0xca];
  u8 b216;
};
struct __declspec(align(16)) V4_509410 {
  f32 x, y, z, w;
  V4_509410(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {}
};

struct Fun509410Entry {
  char pad0[0x44];
  u8 flags;
  char pad1[0xb];
};
struct Fun509410World {
  char pad0[0x47a0];
  Fun509410Entry *entries;
  u32 count;
};
extern i32 g_unk009cec98;
extern GameObject_s *g_unk009cec9c;
i32 FUN_005e54c0(void *a, void *b, f32 *out, i32 force);
void KillPart(void *part, i32 reason);

struct AILOCATORSET_s;
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);
struct GameObject_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
// GLOBAL: LEGOBATMAN 0x009456d4
extern f32 g_unk009456d4;
// GLOBAL: LEGOBATMAN 0x009cec94
extern f32 g_unk009cec94;
// GLOBAL: LEGOBATMAN 0x009ceca0
extern nuhspecial_s g_unk009ceca0;
// GLOBAL: LEGOBATMAN 0x009cecac
extern nuhspecial_s g_unk009cecac;
// GLOBAL: LEGOBATMAN 0x009cecb8
extern AILOCATORSET_s *g_unk009cecb8;
// GLOBAL: LEGOBATMAN 0x009cecbc
extern AILOCATORSET_s *g_unk009cecbc;
// GLOBAL: LEGOBATMAN 0x009cecc0
extern GIZAIMESSAGE_s *g_unk009cecc0;
// GLOBAL: LEGOBATMAN 0x009cecc4
extern GIZAIMESSAGE_s *g_unk009cecc4;
// GLOBAL: LEGOBATMAN 0x009cecc8
extern GIZAIMESSAGE_s *g_unk009cecc8;
// GLOBAL: LEGOBATMAN 0x009ceccc
extern nuvec_s g_unk009ceccc;
// GLOBAL: LEGOBATMAN 0x009cece8
extern GIZMOBLOWUP_s *g_unk009cece8[3];

// FUNCTION: LEGOBATMAN 0x00509240
void RoofBottoms_A_Reset(WORLDINFO_s *world) {
  g_unk009cec9c = GetNamedGameObject(world->aiSys2bf8, "policeChopper");
  if (g_unk009cec9c != NULL) {
    g_unk009ceccc = g_unk009cec9c->position;
    g_unk009cec9c->hover_height_override = g_unk009456d4;
    g_unk009cec9c->flags1418 |= 0x8000000;
  }
  NuSpecialFind(world->scn140, &g_unk009ceca0, "flare", 0);
  NuSpecialFind(world->scn140, &g_unk009cecac, "policeBomb", 0);
  g_unk009cecb8 = AIPathFindLocatorSet(world->aiSys2bf8, "Chopper");
  g_unk009cecbc = AIPathFindLocatorSet(world->aiSys2bf8, "Flare");
  g_unk009cece8[0] = GizmoBlowUp_FindByName(world, "HelicopterBLOW1");
  g_unk009cece8[1] = GizmoBlowUp_FindByName(world, "HelicopterBLOW2");
  g_unk009cece8[2] = GizmoBlowUp_FindByName(world, "HelicopterBLOW3");
  g_unk009cecc0 = CheckGizAIMessage(gizaimessagesys, "GoToLocator", 0);
  g_unk009cecc4 = CheckGizAIMessage(gizaimessagesys, "DropFlare", 0);
  g_unk009cecc8 = CheckGizAIMessage(gizaimessagesys, "DropBomb", 0);
  g_unk009cec94 = 0.0f;
  g_unk009cec98 = 0;
}

// FUNCTION: LEGOBATMAN 0x005093e0
extern "C" void FUN_005093e0(PART_s *part) {
  part->flags148 &= ~0x10;
  if ((part->flags148 & 2) != 0) {
    part->pos.y = part->radius + part->impact_position.y;
  }
}

// FUNCTION: LEGOBATMAN 0x00509410
void FUN_00509410(Fun509410Part *p) {
  if (p == NULL) {
    return;
  }
  if (p->b216 != 0) {
    NUVEC v = *(NUVEC *)&p->x;
    v.y = v.y + 1.0;
    V4_509410 t(v.x, v.y, v.z, 1.0f);
    f32 *d = (f32 *)((char *)g_unk_009cecf4 + 0x10);
    d[0] = t.x;
    d[1] = t.y;
    d[2] = t.z;
    d[3] = t.w;
  }
  if (g_unk009cec98 == 0) {
    return;
  }
  Fun509410World *w = (Fun509410World *)WorldInfo_CurrentlyActive();
  if (w == NULL) {
    return;
  }
  Fun509410Entry *e = w->entries;
  if (e == NULL) {
    return;
  }
  for (u32 i = 0; i < w->count; i++, e++) {
    if (e->flags & 2) {
      if (FUN_005e54c0(p, e, 0, 1)) {
        if (e->flags & 1) {
          if (p->f100 < p->f104 - 0.4f) {
            p->f80 = 0.0f;
            p->f88 = 0.0f;
            if (p->y < g_unk009cec9c->position.y + 0.2f) {
              p->flags148 &= ~2u;
              p->f84 = 1.0f;
              if (p->b216 == 0) {
                g_unk009cec98 = 2;
              }
            } else {
              p->flags148 &= ~2u;
              p->f84 = 0.1f;
              if (p->b216 == 0) {
                if (p->y > g_unk009cec9c->position.y + 0.2f) {
                  KillPart(p, 0);
                }
              }
            }
          }
        } else {
          p->f84 = -1.5f;
        }
      }
    }
  }
}

struct GameObject_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
struct AIAREA_s;
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
void FUN_005f8b20(int *p);
void SurfaceMaskOn(u32 *surface_mask);
extern u8 g_unk009623b4;
extern char *g_unk507d70_boss;
extern i32 g_unk009ca160[8];
extern i32 g_unk009ca2dc[8];
// GLOBAL: LEGOBATMAN 0x00aca1f4
extern u32 g_unk00aca1f4;

// FUNCTION: LEGOBATMAN 0x00509f60
void RoofTops_B_Reset(WORLDINFO_s *world) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn(&g_unk00aca1f4);
  g_unk507d70_boss =
      (char *)GetNamedGameObject(world->aiSys2bf8, "GyroCopter_1");
  g_unk009ca160[0] = (i32)AISysFindArea(world->aiSys2bf8, "NoFlyZone");
  g_unk009ca2dc[0] = (i32)AIPathFindLocator(world->aiSys2bf8, "hele_pickup");
}

struct Unk00509fe0PathInfo {
  i32 d[7];
};

struct AILOCATOR_s {
  char name[0x10];          // 0x00
  nuvec_s pos;              // 0x10
  u16 angle;                // 0x1c
  u8 pad1e[2];              // 0x1e
  Unk00509fe0PathInfo path; // 0x20
  u8 pad3c[0x44 - 0x3c];
};

struct Unk00509fe0AiSys {
  u8 pad0[0x244];
  struct AIAREA_s *areas; // 0x244
};

struct AIAREA_s {
  u8 pad0[0x38];
  Unk00509fe0AiSys *sys; // 0x38
  u8 pad3c[0x40 - 0x3c];
};

void KillGameObject(GameObject_s *obj, i32 a, i32 b);
void FUN_0043de90(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp);
struct Unk5f8e80View;
i32 SetObjOnSurface(Unk5f8e80View *o, i32 mode);
void InitSurfaceInfo(GameObject_s *game_object);
extern nuvec_s v000;

// FUNCTION: LEGOBATMAN 0x00509fe0
void RoofTops_B_Update(WORLDINFO_s *) {
  GameObject_s *boss = (GameObject_s *)g_unk507d70_boss;
  if (boss != NULL && g_unk009ca160[0] != 0 && g_unk009ca2dc[0] != 0 &&
      (boss->flags1fc & 0x1000) && boss->b257 == 0 &&
      ((1i64 << ((AIAREA_s *)g_unk009ca160[0] -
                 ((AIAREA_s *)g_unk009ca160[0])->sys->areas)) &
       boss->area_mask)) {
    FUN_0043de90(boss, -1, -1, 1, 0.0f, 0, NULL, 0.0f);
    KillGameObject((GameObject_s *)g_unk507d70_boss, 2, 0);
    ((GameObject_s *)g_unk507d70_boss)->position =
        ((AILOCATOR_s *)g_unk009ca2dc[0])->pos;
    *(nuvec_s *)((u8 *)g_unk507d70_boss + 0x3dc) =
        ((GameObject_s *)g_unk507d70_boss)->position;
    ((GameObject_s *)g_unk507d70_boss)->u246 =
        ((AILOCATOR_s *)g_unk009ca2dc[0])->angle;
    ((GameObject_s *)g_unk507d70_boss)->yaw58 =
        ((AILOCATOR_s *)g_unk009ca2dc[0])->angle;
    ((GameObject_s *)g_unk507d70_boss)->facing_angle =
        ((AILOCATOR_s *)g_unk009ca2dc[0])->angle;
    *(Unk00509fe0PathInfo *)((u8 *)g_unk507d70_boss + 0x3e8) =
        ((AILOCATOR_s *)g_unk009ca2dc[0])->path;
    ((GameObject_s *)g_unk507d70_boss)->v98 =
        ((GameObject_s *)g_unk507d70_boss)->position;
    ((GameObject_s *)g_unk507d70_boss)->v80 =
        ((GameObject_s *)g_unk507d70_boss)->v98;
    ((GameObject_s *)g_unk507d70_boss)->v8c =
        ((GameObject_s *)g_unk507d70_boss)->v80;
    ((GameObject_s *)g_unk507d70_boss)->respawn_position =
        ((GameObject_s *)g_unk507d70_boss)->position;
    ((GameObject_s *)g_unk507d70_boss)->last_safe_position =
        ((GameObject_s *)g_unk507d70_boss)->respawn_position;
    *(nuvec_s *)((u8 *)g_unk507d70_boss + 0x1608) =
        ((GameObject_s *)g_unk507d70_boss)->last_safe_position;
    ((GameObject_s *)g_unk507d70_boss)->velocity = v000;
    InitSurfaceInfo((GameObject_s *)g_unk507d70_boss);
    SetObjOnSurface((Unk5f8e80View *)g_unk507d70_boss, 0);
    ((GameObject_s *)g_unk507d70_boss)->area_mask = 0;
  }
}

// from saga legoapi/world/levels/episodeIV.cpp
// FUNCTION: LEGOBATMAN 0x0050a340
void DeathStarBattleDReset(WORLDINFO_s *) {
  memset(&trenchrun, 0, sizeof(trenchrun));
}

struct GameObject_s;
struct GIZMOBLOWUP_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
// GLOBAL: LEGOBATMAN 0x009cead8
extern GameObject_s *g_unk009cead8;
// GLOBAL: LEGOBATMAN 0x009ceadc
extern GIZMOBLOWUP_s *g_unk009ceadc;
extern nuhspecial_s g_unk009ceae0;

// FUNCTION: LEGOBATMAN 0x0050a380
void RoofBottoms_B_Reset(WORLDINFO_s *world) {
  g_unk009cead8 = GetNamedGameObject(world->aiSys2bf8, "rcCopter_gre_1");
  g_unk009ceadc = GizmoBlowUp_FindByName(world, "SilverSAFE11");
  NuSpecialFind(world->scn140, &g_unk009ceae0, "heli_bomb", 0);
}

extern void *g_unk00acb71c;
extern u8 g_unk009f7808[4];

struct Unk50b530Part {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc[2];
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void (*impact_fn)(PART_s *);
  void (*collide)(PART_s *);
  void (*kill_fn)(PART_s *);
  u32 pad48[2];
  u32 pad50;
  u32 pad54;
  u32 f58;
  u32 f5c;
  u32 pad60[(0x9c - 0x60) / 4];
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8;
  u32 fbc;
  u32 padc0[2];
  u32 fc8;
  u32 padcc[(0xd4 - 0xcc) / 4];
  u8 flicker;
  u8 padd5;
  u16 padd6;
};
struct Unk50a3e0Part {
  u8 pad0[0x148];
  u32 flags148;
  u8 pad14c[0x210 - 0x14c];
  i32 f210;
  u8 pad214[2];
  u8 b216;
  u8 pad217[0x228 - 0x217];
  i32 f228;
  f32 f22c;
};
struct Unk50a3e0Dims {
  u8 pad0[0x219];
  i8 locator;
};
extern "C" void g_unk00401032(PART_s *part);
extern "C" void g_unk00402720(PART_s *part);
extern nuhspecial_s g_unk009ceae0;
extern f32 g_unk00851120;
extern f32 g_unk00852224;
extern f32 g_unk0085e650;
extern Unk50b530Part Default_ADDPART;
extern f32 FRAMETIME;
extern const f64 g_unk008513c0;
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
PART_s *AddPart(Unk50b530Part *part);
i32 ObjHitObj_Flags(GameObject_s *obj);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 arg);
void FUN_005f8a00(PART_s *part);
void FUN_005f8a10(PART_s *part);
void FUN_005f7bb0(PART_s *part);

extern nuhspecial_s g_unk009ceca0;
extern nuhspecial_s g_unk009cecac;
extern f32 g_unk008510f4;
extern const f64 g_unk00851568;
extern f32 g_unk0085e660;
extern WORLDINFO_s *WORLD;
struct Unk00492cb0 {
  void SetPos(const f32 *v);
};
extern f32 g_unk00851400;
extern "C" void FUN_005093e0(PART_s *part);
static void FUN_00509620(PART_s *part);
extern "C" i32 FUN_005f7d00(PART_s *part);

void FUN_004fa2b0(u8 *obj, i32 arg);
void PlayerTakeHit(GameObject_s *obj, GameObject_s *att);
void SetFlicker(GameObject_s *object, float duration);
// GLOBAL: LEGOBATMAN 0x008510bc
extern f32 g_unk008510bc;

// FUNCTION: LEGOBATMAN 0x00509620
static void FUN_00509620(PART_s *part) {
  if (part->force_player_mask == 0) {
    FUN_004fa2b0((u8 *)part, 0);
    if (g_unk009cec98 == 2) {
      PlayerTakeHit(g_unk009cec9c, 0);
      SetFlicker(g_unk009cec9c, g_unk008510bc);
      if (g_unk009cec9c->current_hp != 0) {
        g_unk009cec9c->current_hp--;
      }
    }
  } else if (g_unk_009cecf4 != NULL) {
    *((u8 *)g_unk_009cecf4 + 4) = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005096b0
void FUN_005096b0(i32 a, GameObject_s *obj, nuvec_s *pos) {
  if (obj != 0 && pos != 0) {
    nuhspecial_s *sp = &g_unk009ceca0;
    if (a != 0) {
      sp = &g_unk009cecac;
    }
    if (NuSpecialExistsFn(sp) != 0) {
      Unk50b530Part part = Default_ADDPART;
      numtx_s mtx;
      nuvec_s vec;
      nuvec_s centre;
      i32 loc = ((Unk50a3e0Dims *)obj->p54->p24)->locator;
      if (loc != -1 && obj->p50->locator_present[loc] != 0) {
        mtx = *(numtx_s *)&obj->locator_mtx[loc];
        NuVecNorm((nuvec_s *)&mtx.m00, (nuvec_s *)&mtx.m00);
        NuVecNorm((nuvec_s *)&mtx.m10, (nuvec_s *)&mtx.m10);
        NuVecNorm((nuvec_s *)&mtx.m20, (nuvec_s *)&mtx.m20);
      } else {
        NuMtxSetTranslation(&mtx, &obj->v80);
      }
      NuVecSub(&vec, pos, (nuvec_s *)&mtx.m30);
      NuVecScale(&vec, &vec, a == 0 ? 1.0f : g_unk008510f4);
      part.matrix = &mtx;
      part.velocity = &vec;
      NuSpecialGetRadius(sp, &centre, &part.start_radius);
      part.end_radius = part.start_radius;
      part.gravity = 0.0f;
      part.special = sp;
      part.padc[0] = (u32)obj;
      part.padc[1] = 0;
      part.flicker = 1;
      part.pad48[1] = (u32)FUN_00509410;
      part.pad50 = (u32)FUN_005093e0;
      part.kill_fn = FUN_00509620;
      if (a == 0) {
        part.start_radius = part.start_radius * g_unk00851568;
        part.flags = 0x10120310;
        part.f5c =
            *(u32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x910);
        part.f58 = (u32)FUN_005f7d00;
        part.fc8 = 0xaab;
        part.fbc = 0x8000;
      } else {
        part.start_radius = part.start_radius * g_unk008513c0;
        part.flags = 0x18800393;
        part.impact_fn = g_unk00401032;
      }
      part.fade_time = a == 0 ? g_unk0085e660 : g_unk00851400;
      part.time_step = FRAMETIME;
      part.collide = FUN_005f8a00;
      Unk50a3e0Part *p = (Unk50a3e0Part *)AddPart(&part);
      if (p != 0) {
        i32 hit = ObjHitObj_Flags(obj);
        p->f22c = g_unk00852224;
        p->flags148 &= 0xfffdffff;
        p->f228 = hit;
        u32 *fl = &p->flags148;
        u32 f = *fl;
        *(i8 *)&p->b216 = (a != 1) ? -1 : 0;
        *fl = f & ~0x18000;
        p->f210 = -1;
      }
      GameAudio_PlaySfx(0x91, (nuvec_s *)((u8 *)obj->techno + 0x10),
                        GameAudio_GetPlrSfxBits(obj), 0);
      NewBuzzFrames(obj->p112c->pad0, 2, 0);
      if (a == 0) {
        if (g_unk_009cecf4 != NULL) {
          ((Unk00492cb0 *)g_unk_009cecf4)->SetPos((const f32 *)pos);
          *((u8 *)g_unk_009cecf4 + 4) = 1;
        }
      }
    }
  }
}

struct AILOCATORSET_s {
  char name[0x10];
  i8 locator_count;
  u8 pad11[3];
  u8 *locator_entries;
};
struct GIZMOBLOWUP_s {
  u8 pad0[0xa0];
  u32 flags;
};
i32 qrand(void);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x009456d8
extern f32 g_unk009456d8;
// GLOBAL: LEGOBATMAN 0x009cecdc
extern f32 g_unk009cecdc;
// GLOBAL: LEGOBATMAN 0x009cece0
extern f32 g_unk009cece0;

// STUB: LEGOBATMAN 0x00509a70
void RoofBottoms_A_Update(WORLDINFO_s *world) {
  if (g_unk009cec9c != NULL && g_unk009cecbc != NULL) {
    i32 i;
    for (i = 0; i < 3; i++) {
      if (g_unk009cece8[i] != NULL) {
        g_unk009cece8[i]->flags &= ~0x800000;
      }
    }
    if (g_unk009cecc0 != NULL && g_unk009cecc0->value > 0.0f) {
      if (g_unk009cecc0->value == 1.0f) {
        g_unk009cec94 += FRAMETIME * 0.25;
        if (g_unk009cec94 > 1.0f) {
          g_unk009cec94 = 1.0f;
        }
        g_unk009cec9c->hover_height_override =
            g_unk009456d4 - (g_unk009456d4 - 0.1f) * g_unk009cec94;
      } else if (g_unk009cecc0->value == 2.0f) {
        *(nuvec_s **)((u8 *)g_unk009cec9c + 0x15fc) = &g_unk009ceccc;
        AILOCATOR_s *loc = *(AILOCATOR_s **)((u8 *)g_unk009cec9c->p4 + 0xa8);
        if (loc != NULL) {
          g_unk009ceccc = loc->pos;
        }
        g_unk009cecdc = 3.0f;
        g_unk009cece0 = 3.0f;
        g_unk009cec9c->hover_height_override = 0.1f;
      } else {
        *(nuvec_s **)((u8 *)g_unk009cec9c + 0x15fc) = &g_unk009ceccc;
        AILOCATOR_s *loc = *(AILOCATOR_s **)((u8 *)g_unk009cec9c->p4 + 0xa8);
        if (loc != NULL) {
          g_unk009ceccc = loc->pos;
        }
        g_unk009cecdc = 1.0f;
        g_unk009cece0 = 3.0f;
        g_unk009cec9c->hover_height_override = 0.0f;
        if ((g_unk009cec9c->flags1fc & 0x1000) == 0) {
          g_unk009cecc0->value = 0.0f;
          for (i = 0; i < 3; i++) {
            if (g_unk009cece8[i] != NULL) {
              g_unk009cece8[i]->flags |= 0x800000;
              GizmoBlowupBlowup(g_unk009cece8[i], 1, -1, -1, 0, 1);
            }
          }
        }
      }
    }
    if (g_unk009cecc4 != NULL && g_unk009cecc4->value == 1.0f) {
      AILOCATOR_s *cur = *(AILOCATOR_s **)((u8 *)g_unk009cec9c->p4 + 0xa8);
      u32 j;
      for (j = 0; j < g_unk009cecb8->locator_count; j++) {
        if (&(*(AILOCATOR_s **)((u8 *)world->aiSys2bf8 +
                                0x234))[g_unk009cecb8->locator_entries[j]] ==
            cur) {
          break;
        }
      }
      if (j < 4) {
        g_unk009cec98 = 1;
        g_unk009cec88.pos =
            (*(AILOCATOR_s **)((u8 *)world->aiSys2bf8 +
                               0x234))[g_unk009cecbc->locator_entries[j]]
                .pos;
      } else {
        g_unk009cec98 = 0;
        i32 n = qrand() % 2;
        if ((((GameObject_s *)Player[n])->b1fc & 0x80) == 0) {
          n ^= 1;
        }
        g_unk009cec88.pos = ((GameObject_s *)Player[n])->position;
        for (j = 0; j < 4; j++) {
          if (NuVecDistSqr(
                  &g_unk009cec88.pos,
                  &(*(AILOCATOR_s **)((u8 *)world->aiSys2bf8 +
                                      0x234))[g_unk009cecbc->locator_entries[j]]
                       .pos,
                  NULL) < g_unk009456d8) {
            g_unk009cec88.pos = g_unk009cec9c->position;
            g_unk009cec88.pos.y -= 1.0;
            break;
          }
        }
      }
      FUN_005096b0(0, g_unk009cec9c, &g_unk009cec88.pos);
      g_unk009cecc4->value = 0.0f;
    }
    if (g_unk009cecc8 != NULL && g_unk009cecc8->value == 1.0f) {
      FUN_005096b0(1, g_unk009cec9c, &g_unk009cec88.pos);
      g_unk009cecc8->value = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050a3e0
void FUN_0050a3e0(GameObject_s *obj, nuvec_s *pos) {
  if (obj != 0 && pos != 0 && NuSpecialExistsFn(&g_unk009ceae0) != 0) {
    Unk50b530Part part = Default_ADDPART;
    numtx_s mtx;
    nuvec_s vec;
    nuvec_s centre;
    i32 loc = ((Unk50a3e0Dims *)obj->p54->p24)->locator;
    if (loc != -1 && obj->p50->locator_present[loc] != 0) {
      mtx = *(numtx_s *)&obj->locator_mtx[loc];
      NuVecNorm((nuvec_s *)&mtx.m00, (nuvec_s *)&mtx.m00);
      NuVecNorm((nuvec_s *)&mtx.m10, (nuvec_s *)&mtx.m10);
      NuVecNorm((nuvec_s *)&mtx.m20, (nuvec_s *)&mtx.m20);
    } else {
      NuMtxSetTranslation(&mtx, &obj->v80);
    }
    NuVecSub(&vec, pos, (nuvec_s *)&mtx.m30);
    NuVecScale(&vec, &vec, g_unk00851120);
    part.matrix = &mtx;
    part.velocity = &vec;
    NuSpecialGetRadius(&g_unk009ceae0, &centre, &part.start_radius);
    part.end_radius = part.start_radius;
    part.gravity = 0.0f;
    part.special = &g_unk009ceae0;
    part.padc[0] = (u32)obj;
    part.start_radius = part.start_radius * g_unk008513c0;
    part.padc[1] = 0;
    part.flicker = 1;
    part.flags = 0x18800393;
    part.pad48[1] = 0;
    part.pad50 = 0;
    part.time_step = FRAMETIME;
    part.impact_fn = g_unk00401032;
    part.kill_fn = g_unk00402720;
    part.fade_time = g_unk0085e650;
    part.collide = FUN_005f8a10;
    Unk50a3e0Part *p = (Unk50a3e0Part *)AddPart(&part);
    if (p != 0) {
      i32 hit = ObjHitObj_Flags(obj);
      p->f22c = g_unk00852224;
      p->flags148 &= 0xfffc7fff;
      p->f228 = hit;
      p->b216 = 0;
      p->f210 = -1;
    }
    GameAudio_PlaySfx(0x91, (nuvec_s *)((u8 *)obj->techno + 0x10),
                      GameAudio_GetPlrSfxBits(obj), 0);
    NewBuzzFrames(obj->p112c->pad0, 2, 0);
  }
}

extern u32 g_unk0095f730;

// STUB: LEGOBATMAN 0x0050a6a0
void FUN_0050a6a0(void) {
  if (g_unk009cead8 != NULL) {
    i32 fell = 0;
    if (g_unk009cead8->position.x < -4.2f) {
      g_unk009cead8->position.x = -4.2f;
      *(nuvec_s *)((u8 *)g_unk009cead8 + 0x1608) = g_unk009cead8->position;
      g_unk009cead8->v8c = *(nuvec_s *)((u8 *)g_unk009cead8 + 0x1608);
      g_unk009cead8->facing_angle = 0x4000;
      NuVecZeroInline(&g_unk009cead8->velocity.x);
      fell = 1;
    }
    for (i32 i = 0; i < 2; i++) {
      GameObject_s *p = (GameObject_s *)Player[i];
      if (p != NULL && p->b9db == 0x51 && p->techno != NULL &&
          *(GameObject_s **)((u8 *)p->techno + 0xb8) == g_unk009cead8) {
        if (fell) {
          *(i32 *)((u8 *)p->techno + 0x70) = 0;
          ((GameObject_s *)Player[i])->b9db = -1;
          return;
        }
        if (*(u32 *)((u8 *)p->p112c + 8) & g_unk0095f730) {
          nuvec_s vec;
          vec.y = GameShadow(g_unk009cead8, &g_unk009cead8->position, 1.0f, -1);
          if (g_unk009cead8->position.y > vec.y + (f64)0.2f) {
            vec.x = g_unk009cead8->position.x;
            vec.z = g_unk009cead8->position.z;
            FUN_0050a3e0(g_unk009cead8, &vec);
          }
        }
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009cec7c
static u8 g_unk009cec7c;
extern i32 spinner_gizmotype_id;
extern GIZMO_s *g_unk009ca180;

// FUNCTION: LEGOBATMAN 0x0050a880
void Spinner2_Init(WORLDINFO_s *wi) {
  g_unk009ca180 =
      GizmoFindByName(wi->gizmoSys2b0c, spinner_gizmotype_id, "spinner2");
  g_unk009cec7c = 1;
}

struct GAMEANIMSET_s;
typedef struct GAMEANIMSET_s GAMEANIMSET;
void GameAnimSet_JumpToAnimPos(GAMEANIMSET *set, f32 position);
f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET *set);
extern f32 g_unk008510a4;

struct Unk0050a8c0Obj {
  u8 pad00[0x68];
  GAMEANIMSET *anim; // 0x68
  u8 pad6c[4];
  f32 ratio; // 0x70
  u8 pad74[8];
  u16 i7c; // 0x7c
};

static inline void Unk0050a8c0Jump(Unk0050a8c0Obj *obj, f32 position) {
  GameAnimSet_JumpToAnimPos(obj->anim, position);
  obj->ratio = GameAnimSet_GetCompletionRatio(obj->anim);
}

// FUNCTION: LEGOBATMAN 0x0050a8c0
void FUN_0050a8c0(void) {
  if (g_unk009cec7c != 0 && g_unk009ca180 != NULL) {
    Unk0050a8c0Obj *obj = *(Unk0050a8c0Obj **)g_unk009ca180;
    if (obj != NULL) {
      Unk0050a8c0Jump(obj, g_unk008510a4);
      obj->i7c = 0x1750;
      g_unk009cec7c = 0;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009ca80c
extern i32 g_unk009ca80c;
// GLOBAL: LEGOBATMAN 0x008510d4
extern f32 g_unk008510d4;

struct Unk0050a950Char {
  u8 pad00[0x24c];
  i8 c24c; // 0x24c
};
struct Unk0050a950Obj {
  u8 pad00[0x24];
  Unk0050a950Char *p24; // 0x24
};

// FUNCTION: LEGOBATMAN 0x0050a950
void FUN_0050a950(Unk0050a950Obj *obj, f32 *out) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (g_unk009ca80c != 0 && world != NULL &&
      *(i32 *)((u8 *)world + 0x12c) == g_unk009ca80c && obj->p24 != NULL &&
      obj->p24->c24c == -1) {
    *out = g_unk008510d4;
  }
}

// FUNCTION: LEGOBATMAN 0x0050a920
void FUN_0050a920(void) {
  if (g_unk00acb71c != NULL) {
    g_unk009f7808[0] = 0;
    g_unk009f7808[1] = 0;
    g_unk009f7808[2] = 0;
    g_unk009f7808[3] = 0;
  }
}

struct View_00510220 {
  char pad0[0x28];
  f32 f28;
};
// GLOBAL: LEGOBATMAN 0x009cef58
extern View_00510220 *g_unk009cef58;
// GLOBAL: LEGOBATMAN 0x009cef4c
extern const char *g_unk009cef4c;
// GLOBAL: LEGOBATMAN 0x009cef50
extern nuvec_s *g_unk009cef50;
// GLOBAL: LEGOBATMAN 0x009cef54
extern f32 g_unk009cef54;
// GLOBAL: LEGOBATMAN 0x009cef5c
extern GIZAIMESSAGE_s *g_unk009cef5c;
extern nuvec_s v000;

struct Unk0050b6a0V3 {
  f32 x, y, z;
};
struct Unk0050b6a0Obj {
  i32 mode;
  u8 f4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  f32 v[4];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  Unk0050b6a0V3 c48;
};
// GLOBAL: LEGOBATMAN 0x009cec68
extern Unk0050b6a0Obj *g_unk009cec68;
// GLOBAL: LEGOBATMAN 0x009cec6c
extern Unk0050b6a0Obj *g_unk009cec6c;
// GLOBAL: LEGOBATMAN 0x00945620
extern f32 g_unk00945620;
// GLOBAL: LEGOBATMAN 0x00945624
extern f32 g_unk00945624;
// GLOBAL: LEGOBATMAN 0x00945628
static f32 g_unk00945628 = 0.8f;
static i16 NuASin(f32 sin);

static inline void Unk0050b6a0Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  __declspec(align(16)) f32 t[4];
  t[0] = x;
  t[1] = y;
  t[2] = z;
  t[3] = w;
  v[0] = t[0];
  v[1] = t[1];
  v[2] = t[2];
  v[3] = t[3];
}

// The original subtracts in 16 bits: its NuASin returns a u16 angle.
static __forceinline i16 Unk0050b6a0Angle(f32 sine) {
  i16 a = 0x4000;
  a -= (u16)NuASin(sine);
  return a;
}

static __forceinline void
Unk0050b6a0Aim(Unk0050b6a0Obj **light, const Unk0050b6a0V3 &colour, f32 sine) {
  (*light)->c48 = colour;
  Unk0050b6a0Obj *o = *light;
  o->f38 = (f32)Unk0050b6a0Angle(sine) * 0.0054931640625;
  o->f40 = 1.0f;
}

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009370a0;
extern f32 g_unk0085158c;
extern double g_unk00851558;
void FUN_004013ca(void *a, void *b, i32 c);
u8 *FUN_00402496(void *a, i32 b, f32 c);
void *GizmoGetPos(void *gizmo_sys, void *gizmo);
f32 NuVecXZDist(void *a, void *b, void *d);
void GizObstacle_PlayForwards(void *obstacle);
extern void **g_unk009cec60;

// FUNCTION: LEGOBATMAN 0x0050b410
void FUN_0050b410(u8 *obj) {
  if (obj != NULL) {
    if (*(u8 **)(obj + 0xd4) != NULL) {
      FUN_004013ca(*(u8 **)(obj + 0xd4), obj + 0x30, 1);
    }
    u8 *p = *(u8 **)(obj + 0xd4);
    i32 id = 0x227;
    if (p != NULL && (p[0x1fc] & 0x80) && Cheat_IsOn(&g_unk009370a0)) {
      id = 0x1227;
    }
    u8 *r = FUN_00402496(obj + 0x30, id, g_unk0085158c);
    if (r != NULL) {
      u8 *q = *(u8 **)(obj + 0xd4);
      if (q != NULL) {
        u8 c = q[0x24c];
        if (c == 0 || c == 1) {
          r[0x33] = c;
        }
      }
    }
    struct {
      f32 x, y, z;
    } tmp;
    void *pos =
        GizmoGetPos(*(void **)((char *)WorldInfo_CurrentlyActive() + 0x2b0c),
                    g_unk009cec60);
    if (NuVecXZDist(pos, obj + 0x30, &tmp) < g_unk00851558) {
      GizObstacle_PlayForwards(*g_unk009cec60);
    }
  }
}

extern "C" void NuMtxSetIdentity(numtx_s *m);
extern nuvec_s g_unk009cec1c;
extern nuhspecial_s g_unk009cec54;
extern const f64 g_unk008522a0;
extern f32 g_unk008514d0;
extern f32 g_unk00851b50;
void FUN_004024aa(PART_s *part);

// FUNCTION: LEGOBATMAN 0x0050b530
void FUN_0050b530(void) {
  nuvec_s vel;
  Unk50b530Part params = Default_ADDPART;
  nuvec_s centre;
  numtx_s matrix;
  NuMtxSetIdentity(&matrix);
  NuMtxSetTranslation(&matrix, &g_unk009cec1c);
  matrix.m31 = matrix.m31 + g_unk008522a0;
  params.matrix = &matrix;
  memset(&vel, 0, sizeof(vel));
  params.matrix = &matrix;
  vel.y = g_unk008514d0;
  params.velocity = &vel;
  NuSpecialGetRadius(&g_unk009cec54, &centre, &params.start_radius);
  params.end_radius = params.start_radius;
  params.special = &g_unk009cec54;
  params.padc[0] = 0;
  params.start_radius = params.start_radius * g_unk008513c0;
  params.padc[1] = 0;
  params.gravity = g_unk008514d0;
  params.flicker = 1;
  params.pad50 = 0;
  params.kill_fn = FUN_004024aa;
  params.time_step = FRAMETIME;
  params.flags = 0x8800393;
  params.fade_time = g_unk00851b50;
  params.flags = 0x8800393;
  params.impact_fn = FUN_005f7bb0;
  params.collide = FUN_005f8a10;

  AddPart(&params);
}

// FUNCTION: LEGOBATMAN 0x0050b6a0
void Unk_0050b6a0() {
  Unk0050b6a0Set(g_unk009cec68->v, 0.0f, 0.00001f, 0.99999f, 1.0f);
  g_unk009cec68->f4 = 1;
  Unk0050b6a0Obj *o = g_unk009cec68;
  o->f38 = (f32)Unk0050b6a0Angle(g_unk00945628) * 0.0054931640625;
  o->f40 = 1.0f;
  o = g_unk009cec68;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;
  Unk0050b6a0Set(g_unk009cec6c->v, 0.0f, 0.00001f, 0.99999f, 1.0f);
  g_unk009cec6c->f4 = 1;
  o = g_unk009cec6c;
  o->f38 = (f32)Unk0050b6a0Angle(g_unk00945628) * 0.0054931640625;
  o->f40 = 1.0f;
  o = g_unk009cec6c;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;
}

// FUNCTION: LEGOBATMAN 0x00510220
void FUN_00510220() {
  View_00510220 *p = g_unk009cef58;
  if (p != NULL) {
    if (p->f28 == 1.0f) {
      g_unk009cef4c = "1/3";
    }
    if (p->f28 == 2.0f) {
      g_unk009cef4c = "2/3";
    }
    if (p->f28 == 3.0f) {
      g_unk009cef4c = "3/3";
    }
  }
}

struct Unk5103a0Obj {
  i32 i0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  char pad20[0x10];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  i32 v48[3];
};
extern Unk5103a0Obj *g_unk009cefb8;
static f32 g_unk00945728, g_unk0094572c, g_unk00945730;
extern f32 g_unk00945734, g_unk00945738, g_unk0094573c;
extern i32 g_unk0094574c, g_unk00945750, g_unk00945754;
Unk5103a0Obj *FUN_0072afd0(void);
i32 FUN_0050be00(f32 sin);

// FUNCTION: LEGOBATMAN 0x00510290
void EvilSlums_A_Reset(WORLDINFO_s *) {
  g_unk009cef58 =
      (View_00510220 *)CheckGizAIMessage(gizaimessagesys, "LapCounter", 0);
  g_unk009cef5c = CheckGizAIMessage(gizaimessagesys, "RaceComplete", 0);
  g_unk009cef54 = 0.15f;
  g_unk009cef4c = "0/3";
  g_unk009cef50 = &v000;
}

// FUNCTION: LEGOBATMAN 0x00510300
void Unk_00510300(void) {}

// GLOBAL: LEGOBATMAN 0x00851128
extern f32 g_unk00851128;
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);

// FUNCTION: LEGOBATMAN 0x00510310
void FUN_00510310(void) {
  if (g_unk009cef58 != NULL && g_unk009cef58->f28 > 0.0f &&
      g_unk009cef5c != NULL && ((View_00510220 *)g_unk009cef5c)->f28 == 0.0f) {
    Text3D((char *)g_unk009cef4c, 0.0f, g_unk00851128, 0.0f, g_unk008510a4,
           g_unk008510a4, g_unk008510a4, 0, 255, 255, 255);
  }
}

// FUNCTION: LEGOBATMAN 0x005103a0
void FUN_005103a0(void) {
  g_unk009cefb8 = 0;
  g_unk009cefb8 = FUN_0072afd0();
  g_unk009cefb8->b5 = 1;
  g_unk009cefb8->b6 = 0;
  g_unk009cefb8->i0 = 2;
  __declspec(align(16)) f32 t[3];
  t[1] = g_unk00945738;
  t[2] = g_unk0094573c;
  f32 *v = g_unk009cefb8->v10;
  v[0] = g_unk00945734;
  v[1] = t[1];
  v[2] = t[2];
  v[3] = 1.0f;
  Unk0050b6a0Aim((Unk0050b6a0Obj **)&g_unk009cefb8,
                 *(Unk0050b6a0V3 *)&g_unk0094574c, g_unk00945730);
  g_unk009cefb8->f30 = g_unk00945728;
  g_unk009cefb8->f34 = g_unk0094572c;
}

struct Unk510930Obj {
  char pad0[0xa0];
  u32 flags : 1;
};
extern Unk00503f10View *g_unk009ca268;
extern Unk510930Obj *g_unk009ced94;
extern Unk510930Obj *g_unk009cefc4;
extern Unk510930Obj *g_unk009cedf0;
extern char g_unk009ca300[];

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
extern i16 g_unk0093653c;
// GLOBAL: LEGOBATMAN 0x009cec78
extern Unk0050b6a0Obj *g_unk009cec78;
// GLOBAL: LEGOBATMAN 0x009ceaec
extern Unk0050b6a0Obj *g_unk009ceaec;
extern f32 g_unk0094562c;

// FUNCTION: LEGOBATMAN 0x0050a9a0
void FUN_0050a9a0(void) {
  if (g_unk009cec78 != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec78);
    g_unk009cec78 = NULL;
  }
  if (g_unk009ceaec != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009ceaec);
    g_unk009ceaec = NULL;
  }
}

struct __declspec(align(16)) View50b7f0Vec {
  f32 x, y, z, w;
};

// GLOBAL: LEGOBATMAN 0x009ca30c
extern char g_unk009ca30c[];
// GLOBAL: LEGOBATMAN 0x009ca318
extern char g_unk009ca318[];
// GLOBAL: LEGOBATMAN 0x009ca324
extern char g_unk009ca324[];
// GLOBAL: LEGOBATMAN 0x009ca330
extern char g_unk009ca330[];
struct Cam00705500;
Cam00705500 *NuDynamicLightAlloc(void);

// STUB: LEGOBATMAN 0x0050a9f0
void EvilArctic_A_Init(WORLDINFO_s *world) {
  NuSpecialFind(world->scn140, (nuhspecial_s *)g_unk009ca300, "spotlight1null",
                0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)g_unk009ca30c, "spotlight2null",
                0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)g_unk009ca318, "spotlight1_HL",
                0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)g_unk009ca324, "spotlight2_HL",
                0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)g_unk009ca330, "arrow_lightson",
                0);
  g_unk009cec78 = NULL;
  g_unk009cec78 = (Unk0050b6a0Obj *)NuDynamicLightAlloc();
  if (g_unk009cec78 != NULL) {
    g_unk009cec78->b5 = 1;
    g_unk009cec78->b6 = 0;
    g_unk009cec78->mode = 2;
    g_unk009cec78->f30 = g_unk00945620;
    g_unk009cec78->f34 = g_unk00945624;
  }
  g_unk009ceaec = NULL;
  g_unk009ceaec = (Unk0050b6a0Obj *)NuDynamicLightAlloc();
  if (g_unk009ceaec != NULL) {
    g_unk009ceaec->b5 = 1;
    g_unk009ceaec->b6 = 0;
    g_unk009ceaec->mode = 2;
    g_unk009ceaec->f30 = g_unk00945620;
    g_unk009ceaec->f34 = g_unk00945624;
  }
}

// FUNCTION: LEGOBATMAN 0x0050ab50
void FUN_0050ab50(void) {
  nuvec_s A;
  Unk0050b6a0V3 c;
  nuvec_s d;
  c.x = 0.9f;
  c.y = 0.9f;
  c.z = 0.9f;
  GameObject_s *go = FindGameObject(g_unk0093653c, 0, 0, 0, 0);
  if (go != NULL)
    *(u32 *)((char *)go + 0x1418) |= 0x8000000;
  if (g_unk009cec78 != NULL &&
      NuSpecialGetVisibilityFn((nuhspecial_s *)(g_unk009ca300 + 0x30))) {
    nuvec_s *from = NuSpecialGetDrawPos((nuhspecial_s *)(g_unk009ca300));
    nuvec_s *to = NuSpecialGetDrawPos((nuhspecial_s *)(g_unk009ca300 + 0x18));
    NuVecSub(&d, to, from);
    NuVecNorm(&d, &d);
    View50b7f0Vec e;
    e.y = d.y;
    e.z = d.z;
    Unk0050b6a0Set(g_unk009cec78->v, d.x, e.y, e.z, 1.0f);
    Unk0050b6a0Obj *o = g_unk009cec78;
    o->f38 = (f32)Unk0050b6a0Angle(g_unk00945628) * 0.0054931640625;
    o->f40 = 1.0f;
    g_unk009cec78->f30 = g_unk00945620;
    g_unk009cec78->f34 = g_unk00945624;
    g_unk009cec78->f4 = 1;
    g_unk009cec78->c48 = c;
    *(nuvec_s *)&A = *NuSpecialGetDrawPos((nuhspecial_s *)(g_unk009ca300));
    A.y = A.y + g_unk0094562c;
    Unk0050b6a0Set(g_unk009cec78->v10, A.x, A.y, A.z, 1.0f);
  }
  if (g_unk009ceaec != NULL &&
      NuSpecialGetVisibilityFn((nuhspecial_s *)(g_unk009ca300 + 0x30))) {
    nuvec_s *from = NuSpecialGetDrawPos((nuhspecial_s *)(g_unk009ca300 + 0xc));
    nuvec_s *to = NuSpecialGetDrawPos((nuhspecial_s *)(g_unk009ca300 + 0x24));
    NuVecSub(&d, to, from);
    NuVecNorm(&d, &d);
    View50b7f0Vec e;
    e.y = d.y;
    e.z = d.z;
    Unk0050b6a0Set(g_unk009ceaec->v, d.x, e.y, e.z, 1.0f);
    Unk0050b6a0Obj *o = g_unk009ceaec;
    o->f38 = (f32)Unk0050b6a0Angle(g_unk00945628) * 0.0054931640625;
    o->f40 = 1.0f;
    g_unk009ceaec->f30 = g_unk00945620;
    g_unk009ceaec->f34 = g_unk00945624;
    g_unk009ceaec->f4 = 1;
    g_unk009ceaec->c48 = c;
    *(nuvec_s *)&A =
        *NuSpecialGetDrawPos((nuhspecial_s *)(g_unk009ca300 + 0xc));
    A.y = A.y + g_unk0094562c;
    Unk0050b6a0Set(g_unk009ceaec->v10, A.x, A.y, A.z, 1.0f);
  }
}

extern u8 *g_unk009cec64;

// FUNCTION: LEGOBATMAN 0x0050aef0
void FUN_0050aef0(void) {
  if (g_unk009cec64 != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec64);
  }
  g_unk009cec64 = NULL;
  if (g_unk009cec68 != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec68);
  }
  g_unk009cec68 = NULL;
  if (g_unk009cec6c != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec6c);
  }
  g_unk009cec6c = NULL;
}

// FUNCTION: LEGOBATMAN 0x005104d0
void Unk_005104d0(void) {}

// FUNCTION: LEGOBATMAN 0x005104e0
void Unk_005104e0(void) { g_unk009cefb8->pad4 = 1; }

// FUNCTION: LEGOBATMAN 0x005104f0
void Unk_005104f0(void) {}

// FUNCTION: LEGOBATMAN 0x00510500
void Unk_00510500(void) {
  if (g_unk009cefb8 != 0) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cefb8);
  }
  g_unk009cefb8 = 0;
}

// FUNCTION: LEGOBATMAN 0x00510530
void Unk_00510530(void) {}

struct Unk510a90W7 {
  u32 w[7];
};
struct Unk510a90State {
  u8 pad0[0x28];
  f32 f28;
};
struct Unk510a90Cam {
  u8 pad0[0x10];
  nuvec_s v10;
  u32 pad1c;
  Unk510a90W7 w20;
};
struct Unk510a90Blow {
  u8 pad0[0x30];
  nuvec_s v30;
  u8 pad3c[0xa0 - 0x3c];
  u32 flags;
  u8 pada4[0xf6 - 0xa4];
  u16 angle;
};
struct Unk510a90Src {
  u8 pad0[0x246];
  u16 angle;
  u8 pad248[0x257 - 0x248];
  u8 b257;
  u8 pad258[0x3e8 - 0x258];
  Unk510a90W7 w3e8;
  u8 pad404[0xbc8 - 0x404];
  nuvec_s vbc8;
  u8 padbd4[0xc08 - 0xbd4];
  nuvec_s vc08;
};
struct Unk510a90S {
  Unk510a90Cam *p0;
  u32 pad4;
  Unk510a90Blow *p8;
  Unk510a90Blow *pc;
  Unk510a90State *p10;
  Unk510a90State *p14;
  Unk510a90State *p18;
  Unk510a90Src *p1c;
  void *p20;
  GIZMO_s *p24;
};

// GLOBAL: LEGOBATMAN 0x009ced8c
extern Unk510a90S g_unk009ced8c;
// GLOBAL: LEGOBATMAN 0x009cefbc
extern Unk510a90S g_unk009cefbc;
// GLOBAL: LEGOBATMAN 0x009cede8
extern Unk510a90S g_unk009cede8;
// GLOBAL: LEGOBATMAN 0x009cedb4
extern i32 g_unk009cedb4;
// GLOBAL: LEGOBATMAN 0x009cef78
extern nugscn_s *g_unk009cef78;
// GLOBAL: LEGOBATMAN 0x00936510
extern i16 g_unk00936510;
extern i32 obstacle_gizmotype_id;
extern char g_unk009ca300[];
extern GIZAIMESSAGE_s *g_unk009ca264;
extern Unk00503f10View *g_unk009ca268;
GIZMO_s *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data);
struct nugscn_s *IconScene_FindById(i32 id);

// FUNCTION: LEGOBATMAN 0x00510540
void EvilSlums_D_Reset(WORLDINFO_s *world) {
  g_unk009ced8c.pad4 =
      (u32)GizObstacle_FindByName(world->giz_obstacle_sys, "HATCH3");
  g_unk009cefbc.pad4 =
      (u32)GizObstacle_FindByName(world->giz_obstacle_sys, "HATCH2");
  g_unk009cede8.pad4 =
      (u32)GizObstacle_FindByName(world->giz_obstacle_sys, "HATCH1");
  g_unk009ced8c.p8 =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "Truck_blow_up3");
  g_unk009cefbc.p8 =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "Truck_blow_up2");
  g_unk009cede8.p8 =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "Truck_blow_up1");
  g_unk009ced8c.pc =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "truck_carcus1");
  g_unk009cefbc.pc =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "truck_carcus2");
  g_unk009cede8.pc =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "truck_carcus3");
  g_unk009ced8c.p1c =
      (Unk510a90Src *)GetNamedGameObject(world->aiSys2bf8, "CopCab_1");
  g_unk009cefbc.p1c =
      (Unk510a90Src *)GetNamedGameObject(world->aiSys2bf8, "CopCab_2");
  g_unk009cede8.p1c =
      (Unk510a90Src *)GetNamedGameObject(world->aiSys2bf8, "CopCab_3");
  g_unk009ced8c.p20 = GetNamedGameObject(world->aiSys2bf8, "CopTrailer_1");
  g_unk009cefbc.p20 = GetNamedGameObject(world->aiSys2bf8, "CopTrailer_2");
  g_unk009cede8.p20 = GetNamedGameObject(world->aiSys2bf8, "CopTrailer_3");
  g_unk009ced8c.p10 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "SwapTrailer1", 0);
  g_unk009cefbc.p10 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "SwapTrailer2", 0);
  g_unk009cede8.p10 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "SwapTrailer3", 0);
  g_unk009ced8c.p14 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "Hatch3Invul", 0);
  g_unk009cefbc.p14 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "Hatch2Invul", 0);
  g_unk009cede8.p14 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "Hatch1Invul", 0);
  g_unk009ced8c.p18 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "CabBlownUp1", 0);
  g_unk009cefbc.p18 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "CabBlownUp2", 0);
  g_unk009cede8.p18 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "CabBlownUp3", 0);
  g_unk009ced8c.p0 =
      (Unk510a90Cam *)AIPathFindLocator(world->aiSys2bf8, "CabLoc1");
  g_unk009cefbc.p0 =
      (Unk510a90Cam *)AIPathFindLocator(world->aiSys2bf8, "CabLoc2");
  g_unk009cede8.p0 =
      (Unk510a90Cam *)AIPathFindLocator(world->aiSys2bf8, "CabLoc3");
  g_unk009ced8c.p24 = GizmoFindByData(
      world->gizmoSys2b0c, obstacle_gizmotype_id, (void *)g_unk009ced8c.pad4);
  g_unk009cefbc.p24 = GizmoFindByData(
      world->gizmoSys2b0c, obstacle_gizmotype_id, (void *)g_unk009cefbc.pad4);
  g_unk009cede8.p24 = GizmoFindByData(
      world->gizmoSys2b0c, obstacle_gizmotype_id, (void *)g_unk009cede8.pad4);
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "Visible", 0);
  g_unk009ca268 =
      (Unk00503f10View *)CheckGizAIMessage(gizaimessagesys, "BeginConvoy", 0);
  g_unk009ca26c = CheckGizAIMessage(gizaimessagesys, "StopPlayingHint", 0);
  g_unk009cedb4 = g_unk00936510;
  g_unk009cef78 = IconScene_FindById(g_unk009cedb4);
  NuSpecialFind(g_unk009cef78, (nuhspecial_s *)g_unk009ca300,
                "ICON_POLICETRUCK", 0);
}

// FUNCTION: LEGOBATMAN 0x00510930
void FUN_00510930(void) {
  u8 flags[3];
  i16 vols[3];
  vols[0] = -1;
  vols[1] = -1;
  vols[2] = -1;
  flags[0] = 0;
  flags[1] = 0;
  flags[2] = 0;
  if (g_unk009ca268 != NULL && g_unk009ca268->value > 0.0f) {
    if (g_unk009ced94 != NULL && g_unk009ced94->flags) {
      flags[0] = g_unk009ced94->flags;
    }
    if (g_unk009cefc4 != NULL && g_unk009cefc4->flags) {
      flags[1] = g_unk009cefc4->flags;
    }
    if (g_unk009cedf0 != NULL && g_unk009cedf0->flags) {
      flags[2] = g_unk009cedf0->flags;
    }
    FUN_004e07b0((u16 *)vols, (NUVEC *)flags, NULL, 3, (i32)g_unk009ca300, 0);
  }
}

void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 a);
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

struct Unk00510a30Obj {
  i32 i00, i04, i08, i0c, i10, i14, i18, i1c, i20, i24;
};

// FUNCTION: LEGOBATMAN 0x00510a30
i32 FUN_00510a30(Unk00510a30Obj *p) {
  if (p != NULL && p->i08 != 0 && p->i10 != 0 && p->i14 != 0 && p->i24 != 0 &&
      p->i20 != 0 && p->i1c != 0 && p->i00 != 0 && p->i18 != 0 && p->i0c != 0) {
    return 1;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00510a90
void FUN_00510a90(Unk510a90S *s, WORLDINFO_s *wi) {
  nuvec_s *v30;
  f32 one;
  if (s == 0)
    return;
  if (s->p8 == 0)
    return;
  if (s->p10 == 0)
    return;
  if (s->p14 == 0)
    return;
  if (s->p24 == 0)
    return;
  if (s->p20 == 0)
    return;
  if (s->p1c == 0)
    return;
  if (s->p0 == 0)
    return;
  if (s->p18 == 0)
    return;
  if (s->pc == 0)
    return;
  one = 1.0f;
  if (s->p10->f28 == 2.0f && s->p14->f28 == 2.0f)
    s->p8->flags &= 0xff7fffff;
  if (s->p10->f28 == 2.0f && s->p14->f28 == 0.0f)
    s->p8->flags |= 0x800000;
  if (s->p10->f28 == 3.0f)
    GizmoSetVisibility(wi->gizmoSys2b0c, s->p24, 0, 1);
  if (s->p10->f28 == one && (s->p8->flags & 1) == 0) {
    s->p8->flags |= 0x10000;
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)s->p8, 1);
    GizmoSetVisibility(wi->gizmoSys2b0c, s->p24, 1, 1);
    s->p10->f28 = 2.0f;
  }
  if (s->p1c->b257 != 0)
    s->p18->f28 = one;
  if (s->p18->f28 == 0.0f) {
    s->p0->v10 = s->p1c->vbc8;
    s->p0->v10.y = s->p0->v10.y + (f64)0.3f;
    s->p0->w20 = s->p1c->w3e8;
  }
  if (gizaimessagesys != 0 && s->p18->f28 == one) {
    v30 = &s->pc->v30;
    *v30 = s->p1c->vc08;
    s->pc->angle = s->p1c->angle + 0x8000;
    GizmoBlowupUpdateMatrix((GIZMOBLOWUP_s *)s->pc);
    s->p0->v10 = *v30;
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)s->pc, 1);
    s->p18->f28 = 2.0f;
  }
  if ((s->pc->flags & 1) != 0)
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)s->pc, 0);
}

void Hint_SetComplete(i32 id);

// FUNCTION: LEGOBATMAN 0x00510d90
void FUN_00510d90(WORLDINFO_s *wi) {
  if (g_unk009ca264 != NULL && ((Unk504850Msg *)g_unk009ca264)->value == 0.0f) {
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009ced8c.p8, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cefbc.p8, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cede8.p8, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009ced8c.pc, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cefbc.pc, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cede8.pc, 0);
    GizmoSetVisibility(wi->gizmoSys2b0c, g_unk009ced8c.p24, 0, 1);
    GizmoSetVisibility(wi->gizmoSys2b0c, g_unk009cefbc.p24, 0, 1);
    GizmoSetVisibility(wi->gizmoSys2b0c, g_unk009cede8.p24, 0, 1);
    if (g_unk009cede8.p1c != NULL)
      ((GameObject_s *)g_unk009cede8.p1c)->respawnable = 0;
    if (g_unk009cefbc.p1c != NULL)
      ((GameObject_s *)g_unk009cefbc.p1c)->respawnable = 0;
    if (g_unk009ced8c.p1c != NULL)
      ((GameObject_s *)g_unk009ced8c.p1c)->respawnable = 0;
    ((Unk504850Msg *)g_unk009ca264)->value = 1.0f;
  }
  if (g_unk009ca26c != NULL && ((Unk504850Msg *)g_unk009ca26c)->value == 1.0f) {
    Hint_SetComplete(0x1e7);
    ((Unk504850Msg *)g_unk009ca26c)->value = 2.0f;
  }
  FUN_00510a90(&g_unk009ced8c, wi);
  FUN_00510a90(&g_unk009cefbc, wi);
  FUN_00510a90(&g_unk009cede8, wi);
}

// FUNCTION: LEGOBATMAN 0x00510f40
void Unk_00510f40(void) {}

extern u16 g_unk00936514;
extern GameObject_s *player;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00510f50
i32 FUN_00510f50(void) {
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *obj = ((GameObject_s **)Player)[i];
    if (obj != NULL && (obj->b1fc & 0x80) &&
        *(u16 *)((u8 *)obj + 0x15b0) == g_unk00936514) {
      GIZMOBLOWUP_s *blowup = GizmoBlowUp_FindByName(wi, "Truck_blow_up3");
      if (blowup != NULL &&
          NuVecDistSqr((nuvec_s *)((u8 *)blowup + 0x58),
                       &((GameObject_s **)Player)[i]->v80, NULL) < 60.0) {
        return 1;
      }
    }
  }
  return 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00512780
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00512800
static void NuMtxSetTransInline(f32 *m, f32 *v);

// GLOBAL: LEGOBATMAN 0x009ca23c
GIZMOBLOWUP_s *g_unk009ca23c;
// GLOBAL: LEGOBATMAN 0x009ca264
GIZAIMESSAGE_s *g_unk009ca264;
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x009ce9f0
static AILOCATOR_s *g_unk009ce9f0;
// GLOBAL: LEGOBATMAN 0x009ce9f4
static AILOCATOR_s *g_unk009ce9f4;
// GLOBAL: LEGOBATMAN 0x009ce9f8
static AILOCATOR_s *g_unk009ce9f8;
// GLOBAL: LEGOBATMAN 0x009ce9fc
static AILOCATOR_s *g_unk009ce9fc;
// GLOBAL: LEGOBATMAN 0x009ce960
extern nuhspecial_s g_unk009ce960;
// GLOBAL: LEGOBATMAN 0x009ce994
extern nuhspecial_s g_unk009ce994;
// GLOBAL: LEGOBATMAN 0x009ce7a4
extern nuhspecial_s g_unk009ce7a4;
// GLOBAL: LEGOBATMAN 0x009ce8c4
extern nuhspecial_s g_unk009ce8c4;
// GLOBAL: LEGOBATMAN 0x009ca180
GIZMO_s *g_unk009ca180;
// GLOBAL: LEGOBATMAN 0x0095fb5c
extern i32 g_unk0095fb5c;

extern u8 g_unk009623b4;
extern u8 g_unk00aca1f8;

// GLOBAL: LEGOBATMAN 0x009ce74c
extern u8 g_unk009ce74c;
// GLOBAL: LEGOBATMAN 0x009ce74d
extern u8 g_unk009ce74d;
// GLOBAL: LEGOBATMAN 0x009ce74e
extern u8 g_unk009ce74e;
// GLOBAL: LEGOBATMAN 0x009ce74f
extern u8 g_unk009ce74f;
// GLOBAL: LEGOBATMAN 0x009ce780
extern u8 g_unk009ce780;
// GLOBAL: LEGOBATMAN 0x009ce760
extern i32 g_aabGhostCount;
// GLOBAL: LEGOBATMAN 0x009ce764
extern void *g_aabGhosts[7];

void *Unk0044c930(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x005013a0
void ArkhamAsylum_B_Reset(WORLDINFO_s *world) {
  char name[12];
  Unk_WorldInfo5220Entry *item = world->p5220->list;
  g_unk009ce74f = 0;
  g_unk009ce74c = 0;
  g_unk009ce74e = 0;
  g_unk009ce74d = 0;
  g_unk009ce780 = 0;
  for (i32 i = 0; item != NULL && i < world->p5220->count; i++, item++) {
    if (!item->collected) {
      switch (item->b17) {
      case 1:
      case 2:
      case 3:
        item->b24 = 0;
      }
    }
  }
  g_aabGhostCount = 0;
  for (i32 i = 0; i < 7; i++) {
    NuSPrintf(name, "GHOST%d", i + 1);
    g_aabGhosts[i] = Unk0044c930(world->aiSys2bf8, name);
    if (g_aabGhosts[i] == NULL)
      break;
    g_aabGhostCount++;
  }
}

// FUNCTION: LEGOBATMAN 0x005088e0
void NastySewersC_Init(WORLDINFO_s *wi) {
  g_unk009ca23c = GizmoBlowUp_FindByName(wi, "sonar_mirror1");
}

struct Unk508b40Part {
  u8 pad0[0x148];
  u32 flags148;
  u8 pad14c[0x210 - 0x14c];
  i32 f210;
  u8 pad214[2];
  u8 b216;
  u8 pad217[0x228 - 0x217];
  f32 f228;
  f32 f22c;
  f32 f230;
};
extern nuhspecial_s g_unk009cea98;
extern f32 g_unk0085e648;
extern nuvec_s v000;
static void FUN_00508a10(PART_s *part);
extern "C" void g_unk005f7cc0(PART_s *part);
extern "C" void g_unk005f8a00(PART_s *part);
void Jump_CalcLaunchVel(f32 *out, f32 *p, f32 *q, f32 *r, f32 spd, f32 grav);

// GLOBAL: LEGOBATMAN 0x009cea80
extern u8 g_unk009cea80[];

// FUNCTION: LEGOBATMAN 0x00508900
void Zoo_D_Init(WORLDINFO_s *wi) { memset(g_unk009cea80, 0, 0x4c); }

struct AILOCATORSET_s;
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
// GLOBAL: LEGOBATMAN 0x009cea8c
extern GameObject_s *g_unk009cea8c;
// GLOBAL: LEGOBATMAN 0x009cea90
extern AILOCATORSET_s *g_unk009cea90;
// GLOBAL: LEGOBATMAN 0x009cea94
extern GIZMOBLOWUP_s *g_unk009cea94;
// GLOBAL: LEGOBATMAN 0x009ceaa4
extern nuhspecial_s g_unk009ceaa4;
// GLOBAL: LEGOBATMAN 0x009ceab0
extern GIZAIMESSAGE_s *g_unk009ceab0;
// GLOBAL: LEGOBATMAN 0x009ceab4
extern GIZAIMESSAGE_s *g_unk009ceab4;
// GLOBAL: LEGOBATMAN 0x009ceab8
extern f32 g_unk009ceab8;
// GLOBAL: LEGOBATMAN 0x009ceabc
extern u16 g_unk009ceabc;

// FUNCTION: LEGOBATMAN 0x00508920
void Zoo_D_Reset(WORLDINFO_s *world) {
  g_unk009cea8c = GetNamedGameObject(world->aiSys2bf8, "manbat_1");
  g_unk009cea90 = AIPathFindLocatorSet(world->aiSys2bf8, "BOMB");
  g_unk009cea94 = GizmoBlowUp_FindByName(world, "BoomBomb1");
  NuSpecialFind(world->scn140, &g_unk009cea98, "Bomb11", 0);
  NuSpecialFind(world->scn140, &g_unk009ceaa4, "Bomb11Lit", 0);
  g_unk009ceab0 = CheckGizAIMessage(gizaimessagesys, "Flying", 0);
  g_unk009ceab4 = CheckGizAIMessage(gizaimessagesys, "Sabotage", 0);
  g_unk009ceab8 = 0.0f;
  g_unk009ceabc = 0;
}

struct Unk00508a10Part {
  u8 pad0[0x228];
  f32 f228;
  f32 f22c;
  f32 f230;
};
struct Unk00508a10Blowup {
  u8 pad0[0x54];
  nuvec_s pos; // 0x54
};
// GLOBAL: LEGOBATMAN 0x008510a8
extern const f64 g_unk008510a8;
void KillPart(void *part, i32 reason);

// FUNCTION: LEGOBATMAN 0x00508a10
static void FUN_00508a10(PART_s *part) {
  Unk00508a10Part *view = (Unk00508a10Part *)part;
  f32 t = part->reflection_height - FRAMETIME;
  part->reflection_height = t;
  if (t <= 0.0f) {
    part->reflection_height = part->f100 * g_unk008510a8;
    if (view->f228 == 0.0f) {
      view->f228 = 1.0f;
      *(nuhspecial_s *)&part->special = g_unk009ceaa4;
    } else {
      view->f228 = 0.0f;
      *(nuhspecial_s *)&part->special = g_unk009cea98;
    }
  }
  if (view->f230 == 1.0f && g_unk009cea94 != 0 &&
      part->pos.x < ((Unk00508a10Blowup *)g_unk009cea94)->pos.y) {
    KillPart(part, 0);
    GizmoBlowupBlowup(g_unk009cea94, 1, 0, 1, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00508b40
void FUN_00508b40(i32 mode, GameObject_s *obj, nuvec_s *pos) {
  if (obj != 0 && pos != 0 && NuSpecialExistsFn(&g_unk009cea98) != 0) {
    Unk50b530Part part = Default_ADDPART;
    numtx_s mtx;
    nuvec_s vec;
    nuvec_s centre;
    i32 loc = ((Unk50a3e0Dims *)obj->p54->p24)->locator;
    if (loc != -1 && obj->p50->locator_present[loc] != 0) {
      mtx = *(numtx_s *)&obj->locator_mtx[loc];
      NuVecNorm((nuvec_s *)&mtx.m00, (nuvec_s *)&mtx.m00);
      NuVecNorm((nuvec_s *)&mtx.m10, (nuvec_s *)&mtx.m10);
      NuVecNorm((nuvec_s *)&mtx.m20, (nuvec_s *)&mtx.m20);
    } else {
      NuMtxSetTranslation(&mtx, &obj->v80);
    }
    Jump_CalcLaunchVel((f32 *)&vec, (f32 *)&mtx.m30, (f32 *)pos, (f32 *)&v000,
                       g_unk00851120, g_unk0085e648);
    if (vec.y < -2.0f)
      vec.y = -2.0f;
    part.matrix = &mtx;
    part.velocity = &vec;
    NuSpecialGetRadius(&g_unk009cea98, &centre, &part.start_radius);
    part.end_radius = part.start_radius;
    part.gravity = g_unk0085e648;
    part.special = &g_unk009cea98;
    part.padc[0] = (u32)obj;
    part.padc[1] = 0;
    part.start_radius = part.start_radius * g_unk008513c0;
    part.flicker = 1;
    part.pad48[1] = (u32)FUN_00508a10;
    part.pad50 = (u32)g_unk005f7cc0;
    part.flags = 0x10000390;
    if (mode != 1)
      part.flags = 0x18800392;
    part.impact_fn = 0;
    part.time_step = FRAMETIME;
    part.fade_time = g_unk0085e650;
    part.kill_fn = g_unk00402720;
    part.collide = g_unk005f8a00;
    Unk508b40Part *p = (Unk508b40Part *)AddPart(&part);
    if (p != 0) {
      ObjHitObj_Flags(obj);
      p->flags148 &= 0xfffc7fff;
      p->f228 = 0.0f;
      p->f22c = 0.0f;
      p->b216 = 0;
      p->f210 = -1;
      p->f230 = (mode == 1) ? 1.0f : 0.0f;
    }
    GameAudio_PlaySfx(0x91, (nuvec_s *)((u8 *)obj->techno + 0x10),
                      GameAudio_GetPlrSfxBits(obj), 0);
    NewBuzzFrames(obj->p112c->pad0, 2, 0);
  }
}

i32 qrand(void);
// GLOBAL: LEGOBATMAN 0x009456d0
extern f32 g_unk009456d0;
// The Zoo level's state block, zeroed by Zoo_D_Init (g_unk009cea80).
struct Unk00508e60State {
  u8 pad00[0x3e];
  u8 candidates[10]; // 0x3e
  u8 used[4];        // 0x48
};

struct Unk00508e60Locator {
  u8 pad00[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x44 - 0x1c];
};
struct Unk00508e60Sys {
  u8 pad00[0x234];
  Unk00508e60Locator *locators; // 0x234
};
struct Unk00508e60Set {
  u8 pad00[0x10];
  i8 count; // 0x10
  u8 pad11[0x14 - 0x11];
  u8 *indices; // 0x14
};
struct Unk00508e60Msg {
  u8 pad00[0x28];
  f32 value; // 0x28
};
struct Unk00508e60Blowup {
  u8 pad00[0x58];
  nuvec_s pos; // 0x58
};

// STUB: LEGOBATMAN 0x00508e60
void FUN_00508e60(WORLDINFO_s *world) {
  if (g_unk009cea8c == 0 || g_unk009cea90 == 0 || g_unk009ceab0 == 0)
    return;

  if (((Unk00508e60Msg *)g_unk009ceab0)->value == 1.0f) {
    if (g_unk009ceabc < 3) {
      // The first bomb and the later ones have their own arms, identical here.
      g_unk009ceab8 += g_unk009ceabc == 0 ? FRAMETIME : FRAMETIME;
      if (g_unk009ceab8 > 1.0f) {
        nuvec_s pos = ((GameObject_s *)Player[qrand() % 2])->position;
        i32 n = 0;
        for (i32 i = 0; i < ((Unk00508e60Set *)g_unk009cea90)->count; i++) {
          if (NuVecDistSqr(
                  &pos,
                  &((Unk00508e60Sys *)world->aiSys2bf8)
                       ->locators[((Unk00508e60Set *)g_unk009cea90)->indices[i]]
                       .pos,
                  0) < g_unk009456d0) {
            i32 j;
            for (j = 0; j < g_unk009ceabc; j++) {
              if (((Unk00508e60State *)g_unk009cea80)->used[j] == i)
                break;
            }
            if (j == g_unk009ceabc)
              ((Unk00508e60State *)g_unk009cea80)->candidates[n++] = i;
          }
        }
        if (n != 0) {
          i32 r = qrand() % n;
          ((Unk00508e60State *)g_unk009cea80)->used[g_unk009ceabc] =
              ((Unk00508e60State *)g_unk009cea80)->candidates[r];
          *(nuvec_s *)g_unk009cea80 =
              ((Unk00508e60Sys *)world->aiSys2bf8)
                  ->locators[((Unk00508e60Set *)g_unk009cea90)
                                 ->indices[((Unk00508e60State *)g_unk009cea80)
                                               ->candidates[r]]]
                  .pos;
          FUN_00508b40(0, g_unk009cea8c, (nuvec_s *)g_unk009cea80);
          g_unk009ceabc++;
          g_unk009ceab8 = 0.0f;
        }
      }
    }
  } else {
    g_unk009ceab8 = 0.0f;
    g_unk009ceabc = 0;
    if (g_unk009ceab4 != 0 &&
        ((Unk00508e60Msg *)g_unk009ceab4)->value == 1.0f &&
        g_unk009cea94 != 0) {
      *(nuvec_s *)g_unk009cea80 = ((Unk00508e60Blowup *)g_unk009cea94)->pos;
      FUN_00508b40(1, g_unk009cea8c, (nuvec_s *)g_unk009cea80);
      ((Unk00508e60Msg *)g_unk009ceab4)->value = 0.0f;
    }
  }
}

extern "C" void g_unk0040279d(PART_s *part);
extern "C" void g_unk0040104b(PART_s *part);
extern "C" void g_unk0040248c(PART_s *part);
extern "C" void g_unk005f8a10(PART_s *part);
extern f32 g_unk009454f8;
extern f32 g_unk008510a4;
extern f32 g_unk00851400;
extern f32 g_unk00853960;
extern f32 g_unk00851b50;
float NuRandFloat(void);

// FUNCTION: LEGOBATMAN 0x00504cf0
void BotanicGardens_D_FireSeed(GameObject_s *obj, i32 type) {
  Unk50b530Part part = Default_ADDPART;
  nuhspecial_s special;
  numtx_s mtx;
  nuvec_s vec;
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 1, 0);
  PlaySfx("Chomp_Plant_Spit", &obj->v80);
  if (type == 0) {
    NuSpecialFind(WorldInfo_CurrentlyActive()->scn140, &special, "SEED", 0);
    part.impact_fn = g_unk0040279d;
    NuMtxSetIdentity(&mtx);
    NuMtxSetTranslation(&mtx, (nuvec_s *)&obj->locator_mtx[1].m[12]);
    mtx.m31 = mtx.m31 + (f64)0.12f;
    memset(&vec, 0, sizeof(vec));
    vec.x = -0.2f - NuRandFloat() * 0.5;
    vec.y = g_unk008510a4;
    NuVecScale(&vec, &vec, g_unk00851400);
  } else {
    NuSpecialFind(WorldInfo_CurrentlyActive()->scn140, &special, "BOMB_SEED",
                  0);
    part.impact_fn = g_unk0040104b;
    part.kill_fn = g_unk0040248c;
    NuMtxSetIdentity(&mtx);
    NuMtxSetTranslation(&mtx, (nuvec_s *)&obj->locator_mtx[1].m[12]);
    mtx.m31 = mtx.m31 + (f64)0.12f;
    memset(&vec, 0, sizeof(vec));
    if (((Unk504850Msg *)g_unk009ca264)->value == 0.0f)
      NuVecSub(&vec, (nuvec_s *)((u8 *)g_unk009c9fc0 + 0x28),
               (nuvec_s *)&obj->locator_mtx[1].m[12]);
    if (((Unk504850Msg *)g_unk009ca264)->value == 1.0f)
      NuVecSub(&vec, (nuvec_s *)((u8 *)g_unk009c9fc4 + 0x28),
               (nuvec_s *)&obj->locator_mtx[1].m[12]);
    if (((Unk504850Msg *)g_unk009ca264)->value == 2.0f)
      NuVecSub(&vec, (nuvec_s *)((u8 *)g_unk009c9fc8 + 0x28),
               (nuvec_s *)&obj->locator_mtx[1].m[12]);
    vec.y = g_unk009454f8;
  }
  part.end_radius = part.start_radius;
  part.matrix = &mtx;
  part.start_radius = part.start_radius * 0.75;
  part.gravity = g_unk00853960;
  part.velocity = &vec;
  part.special = &special;
  part.time_step = FRAMETIME;
  part.padc[0] = (u32)obj;
  part.padc[1] = 0;
  part.flicker = 1;
  part.fade_time = g_unk00851b50;
  part.pad50 = 0;
  part.flags = 0x8800393;
  part.collide = g_unk005f8a10;
  AddPart(&part);
}

// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 g_unk00967aec; // gizmo type of the tread elec bits
// GLOBAL: LEGOBATMAN 0x009cec2c
extern nuhspecial_s g_unk009cec2c;
// GLOBAL: LEGOBATMAN 0x009cec38
extern nuhspecial_s g_unk009cec38;
// GLOBAL: LEGOBATMAN 0x009cec64
extern u8 *g_unk009cec64;

i32 Unk005bc700(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a3, i32 a4);
void Unk0050b6a0();
void Unk0050b7f0(WORLDINFO_s *world);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

struct SPLINEPOS_s;
extern SPLINEPOS_s g_unk009cec0c;
extern nuvec_s g_unk009455fc;
extern f32 g_unk009455ec;
extern f32 g_unk009cec44;
extern f32 g_unk009cec48;
extern f32 g_unk009cec50;
// GLOBAL: LEGOBATMAN 0x00851b4c
extern f32 g_unk00851b4c;
extern f32 g_unk00851400;
extern const f64 g_unk00851528;
extern i32 MiniCutCam;
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
extern "C" void NuMtxPreRotateX(numtx_s *m, i32 a);
extern "C" void FUN_00686340(numtx_s *m, i32 a);
extern "C" void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *m);
extern "C" void FUN_00401dca(void);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
struct View50b7f0Obj {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0xac - 0x8c];
  f32 fac;
  char pad_b0[0x1fc - 0xb0];
  u32 f1fc;
  char pad200[0x257 - 0x200];
  u8 b257;
};
struct View50b7f0Cam {
  char pad0[0x28];
  f32 f28;
};
extern View50b7f0Cam *g_unk009cec4c;

// FUNCTION: LEGOBATMAN 0x0050b7f0
void Unk0050b7f0(WORLDINFO_s *world) {
  nuvec_s d;
  numtx_s mtx;
  nuvec_s tmp;
  if (g_unk009cec44 <= 0.0f) {
    MoveSplinePosition(&g_unk009cec0c, g_unk009cec50 * FRAMETIME);
    NuVecSub(&d, &g_unk009cec1c, &g_unk009455fc);
    NuVecNorm(&d, &d);
    View50b7f0Vec e;
    e.y = d.y;
    e.z = d.z;
    Unk0050b6a0Set(((Unk0050b6a0Obj *)g_unk009cec64)->v, d.x, e.y, e.z, 1.0f);
    NuSpecialSetVisibility(&g_unk009cec38, 1);
    NuMtxSetIdentity(&mtx);
    NuMtxSetTranslation(&mtx, &g_unk009455fc);
    FUN_00686340(&mtx, NuAtan2D(-d.x, d.y));
    NuMtxPreRotateX(&mtx, NuAtan2D(-d.z, d.y));
    NuSpecialSetDrawMtx(&g_unk009cec38, &mtx);
    if (g_unk009cec48 <= 0.0f) {
      for (i32 i = 0; i < 8; i++) {
        View50b7f0Obj *o = (View50b7f0Obj *)Player[i];
        i32 fl = o ? o->f1fc : 0;
        if (o != 0 && (fl & 0x80) && (fl & 1) && o->b257 == 0) {
          f32 dist = NuVecXZDist(&g_unk009cec1c, &o->v80, &tmp);
          if (dist < ((View50b7f0Obj *)Player[i])->fac + g_unk009455ec &&
              MiniCutCam == 0) {
            g_unk009cec44 = g_unk00851b4c;
            g_unk009cec48 = g_unk00851400;
            g_unk009cec4c->f28 = 1.0f;
            g_unk009cec50 = g_unk009cec50 * g_unk00851528;
            FUN_00401dca();
          }
        }
      }
      void *gpos = GizmoGetPos(WorldInfo_CurrentlyActive()->gizmoSys2b0c,
                               (void *)g_unk009cec60);
      f32 dist = NuVecXZDist(&g_unk009cec1c, gpos, &tmp);
      if (dist < g_unk009455ec && MiniCutCam == 0) {
        g_unk009cec44 = g_unk00851b4c;
        g_unk009cec48 = g_unk00851400;
        g_unk009cec4c->f28 = 1.0f;
        g_unk009cec50 = g_unk009cec50 * g_unk00851528;
        FUN_00401dca();
      }
    } else {
      g_unk009cec48 = g_unk009cec48 - FRAMETIME;
    }
  } else {
    g_unk009cec44 = g_unk009cec44 - FRAMETIME;
  }
}

extern void *g_unk009cec00;
extern f32 g_unk009cec04;
extern f32 g_unk009cec08;
extern nuhspecial_s g_unk009cec2c;
extern f32 g_unk009cec80;
extern f32 g_unk009455e8;
extern f32 g_unk009455f0;
extern f32 g_unk009455f4;
// GLOBAL: LEGOBATMAN 0x009455f8
static f32 g_unk009455f8 = 0.9925f;
extern f32 g_unk00945600;
extern f32 g_unk00945604;
extern nuvec_s g_unk00945614;
extern i32 g_unk0095ff24;
extern char *g_unk009cec70;
extern char *g_unk009cec74;
void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
void InitSplinePosition(SPLINEPOS_s *position, void *spline, f32 start,
                        i32 flag);
static inline Unk0050b6a0Obj *FUN_0072afd0_Obj(void) {
  return (Unk0050b6a0Obj *)FUN_0072afd0();
}

struct Unk50af50Vec3 {
  f32 x, y, z;
};

// FUNCTION: LEGOBATMAN 0x0050af50
void EvilArctic_C_Init(WORLDINFO_s *world) {
  memset(&g_unk009cec00, 0, 0x78);
  void *path = edSpline_SplineFind(world, "lightpath");
  g_unk009cec04 = 0.0f;
  g_unk009cec00 = path;
  i32 count = *(i16 *)path;
  *(void **)&g_unk009cec0c = path;
  g_unk009cec08 = (f32)count;
  g_unk009cec44 = 0.0f;
  g_unk009cec48 = 0.0f;
  g_unk009cec50 = g_unk009455e8;
  InitSplinePosition(&g_unk009cec0c, path, 0.0f, 1);
  NuSpecialFind(world->scn140, &g_unk009cec2c, "helispot", 0);
  NuSpecialFind(world->scn140, &g_unk009cec54, "dabomb", 0);
  NuSpecialFind(world->scn140, &g_unk009cec38, "helibeam", 0);
  g_unk009cec4c = (View50b7f0Cam *)CheckGizAIMessage(gizaimessagesys,
                                                     "SpawnRappelGoons", 0);
  g_unk009cec60 =
      (void **)GizmoFindByName(world->gizmoSys2b0c, g_unk0095ff24, "ICEBREAK1");
  g_unk009cec80 = 0.0f;
  GIZMO_s *g =
      GizmoFindByName(world->gizmoSys2b0c, spinner_gizmotype_id, "spinner3");
  if (g != 0)
    g_unk009cec70 = *(char **)g;
  g = GizmoFindByName(world->gizmoSys2b0c, spinner_gizmotype_id, "spinner2");
  if (g != 0)
    g_unk009cec74 = *(char **)g;

  g_unk009cec64 = 0;
  Unk0050b6a0Obj *o = FUN_0072afd0_Obj();
  g_unk009cec64 = (u8 *)o;
  o->b5 = 1;
  ((Unk0050b6a0Obj *)g_unk009cec64)->b6 = 0;
  ((Unk0050b6a0Obj *)g_unk009cec64)->mode = 2;
  View50b7f0Vec e;
  e.y = g_unk00945600;
  e.z = g_unk00945604;
  Unk0050b6a0Set(((Unk0050b6a0Obj *)g_unk009cec64)->v10, g_unk009455fc.x, e.y,
                 e.z, 1.0f);
  Unk0050b6a0Aim((Unk0050b6a0Obj **)&g_unk009cec64,
                 *(Unk0050b6a0V3 *)&g_unk00945614, g_unk009455f8);
  o = (Unk0050b6a0Obj *)g_unk009cec64;
  o->f30 = g_unk009455f0;
  o->f34 = g_unk009455f4;

  Unk0050b6a0V3 white;
  white.x = 1.0f;
  white.y = 1.0f;
  white.z = 1.0f;
  g_unk009cec68 = 0;
  g_unk009cec68 = FUN_0072afd0_Obj();
  g_unk009cec68->b5 = 1;
  g_unk009cec68->b6 = 0;
  g_unk009cec68->mode = 2;
  if (g_unk009cec70 != 0) {
    Unk50af50Vec3 p;
    p.x = *(f32 *)(g_unk009cec70 + 0x30);
    p.y = *(f32 *)(g_unk009cec70 + 0x34);
    p.z = *(f32 *)(g_unk009cec70 + 0x38);
    Unk0050b6a0Set(g_unk009cec68->v10, p.x, p.y, p.z, 1.0f);
  }
  Unk0050b6a0Aim(&g_unk009cec68, white, g_unk00945628);
  o = g_unk009cec68;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;

  g_unk009cec6c = 0;
  g_unk009cec6c = FUN_0072afd0_Obj();
  g_unk009cec6c->b5 = 1;
  g_unk009cec6c->b6 = 0;
  g_unk009cec6c->mode = 2;
  if (g_unk009cec74 != 0) {
    Unk50af50Vec3 p;
    p.x = *(f32 *)(g_unk009cec74 + 0x30);
    p.y = *(f32 *)(g_unk009cec74 + 0x34);
    p.z = *(f32 *)(g_unk009cec74 + 0x38);
    Unk0050b6a0Set(g_unk009cec6c->v10, p.x, p.y, p.z, 1.0f);
  }
  Unk0050b6a0Aim(&g_unk009cec6c, white, g_unk00945628);
  o = g_unk009cec6c;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;
}

// FUNCTION: LEGOBATMAN 0x0050bb30
void EvilArctic_C_Update(WORLDINFO_s *world) {
  GIZMO_s *tread1 =
      GizmoFindByName(world->gizmoSys2b0c, g_unk00967aec, "qaz_tread1_elecbit");
  GIZMO_s *tread2 =
      GizmoFindByName(world->gizmoSys2b0c, g_unk00967aec, "qaz_tread2_elecbit");
  GizmoFindByName(world->gizmoSys2b0c, g_unk00967aec, "qaz_tread3_elecbit");
  GizmoFindByName(world->gizmoSys2b0c, g_unk00967aec, "qaz_tread4_elecbit");
  Unk0050b6a0();
  if (Unk005bc700(world->gizmoSys2b0c, tread1, 0, 0) &&
      Unk005bc700(world->gizmoSys2b0c, tread2, 0, 0)) {
    g_unk009cec64[4] = 1;
    Unk0050b7f0(world);
    return;
  }
  NuSpecialSetVisibility(&g_unk009cec2c, 0);
  NuSpecialSetVisibility(&g_unk009cec38, 0);
  g_unk009cec64[4] = 0;
}

struct Unk0050bc50Obj {
  u8 pad00[0x24];
  GameObject_s *obj; // 0x24
  u8 pad28[0x30 - 0x28];
  f32 f30; // 0x30
};
// GLOBAL: LEGOBATMAN 0x00936438
extern i16 g_unk00936438;
// GLOBAL: LEGOBATMAN 0x00945714
extern f32 g_unk00945714;

// FUNCTION: LEGOBATMAN 0x0050bc50
void FUN_0050bc50(Unk0050bc50Obj *p) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (p != NULL && g_unk009ca80c != 0 &&
      *(i32 *)((u8 *)world + 0x12c) == g_unk009ca80c) {
    GameObject_s *obj = p->obj;
    if (obj->type15b0 == g_unk00936438 && (obj->flags140c & 0x80000000) &&
        obj->b24c == -1) {
      p->f30 = g_unk00945714;
    }
  }
}

void FUN_00507100(void);
extern "C" void ObjHitObj(void *a, void *target, i32 damage, i32 b, i32 c,
                          i32 d);
// GLOBAL: LEGOBATMAN 0x009455e4
extern i32 g_unk009455e4;

// STUB: LEGOBATMAN 0x0050bcc0
void FUN_0050bcc0(void) {
  FUN_00507100();
  if (g_unk009455e4 < *(i8 *)(g_unk507d70_boss + 0x15c7)) {
    *(i8 *)(g_unk507d70_boss + 0x15c7) = (i8)g_unk009455e4;
  }
  for (i32 i = 0; i < *(u8 *)(g_unk507d70_boss + 0x15c6); i++) {
    if ((&g_unk009ca23c)[i] != NULL &&
        ((*(u32 *)((char *)(&g_unk009ca23c)[i] + 0xa0) & 0xa00) ||
         *(u8 *)((char *)(&g_unk009ca23c)[i] + 0x11c) == 0)) {
      ObjHitObj(0, g_unk507d70_boss, 1, 1, 1, 1);
      *(u32 *)((char *)(&g_unk009ca23c)[i] + 0xa0) &= ~0x800;
      *(u32 *)((char *)(&g_unk009ca23c)[i] + 0xa0) &= ~0x200;
      *(u8 *)((char *)(&g_unk009ca23c)[i] + 0x11c) = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005101b0
void Fairground_C_Reset(WORLDINFO_s *wi) {
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "BossFightPhase", 0);
}

// GLOBAL: LEGOBATMAN 0x009608a0
extern i32 g_unk009608a0;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x009ca84c
extern LEVELDATA_s *g_unk009ca84c;

// FUNCTION: LEGOBATMAN 0x005101e0
void Fairground_C_AlwaysUpdate(WORLDINFO_s *world) {
  if (FreePlay == 0 && g_unk009ca84c != NULL && g_unk009ca264 != NULL &&
      *(f32 *)((u8 *)g_unk009ca264 + 0x28) > 0.0f) {
    g_unk009608a0 = *(i16 *)((u8 *)g_unk009ca84c + 0x62);
  }
}

// FUNCTION: LEGOBATMAN 0x005026f0
void FortBloxHero_B_Init(WORLDINFO_s *wi) {
  g_unk009ce9f0 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_1");
  g_unk009ce9f4 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_2");
  g_unk009ce9f8 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_3");
  g_unk009ce9fc = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_4");
  NuSpecialFind(wi->scn140, &g_unk009ce960, "Coils_Lane1", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce994, "Coils_Lane2", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce7a4, "Coils_Lane3", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce8c4, "Coils_Lane4", 0);
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "InLaserRoom", 0);
}

extern char *g_unk00ab3960[8];
void FUN_00449a10(struct AISYS *system, nuvec_s *position, void *path_info,
                  nuvec_s *path_position, struct AIPATH *path);
// The original pushes a sixth argument (0xff) that the definition never reads.
typedef void (*Unk00449a10Fn)(struct AISYS *, nuvec_s *, void *, nuvec_s *,
                              struct AIPATH *, i32);

// A macro: the original reads the locator global again for every access.
#define UNK_00502810_LANE(special, locator)                                    \
  if (NuSpecialExistsFn(&special)) {                                           \
    locator->pos = *NuSpecialGetDrawPos(&special);                             \
    locator->pos.z -= 1.0;                                                     \
    locator->pos.y = GameShadow(NULL, &locator->pos, 0.2f, -1);                \
    ((Unk00449a10Fn)FUN_00449a10)((struct AISYS *)world->aiSys2bf8,            \
                                  &locator->pos, &locator->path,               \
                                  &locator->pos, NULL, 0xff);                  \
  }

// FUNCTION: LEGOBATMAN 0x00502810
void FortBloxHero_B_Update(WORLDINFO_s *world) {
  i32 count = 0;
  GameObject_s *found = NULL;
  if (g_unk009ce9f0 != NULL && g_unk009ce9f4 != NULL && g_unk009ce9f8 != NULL &&
      g_unk009ce9fc != NULL) {
    for (i32 i = 0; i < 8; ++i) {
      GameObject_s *player = (GameObject_s *)g_unk00ab3960[i];
      if (player != NULL) {
        u32 flags = player->flags1fc;
        if ((flags & 0x1000) && player->b257 == 0 && (flags & 0x80)) {
          if (++count >= 2) {
            return;
          }
          found = player;
        }
      }
    }
    if (found != NULL && g_unk009ca264 != NULL &&
        ((Unk504850Msg *)g_unk009ca264)->value == 1.0f) {
      UNK_00502810_LANE(g_unk009ce960, g_unk009ce9f0);
      UNK_00502810_LANE(g_unk009ce994, g_unk009ce9f4);
      UNK_00502810_LANE(g_unk009ce7a4, g_unk009ce9f8);
      UNK_00502810_LANE(g_unk009ce8c4, g_unk009ce9fc);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00502b60
void FortBloxHero_B_Reset(WORLDINFO_s *wi) {
  g_unk009ce9f0 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_1");
  g_unk009ce9f4 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_2");
  g_unk009ce9f8 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_3");
  g_unk009ce9fc = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_4");
  NuSpecialFind(wi->scn140, &g_unk009ce960, "Coils_Lane1", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce994, "Coils_Lane2", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce7a4, "Coils_Lane3", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce8c4, "Coils_Lane4", 0);
}

struct Unk004fdce0Bolt;
Unk004fdce0Bolt *FUN_005ebf50(char *owner, nuvec_s *pos, f32 *mtx, i32 type_id,
                              u32 hit_flags);
// GLOBAL: LEGOBATMAN 0x009ce7b0
extern Unk004fdce0Bolt *g_unk009ce7b0;
// GLOBAL: LEGOBATMAN 0x009ce7b4
extern Unk004fdce0Bolt *g_unk009ce7b4;
// GLOBAL: LEGOBATMAN 0x009ce7ec
extern nuvec_s *g_unk009ce7ec;
// GLOBAL: LEGOBATMAN 0x009ce814
extern f32 g_unk009ce814[];
// GLOBAL: LEGOBATMAN 0x00961c50
extern i32 g_unk00961c50;

// FUNCTION: LEGOBATMAN 0x00502c60
void FUN_00502c60(Unk004fdce0Bolt *bolt) {
  if (g_unk009ce7b0 != NULL && g_unk009ce7b0 == bolt && g_unk009ce7ec != NULL &&
      g_unk009ca264 != NULL && ((Unk504850Msg *)g_unk009ca264)->value == 2.0f) {
    g_unk009ce7b4 =
        FUN_005ebf50(0, g_unk009ce7ec, g_unk009ce814, g_unk00961c50, 0x10);
    ((Unk504850Msg *)g_unk009ca264)->value = 3.0f;
  }
  if (g_unk009ce7b4 != NULL && g_unk009ce7b4 == bolt && g_unk009ca264 != NULL &&
      ((Unk504850Msg *)g_unk009ca264)->value == 3.0f) {
    *(u32 *)((u8 *)g_unk009ca23c + 0xa0) |= 0x800000;
    GizmoBlowupBlowup(g_unk009ca23c, 1, 0, 1, 0, 1);
    ((Unk504850Msg *)g_unk009ca264)->value = 4.0f;
    g_unk009ce7b0 = NULL;
    g_unk009ce7b4 = NULL;
    return;
  }
  if (g_unk009ce7b0 != NULL && g_unk009ce7b0 == bolt && g_unk009ce7ec != NULL &&
      g_unk009ca268 != NULL && ((Unk504850Msg *)g_unk009ca268)->value == 2.0f) {
    g_unk009ce7b4 =
        FUN_005ebf50(0, g_unk009ce7ec, g_unk009ce814, g_unk00961c50, 0x10);
    ((Unk504850Msg *)g_unk009ca268)->value = 3.0f;
  }
  if (g_unk009ce7b4 != NULL && g_unk009ce7b4 == bolt && g_unk009ca268 != NULL &&
      ((Unk504850Msg *)g_unk009ca268)->value == 3.0f) {
    *(u32 *)((u8 *)(&g_unk009ca23c)[1] + 0xa0) |= 0x800000;
    GizmoBlowupBlowup((&g_unk009ca23c)[1], 1, 0, 1, 0, 1);
    ((Unk504850Msg *)g_unk009ca268)->value = 4.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00504100
void BotanicGardens_B_Reset(WORLDINFO_s *wi) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn((u32 *)&g_unk00aca1f8);
  g_unk009ca180 = GizmoFindByName(wi->gizmoSys2b0c, g_unk0095fb5c, "techno1");
  g_unk009ca23c = GizmoBlowUp_FindByName(wi, "bomb_dropb1");
}

extern u16 g_unk009363fc;
struct ANIMPACKET_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void GizObstacles_AddTrigger(nuvec_s *pos, i32 type);

// FUNCTION: LEGOBATMAN 0x00504160
void FUN_00504160(WORLDINFO_s *wi) {
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
    if ((u16)Obj[i].type15b0 == g_unk009363fc && Obj[i].b9db == 0x17) {
      Obj[i].process_when_deactivated = 1;
      Obj[i].b9db = -1;
    } else if ((u16)Obj[i].type15b0 == g_unk009363fc &&
               (*(u32 *)((u8 *)g_unk009ca23c + 0xa0) & 0x4000) &&
               Obj[i].b9db == 0x73 && Obj[i].s9d0 == 0xb8) {
      f32 *t =
          AnimPlaying((ANIMPACKET_s *)((u8 *)&Obj[i] + 8), Obj[i].s9d0, 1, 0);
      if (*t > 10.0f)
        NuMtxSetTranslation((numtx_s *)g_unk009ca23c,
                            (nuvec_s *)((u8 *)&Obj[i] + 0xc08));
    }
  }
  if (g_unk009ca180 != NULL) {
    u8 *o = *(u8 **)g_unk009ca180;
    if (o != NULL && wi->grabber_sys != NULL && (o[0x8b] & 1) &&
        *(i32 *)(o + 0x70) != 0)
      GizObstacles_AddTrigger((nuvec_s *)((u8 *)wi->grabber_sys + 0x58c), 0x20);
  }
}

// FUNCTION: LEGOBATMAN 0x005042e0
void FUN_005042e0(WORLDINFO_s *wi) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn((u32 *)&g_unk00aca1f8);
}

// FUNCTION: LEGOBATMAN 0x00504300
void FUN_00504300(void) {
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "Phase", 0);
  g_unk009ca268 =
      (Unk00503f10View *)CheckGizAIMessage(gizaimessagesys, "Stage", 0);
  for (i32 i = 0; i < 12; i++) {
    (&g_unk009c9fc0)[i] = NULL;
  }
}

struct Unk00504390Info {
  u8 pad00[0x18];
  i32 i18; // 0x18
};
struct Unk00504390Obj {
  u8 pad00[0x50];
  Unk00504390Info *info; // 0x50
  u8 pad54[0x9db - 0x54];
  i8 state; // 0x9db
  u8 pad9dc[0xc08 - 0x9dc];
  nuvec_s pos; // 0xc08
  u8 padc14[0x1418 - 0xc14];
  u32 flags; // 0x1418
};
struct Unk00504390Out {
  u8 pad00[0x10];
  nuvec_s pos; // 0x10
};

// FUNCTION: LEGOBATMAN 0x00504390
void FUN_00504390(Unk00504390Obj *obj, Unk00504390Out *out) {
  if (obj != NULL) {
    if (obj->info->i18 != 0) {
      out->pos = obj->pos;
    }
    if (obj->state == 0x17) {
      obj->flags |= 8;
      obj->state = -1;
    }
  }
}

char *FUN_005cab70(struct Unk005cab70Obj *obj, const char *name);
// GLOBAL: LEGOBATMAN 0x009c9fd0
extern GameObject_s *g_unk009c9fd0;

// FUNCTION: LEGOBATMAN 0x005043f0
void BotanicGardens_D_Update(WORLDINFO_s *world) {
  AILOCATOR_s *mouth1 = AIPathFindLocator(world->aiSys2bf8, "PLANTMOUTH1");
  AILOCATOR_s *mouth2 = AIPathFindLocator(world->aiSys2bf8, "PLANTMOUTH2");
  AILOCATOR_s *mouth3 = AIPathFindLocator(world->aiSys2bf8, "PLANTMOUTH3");

  if (g_unk009c9fc0 == 0 || g_unk009c9fc4 == 0 || g_unk009c9fc8 == 0) {
    g_unk009c9fc0 =
        (Unk504850Giz *)FUN_005cab70((struct Unk005cab70Obj *)world, "BOMB_A");
    g_unk009c9fc4 =
        (Unk504850Giz *)FUN_005cab70((struct Unk005cab70Obj *)world, "BOMB_B");
    g_unk009c9fc8 =
        (Unk504850Giz *)FUN_005cab70((struct Unk005cab70Obj *)world, "BOMB_C");
    GizBuildit_SetVisibility((GIZBUILDIT *)g_unk009c9fc0, 0);
    GizBuildit_SetVisibility((GIZBUILDIT *)g_unk009c9fc4, 0);
    GizBuildit_SetVisibility((GIZBUILDIT *)g_unk009c9fc8, 0);
  }

  if (g_unk009c9fd0 == 0 || g_unk009c9fd4 == 0 || g_unk009c9fd8 == 0) {
    g_unk009c9fd0 = GetNamedGameObject(world->aiSys2bf8, "Plant1");
    g_unk009c9fd4 = (char *)GetNamedGameObject(world->aiSys2bf8, "Plant2");
    g_unk009c9fd8 = GetNamedGameObject(world->aiSys2bf8, "Plant3");
  }

  FUN_00504390((Unk00504390Obj *)g_unk009c9fd0, (Unk00504390Out *)mouth1);
  FUN_00504390((Unk00504390Obj *)g_unk009c9fd4, (Unk00504390Out *)mouth2);
  FUN_00504390((Unk00504390Obj *)g_unk009c9fd8, (Unk00504390Out *)mouth3);
}

// FUNCTION: LEGOBATMAN 0x00504680
AILOCATOR_s *GetPlantLocator(char *name) {
  AILOCATOR_s *locator = NULL;
  if (NuStrICmp(name, "Plant1") == 0)
    locator =
        AIPathFindLocator(WorldInfo_CurrentlyActive()->aiSys2bf8, "SEED1");
  else if (NuStrICmp(name, "Plant2") == 0)
    locator =
        AIPathFindLocator(WorldInfo_CurrentlyActive()->aiSys2bf8, "SEED2");
  else if (NuStrICmp(name, "Plant3") == 0)
    locator =
        AIPathFindLocator(WorldInfo_CurrentlyActive()->aiSys2bf8, "SEED3");
  return locator;
}

extern u16 g_unk009363fc;
extern i32 blowup_gizmotype_id;
extern GIZMOBLOWUP_s *g_unk009ca25c;
extern char *g_unk00ab3960[8];
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
GIZMO_s *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data);

// GLOBAL: LEGOBATMAN 0x009c9fd0
extern char *g_unk507d70_boss;
extern nuvec_s g_unk009454fc;
extern f32 g_unk00945508;
extern f32 g_unk0094550c;
extern nuvec_s g_unk009ce96c;
u32 Techno_GetFlag25(void *t);
i32 Techno_FindOperator(void *target, void *pad, char **out);
#include "../nu2api/numath/nurand.h"
extern "C" void FUN_004015eb(WORLDINFO_s *w, char *op, nuvec_s *a, nuvec_s *b,
                             f32 f);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecRotateY(nuvec_s *out, nuvec_s *v, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuMtxInvLookAtY(numtx_s *m, nuvec_s *pnt);
extern "C" void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *m);
extern char g_unk009ca300[];

// GLOBAL: LEGOBATMAN 0x009c9fd4
extern char *g_unk009c9fd4;

// FUNCTION: LEGOBATMAN 0x00505020
void FortBloxVillain_A_Reset(WORLDINFO_s *world) {
  g_unk507d70_boss = (char *)GetNamedGameObject(world->aiSys2bf8, "ai_chopper");
  if (g_unk507d70_boss != NULL) {
    g_unk009ce96c = g_unk009454fc;
    NuVecRotateY(&g_unk009ce96c, &g_unk009ce96c,
                 ((GameObject_s *)g_unk507d70_boss)->u246);
    NuVecAdd(&g_unk009ce96c, &g_unk009ce96c,
             &((GameObject_s *)g_unk507d70_boss)->v80);
  }
  NuSpecialFind(world->scn140, (nuhspecial_s *)g_unk009ca300, "LightCone", 0);
  g_unk009c9fd4 = (char *)GetNamedGameObject(world->aiSys2bf8, "swatvan_1");
}

// FUNCTION: LEGOBATMAN 0x00505100
void FUN_00505100(void) {
  if (g_unk009c9fd4 != NULL && (*(u32 *)(g_unk009c9fd4 + 0x1fc) & 0x1000) &&
      *(u8 *)(g_unk009c9fd4 + 0x257) == 0) {
    char *node = (char *)AIAntinodeCreateSingleFrame(
        (NUVEC *)(g_unk009c9fd4 + 0x80), 0.35f);
    if (node != NULL) {
      *(f32 *)(node + 0x40) = *(f32 *)(node + 0xc) = 0.35f;
      *(u8 *)(node + 0x4a) = 1;
      *(f32 *)(node + 0x44) = 0.75f;
      *(f32 *)(node + 0x10) = -0.5f;
      *(f32 *)(node + 0x18) = 0.5f;
      *(i32 *)(node + 0x38) = *(u16 *)(g_unk009c9fd4 + 0x246);
      *(u64 *)(node + 0x50) = (u64)1 << *(u8 *)(g_unk009c9fd4 + 0x259);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005051d0
void FUN_005051d0(char *self) {
  nuvec_s off;
  nuvec_s tgt;
  nuvec_s pos;
  nuvec_s tmp;
  numtx_s mtx;
  nuvec_s *base;
  if (self != g_unk507d70_boss)
    return;
  f32 best = 4.0f;
  i32 idx = *(i8 *)(*(char **)(*(char **)(self + 0x54) + 0x24) + 0x1f0);
  if (idx != -1 && *(i32 *)(*(char **)(self + 0x50) + idx * 4 + 0x14) != 0) {
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = -2.0f;
    base = (nuvec_s *)(self + idx * 64 + 0xbc8);
    NuVecMtxRotate(&off, &off, (numtx_s *)(self + idx * 64 + 0xb98));
  } else {
    off = g_unk009454fc;
    base = (nuvec_s *)(self + 0x80);
    NuVecRotateY(&off, &off, *(u16 *)(self + 0x246));
  }
  NuVecAdd(&off, &off, base);
  if (Techno_GetFlag25(self) != 0) {
    g_unk009ce96c = off;
    char *op;
    if (Techno_FindOperator(self, 0, &op) != 0 &&
        *(i32 *)(self + 0x1298) != -1) {
      char *q;
      if (*(i32 *)(op + 0x9bc) != 0) {
        q = *(char **)(op + 0x9bc);
        nuvec_s *src = (nuvec_s *)(q + 0x50);
        tgt = *src;
        tgt.y = g_unk00945508 + tgt.y;
        switch (qrand() / 0x4000) {
        case 0:
          tgt.x = g_unk0094550c + tgt.x;
          break;
        case 1:
          tgt.x = tgt.x - g_unk0094550c;
          break;
        case 2:
          tgt.z = g_unk0094550c + tgt.z;
          break;
        case 3:
          tgt.z = tgt.z - g_unk0094550c;
          break;
        }
      } else {
        tgt = *(nuvec_s *)(op + 0x190);
      }
      pos = *(nuvec_s *)(self + 0x80);
      if (*(u8 *)(self + 0x254) != 0) {
        i32 i2 = *(i8 *)(*(char **)(*(char **)(self + 0x54) + 0x24) + 0x21a);
        if (i2 != -1 &&
            *(i32 *)(*(char **)(self + 0x50) + i2 * 4 + 0x14) != 0) {
          pos = *(nuvec_s *)(self + i2 * 64 + 0xbc8);
          tmp.x = 0.0f;
          tmp.y = 0.2f;
          tmp.z = 0.0f;
          NuVecMtxRotate(&tmp, &tmp, (numtx_s *)(self + i2 * 64 + 0xb98));
          NuVecAdd(&pos, &pos, &tmp);
        }
      }
      FUN_004015eb(WORLD, op, &tgt, &pos, 0.0f);
    }
  } else {
    for (char **pp = g_unk00ab3960; (i32)pp < (i32)(g_unk00ab3960 + 2); pp++) {
      char *p = *pp;
      if (p != 0) {
        u32 fl = *(u32 *)(p + 0x1fc);
        if ((fl & 0x80) && (fl & 0x1000) && *(f32 *)(p + 0x60) < 2.0f) {
          f32 d = NuVecXZDistSqr((nuvec_s *)(self + 0x80),
                                 (nuvec_s *)(p + 0x80), 0);
          if (d < best) {
            best = d;
            off = *(nuvec_s *)(*pp + 0x80);
            *(u32 *)(*(char **)(self + 0x112c) + 8) |= g_unk0095f72c;
            *(nuvec_s *)(self + 0x1108) = g_unk009ce96c;
            *(u32 *)(self + 0x130c) |= 0x1000;
          }
        }
      }
    }
    SeekVec(&g_unk009ce96c, &g_unk009ce96c, &off, 5.0f);
  }
  *(nuvec_s **)(self + 0x12c4) = &g_unk009ce96c;
  if (NuSpecialExistsFn((nuhspecial_s *)g_unk009ca300)) {
    NuMtxSetTranslation(&mtx, base);
    NuMtxInvLookAtY(&mtx, &g_unk009ce96c);
    NuSpecialSetDrawMtx((nuhspecial_s *)g_unk009ca300, &mtx);
  }
}

// FUNCTION: LEGOBATMAN 0x005056d0
void FUN_005056d0(void) {
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
    if (Obj[i].type15b0 == (i16)g_unk009363fc && Obj[i].b9db == 0x17) {
      Obj[i].flags1418 |= 8;
      Obj[i].b9db = -1;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00505750
void BotanicVillain_B_Update(WORLDINFO_s *world) {
  GIZMOBLOWUP_s *blowup = GizmoBlowUp_FindByName(world, "botanicBarrier1");
  if (blowup != NULL &&
      GizmoGetOutput(
          world->gizmoSys2b0c,
          GizmoFindByData(world->gizmoSys2b0c, blowup_gizmotype_id, blowup), 0,
          0) == 0) {
    for (char **pp = g_unk00ab3960; (i32)pp < (i32)(g_unk00ab3960 + 8); pp++) {
      char *p = *pp;
      if (p != NULL && *(u16 *)(p + 0x15b0) == g_unk009363fc &&
          *(u8 *)(p + 0x257) == 0 && (*(u32 *)(p + 0x1fc) & 0x1000) &&
          (*(u32 *)(*(char **)(p + 0x112c) + 4) & g_unk0095f72c)) {
        f32 dist;
        nuvec_s dir;
        nuvec_s d;
        dist = NuVecDist((nuvec_s *)((char *)blowup + 0x58),
                         (nuvec_s *)(p + 0x80), &d);
        dir.x = NuSinApprox(*(u16 *)(*pp + 0x5a));
        dir.z = NuSinApprox(*(u16 *)(*pp + 0x5a) + 0x4000);
        dir.y = 0.0f;
        if (dist < *(f32 *)((char *)blowup + 0xb4) &&
            NuVecDot(&dir, &d) > 0.0f) {
          GizmoBlowupBlowup(blowup, 3, 0, 0, 0, 0);
          break;
        }
      }
    }
  }
  GIZMOBLOWUP_s **bp = &g_unk009ca23c;
  do {
    if (*bp != NULL && GizmoGetOutput(world->gizmoSys2b0c,
                                      GizmoFindByData(world->gizmoSys2b0c,
                                                      blowup_gizmotype_id, *bp),
                                      0, 0) == 0) {
      for (char **pp = g_unk00ab3960; (i32)pp < (i32)(g_unk00ab3960 + 8);
           pp++) {
        char *p = *pp;
        if (p != NULL && *(u16 *)(p + 0x15b0) == g_unk009363fc &&
            *(u8 *)(p + 0x257) == 0 && (*(u32 *)(p + 0x1fc) & 0x1000) &&
            (*(u32 *)(*(char **)(p + 0x112c) + 4) & g_unk0095f72c)) {
          f32 dist;
          nuvec_s dir;
          nuvec_s d;
          dist = NuVecDist((nuvec_s *)((char *)*bp + 0x58),
                           (nuvec_s *)(p + 0x80), &d);
          dir.x = NuSinApprox(*(u16 *)(*pp + 0x5a));
          dir.z = NuSinApprox(*(u16 *)(*pp + 0x5a) + 0x4000);
          dir.y = 0.0f;
          if (dist - *(f32 *)(*pp + 0x1530) < *(f32 *)((char *)*bp + 0xb4) &&
              NuVecDot(&dir, &d) > 0.0f) {
            GizmoBlowupBlowup(*bp, 3, 0, 0, 0, 0);
            break;
          }
        }
      }
    }
    bp++;
  } while ((i32)bp <= (i32)&g_unk009ca25c);
}

struct CABLE_s;
// GLOBAL: LEGOBATMAN 0x009ce8e0
extern nuvec_s g_unk009ce8e0;
// GLOBAL: LEGOBATMAN 0x009ce8d0
extern f32 g_unk009ce8d0;
// GLOBAL: LEGOBATMAN 0x009ce9d0
extern f32 g_unk009ce9d0;
// GLOBAL: LEGOBATMAN 0x009ce9d4
extern f32 g_unk009ce9d4;
// GLOBAL: LEGOBATMAN 0x009ce9d8
extern f32 g_unk009ce9d8;
// GLOBAL: LEGOBATMAN 0x009ce858
extern GameObject_s *g_unk009ce858;
// GLOBAL: LEGOBATMAN 0x00936444
extern u16 g_unk00936444;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x009623cc
extern u32 g_unk009623cc[];
// GLOBAL: LEGOBATMAN 0x0085e144
extern f32 g_unk0085e144[];
// GLOBAL: LEGOBATMAN 0x0085e154
extern f32 g_unk0085e154[];
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;
void FUN_00416380(CABLE_s *c);
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void KillGameObject(GameObject_s *obj, i32 a, i32 b);
void FUN_004cc1e0(GameObject_s *obj, u32 flags, f32 f);
i32 FUN_004fb660(GameObject_s *object, i32 alt);
struct nuinstanim_s;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
void NuMtxTranslate(f32 *m, void *v);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 speed);
i32 FUN_0073c990(f64 v);

// FUNCTION: LEGOBATMAN 0x00505aa0
void BotanicVillain_B_Reset(WORLDINFO_s *wi) {
  g_unk009ca23c = GizmoBlowUp_FindByName(wi, "tree21");
  (&g_unk009ca23c)[1] = GizmoBlowUp_FindByName(wi, "tree22");
  (&g_unk009ca23c)[2] = GizmoBlowUp_FindByName(wi, "tree24");
  (&g_unk009ca23c)[3] = GizmoBlowUp_FindByName(wi, "tree25");
  (&g_unk009ca23c)[4] = GizmoBlowUp_FindByName(wi, "tree26");
  (&g_unk009ca23c)[5] = GizmoBlowUp_FindByName(wi, "tree27");
  (&g_unk009ca23c)[6] = GizmoBlowUp_FindByName(wi, "tree28");
  (&g_unk009ca23c)[7] = GizmoBlowUp_FindByName(wi, "tree29");
  (&g_unk009ca23c)[8] = GizmoBlowUp_FindByName(wi, "tree210");
}

// STUB: LEGOBATMAN 0x00505b70
void FUN_00505b70() {
  nuvec_s dpos;
  char *pl = (char *)Obj;
  i32 b = 0;
  i32 j;
  if (NuSpecialExistsFn(&g_unk009ce908)) {
    dpos = *NuSpecialGetDrawPos(&g_unk009ce908);
  }
  if (HIGHGAMEOBJECT > 0) {
    do {
      if (pl != NULL && (*(u32 *)(pl + 0x1fc) & 1) &&
          (*(u32 *)(pl + 0x1fc) & 0x1000) && *(u8 *)(pl + 0x257) == 0) {
        u16 ty = *(u16 *)(pl + 0x15b0);
        if (ty == g_unk0093644c ||
            (ty == (u16)g_unk009364a0 && *(u8 *)(pl + 0x24c) == 0xff)) {
          j = 0;
          while (j < g_unk009ce9ec) {
            if (((char **)g_unk009ce870)[j * 2] == pl) {
              break;
            }
            j++;
          }
          if (j < g_unk009ce9ec) {
            char *o = ((char **)g_unk009ce870)[j * 2];
            if (*(u32 *)(o + 0x1414) & 0x1000) {
              *(u16 *)(o + 0x9d0) = 0x42;
            }
            o = ((char **)g_unk009ce870)[j * 2];
            if (*(i8 *)(o + 0x15c7) <= 0) {
              u8 st = *(u8 *)(o + 0x9db);
              if (st != 0x17 && st != 0x34) {
                DeactivatePlayer((GameObject_s *)o, g_unk00851344,
                                 (GameObject_s *)pl);
              }
            }
            o = ((char **)g_unk009ce870)[j * 2];
            if (*(i8 *)(o + 0x15c7) <= 0 && NuSpecialExistsFn(&g_unk009ce914) &&
                NuSpecialExistsFn(&g_unk009ce908) && g_unk009ce8f0 < 2 &&
                !NuSpecialGetVisibilityFn(&g_unk009ce914)) {
              NuSpecialSetVisibility(&g_unk009ce914, 1);
              f32 *src =
                  (f32 *)((char *)NuSpecialGetInstAnim(&g_unk009ce908) + 0x4c);
              *(f32 *)((char *)NuSpecialGetInstAnim(&g_unk009ce914) + 0x4c) =
                  *src;
            }
          } else {
            ((char **)g_unk009ce870)[g_unk009ce9ec * 2] = pl;
            *(u32 *)(pl + 0x1418) |= 0x200;
            g_unk009ce9ec++;
          }
        }
        char *child = *(char **)(pl + 0x157c);
        if (child != NULL && *(char **)(child + 4) != NULL) {
          char *c4 = *(char **)(child + 4);
          if (*(u16 *)(c4 + 0x15b0) == (u16)g_unk009364a0 &&
              *(u8 *)(c4 + 0x9db) != 0x17) {
            FUN_00416380((CABLE_s *)child);
          }
        }
        if (*(char **)(pl + 0x157c) != NULL && 0.5f < *(f32 *)(pl + 0x1254)) {
          for (j = 0; j < g_unk009ce9ec; j++) {
            char *ch = *(char **)(pl + 0x157c);
            if (ch != NULL &&
                *(char **)(ch + 4) == ((char **)g_unk009ce870)[j * 2]) {
              char *c4 = *(char **)(ch + 4);
              bool set = false;
              if (*(u16 *)(pl + 0x15b0) == g_unk00936444 &&
                  *(u8 *)(pl + 0x24d) != 0) {
                i8 al = *(i8 *)(pl + 0x251);
                if (al < 0 || al >= 0x20 || !(g_unk009623cc[al * 7] & 0x200)) {
                  set = true;
                }
              }
              *(char **)(*(char **)(c4 + 4) + 0xe4) = set ? pl : NULL;
              g_unk009ce858 = (GameObject_s *)pl;
              StreetsChase_VanParticles(((char **)g_unk009ce870)[j * 2], 4);
              StreetsChase_VanParticles(((char **)g_unk009ce870)[j * 2], 5);
              StreetsChase_VanParticles(((char **)g_unk009ce870)[j * 2], 6);
            }
          }
        }
      }
      b++;
      pl += 0x1648;
    } while (b < HIGHGAMEOBJECT);
  }
  char *p7 = (char *)g_unk009ce7a0;
  if (p7 == NULL) {
    return;
  }
  g_unk009ce8d4 = 0.0f;
  g_unk009ce8d8 = 0.0f;
  g_unk009ce8dc = 0.0f;
  i32 s = g_unk009ce990;
  if (g_unk009ce8f0 == 0) {
    if (s == 0) {
      *(u16 *)(p7 + 0x5a) = 0;
    } else if (s == 2) {
      *(u16 *)(p7 + 0x5a) = 0x4000;
    } else if (s == 3) {
      *(u16 *)(p7 + 0x5a) = 0x8000;
    }
    if (g_unk009ce8ec < 0) {
      for (j = 0; j < g_unk009ce9ec; j++) {
        char *o = ((char **)g_unk009ce870)[j * 2];
        if (o != NULL && *(u8 *)(o + 0x9db) == 0x17) {
          f32 dz = *(f32 *)(o + 0x88) - *(f32 *)((char *)&g_unk009ce978 + 8);
          f32 dx = *(f32 *)(o + 0x80) - g_unk009ce978.x;
          f32 r = *(f32 *)(o + 0x1dc);
          f32 lim = (dx * r + dz * r) * (dx * r + dz * r) + 1.96f;
          f32 d2 = dx * dx + dz * dz;
          if (lim > d2) {
            g_unk009ce904 = 0.0f;
            if (g_unk009ce858 != NULL &&
                *(char **)((char *)g_unk009ce858 + 0x157c) != NULL) {
              FUN_00416380(
                  (CABLE_s *)*(char **)((char *)g_unk009ce858 + 0x157c));
            }
            o = ((char **)g_unk009ce870)[j * 2];
            u16 ty = *(u16 *)(o + 0x15b0);
            if (ty == g_unk0093644c && !(*(u32 *)(o + 0x1414) & 0x1000)) {
              FUN_004cc1e0(g_unk009ce7a0, g_unk0095f730, 0.5f);
              g_unk009ce8f0++;
              g_unk009ce8ec = j;
            } else if (ty == (u16)g_unk009364a0 && *(u8 *)(o + 0x9db) == 0x17) {
              *(u32 *)(*(char **)(p7 + 0x112c) + 8) |= g_unk0095f730;
              o = ((char **)g_unk009ce870)[j * 2];
              *(f32 *)(o + 0x70) = 0.0f;
              *(f32 *)(o + 0x68) = 0.0f;
              *(f32 *)(o + 0x6c) = 0.0f;
              *(char **)(*(char **)(p7 + 4) + 0xe4) =
                  ((char **)g_unk009ce870)[j * 2];
              FUN_004fb660(g_unk009ce7a0, 0);
            }
            if (*(u32 *)(((char **)g_unk009ce870)[j * 2] + 0x1414) & 0x1000) {
              *(u16 *)(pl + 0x9d0) = (u16)(j + 0x43);
            }
            *(f32 *)((char *)g_unk009ce984 + 0x28) = 1.0f;
          }
        }
      }
    }
  }
  switch (g_unk009ce8f0) {
  case 1:
    g_unk009ce904 = g_unk009ce904 + FRAMETIME;
    g_unk009ce8d8 = g_unk009ce904 / 2.5 * -4.0;
    if (!(g_unk009ce904 < 2.5f)) {
      g_unk009ce904 = 0.0f;
      g_unk009ce8d8 = -4.0f;
      if (g_unk009ce8ec >= 0) {
        char *o = ((char **)g_unk009ce870)[g_unk009ce8ec * 2];
        *(u32 *)(o + 0x140c) |= 0x400000;
        o = ((char **)g_unk009ce870)[g_unk009ce8ec * 2];
        *(u32 *)(o + 0x1410) |= 8;
        NuMtxGetTranslation(&g_unk009ce9a0, &g_unk009ce8e0);
        NuVecAdd(&g_unk009ce8e0, &g_unk009ce8e0, (nuvec_s *)&g_unk009ce8d4);
        NuVecSub(
            &g_unk009ce8e0,
            (nuvec_s *)(((char **)g_unk009ce870)[g_unk009ce8ec * 2] + 0x80),
            &g_unk009ce8e0);
        g_unk009ce8e0.y = g_unk009ce8e0.y - (f64)-3.7f;
        p7 = (char *)g_unk009ce7a0;
      }
      char *c = *(char **)(p7 + 0x157c);
      if (c != NULL && *(char **)(c + 4) != NULL &&
          (*(u32 *)(*(char **)(c + 4) + 0x1414) & 0x1000)) {
        g_unk009ce8f0++;
      }
    }
    break;
  case 2:
    g_unk009ce904 = g_unk009ce904 + FRAMETIME;
    g_unk009ce8d8 = -4.0 - g_unk009ce904 / 2.5 * -4.0;
    if (!(g_unk009ce904 < 2.5f)) {
      g_unk009ce904 = 0.0f;
      g_unk009ce8d8 = 0.0f;
      if (NuSpecialExistsFn(&g_unk009ce914)) {
        NuSpecialSetVisibility(&g_unk009ce914, 0);
      }
      g_unk009ce8f0++;
    }
    break;
  case 3: {
    g_unk009ce904 = g_unk009ce904 + FRAMETIME;
    f32 t = g_unk009ce904 / 5.0;
    g_unk009ce8d4 = g_unk0085e144[s] * t;
    g_unk009ce8dc = t * g_unk0085e154[s];
    if (1.0f <= g_unk009ce904) {
      *(u16 *)(p7 + 0x5a) = (s == 0) ? 0x4000 : 0;
    } else if (s == 0) {
      *(u16 *)(p7 + 0x5a) = (u16)(i32)(g_unk009ce904 * 16384.0);
    } else {
      *(u16 *)(p7 + 0x5a) = (u16)(i32)((1.0f - g_unk009ce904) * 16384.0);
    }
    if (!(5.0f > g_unk009ce904)) {
      g_unk009ce8f0++;
      g_unk009ce904 = 0.0f;
      g_unk009ce8d4 = g_unk0085e144[s];
      g_unk009ce8dc = g_unk0085e154[s];
      if (g_unk009ce8ec >= 0) {
        *(u16 *)(p7 + 0x5a) = 0xc000;
        FUN_00416380((CABLE_s *)*(char **)(p7 + 0x157c));
        KillGameObject(
            (GameObject_s *)((char **)g_unk009ce870)[g_unk009ce8ec * 2], 2, 0);
        g_unk009ce874[g_unk009ce8ec * 2 - g_unk009ce8ec].flag = 1;
        g_unk009ce8f4++;
        i32 cnt = g_unk009ce8f4;
        g_unk009ce8ec = -1;
        if (cnt == g_unk009ce9ec) {
          NuSpecialSetVisibility(&g_unk009ce9e0, 0);
          if (g_unk009ce8c0 != NULL) {
            *(f32 *)((char *)g_unk009ce8c0 + 0x28) = 1.0f;
          }
        }
      }
    }
    break;
  }
  case 4: {
    *(u16 *)(p7 + 0x5a) = (s != 0) ? 0x8000 : 0xc000;
    g_unk009ce904 = g_unk009ce904 + FRAMETIME;
    f32 t = g_unk009ce904 / 5.0;
    g_unk009ce8d4 = g_unk0085e144[s] - t * g_unk0085e144[s];
    g_unk009ce8dc = g_unk0085e154[s] - t * g_unk0085e154[s];
    if (!(g_unk009ce904 < 5.0f)) {
      g_unk009ce904 = 0.0f;
      g_unk009ce8f0 = 0;
      g_unk009ce8d4 = 0.0f;
      g_unk009ce8dc = 0.0f;
    }
    break;
  }
  default:
    break;
  }

  {
    numtx_s m = g_unk009ce9a0;
    NuMtxTranslate((f32 *)&m, &g_unk009ce8d4);
    NuSpecialSetDrawMtx(&g_unk009ce908, &m);
    ((f32 *)&m)[12] = dpos.x;
    ((f32 *)&m)[13] = dpos.y - 0.2f;
    ((f32 *)&m)[14] = dpos.z;
    p7 = (char *)g_unk009ce7a0;
    NuMtxGetTranslation(&m, (nuvec_s *)(p7 + 0x80));
    *(u32 *)(p7 + 0x5c) = *(u32 *)(p7 + 0x80);
    *(u32 *)(p7 + 0x60) = *(u32 *)(p7 + 0x84);
    *(u32 *)(p7 + 0x64) = *(u32 *)(p7 + 0x88);
    *(u32 *)(p7 + 0x3dc) = *(u32 *)(p7 + 0x80);
    *(u32 *)(p7 + 0x3e0) = *(u32 *)(p7 + 0x84);
    *(u32 *)(p7 + 0x3e4) = *(u32 *)(p7 + 0x88);
    char *ch = *(char **)(p7 + 0x157c);
    if (ch != NULL && *(u8 *)(ch + 0x1f7) != 0) {
      *(u32 *)(ch + 0x20) = *(u32 *)(p7 + 0x80);
      *(u32 *)(ch + 0x24) = *(u32 *)(p7 + 0x84);
      *(u32 *)(ch + 0x28) = *(u32 *)(p7 + 0x88);
    }
    if (g_unk009ce8f0 != 3 || 1.0f < g_unk009ce904) {
      *(u32 *)(p7 + 0x1608) = *(u32 *)(p7 + 0x80);
      *(u32 *)(p7 + 0x160c) = *(u32 *)(p7 + 0x84);
      *(u32 *)(p7 + 0x1610) = *(u32 *)(p7 + 0x88);
    }
  }
  {
    numtx_s m = g_unk009ce920;
    ((f32 *)&m)[12] = g_unk009ce9d0;
    ((f32 *)&m)[13] = g_unk009ce9d4 - (f64)3.7f;
    ((f32 *)&m)[14] = g_unk009ce9d8;
    NuMtxTranslate((f32 *)&m, &g_unk009ce8d4);
    NuSpecialSetDrawMtx(&g_unk009ce8f8, &m);
    if (g_unk009ce8ec < 0) {
      return;
    }
    if (g_unk009ce8f0 >= 2) {
      nuvec_s t;
      NuMtxTranslate((f32 *)&m, &g_unk009ce8e0);
      t.x = ((f32 *)&m)[14];
      t.y = 0.5f;
      t.z = ((f32 *)&m)[15];
      char *o = ((char **)g_unk009ce870)[g_unk009ce8ec * 2];
      SeekVec((nuvec_s *)(o + 0x5c), (nuvec_s *)(o + 0x5c), &t, 1.0f);
      i32 e = g_unk009ce8ec;
      *(f32 *)(((char **)g_unk009ce870)[e * 2] + 0x70) = 0.0f;
      *(f32 *)(((char **)g_unk009ce870)[e * 2] + 0x68) = 0.0f;
      *(u32 *)(((char **)g_unk009ce870)[e * 2] + 0x1414) &= 0xffdfffff;
      *(u32 *)(((char **)g_unk009ce870)[e * 2] + 0x1418) |= 0x10000;
      g_unk009ce8d0 = g_unk009ce8d0 + FRAMETIME;
      char *q = ((char **)g_unk009ce870)[e * 2];
      *(f32 *)(q + 0x5c) =
          NuSinApprox(FUN_0073c990(g_unk009ce8d0 * 1.884955644607544 *
                                   10430.3779296875)) *
              0.05f +
          *(f32 *)(q + 0x5c);
      q = ((char **)g_unk009ce870)[e * 2];
      f64 z = *(f32 *)(q + 0x64);
      *(f32 *)(q + 0x64) =
          z -
          NuSinApprox(0x4000 - FUN_0073c990(g_unk009ce8d0 * 1.884955644607544 *
                                            -10430.3779296875)) *
              0.05f;
      q = ((char **)g_unk009ce870)[e * 2];
      *(nuvec_s *)(q + 0x80) = *(nuvec_s *)(q + 0x5c);
      char *c2 = *(char **)(g_unk009ce7a0 ? (char *)g_unk009ce7a0 + 0x157c
                                          : (char *)0);
      *(nuvec_s *)(c2 + 0x14) = *(nuvec_s *)(q + 0x80);
      *(nuvec_s *)(q + 0x3dc) = *(nuvec_s *)(c2 + 0x14);
      *(nuvec_s *)(q + 0x1608) = *(nuvec_s *)(q + 0x3dc);
    } else {
      char *q = ((char **)g_unk009ce870)[g_unk009ce8ec * 2];
      if (*(u16 *)(q + 0x15b0) == g_unk0093644c) {
        *(f32 *)(q + 0x70) = 0.0f;
        *(f32 *)(q + 0x68) = 0.0f;
        *(f32 *)(q + 0x6c) = 0.0f;
      }
    }
  }
}

extern GameObject_s *player;
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x009364ec
extern u16 g_unk009364ec;
// GLOBAL: LEGOBATMAN 0x009364f0
extern u16 g_unk009364f0;

#define UNK_PADCHECK(obj, msg, id)                                             \
  if (obj != NULL && msg != NULL && ((Unk504850Msg *)msg)->value != 0.0f) {    \
    if (((Unk504850Msg *)msg)->value == 1.0f && (u16)player->type15b0 == id)   \
      obj->flags &= 0xffffbfff;                                                \
    if (((Unk504850Msg *)msg)->value == 2.0f && (u16)player2->type15b0 == id)  \
      obj->flags &= 0xffffbfff;                                                \
  }

// FUNCTION: LEGOBATMAN 0x00506af0
void FUN_00506af0(void) {
  UNK_PADCHECK(g_fa0, g_unk009ca264, g_unk009364f0);
  UNK_PADCHECK(g_fa1, g_unk009ca268, g_unk009364ec);
  FUN_00505b70();
}

// GLOBAL: LEGOBATMAN 0x009ce864
extern nuvec_s g_unk009ce864;

struct Unk00506c50Anim {
  u8 pad0[0x4c];
  f32 f4c;
};

// FUNCTION: LEGOBATMAN 0x00506c50
void FUN_00506c50(void) {
  Unk00504390Out *out = (Unk00504390Out *)g_unk009ce988;
  if (out != NULL && g_unk009ce98c != NULL) {
    g_unk009ce864 = *(nuvec_s *)((u8 *)g_unk009ce98c + 0xc08);
    if (g_unk009ce864.z != 0.0f && g_unk009ce864.x != 0.0f) {
      out->pos = g_unk009ce864;
    }
  }
  if (g_unk009ce98c != NULL) {
    if (*((u8 *)g_unk009ce98c + 0x257) == 0) {
      if (g_unk009ca264 != NULL &&
          ((Unk504850Msg *)g_unk009ca264)->value <= 0.0f &&
          g_unk009ce98c->b9db != 0x17) {
        DeactivatePlayer(g_unk009ce98c, 15.0f, 0);
        if (NuSpecialExistsFn(&g_unk009ce914) &&
            NuSpecialExistsFn(&g_unk009ce908) &&
            !NuSpecialGetVisibilityFn(&g_unk009ce914)) {
          NuSpecialSetVisibility(&g_unk009ce914, 1);
          ((Unk00506c50Anim *)NuSpecialGetInstAnim(&g_unk009ce914))->f4c =
              ((Unk00506c50Anim *)NuSpecialGetInstAnim(&g_unk009ce908))->f4c;
        }
      }
      if (g_unk009ce98c->b9db == 0x17) {
        ((Unk504850Msg *)g_unk009ca264)->value = 15.0f;
        StreetsChase_VanParticles((char *)g_unk009ce98c, 0);
        StreetsChase_VanParticles((char *)g_unk009ce98c, 4);
        StreetsChase_VanParticles((char *)g_unk009ce98c, 5);
      } else if (NuSpecialGetVisibilityFn(&g_unk009ce914)) {
        NuSpecialSetVisibility(&g_unk009ce914, 0);
      }
    }
  } else {
    g_unk009ce98c = FindGameObject(g_unk009364a0, 1, 0, 0, 0);
  }
  FUN_00505b70();
}

#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "leveldata_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00500e50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00500e80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00500ea0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x005010a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005025a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00502660
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00512750
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// GLOBAL: LEGOBATMAN 0x00aca8a4
i32 LEVELCOUNT;

// GLOBAL: LEGOBATMAN 0x00aca894
LEVELDATA *LDataList = 0;

typedef struct MENU_s {
  u32 pad0[0x94 / 4];
  f32 draw_x; // 0x94
} MENU;

// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00aca81c
extern i32 PauseMenus_Align;
// GLOBAL: LEGOBATMAN 0x00aca820
extern f32 PauseMenus_X;
// GLOBAL: LEGOBATMAN 0x00ad735c
extern i32 dme_align;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern u8 MenuA;

void DrawMenuEntryEx(MENU *menu, char *text, i32 alpha);

// GLOBAL: LEGOBATMAN 0x00960048
extern i32 g_unk00960048; // gizmo type id of levers

class InteractiveDisplayBase {
public:
  void InitializePerm(char *name, variptr_u *buffer, variptr_u *buffer_end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
};

struct ANIMPACKET_s {
  u8 pad[0x48];
};

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

struct numtl_s;
class DynamicMaterialManager {
public:
  static i32 IsDynamicMaterial(numtl_s *mtl);
  void *GetMaterial(char const *a, char const *b, int c);
};

// GLOBAL: LEGOBATMAN 0x00ad2af8
extern DynamicMaterialManager g_dynamicMaterialManager;
// GLOBAL: LEGOBATMAN 0x00960684
extern u8 g_unk00960684[];
// GLOBAL: LEGOBATMAN 0x0096068c
extern u8 g_unk0096068c[];

class SecurityCamera : public InteractiveDisplayBase {
public:
  // GLOBAL: LEGOBATMAN 0x00945bf4
  static f32 m_noFocusCameraTime;

  enum SecurityCameraType {};
  void ActivateLevel(WORLDINFO_s *world);
  void InitializeLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  void Update(f32 dt);
  static i32 AllowPlayerDropOut();
  static f32 FUN_00512f20();
  static i32 AreVillainLevelsAvailable();
  void InitializePerm(SecurityCameraType type, variptr_u *buffer,
                      variptr_u *buffer_end);

  u8 pad0[0x10];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  nuhspecial_s screen;        // 0x090
  u8 pad09c[0x23c - 0x9c];
  char background_name[0x40]; // 0x23c
  char frame_name[0x40];      // 0x27c
  u8 pad2bc[0x340 - 0x2bc];
  ANIMPACKET_s anim340; // 0x340
  ANIMPACKET_s anim388; // 0x388
  u8 *p3d0;             // 0x3d0
  void *p3d4;
  void *p3d8;
  void *p3dc;
  void *p3e0;
  f32 f3e4;     // 0x3e4
  f32 f3e8;     // 0x3e8
  i32 kind;     // 0x3ec, 1 = hologram
  void *mtl3f0; // 0x3f0
  void *mtl3f4; // 0x3f4
  u8 b3f8;      // 0x3f8
  u8 pad3f9[3];
  GIZMO_s *lever; // 0x3fc
  i32 i400;       // 0x400
};

struct VuVector {
  f32 x, y, z, w;
};

struct __declspec(align(16)) VuMtx {
  f32 m[12];
  f32 t[4]; // 0x30

  void SetTranslation(const VuVector &v);
  void FUN_00512c00(const VuVector &v);
  VuMtx FUN_00512c90(const VuMtx &b) const;
  void FUN_00512c30(i32 *rot);
  VuMtx &FUN_00512c50(const VuMtx &b);
  VuMtx &FUN_00512c70(const VuMtx &b);
  void FUN_005133e0();
  void FUN_00516690();
};

// FUNCTION: LEGOBATMAN 0x00512830
static void FUN_00512830(f32 *m, i32 *rot) {
  f32 c0 = NuSinApprox(rot[0] + 0x4000);
  f32 s0 = NuSinApprox(rot[0]);
  f32 c1 = NuSinApprox(rot[1] + 0x4000);
  f32 s1 = NuSinApprox(rot[1]);
  f32 c2 = NuSinApprox(rot[2] + 0x4000);
  f32 s2 = NuSinApprox(rot[2]);
  m[0] = c1 * c2;
  m[1] = c1 * s2;
  m[2] = -s1;
  volatile f32 t7 = m[7];
  f64 s0s1 = s0 * s1;
  m[4] = s0s1 * c2 - c0 * s2;
  m[5] = c0 * c2 + s2 * s0s1;
  m[6] = s0 * c1;
  m[7] = t7;
  volatile f32 t11 = m[11];
  m[8] = c2 * (s1 * c0) + s2 * s0;
  m[9] = s2 * (s1 * c0) - s0 * c2;
  m[10] = c1 * c0;
  m[11] = t11;
}

// FUNCTION: LEGOBATMAN 0x00512980
static __declspec(noinline) void FUN_00512980(f32 *dst, const f32 *src) {
  dst[0] = src[0];
  dst[5] = src[1];
  dst[10] = src[2];
  dst[15] = src[3];
}

// Keeps FUN_00512980 alive and static until its caller is in this file.
void Unk_InlineUser_00512980(f32 *m, const f32 *v) { FUN_00512980(m, v); }

// FUNCTION: LEGOBATMAN 0x005129a0
static void FUN_005129a0(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

// FUNCTION: LEGOBATMAN 0x00512bd0
void VuMtx::SetTranslation(const VuVector &v) {
  const f32 *src = &v.x;
  for (int i = 0; i < 4; i++) {
    t[i] = src[i];
  }
  t[3] = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00512c00
void VuMtx::FUN_00512c00(const VuVector &v) {
  m[0] = v.x;
  m[5] = v.y;
  m[10] = v.z;
  t[3] = v.w;
}

// FUNCTION: LEGOBATMAN 0x00512c30
void VuMtx::FUN_00512c30(i32 *rot) { FUN_00512830(m, rot); }

// FUNCTION: LEGOBATMAN 0x00512c50
VuMtx &VuMtx::FUN_00512c50(const VuMtx &b) {
  NuMtxCopyInline(m, (f32 *)b.m);
  return *this;
}

struct Unk00512e70 {
  char pad0[0x27c];
  char name[1];
  void SetName(const char *s);
};

struct numtl_s;
struct Unk00512cf0Mtl {
  char pad0[0x54];
  f32 r;
  f32 g;
  f32 b;
};

static void FUN_005129a0(f32 *dst, f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x00512c70
VuMtx &VuMtx::FUN_00512c70(const VuMtx &b) {
  FUN_005129a0(m, m, (f32 *)b.m);
  return *this;
}

// FUNCTION: LEGOBATMAN 0x00512c90
VuMtx VuMtx::FUN_00512c90(const VuMtx &b) const {
  VuMtx r;
  FUN_005129a0(r.m, (f32 *)m, (f32 *)b.m);
  return r;
}

// FUNCTION: LEGOBATMAN 0x00512cc0
void *Unk_00512cc0(void) { return (void *)&g_dynamicMaterialManager; }

struct SCMTL_s;
extern "C" SCMTL_s *NuSpecialGetMtl(nuhspecial_s *special, int index);

// FUNCTION: LEGOBATMAN 0x00512cd0
SCMTL_s *FUN_00512cd0(nuhspecial_s *special) {
  return NuSpecialGetMtl(special, 0);
}

// FUNCTION: LEGOBATMAN 0x00512cf0
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, Unk00512cf0Mtl *mtl, i32 flag) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  if (mtl != 0 && (!dyn || flag != 0)) {
    r = (u8)(i32)(mtl->r * (f32)r);
    g = (u8)(i32)(mtl->g * (f32)g);
    b = (u8)(i32)(mtl->b * (f32)b);
  }
  return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
}

struct Unk_00512e20_s {
  u8 unk_00[0x90];
  i32 value; // 0x90
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00512e20
i32 *Unk_00512e20_s::Get() { return &value; }

struct Unk00512e30 {
  char pad0[0x50];
  char name[1];
  void SetNameOnce(const char *s);
};

// FUNCTION: LEGOBATMAN 0x00512e30
void Unk00512e30::SetNameOnce(const char *s) {
  if (name[0] == 0)
    NuStrCpy(name, s);
}

struct Unk00512e50 {
  char pad0[0x23c];
  char name[1];
  void SetName(const char *s);
};

// FUNCTION: LEGOBATMAN 0x00512e50
void Unk00512e50::SetName(const char *s) { NuStrCpy(name, s); }

// FUNCTION: LEGOBATMAN 0x00512e70
void Unk00512e70::SetName(const char *s) { NuStrCpy(name, s); }

struct Unk00513130Chars {
  char pad0[0x18];
  char *items;
  i16 *map;
};
struct Unk00513130 {
  char pad0[0x340];
  char arr340[2][0x48];
  i32 *ids;
  char *a[2];
  char *b[2];
  void Update(f32 x);
};
extern Unk00513130Chars *g_unk00a94740;
extern char *g_unk00acb81c;
extern const f64 g_unk008522b0;
extern f32 FRAMETIME;
extern void __cdecl FUN_0059ab00(char *a, char *b, f32 c, f32 d, f32 e, f32 f);

struct Unk_00512e90_s {
  u8 unk_00[0x22c];
  f32 value; // 0x22c
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00512e90
f32 Unk_00512e90_s::Get() { return value; }

struct Unk_00512ea0_s {
  u8 unk_00[0x120];
  i32 value; // 0x120
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00512ea0
i32 *Unk_00512ea0_s::Get() { return &value; }

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
struct __declspec(align(16)) ShopTextVec {
  f32 x, y, z, w;
  ShopTextVec() {}
  ShopTextVec(f32 a, f32 b, f32 c, f32 d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};

struct numtl_s;
class InteractiveDisplay {
public:
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual f32 Vfn17();                                                     // 17
  virtual void LoadSettings(char *name);                                   // 18

  void RenderWhiteNoise(f32 alpha) const;
  void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
  void FUN_00512eb0(f32 level, numtl_s *mtl);
  void RenderInterlacePattern();
  void RenderStrobePattern();
  void RenderOverlay();
  void RenderSquare(const ShopTextVec &pos, f32 size, const u32 &colour,
                    numtl_s *mtl, f32 depth) const;
  i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8,
                 u8 p9, u8 wrap, i32 nodraw);
  void FUN_005c6660(f32 a);
  void RenderRectangle(f32 *pos, f32 w, f32 h, u32 *color, void *mtl,
                       f32 depth);
  void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character,
                                 i32 alt) const;
  void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
};

extern const f64 g_unk00851438;

// FUNCTION: LEGOBATMAN 0x00512eb0
void InteractiveDisplay::FUN_00512eb0(f32 level, numtl_s *mtl) {
  u8 c = (u8)(level * g_unk00851438);
  RenderBackground(c, c, c, mtl);
}

struct Unk_00512f10_s {
  u8 unk_00[0x334];
  f32 value; // 0x334
  void Set(f32 v);
};

// FUNCTION: LEGOBATMAN 0x00512f10
void Unk_00512f10_s::Set(f32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00513130
void Unk00513130::Update(f32 x) {
  for (i32 i = 0; i < 2; i++) {
    a[i] = 0;
    b[i] = 0;
    if (ids != 0) {
      i32 id = ids[i];
      if (id >= 0) {
        i16 s = g_unk00a94740->map[id];
        if (s >= 0) {
          char *item = g_unk00a94740->items + s * 0x6c;
          a[i] = item;
          b[i] = g_unk00acb81c + id * 0x48;
          if (a[i] != 0 && b[i] != 0) {
            FUN_0059ab00(a[i], arr340[i], FRAMETIME * g_unk008522b0, 0.0f, x,
                         0.0f);
          }
        }
      }
    }
  }
}

extern f32 g_unk00969630[16];

// FUNCTION: LEGOBATMAN 0x005133e0
void VuMtx::FUN_005133e0() { NuMtxCopyInline(m, g_unk00969630); }

// FUNCTION: LEGOBATMAN 0x005133f0
void *FUN_005133f0(const char *a, const char *b, int c) {
  return g_dynamicMaterialManager.GetMaterial(a, b, c);
}

class HiresTextureManager {
public:
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);
  static HiresTextureManager *FUN_00512f70();

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;
};

// FUNCTION: LEGOBATMAN 0x00513410
i32 FUN_00513410(char *name, WORLDINFO_s *world) {
  return HiresTextureManager::m_oSingleton.GetTexture_Internal(name, world);
}

// FUNCTION: LEGOBATMAN 0x00513430
void SecurityCamera::InitializePerm(SecurityCameraType type, variptr_u *buffer,
                                    variptr_u *buffer_end) {
  kind = type;
  NuStrCpy(level_name, "levels\\batcave\\batcave_a");
  if (kind == 1) {
    NuStrCpy(background_name,
             "Stuff\\interactivedisplay\\securitycamera\\bg_seevillains");
    NuStrCpy(frame_name, "Stuff\\interactivedisplay\\frames\\frame_hero");
    if (transition_name[0] == 0)
      NuStrCpy(transition_name, "transition_monitor1");
    p3d0 = g_unk0096068c;
  } else {
    NuStrCpy(background_name,
             "Stuff\\interactivedisplay\\securitycamera\\bg_seeheroes");
    NuStrCpy(frame_name, "Stuff\\interactivedisplay\\frames\\frame_villain");
    if (transition_name[0] == 0)
      NuStrCpy(transition_name, "transition_monitor2");
    p3d0 = g_unk00960684;
  }
  mtl3f4 = g_dynamicMaterialManager.GetMaterial(
      "Stuff\\interactivedisplay\\securitycamera\\icon_play", level_name, 4);
  mtl3f0 = g_dynamicMaterialManager.GetMaterial(NULL, level_name, 3);
  InteractiveDisplayBase::InitializePerm("", buffer, buffer_end);
  b3f8 = 0;
  lever = NULL;
}

// FUNCTION: LEGOBATMAN 0x00512fe0
void SecurityCamera::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    lever = GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk00960048,
                            kind == 1 ? "hologram_lever" : "projectorLever");
    lever = (lever != NULL && ((u8 *)lever)[6] == g_unk00960048) ? lever : NULL;
  }
}

struct SCMTL_s {
  u8 pad0[0x40];
  u32 flags; // 0x40
  u8 pad44[0x54 - 0x44];
  struct {
    f32 x, y, z;
  } v54; // 0x54
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
  u8 pad76[0xb8 - 0x76];
  u16 tid_b8; // 0xb8
};

void NuMtlUpdate(SCMTL_s *mtl);

// FUNCTION: LEGOBATMAN 0x00513580
void SecurityCamera::InitializeLevel(WORLDINFO_s *world) {
  InteractiveDisplayBase::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    SCMTL_s *mtl = NuSpecialGetMtl(&screen, 0);
    if (mtl != NULL) {
      mtl->flags |= 0xc000;
      NuMtlUpdate(mtl);
    }
    if (mtl3f4 != NULL) {
      ((SCMTL_s *)mtl3f4)->tid =
          HiresTextureManager::m_oSingleton.GetTexture_Internal(
              "Stuff\\interactivedisplay\\securitycamera\\icon_play", world);
      NuMtlUpdate((SCMTL_s *)mtl3f4);
    }
    ResetAnimPacket(&anim340, 1);
    ResetAnimPacket(&anim388, 1);
    f3e4 = f3e8 = 1.0f;
    b3f8 = 0;
    lever = NULL;
    m_noFocusCameraTime = 1000.0f;
    i400 = 0;
  }
}

class InteractiveDisplay;

class InteractiveDisplayManager {
public:
  static InteractiveDisplay *GetTransitioningDisplay();
  static InteractiveDisplay *GetCameraTarget();
};

i32 Episode_CountOpenAreas(i32 episode, i32 area);

// FUNCTION: LEGOBATMAN 0x00512f20
f32 SecurityCamera::FUN_00512f20() { return m_noFocusCameraTime; }

struct Unk_00512f30_s {
  u8 unk_00[0x3d4];
  i32 i3d4;
  i32 i3d8;
  i32 i3dc;
  i32 i3e0;
  i32 AllSet();
};

// FUNCTION: LEGOBATMAN 0x00512f30
i32 Unk_00512f30_s::AllSet() {
  if (i3d4 != 0 && i3d8 != 0 && i3dc != 0 && i3e0 != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00512f70
HiresTextureManager *HiresTextureManager::FUN_00512f70() {
  return &m_oSingleton;
}

// FUNCTION: LEGOBATMAN 0x00512f80
i32 SecurityCamera::AllowPlayerDropOut() {
  if (g_unk00960894 != NULL && NuStrIStr((char *)g_unk00960894, "batcave_a")) {
    if (m_noFocusCameraTime < 5.0f)
      return 0;
    if (InteractiveDisplayManager::GetTransitioningDisplay() != NULL)
      return 0;
    return InteractiveDisplayManager::GetCameraTarget() == NULL;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00513070
void SecurityCamera::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplayBase::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (mtl3f4 != NULL) {
      ((SCMTL_s *)mtl3f4)->tid = 0;
      NuMtlUpdate((SCMTL_s *)mtl3f4);
    }
    lever = NULL;
    m_noFocusCameraTime = 1000.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005130e0
i32 SecurityCamera::AreVillainLevelsAvailable() {
  if (Episode_CountOpenAreas(3, -1))
    return 1;
  if (Episode_CountOpenAreas(4, -1))
    return 1;
  return Episode_CountOpenAreas(5, -1) != 0;
}

i32 Unk006004d0(char *class_name);
void *Unk00600530(char *class_name, i32 index);

struct SHOPMENU_s {
  void Unk00511aa0(WORLDINFO_s *world, i32 a2, i32 a3);

  void **icons; // 0x00
  u32 pad4;
  f32 f8; // 0x08
  u32 padc[(0x1c - 0xc) / 4];
  f32 f1c; // 0x1c
  u32 pad20[(0x28 - 0x20) / 4];
};

void NuGScnRemove(nugscn_s *scene);

class ShopComputer : public InteractiveDisplay {
public:
  using InteractiveDisplay::RenderText;
  static i32 IsAnyMenuChanging();
  i32 IsMenuChanging();
  void RenderWhiteNoise() const;
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  static void parse_reversedirection(struct nufpar_s *fp);
  static void parse_levelpath(struct nufpar_s *fp);
  static void parse_bgimagefilename(struct nufpar_s *fp);
  static void parse_overlayimagefilename(struct nufpar_s *fp);
  static void parse_specialobjectname(struct nufpar_s *fp);
  static void parse_villainmode(struct nufpar_s *fp);
  void LoadSettings(char *name);
  i32 FUN_00515200(i32 a, char *s, i32 f);
  void FUN_00516e90(i32 score, f32 x, f32 y, f32 scale, f32 spacing, f32 alpha);
  void Update(f32 dt);
  void FUN_005c40b0(f32 *out, f32 *in);
  void FUN_005c47e0(f32 *a, f32 *b, u32 colour, void *mtl, f32 depth, i32 z);
  void RenderSolidCircle(f32 *v, f32 f, i32 n, void *mtl, u32 colour);
  void FUN_00515540();
  i32 RenderText(char *text, ShopTextVec *v, f32 s, i32 a, i32 b, i32 c, i32 d,
                 i32 e, i32 f, i32 g);
  void FUN_005155a0(char *s, f32 *pos, f32 scale, u8 sel);
  void FUN_00514080();
  void FUN_00517f60();
  void FUN_00517290();
  void FUN_00517ba0();
  void FUN_00517c00();
  void FUN_00515860();
  void FUN_005160a0();
  void FUN_00515dd0();
  void FUN_00513a40();
  void FUN_00513240();

  u8 pad4[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  u8 pad090[0x22c - 0x90];
  f32 depth;             // 0x22c
  i32 reverse_direction; // 0x230
  u8 pad234[0x23c - 0x234];
  char bg_name[0x40];      // 0x23c
  char overlay_name[0x40]; // 0x27c
  u8 pad2bc[0x340 - 0x2bc];
  i32 villain_mode; // 0x340
  i32 i344;         // 0x344
  u8 pad348[0x37c - 0x348];
  f32 f37c;                // 0x37c
  f32 f380;                // 0x380
  void *mtl384;            // 0x384
  nugscn_s *icons_scene;   // 0x388
  SHOPMENU_s menu_data[7]; // 0x38c
  SHOPMENU_s *menu;        // 0x4a4
  f32 f4a8;                // 0x4a8
  u8 pad4ac[0x4b0 - 0x4ac];
  f32 f4b0; // 0x4b0
  f32 f4b4; // 0x4b4
  i32 i4b8; // 0x4b8
  i32 i4bc; // 0x4bc
  i32 i4c0; // 0x4c0
  i32 i4c4; // 0x4c4
  i32 i4c8; // 0x4c8
  f32 f4cc; // 0x4cc
  u8 pad4d0[4];
  f32 f4d4;         // 0x4d4
  f32 white_noise;  // 0x4d8
  f32 f4dc[6];      // 0x4dc
  SCMTL_s *mtls[9]; // 0x4f4
  SCMTL_s *mtl518;  // 0x518
  SCMTL_s *mtl51c;  // 0x51c
};

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

i32 Unk004e8d00(i32 menu, WORLDINFO_s *world); // entries in a shop menu
// GLOBAL: LEGOBATMAN 0x009631a8
extern i32 g_unk009631a8; // frame special index

// GLOBAL: LEGOBATMAN 0x00945ce4
extern char *g_shopIconNames[];

struct InteractiveDisplayStatics {
  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
};

extern char **TTab;
// GLOBAL: LEGOBATMAN 0x009cd704
extern i16 g_unk009cd704;
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, struct Unk00512cf0Mtl *mtl, i32 flag);

// GLOBAL: LEGOBATMAN 0x00945ca0
extern f32 g_unk00945ca0;
// GLOBAL: LEGOBATMAN 0x00945ca4
extern f32 g_unk00945ca4;
// GLOBAL: LEGOBATMAN 0x00945ca8
extern f32 g_unk00945ca8;
// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00851438
extern const f64 g_unk00851438;

// FUNCTION: LEGOBATMAN 0x00513240
void ShopComputer::FUN_00513240() {
  ShopTextVec pos;
  f32 d;
  pos.x = g_unk00945ca0 * g_unk00851018;
  pos.y = g_unk00945ca4 * g_unk00851018;
  pos.z = g_unk00851018 * g_unk00945ca8;
  Unk00512cf0Mtl *mtl = *(Unk00512cf0Mtl **)((char *)this + 0x3f0);
  u32 color = Unk_00512cf0(0, 0x80, 0, 0x40, mtl, 0);
  d = depth;
  RenderRectangle(&pos.x, Vfn17(), 1.0f, &color,
                  *(void **)((char *)this + 0x3f0), d);
}

// FUNCTION: LEGOBATMAN 0x00514080
void ShopComputer::FUN_00514080() {
  char *base = (char *)this;
  if (*(i32 *)(base + 0x400) == 3) {
    depth = -0.95f;
    RenderBackground(0x80, 0x80, 0x80, 0);
    depth = -0.5f;
    FUN_00513a40();
    depth = 0.0f;
    FUN_00513240();
    depth += 0.05f;
    static ShopTextVec vs(0.5f, 0.8f, 0.0f, 1.0f);
    if (*(u8 *)(base + 0x3f8) != 0) {
      u32 c = Unk_00512cf0(0xff, 0xff, 0xff, *(u8 *)(base + 0x3f8),
                           *(Unk00512cf0Mtl **)(base + 0x3f4), 0);
      RenderSquare(vs, 0.1f, c, *(numtl_s **)(base + 0x3f4), depth);
    }
  } else {
    depth = 0.0f;
    depth += 0.05f;
    RenderBackground(0x2a, 0x2a, 0x2a, 0);
    i32 st = *(i32 *)(base + 0x400);
    if (st == 1 || st == 2) {
      static ShopTextVec vt(0.5f, 0.66667f, 0.0f, 1.0f);
      depth = 0.5f;
      RenderText(TTab[g_unk009cd704], &vt, 0.15f, 0, 0x80, 0x80, 0x80, 0x80, 0,
                 0);
    }
  }
  depth += 0.05f;
  FUN_005c6660(*(f32 *)(base + 0x3e4));
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}

i32 NuFParGetWord(NUFPAR *parser);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void Unk00514330(char *name); // empty in the release build

// GLOBAL: LEGOBATMAN 0x009cf618
extern ShopComputer *g_unk009cf618; // the shop computer being parsed
// GLOBAL: LEGOBATMAN 0x00945d00
extern u8 g_unk00945d00[]; // ShopComputer keyword table

// FUNCTION: LEGOBATMAN 0x00514330
void Unk_00514330(void) {}

extern char *GetUnk009ccca8Ptr();
extern char *GetUnk009ccc48Ptr();

extern f32 g_unk00945d60;
extern f32 g_unk00945d64;
extern f32 g_unk00945d68;
extern f32 g_unk00945df0;
extern f32 g_unk00945df4;
extern f32 g_unk00945df8;

// FUNCTION: LEGOBATMAN 0x00515200
i32 ShopComputer::FUN_00515200(i32 a, char *s, i32 f) {
  f32 depth_f = menu ? menu->f8 : 0.0f;
  f32 alpha_f = depth_f;
  depth_f = depth;
  ShopTextVec off;
  ShopTextVec pos;
  char buf[0x80];
  off.x = g_unk00945d60 * depth_f;
  off.y = g_unk00945d64 * depth_f;
  off.z = depth_f * g_unk00945d68;
  pos.x = g_unk00945df0 + off.x;
  pos.y = g_unk00945df4 + off.y;
  pos.z = g_unk00945df8 + off.z;
  i32 has_a = (a != 0 && NuStrLen((char *)a) != 0) ? 1 : 0;
  i32 has_b = (s != 0 && NuStrLen(s) != 0) ? 1 : 0;
  if (has_a != 0) {
    if (has_b != 0) {
      if (f != 0) {
        NuSPrintf(buf, "%s (%s)", (char *)a, s);
      } else {
        NuSPrintf(buf, "%s", (char *)a);
        RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80,
                   (i32)(alpha_f * 128.0), 0, 0);
        NuSPrintf(buf, "%s", s);
        pos.y = pos.y + (f64)0.05f;
        RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80,
                   (i32)(alpha_f * 128.0), 0, 0);
        return 1;
      }
    } else {
      NuSPrintf(buf, "%s", (char *)a);
    }
    RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80, (i32)(alpha_f * 128.0),
               0, 0);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00515540
void ShopComputer::FUN_00515540() {
  i32 a = (i32)GetUnk009ccca8Ptr();
  char *s = GetUnk009ccc48Ptr();
  if (s && NuStrLen(s)) {
    FUN_00515200(a, s, 0);
    return;
  }
  FUN_00515200(a, 0, 1);
}

// GLOBAL: LEGOBATMAN 0x00945e3c
extern f32 g_unk00945e3c;
// GLOBAL: LEGOBATMAN 0x00945d40
extern f32 g_unk00945d40;
// GLOBAL: LEGOBATMAN 0x00945d44
extern f32 g_unk00945d44;
// GLOBAL: LEGOBATMAN 0x00945d48
extern f32 g_unk00945d48;
// GLOBAL: LEGOBATMAN 0x00936e6c
extern char *g_unk00936e6c;
// GLOBAL: LEGOBATMAN 0x00936e70
extern char *g_unk00936e70;

// FUNCTION: LEGOBATMAN 0x005155a0
void ShopComputer::FUN_005155a0(char *s, f32 *pos, f32 scale, u8 sel) {
  ShopTextVec p;
  ShopTextVec off;
  if (s == 0)
    return;
  union {
    u32 w;
    u8 b;
  } col;
  col.b = (u8)(i32)(*(f32 *)((char *)this + 0x434) * 128.0);
  char ch[2];
  ch[0] = 0;
  ch[1] = 0;
  i32 len = NuStrLen(s);
  u32 i = 0;
  f32 sc = (f32)(len - 1) * scale * g_unk00945e3c;
  sc = sc * 0.5;

  off.x = sc * g_unk00945d40;
  off.y = g_unk00945d44 * sc;
  off.z = sc * g_unk00945d48;
  p.x = pos[0] - off.x;
  p.y = pos[1] - off.y;
  p.z = pos[2] - off.z;
  if (0 < len) {
    do {
      ch[0] = s[i];
      RenderText(ch, &p, scale * f4dc[i], 0, 0x80, 0x80, 0x80, col.w, 0, 0);
      if (i == sel) {
        f32 ls = scale * (f64)0.6f;
        f64 d = (f64)1.1f * ls;
        ShopTextVec label = p;
        label.y = p.y - d;
        RenderText(g_unk00936e6c, &label, ls, 0, 0x80, 0x80, 0x80, col.w, 0, 0);
        label.y = (f64)1.2f * ls + d + label.y;
        RenderText(g_unk00936e70, &label, ls, 0, 0x80, 0x80, 0x80, col.w, 0, 0);
      }
      i++;
      p.x = p.x + scale * g_unk00945e3c;
    } while ((i32)i < len);
  }
}

// GLOBAL: LEGOBATMAN 0x009363e0
extern i16 g_unk009363e0;
// GLOBAL: LEGOBATMAN 0x0085f688
extern u32 g_unk0085f688;
// GLOBAL: LEGOBATMAN 0x0085f68c
extern u32 g_unk0085f68c;
// GLOBAL: LEGOBATMAN 0x0085f690
extern u32 g_unk0085f690;

struct Unk00515dd0Col {
  u32 r, g, b;
};
struct Unk00515dd0Mtl {
  char pad0[0x54];
  Unk00515dd0Col col;
  char pad60[0x70 - 0x60];
  f32 f70;
  i16 s74;
};
struct Unk00515dd0Icon {
  char pad0[0x70];
  f32 f70;
  char pad74[0xb8 - 0x74];
  i32 fb8;
};

static __forceinline u8 Unk00515dd0Byte(f32 f) { return (u8)(i32)(f * 128.0); }

// FUNCTION: LEGOBATMAN 0x00515dd0
void ShopComputer::FUN_00515dd0() {
  char *base = (char *)this;
  Unk00515dd0Icon *icon = (Unk00515dd0Icon *)GetCharacterIconMaterial(
      (WORLDINFO_s *)g_unk00960894, g_unk009363e0, 0);
  if (icon != 0) {
    i32 id = icon->fb8;
    if (id != (*(Unk00515dd0Mtl **)(base + 0x4f4))->s74) {
      (*(Unk00515dd0Mtl **)(base + 0x4f4))->s74 = (i16)id;
      (*(Unk00515dd0Mtl **)(base + 0x4f4))->col =
          *(Unk00515dd0Col *)&g_unk0085f688;
      (*(Unk00515dd0Mtl **)(base + 0x4f4))->f70 = icon->f70;
      NuMtlUpdate(*(SCMTL_s **)(base + 0x4f4));
    }
  }
  u8 bg = Unk00515dd0Byte(0.0f);
  RenderBackground(bg, bg, bg, 0);
  static ShopTextVec vs(0.5f, 0.75f, depth, 1.0f);
  depth += 0.05f;
  RenderText(base + 0x4b8, &vs, 0.075f, 0, 0x80, 0x80, 0x80, 0x80, 0, 0);
  static ShopTextVec vq(0.5f, 0.45f, 0.0f, 1.0f);
  i32 col =
      Unk_00512cf0(0, 0xff, 0, 0x80, *(Unk00512cf0Mtl **)(base + 0x518), 1);
  RenderSquare(vq, 0.5f, col, *(numtl_s **)(base + 0x518), depth);
  depth += 0.05f;
  col = Unk_00512cf0(0xff, 0xff, 0xff, 0x80, *(Unk00512cf0Mtl **)(base + 0x4f4),
                     1);
  RenderSquare(vq, 0.5f, col, *(numtl_s **)(base + 0x4f4), depth);
}

// GLOBAL: LEGOBATMAN 0x009cf698
extern i32 g_unk009cf698;
void *NuSpecialGetPos(void *sp);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

// GLOBAL: LEGOBATMAN 0x009c59cc
extern char *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x009cf574
extern i32 g_unk009cf574;
// GLOBAL: LEGOBATMAN 0x009cf578
extern i32 g_unk009cf578[2];
f32 SeekValF(f32 current, f32 target, f32 rate);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);

// FUNCTION: LEGOBATMAN 0x00513690
void SecurityCamera::Update(f32 dt) {
  m_noFocusCameraTime = m_noFocusCameraTime + dt;
  i32 on = kind == 2 || (kind == 1 && AreVillainLevelsAvailable() != 0);
  i32 full = p3d4 && p3d8 && p3dc && p3e0;
  i32 old = i400;
  if (old == 2 && !(f3e8 > (f64)0.99f) && i400 == old) {
  } else {
    if (on && full)
      i400 = 3;
    else if (!on)
      i400 = 0;
    else
      i400 = 1;
  }
  if (i400 == 3 && old == 1)
    i400 = 2;
  f32 target = 1.0f;
  switch (i400) {
  case 0:
  case 2:
    target = 1.0f;
    break;
  case 1:
    target = 0.5f;
    break;
  case 3:
    if (g_unk009cf574 != 0)
      target = 1.0f;
    else
      target = 0.2f;
    break;
  }
  f32 rate;
  if (target > f3e8)
    rate = 110.0f;
  else
    rate = 50.0f;
  f32 v = SeekValF(f3e8, target, rate * dt);
  f3e8 = v;
  f3e4 = v;
  *(f32 *)((char *)this + 0x334) = v;
  i32 idx = kind != 1;
  if (g_unk009cf578[idx] == 1) {
    g_unk009cf578[idx] = 2;
    GameAudio_PlaySfx(0xc3, NuSpecialGetPos(&screen), 0, 0);
  }
  ((InteractiveDisplay *)this)->InteractiveDisplay::Update(dt);
  ((Unk00513130 *)this)->Update(dt);
  f32 flick = ((i32)(i64)(*(f32 *)(g_unk009c59cc + 0x7be4) * 2.0f)) % 3 != 0
                  ? 1.0f
                  : 0.0f;
  f32 level = (f32)((f64)b3f8 / (f64)51.2f);
  f32 fade = (f32)(dt * 575.0);
  b3f8 = (u8)(SeekValF(level, flick, fade) * (f64)0.4f * 128.0);
  if (lever != NULL) {
    char *data = *(char **)lever;
    i32 want = i400 == 3;
    if (data != NULL) {
      if (!want) {
        if (*(u8 *)(data + 0x94) & 0x80)
          goto activate;
        return;
      }
      if (!(*(u8 *)(data + 0x94) & 0x80)) {
      activate:
        GizmoActivate(g_unk00960894->gizmoSys2b0c, lever, want, 1);
      }
    }
  }
}

static __forceinline f32 Unk005160a0Sin(f64 t) {
  t *= -32768.0;
  return NuSinApprox(0x4000 - (i32)(i64)t);
}

// FUNCTION: LEGOBATMAN 0x005160a0
void ShopComputer::FUN_005160a0() {
  char *base = (char *)this;
  f32 out;
  *(f32 *)(base + 0x4d8) = 0.0f;
  if (villain_mode == 0)
    return;
  if (!(f4b4 < 3.5)) {
    if (IsInteractiveMode() != 0)
      return;
    if (!(f4b0 < 2.0f))
      return;
  }
  if (f4b4 < 0.6f) {
    out = 1.0f - (Unk005160a0Sin(f4b4 / 0.6f) + 1.0) * 0.5;
  } else if (f4b4 < 2.0f) {
    f64 q = (f4b4 - 0.6f) / 1.4f;
    f32 s = NuFabs(Unk005160a0Sin(q));
    out = 1.0f - (1.0f - s);
    out = 0.5f + out * 0.5;
    if ((f32)q > 0.5f && g_unk009cf698 == 0) {
      g_unk009cf698 = 1;
      GameAudio_PlaySfx(0xc2, NuSpecialGetPos(base + 0x90), 0, 0);
    }
  } else {
    if (IsInteractiveMode() != 0)
      g_unk009cf698 = 0;
    out = 1.0f - (1.0f - (Unk005160a0Sin((f4b4 - 2.0) / 1.5) + 1.0) * 0.5);
  }
  if (IsInteractiveMode() == 0 && f4b0 < 2.0f) {
    if (g_unk009cf698 == 0) {
      g_unk009cf698 = 1;
      GameAudio_PlaySfx(0xc2, NuSpecialGetPos(base + 0x90), 0, 0);
    }
    f32 s = NuFabs(Unk005160a0Sin(f4b0 * 0.5));
    out = 1.0f - s;
    *(f32 *)(base + 0x4d8) = out;
    *(f32 *)(base + 0x334) = out;
    return;
  }
  if (IsInteractiveMode() == 0)
    g_unk009cf698 = 0;
  *(f32 *)(base + 0x4d8) = out;
  *(f32 *)(base + 0x334) = out;
}

// Stand-in for 0x00514520 (lives in unk_00514340.cpp): that TU's copy of the
// header static.
static __declspec(noinline) void Unk_00514520(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

// FUNCTION: LEGOBATMAN 0x00516690
void VuMtx::FUN_00516690() { Unk_00514520(m, g_unk00969630); }

// FUNCTION: LEGOBATMAN 0x005166a0
void ShopComputer::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
  f37c = 0.0f;
  f380 = 0.0f;
  i344 = 0;
  f4b4 = 0.0f;
  villain_mode = 0;
  f4b0 = 100.0f;
  memset(&i4b8, 0, 16);
  LoadSettings(name);
  InteractiveDisplay::InitializePerm(name, buf, end);
  mtl518 = (SCMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "characterFrameMaterial", level_name, 2);
  mtl51c = (SCMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "characterFrameMaterial", level_name, 4);
  for (i32 i = 0; i < 9; i++) {
    char mtl_name[32];
    NuSPrintf(mtl_name, "characterIconMaterial%i", i);
    mtls[i] = (SCMTL_s *)g_dynamicMaterialManager.GetMaterial(mtl_name,
                                                              level_name, 3);
  }
  mtl384 = g_dynamicMaterialManager.GetMaterial(0, 0, 4);
  f4a8 = 0.5f;
  icons_scene = 0;
  menu = menu_data;
  i4c8 = 0;
}

struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern i8 *GameCam;
extern i32 g_unk009ccce8;
extern i32 g_unk009ccbd4;
extern i32 g_unk00aca68c;
extern i16 g_unk009cd700;
extern char g_unk0085f768[];
extern char **TTab;
i32 FUN_004e8b50();
i32 FUN_004e5960();
extern const f32 g_unk0085caec;
i32 GetUnk009ccce8();
i32 GetUnk009ccbd4();
void NuStrCat(char *dst, const char *src);

struct Unk516830Menu {
  void *icons;
  i32 count; // 0x04
  f32 f8;    // 0x08
  u8 padc[0x20 - 0xc];
  i32 i20;  // 0x20
  i32 mode; // 0x24
};
struct Unk00511b40 {
  void Update(f32 dt);
};
struct FloatAt8 {
  void SetIndex(i32 idx, i32 update_ratio);
};
struct SeekSixAt514880 {
  void Update(f32 dt);
};

// STUB: LEGOBATMAN 0x00516830
void ShopComputer::Update(f32 dt) {
  char *base = (char *)this;
#define menus ((Unk516830Menu *)(base + 0x38c))
  FUN_005160a0();
  InteractiveDisplay::Update(dt);
  if (*(f32 *)(base + 0x338) == 0.0f)
    GameCam_Blend((GAMECAMERA_s *)GameCam, 1.5f, 0.0f, 0);
  if (IsInteractiveMode() && i344 == 0) {
    i32 hov = GetUnk009ccce8();
    if (hov >= 0) {
      i32 cnt = menus[0].count;
      i32 clamped = cnt - 1;
      *(i32 *)(base + 0x3ac) = hov;
      if (clamped < hov)
        hov = clamped;
      *(i32 *)(base + 0x3ac) = hov;
      f32 r = (f32)hov / cnt;
      *(f32 *)(base + 0x3a4) = r;
      *(f32 *)(base + 0x3a0) = r;
    }
  }
  ((SeekSixAt514880 *)(base + 0x348))->Update(dt);
  i32 i378 = *(i32 *)(base + 0x378);
  f37c = SeekValF(f37c, (f32)i378, 5.0f);
  f32 t = IsInteractiveMode() ? 0.0f : 1.0f;
  f380 = SeekValF(f380, t, 5.0f);
  Unk516830Menu *m = (Unk516830Menu *)menu;
  if (IsInteractiveMode()) {
    if (FUN_004e5960()) {
      Unk516830Menu *target = &menus[1] + GetUnk009ccce8();
      m = (Unk516830Menu *)menu;
      if (m != target) {
        m->mode = 2;
        m = (Unk516830Menu *)menu;
        if (!(m->f8 > 0.001f)) {
          m = &menus[1] + GetUnk009ccce8();
          menu = (SHOPMENU_s *)m;
          m->mode = 1;
        }
      }
    } else {
      m = (Unk516830Menu *)menu;
      if (m != menus) {
        m->mode = 2;
        if (!(((Unk516830Menu *)menu)->f8 > 0.001f)) {
          menu = (SHOPMENU_s *)menus;
          menus->mode = 1;
        }
      } else if (!(m->f8 > 0.001f)) {
        m->mode = 3;
        i32 v;
        if ((Unk516830Menu *)menu == menus)
          v = GetUnk009ccce8();
        else
          v = GetUnk009ccbd4();
        ((FloatAt8 *)menu)->SetIndex(v, 1);
      }
    }
    m = (Unk516830Menu *)menu;
    if (!(m->f8 > 0.001f)) {
      if (m->mode != 1 && m->mode != 3)
        m->mode = 1;
    }
  } else {
    ((Unk516830Menu *)menu)->mode = 4;
  }
  m = (Unk516830Menu *)menu;
  i32 sel = (m == menus) ? g_unk009ccce8 : g_unk009ccbd4;
  if (sel >= 0) {
    m->i20 = sel;
    i32 mx = m->count - 1;
    if (mx < sel)
      sel = mx;
    m->i20 = sel;
  }
  ((Unk00511b40 *)menu)->Update(dt);
  f32 a = FUN_004e5960() ? 0.3f : 0.5f;
  f32 rate = (f32)(dt * 800.0);
  f4a8 = SeekValF(f4a8, a, rate);
  f32 w = (f32)((0.5 - f4a8) / (f64)(1.0f - 0.8f));
  f32 s = NuFabs(NuSinApprox(0x4000 - (i32)(i64)(w * -32768.0)));
  *(f32 *)(base + 0x4ac) = (f32)((2.0 - (1.0f - s)) * (f64)0.8f);
  if (villain_mode != 0) {
    *(f32 *)(base + 0x234) = 1.0f;
    if (IsInteractiveMode())
      f4b0 = 0.0f;
    else
      f4b0 = f4b0 + dt;
    if (IsInteractiveMode() && villain_mode != 0) {
      if (f4b4 == 0.0f)
        GameAudio_PlaySfx(0xc2, NuSpecialGetPos(base + 0x90), 0, 0);
      f4b4 = f4b4 + dt;
    } else {
      f4b4 = 0.0f;
    }
    char *str = base + 0x4b8;
    NuStrCpy(str, TTab[g_unk009cd700]);
    i32 n = (i32)(i64)(f4b4 + f4b4) % 4;
    if (n > 0) {
      do {
        NuStrCat(str, g_unk0085f768);
        n--;
      } while (n != 0);
    }
  }
  if (FUN_004e5960() && g_unk00aca68c != 0) {
    f4cc = 0.0f;
    f4d4 = 0.25f;
  } else {
    f32 v = f4cc + dt;
    f4cc = v;
    if (f4d4 <= v)
      v = f4d4;
    f4cc = v;
  }
  i32 chosen = FUN_004e8b50();
  for (i32 i = 0; i < 6; i++) {
    f32 tgt = (i == chosen) ? 1.2f : 0.8f;
    f4dc[i] = SeekValF(f4dc[i], tgt, rate);
  }
  i344 = IsInteractiveMode() != 0;
#undef menus
}

extern f32 g_unk00969630[16];
extern f32 g_unk0085f574[2];
extern i32 g_unk0085f558[6];
void FUN_00401c58(void *a, void *b, void *c, i32 d, i32 e, i32 f, i32 g, i32 h,
                  void *i);

struct Unk513a40Pos {
  ShopTextVec v[2];
  Unk513a40Pos() {
    v[0] = ShopTextVec(0.35f, 0.775f, 0.0f, 1.0f);
    v[1] = ShopTextVec(0.65f, 0.74f, 0.0f, 1.0f);
  }
};

// STUB: LEGOBATMAN 0x00513a40
void ShopComputer::FUN_00513a40() {
  static Unk513a40Pos pos;
  char *base = (char *)this;
  void **q = (void **)(base + 0x3dc);
  for (i32 k = 0; k < 2; k++, q++) {
    if (q[-2] == 0 || q[0] == 0)
      continue;
    ShopTextVec a = pos.v[k];
    a.z = depth;
    f32 out[4];
    FUN_005c40b0(out, &a.x);
    f32 m1[16], m2[16], m3[16];
    NuMtxCopyInline(m1, g_unk00969630);
    i32 rot[3];
    rot[0] = g_unk0085f558[k * 3];
    rot[1] = g_unk0085f558[k * 3 + 1] + 0x8000;
    rot[2] = g_unk0085f558[k * 3 + 2];
    FUN_00512830(m1, rot);
    NuMtxCopyInline(m2, g_unk00969630);
    m2[0] = g_unk0085f574[k];
    m2[5] = g_unk0085f574[k];
    m2[10] = g_unk0085f574[k];
    m2[15] = 1.0f;
    FUN_005129a0(m3, m2, m1);
    NuMtxCopyInline(m1, m3);
    static ShopTextVec sc(1.0f, 1.0f, 0.1f, 1.0f);
    NuMtxCopyInline(m2, g_unk00969630);
    m2[0] = sc.x;
    m2[5] = sc.y;
    m2[10] = sc.z;
    m2[15] = sc.w;
    FUN_005129a0(m3, m1, m2);
    NuMtxCopyInline(m1, m3);
    FUN_005129a0(m3, m1, (f32 *)(base + 0x120));
    NuMtxCopyInline(m1, m3);
    m1[12] = out[0];
    m1[13] = out[1];
    m1[14] = out[2];
    m1[15] = 1.0f;
    char *anim = base + 0x340 + k * 0x48;
    FUN_00401c58(q[-2], anim, m1, 0, 0, 0, 0,
                 *(i32 *)(*(char **)((char *)q[0] + 0x24) + 0x158), q[0]);
  }
}

extern u8 g_unk00945e40[8];

static __forceinline u32 Unk515860Col(const u8 *c, f32 alpha,
                                      Unk00512cf0Mtl *mtl) {
  u8 a = (u8)(i32)((f32)c[2] * alpha);
  u8 r = c[3];
  u8 g = c[0];
  u8 b = c[1];
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  if (mtl != 0 && !dyn) {
    r = (u8)(i32)(mtl->r * (f32)r);
    g = (u8)(i32)(mtl->g * (f32)g);
    b = (u8)(i32)(mtl->b * (f32)b);
  }
  return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
}

// STUB: LEGOBATMAN 0x00515860
void ShopComputer::FUN_00515860() {
  static ShopTextVec lo(0.275f, 0.2f, 0.0f, 0.0f);
  static ShopTextVec hi(0.75f, 0.8f, 0.0f, 0.0f);
  f32 dx = hi.x - lo.x;
  f32 dy = hi.y - lo.y;
  f32 step = (f32)(dy / 6.0);
  f32 *p = (f32 *)((char *)this + 0x348);
  for (i32 i = 0; i < 6; i++) {
    ShopTextVec v40 = lo;
    ShopTextVec v30 = lo;
    v40.y = (f32)i * step + lo.y;
    f32 y2 = step + v40.y;
    v30.y = (f32)(y2 - 0.01);
    v30.x = *p * dx + v30.x;
    u32 col = Unk515860Col(g_unk00945e40 + 4, f380, (Unk00512cf0Mtl *)mtl384);
    FUN_005c47e0(&v40.x, &v30.x, col, mtl384, depth, 0);
    p++;
  }
  ShopTextVec v50 = lo;
  v50.x = (f32)(v50.x - 0.03);
  v50.y = (f32)((f37c + 0.5) * step) + lo.y;
  u32 col = Unk515860Col(g_unk00945e40, f380, (Unk00512cf0Mtl *)mtl384);
  RenderSolidCircle(&v50.x, 0.02f, 0x10, mtl384, col);
}

// FUNCTION: LEGOBATMAN 0x005163f0
void ShopComputer::RenderWhiteNoise() const {
  if (white_noise > 0.001f)
    InteractiveDisplay::RenderWhiteNoise(white_noise);
}

// FUNCTION: LEGOBATMAN 0x00516420
void ShopComputer::parse_reversedirection(NUFPAR *fp) {
  g_unk009cf618->reverse_direction = 1;
}

// FUNCTION: LEGOBATMAN 0x00516440
void ShopComputer::parse_levelpath(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->level_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005164a0
void ShopComputer::parse_bgimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->bg_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00516500
void ShopComputer::parse_overlayimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->overlay_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00516560
void ShopComputer::parse_specialobjectname(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40 &&
      g_unk009cf618->transition_name[0] == 0)
    NuStrCpy(g_unk009cf618->transition_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005165c0
void ShopComputer::parse_villainmode(NUFPAR *fp) {
  g_unk009cf618->villain_mode = 1;
}

// FUNCTION: LEGOBATMAN 0x005165e0
void ShopComputer::LoadSettings(char *name) {
  NUFPAR *fp = NuFParCreate(name);
  if (fp == NULL) {
    Unk00514330(name);
    return;
  }
  g_unk009cf618 = this;
  NuFParPushCom(fp, g_unk00945d00);
  while (NuFParGetLine(fp)) {
    if (NuFParGetWord(fp))
      NuFParInterpretWord(fp);
  }
  NuFParDestroy(fp);
  g_unk009cf618 = NULL;
}

// FUNCTION: LEGOBATMAN 0x00514bd0
void ShopComputer::InitializeLevel(WORLDINFO_s *world) {
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    menu_data[0].Unk00511aa0(world, 6, 0);
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    icons_scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff\\interactivedisplay\\shopcomputer\\icons\\computer_icons.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    if (icons_scene != NULL) {
      for (i32 i = 0; g_shopIconNames[i] != NULL; i++)
        menu_data[0].icons[i] =
            InteractiveDisplayStatics::GetFirstSpecialMaterial(
                icons_scene, g_shopIconNames[i]);
    }
    f4d4 = 0.0f;
    i4c8 = 0;
    f4cc = 0.0f;
    menu = menu_data;
    for (i32 j = 0; j < 6; j++)
      f4dc[j] = 1.0f;
  }
}

// STUB: LEGOBATMAN 0x00514d10
// one instruction off: the icon store is scheduled after "push ebx" in the orig
// (store order, buffer scope, ternary tried)
void ShopComputer::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0 && i4c8++ == 0) {
    menu_data[1].Unk00511aa0(world, Unk004e8d00(0, world), 0);
    menu_data[2].Unk00511aa0(world, Unk004e8d00(1, world), 0);
    menu_data[3].Unk00511aa0(world, Unk004e8d00(2, world), 0);
    menu_data[4].Unk00511aa0(world, 0, 0);
    menu_data[5].Unk00511aa0(world, Unk004e8d00(4, world), 0);
    menu_data[6].Unk00511aa0(world, Unk004e8d00(5, world), 0);
    for (i32 i = 0; i < 6; i++) {
      SHOPMENU_s *sub = &menu_data[i + 1];
      for (i32 j = 0; j < Unk004e8d00(i, world); j++) {
        char name[32];
        NuSPrintf(name, "%s_%i", g_shopIconNames[i], j);
        void *icon = InteractiveDisplayStatics::GetFirstSpecialMaterial(
            icons_scene, name);
        if (icon == NULL)
          icon = menu_data[0].icons[i];
        sub->f1c = 1.0f;
        sub->icons[j] = icon;
        sub->f8 = 0.0f;
      }
    }
    SCMTL_s *frame = (SCMTL_s *)GetFrameMaterial(world, g_unk009631a8);
    if (frame != NULL) {
      mtl51c->tid = frame->tid_b8;
      mtl518->tid = mtl51c->tid;
      mtl51c->v54 = frame->v54;
      mtl518->v54 = mtl51c->v54;
      mtl51c->f70 = frame->f70;
      mtl518->f70 = mtl51c->f70;
      NuMtlUpdate(mtl518);
      NuMtlUpdate(mtl51c);
    }
    f4d4 = 0.0f;
    i344 = 0;
    f4cc = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00515010
void ShopComputer::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplay::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (icons_scene != NULL) {
      NuGScnRemove(icons_scene);
      icons_scene = NULL;
    }
    if (mtl518 != NULL) {
      mtl518->tid = 0;
      NuMtlUpdate(mtl518);
    }
    if (mtl51c != NULL) {
      mtl51c->tid = 0;
      NuMtlUpdate(mtl51c);
    }
    for (i32 i = 0; i < 9; i++) {
      mtls[i]->tid = 0;
      NuMtlUpdate(mtls[i]);
    }
    i4c8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005150f0
i32 ShopComputer::IsMenuChanging() {
  if (!IsInteractiveMode()) {
    return 0;
  } else if (menu == NULL) {
    return 0;
  } else if (menu->f1c < 0.001f && menu->f8 > (f64)0.999f) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00515150
i32 ShopComputer::IsAnyMenuChanging() {
  i32 count = Unk006004d0("ShopComputer");
  for (i32 i = 0; i < count; i++) {
    ShopComputer *shop = (ShopComputer *)Unk00600530("ShopComputer", i);
    if (shop != NULL && shop->IsInteractiveMode()) {
      SHOPMENU_s *menu = shop->menu;
      if (menu != NULL && (!(menu->f1c < 0.001f) || !(menu->f8 > (f64)0.999f)))
        return 1;
    }
  }
  return 0;
}

extern f32 g_unk0085f678;
extern const f64 g_unk00851018;
extern const f64 g_unk00851b20;
extern const f64 g_unk00851438;
extern const f64 g_unk00854240;
extern const f64 g_unk00851460;
extern f32 g_unk00969630[16];
extern i16 g_unk009cd720;
i32 FUN_0073c990(f32 v);
void Text_MakeScore(u32 score, char *text);
i32 NuSpecialDrawAt(void *sp, numtx_s *m);
// This file's copy of the header static at 0x005145f0 (unk_00514340.cpp).
static void NuMtxMulInline(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + a[8] * b[0] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + a[12] * b[0] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

static inline f32 Lerp516e90(f32 a, f32 b, f32 t) {
  b = b - a;
  b = b * t;
  return a + b;
}

// STUB: LEGOBATMAN 0x00516e90
void ShopComputer::FUN_00516e90(i32 score, f32 x, f32 y, f32 scale, f32 spacing,
                                f32 alpha) {
  char buf[16];
  ShopTextVec pos;
  pos.x = x;
  pos.y = y;
  pos.z = depth;
  pos.w = 1.0f;
  f32 mod = 1.0f;
  i32 neg = score == -1;
  if (y > 0.5f && f4d4 != 0.0f) {
    mod = NuFabs(NuSinApprox(
        0x4000 - (i32)(i64)((f4cc * g_unk00851018 / f4d4 + g_unk00851018) *
                            g_unk00851b20)));
    mod = Lerp516e90(1.0f, mod, 0.5f);
    scale = mod * scale;
  }
  if (neg) {
    NuStrCpy(buf, TTab[g_unk009cd720]);
  } else {
    Text_MakeScore(score, buf);
  }
  RenderText(buf, &pos.x, scale, 0, 0x80, neg ? 0 : 0x80, 0,
             (u8)(alpha * g_unk00851438), 0, 0);
  if (!neg) {
    f32 len = (f32)NuStrLen(buf);
    len = len + (1.0f - len / g_unk00854240) * 2.0f;
    f32 k = len * mod;
    f32 a[4], b[4];
    f32 v[4];
    f32 *pp = &pos.x;
    pp[0] = pp[0] - k * spacing;
    FUN_005c40b0(a, pp);
    pp[0] = spacing * 2.0f * k + pp[0];
    FUN_005c40b0(b, pp);
    numtx_s m1, m2, m3;
    NuMtxCopyInline((f32 *)&m1, (f32 *)((char *)this + 0x120));
    NuMtxCopyInline((f32 *)&m2, g_unk00969630);
    f32 sv = mod * g_unk00851460 * alpha;
    v[0] = v[1] = v[2] = sv;
    m2.m00 = v[0];
    m2.m11 = v[1];
    m2.m22 = v[2];
    m2.m33 = 1.0f;
    NuMtxMulInline((f32 *)&m3, (f32 *)&m1, (f32 *)&m2);
    NuMtxCopyInline((f32 *)&m1, (f32 *)&m3);
    m1.m30 = a[0];
    m1.m31 = a[1];
    m1.m32 = a[2];
    m1.m33 = 1.0f;
    NuSpecialDrawAt(*(char **)((char *)WORLD + 0x2b04) + 0x9e0, &m1);
    m1.m30 = b[0];
    m1.m31 = b[1];
    m1.m32 = b[2];
    m1.m33 = 1.0f;
    NuSpecialDrawAt(*(char **)((char *)WORLD + 0x2b04) + 0x9e0, &m1);
  }
}

// GLOBAL: LEGOBATMAN 0x0085caec
extern const f32 g_unk0085caec;
// GLOBAL: LEGOBATMAN 0x0085f694
extern Unk00515dd0Col g_unk0085f694;
u32 FUN_004e8a30();
char *FUN_004e8a50(i32 n);
i32 FUN_004e8d90(i32 kind, i32 idx);
i32 FUN_004ed1e0(i32 index, i32 *out);

// STUB: LEGOBATMAN 0x00517290
void ShopComputer::FUN_00517290() {
  char *base = (char *)this;
  u32 menuIdx = FUN_004e8a30();
  i32 flag40;
  if (IsInteractiveMode() != 0 &&
      (g_unk0085caec <= *(f32 *)(base + 0x3a8) ||
       *(f32 *)(base + 0x394) <= (f64)0.999f) &&
      menuIdx <= 5) {
    flag40 = 1;
  } else {
    flag40 = 0;
  }
  char *m = *(char **)(base + 0x4a4);
  i32 count = *(i32 *)(m + 4);
  if (g_unk0085caec < *(f32 *)(m + 8) && count != 0) {
    i32 sel = *(i32 *)(m + 0x20);
    if (IsInteractiveMode() != 0 && *(char **)(base + 0x4a4) == base + 0x38c) {
      FUN_00515200((i32)FUN_004e8a50(sel), 0, 1);
    }
    m = *(char **)(base + 0x4a4);
    i32 isMenu2 = (m == base + 0x3dc);
    i32 isMenu0 = (m == base + 0x38c);
    f32 off0 = (f32)sel * (0.13f / 1.8f) -
               (0.13f / 1.8f) * (f32)(*(i32 *)(m + 4)) * *(f32 *)(m + 0x18);
    i32 i = 0;
    i32 byteoff = sel * 4 - 0x10;
    for (;;) {
      i32 j = sel + i - 4;
      i32 off2 = byteoff;
      if (j >= count) {
        j = sel - count + i - 4;
        off2 -= count * 4;
      }
      if (j < 0) {
        j += count;
        off2 += count * 4;
      }
      if (*(char **)(base + 0x4a4) == base + 0x38c && flag40 != 0 && j == sel) {
        goto next;
      }
      {
        void *mat = 0;
        if (isMenu2 != 0) {
          i32 tmp = 0;
          i32 ch = FUN_004ed1e0(j, &tmp);
          i32 k = i;
          if (k >= 9) {
            k = 9;
          }
          Unk00515dd0Icon *ic = (Unk00515dd0Icon *)GetCharacterIconMaterial(
              (WORLDINFO_s *)g_unk00960894, ch, 0);
          if (ic == 0) {
            mat = ((void **)menu_data[0].icons)[1];
          } else {
            Unk00515dd0Mtl *mt = (Unk00515dd0Mtl *)mtls[k];
            mat = mt;
            mt->col =
                (tmp == 0) ? g_unk0085f694 : *(Unk00515dd0Col *)&g_unk0085f688;
            mt->f70 = ic->f70;
            i16 s = (i16)(*(u16 *)((char *)ic + 0x74));
            mt->s74 = (s != 0) ? s : (i16)ic->fb8;
            NuMtlUpdate((SCMTL_s *)mt);
          }
        }
        f32 x = (f32)(i - 4) * (0.13f / 1.8f) + off0 + (f64)0.5;
        f32 t = (x > 0.5f && j != sel)
                    ? *(f32 *)((*(char **)(base + 0x4a4)) + 0x1c)
                    : -*(f32 *)((*(char **)(base + 0x4a4)) + 0x1c);
        t = t * (f64)0.3f + x;
        f32 d = t - 0.5;
        f32 ad = d;
        *(u32 *)&ad &= 0x7fffffff;
        if (!(0.325f < ad)) {
          ShopTextVec pos(t, 0.5f, 0.0f, 1.0f);
          f32 e = (d + (f64)0.325f) / (f64)0.65f;
          if (e < 0.0) {
            e = 0.0f;
          }
          if (e > 1.0) {
            e = 1.0f;
          }
          f32 sn = NuSinApprox(0x4000 - FUN_0073c990(e * -32768.0));
          f32 asn = sn;
          *(u32 *)&asn &= 0x7fffffff;
          u8 a = (u8)(i32)((1.0f - asn) * 128.0 * *(f32 *)(m + 8));
          f32 savedDepth = depth;
          u32 col = Unk_00512cf0(0xff, 0xff, 0xff, a,
                                 *(Unk00512cf0Mtl **)(base + 0x518), 1);
          count = 1;
          i32 r = FUN_004e8d90(FUN_004e8a30(), j);
          if (isMenu0 == 0) {
            if (r == -1) {
              col = Unk_00512cf0(0xff, 0, 0, a,
                                 *(Unk00512cf0Mtl **)(base + 0x518), 1);
            } else if (r > 0) {
              col = Unk_00512cf0(0, 0xff, 0, a,
                                 *(Unk00512cf0Mtl **)(base + 0x518), 1);
            }
          }
          if (isMenu2 != 0 && *(char **)(base + 0x518) != 0) {
            RenderSquare(
                pos,
                *(f32 *)(*(char **)(*(char **)(base + 0x4a4) + 0x10) + off2) *
                    0.1f,
                col, *(numtl_s **)(base + 0x518), depth);
            depth = depth + 0.05f;
          }
          void *mat2;
          if (*(u32 *)&sn != 0) {
            if (isMenu2 != 0) {
              mat2 = mat;
            } else {
              mat2 = *(void **)(*(char **)(*(char **)(base + 0x4a4)) + off2);
            }
          } else if (isMenu2 != 0) {
            mat2 = mat;
          } else {
            mat2 = *(void **)menu_data[0].icons;
          }
          if (mat2 != 0) {
            u32 col2;
            if (isMenu2 != 0 && *(u32 *)&sn == 0) {
              col2 = Unk_00512cf0(0, 0, 0, a, (Unk00512cf0Mtl *)mat2, 1);
            } else {
              col2 =
                  Unk_00512cf0(0xff, 0xff, 0xff, a, (Unk00512cf0Mtl *)mat2, 1);
            }
            RenderSquare(
                pos,
                *(f32 *)(*(char **)(*(char **)(base + 0x4a4) + 0x10) + off2) *
                    0.1f,
                col2, (numtl_s *)mat2, depth);
          }
          if (*(u32 *)&sn == 0 && *(char **)(base + 0x4a4) != base + 0x38c &&
              isMenu2 == 0 && mtl51c != 0) {
            depth = depth + 0.05f;
            RenderSquare(
                pos,
                *(f32 *)(*(char **)(*(char **)(base + 0x4a4) + 0x10) + off2) *
                    (0.05f * 2.25),
                col, (numtl_s *)mtl51c, depth);
          }
          depth = savedDepth;
        }
      }
    next:
      byteoff += 4;
      i++;
      if (i - 4 > 4) {
        break;
      }
    }
  }
  char *icn = (char *)((void **)menu_data[0].icons)[menuIdx];
  if (flag40 != 0 && icn != 0) {
    ShopTextVec pos(0.5f, f4a8, 0.0f, 1.0f);
    u8 r = 0xff;
    u8 g = 0xff;
    u8 b = 0xff;
    if (!DynamicMaterialManager::IsDynamicMaterial((numtl_s *)icn)) {
      r = (u8)(i32)(*(f32 *)(icn + 0x54) * 255.0);
      g = (u8)(i32)(*(f32 *)(icn + 0x58) * 255.0);
      b = (u8)(i32)(255.0 * *(f32 *)(icn + 0x5c));
    }
    u32 col = ((((u32)b | 0x7f00) << 8 | g) << 8) | r;
    RenderSquare(pos, *(f32 *)(base + 0x4ac) * 0.1f, col, (numtl_s *)icn,
                 depth);
  }
}

i32 *GetUnk00943d74Ptr();
// GLOBAL: LEGOBATMAN 0x0085f674
extern const f32 g_unk0085f674; // 0.1f

// FUNCTION: LEGOBATMAN 0x00517ba0
void ShopComputer::FUN_00517ba0() {
  FUN_00516e90(*(i32 *)(g_unk009c59cc + 0x7bd0), 0.5f, 0.14f, 0.6f * 0.1f,
               0.008f, 1.0f);
}

// FUNCTION: LEGOBATMAN 0x00517c00
void ShopComputer::FUN_00517c00() {
  if (menu == &menu_data[4]) {
    f32 depth_f = depth;
    ShopTextVec off;
    ShopTextVec pos;
    off.x = g_unk00945d60 * depth_f;
    off.y = g_unk00945d64 * depth_f;
    off.z = depth_f * g_unk00945d68;
    pos.x = g_unk00945df0 + off.x;
    pos.y = g_unk00945df4 + off.y;
    pos.z = g_unk00945df8 + off.z;
    FUN_005155a0((char *)GetUnk00943d74Ptr(), &pos.x, g_unk0085f674,
                 FUN_004e8b50());
  }
}

struct Unk517cd0Menu {
  char pad0[8];
  f32 f8;
};
struct Unk517cd0 {
  char pad0[0x4a4];
  Unk517cd0Menu *menu;
  void FUN_00517cd0(void *arg);
};

// FUNCTION: LEGOBATMAN 0x00517cd0
void Unk517cd0::FUN_00517cd0(void *arg) {
  f32 v = menu ? menu->f8 : 0.0f;
  if (arg)
    ((ShopComputer *)this)
        ->FUN_00516e90((i32)arg, 0.5f, 0.85f, 0.06000000238418579f, 0.008f, v);
}

struct __declspec(align(16)) Unk517d90Vec {
  f32 x, y, z, w;
};
struct Unk517d90 {
  char pad0[0x22c];
  f32 f22c;
  char pad230[0x4a4 - 0x230];
  Unk517cd0Menu *menu;
  i32 RenderText(char *text, Unk517d90Vec *v, f32 s, i32 a, i32 b, i32 c, i32 d,
                 i32 e, i32 f, i32 g);
  i32 FUN_00401bdb(i32 a, i32 b, i32 c);
  void FUN_00401334(i32 a);
  void FUN_00517d90();
  void FUN_00517d40();
};
extern i16 *DAT_00ac6f24;
extern const f64 g_unk00851038;
extern const f32 g_unk0085f7d4;
extern const f64 g_unk0085f7c8;
extern char **TTab;
i32 FUN_004021a8();
i32 FUN_00401ff5();
i32 FUN_00402810();

// FUNCTION: LEGOBATMAN 0x00517d40
void Unk517d90::FUN_00517d40() {
  i32 a = FUN_004021a8();
  i32 b = FUN_00401ff5();
  if (FUN_00402810() < 0 || FUN_00401bdb(a, b, 1) != 0)
    FUN_00401334(FUN_00402810());
}

// FUNCTION: LEGOBATMAN 0x00517d90
void Unk517d90::FUN_00517d90() {
  if (DAT_00ac6f24 != 0 && *DAT_00ac6f24 >= 0) {
    Unk517d90Vec v;
    v.x = 0.5f;
    v.y = 0.75f;
    v.z = 0.0f;
    v.w = 1.0f;
    f22c = (f32)(f22c + g_unk00851038);
    i32 alpha;
    *(u8 *)&alpha = menu ? (u8)(i32)(menu->f8 * 128.0) : 0;
    i32 r = RenderText(TTab[*DAT_00ac6f24], &v, g_unk0085f7d4, 0, 0x80, 0x80,
                       0x80, alpha, 0x38, 1);
    v.y = v.y - (f32)r * g_unk0085f7c8;
    RenderText(TTab[*DAT_00ac6f24], &v, g_unk0085f7d4, 0, 0x80, 0x80, 0x80,
               alpha, 0x38, 0);
  } else {
    i32 a = FUN_004021a8();
    i32 b = FUN_00401ff5();
    i32 c = FUN_00402810();
    if (c < 0 || FUN_00401bdb(a, b, 1) != 0)
      FUN_00401334(FUN_00402810());
  }
}

// GLOBAL: LEGOBATMAN 0x0085f724
extern const f32 g_unk0085f724;
// GLOBAL: LEGOBATMAN 0x0085caec
extern const f32 g_unk0085caec;
u32 FUN_004e8a30();

// FUNCTION: LEGOBATMAN 0x00517f60
void ShopComputer::FUN_00517f60() {
  char *base = (char *)this;
  depth = 0.0f;
  if (villain_mode != 0) {
    if (IsInteractiveMode() != 0 && f4b4 < 2.0f && f4b4 > 0.6f) {
      FUN_00515dd0();
      goto tail;
    }
    if (villain_mode != 0 && (IsInteractiveMode() == 0 || !(f4b4 > 2.0f)) &&
        (IsInteractiveMode() != 0 || !(f4b0 < 1.0f)))
      goto tail;
  }
  RenderBackground(0x80, 0x80, 0x80, 0);
  depth = 0.1f;
  FUN_00517290();
  FUN_00516e90(*(i32 *)(g_unk009c59cc + 0x7bd0), 0.5f, 0.14f, 0.060000002f,
               0.008f, 1.0f);
  if (FUN_004e5960() != 0 && *(void **)(base + 0x4a4) != base + 0x38c) {
    switch (FUN_004e8a30()) {
    case 0:
      ((Unk517d90 *)this)->FUN_00517d90();
      break;
    case 3:
      FUN_00517c00();
      break;
    case 4:
      FUN_00515540();
      break;
    case 1:
    case 2:
    case 5:
      ((Unk517d90 *)this)->FUN_00517d40();
    }
  }
  if (villain_mode == 0) {
    u8 a = (u8)(i32)(f380 * 128.0);
    if (a > 0) {
      depth += 0.05f;
      FUN_00515860();
    }
  }
tail:
  depth += 0.05f;
  if (white_noise > 0.001f)
    FUN_005c6660(white_noise);
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}

// FUNCTION: LEGOBATMAN 0x0060cea0
__declspec(noinline) void GameDrawMenuEntry(MENU_s *menu, char *text) {
  if (Paused != 0) {
    dme_align = PauseMenus_Align;
    menu->draw_x = PauseMenus_X;
  }
  DrawMenuEntryEx(menu, text, MenuA);
}

struct Unk00ad69e4 {
  i16 menu;
  u16 pad2;
  u32 pad4[(0xe0 - 4) / 4];
};

struct Unk0099e4e0 {
  i32 id;
  u32 pad4[(0x1c - 4) / 4];
};

// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
// GLOBAL: LEGOBATMAN 0x00ad69e4
extern Unk00ad69e4 g_unk00ad69e4[];
// GLOBAL: LEGOBATMAN 0x0099e4e0
extern Unk0099e4e0 g_unk0099e4e0[];

// FUNCTION: LEGOBATMAN 0x0060cee0
i32 GetMenuID() {
  i16 menu = g_unk00ad69e4[g_unk0099e384].menu;
  if (menu == -1) {
    return -1;
  }
  return g_unk0099e4e0[menu].id;
}

// FUNCTION: LEGOBATMAN 0x0060cf10
i32 GetParentMenuID() {
  i32 i = g_unk0099e384;
  if (i <= 1) {
    return -1;
  }
  i--;
  i16 menu = g_unk00ad69e4[i].menu;
  if (menu == -1) {
    return -1;
  }
  return g_unk0099e4e0[g_unk00ad69e4[i].menu].id;
}

struct PlayerView_0060cfb0 {
  char pad0[0x1fc];
  u32 flags;
  char pad1[0x15b0 - 0x200];
  u16 w;
};
extern PlayerView_0060cfb0 *Player[];
extern u16 g_unk00aca814[];
extern u8 g_unk00aca818[];
extern u8 g_unk00aca81a[];

// FUNCTION: LEGOBATMAN 0x0060cfb0
void MakeMenuPacket() {
  i32 i = 0;
  do {
    PlayerView_0060cfb0 *p = Player[i];
    if (p != NULL) {
      g_unk00aca814[i] = p->w;
      g_unk00aca818[i] = (p->flags >> 7) & 1;
    } else {
      g_unk00aca814[i] = 0xffff;
      g_unk00aca818[i] = 0;
    }
    g_unk00aca81a[i] = 0;
    i++;
  } while (i < 2);
}

// FUNCTION: LEGOBATMAN 0x0060cf50
i32 MenuHasParentWithId(i32 id) {
  i32 i = g_unk0099e384 - 1;
  if (i > 0) {
    Unk00ad69e4 *p = &g_unk00ad69e4[i];
    do {
      i16 menu = p->menu;
      if (menu >= 0 && g_unk0099e4e0[menu].id == id) {
        return 1;
      }
      i--;
      p--;
    } while (i > 0);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060d010
void Unk_0060d010(void) {}

// FUNCTION: LEGOBATMAN 0x0060d020
void Unk_0060d020(void) {}

// FUNCTION: LEGOBATMAN 0x0060d6c0
LEVELDATA *Level_FindByName(char *name, i32 *idx_out) {
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (NuStrICmp(LDataList[i].name, name) == 0) {
      if (idx_out != 0) {
        *idx_out = i;
      }

      return &LDataList[i];
    }
  }

  if (idx_out != 0) {
    *idx_out = -1;
  }

  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060d730
LEVELDATA *Level_FindByFlags(u32 mask, u32 value, i32 *idx_out) {
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if ((LDataList[i].flags & mask) == value) {
      if (idx_out != 0) {
        *idx_out = i;
      }
      return &LDataList[i];
    }
  }

  if (idx_out != 0) {
    *idx_out = -1;
  }
  return 0;
}

typedef struct nufpcomjmp_s {
  char *name;
  void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
void NuFParPushCom2(NUFPAR *parser, nufpcomjmp_s *a, nufpcomjmp_s *b);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00aca828
extern LEVELDATA *levelconfig_ldata;
// GLOBAL: LEGOBATMAN 0x0096324c
extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[];

typedef void (*LEVELFIXUPFN)(void);

// Batman's table carries ten callbacks (saga has seven), copied to
// LEVELDATA +0x68..+0x8c.
typedef struct LEVELFIXUP {
  char *name;
  LEVELDATA **level;
  LEVELFIXUPFN fns[10]; // 0x08
} LEVELFIXUP;

// from saga legoapi/world/level.cpp
// FUNCTION: LEGOBATMAN 0x0060d7a0
void Levels_FixUp(LEVELFIXUP *fixup) {
  if (fixup == NULL) {
    return;
  }
  for (; fixup->name != NULL; fixup++) {
    if (fixup->level == NULL || *fixup->level != NULL) {
      continue;
    }
    LEVELDATA *level = Level_FindByName(fixup->name, NULL);
    *fixup->level = level;
    if (level == NULL) {
      continue;
    }
    if (fixup->fns[0] != NULL) {
      level->fns[0] = fixup->fns[0];
    }
    if (fixup->fns[1] != NULL) {
      level->fns[1] = fixup->fns[1];
    }
    if (fixup->fns[2] != NULL) {
      level->fns[2] = fixup->fns[2];
    }
    if (fixup->fns[3] != NULL) {
      level->fns[3] = fixup->fns[3];
    }
    if (fixup->fns[4] != NULL) {
      level->fns[4] = fixup->fns[4];
    }
    if (fixup->fns[5] != NULL) {
      level->fns[5] = fixup->fns[5];
    }
    if (fixup->fns[6] != NULL) {
      level->fns[6] = fixup->fns[6];
    }
    if (fixup->fns[7] != NULL) {
      level->fns[7] = fixup->fns[7];
    }
    if (fixup->fns[8] != NULL) {
      level->fns[8] = fixup->fns[8];
    }
    if (fixup->fns[9] != NULL) {
      level->fns[9] = fixup->fns[9];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060d920
void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer,
                            nufpcomjmp_s *keywords) {
  NUFPAR *parser = NuFParCreateMem("levelbeforeload", buffer, 0xffff);
  if (parser == 0) {
    return;
  }

  levelconfig_ldata = level;
  NuFParPushCom2(parser, LevelConfig_BeforeLoad_GenericKeywords, keywords);
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      NuFParInterpretWord(parser);
    }
  }
  NuFParDestroy(parser);
}

f32 NuFParGetFloat(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x0060e510
void LC_AL_conveyor(NUFPAR *fp) {
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "xspeed") == 0) {
      levelconfig_ldata->conveyor_x_speed = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "zspeed") == 0) {
      levelconfig_ldata->conveyor_z_speed = NuFParGetFloat(fp);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00963278
extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[];

// FUNCTION: LEGOBATMAN 0x0060e5b0
void LevelConfig_AfterLoad(LEVELDATA *level, char *buffer,
                           nufpcomjmp_s *keywords) {
  NUFPAR *parser = NuFParCreateMem("levelafterload", buffer, 0xffff);
  if (parser == 0) {
    return;
  }

  levelconfig_ldata = level;
  NuFParPushCom2(parser, LevelConfig_AfterLoad_GenericKeywords, keywords);
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      NuFParInterpretWord(parser);
    }
  }
  NuFParDestroy(parser);

  if (level->blob_shadow_fade_near > level->blob_shadow_fade_far) {
    level->blob_shadow_fade_near = level->blob_shadow_fade_far;
  }
  level->flags |= 1;
}

typedef struct LEVELOBJECT {
  u8 kind;
  u8 pad_01;
  u16 reflection;
  char *name;
} LEVELOBJECT;

// GLOBAL: LEGOBATMAN 0x00aca8e0
extern i32 LEVELOBJECTCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca8e4
static i32 LEVELOBJECTMAX;
// GLOBAL: LEGOBATMAN 0x00aca8ec
extern char *ExtraLevelObject_NameTable;
// GLOBAL: LEGOBATMAN 0x00aca8f4
extern i32 ExtraLevelObject_NameTableIndex;
// GLOBAL: LEGOBATMAN 0x00aca8f0
extern i32 ExtraLevelObject_NameTableSize;
// GLOBAL: LEGOBATMAN 0x00aca8dc
extern LEVELOBJECT *ObjTabList;
// GLOBAL: LEGOBATMAN 0x00aca8e8
extern i32 EXTRALEVELOBJECTCOUNT;

void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *g_unk00aca554_ad;

struct LEVELSPLINE {
  struct nugscn_s **scene;
  const char *name;
  u16 min_points;
  u16 max_points;
  i16 level;
  i16 area;
};

// GLOBAL: LEGOBATMAN 0x00aca8d4
extern LEVELSPLINE *LevSplList;
// GLOBAL: LEGOBATMAN 0x00aca8d8
extern i32 LEVELSPLINECOUNT;
// GLOBAL: LEGOBATMAN 0x00963188
extern i32 levspl_i_start;
// GLOBAL: LEGOBATMAN 0x0096318c
extern i32 levspl_i_startcam;

// FUNCTION: LEGOBATMAN 0x0060e640
void LevelSplines_InitForGame(LEVELSPLINE *splines) {
  LevSplList = splines;
  LEVELSPLINECOUNT = 0;

  if (splines == 0) {
    return;
  }

  for (LEVELSPLINE *spline = splines; spline->name != 0; ++spline) {
    if (levspl_i_start == -1 && NuStrICmp(spline->name, "start") == 0) {
      levspl_i_start = LEVELSPLINECOUNT;
    } else if (levspl_i_startcam == -1 &&
               NuStrICmp(spline->name, "start_cam") == 0) {
      levspl_i_startcam = LEVELSPLINECOUNT;
    }
    ++LEVELSPLINECOUNT;
  }
}

// GLOBAL: LEGOBATMAN 0x00acb6bc
extern i32 RenderHubFromCutscenePlayer;

struct Unk60f100Mission;
Unk60f100Mission *Mission_Active(void *ms);
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

// from saga legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060e6d0
void LevelSplines_InitForLevel(WORLDINFO_s *world) {
  char name[64];
  i32 i;
  u32 size;
// WORLDINFO +0x2b08, saga camera_splines.
#define splines (*(nugspline_s ***)world->pad6)

  world->buf104.addr = (world->buf104.addr + 3u) & ~3u;
  splines = (nugspline_s **)world->buf104.void_ptr;
  size = LEVELSPLINECOUNT * sizeof(*splines);
  world->buf104.addr += size;
  memset(splines, 0, size);
  if (LevSplList == NULL) {
    return;
  }
  for (i = 0; i < LEVELSPLINECOUNT; ++i) {
    nugscn_s *scene;
    nugspline_s *spline;
    if ((LevSplList[i].area != -1 && world->i124 != LevSplList[i].area) ||
        (LevSplList[i].level != -1 &&
         world->level_idx != LevSplList[i].level)) {
      continue;
    }
    scene =
        *(LevSplList[i].scene != NULL ? LevSplList[i].scene : &world->scn140);
    if (scene != NULL) {
      splines[i] =
          (nugspline_s *)edSpline_SplineFind(world, (char *)LevSplList[i].name);
      if (splines[i] != NULL) {
        if (LevSplList[i].min_points > 0 &&
            splines[i]->length < LevSplList[i].min_points) {
          splines[i] = NULL;
        } else if (LevSplList[i].max_points > 0 &&
                   LevSplList[i].max_points >= LevSplList[i].min_points &&
                   splines[i]->length > LevSplList[i].max_points) {
          splines[i] = NULL;
        }
      }
    }
    if (levspl_i_start != -1) {
      name[0] = '\0';
      if (Mission_Active(NULL) != NULL) {
        NuStrCpy(name, "bounty_start");
      } else if (world->i124 != -1 &&
                 (g_unk00aca554_ad[world->i124].flags & 0x40) &&
                 RenderHubFromCutscenePlayer != 0) {
        NuStrCpy(name, "shop_start");
      }
      if (name[0] != '\0') {
        spline = NuSplineFind(scene, name);
        if (spline != NULL && spline->length >= 2) {
          splines[levspl_i_start] = spline;
          if (levspl_i_startcam != -1) {
            splines[levspl_i_startcam] = NULL;
          }
        }
      }
    }
  }
#undef splines
}

// GLOBAL: LEGOBATMAN 0x00963198
extern i32 LEVOBJREF_FIRSTOBJ;
// GLOBAL: LEGOBATMAN 0x0096319c
extern i32 LEVOBJREF_LASTOBJ;
// GLOBAL: LEGOBATMAN 0x009631a0
extern i32 LEVOBJREF_FIRSTREFOBJ;
// GLOBAL: LEGOBATMAN 0x009631a4
extern i32 LEVOBJREF_LASTREFOBJ;

void FUN_0060d010(i32 size);

// from saga legoapi/world/levelobjects.cpp
// FUNCTION: LEGOBATMAN 0x0060e8e0
// LEVELOBJECTMAX is a file static (Mac: local bss); as an extern its store
// was scheduled the same wherever it stood.
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end,
                              i32 max, i32 name_table_size) {
  LEVOBJREF_FIRSTOBJ = -1;
  LEVOBJREF_LASTOBJ = -1;
  LEVOBJREF_FIRSTREFOBJ = -1;
  LEVOBJREF_LASTREFOBJ = -1;
  LEVELOBJECTMAX = max;
  ObjTabList = tab;
  LEVELOBJECTCOUNT = 0;

  for (; tab->kind != 0xff; ++tab, ++LEVELOBJECTCOUNT) {
    if (tab->reflection == 1) {
      LEVOBJREF_LASTOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTOBJ == -1) {
        LEVOBJREF_FIRSTOBJ = LEVELOBJECTCOUNT;
      }
    }
    if (tab->reflection == 2) {
      LEVOBJREF_LASTREFOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTREFOBJ == -1) {
        LEVOBJREF_FIRSTREFOBJ = LEVELOBJECTCOUNT;
      }
    }
  }

  const i32 object_range = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ;
  const i32 reflection_range = LEVOBJREF_LASTREFOBJ - LEVOBJREF_FIRSTREFOBJ;
  if (reflection_range < object_range) {
    LEVOBJREF_LASTOBJ = LEVOBJREF_FIRSTOBJ + reflection_range;
  } else if (reflection_range > object_range) {
    LEVOBJREF_LASTREFOBJ = LEVOBJREF_FIRSTREFOBJ + object_range;
  }

  if (name_table_size > 0) {
    u8 *table = buf->u8_ptr;
    ExtraLevelObject_NameTable = (char *)table;
    table += name_table_size;
    buf->u8_ptr = table;
    if (table < buf_end->u8_ptr) {
      ExtraLevelObject_NameTableSize = name_table_size;
      return;
    }
    ExtraLevelObject_NameTableSize = name_table_size;
    FUN_0060d010(name_table_size);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e9c0
i32 LevelObject_AddExtra(char *name, i32 kind) {
  if (LEVELOBJECTCOUNT >= LEVELOBJECTMAX)
    return 0;
  if (ExtraLevelObject_NameTable == 0)
    return 0;
  i32 nameLen = NuStrLen(name);
  i32 index = ExtraLevelObject_NameTableIndex;
  if (index + nameLen + 1 >= ExtraLevelObject_NameTableSize)
    return 0;
  ObjTabList[LEVELOBJECTCOUNT].kind = (u8)kind;
  char *nameDest = ExtraLevelObject_NameTable + index;
  ObjTabList[LEVELOBJECTCOUNT].name = nameDest;
  LEVELOBJECTCOUNT++;
  EXTRALEVELOBJECTCOUNT++;
  NuStrCpy(nameDest, name);
  ExtraLevelObject_NameTableIndex += nameLen + 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0060ec80
i32 LevelObject_FindIndexFromName(char *name) {
  if (ObjTabList == 0)
    return -1;
  for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// GLOBAL: LEGOBATMAN 0x00aa0568
extern char ConfigBuffer[];

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);
i32 Text_StripComments(char *in, char *out, i32 flag);

extern "C" int NuSpecialExistsFn(void *sp);
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" i32 FindPlatInst(i32 instance);

// FUNCTION: LEGOBATMAN 0x0060ecd0
void LevObj_FixUpPlatIDs(WORLDINFO_s *scene) {
  i32 i;
  if (ObjTabList != 0) {
    for (i = 0; i < LEVELOBJECTCOUNT; i++) {
      scene->lev_objs[i].platform_id = (i16)0xffff;
      if (scene->terrain != 0 &&
          NuSpecialExistsFn(&scene->lev_objs[i].special) != 0 &&
          ObjTabList[i].kind == 1) {
        scene->lev_objs[i].platform_id =
            FindPlatInst(NuSpecialGetInstanceix(&scene->lev_objs[i].special));
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060ed60
void *LevObj_FindByPlatID(WORLDINFO_s *world, i32 platform_id) {
  LEVEL_OBJECT_RUNTIME_s *object = world->lev_objs;
  i32 i;
  for (i = 0; i < LEVELOBJECTCOUNT; ++i, ++object) {
    if (object->platform_id == platform_id) {
      return object;
    }
  }
  return NULL;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060eda0
char *LevelObject_FindNameFromIndex(i32 index) {
  char *name = "";
  if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
    return name;
  }
  name = ObjTabList[index].name;
  return name;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060edd0
i32 LevelObject_GetReflection(i32 index) {
  if (index != -1 && index >= LEVOBJREF_FIRSTOBJ &&
      index <= LEVOBJREF_LASTOBJ) {
    return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
  }
  return index;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060ee00
i32 LevelObject_FindIndexFromName_RefOnly(char *name) {
  i32 end;
  i32 i;
  if (ObjTabList == NULL) {
    return -1;
  }
  if (LEVOBJREF_FIRSTOBJ == -1) {
    return -1;
  }
  end = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ + 1;
  for (i = LEVOBJREF_FIRSTOBJ; i < end; ++i) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060ee60
void Level_LoadConfigFile(WORLDINFO_s *world) {
  char name[128];

  ConfigBuffer[0] = '\0';
  NuSPrintf(name, "%s.txt", world->config_file);

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  i32 bytesRead = NuFileLoadBuffer(name, world->buf104.void_ptr, 0x10000);
  world->config_count = bytesRead;
  if (bytesRead > 0) {
    ((char *)world->buf104.void_ptr)[bytesRead] = '\0';
    bytesRead =
        Text_StripComments((char *)world->buf104.void_ptr, ConfigBuffer, 1);
    world->config_count = bytesRead;
  }
}

i32 NuFParGetInt(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x0060d8b0
void LC_BL_mipmapmode(NUFPAR *parser) {
  levelconfig_ldata->mipmapmode = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d8e0
void LC_BL_max_ter_groups(NUFPAR *parser) {
  levelconfig_ldata->max_ter_groups = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d900
void LC_BL_max_ter_platforms(NUFPAR *parser) {
  levelconfig_ldata->max_ter_platforms = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da30
void LC_AL_backr_top(NUFPAR *parser) {
  levelconfig_ldata->backr_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da50
void LC_AL_backg_top(NUFPAR *parser) {
  levelconfig_ldata->backg_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da70
void LC_AL_backb_top(NUFPAR *parser) {
  levelconfig_ldata->backb_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da90
void LC_AL_backr_bottom(NUFPAR *parser) {
  levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dab0
void LC_AL_backg_bottom(NUFPAR *parser) {
  levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dad0
void LC_AL_backb_bottom(NUFPAR *parser) {
  levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc20
void LC_AL_hover_height(NUFPAR *parser) {
  levelconfig_ldata->hover_height = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc40
void LC_AL_blobshadow_alpha(NUFPAR *parser) {
  levelconfig_ldata->blobshadow_alpha = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc60
void LC_AL_blobshadow_fadenear(NUFPAR *parser) {
  levelconfig_ldata->blob_shadow_fade_near = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc80
void LC_AL_blobshadow_fadefar(NUFPAR *parser) {
  levelconfig_ldata->blob_shadow_fade_far = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dca0
void LC_AL_reflect_range(NUFPAR *parser) {
  levelconfig_ldata->reflect_range = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dcc0
void LC_AL_reflect_y(NUFPAR *parser) {
  levelconfig_ldata->reflect_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e0f0
void LC_AL_cam_tilt(NUFPAR *parser) {
  levelconfig_ldata->cam_tilt = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e110
void LC_AL_raycaststep(NUFPAR *parser) {
  levelconfig_ldata->raycaststep = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e130
void LC_AL_plat_scan_dist(NUFPAR *parser) {
  levelconfig_ldata->plat_scan_dist = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e150
void LC_AL_waterripple_startcol_r(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e170
void LC_AL_waterripple_startcol_g(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e190
void LC_AL_waterripple_startcol_b(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1b0
void LC_AL_waterripple_startcol_a(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1d0
void LC_AL_waterripple_endcol_r(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1f0
void LC_AL_waterripple_endcol_g(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e210
void LC_AL_waterripple_endcol_b(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e230
void LC_AL_waterripple_endcol_a(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e250
void LC_AL_waterripple_life(NUFPAR *parser) {
  levelconfig_ldata->waterripple_life = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e340
void LC_AL_cam_look_rot_mul_x(NUFPAR *parser) {
  levelconfig_ldata->cam_look_rot_mul_x = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e360
void LC_AL_cam_look_rot_mul_y(NUFPAR *parser) {
  levelconfig_ldata->cam_look_rot_mul_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e380
void LC_AL_campos_seek(NUFPAR *parser) {
  levelconfig_ldata->campos_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e3a0
void LC_AL_camang_seek(NUFPAR *parser) {
  levelconfig_ldata->camang_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e3c0
void LC_AL_shadowtype(NUFPAR *parser) {
  levelconfig_ldata->shadowtype = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e590
void LC_AL_char_clip_dist(NUFPAR *parser) {
  levelconfig_ldata->char_clip_dist = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d9a0
void LC_AL_backr(NUFPAR *parser) {
  levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backr_top = levelconfig_ldata->backr_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060d9d0
void LC_AL_backg(NUFPAR *parser) {
  levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backg_top = levelconfig_ldata->backg_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060da00
void LC_AL_backb(NUFPAR *parser) {
  levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backb_top = levelconfig_ldata->backb_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060d8d0
void LC_BL_fix_strobing_anims(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x100;
}

// FUNCTION: LEGOBATMAN 0x0060dce0
static void LC_AL_SetFlags(NUFPAR *parser, u32 flag) {
  levelconfig_ldata->flags |= flag;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~flag;
}

// Keeps LC_AL_SetFlags alive and static until a caller of it is in this file.
void Unk_InlineUser_0060dce0(NUFPAR *parser, u32 a, u32 b) {
  LC_AL_SetFlags(parser, a);
  LC_AL_SetFlags(parser, b);
}

// FUNCTION: LEGOBATMAN 0x0060dd20
void LC_AL_metal(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x1000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x1000;
}

// FUNCTION: LEGOBATMAN 0x0060dd70
void LC_AL_in_space(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x40000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x40000;
}

// FUNCTION: LEGOBATMAN 0x0060ddc0
void LC_AL_override_nopickupgravity(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x400000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x400000;
}

// FUNCTION: LEGOBATMAN 0x0060ded0
void LC_AL_pickups_to_panel(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x80000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x80000;
}

// FUNCTION: LEGOBATMAN 0x0060df20
void LC_AL_forget_takeovers(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x100000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x100000;
}

// FUNCTION: LEGOBATMAN 0x0060df70
void LC_AL_narrow_socks(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x200000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x200000;
}

// FUNCTION: LEGOBATMAN 0x0060dfc0
void LC_AL_camera_rain(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x4000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x4000;
}

// FUNCTION: LEGOBATMAN 0x0060e010
void LC_AL_terrain_rain(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x8000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x8000;
}

// FUNCTION: LEGOBATMAN 0x0060e060
void LC_AL_double_score(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x800;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x800;
}

// FUNCTION: LEGOBATMAN 0x0060e0b0
void LC_AL_flat_terrain(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x10;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x10;
}

i32 GetSfxId(char *name);

// FUNCTION: LEGOBATMAN 0x0060daf0
void LC_AL_farclip_hack(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.1f)
    v = 0.1f;
  else if (v > 50.0f)
    v = 50.0f;
  levelconfig_ldata->farclip_hack = v;
}

// FUNCTION: LEGOBATMAN 0x0060db70
void LC_AL_farclip(NUFPAR *parser) {
  i32 v = NuFParGetInt(parser);
  if (v < 10)
    v = 10;
  else if (v > 20000)
    v = 20000;
  levelconfig_ldata->farclip = v;
}

// FUNCTION: LEGOBATMAN 0x0060dbb0
void LC_AL_nearclip(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.001f)
    v = 0.001f;
  else if (v > 1.0f)
    v = 1.0f;
  levelconfig_ldata->nearclip = v;
}

// FUNCTION: LEGOBATMAN 0x0060de10
void LC_AL_hidden_icons(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0) {
      levelconfig_ldata->flags &= ~0x800000;
      return;
    }
    if (NuStrICmp(parser->word_buf, "off") == 0)
      levelconfig_ldata->flags |= 0x800000;
  }
}

// FUNCTION: LEGOBATMAN 0x0060de70
void LC_AL_underwater_hidden_icons(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0) {
      levelconfig_ldata->flags |= 0x10000000;
      return;
    }
    if (NuStrICmp(parser->word_buf, "off") == 0)
      levelconfig_ldata->flags &= ~0x10000000;
  }
}

// FUNCTION: LEGOBATMAN 0x0060e270
void LC_AL_cam_pullback_dist(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.0f)
    v = 0.0f;
  levelconfig_ldata->cam_pullback_dist = v;
}

// FUNCTION: LEGOBATMAN 0x0060e2c0
void LC_AL_cam_lateral_dist(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.0f)
    v = 0.0f;
  levelconfig_ldata->cam_lateral_dist = v;
}

// FUNCTION: LEGOBATMAN 0x0060e310
void LC_AL_cam_look_rot_mul(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  levelconfig_ldata->cam_look_rot_mul_y = v;
  levelconfig_ldata->cam_look_rot_mul_x = v;
}

// FUNCTION: LEGOBATMAN 0x0060e3e0
void LC_AL_music(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    levelconfig_ldata->music_tracks[0][0] =
        music_man.GetTrackHandle(1, parser->word_buf);
    levelconfig_ldata->music_tracks[1][0] =
        music_man.GetTrackHandle(2, parser->word_buf);
    levelconfig_ldata->music_tracks[2][0] =
        music_man.GetTrackHandle(0x20, parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e460
void LC_AL_music_other(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    levelconfig_ldata->music_tracks[0][1] =
        music_man.GetTrackHandle(1, parser->word_buf);
    levelconfig_ldata->music_tracks[1][1] =
        music_man.GetTrackHandle(2, parser->word_buf);
    levelconfig_ldata->music_tracks[2][1] =
        music_man.GetTrackHandle(0x20, parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e4e0
void LC_AL_sfx_ambient(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    levelconfig_ldata->sfx_ambient = GetSfxId(parser->word_buf);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_levels_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  NuVec4Copy(v + 4, v);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_levels_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00512800(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

struct Unk0060efa0Vt {
  char pad0[0x80];
  void (*callback)(void *);
};
struct Unk0060efa0Obj {
  char pad0[0x12c];
  Unk0060efa0Vt *vt;
};

extern f32 DoubleScoreTime;
extern f32 g_unk00a96020;
extern f32 g_unk00a96024;
extern i32 g_unk00aca418;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
u64 Cheats_CheckFlags(u64 flags);

struct Unk0060ef10Vt {
  char pad0[0x78];
  void (*callback)(void *);
};
struct Unk0060ef10Obj {
  char pad0[0x12c];
  Unk0060ef10Vt *vt;
};
// FUNCTION: LEGOBATMAN 0x0060ef10
void FUN_0060ef10(Unk0060ef10Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
  if (DoubleScoreTime > 0.0f) {
    i32 a = (i32)(g_unk00a96020 * 2.0);
    i32 b = (i32)(g_unk00a96024 * 2.0);
    if (a != b) {
      GameAudio_PlaySfxAndSetVolume(0x48, 0, DoubleScoreTime);
    }
  }
  if (g_unk00aca418 == 0 && Cheats_CheckFlags(0x2000) != 0) {
    g_unk00aca418 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0060efa0
void FUN_0060efa0(Unk0060efa0Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
}

// waiting_for_level; volatile in the next game's source.
extern volatile i32 g_unk00ab39dc;
extern i32 g_unk00ab39e0;
extern LEVELDATA *g_unk00aca89c;
// FUNCTION: LEGOBATMAN 0x0060efc0
void Level_SetCurrent(i32 level_index) {
  g_unk00aca89c = &LDataList[level_index];
  if (g_unk00ab39dc != -1) {
    g_unk00ab39e0 = 1;
  }
}

extern i32 g_unk00a97d5c;
extern i32 FreePlay;
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest);

// FUNCTION: LEGOBATMAN 0x0060eff0
void FUN_0060eff0(WORLDINFO_s *world) {
  LEVELDATA *level;

  level = g_unk00aca89c;
  g_unk00a97d5c = 1;
  if (level == NULL || ((level->flags & 0xe0) != 0 && FreePlay != 0)) {
    level = Area_FindStatusLevel(world->area, NULL);
    g_unk00aca89c = level;
  }
  if (g_unk00ab39dc != -1) {
    g_unk00ab39e0 = 1;
  }
}

// GLOBAL: LEGOBATMAN 0x00acb710
extern GameObject_s *g_unk00acb710; // CutDeadVehiclePlayer
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 ResetBits;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x009c5a5c
extern i32 g_unk009c5a5c;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;
// GLOBAL: LEGOBATMAN 0x009652c4
extern i32 pickup_gizmotype_id;
extern WORLDINFO_s *WORLD;
void *NewCutScene(void *a, void *cutscene_sys, char *name, i32 b);
void NewGameMode();
void GizmoTypeStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                            i32 progress_index, i32 type_id, char *name);

// FUNCTION: LEGOBATMAN 0x0060f050
void FUN_0060f050(WORLDINFO_s *world, char *cutscene) {
  g_unk00acb710 = NULL;
  if (world != NULL &&
      NewCutScene(NULL, world->cutscene_sys, cutscene, 0) != NULL) {
    ResetBits |= 7;
    if (player != NULL && ((u8 *)player)[0x257] != 0) {
      g_unk00acb710 = player;
    } else if (player2 != NULL && ((u8 *)player2)[0x257] != 0) {
      g_unk00acb710 = player2;
    }
    g_unk009c5a5c = 1;
  } else {
    NewGameMode();
    ResetBits |= 0x17;
    g_unk009c5a58 = 1;
    g_unk00a97d5c = 1;
    GizmoTypeStoreProgress(WORLD->gizmoSys2b0c, WORLD,
                           ((i8 *)WORLD->current_level)[0xd8],
                           pickup_gizmotype_id, NULL);
  }
}

struct Unk5dfbd0;
Unk5dfbd0 *FUN_005dfbd0(i32 id);
extern u8 g_unk00aca880[];
extern f32 g_unk_00aca840;
extern f32 FRAMETIME;

struct Unk60f100Mission {
  char pad0[0x12];
  i8 v;
};
extern void (*g_unk00ac6f40)(void);
extern i32 g_unk00ab39e4;
extern i32 g_unk00ab39d0;
extern WORLDINFO_s *WORLD;
extern i32 g_unk009cae34;
extern i32 g_unk00963274;
extern i32 g_unk00aca900;
extern i32 SuperStory;
extern i32 SuperStoryEpisode;
extern i32 g_unk0096389c;
extern i32 g_unk009638a0;
extern i32 g_unk00aca8a0;
void Unk_00719d90Set(i32 v);
void Door_Reset();
Unk60f100Mission *Mission_Active(void *ms);

// FUNCTION: LEGOBATMAN 0x0060f100
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c) {
  if (g_unk00ac6f40 != NULL) {
    g_unk00ac6f40();
  }
  if (g_unk00ab39e4 == 0) {
    Unk_00719d90Set(1);
    g_unk00ab39d0 = 1;
    g_unk00ab39e4 = 1;
  }
  Door_Reset();
  g_unk00aca89c = cur;
  g_unk009cae34 = 1;
  g_unk00963274 = b;
  g_unk00aca900 = c;
  g_unk00aca8a0 = 0;
  if (WORLD->area == NULL || !(WORLD->area->flags & 0x40)) {
    if (SuperStory != 0) {
      g_unk0096389c = SuperStoryEpisode;
    } else {
      Unk60f100Mission *m = Mission_Active(NULL);
      if (m != NULL && g_unk00aca89c != NULL &&
          (*(u32 *)((u8 *)g_unk00aca89c + 0x64) & 0x1000000)) {
        g_unk009638a0 = m->v;
      }
    }
  }
}

i32 Players_AveragePos(struct nuvec_s *position,
                       struct SOCKPOSITION_s *socket_position);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern void *FUN_00615490(WORLDINFO_s *world, i32 a, i32 b, nuvec_s *pos);
extern i32 g_unk009608a0;

// FUNCTION: LEGOBATMAN 0x0060f1d0
void LevelStreaming_DoorOverride(WORLDINFO_s *world, LEVELDATA_s *level,
                                 f32 radius, f32 *distance) {
  nuvec_s position;
  if (level != NULL && Players_AveragePos(&position, NULL) != 0) {
    u8 *door =
        (u8 *)FUN_00615490(world, -1, *(i16 *)((u8 *)level + 0x62), &position);
    if (door != NULL) {
      f32 distance_squared =
          NuVecDistSqr(&position, (nuvec_s *)(door + 0xd4), NULL);
      if (distance_squared < radius * radius) {
        g_unk009608a0 = *(i16 *)((u8 *)level + 0x62);
        if (distance != NULL) {
          *distance = NuFsqrt(distance_squared);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f270
i32 FUN_0060f270(void) {
  i32 n = 0;
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
      if (*(LEVELDATA **)((u8 *)g_unk00960894 + 0x12c) == &LDataList[i]) {
        return n;
      }
      n++;
    }
  }
  return -1;
}

struct Unk0060f2c0Menu {
  u8 pad00[0x34];
  i32 index; // 0x34
  u8 pad38[0x64 - 0x38];
  i32 i64; // 0x64
  i32 i68; // 0x68
};

typedef void (*LoadLevelFn0060f2c0)(LEVELDATA *, i32, i32, i32);
void BackupMenu(void);

// FUNCTION: LEGOBATMAN 0x0060f2c0
void FUN_0060f2c0(Unk0060f2c0Menu *menu) {
  if (menu->i64 != 0) {
    i32 n = 0;
    for (i32 i = 0; i < LEVELCOUNT; i++) {
      if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
        if (n == menu->index) {
          ((LoadLevelFn0060f2c0)FUN_0060f100)(&LDataList[i], -1, -1, 1);
          return;
        }
        n++;
      }
    }
  } else if (menu->i68 != 0) {
    BackupMenu();
  }
}

struct Unk0060f330Menu {
  u8 pad0[0xa];
  i16 s0a; // 0x0a
  u8 padc[2];
  i16 s0e; // 0x0e
  u8 pad10[2];
  i16 s12; // 0x12
  u8 pad14[0x90 - 0x14];
  f32 f90; // 0x90
  f32 draw_x;
  f32 f98; // 0x98
  u8 pad9c[0xa4 - 0x9c];
  f32 fa4; // 0xa4
};
// GLOBAL: LEGOBATMAN 0x009630d0
extern f32 g_unk009630d0;
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 g_unk0099e3cc;
// GLOBAL: LEGOBATMAN 0x0099e3e0
extern f32 dme_sy;

// FUNCTION: LEGOBATMAN 0x0060f330
void FUN_0060f330(Unk0060f330Menu *menu) {
  char buf[0x100];
  menu->f90 = g_unk009630d0;
  menu->fa4 =
      (f32)(menu->s12 - menu->s0e) * g_unk0099e3cc * menu->f90 * g_unk00851018;
  menu->f98 = (f32)(-menu->s0a) * g_unk0099e3cc * menu->f90;
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
      dme_sy = menu->f90;
      NuStrCpy(buf, LDataList[i].name);
      GameDrawMenuEntry((MENU_s *)menu, buf);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f420
static i32 FUN_0060f420(i32 id, f32 t, i32 idx) {
  switch (g_unk00aca880[idx]) {
  case 1: {
    f32 ft = FRAMETIME;
    g_unk_00aca840 = g_unk_00aca840 + ft;
    if (g_unk_00aca840 >= t) {
      goto done;
    }
    return 0;
  }
  case 0:
    if (FUN_005dfbd0(id) != 0) {
      if (t <= 0.0f) {
      done:
        g_unk00aca880[idx] = 2;
        return 1;
      }
      g_unk00aca880[idx] = 1;
    }
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060f490
void FUN_0060f490(i32 id, i32 idx, f32 t) {
  if (FUN_0060f420(id, t, idx)) {
    FUN_0060eff0(g_unk00960894);
  }
}

void *NewCutScene(void *a, void *cutscene_sys, char *name, i32 b);

// FUNCTION: LEGOBATMAN 0x0060f4c0
void FUN_0060f4c0(i32 id, i32 idx, f32 t, i32 level) {
  if (FUN_0060f420(id, t, idx)) {
    g_unk00aca89c = &LDataList[level];
    if (g_unk00ab39dc != -1) {
      g_unk00ab39e0 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f510
i32 FUN_0060f510(i32 id, i32 idx, f32 t, char *name) {
  if (FUN_0060f420(id, t, idx)) {
    NewCutScene(NULL, g_unk00960894->cutscene_sys, name, 1);
    return 1;
  }
  return 0;
}

extern i32 g_unk00aca950;
extern i32 g_unk00aca8b4;
extern LEVELDATA *g_unk00aca8ac;
extern i32 g_unk00aca954;
extern i32 g_unk00aca8a0;
extern i32 g_unk009686d4;
extern char *g_unk00936e90;
void FUN_006748a0(const char *name, char *bik, char *sub);
i32 NuFileExists(char *name);

// GLOBAL: LEGOBATMAN 0x00aca910
extern char g_unk00aca910[];

// FUNCTION: LEGOBATMAN 0x0060f790
i32 FUN_0060f790(void) {
  if (g_unk00aca910[0] == '\0') {
    return -1;
  }
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (NuStrICmp(LDataList[i].name, g_unk00aca910) == 0) {
      return i;
    }
  }
  for (i32 j = 0; j < LEVELCOUNT; j++) {
    if (NuStrIStr(LDataList[j].name, g_unk00aca910) != NULL) {
      return j;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060f830
void FUN_0060f830() {
  char buf[128];
  i32 v = g_unk00aca950;
  if (v == 0) {
    v = g_unk00aca8b4;
  }
  g_unk00aca89c = g_unk00aca8ac;
  if (v != 0 && g_unk00936e90 != 0) {
    FUN_006748a0(g_unk00936e90, buf, 0);
    if (NuFileExists(buf) != 0) {
      g_unk00aca89c = (LEVELDATA *)v;
      g_unk009686d4 = 2;
      g_unk00aca8a0 = g_unk00aca954;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f8c0
void Unk_0060f8c0(void) {}

// FUNCTION: LEGOBATMAN 0x0060f8d0
void Unk_0060f8d0(void) {}

struct Unk_00509130 {
  char pad[0x6c];
  int field_6c;
  Unk_00509130 *Clear6c(void);
};
// FUNCTION: LEGOBATMAN 0x00509130
Unk_00509130 *Unk_00509130::Clear6c(void) {
  field_6c = 0;
  return this;
}
