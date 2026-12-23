// gameapi/unk_00605640.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x00605640
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006056e0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006056f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00605640(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's Whipper file (.. Whippers_RegisterGizmo
// 0x606240); callbacks named by their RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include <stddef.h>

typedef struct WHIPPER_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  nuvec_s v1c;      // 0x1c
  numtx_s mtx;      // 0x28
  f32 f68;          // 0x68
  u16 angle;        // 0x6c
  u8 b6e;           // 0x6e
  u8 active : 1;    // 0x6f
  u8 visible : 1;   // 0x6f bit 1
  u8 whipped : 1;   // 0x6f bit 2
  u8 in_use : 1;    // 0x6f bit 3
  i16 sfx;          // 0x70
  u8 b72;           // 0x72, 3 = silent
  u8 pad73[0x74 - 0x73];
  f32 f74;           // 0x74
  f32 f78;           // 0x78
  char name7c[0x10]; // 0x7c
  void *p8c;         // 0x8c

} WHIPPER;

typedef struct WHIPPERSTATE_s {
  u8 pad0[4];
  f32 f4; // 0x04
  f32 f8; // 0x08
  u8 pad0c[0x28 - 0xc];
  i16 sfx; // 0x28
} WHIPPERSTATE;

typedef struct WHIPPERPROGRESS_s {
  u32 visible[1]; // 0x00
  u32 active[1];  // 0x04
  u32 whipped[1]; // 0x08
} WHIPPERPROGRESS;

// GLOBAL: LEGOBATMAN 0x00962ea4
extern WHIPPERSTATE *Whipper_State;
// GLOBAL: LEGOBATMAN 0x00962ea8
extern char *Whipper_OutputNames[];
// GLOBAL: LEGOBATMAN 0x00960534
extern i32 g_unk00960534; // the whip special move
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *g_unk00ab3960[8];

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
i16 Unk00573e30(numtx_s *mtx, i32 sfx);
void Unk00574270(i32 handle);

// FUNCTION: LEGOBATMAN 0x00605710
static void Whipper_RestartSfx(WHIPPER *whipper) {
  if (whipper->sfx != -1) {
    Unk00574270(whipper->sfx);
    whipper->sfx = -1;
  }
  if (Whipper_State->sfx != -1 && whipper->b72 != 3)
    whipper->sfx = Unk00573e30(&whipper->mtx, Whipper_State->sfx);
}

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

// FUNCTION: LEGOBATMAN 0x00605760
i32 Whippers_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->whipper_count == 0) {
    i32 version = EdFileReadInt();
    world->whipper_count = EdFileReadInt();
    for (i32 i = 0; i < world->whipper_count; i++) {
      EdFileRead(world->whippers[i].name, 0x10);
      EdFileReadNuVec(&world->whippers[i].position);
      world->whippers[i].f68 = EdFileReadFloat();
      world->whippers[i].angle = EdFileReadShort();
      world->whippers[i].b6e = EdFileReadChar();
      if (version >= 2)
        world->whippers[i].b72 = EdFileReadChar();
      else
        world->whippers[i].b72 = 0;
      if (version >= 3)
        world->whippers[i].f74 = EdFileReadFloat();
      else
        world->whippers[i].f74 = 0.0f;
      if (version >= 4)
        EdFileRead(world->whippers[i].name7c, 0x10);
      else
        world->whippers[i].name7c[0] = 0;
      world->whippers[i].sfx = -1;
      if (world->whippers[i].f68 < Whipper_State->f4)
        world->whippers[i].f68 = Whipper_State->f4;
      else if (world->whippers[i].f68 > Whipper_State->f8)
        world->whippers[i].f68 = Whipper_State->f8;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006058c0
void Whippers_RestartSfxUnk006058c0(WORLDINFO_s *world) {
  for (i32 i = 0; i < world->whipper_count; i++)
    Whipper_RestartSfx(&world->whippers[i]);
}

// FUNCTION: LEGOBATMAN 0x00605950
void *Whippers_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->whippers = NULL;
  world->whipper_count = 0;
  if (world->current_level->max_whippers > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->whippers = (WHIPPER *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_whippers * sizeof(WHIPPER);
  }
  return world->whippers;
}

void Whippers_Reset(void *world, void *unused, void *progress);

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
struct GIZOBSTACLE_s;
GIZOBSTACLE_s *GizObstacle_FindByName(GIZOBSTACLESYS_s *sys, char *name);
extern WORLDINFO_s *WORLD;

// FUNCTION: LEGOBATMAN 0x006059a0
static void Whipper_Place(WHIPPER *w) {
  w->f78 = 0.0f;
  w->active = 1;
  w->visible = 1;
  w->whipped = 0;
  w->in_use = 0;
  if (w->b6e == 0) {
    NuVecRotateY(&w->v1c, (nuvec_s *)((char *)Whipper_State + 0xc), w->angle);
    NuVecAdd(&w->v1c, &w->v1c, &w->position);
  } else {
    NuVecRotateY(&w->v1c, (nuvec_s *)((char *)Whipper_State + 0x18), w->angle);
    NuVecAdd(&w->v1c, &w->v1c, &w->position);
    w->v1c.y -= w->f68;
  }
  NuMtxSetRotationY(&w->mtx, w->angle + 0x8000);
  NuMtxTranslate(&w->mtx, &w->v1c);
  if (w->name7c[0] != 0)
    w->p8c = GizObstacle_FindByName(WORLD->giz_obstacle_sys, w->name7c);
  else
    w->p8c = 0;
}

// FUNCTION: LEGOBATMAN 0x00605a50
void Whippers_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
  if (world == NULL || world->whippers == NULL)
    return;
  WHIPPER *record = world->whippers;
  for (i32 i = 0; i < world->whipper_count; ++i, ++record) {
    Whipper_Place(&world->whippers[i]);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      record->visible = (progress->visible[word] & bit) != 0;
      record->active = (progress->active[word] & bit) != 0;
      record->whipped = (progress->whipped[word] & bit) != 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00605b20
void Whipper_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((WHIPPER *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x00605b40
i32 Whipper_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo != NULL && gizmo->object != NULL) {
    WHIPPER *whipper = (WHIPPER *)gizmo->object;
    if (query & 1) {
      if (whipper->active)
        return value;
      return value == 0;
    }
    whipper->active = value == 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00605b80
static void Whipper_SetVisible(WHIPPER *whipper, i32 visible) {
  whipper->visible = visible != 0;
  if (whipper->visible) {
    if (Whipper_State->sfx != -1 && whipper->sfx == -1 && whipper->b72 != 3)
      whipper->sfx = Unk00573e30(&whipper->mtx, Whipper_State->sfx);
  } else if (whipper->sfx != -1) {
    Unk00574270(whipper->sfx);
    whipper->sfx = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x00605bf0
void Whipper_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL) {
    WHIPPER *whipper = (WHIPPER *)gizmo->object;
    if (whipper != NULL)
      Whipper_SetVisible(whipper, visible);
  }
}

// FUNCTION: LEGOBATMAN 0x00605c10
void Whippers_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  WHIPPER *whipper = world->whippers;
  if (whipper == NULL)
    return;
  for (i32 i = 0; i < world->whipper_count; i++, whipper++) {
    if (whipper->whipped) {
      whipper->in_use = 1;
      continue;
    }
    whipper->in_use = 0;
    if (g_unk00960534 != -1) {
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *obj = g_unk00ab3960[j];
        if (obj != NULL && obj->b9db == g_unk00960534 &&
            (obj->b9e1 == 7 || obj->b9e1 == 8) &&
            (WHIPPER *)obj->techno == whipper) {
          whipper->in_use = 1;
          break;
        }
      }
    }
  }
}

void Whippers_LateUpdate(void *world, void *unused, f32 dt);
void Whippers_Draw(void *world, void *unused, f32 dt);

extern "C++" i32 AddGameDebris(void *system, i32 type, nuvec_s *position);
extern "C++" void AddPartDebris(void *sys, i32 index, nuvec_s *position);
extern "C++" void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags,
                                    i32 volume);
extern "C" i32 DeletePlatinst(i32 index);
extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern WORLDINFO_s *WORLD;

// FUNCTION: LEGOBATMAN 0x00605cb0
static void Whipper_Smash(char *w) {
  w[0x6f] &= 0xfc;
  if (w[0x6f] & 2) {
    u16 t = *(u16 *)((char *)Whipper_State + 0x28);
    if (t != (u16)-1 && *(i16 *)(w + 0x70) == -1 && w[0x72] != 3)
      *(i16 *)(w + 0x70) = NewPlatPickupInst(w + 0x28, (i16)t);
  } else if (*(u16 *)(w + 0x70) != (u16)-1) {
    DeletePlatinst(*(i16 *)(w + 0x70));
    *(u16 *)(w + 0x70) = 0xffff;
  }
  u16 d = *(u16 *)((char *)Whipper_State + 0x2a);
  if (d != (u16)-1)
    AddGameDebris(*(void **)((char *)WORLD + 0x138), (i16)d,
                  (nuvec_s *)(w + 0x58));
  u16 p = *(u16 *)((char *)Whipper_State + 0x2c);
  if (p != (u16)-1)
    AddPartDebris(*(void **)((char *)WORLD + 0x13c), (i16)p,
                  (nuvec_s *)(w + 0x58));
  GameAudio_PlaySfx(0x72, (nuvec_s *)(w + 0x58), 0, 0);
}

struct WhipperAttached {
  char pad0[0x34];
  struct WhipperAttachedInfo {
    char pad0[0x18];
    i32 type;
  } *info; // 0x34
  char pad38[0xc4 - 0x38];
  u8 bc4;
};

extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00605d80
void Whippers_LateUpdate(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  WHIPPER *w = world->whippers;
  if (w != NULL) {
    for (i32 i = 0; i < world->whipper_count; i++, w++) {
      if (w->visible && w->active) {
        WhipperAttached *obj = (WhipperAttached *)w->p8c;
        if (obj != NULL) {
          if (obj->info->type == 2) {
            w->whipped = 1;
            if (!obj->bc4)
              Whipper_Smash((char *)w);
          } else {
            w->whipped = 0;
          }
        } else if (w->f78 > 0.0f) {
          f32 t = w->f78 - FRAMETIME;
          w->f78 = t;
          if (t <= 0.0f) {
            w->f78 = 0.0f;
            w->whipped = 0;
          }
        }
      }
    }
  }
}

extern f32 g_unk00851344;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00605e30
u8 *FindNearestEntry_00605e30(u8 *ctx, nuvec_s *pos, u8 *obj, f32 *out) {
  u8 *e = *(u8 **)(ctx + 0x5204);
  u8 *best = 0;
  f32 bestDist;
  if (obj) {
    f32 r = *(f32 *)(obj + 0x1dc) + 0.25;
    bestDist = r * r;
  } else {
    bestDist = g_unk00851344;
  }
  for (i32 i = 0; i < *(i32 *)(ctx + 0x5208); i++, e += 0x90) {
    f32 d;
    if (obj) {
      u8 fl = e[0x6f];
      if (!(fl & 1) || !(fl & 2) || (fl & 0xc)) {
        continue;
      }
      u8 *q = *(u8 **)(e + 0x8c);
      if (q) {
        u8 *r = *(u8 **)(q + 0x34);
        if ((r[0xa] & 1) || *(i32 *)(r + 0x18) != 0) {
          continue;
        }
      }
      d = NuVecDistSqr(pos, (nuvec_s *)(e + 0x1c), 0);
    } else {
      d = NuVecDistSqr(pos, (nuvec_s *)(e + 0x10), 0);
    }
    if (d < bestDist) {
      bestDist = d;
      best = e;
    }
  }
  if (out) {
    *out = bestDist;
  }
  return best;
}

int NuSpecialDrawAt(void *sp, numtx_s *mtx);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

// FUNCTION: LEGOBATMAN 0x00605f20
void Whippers_Draw(WORLDINFO_s *world) {
  WHIPPER *w = world->whippers;
  if (w != NULL) {
    for (i32 i = 0; i < world->whipper_count; i++, w++) {
      if (w->visible) {
        numtx_s m;
        if (w->b72 != 3 && *(i16 *)Whipper_State != -1 &&
            world->lev_objs[(i16) * (u16 *)Whipper_State].active != 0) {
          m = w->mtx;
          NuSpecialDrawAt(&world->lev_objs[(i16) * (u16 *)Whipper_State], &m);
          if (w->b72 == 0 && *(i16 *)((char *)Whipper_State + 2) != -1 &&
              world->lev_objs[(i16) * (u16 *)((char *)Whipper_State + 2)]
                      .active != 0) {
            NuSpecialDrawAt(
                &world->lev_objs[(i16) * (u16 *)((char *)Whipper_State + 2)],
                &m);
          }
        }
        if (w->active && !w->whipped && (*((u8 *)Whipper_State + 0x2e) & 1)) {
          nuvec_s p;
          p.x = w->v1c.x;
          p.y = w->v1c.y + (double)0.005f;
          p.z = w->v1c.z;
          FloorTarget_Draw(world, &p, 0, 0, 1.0f, 1.0f, -1, -1);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00606060
i32 Whippers_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_whippers;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00606080
void Whippers_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->whipper_count; i++) {
    if (NuStrLen(world->whippers[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->whippers[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x006060f0
char *Whipper_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((WHIPPER *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x00606100
i32 Whipper_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  return ((WHIPPER *)gizmo->object)->whipped;
}

// FUNCTION: LEGOBATMAN 0x00606120
char *Whipper_GetOutputName(GIZMO *gizmo, i32 output) {
  return Whipper_OutputNames[output];
}

// FUNCTION: LEGOBATMAN 0x00606130
i32 Whipper_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x00606140
void *Whippers_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(WHIPPERPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x00606160
void Whippers_ClearProgress(void *world, void *progress_ptr) {
  WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
    progress->whipped[0] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00606180
void Whippers_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Whippers_ClearProgress(NULL, progress);
  if (world != NULL && world->whippers != NULL) {
    WHIPPER *whipper = world->whippers;
    for (i32 i = 0; i < world->whipper_count; i++, whipper++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!whipper->active)
        progress->active[word] &= ~bit;
      if (!whipper->visible)
        progress->visible[word] &= ~bit;
      if (whipper->p8c == NULL && whipper->whipped && whipper->f74 <= 0.0f)
        progress->whipped[word] |= bit;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00aca6b0
i32 whipper_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x00606240
ADDGIZMOTYPE *Whippers_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00962f70
  static char *name = "Whipper";
  // GLOBAL: LEGOBATMAN 0x00aca6c0
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(WHIPPERPROGRESS);
  addtype.fns.get_max_gizmos_fn = Whippers_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Whippers_AddGizmos;
  addtype.fns.early_update_fn = Whippers_EarlyUpdate;
  addtype.fns.late_update_fn = Whippers_LateUpdate;
  addtype.fns.draw_fn = Whippers_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Whipper_GetGizmoName;
  addtype.fns.get_output_fn = Whipper_GetOutput;
  addtype.fns.get_output_name_fn = Whipper_GetOutputName;
  addtype.fns.get_num_outputs_fn = Whipper_GetNumOutputs;
  addtype.fns.activate_fn = Whipper_Activate;
  addtype.fns.activate_rev_fn = Whipper_ActivateRev;
  addtype.fns.set_visibility_fn = Whipper_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Whippers_AllocateProgressData;
  addtype.fns.clear_progress_fn = Whippers_ClearProgress;
  addtype.fns.store_progress_fn = Whippers_StoreProgress;
  addtype.fns.reset_fn = Whippers_Reset;
  addtype.fns.reserve_buffer_space_fn = Whippers_ReserveBufferSpace;
  addtype.fns.load_fn = Whippers_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  whipper_gizmotype_id = type_id;
  return &addtype;
}

struct Byte9e1View {
  char pad0[0x9e1];
  char v;
};

struct GIZOBSTACLE;
void GizObstacle_PlayForwards(GIZOBSTACLE *obstacle);

struct WhipperObstacleData {
  char pad0[0x6f];
  unsigned char flags;
  char pad1[4];
  f32 f74;
  f32 f78;
  char pad2[0x8c - 0x7c];
  GIZOBSTACLE *obstacle;
};

struct WhipperView {
  char pad0[0x9bc];
  WhipperObstacleData *data;
};

extern f32 g_unk008514d0;

struct SmashTarget {
  char pad0[0x74];
  f32 f74;
  char pad78[0x14];
  i32 f8c;
};
// FUNCTION: LEGOBATMAN 0x00606370
static void Whipper_CheckSmash(char *s) {
  SmashTarget *d = *(SmashTarget **)(s + 0x9bc);
  if (d->f8c == 0 && *(void **)(s + 0x9bc) != 0 && d->f74 <= 0.0f) {
    Whipper_Smash((char *)d);
    *(f32 *)(s + 0x6c) = g_unk008514d0;
    s[0x24d] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006063b0
static void Whipper_PlayObstacle(WhipperView *w) {
  if (w->data->obstacle) {
    GizObstacle_PlayForwards(w->data->obstacle);
    return;
  }
  w->data->flags |= 4;
  w->data->f78 = w->data->f74;
}

extern i32 (*g_unk00aca6bc)(i32, i32);
extern i32 g_unk00960dec;
void Hint_SetComplete(i32 id);

extern i16 *g_unk00962eb0;
extern i16 *g_unk00962eb4;
extern i16 *g_unk00962eb8;
extern i16 *g_unk00962ebc;
extern i16 *g_unk00962ec0;
extern i16 *g_unk00962ec4;
struct PickSub00606430 {
  char pad0[0xc];
  i32 *tbl;
};
struct PickView00606430 {
  char pad0[0x50];
  PickSub00606430 *p50;
};

struct HitObjView {
  char pad0[0x140c];
  u32 flags140c;
};
void FUN_005f4550(HitObjView *a, HitObjView *b, i32 c);
i32 ObjHitObj_Flags(HitObjView *obj);
void ObjHitObj(HitObjView *a, HitObjView *b, i32 c, i32 flags, i32 e, i32 f);
// FUNCTION: LEGOBATMAN 0x006063f0
static void FUN_006063f0(HitObjView *a, HitObjView *b) {
  if (a == 0 || b == 0) {
    return;
  }
  FUN_005f4550(a, b, -1);
  ObjHitObj(a, b, 1, ObjHitObj_Flags(a) | 0x8000, 0, 1);
  b->flags140c |= 4;
}

// Keeps Whipper_CheckSmash, Whipper_PlayObstacle and FUN_006063f0 alive and
// static until their caller (0x006073a0) is in this file.
void Unk_InlineUser_006073a0(char *obj, i32 mode) {
  if (mode == 1) {
    Whipper_CheckSmash(obj);
  } else if (mode == 2) {
    Whipper_CheckSmash(obj);
  } else if (mode == 3) {
    HitObjView *t = *(HitObjView **)(obj + 0x9a8);
    if (t != 0)
      FUN_006063f0((HitObjView *)obj, t);
  } else if (mode == 4) {
    HitObjView *t = *(HitObjView **)(obj + 0x9a8);
    if (t != 0)
      FUN_006063f0((HitObjView *)obj, t);
  } else if (mode == 5) {
    Whipper_PlayObstacle((WhipperView *)obj);
  } else {
    Whipper_CheckSmash(obj);
  }
}

// FUNCTION: LEGOBATMAN 0x00606430
static i32 FUN_00606430(PickView00606430 *v, i32 dflt) {
  i32 cand[3];
  i32 n = 0;
  i32 a, b;
  if (g_unk00962eb0 && g_unk00962ebc && (a = *g_unk00962eb0) != -1 &&
      v->p50->tbl[a] != 0 && (b = *g_unk00962ebc) != -1 &&
      v->p50->tbl[b] != 0) {
    cand[n++] = a;
  }
  if (g_unk00962eb4 && g_unk00962ec0 && (a = *g_unk00962eb4) != -1 &&
      v->p50->tbl[a] != 0 && (b = *g_unk00962ec0) != -1 &&
      v->p50->tbl[b] != 0) {
    cand[n++] = a;
  }
  if (g_unk00962eb8 && g_unk00962ec4 && (a = *g_unk00962eb8) != -1 &&
      v->p50->tbl[a] != 0 && (b = *g_unk00962ec4) != -1 &&
      v->p50->tbl[b] != 0) {
    cand[n++] = a;
  }
  if (n > 0) {
    return cand[qrand() / (0xffff / n + 1)];
  }
  return dflt;
}

// Keeps FUN_00606430 alive and static until its caller (0x006086d0) is in this
// file.
i32 Unk_InlineUser_00606430(PickView00606430 *v, i32 a, i32 b) {
  return FUN_00606430(v, a) + FUN_00606430(v, b);
}

struct PickView00606520 {
  char pad0[0x50];
  PickSub00606430 *p50;
  char pad54[0x9d0 - 0x54];
  i16 f9d0;
};

// FUNCTION: LEGOBATMAN 0x00606520
static i32 FUN_00606520(PickView00606520 *v) {
  i32 cand[3];
  i32 n;
  i32 i;
  i32 *tbl;
  if (v->f9d0 != -1 && v->p50->tbl[v->f9d0] != 0) {
    tbl = v->p50->tbl;
    for (i = 0; i < 3; i++) {
      if ((&g_unk00962eb0)[i] && v->f9d0 == *(&g_unk00962eb0)[i] &&
          (&g_unk00962ebc)[i] && *(&g_unk00962ebc)[i] != -1 &&
          tbl[*(&g_unk00962ebc)[i]] != 0) {
        v->f9d0 = *(&g_unk00962ebc)[i];
        return 1;
      }
    }
    return 0;
  }
  n = 0;
  i32 a = *g_unk00962ebc;
  if (a != -1 && v->p50->tbl[a] != 0) {
    cand[0] = a;
    n = 1;
  }
  i32 b = *g_unk00962ec0;
  if (b != -1 && v->p50->tbl[b] != 0) {
    cand[n] = b;
    n++;
  }
  i32 c = *g_unk00962ec4;
  if (c != -1 && v->p50->tbl[c] != 0) {
    cand[n] = c;
    n++;
  }
  if (n > 0) {
    v->f9d0 = cand[qrand() / (0xffff / n + 1)];
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x009619f4
extern i16 g_unk009619f4;
// GLOBAL: LEGOBATMAN 0x00961a08
extern i16 g_unk00961a08;
// GLOBAL: LEGOBATMAN 0x00961a10
extern i16 g_unk00961a10;
// GLOBAL: LEGOBATMAN 0x00961a14
extern i16 g_unk00961a14;
// GLOBAL: LEGOBATMAN 0x00961a18
extern i16 g_unk00961a18;
// GLOBAL: LEGOBATMAN 0x00961a2c
extern i16 g_unk00961a2c;
// GLOBAL: LEGOBATMAN 0x00961a30
extern i16 g_unk00961a30;
// GLOBAL: LEGOBATMAN 0x00961a38
extern i16 g_unk00961a38;
// GLOBAL: LEGOBATMAN 0x00961a3c
extern i16 g_unk00961a3c;

struct Unk606640Tbl {
  char pad0[0xc];
  i32 *tbl; // 0x0c
};
struct Unk606640Target {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1c[0x30 - 0x1c];
  f32 x30;
  char pad34[4];
  f32 z38;
  char pad3c[0x58 - 0x3c];
  f32 x58;
  char pad5c[4];
  f32 z60;
  char pad64[0x6f - 0x64];
  u8 flags6f;
  char pad70[0x80 - 0x70];
  f32 x80;
  char pad84[4];
  f32 z88;
  char pad8c[0xa0 - 0x8c];
  u32 flagsa0;
  char pada4[0x148 - 0xa4];
  u8 flags148;
  char pad149[0x21a - 0x149];
  u8 flags21a;
};
struct nupad_s;
struct ANIMPACKET_s;

struct Unk606640View {
  char pad0[0x50];
  Unk606640Tbl *p50;
  char pad54[0x5a - 0x54];
  u16 angle5a;
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x98c - 0x68];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9a8 - 0x99c];
  Unk606640Target *p9a8;
  char pad9ac[0x9bc - 0x9ac];
  Unk606640Target *p9bc;
  char pad9c0[0x9d0 - 0x9c0];
  i16 s9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 f9d9;
  char pad9da[0x9e1 - 0x9da];
  i8 f9e1;
  char pad9e2[2];
  u32 f9e4;
  char pad9e8[0x112c - 0x9e8];
  nupad_s **pad112c;
  char pad1130[0x15b0 - 0x1130];
  i16 s15b0;
};

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);

// STUB: LEGOBATMAN 0x00606640
static void FUN_00606640(Unk606640Target *a, Unk606640Target *b,
                         Unk606640View *o) {
  i8 m = o->f9e1;
  switch (m) {
  case 7:
  case 8:
    if (o->p9bc && (o->p9bc->flags6f & 2) && !(o->p9bc->flags6f & 4)) {
      i16 s2;
      if (m == 7) {
        i16 s1 = g_unk00961a2c;
        if (s1 == -1 || o->p50->tbl[s1] == 0)
          break;
        o->s9d0 = s1;
        o->f98c = 0.0f;
        o->f9d9 = m;
        s2 = g_unk00961a30;
      whip:
        if (s2 != -1 && o->p50->tbl[s2] != 0) {
          o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 0);
        } else {
          o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
        }
        o->f9e4 &= ~0x40;
        GameAudio_PlaySfx(0x70, &o->p9bc->pos, GameAudio_GetPlrSfxBits(o), 0);
        NewBuzzFrames(*o->pad112c, 2, 0);
        return;
      } else {
        i16 s1 = g_unk00961a38;
        if (s1 == -1 || o->p50->tbl[s1] == 0)
          break;
        o->s9d0 = s1;
        o->f98c = 0.0f;
        o->f9d9 = m;
        s2 = g_unk00961a3c;
        goto whip;
      }
    }
    break;
  case 5:
    if (o->p9bc && (o->p9bc->flagsa0 & 0x4000) &&
        (o->p9bc->flagsa0 & 0x800000)) {
      if (!FUN_00606520((PickView00606520 *)o)) {
        o->s9d0 = g_unk00961a10;
      }
      o->f98c = 0.0f;
      o->f9d9 = o->f9e1;
      o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
      o->f9e4 &= ~0x40;
      o->angle5a = NuAtan2D(o->p9bc->x30 - o->f5c, o->p9bc->z38 - o->f64);
      return;
    }
    break;
  case 6:
    if (o->p9bc && (o->p9bc->flagsa0 & 0x4000) &&
        (o->p9bc->flagsa0 & 0x800000)) {
      if (!FUN_00606520((PickView00606520 *)o)) {
        o->s9d0 = g_unk00961a10;
      }
      o->f98c = 0.0f;
      o->f9d9 = o->f9e1;
      o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
      o->f9e4 &= ~0x40;
      o->angle5a = NuAtan2D(o->p9bc->x58 - o->f5c, o->p9bc->z60 - o->f64);
      return;
    }
    break;
  case 4:
    if (o->p9bc && (o->p9bc->flags148 & 1) && (o->p9bc->flags21a & 4)) {
      if (!FUN_00606520((PickView00606520 *)o)) {
        o->s9d0 = g_unk00961a10;
      }
      o->f98c = 0.0f;
      o->f9d9 = o->f9e1;
      o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
      o->f9e4 &= ~0x40;
      o->angle5a = NuAtan2D(o->p9bc->x30 - o->f5c, o->p9bc->z38 - o->f64);
      return;
    }
    break;
  case 3:
    if (o->p9bc && (o->p9bc->flagsa0 & 0x4000) &&
        (o->p9bc->flagsa0 & 0x800000)) {
      i16 s = g_unk00961a18;
      if ((o->f9e4 & 0x100) && s != -1 && o->p50->tbl[s] != 0) {
        o->s9d0 = s;
      } else if (!FUN_00606520((PickView00606520 *)o)) {
        o->s9d0 = g_unk00961a14;
      }
      o->f98c = 0.0f;
      o->f9d9 = o->f9e1;
      o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
      o->f9e4 &= ~0x40;
      o->angle5a = NuAtan2D(o->p9bc->x30 - o->f5c, o->p9bc->z38 - o->f64);
      return;
    }
    break;
  case 9:
    if (o->p9a8) {
      i16 s = g_unk00961a18;
      if ((o->f9e4 & 0x100) && s != -1 && o->p50->tbl[s] != 0) {
        o->s9d0 = s;
      } else if (!FUN_00606520((PickView00606520 *)o)) {
        o->s9d0 = g_unk009619f4;
      }
      o->f98c = 0.0f;
      o->f9d9 = o->f9e1;
      o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
      o->f9e4 &= ~0x40;
      o->angle5a = NuAtan2D(o->p9a8->x80 - o->f5c, o->p9a8->z88 - o->f64);
      return;
    }
    break;
  case 2:
    o->s9d0 = g_unk00961a08;
    o->f98c = 0.0f;
    o->f9d9 = m;
    o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
    o->f9e4 = (o->f9e4 & ~0x40) | 0x100000;
    ResetAnimPacket((ANIMPACKET_s *)((char *)o + 8), -1);
    if (a) {
      o->p9a8 = a;
    } else if (b) {
      o->p9bc = b;
    }
    return;
  case 10:
    o->f98c = 0.0f;
    o->f9d9 = m;
    o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
    o->f9e4 &= ~0x40;
    return;
  }
  o->f9e1 = 1;
  if (!FUN_00606520((PickView00606520 *)o)) {
    o->s9d0 = g_unk009619f4;
  }
  o->f98c = 0.0f;
  o->f9d9 = o->f9e1;
  o->f998 = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
  o->f9e4 &= ~0x40;
}

// Keeps FUN_00606640 alive and static until its caller (0x006073a0) is in this
// file.
void Unk_InlineUser_00606640(Unk606640View *o, Unk606640Target *t, i32 mode) {
  if (mode == 0) {
    FUN_00606640(o->p9a8, o->p9bc, o);
  } else {
    FUN_00606640(t, o->p9bc, o);
  }
}

// FUNCTION: LEGOBATMAN 0x00606cf0
void __fastcall FUN_00606cf0(i32 a, i32 b) {
  if (g_unk00aca6bc == NULL || g_unk00aca6bc(b, a) != 0) {
    Hint_SetComplete(g_unk00960dec);
  }
}
// write it here

struct CamPosView {
  char pad0[0x5c];
  f32 f5c, f60, f64;
  char pad1[0x94c - 0x68];
  f32 f94c[3];
  f32 f958, f95c, f960, f964[3];
  char pad2[0x98c - 0x970];
  f32 f98c;
  char pad3[0x998 - 0x990];
  f32 f998;
  char pad4[0x9d9 - 0x99c];
  u8 f9d9;
  char pad5[0x9e1 - 0x9da];
  u8 f9e1;
  char pad6[2];
  u8 f9e4;
};

struct WhipObjView0 {
  char pad0[0x9bc];
  i32 f9bc;
  char pad1[0x9db - 0x9c0];
  i8 f9db;
  char pad2[5];
  u8 f9e1;
};
void FUN_00643ec0(void *obj, i32 mode);

// FUNCTION: LEGOBATMAN 0x00606d20
void FUN_00606d20(WhipObjView0 *o) {
  if (g_unk00960534 != -1) {
    if (o->f9db == g_unk00960534 && o->f9e1 == 6 && o->f9bc != 0) {
      FUN_00643ec0(o, 2);
      o->f9db = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00606d60
void FUN_00606d60(CamPosView *p, f32 *out) {
  if (p->f9d9 == 7 && !(p->f9e4 & 8)) {
    out[0] = p->f958;
    out[2] = p->f960;
    out[1] = p->f60;
    return;
  }
  if (p->f9e1 == 8) {
    f32 t;
    f32 *from;
    f32 *to;
    if (p->f9d9 == 0) {
      t = p->f98c / p->f998;
      from = p->f94c;
      to = &p->f958;
    } else if (p->f9e4 & 8) {
      t = p->f98c / p->f998;
      from = &p->f958;
      to = p->f964;
    } else {
      t = 1.0f;
      to = &p->f958;
      from = to;
    }
    out[0] = (to[0] - from[0]) * t + from[0];
    out[1] = (to[1] - from[1]) * t + from[1];
    out[2] = (to[2] - from[2]) * t + from[2];
    return;
  }
  ((u32 *)out)[0] = ((u32 *)&p->f5c)[0];
  ((u32 *)out)[1] = ((u32 *)&p->f5c)[1];
  ((u32 *)out)[2] = ((u32 *)&p->f5c)[2];
}

// FUNCTION: LEGOBATMAN 0x00606e40
bool IsByte9e1NotEight(Byte9e1View *p) { return p->v != 8; }

struct WhipObjView {
  char pad0[0x9a8];
  i32 f9a8;
  char pad1[0x9bc - 0x9ac];
  i32 f9bc;
  char pad2[0x9db - 0x9c0];
  i8 f9db;
  char pad3[0x9e1 - 0x9dc];
  u8 f9e1;
};

// FUNCTION: LEGOBATMAN 0x00606e60
i32 WhipObjCheck(WhipObjView *o) {
  if (g_unk00960534 != -1 && o->f9db == g_unk00960534 && o->f9e1 == 2 &&
      o->f9a8 == 0 && o->f9bc == 0) {
    return 1;
  }
  return 0;
}

struct Unk00606ea0Inner {
  char pad0[0x1c];
  i32 v[3];
};

struct Unk00606ea0Obj {
  char pad0[0x9bc];
  Unk00606ea0Inner *inner9bc;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
  char pad9dc[5];
  u8 b9e1;
  char pad9e2[2];
  u8 b9e4;
};

// FUNCTION: LEGOBATMAN 0x00606ea0
Unk00606ea0Inner *Unk_00606ea0(Unk00606ea0Obj *obj, i32 *out) {
  Unk00606ea0Inner *in;
  if (g_unk00960534 != -1 && obj->b9db == g_unk00960534 &&
      (obj->b9e1 == 7 || obj->b9e1 == 8) && (in = obj->inner9bc) != NULL &&
      (obj->b9e4 & 8) == 0) {
    if (out != NULL && obj->b9e1 == 8) {
      out[0] = in->v[0];
      out[1] = in->v[1];
      out[2] = in->v[2];
    }
    return obj->inner9bc;
  }
  return NULL;
}

struct WhipTargetObj {
  i16 id; // 0x00
  char pad2[0x16 - 2];
  u8 b16; // 0x16
};

struct WhipPlayerPart {
  char pad0[0x148];
  u32 flags; // 0x148
};

struct WhipPlayerInner {
  char pad0[0x24];
  WhipPlayerPart *part; // 0x24
};

struct WhipPlayerObj {
  char pad0[0x54];
  WhipPlayerInner *inner; // 0x54
  char pad58[0x19c - 0x58];
  nuvec_s pos; // 0x19c
  char pad1a8[0x1fc - 0x1a8];
  u8 b1fc; // 0x1fc
  char pad1fd[0x1418 - 0x1fd];
  u32 f1418; // 0x1418
};

// GLOBAL: LEGOBATMAN 0x00960de4
extern i32 g_unk00960de4;
// GLOBAL: LEGOBATMAN 0x00960de8
extern i32 g_unk00960de8;
// FUNCTION: LEGOBATMAN 0x00606f10
i32 FUN_00606f10(WhipTargetObj *obj) {
  if (obj->b16 != 0) {
    return 0;
  }
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  WHIPPER *ws;
  i32 which;
  if (world == NULL || (ws = world->whippers) == NULL) {
    return 0;
  }
  if (world->area != NULL &&
      (*(u8 *)((char *)world->area + 0x7c) & 0x40) != 0) {
    return 0;
  }
  if (g_unk00960de4 != -1 && obj->id == g_unk00960de4) {
    which = g_unk00960de4;
  } else if (g_unk00960de8 != -1 && obj->id == g_unk00960de8) {
    which = g_unk00960de8;
  } else {
    return 0;
  }
  {
    WhipPlayerObj *list[8];
    i32 n = 0;
#define WHIP_COLLECT(e)                                                        \
  {                                                                            \
    WhipPlayerObj *p = (WhipPlayerObj *)(e);                                   \
    if (p != NULL && (p->b1fc & 0x80) != 0 &&                                  \
        (p->inner->part->flags & 0x200) != 0 && (p->f1418 & 0x400000) == 0) {  \
      list[n++] = p;                                                           \
    }                                                                          \
  }
    for (i32 i = 0; i < 8; i += 4) {
      WHIP_COLLECT(g_unk00ab3960[i]);
      WHIP_COLLECT(g_unk00ab3960[i + 1]);
      WHIP_COLLECT(g_unk00ab3960[i + 2]);
      WHIP_COLLECT(g_unk00ab3960[i + 3]);
    }
#undef WHIP_COLLECT
    if (n != 0) {
      WHIPPER *w = ws;
      for (i32 k = 0; k < world->whipper_count; k++, w++) {
        if ((which == g_unk00960de4 && w->b6e == 0) ||
            (which == g_unk00960de8 && w->b6e == 1)) {
          for (i32 j = 0; j < n; j++) {
            if (NuVecDistSqr(&list[j]->pos, &w->v1c, 0) < 0.0625f) {
              return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00aca6b4
extern i32 g_unk00aca6b4;
// GLOBAL: LEGOBATMAN 0x00aca6b8
extern i32 g_unk00aca6b8;

// FUNCTION: LEGOBATMAN 0x00607110
i32 FUN_00607110(void) {
  return g_unk00aca6b4 != 0 &&
         (g_unk00aca6bc == NULL ||
          g_unk00aca6bc(g_unk00aca6b4, g_unk00aca6b8) != 0);
}

struct Unk00607140Obj {
  char pad0[0x9d9];
  u8 b9d9;
  char pad9da[0x9e1 - 0x9da];
  i8 b9e1;
  char pad9e2[2];
  u8 b9e4;
};

extern i32 g_unk00962ec8;
extern i32 g_unk00962ecc;

// FUNCTION: LEGOBATMAN 0x00607140
i32 Unk_00607140(Unk00607140Obj *obj, i32 flag) {
  if (flag) {
    if (g_unk00962ec8 == 0) {
      return 0;
    }
  } else if (g_unk00962ecc == 0) {
    return 0;
  }
  i8 k = obj->b9e1;
  if (k == 1 || k == 2 || k == 3 || k == 9) {
    return 1;
  }
  if (k == 4 || k == 5 || k == 6) {
    u8 b = obj->b9d9;
    if (b == 0) {
      return 1;
    }
    if (b != k || (obj->b9e4 & 0x40)) {
      return 0;
    }
    return 1;
  }
  return 0;
}

struct WhipDrawInner {
  numtx_s mtx; // 0x00, rotation part used; translation at 0x30
  char pad40[0xb0 - 0x40];
  char *special; // 0xb0, +0x30 is the special handle
};

struct WhipDrawObj {
  char pad0[0x246];
  u16 f246; // 0x246
  char pad248[0x988 - 0x248];
  f32 f988;
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9bc - 0x99c];
  WhipDrawInner *inner; // 0x9bc
  char pad9c0[0x9ca - 0x9c0];
  u16 f9ca; // 0x9ca
  char pad9cc[0x9d9 - 0x9cc];
  u8 mode; // 0x9d9
  char pad9da[0x9e4 - 0x9da];
  u8 flags; // 0x9e4
};

void NuMtxSetIdentity(numtx_s *m);
void FUN_00643aa0(char *obj, void *m, nuvec_s *out);
void FUN_00643d10(char *obj, f32 *out, f32 offset);
void QuatInterpolateRotationMatrix(NUMTX *result, NUMTX *first, NUMTX *second,
                                   f32 fraction);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// FUNCTION: LEGOBATMAN 0x006071b0
void FUN_006071b0(WhipDrawObj *o) {
  numtx_s scratch, rotY, res, A;
  nuvec_s add, start, off;
  if (o->mode == 6 && (o->flags & 0x40) != 0 && o->inner != NULL) {
    FUN_00643aa0((char *)o, &scratch, &add);
    start = *(nuvec_s *)&o->inner->mtx.m30;
    NuMtxSetIdentity(&A);
    u32 *src = (u32 *)o->inner;
    u32 *dst = (u32 *)&A;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    FUN_00643d10((char *)o, &off.x, 0.0f);
    NuVecAdd(&off, &off, &add);
    NuMtxSetRotationY(&rotY, o->f9ca + o->f246);
    f32 t;
    if (o->f998 > o->f988) {
      t = (o->f98c - o->f988) / (o->f998 - o->f988);
    } else {
      t = 1.0f;
    }
    QuatInterpolateRotationMatrix(&res, &A, &rotY, t);
    res.m30 = t * (off.x - start.x) + start.x;
    res.m31 = t * (off.y - start.y) + start.y +
              NuSinApprox((i32)(t * 32768.0)) * 0.25;
    res.m32 = start.z + (off.z - start.z) * t;
    NuSpecialDrawAt(o->inner->special + 0x30, &res);
  }
}

struct CHARACTERMODEL_s;
i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);

struct Unk00608980Obj {
  char pad0[0x50];
  CHARACTERMODEL_s *model;
  struct {
    char pad[0x24];
    char *p24;
  } *f54;
  char pad58[2];
  u16 angle;
  f32 x;
  f32 y;
  f32 z;
  char pad68[0x958 - 0x68];
  f32 f958;
  char pad95c[4];
  f32 f960;
  char pad964[0x9d0 - 0x964];
  i16 anim;
  char pad9d2[0x9e1 - 0x9d2];
  u8 mode;
  char pad9e2[2];
  u8 f9e4;
  char pad9e5[0x1440 - 0x9e5];
  f32 vx;
  f32 vy;
  f32 vz;
};

// FUNCTION: LEGOBATMAN 0x00608980
i32 FUN_00608980(Unk00608980Obj *o) {
  nuvec_s v;
  f32 out[3];
  u8 m = o->mode;
  if (m == 7) {
    if (o->f9e4 & 8) {
      AnimSpeedXZ(o->model, o->anim, &v.x, &v.z);
      v.y = o->vy;
      NuVecRotateY((nuvec_s *)&o->vx, &v, o->angle);
      return 0;
    }
    o->vx = (o->f958 - o->x) * 6.0;
    o->vz = (o->f960 - o->z) * 6.0;
    return 0;
  }
  if (m == 8) {
    FUN_00606d60((CamPosView *)o, out);
    o->vx = (out[0] - o->x) * 20.0;
    o->vy = (out[1] - o->y) * 20.0;
    o->vz = (out[2] - o->z) * 20.0;
    return 1;
  }
  if (m == 2) {
    if (AnimSpeedXZ(o->model, o->anim, &v.x, &v.z) == 0) {
      v.x = 0.0f;
      v.z = *(f32 *)(*(char **)((char *)o->f54 + 0x24) + 0xb0);
    }
    NuVecRotateY(&v, &v, o->angle);
    o->vx = v.x;
    o->vz = v.z;
    return 0;
  }
  o->vx = 0.0f;
  o->vz = 0.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00608af0
void Unk_00608af0(void) {}
