// batman/unk_0050bda0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"

// FUNCTION: LEGOBATMAN 0x0050bda0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0050bdc0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x0050be00
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x0050bf90
static i16 NuACos(f32 cos) { return 0x4000 - NuASin(cos); }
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

// Keeps NuACos alive and static.
i32 Unk_InlineUser_0050bf90(f32 a, f32 b) { return NuACos(a) + NuACos(b); }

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
  char pad2bfc[0x47b4 - 0x2bfc];
  void *obstacle_sys; // 0x47b4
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

// GLOBAL: LEGOBATMAN 0x009cf3cd
extern char g_unk009cf3cd;
// GLOBAL: LEGOBATMAN 0x009cf3ce
extern char g_unk009cf3ce[2];
// GLOBAL: LEGOBATMAN 0x009cf3d0
extern f32 g_unk009cf3d0;
// GLOBAL: LEGOBATMAN 0x009cf3d4
extern char g_unk009cf3d4;
// GLOBAL: LEGOBATMAN 0x009cf3d8
extern void *g_unk009cf3d8;
// GLOBAL: LEGOBATMAN 0x009cf3dc
extern void *g_unk009cf3dc;
// GLOBAL: LEGOBATMAN 0x009cf3f8
extern i16 g_unk009cf3f8;
// GLOBAL: LEGOBATMAN 0x009cf3fa
extern i16 g_unk009cf3fa;
// GLOBAL: LEGOBATMAN 0x009cf3fc
extern i16 g_unk009cf3fc;
// GLOBAL: LEGOBATMAN 0x009cf3fe
extern i16 g_unk009cf3fe;
// GLOBAL: LEGOBATMAN 0x009cf400
extern i16 g_unk009cf400;

struct Unk0050c6d0AnimSet {
  char pad0[0x18];
  i32 state; // 0x18
};
struct Unk0050c6d0Force {
  char pad0[0x28];
  Unk0050c6d0AnimSet *anim_set; // 0x28
};
struct Unk0050c6d0Gizmo {
  Unk0050c6d0Force *force;
};
struct GIZMOSYS_s;
struct GIZMO_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
void SetGizAIMessageValue(GIZAIMESSAGESYS_s *sys, char const *name, f32 value,
                          GIZAIMESSAGE_s *out);
// The setter leaves the message it found in eax.
typedef void *(*Unk00663810Fn)(GIZAIMESSAGESYS_s *, char const *, f32,
                               GIZAIMESSAGE_s *);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 visible,
                        i32 b);

// FUNCTION: LEGOBATMAN 0x0050c6d0
void SlumsB_Reset(WORLDINFO_s *world_) {
  Unk50c100World *world = (Unk50c100World *)world_;
  i32 i;
  if (g_unk009ca264 == 0) {
    g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "DiscoComplete", 0);
  }
  if (g_unk009ca264 != 0 && *(f32 *)((char *)g_unk009ca264 + 0x28) == 1.0f) {
    return;
  }
  memset(g_unk009cf3bc, 0, 16);
  g_unk009cf3cd = 0;
  g_unk009cf3ce[0] = -1;
  g_unk009cf3ce[1] = -1;
  g_unk009cf3d0 = 0.0f;
  g_unk009cf3d4 = 0;
  g_unk009cf3fa = 0;
  g_unk009cf3fe = 0;
  g_unk009cf3fc = 0;
  g_unk009cf400 = 0;
  g_unk009cf3f8 = -1;
  g_unk009cf404 = 0;
  // The dot tables are contiguous: off (0x9ceffc), flash (0x9cf0bc), then the
  // finish table (0x9cf23c).
  for (i = 0; i < g_unk009cf3cc; i++) {
    NuSpecialSetVisibility(&g_9cf0bc[i - 16], 1);
    NuSpecialSetVisibility(&g_9cf0bc[i], 0);
    NuSpecialSetVisibility(&g_9cf0bc[i + 32], 0);
  }
  g_unk009cf3d8 = ((Unk00663810Fn)SetGizAIMessageValue)(
      (GIZAIMESSAGESYS_s *)gizaimessagesys, "NextDiscoTile", 0.0f, 0);
  g_unk009cf3dc = ((Unk00663810Fn)SetGizAIMessageValue)(
      (GIZAIMESSAGESYS_s *)gizaimessagesys, "DiscoComplete", 0.0f, 0);
  for (i = 0; i < 3; i++) {
    NuSpecialSetVisibility(&g_9cef1c[i], 0);
    if (g_9cb33c == 0) {
      GizmoSetVisibility((GIZMOSYS_s *)world->gizmo_sys, (GIZMO_s *)g_9cf3ec[i],
                         1, 0);
      if (g_9cf3ec[i] != 0 &&
          ((Unk0050c6d0Gizmo *)g_9cf3ec[i])->force->anim_set->state == 0) {
        GizmoActivate((GIZMOSYS_s *)world->gizmo_sys, (GIZMO_s *)g_9cf3ec[i], 1,
                      0);
      }
    }
  }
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

// FUNCTION: LEGOBATMAN 0x0050c940
// compare saga-pc legogame/episodeII.cpp KaminoDiscoUpdateVisuals
static void SlumsB_Update(WORLDINFO_s *world_) {
  Unk50c100World *world = (Unk50c100World *)world_;
  i32 i;
  // The five 16-entry special tables are contiguous from g_9ceffc.
  for (i = 0; i < g_unk009cf3cc; i++) {
    i32 bit = 1 << i;
    NuSpecialSetVisibility(&g_9cf0bc[i - 16], 0);
    NuSpecialSetVisibility(&g_9cf0bc[i], 0);
    NuSpecialSetVisibility(&g_9cf0bc[i + 16], 0);
    NuSpecialSetVisibility(&g_9cf0bc[i + 48], 0);
    NuSpecialSetVisibility(&g_9cf0bc[i + 32], 0);
    if (bit & g_unk009cf402) {
      PlaySfx("Puzzle_Simon_Light", (nuvec_s *)&NuSpecialGetDrawMtx(
                                        (Unk0050d330Sp *)&g_9cf0bc[i + 32])
                                        ->m[12]);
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

// GLOBAL: LEGOBATMAN 0x0094582c
extern f32 g_unk0094582c;
// GLOBAL: LEGOBATMAN 0x00945830
extern f32 g_unk00945830;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
struct Byte71View;
int IsByte71Two(Byte71View *p);
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
struct Unk0050cc30Area {
  char pad[0x40];
};
struct Unk0050cc30Obj {
  char pad0[0x278];
  unsigned __int64 area_mask; // 0x278
};
struct Unk0050cc30AiSys {
  char pad0[0x244];
  Unk0050cc30Area *areas; // 0x244
  char pad248[0x1698 - 0x248];
  Unk0050cc30Obj *p1698; // 0x1698
  Unk0050cc30Obj *p169c; // 0x169c
};

// The disco floor state is one object: a store into tile[] makes the original
// reload the count and the selection.
struct Unk009cf3bc {
  char tile[16];  // 0x9cf3bc
  char count;     // 0x9cf3cc
  char state;     // 0x9cf3cd
  char select[2]; // 0x9cf3ce
  f32 timer;      // 0x9cf3d0
};
// GLOBAL: LEGOBATMAN 0x009cf3bc
extern Unk009cf3bc g_disco009cf3bc;

// Both callers in the original test ai->p1698's mask, whichever slot they
// checked first.
static __forceinline i32 Unk0050cc30AreaSeen(WORLDINFO_s *world_, void *area) {
  return area != 0 &&
         ((1i64 << ((Unk0050cc30Area *)area -
                    ((Unk0050cc30AiSys *)((Unk50c100World *)world_)->ai_sys)
                        ->areas)) &
          ((Unk0050cc30AiSys *)((Unk50c100World *)world_)->ai_sys)
              ->p1698->area_mask) != 0;
}

// STUB: LEGOBATMAN 0x0050cc30
void FUN_0050cc30(WORLDINFO_s *world_) {
  i32 i;
  nuvec_s *pos;
  i32 tile;
  i32 on[2];
  g_unk009cf402 = 0;
  SetGizAIMessageValue((GIZAIMESSAGESYS_s *)gizaimessagesys, "NextDiscoTile",
                       0.0f, (GIZAIMESSAGE_s *)g_unk009cf3d8);
  SetGizAIMessageValue((GIZAIMESSAGESYS_s *)gizaimessagesys, "DiscoComplete",
                       0.0f, (GIZAIMESSAGE_s *)g_unk009cf3dc);
  switch (g_disco009cf3bc.state) {
  case 2:
    SetGizAIMessageValue((GIZAIMESSAGESYS_s *)gizaimessagesys, "DiscoComplete",
                         1.0f, (GIZAIMESSAGE_s *)g_unk009cf3dc);
    g_unk009cf404 = 1;
    for (i = 0; i < g_disco009cf3bc.count; i++) {
      g_disco009cf3bc.tile[i] = 4;
    }
    g_disco009cf3bc.timer += FRAMETIME;
    break;
  case 1:
    tile = -1;
    pos = 0;
    for (i = 0; i < 2; i++) {
      i32 old = g_disco009cf3bc.tile[g_disco009cf3bc.select[i]];
      g_disco009cf3bc.tile[g_disco009cf3bc.select[i]] = 1;
      on[i] = 0;
      if (g_disco009cf3bc.select[0] != -1 && g_disco009cf3bc.select[1] != -1) {
        pos = NuSpecialGetPos(
            (nuhspecial_s *)&g_9cf0bc[g_disco009cf3bc.select[i]]);
      }
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *obj = Player[j];
        if (pos != 0 && obj != 0 && (obj->flags1fc & 1) != 0 &&
            (obj->flags1fc & 0x1000) != 0 && obj->b24d != 0) {
          f32 dx = pos->x - obj->position.x;
          f32 dy = pos->y - obj->position.y;
          f32 dz = pos->z - obj->position.z;
          f32 dist = dx * dx + dy * dy + dz * dz;
          if (dist < g_unk00945830 * g_unk00945830) {
            on[i] = 1;
            g_disco009cf3bc.tile[g_disco009cf3bc.select[i]] = 2;
            if (obj == player) {
              tile = g_disco009cf3bc.select[i];
            }
            break;
          }
        }
      }
      if (old != g_disco009cf3bc.tile[g_disco009cf3bc.select[i]] &&
          g_disco009cf3bc.tile[g_disco009cf3bc.select[i]] == 2) {
        g_unk009cf402 |= 1 << g_disco009cf3bc.select[i];
      }
    }
    if (on[0] != 0 && on[1] != 0) {
      g_disco009cf3bc.timer = 0.0f;
      g_disco009cf3bc.tile[g_disco009cf3bc.select[0]] = 3;
      g_disco009cf3bc.tile[g_disco009cf3bc.select[1]] = 3;
      g_disco009cf3bc.select[0] = PickNextDiscoTile(0, -1);
      g_disco009cf3bc.select[1] =
          PickNextDiscoTile(0, g_disco009cf3bc.select[0]);
      if (g_disco009cf3bc.select[0] != -1 && g_disco009cf3bc.select[1] != -1) {
        g_disco009cf3bc.tile[g_disco009cf3bc.select[0]] = 1;
        g_disco009cf3bc.tile[g_disco009cf3bc.select[1]] = 1;
      } else {
        g_disco009cf3bc.state = 2;
        for (i = 0; i < g_disco009cf3bc.count; i++) {
          g_disco009cf3bc.tile[i] = 0;
        }
      }
      break;
    }
    g_disco009cf3bc.timer += FRAMETIME;
    if (g_disco009cf3bc.timer > g_unk0094582c) {
      g_disco009cf3bc.timer = 0.0f;
      for (i = 0; i < 2; i++) {
        i32 r = PickNextDiscoTile(3, -1);
        if (r != -1) {
          g_disco009cf3bc.tile[r] = 0;
        }
      }
    }
    if (player2 == 0) {
      GameObject_s *other = Player[0];
      if (player == other) {
        other = Player[1];
      }
      if (other != 0) {
        if (tile == g_disco009cf3bc.select[0]) {
          SetGizAIMessageValue((GIZAIMESSAGESYS_s *)gizaimessagesys,
                               "NextDiscoTile",
                               (f32)(g_disco009cf3bc.select[1] + 1),
                               (GIZAIMESSAGE_s *)g_unk009cf3d8);
        } else if (tile == g_disco009cf3bc.select[1]) {
          SetGizAIMessageValue((GIZAIMESSAGESYS_s *)gizaimessagesys,
                               "NextDiscoTile",
                               (f32)(g_disco009cf3bc.select[0] + 1),
                               (GIZAIMESSAGE_s *)g_unk009cf3d8);
        }
      }
    }
    break;
  case 0:
    if (IsByte71Two((Byte71View *)g_9c9fc0) &&
        IsByte71Two((Byte71View *)g_9c9fc4) &&
        IsByte71Two((Byte71View *)g_9c9fc8)) {
      if ((((Unk0050cc30AiSys *)((Unk50c100World *)world_)->ai_sys)->p1698 !=
               0 &&
           Unk0050cc30AreaSeen(world_, g_9ceff8)) ||
          (((Unk0050cc30AiSys *)((Unk50c100World *)world_)->ai_sys)->p169c !=
               0 &&
           Unk0050cc30AreaSeen(world_, g_9ceff8))) {
        g_disco009cf3bc.timer = 0.0f;
        g_unk009cf404 = 0;
        g_disco009cf3bc.state = 1;
        g_disco009cf3bc.select[0] = PickNextDiscoTile(0, -1);
        g_disco009cf3bc.select[1] =
            PickNextDiscoTile(0, g_disco009cf3bc.select[0]);
        if (g_disco009cf3bc.select[0] != -1 &&
            g_disco009cf3bc.select[1] != -1) {
          g_disco009cf3bc.tile[g_disco009cf3bc.select[0]] = 1;
          g_disco009cf3bc.tile[g_disco009cf3bc.select[1]] = 1;
        }
      }
    }
    break;
  }
  g_unk009cf400 = 0;
  g_unk009cf3f8 = 0;
  g_unk009cf3fa = 0;
  g_unk009cf3fc = 0;
  g_unk009cf3fe = 0;
  for (i = 0; i < g_disco009cf3bc.count; i++) {
    switch (g_disco009cf3bc.tile[i]) {
    case 0:
      g_unk009cf3f8 |= 1 << i;
      break;
    case 1:
      g_unk009cf3fa |= 1 << i;
      break;
    case 2:
      g_unk009cf3fc |= 1 << i;
      break;
    case 3:
      g_unk009cf400 |= 1 << i;
      break;
    case 4:
      g_unk009cf3fe |= 1 << i;
      break;
    }
  }
  SlumsB_Update(world_);
}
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

struct Unk0050d6b0Anim {
  char pad0[0xc];
  void *p0c;
};
struct Unk0050d6b0Model {
  char pad0[0xc];
  Unk0050d6b0Anim *p0c;
  char pad10[0x6c - 0x10];
};
struct Unk0050d6b0CharSys {
  char pad0[0x18];
  Unk0050d6b0Model *models; // 0x18
  i16 *remap;               // 0x1c
};
// GLOBAL: LEGOBATMAN 0x00a94740
extern Unk0050d6b0CharSys *g_unk00a94740;
// GLOBAL: LEGOBATMAN 0x00936544
extern i16 g_unk00936544;
extern f32 g_unk00945724;
extern i32 pickup_gizmotype_id;
extern i32 minicut_gizmotype_id;
struct CHARACTERMODEL_s;
f32 AnimEndFrame(CHARACTERMODEL_s *model, i32 animation);
struct GIZOBSTACLESYS;
struct GIZOBSTACLE;
GIZOBSTACLE *GizObstacle_FindByName(GIZOBSTACLESYS *sys, char *name);
// GLOBAL: LEGOBATMAN 0x009ca128
extern GIZOBSTACLE *g_unk009ca128;
// GLOBAL: LEGOBATMAN 0x009ca180
extern void *g_unk009ca180;
// GLOBAL: LEGOBATMAN 0x009ca184
extern void *g_unk009ca184;
struct AILOCATOR_s;
struct AISYS_s;
AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
// GLOBAL: LEGOBATMAN 0x009ca2dc
extern AILOCATOR_s *g_unk009ca2dc;

// FUNCTION: LEGOBATMAN 0x0050d6b0
void ChemicalWorks_A_Reset(WORLDINFO_s *world_) {
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "GoopCount", 0);
  i32 idx = g_unk00a94740->remap[g_unk00936544];
  if (idx != -1) {
    Unk0050d6b0Model *model = &g_unk00a94740->models[idx];
    if (model->p0c->p0c != 0) {
      g_unk00945724 = AnimEndFrame((CHARACTERMODEL_s *)model, 3);
    }
  }
  Unk50c100World *world = (Unk50c100World *)world_;
  g_unk009ca180 =
      GizmoFindByName(world->gizmo_sys, pickup_gizmotype_id, "m_pup1");
  g_unk009ca184 = GizmoFindByName(world->gizmo_sys, minicut_gizmotype_id,
                                  "Mini_StationOpe");
  g_unk009ca128 = GizObstacle_FindByName((GIZOBSTACLESYS *)world->obstacle_sys,
                                         "obst_GoopStatio");
  g_unk009c9fd0 = GetNamedGameObject(world->ai_sys, "Char_Hove");
  g_unk009ca160[0] = AISysFindArea(world->ai_sys, "Goop_Right");
  g_unk009ca160[1] = AISysFindArea(world->ai_sys, "Goop_Left");
  g_unk009ca2dc = AIPathFindLocator((AISYS_s *)world->ai_sys, "Gunker_snap");
}

struct Unk0050d800PathPos {
  i32 v[7];
};
struct Unk0050d800Locator {
  char name[0x10];
  nuvec_s position; // 0x10
  u16 angle;        // 0x1c
  u8 pad1e[2];
  Unk0050d800PathPos path_pos; // 0x20
};
void InitSurfaceInfo(GameObject_s *game_object);
struct Unk5f8e80View;
i32 SetObjOnSurface(Unk5f8e80View *o, i32 mode);
extern nuvec_s v000;

// FUNCTION: LEGOBATMAN 0x0050d800
void ChemicalWorks_A_Update(WORLDINFO_s *world_) {
  Unk50c100World *world = (Unk50c100World *)world_;
  GameObject_s *&hover = *(GameObject_s **)&g_unk009c9fd0;
  Unk0050d800Locator *&snap = *(Unk0050d800Locator **)&g_unk009ca2dc;
  if (hover == 0) {
    hover = (GameObject_s *)GetNamedGameObject(world->ai_sys, "char_hove");
  }
  if (hover != 0 && g_unk009ca160[0] != 0 && g_unk009ca160[1] != 0 &&
      snap != 0 &&
      (hover->area_mask &
       (1 << (i32)((Unk0050d450Slot *)g_unk009ca160[0] -
                   (Unk0050d450Slot *)g_unk009ca160[0]->f38->f244)))) {
    if ((Player[0] != 0 &&
         (Player[0]->area_mask &
          (1 << (i32)((Unk0050d450Slot *)g_unk009ca160[1] -
                      (Unk0050d450Slot *)g_unk009ca160[1]->f38->f244)))) ||
        (Player[1] != 0 &&
         (Player[1]->area_mask &
          (1 << (i32)((Unk0050d450Slot *)g_unk009ca160[1] -
                      (Unk0050d450Slot *)g_unk009ca160[1]->f38->f244))))) {
      hover->position = snap->position;
      *(nuvec_s *)((char *)hover + 0x3dc) = hover->position;
      hover->u246 = snap->angle;
      hover->yaw58 = snap->angle;
      hover->facing_angle = snap->angle;
      *(Unk0050d800PathPos *)((char *)hover + 0x3e8) = snap->path_pos;
      hover->v8c = hover->v80 = hover->v98 = hover->position;
      hover->saved_position = hover->last_safe_position =
          hover->respawn_position = hover->position;
      hover->velocity = v000;
      InitSurfaceInfo(hover);
      SetObjOnSurface((Unk5f8e80View *)hover, 0);
    }
  }
}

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
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

extern u32 g_unk009623b4;
extern u32 g_unk00aca1f4;
void SurfaceMaskOn(u32 *surface_mask);
void FUN_005f8b20(int *p);

// FUNCTION: LEGOBATMAN 0x0050dca0
void FUN_0050dca0(i32 unused) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn(&g_unk00aca1f4);
}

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
void PartCollide_3D(PART_s *part);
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
    part.collide = PartCollide_3D;
    part.time_step = FRAMETIME;
    part.fade_time = g_unk00851b50;
    part.f20 = g_unk008510d4;
    AddPart(&part);
  }
}

struct Unk0050df70Obstacle {
  u8 pad0[0x34];
  struct Unk0050df70Flags {
    u8 pad0[0xa];
    u16 flags; // 0x0a
  } *p34;
};
struct Unk0050df70Gizmo {
  Unk0050df70Obstacle *object;
};
struct nuinstanim_s;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
extern i32 obstacle_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00aca840
extern f32 g_unk00aca840;
// GLOBAL: LEGOBATMAN 0x009ca300
extern nuhspecial_s g_unk009ca300;
// GLOBAL: LEGOBATMAN 0x009ca30c
extern nuhspecial_s g_unk009ca30c;
// GLOBAL: LEGOBATMAN 0x009ca1b0
extern u32 g_unk009ca1b0;
// GLOBAL: LEGOBATMAN 0x009c9ff0
extern nuinstanim_s *g_unk009c9ff0;
// GLOBAL: LEGOBATMAN 0x009c9ff4
extern nuinstanim_s *g_unk009c9ff4;
// GLOBAL: LEGOBATMAN 0x009ceff0
extern f32 g_unk009ceff0;
// GLOBAL: LEGOBATMAN 0x009cefe4
extern nuvec_s g_unk009cefe4;
// GLOBAL: LEGOBATMAN 0x0085eb1c
extern const nuvec_s g_unk0085eb1c;

// FUNCTION: LEGOBATMAN 0x0050df70
void ChemicalWorks_C_Reset(WORLDINFO_s *world) {
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "BossPhase", 0);
  Unk0050df70Gizmo *gizmo = (Unk0050df70Gizmo *)GizmoFindByName(
      world->gizmoSys2b0c, obstacle_gizmotype_id, "Obst_Sliders");
  if (gizmo != 0) {
    Unk0050df70Obstacle *obstacle = gizmo->object;
    g_unk009ca128 = (GIZOBSTACLE *)obstacle;
    if (obstacle->p34->flags & 1) {
      obstacle->p34->flags &= ~1;
    }
  }
  g_unk00aca840 = 0.0f;
  NuSpecialFind((void *)world->scn140, (void *)&g_unk009ca300, "sliders1", 0);
  NuSpecialFind((void *)world->scn140, (void *)&g_unk009ca30c, "PaintPipe1", 0);
  NuSpecialFind((void *)g_unk00960894->scn140, (void *)&g_unk009ca318, "Bomb",
                0);
  if (g_unk009ca1b0 & 1) {
    g_unk009c9ff0 = NuSpecialGetInstAnim(&g_unk009ca300);
  }
  if (g_unk009ca1b0 & 2) {
    g_unk009c9ff4 = NuSpecialGetInstAnim(&g_unk009ca30c);
  }
  g_unk009ceff0 = 0.0f;
  g_unk009cefe4 = g_unk0085eb1c;
}

struct Unk0050e0d0Set {
  u8 pad0[0xa];
  u16 playing : 1; // 0x0a
  f32 frame;       // 0x0c
  f32 f10;         // 0x10
  f32 f14;         // 0x14
};
struct Unk0050e0d0Obstacle {
  u8 pad0[0x34];
  Unk0050e0d0Set *set; // 0x34
  u8 pad38[0x60 - 0x38];
  f32 f60; // 0x60
  f32 f64; // 0x64
};
struct Unk4b5ed0Obj;
struct Unk4b5ed0Vec;
struct Unk4b5f50Obj;
struct GAMEANIMSET;
struct SetPosSpecial;
void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, Unk4b5ed0Vec *out);
void FUN_004b5f50(void *world, Unk4b5f50Obj *obj, nuvec_s *a, nuvec_s *b,
                  f32 prob);
f32 SeekLinearF(f32 current, f32 target, f32 step);
f32 SeekValF(f32 current, f32 target, f32 rate);
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix,
              i32 include_instance_translation);
void *AddGameMessage(char *text, nuvec_s *position, f32 scale,
                     nuvec_s *target_position, f32 target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, f32 duration);
i32 GameAnimSet_PlayToFrame(GAMEANIMSET *set, f32 target, f32 a, f32 b);
f32 GameAnimSet_GetCurrentFrame(GAMEANIMSET *set);
void NuSpecialSetDrawPos(SetPosSpecial *special, f32 *position);
i32 qrand(void);
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x009ceff5
extern char g_unk009ceff5;

static __forceinline f32 Unk0050e0d0Ratio(const f32 &p, f32 a, f32 b,
                                          i32 strict) {
  if (b < a) {
    if (strict ? p < b : p <= b) {
      return 1.0f;
    }
    if (strict ? p > a : p >= a) {
      return 0.0f;
    }
    return (p - a) / (b - a);
  }
  if (p < a) {
    return 0.0f;
  }
  if (p > b) {
    return 1.0f;
  }
  return (p - b) / (a - b);
}

static __forceinline f32 Unk0050e0d0Clamp(f32 v, f32 lo, f32 hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}

static __forceinline f32 Unk0050e0d0Rand(f32 hi, f32 lo) {
  return qrand() * ((hi - lo) / 65535.0) + lo;
}

// FUNCTION: LEGOBATMAN 0x0050e0d0
void ChemicalWorks_C_Update(WORLDINFO_s *world) {
  nuvec_s draw;
  nuvec_s diff;
  GameObject_s *&hatter = *(GameObject_s **)&g_unk009c9fd0;
  if (hatter == 0) {
    hatter =
        (GameObject_s *)GetNamedGameObject(world->aiSys2bf8, "madhatter_1");
  }
  if (hatter != 0 && g_unk009ca264 != 0) {
    if (*(f32 *)((char *)g_unk009ca264 + 0x28) == 3.0f) {
      hatter->f11d4 = SeekLinearF(hatter->f11d4, 1.0f, FRAMETIME * 5.0);
      i32 found = -1;
      for (i32 i = 0; found == -1; i++) {
        if (i >= 8) {
          break;
        }
        if (Player[i] != 0 && Player[i]->b9db == 0x1c) {
          found = i;
        }
      }
      if (found != -1) {
        *(u16 *)((char *)hatter + 0x1644) += FRAMETIME * 196608.0;
        f32 dist = NuVecDist(&hatter->v80, &Player[found]->v80, 0);
        nuvec_s pos;
        char joint = *(char *)((char *)hatter->p54->p24 + 0x1f0);
        if (joint != -1) {
          pos = *(nuvec_s *)((char *)hatter + 0xbc8 + joint * 0x40);
        } else {
          pos = hatter->upper_position;
        }
        nuvec_s target;
        GetUnk4b5ed0Pos((Unk4b5ed0Obj *)Player[found], (Unk4b5ed0Vec *)&target);
        FUN_004b5f50(world, (Unk4b5f50Obj *)hatter, &pos, &target, dist);
      } else {
        *(u16 *)((char *)hatter + 0x1644) += FRAMETIME * 65536.0;
      }
    } else {
      hatter->f11d4 = SeekLinearF(hatter->f11d4, 0.0f, FRAMETIME * 5.0);
    }
  }
  if (g_unk009ca128 != 0 && g_unk009ca264 != 0 && MiniCutCam == 0) {
    char near_player = 0;
    if (*(f32 *)((char *)g_unk009ca264 + 0x28) != 2.0f) {
      if (*(f32 *)((char *)g_unk009ca264 + 0x28) != 4.0f) {
        goto sliders_done;
      }
      if (Player[0] != 0 || Player[1] != 0) {
        near_player = 1;
      }
    }
    {
      Unk0050e0d0Set *&set = ((Unk0050e0d0Obstacle *)g_unk009ca128)->set;
      if (((Unk0050e0d0Obstacle *)g_unk009ca128)->set->playing &&
          GameAnimSet_GetCurrentFrame((GAMEANIMSET *)((
              Unk0050e0d0Set *&)(((Unk0050e0d0Obstacle *)g_unk009ca128)
                                     ->set))) !=
              ((Unk0050e0d0Set *&)(((Unk0050e0d0Obstacle *)g_unk009ca128)->set))
                  ->frame) {
        goto sliders_done;
      }
      if (NuFabs(g_unk009cefe4.x - g_unk009ceff0) > 0.0005f) {
        g_unk009cefe4.x = SeekValF(g_unk009cefe4.x, g_unk009ceff0, 3.0f);
      } else if (g_unk009ceff5 != 0 && g_unk00aca840 < 0.75f) {
        nuvec_s *draw_pos = NuSpecialGetDrawPos(&g_unk009ca300);
        NuVecAdd(&draw, draw_pos, &g_unk009cefe4);
        FUN_0050de30(&draw);
        AddGameMessage("X", &draw, 1.0f, &draw, 1.0f, 0xff, 0, 0, 7, 1.0f);
        g_unk009ceff5 = 0;
        g_unk00aca840 -= FRAMETIME;
      } else if (g_unk00aca840 < 0.0f) {
        f32 lo =
            ((Unk0050e0d0Set *&)(((Unk0050e0d0Obstacle *)g_unk009ca128)->set))
                ->f14;
        f32 hi =
            ((Unk0050e0d0Set *&)(((Unk0050e0d0Obstacle *)g_unk009ca128)->set))
                ->f10;
        f32 frame;
        if (near_player) {
          numtx_s mtx;
          nuvec_s end;
          nuvec_s start;
          EvalAnim(&g_unk009ca300, hi, &mtx, 1);
          NuMtxGetTranslation(&mtx, &start);
          EvalAnim(&g_unk009ca300, lo, &mtx, 1);
          NuMtxGetTranslation(&mtx, &end);
          f32 ratio;
          if (Player[0] != 0) {
            ratio = Unk0050e0d0Ratio(Player[0]->v80.z, start.z, end.z, 0);
            nuvec_s *draw_pos = NuSpecialGetDrawPos(&g_unk009ca300);
            NuVecSub(&diff, &Player[0]->v80, draw_pos);
            g_unk009ceff0 = Unk0050e0d0Clamp(diff.x, -0.0f, 5.0f);
          } else if (Player[1] != 0) {
            ratio = Unk0050e0d0Ratio(Player[1]->v80.z, start.z, end.z, 1);
            nuvec_s *draw_pos = NuSpecialGetDrawPos(&g_unk009ca300);
            NuVecSub(&diff, &Player[1]->v80, draw_pos);
            g_unk009ceff0 = Unk0050e0d0Clamp(diff.x, -0.0f, 5.0f);
          }
          frame = hi + (lo - hi) * ratio;
        } else {
          frame = Unk0050e0d0Rand(lo, hi);
          g_unk009ceff0 = Unk0050e0d0Rand(5.0f, -0.0f);
        }
        Unk0050e0d0Obstacle *obstacle = (Unk0050e0d0Obstacle *)g_unk009ca128;
        GameAnimSet_PlayToFrame((GAMEANIMSET *)obstacle->set, frame,
                                obstacle->f60, obstacle->f64);
        g_unk009ceff5 = 1;
        g_unk00aca840 = 1.0f;
      } else {
        g_unk00aca840 -= FRAMETIME;
      }
    }
  }
sliders_done:
  if (NuSpecialExistsFn(&g_unk009ca300) != 0 &&
      NuSpecialExistsFn(&g_unk009ca30c) != 0) {
    nuvec_s *draw_pos = NuSpecialGetDrawPos(&g_unk009ca300);
    NuVecAdd(&draw, draw_pos, &g_unk009cefe4);
    NuSpecialSetDrawPos((SetPosSpecial *)&g_unk009ca30c, &draw.x);
  }
}

// FUNCTION: LEGOBATMAN 0x0050e990
void Unk_0050e990(void) {}

// GLOBAL: LEGOBATMAN 0x009ced78
static AILOCATOR_s *g_unk009ced78 = 0;
// GLOBAL: LEGOBATMAN 0x009ced7c
static AILOCATOR_s *g_unk009ced7c = 0;
// GLOBAL: LEGOBATMAN 0x009ced80
static AILOCATOR_s *g_unk009ced80 = 0;
// GLOBAL: LEGOBATMAN 0x009ced84
static Unk0050db90Tgt *g_unk009ced84 = 0;
// GLOBAL: LEGOBATMAN 0x009cedd4
static AILOCATOR_s *g_unk009cedd4 = 0;
// GLOBAL: LEGOBATMAN 0x009cedd8
static AILOCATOR_s *g_unk009cedd8 = 0;
// GLOBAL: LEGOBATMAN 0x009ceddc
static AILOCATOR_s *g_unk009ceddc = 0;
// GLOBAL: LEGOBATMAN 0x009cede0
static Unk0050db90Tgt *g_unk009cede0 = 0;
// GLOBAL: LEGOBATMAN 0x009cefa4
static AILOCATOR_s *g_unk009cefa4 = 0;
// GLOBAL: LEGOBATMAN 0x009cefa8
static AILOCATOR_s *g_unk009cefa8 = 0;
// GLOBAL: LEGOBATMAN 0x009cefac
static AILOCATOR_s *g_unk009cefac = 0;
// GLOBAL: LEGOBATMAN 0x009cefb0
static Unk0050db90Tgt *g_unk009cefb0 = 0;
// GLOBAL: LEGOBATMAN 0x009cef7c
static AILOCATOR_s *g_unk009cef7c = 0;
// GLOBAL: LEGOBATMAN 0x009cef80
static AILOCATOR_s *g_unk009cef80 = 0;
// GLOBAL: LEGOBATMAN 0x009cef84
static AILOCATOR_s *g_unk009cef84 = 0;
// GLOBAL: LEGOBATMAN 0x009cef88
static Unk0050db90Tgt *g_unk009cef88 = 0;
// GLOBAL: LEGOBATMAN 0x009cef90
static AILOCATOR_s *g_unk009cef90 = 0;
// GLOBAL: LEGOBATMAN 0x009cef94
static AILOCATOR_s *g_unk009cef94 = 0;
// GLOBAL: LEGOBATMAN 0x009cef98
static AILOCATOR_s *g_unk009cef98 = 0;
// GLOBAL: LEGOBATMAN 0x009cef9c
static Unk0050db90Tgt *g_unk009cef9c = 0;

// FUNCTION: LEGOBATMAN 0x0050e9a0
void RooftopFlight_A_Reset(WORLDINFO_s *world_) {
  Unk50c100World *world = (Unk50c100World *)world_;
  g_unk009c9fd0 = GetNamedGameObject(world->ai_sys, "JokerCopter");
  g_unk009ced78 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet1_1");
  g_unk009ced7c =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet1_2");
  g_unk009ced80 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet1_3");
  g_unk009cedd4 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet2_1");
  g_unk009cedd8 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet2_2");
  g_unk009ceddc =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet2_3");
  g_unk009cefa4 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet3_1");
  g_unk009cefa8 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet3_2");
  g_unk009cefac =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet3_3");
  g_unk009cef7c =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet4_1");
  g_unk009cef80 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet4_2");
  g_unk009cef84 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet4_3");
  g_unk009cef90 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet5_1");
  g_unk009cef94 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet5_2");
  g_unk009cef98 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet5_3");
  g_unk009ced84 = CheckGizAIMessage(gizaimessagesys, "BombPhase1_1", 0);
  g_unk009cede0 = CheckGizAIMessage(gizaimessagesys, "BombPhase1_2", 0);
  g_unk009cefb0 = CheckGizAIMessage(gizaimessagesys, "BombPhase1_3", 0);
  g_unk009cef88 = CheckGizAIMessage(gizaimessagesys, "BombPhase1_4", 0);
  g_unk009cef9c = CheckGizAIMessage(gizaimessagesys, "BombPhase1_5", 0);
}

struct Unk0050ec00Rot {
  i32 v[7];
};
struct AILOCATOR_s {
  char name[0x10];       // 0x00
  nuvec_s pos;           // 0x10
  u8 pad1c[0x20 - 0x1c]; // 0x1c
  Unk0050ec00Rot unk20;  // 0x20
};

static __forceinline void Unk_0050ec00Drop(Unk0050db90Tgt *msg, AILOCATOR_s *a,
                                           AILOCATOR_s *b, AILOCATOR_s *c) {
  if (msg != 0 && msg->f28 == 1.0f) {
    a->pos = *(nuvec_s *)((char *)g_unk009c9fd0 + 0xbc8);
    a->pos.y -= 0.3f;
    a->unk20 = *(Unk0050ec00Rot *)((char *)g_unk009c9fd0 + 0x3e8);
    b->pos = a->pos;
    b->pos.y -= 3.0f;
    b->unk20 = *(Unk0050ec00Rot *)((char *)g_unk009c9fd0 + 0x3e8);
    c->pos = b->pos;
    c->pos.y -= 3.0f;
    c->unk20 = *(Unk0050ec00Rot *)((char *)g_unk009c9fd0 + 0x3e8);
    msg->f28 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0050ec00
void RooftopFlight_A_Update(WORLDINFO_s *world) {
  if (g_unk009c9fd0 != 0) {
    Unk_0050ec00Drop(g_unk009ced84, g_unk009ced78, g_unk009ced7c,
                     g_unk009ced80);
    Unk_0050ec00Drop(g_unk009cede0, g_unk009cedd4, g_unk009cedd8,
                     g_unk009ceddc);
    Unk_0050ec00Drop(g_unk009cefb0, g_unk009cefa4, g_unk009cefa8,
                     g_unk009cefac);
    Unk_0050ec00Drop(g_unk009cef88, g_unk009cef7c, g_unk009cef80,
                     g_unk009cef84);
    Unk_0050ec00Drop(g_unk009cef9c, g_unk009cef90, g_unk009cef94,
                     g_unk009cef98);
  }
}

// FUNCTION: LEGOBATMAN 0x0050f170
void Unk_0050f170(void) {}

// FUNCTION: LEGOBATMAN 0x0050f180
void RooftopFlight_B_Reset(WORLDINFO_s *world_) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn(&g_unk00aca1f4);
  Unk50c100World *world = (Unk50c100World *)world_;
  g_unk009c9fd0 = GetNamedGameObject(world->ai_sys, "JokerCopter");
  g_unk009ced78 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet1_1");
  g_unk009ced7c =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet1_2");
  g_unk009ced80 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet1_3");
  g_unk009cedd4 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet2_1");
  g_unk009cedd8 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet2_2");
  g_unk009ceddc =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet2_3");
  g_unk009cefa4 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet3_1");
  g_unk009cefa8 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet3_2");
  g_unk009cefac =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet3_3");
  g_unk009cef7c =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet4_1");
  g_unk009cef80 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet4_2");
  g_unk009cef84 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet4_3");
  g_unk009cef90 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet5_1");
  g_unk009cef94 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet5_2");
  g_unk009cef98 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet5_3");
  g_unk009ced84 = CheckGizAIMessage(gizaimessagesys, "BombPhase2_1", 0);
  g_unk009cede0 = CheckGizAIMessage(gizaimessagesys, "BombPhase2_2", 0);
  g_unk009cefb0 = CheckGizAIMessage(gizaimessagesys, "BombPhase2_3", 0);
  g_unk009cef88 = CheckGizAIMessage(gizaimessagesys, "BombPhase2_4", 0);
  g_unk009cef9c = CheckGizAIMessage(gizaimessagesys, "BombPhase2_5", 0);
}

// FUNCTION: LEGOBATMAN 0x0050f400
void RooftopFlight_B_Update(WORLDINFO_s *world) {
  if (g_unk009c9fd0 != 0) {
    Unk_0050ec00Drop(g_unk009ced84, g_unk009ced78, g_unk009ced7c,
                     g_unk009ced80);
    Unk_0050ec00Drop(g_unk009cede0, g_unk009cedd4, g_unk009cedd8,
                     g_unk009ceddc);
    Unk_0050ec00Drop(g_unk009cefb0, g_unk009cefa4, g_unk009cefa8,
                     g_unk009cefac);
    Unk_0050ec00Drop(g_unk009cef88, g_unk009cef7c, g_unk009cef80,
                     g_unk009cef84);
    Unk_0050ec00Drop(g_unk009cef9c, g_unk009cef90, g_unk009cef94,
                     g_unk009cef98);
  }
}

// FUNCTION: LEGOBATMAN 0x0050f970
void Unk_0050f970(void) {}

// GLOBAL: LEGOBATMAN 0x009c9fd4
extern Unk0050db90Obj *g_unk009c9fd4;

// FUNCTION: LEGOBATMAN 0x0050f980
void RooftopFlight_C_Reset(WORLDINFO_s *world_) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn(&g_unk00aca1f4);
  Unk50c100World *world = (Unk50c100World *)world_;
  g_unk009c9fd0 = GetNamedGameObject(world->ai_sys, "JokerCopter");
  g_unk009c9fd4 = GetNamedGameObject(world->ai_sys, "Scareoplane");
  g_unk009ced78 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet1_1");
  g_unk009ced7c =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet1_2");
  g_unk009ced80 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet1_3");
  g_unk009cedd4 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet2_1");
  g_unk009cedd8 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet2_2");
  g_unk009ceddc =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet2_3");
  g_unk009cefa4 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet3_1");
  g_unk009cefa8 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet3_2");
  g_unk009cefac =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet3_3");
  g_unk009cef7c =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet4_1");
  g_unk009cef80 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet4_2");
  g_unk009cef84 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet4_3");
  g_unk009cef90 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet5_1");
  g_unk009cef94 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet5_2");
  g_unk009cef98 =
      AIPathFindLocator((AISYS_s *)world->ai_sys, "JokerBombSet5_3");
  g_unk009ced84 = CheckGizAIMessage(gizaimessagesys, "BombPhase3_1", 0);
  g_unk009cede0 = CheckGizAIMessage(gizaimessagesys, "BombPhase3_2", 0);
  g_unk009cefb0 = CheckGizAIMessage(gizaimessagesys, "BombPhase3_3", 0);
  g_unk009cef88 = CheckGizAIMessage(gizaimessagesys, "BombPhase3_4", 0);
  g_unk009cef9c = CheckGizAIMessage(gizaimessagesys, "BombPhase3_5", 0);
}

// FUNCTION: LEGOBATMAN 0x0050fc20
void RooftopFlight_C_Update(WORLDINFO_s *world) {
  if (g_unk009c9fd0 != 0) {
    Unk_0050ec00Drop(g_unk009ced84, g_unk009ced78, g_unk009ced7c,
                     g_unk009ced80);
    Unk_0050ec00Drop(g_unk009cede0, g_unk009cedd4, g_unk009cedd8,
                     g_unk009ceddc);
    Unk_0050ec00Drop(g_unk009cefb0, g_unk009cefa4, g_unk009cefa8,
                     g_unk009cefac);
    Unk_0050ec00Drop(g_unk009cef88, g_unk009cef7c, g_unk009cef80,
                     g_unk009cef84);
    Unk_0050ec00Drop(g_unk009cef9c, g_unk009cef90, g_unk009cef94,
                     g_unk009cef98);
    char *plane = (char *)g_unk009c9fd4;
    if (*(u32 *)(plane + 0x1414) & 0x1000) {
      *(u32 *)(plane + 0x1310) |= 0x20000000;
    } else {
      *(u32 *)(plane + 0x1310) &= ~0x20000000;
    }
  }
}
