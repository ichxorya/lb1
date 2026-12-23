// batman/unk_0050bda0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"

// FUNCTION: LEGOBATMAN 0x0050bda0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0050bdc0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x0050be00
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x0050bfc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0050c080
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0050c0a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0050c0c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0050bda0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_0050be00(f32 a) { return NuASin(a); }

// GLOBAL: LEGOBATMAN 0x009cf408
static i32 g_unk009cf408 = 0;

extern char g_unk009cf404;
// FUNCTION: LEGOBATMAN 0x0050c0f0
i32 FUN_0050c0f0() { return g_unk009cf404 != 0; }

extern char g_unk009cf3bc[];
extern char g_unk009cf3cc;
i32 NuRand(struct NURAND *rand);

struct Unk50c100Sp {
  u32 d[3];
};
struct Unk50c100World {
  char pad0[0x140];
  void *scene; // 0x140
  char pad144[0x2b0c - 0x144];
  void *gizmo_sys; // 0x2b0c
  char pad2b10[0x2bf8 - 0x2b10];
  void *ai_sys; // 0x2bf8
};
struct Unk0050db90Tgt;
struct Unk0050d450Area;
struct WORLDINFO_s;
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void *memset(void *dst, int c, unsigned int n);
i32 NuSpecialFind(void *scene, void *out, const char *name, i32 flags);
i32 NuSpecialExistsFn(void *sp);
Unk0050d450Area *AISysFindArea(void *sys, char *name);
void *FUN_005cab70(void *world, const char *name);
void *GizmoFindByName(void *sys, i32 type, char *name);
Unk0050db90Tgt *CheckGizAIMessage(void *sys, const char *name, void *msg);
extern Unk0050db90Tgt *g_unk009ca264;
extern void *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x009ceff8
extern void *g_9ceff8;
// GLOBAL: LEGOBATMAN 0x009ceffc
extern Unk50c100Sp g_9ceffc[16];
// GLOBAL: LEGOBATMAN 0x009cf0bc
extern Unk50c100Sp g_9cf0bc[16];
// GLOBAL: LEGOBATMAN 0x009cf17c
extern Unk50c100Sp g_9cf17c[16];
// GLOBAL: LEGOBATMAN 0x009cf23c
extern Unk50c100Sp g_9cf23c[16];
// GLOBAL: LEGOBATMAN 0x009cf2fc
extern Unk50c100Sp g_9cf2fc[16];
// GLOBAL: LEGOBATMAN 0x009cee10
extern Unk50c100Sp g_9cee10;
// GLOBAL: LEGOBATMAN 0x009cee1c
extern Unk50c100Sp g_9cee1c;
// GLOBAL: LEGOBATMAN 0x009ceefc
extern Unk50c100Sp g_9ceefc;
// GLOBAL: LEGOBATMAN 0x009cef08
extern Unk50c100Sp g_9cef08;
// GLOBAL: LEGOBATMAN 0x009cef60
extern Unk50c100Sp g_9cef60;
// GLOBAL: LEGOBATMAN 0x009cef6c
extern Unk50c100Sp g_9cef6c;
// GLOBAL: LEGOBATMAN 0x009cedbc
extern Unk50c100Sp g_9cedbc;
// GLOBAL: LEGOBATMAN 0x009cedc8
extern Unk50c100Sp g_9cedc8;
// GLOBAL: LEGOBATMAN 0x009cf3e0
extern Unk50c100Sp g_9cf3e0;
// GLOBAL: LEGOBATMAN 0x009cef40
extern Unk50c100Sp g_9cef40;
// GLOBAL: LEGOBATMAN 0x009cef1c
extern Unk50c100Sp g_9cef1c[3];
// GLOBAL: LEGOBATMAN 0x009cf3ec
extern void *g_9cf3ec[3];
// GLOBAL: LEGOBATMAN 0x009c9fc0
extern void *g_9c9fc0;
// GLOBAL: LEGOBATMAN 0x009c9fc4
extern void *g_9c9fc4;
// GLOBAL: LEGOBATMAN 0x009c9fc8
extern void *g_9c9fc8;
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 g_9cb33c;
// GLOBAL: LEGOBATMAN 0x0093e144
extern i32 g_93e144;
// GLOBAL: LEGOBATMAN 0x009cedb8
extern i32 g_9cedb8;

// FUNCTION: LEGOBATMAN 0x0050c100
void SlumsB_Init(WORLDINFO_s *world_) {
  Unk50c100World *world = (Unk50c100World *)world_;
  char buf[32];
  if (g_unk009ca264 == 0) {
    g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "DiscoComplete", 0);
  }
  if (g_unk009ca264 != 0 && *(f32 *)((char *)g_unk009ca264 + 0x28) != 1.0f) {
    memset(&g_9ceff8 + 0, 0, 0x3e8);
  }
  g_unk009cf3cc = 0;
  do {
    if (g_unk009cf3cc < 9)
      sprintf(buf, "dot_off_0%d", g_unk009cf3cc + 1);
    else
      sprintf(buf, "dot_off_%d", g_unk009cf3cc + 1);
    NuSpecialFind(world->scene, &g_9ceffc[g_unk009cf3cc], buf, 1);
    if (g_unk009cf3cc < 9)
      sprintf(buf, "dot_flash_0%d", g_unk009cf3cc + 1);
    else
      sprintf(buf, "dot_flash_%d", g_unk009cf3cc + 1);
    NuSpecialFind(world->scene, &g_9cf0bc[g_unk009cf3cc], buf, 1);
    if (g_unk009cf3cc < 9)
      sprintf(buf, "dot_select_0%d", g_unk009cf3cc + 1);
    else
      sprintf(buf, "dot_select_%d", g_unk009cf3cc + 1);
    NuSpecialFind(world->scene, &g_9cf17c[g_unk009cf3cc], buf, 1);
    if (g_unk009cf3cc < 9)
      sprintf(buf, "dot_finish_0%d", g_unk009cf3cc + 1);
    else
      sprintf(buf, "dot_finish_%d", g_unk009cf3cc + 1);
    NuSpecialFind(world->scene, &g_9cf23c[g_unk009cf3cc], buf, 1);
    if (g_unk009cf3cc < 9)
      sprintf(buf, "dot_on_0%d", g_unk009cf3cc + 1);
    else
      sprintf(buf, "dot_on_%d", g_unk009cf3cc + 1);
    NuSpecialFind(world->scene, &g_9cf2fc[g_unk009cf3cc], buf, 1);
    if (!NuSpecialExistsFn(&g_9ceffc[g_unk009cf3cc]) ||
        !NuSpecialExistsFn(&g_9cf0bc[g_unk009cf3cc]) ||
        !NuSpecialExistsFn(&g_9cf17c[g_unk009cf3cc]) ||
        !NuSpecialExistsFn(&g_9cf23c[g_unk009cf3cc])) {
      break;
    }
    g_unk009cf3cc++;
  } while (g_unk009cf3cc < 16);
  g_9ceff8 = (void *)AISysFindArea(world->ai_sys, "DISCO");
  NuSpecialFind(world->scene, &g_9cee10, "walllights1", 1);
  NuSpecialFind(world->scene, &g_9cee1c, "walllights2", 1);
  NuSpecialFind(world->scene, &g_9ceefc, "walllights1_disco", 1);
  NuSpecialFind(world->scene, &g_9cef08, "walllights2_disco", 1);
  NuSpecialFind(world->scene, &g_9cef60, "striplights1", 1);
  NuSpecialFind(world->scene, &g_9cef6c, "striplights1b", 1);
  NuSpecialFind(world->scene, &g_9cedbc, "discolight1", 1);
  NuSpecialFind(world->scene, &g_9cedc8, "discolight2", 1);
  NuSpecialFind(world->scene, &g_9cf3e0, "discorm_wall_on", 1);
  NuSpecialFind(world->scene, &g_9cef40, "discorm_wall_off", 1);
  g_9c9fc0 = FUN_005cab70(world, "build_discoball");
  g_9c9fc4 = FUN_005cab70(world, "build_column1");
  g_9c9fc8 = FUN_005cab70(world, "build_column2");
  i32 i;
  for (i = 0; i < 3; i++) {
    sprintf(buf, "disco_on_spin%d", i + 3);
    NuSpecialFind(world->scene, &g_9cef1c[i], buf, 1);
    if (g_9cb33c == 0) {
      sprintf(buf, "disco_off%d", i + 1);
      g_9cf3ec[i] = GizmoFindByName(world->gizmo_sys, g_93e144, buf);
    }
  }
  g_9cedb8 = 0;
}

// FUNCTION: LEGOBATMAN 0x0050c8d0
// Exclude index arrives in edx, the wanted value in edi.
static i32 PickNextDiscoTile(i32 value, i32 exclude) {
  i32 list[16];
  i32 count = 0;
  i32 i;
  for (i = 0; i < g_unk009cf3cc; i++) {
    if (i != exclude && g_unk009cf3bc[i] == value) {
      list[count++] = i;
    }
  }
  if (count != 0) {
    return list[NuRand(0) % count];
  }
  return -1;
}

// Keeps PickNextDiscoTile alive and static until its caller (0x0050c930) is in
// this file.
void Unk_InlineUser_0050c8d0(i32 *out, i32 a, i32 b) {
  out[0] = PickNextDiscoTile(b, a);
  out[1] = PickNextDiscoTile(a, b);
}

struct Unk0050d330Sp {
  char pad[0xc];
};
struct Unk0050d330Mtx {
  f32 m[16];
};
Unk0050d330Mtx *NuSpecialGetDrawMtx(Unk0050d330Sp *sp);
struct nuhspecial_s;
struct GIZMOSYS_s;
struct GIZMO_s;
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
void PlaySfx(char *name, struct nuvec_s *position);
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 visible,
                        i32 b);
// GLOBAL: LEGOBATMAN 0x009cf402
extern i16 g_unk009cf402;
// GLOBAL: LEGOBATMAN 0x009cf3d4
extern char g_unk009cf3d4;

// STUB: LEGOBATMAN 0x0050c940
// compare saga-pc legogame/episodeII.cpp KaminoDiscoUpdateVisuals
static void SlumsB_Update(WORLDINFO_s *world_) {
  Unk50c100World *world = (Unk50c100World *)world_;
  i32 i;
  // The five 16-entry special tables are contiguous from g_9ceffc.
  Unk50c100Sp(*sp)[16] = (Unk50c100Sp(*)[16])g_9ceffc;
  for (i = 0; i < g_unk009cf3cc; i++) {
    i32 bit = 1 << i;
    NuSpecialSetVisibility(&sp[0][i], 0);
    NuSpecialSetVisibility(&sp[1][i], 0);
    NuSpecialSetVisibility(&sp[2][i], 0);
    NuSpecialSetVisibility(&sp[4][i], 0);
    NuSpecialSetVisibility(&sp[3][i], 0);
    if (bit & g_unk009cf402) {
      PlaySfx(
          "Puzzle_Simon_Light",
          (nuvec_s *)&NuSpecialGetDrawMtx((Unk0050d330Sp *)&sp[3][i])->m[12]);
    }
  }
  if (g_unk009cf404 != 0) {
    for (i = 0; i < 3; i++) {
      NuSpecialSetVisibility(&g_9cef1c[i], 1);
      GizmoSetVisibility((GIZMOSYS_s *)world->gizmo_sys, (GIZMO_s *)g_9cf3ec[i],
                         0, 0);
    }
    NuSpecialSetVisibility(&g_9ceefc, 1);
    NuSpecialSetVisibility(&g_9cef08, 1);
    NuSpecialSetVisibility(&g_9cee10, 0);
    NuSpecialSetVisibility(&g_9cee1c, 0);
    NuSpecialSetVisibility(&g_9cef60, 0);
    NuSpecialSetVisibility(&g_9cef6c, 1);
    NuSpecialSetVisibility(&g_9cedbc, 1);
    NuSpecialSetVisibility(&g_9cedc8, 1);
    NuSpecialSetVisibility(&g_9cef40, 0);
    NuSpecialSetVisibility(&g_9cf3e0, 1);
    if (g_unk009cf3d4 == 0) {
      PlaySfx("Kam_DiscoFloorPanelDone",
              NuSpecialGetDrawPos((nuhspecial_s *)&g_9ceffc[i]));
      g_unk009cf3d4 = 1;
    }
  } else {
    for (i = 0; i < 3; i++) {
      NuSpecialSetVisibility(&g_9cef1c[i], 0);
      GizmoSetVisibility((GIZMOSYS_s *)world->gizmo_sys, (GIZMO_s *)g_9cf3ec[i],
                         1, 0);
    }
    NuSpecialSetVisibility(&g_9ceefc, 0);
    NuSpecialSetVisibility(&g_9cef08, 0);
    NuSpecialSetVisibility(&g_9cee10, 1);
    NuSpecialSetVisibility(&g_9cee1c, 1);
    NuSpecialSetVisibility(&g_9cef60, 1);
    NuSpecialSetVisibility(&g_9cef6c, 0);
    NuSpecialSetVisibility(&g_9cedbc, 0);
    NuSpecialSetVisibility(&g_9cedc8, 0);
    NuSpecialSetVisibility(&g_9cf3e0, 0);
    NuSpecialSetVisibility(&g_9cef40, 1);
  }
}

// Keeps the static above alive until its caller (0x0050cc30) is in this file.
void Unk_InlineUser_0050c940(WORLDINFO_s *world) { SlumsB_Update(world); }
extern i16 g_unk009cf3f8;
extern i16 g_unk009cf3fa;
extern i16 g_unk009cf3fc;
extern i16 g_unk009cf3fe;
extern i16 g_unk009cf400;
Unk0050d330Mtx *NuSpecialGetDrawMtx(Unk0050d330Sp *sp);
i32 NuSpecialDrawAt(Unk0050d330Sp *sp, Unk0050d330Mtx *mtx);

// FUNCTION: LEGOBATMAN 0x0050d330
void FUN_0050d330(void) {
  // The five 16-entry special tables are contiguous from g_9ceffc.
  Unk0050d330Sp(*sp)[16] = (Unk0050d330Sp(*)[16])g_9ceffc;
  for (i32 i = 0; i < g_unk009cf3cc; i++) {
    Unk0050d330Mtx m = *NuSpecialGetDrawMtx(&sp[3][i]);
    i32 bit = 1 << i;
    if (bit & g_unk009cf3fe) {
      if (i != 5 && i != 6 && i != 9 && i != 10)
        NuSpecialDrawAt(&sp[3][i], &m);
    } else if (bit & g_unk009cf400) {
      NuSpecialDrawAt(&sp[4][i], &m);
    } else if (bit & g_unk009cf3fc) {
      NuSpecialDrawAt(&sp[2][i], &m);
    } else if (bit & g_unk009cf3fa) {
      NuSpecialDrawAt(&sp[1][i], &m);
    } else if (bit & g_unk009cf3f8) {
      NuSpecialDrawAt(&sp[0][i], &m);
    }
  }
}

struct WORLDINFO_s;
struct Unk0050d450World {
  char pad0[0x2bf8];
  void *aiSys;
};
struct Unk0050d450Owner {
  char pad0[0x244];
  char *f244;
};
struct Unk0050d450Area {
  char pad0[0x38];
  Unk0050d450Owner *f38;
};
struct Unk0050d450Boss {
  char pad0[0x278];
  __int64 mask;
};
struct Unk0050d450Slot {
  char pad0[0x40];
};
struct Unk0050d450Msg {
  char pad0[0x28];
  f32 f28;
};
struct Unk0050db90Obj;
struct Unk0050db90Tgt;
extern Unk0050db90Obj *g_unk009c9fd0;
extern Unk0050db90Tgt *g_unk009ca264;
// The three hover-hack areas, 0x9ca160..0x9ca168.
extern Unk0050d450Area *g_unk009ca160[3];
extern void *gizaimessagesys;
Unk0050db90Obj *GetNamedGameObject(void *sys, char *name);
Unk0050db90Tgt *CheckGizAIMessage(void *sys, const char *name, void *msg);
struct AIAREA_s *AISysFindArea(struct AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x0050d450
void SlumsD_Update(WORLDINFO_s *world_) {
  // By reference: the original never reuses the parameter's stack slot.
  Unk0050d450World *&world = (Unk0050d450World *&)world_;
  if (g_unk009c9fd0 == 0) {
    g_unk009c9fd0 = GetNamedGameObject(world->aiSys, "killermoth_BOSS");
  }
  if (g_unk009ca264 == 0) {
    g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "BossPhase", 0);
  }
  if (g_unk009ca160[0] == 0) {
    g_unk009ca160[0] = AISysFindArea(world->aiSys, "AREA_HOVERHACK");
  }
  if (g_unk009ca160[1] == 0) {
    g_unk009ca160[1] = AISysFindArea(world->aiSys, "AREA_HOVERHACKR");
  }
  if (g_unk009ca160[2] == 0) {
    g_unk009ca160[2] = AISysFindArea(world->aiSys, "AREA_HOVERHACKL");
  }
  Unk0050d450Msg *msg = (Unk0050d450Msg *)g_unk009ca264;
  if (msg != 0 && msg->f28 == 2.0f) {
    Unk0050d450Boss *boss = (Unk0050d450Boss *)g_unk009c9fd0;
    if (boss != 0 && g_unk009ca160[0] != 0 && g_unk009ca160[0]->f38 != 0 &&
        g_unk009ca160[1] != 0 && g_unk009ca160[1]->f38 != 0 &&
        g_unk009ca160[2] != 0 && g_unk009ca160[2]->f38 != 0) {
      __int64 mask = boss->mask;
      g_unk009cf408 = 0;
      if (mask & (1 << (i32)((Unk0050d450Slot *)g_unk009ca160[0] -
                             (Unk0050d450Slot *)g_unk009ca160[0]->f38->f244))) {
        g_unk009cf408 = 1;
      }
      if (mask & (1 << (i32)((Unk0050d450Slot *)g_unk009ca160[1] -
                             (Unk0050d450Slot *)g_unk009ca160[1]->f38->f244))) {
        g_unk009cf408 = 1;
      }
      if (mask & (1 << (i32)((Unk0050d450Slot *)g_unk009ca160[2] -
                             (Unk0050d450Slot *)g_unk009ca160[2]->f38->f244))) {
        g_unk009cf408 = 1;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050d6a0
i32 GetUnk009cf408(void) { return g_unk009cf408; }

struct Unk0050db90Inner {
  char pad0[0xc];
  char *p0c;
};
struct Unk0050db90Mid {
  char pad0[8];
  Unk0050db90Inner *p08;
  Unk0050db90Inner *p0c;
};
struct Unk0050db90Obj {
  char pad0[0x50];
  Unk0050db90Mid *p50;
};
struct Unk0050db90Out {
  char pad0[0x10];
  f32 f10;
  f32 f14;
  char pad18[0x22];
  i16 s3a;
  char pad3c[6];
  i16 s42;
  f32 f44;
};
struct Unk0050db90Tgt {
  char pad0[0x28];
  f32 f28;
};
// GLOBAL: LEGOBATMAN 0x009cf564
static f32 g_unk009cf564 = 0.0f;
extern f32 g_unk00945724;
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x0050db90
void FUN_0050db90(Unk0050db90Obj *obj, Unk0050db90Out *out) {
  f32 t = 0.0f;
  if (g_unk009c9fd0 == 0 || obj == g_unk009c9fd0) {
    f32 x = FRAMETIME * 30.0;
    Unk0050db90Mid *p = obj->p50;
    if (*(i32 *)((char *)p->p0c + 0xc) != 0) {
      x *= (f32) * (char *)(*(char **)((char *)p->p08 + 0xc) + 0xe) / 30.0;
    }
    g_unk009cf564 += x;
    if (g_unk009cf564 >= g_unk00945724) {
      g_unk009cf564 = g_unk009cf564 - (g_unk00945724 - 1.0);
    }
    if (g_unk009ca264 != 0) {
      t = g_unk009ca264->f28 / 47.0;
    }
    out->f14 = out->f10 = g_unk009cf564;
    out->s42 = 6;
    out->s3a = 3;
    out->f44 = t;
  }
}

struct nuvec_s;
struct GameObject_s;
struct Unk0050dcd0Obj {
  char pad0[0x30];
  f32 x30;
  f32 y34;
  char pad38[0x48];
  char vel80[0x28];
  f32 fa8;
  char pada8[0x148 - 0xac];
  u32 flags148;
  char pad14c[0x22c - 0x14c];
  f32 f22c;
};
extern char g_unk009c59e4[];
extern f32 brickimpactwait;
f32 NuVecMagSqr(nuvec_s *v);
f32 NuVecMag(nuvec_s *v);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

// FUNCTION: LEGOBATMAN 0x0050dcc0
void Unk_0050dcc0(void) {}

// FUNCTION: LEGOBATMAN 0x0050dcd0
void FUN_0050dcd0(Unk0050dcd0Obj *obj) {
  f32 grav = NuVecMagSqr((nuvec_s *)g_unk009c59e4);
  f32 t = obj->f22c + 1.0;
  obj->f22c = t;
  if (t > 3.0f) {
    obj->flags148 |= 2;
    f32 h = GameShadow(0, (nuvec_s *)&obj->x30, 2.0f, 0);
    obj->y34 = h;
    obj->fa8 = h;
  }
  nuvec_s *vel = (nuvec_s *)obj->vel80;
  if (NuVecMagSqr(vel) < grav) {
    NuVecAdd(vel, (nuvec_s *)g_unk009c59e4, vel);
  }
  if (brickimpactwait <= 0.0f) {
    f32 mag = NuVecMag(vel);
    if (mag > 0.0f) {
      if (mag > 1.0f) {
        mag = 1.0f;
      }
      GameAudio_PlaySfxAndSetVolume(
          0x50, (nuvec_s *)&obj->x30,
          NuSinApprox(0x4000 - (i32)((1.0f - mag) * -16384.0)));
    }
  }
}

#include "../nu2api/nu3d/nuhspecial.h"
#include "worldinfo_unk.h"

struct numtx_s;
struct PART_s;

struct Unk50de30Part {
  numtx_s *matrix;
  void *obj;
  nuvec_s *velocity;
  u32 padc[2];
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  f32 f20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void (*impact_fn)(PART_s *);
  void (*collide)(PART_s *);
  void (*kill_fn)(PART_s *);
  u32 pad48[2];
  u32 pad50;
  u32 pad54[(0x9c - 0x54) / 4];
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8[(0xd8 - 0xb8) / 4];
};

// GLOBAL: LEGOBATMAN 0x0095e070
extern Unk50de30Part Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x009ca318
extern nuhspecial_s g_unk009ca318;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s g_unkab056c;
extern f32 FRAMETIME;
extern f32 g_unk00851b50;
extern f32 g_unk008510d4;
extern f64 g_unk00851018;
extern "C" void g_unk004028e7(PART_s *part);
extern "C" void g_unk00402720(PART_s *part);
void FUN_005f8a10(PART_s *part);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
PART_s *AddPart(Unk50de30Part *part);

// FUNCTION: LEGOBATMAN 0x0050de30
static void FUN_0050de30(void *obj) {
  if (obj != 0 && g_unk00960894->lev_objs[0xd3].active != 0) {
    nuvec_s vel = g_unkab056c;
    nuvec_s centre;
    Unk50de30Part part = Default_ADDPART;
    part.obj = obj;
    part.velocity = &vel;
    NuSpecialGetRadius(&g_unk009ca318, &centre, &part.start_radius);
    part.special = &g_unk009ca318;
    part.end_radius = part.start_radius;
    part.start_radius = (f64)part.start_radius * g_unk00851018;
    part.pad50 = 0;
    part.kill_fn = g_unk00402720;
    part.flags = 0x8800212;
    part.impact_fn = g_unk004028e7;
    part.collide = FUN_005f8a10;
    part.time_step = FRAMETIME;
    part.fade_time = g_unk00851b50;
    part.f20 = g_unk008510d4;
    AddPart(&part);
  }
}

// Keeps the static above alive until its caller (0x0050e0d0) is matched.
void Unk_InlineUser_0050de30(void *obj) { FUN_0050de30(obj); }

// FUNCTION: LEGOBATMAN 0x0050e990
void Unk_0050e990(void) {}

// FUNCTION: LEGOBATMAN 0x0050f170
void Unk_0050f170(void) {}

// FUNCTION: LEGOBATMAN 0x0050f970
void Unk_0050f970(void) {}
