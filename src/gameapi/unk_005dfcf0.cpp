// gameapi/unk_005dfcf0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x005dfcf0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005dfcf0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's Ledge file (Ledges_Load ..
// Ledges_RegisterGizmo 0x5e0750, then the Ledge_* move code); callbacks
// named by their RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct LEDGETYPE_s {
  char *name; // 0x00
  u8 pad4[0xa - 0x4];
  char code;                // 0x0a
  u8 straight;              // 0x0b
  nuvec_s v0c;              // 0x0c
  nuvec_s v18;              // 0x18
  u16 exit_angle;           // 0x24
  u16 arc_mid_angle;        // 0x26
  nuhspecial_s special;     // 0x28
  nuhspecial_s hot_special; // 0x34
} LEDGETYPE;

typedef struct LEDGE_s {
  char name[8];           // 0x00
  nuvec_s position;       // 0x08
  nuvec_s min;            // 0x14
  nuvec_s max;            // 0x20
  nuhspecial_s special;   // 0x2c, the ledge rides on this special
  nuvec_s local_position; // 0x38
  u16 angle;              // 0x44
  char code;              // 0x46
  u8 active : 1;          // 0x47
  u8 visible : 1;         // 0x47 bit 1
  u8 type;                // 0x48
  union {
    struct {
      u8 hot : 1;   // 0x49
      u8 b49_1 : 1; // 0x49 bit 1
      u8 b49_2 : 1; // 0x49 bit 2
    };
    u8 b49; // 0x49
  };
  i16 s4a;         // 0x4a
  i16 s4c;         // 0x4c
  u16 local_angle; // 0x4e
  u16 turn;        // 0x50
  u8 pad52[0x54 - 0x52];
} LEDGE;

typedef struct LEDGEPROGRESS_s {
  u32 active[8];  // 0x00
  u32 visible[8]; // 0x20
} LEDGEPROGRESS;

// GLOBAL: LEGOBATMAN 0x00961398
extern LEDGETYPE LedgeTypes[8];
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *g_unk00ab3960[8];

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
i32 RotDiff(u16 current, u16 target);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk_GameObject1144 {
  u8 pad0[0x14];
  u8 flags14; // 0x14
};

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// GLOBAL: LEGOBATMAN 0x00a958c8
extern nugscn_s *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

// GLOBAL: LEGOBATMAN 0x00961598
static char *Ledge_OutputNames[2] = {"CanUse", "Occupied"};

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" u8 EdFileReadUnsignedChar(void);
i32 GizmoFileReadName(char *name);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

// FUNCTION: LEGOBATMAN 0x005dfd10
i32 Ledges_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char name[0x40];
  if (world->ledge_count == 0) {
    i32 version = EdFileReadInt();
    world->ledge_count = EdFileReadInt();
    for (i32 i = 0; i < world->ledge_count; i++) {
      memset(&world->ledges[i], 0, sizeof(LEDGE));
      EdFileRead(world->ledges[i].name, 8);
      EdFileReadNuVec(&world->ledges[i].position);
      world->ledges[i].angle = EdFileReadShort();
      world->ledges[i].code = EdFileReadChar();
      if (version >= 2) {
        world->ledges[i].s4a = EdFileReadShort();
        world->ledges[i].s4c = EdFileReadShort();
      } else {
        world->ledges[i].s4a = -1;
        world->ledges[i].s4c = -1;
      }
      if (version >= 3)
        world->ledges[i].b49 = EdFileReadUnsignedChar();
      else
        world->ledges[i].b49 = 0;
      if (version >= 4 && GizmoFileReadName(name)) {
        NuSpecialFind(world->scn140, &world->ledges[i].special, name, 1);
        EdFileReadNuVec(&world->ledges[i].local_position);
        world->ledges[i].local_angle = EdFileReadShort();
      }
      if (version < 5) {
        world->ledges[i].b49_1 = 1;
        world->ledges[i].b49_2 = 1;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005dfec0
void *Ledges_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->ledges = NULL;
  world->ledge_count = 0;
  if (world->current_level->max_ledges > 0) {
    world->ledges = (LEDGE *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                             world->current_level->max_ledges *
                                                 sizeof(LEDGE));
  }
  return world->ledges;
}

// FUNCTION: LEGOBATMAN 0x005dff10
static void Ledge_Reset(LEDGE *ledge) {
  nuvec_s v;
  i32 i;
  for (i = 0; i < 8; i++) {
    if (ledge->code == LedgeTypes[i].code) {
      ledge->type = i;
      break;
    }
  }
  if (i == 8) {
    ledge->type = 2;
    ledge->code = LedgeTypes[2].code;
  }
  ledge->min.x = ledge->min.y = ledge->min.z = 999.0f;
  ledge->max.x = ledge->max.y = ledge->max.z = -999.0f;
  for (i = 0; i < 2; i++) {
    NuVecRotateY(&v,
                 i == 0 ? &LedgeTypes[ledge->type].v0c
                        : &LedgeTypes[ledge->type].v18,
                 ledge->angle);
    if (v.x < ledge->min.x)
      ledge->min.x = v.x;
    if (v.x > ledge->max.x)
      ledge->max.x = v.x;
    if (v.y < ledge->min.y)
      ledge->min.y = v.y;
    if (v.y > ledge->max.y)
      ledge->max.y = v.y;
    if (v.z < ledge->min.z)
      ledge->min.z = v.z;
    if (v.z > ledge->max.z)
      ledge->max.z = v.z;
  }
  ledge->min.x -= 0.05f;
  ledge->min.y -= 0.05f;
  ledge->min.z -= 0.05f;
  ledge->max.x += 0.05f;
  ledge->max.y += 0.05f;
  ledge->max.z += 0.05f;
  NuVecAdd(&ledge->min, &ledge->min, &ledge->position);
  NuVecAdd(&ledge->max, &ledge->max, &ledge->position);
  ledge->active = 1;
  ledge->visible = 1;
  ledge->turn = 0;
}

// FUNCTION: LEGOBATMAN 0x005e0080
void Ledge_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((LEDGE *)gizmo->object)->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x005e00a0
void Ledge_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((LEDGE *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x005e00c0
void Ledges_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
  char name[64];
  if (world == NULL)
    return;
  for (i32 i = 0; i < 8; i++) {
    LEDGETYPE *type = &LedgeTypes[i];
    memset(&type->special, 0, sizeof(nuhspecial_s));
    if ((world->scn140 == NULL ||
         !NuSpecialFind(world->scn140, &type->special, type->name, 1)) &&
        (area_scene == NULL ||
         !NuSpecialFind(area_scene, &type->special, type->name, 1)) &&
        things_scene != NULL)
      NuSpecialFind(things_scene, &type->special, type->name, 1);
    NuMemCpy(&type->hot_special, &type->special, sizeof(nuhspecial_s));
    NuStrCpy(name, type->name);
    NuStrCat(name, "_hot");
    if ((world->scn140 == NULL ||
         !NuSpecialFind(world->scn140, &type->hot_special, name, 1)) &&
        (area_scene == NULL ||
         !NuSpecialFind(area_scene, &type->hot_special, name, 1)) &&
        things_scene != NULL)
      NuSpecialFind(things_scene, &type->hot_special, name, 1);
  }
  LEDGE *ledge = world->ledges;
  if (ledge != NULL) {
    for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
      Ledge_Reset(ledge);
      if (progress != NULL && i < 256) {
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        ledge->visible = (progress->visible[word] & bit) != 0;
        ledge->active = (progress->active[word] & bit) != 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e0260
LEDGE *Ledge_FindNearest(WORLDINFO_s *world, nuvec_s *pos, GameObject_s *obj,
                         f32 *dist) {
  LEDGE *nearest = NULL;
  f32 best;
  LEDGE *ledge = world->ledges;
  best = 1000000000.0f;
  for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
    f32 d;
    if (obj != NULL) {
      if (!ledge->visible || !ledge->active)
        continue;
      if (ledge->hot && (obj->p1144 == NULL || !(obj->p1144->flags14 & 1)))
        continue;
      d = NuVecDistSqr(pos, &ledge->position, NULL);
    } else {
      d = NuVecDistSqr(pos, &ledge->position, NULL);
    }
    if (d < best) {
      best = d;
      nearest = ledge;
    }
  }
  if (dist != NULL)
    *dist = best;
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x005e0320
void Ledges_Update(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  numtx_s mtx;
  nuvec_s dir;
  if (world->ledges == NULL)
    return;
  LEDGE *ledge = world->ledges;
  for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
    if (NuSpecialExistsFn(&ledge->special)) {
      u16 old_angle = ledge->angle;
      u8 visible = ledge->visible;
      u8 active = ledge->active;
      NuMtxSetRotationY(&mtx, ledge->local_angle);
      NuMtxTranslate(&mtx, &ledge->local_position);
      NuMtxMul(&mtx, &mtx, NuSpecialGetDrawMtx(&ledge->special));
      ledge->position = *(nuvec_s *)&mtx.m30;
      NuVecMtxRotate(&dir, &v001, &mtx);
      ledge->angle = NuAtan2D(dir.x, dir.z);
      Ledge_Reset(ledge);
      ledge->visible = visible;
      ledge->active = active;
      ledge->turn = RotDiff(old_angle, ledge->angle);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e0450
void Ledges_Draw(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  numtx_s mtx;
  LEDGE *ledge = world->ledges;
  if (ledge == NULL)
    return;
  for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
    if (ledge->visible) {
      nuhspecial_s *special;
      if (ledge->hot)
        special = &LedgeTypes[ledge->type].hot_special;
      else
        special = &LedgeTypes[ledge->type].special;
      if (NuSpecialExistsFn(special)) {
        NuMtxSetRotationY(&mtx, ledge->angle);
        NuMtxTranslate(&mtx, &ledge->position);
        if (ledge->hot)
          NuSpecialDrawAt(special, &mtx);
        else
          NuSpecialDrawAt(special, &mtx);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e0500
i32 Ledges_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_ledges;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e0520
void Ledges_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                      void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->ledge_count; i++) {
    if (NuStrLen(world->ledges[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->ledges[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005e0590
char *Ledge_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((LEDGE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005e05a0
i32 Ledge_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x005e05b0
char *Ledge_GetOutputName(GIZMO *gizmo, i32 output) {
  if ((u32)output <= 1)
    return Ledge_OutputNames[output];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005e05d0
i32 Ledge_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  LEDGE *ledge = (LEDGE *)gizmo->object;
  switch (output) {
  case 0:
    if (ledge->visible && ledge->active)
      return 1;
    break;
  case 1:
    if (ledge->visible && ledge->active && g_unk0096048c != -1) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = g_unk00ab3960[i];
        if (obj != NULL && obj->b9db == g_unk0096048c &&
            (LEDGE *)obj->techno == ledge)
          return 1;
      }
    }
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e0640
void *Ledges_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(LEDGEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005e0660
void Ledges_ClearProgress(void *world, void *progress_ptr) {
  LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
  }
}

// FUNCTION: LEGOBATMAN 0x005e06a0
void Ledges_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Ledges_ClearProgress(NULL, progress);
  if (world != NULL && world->ledges != NULL) {
    LEDGE *ledge = world->ledges;
    for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
      if (i >= 256)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!ledge->visible)
        progress->visible[word] &= ~bit;
      if (!ledge->active)
        progress->active[word] &= ~bit;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00961394
i32 ledge_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x005e0750
ADDGIZMOTYPE *Ledges_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00961650
  static char *name = "Ledge";
  // GLOBAL: LEGOBATMAN 0x00ac7470
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(LEDGEPROGRESS);
  addtype.fns.get_max_gizmos_fn = Ledges_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Ledges_AddGizmos;
  addtype.fns.early_update_fn = Ledges_Update;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = Ledges_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Ledge_GetGizmoName;
  addtype.fns.get_output_fn = Ledge_GetOutput;
  addtype.fns.get_output_name_fn = Ledge_GetOutputName;
  addtype.fns.get_num_outputs_fn = Ledge_GetNumOutputs;
  addtype.fns.activate_fn = Ledge_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = Ledge_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Ledges_AllocateProgressData;
  addtype.fns.clear_progress_fn = Ledges_ClearProgress;
  addtype.fns.store_progress_fn = Ledges_StoreProgress;
  addtype.fns.reset_fn = Ledges_Reset;
  addtype.fns.reserve_buffer_space_fn = Ledges_ReserveBufferSpace;
  addtype.fns.load_fn = Ledges_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  ledge_gizmotype_id = type_id;
  return &addtype;
}

struct Unk5e1ed0 {
  char pad0[0x17c];
  f32 f17c;
  char pad1[0x8];
  f32 f188;
  char pad2[0x7cc];
  f32 f958;
  f32 f95c;
  f32 f960;
};

struct Unk5e1e80 {
  char pad0[0x190];
  f32 f190, f194, f198;
  char pad1[0x958 - 0x19c];
  f32 f958, f95c, f960;
  char pad2[0x1440 - 0x964];
  f32 o1440, o1444, o1448;
};

struct Unk5e0970Obj {
  char pad0[0x5c];
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x1dc - 0x68];
  f32 f1dc;
};
struct Unk5e0970Cam {
  char pad0[0x1fc];
  i32 angle;
};
extern Unk5e0970Cam *GameCam;
extern f32 g_unk009615a0;

#include <math.h>

struct Unk5e0870Cam {
  char pad0[8];
  nuvec_s pos;
  char pad14[0x44 - 0x14];
  u16 angle;
};
struct Unk5e0870Obj {
  char pad0[0x5a];
  u16 angle;
  char pad5c[0x1dc - 0x5c];
  f32 f1dc;
  char pad1e0[0x94c - 0x1e0];
  nuvec_s p94c;
  nuvec_s p958;
  nuvec_s p964;
  nuvec_s p970;
  char pad97c[0x9bc - 0x97c];
  Unk5e0870Cam *cam;
};
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x005e0870
void Ledge_SetPlayerAttach(Unk5e0870Obj *o, nuvec_s *pos, u16 angle) {
  o->angle = angle;
  o->p94c = *pos;
  nuvec_s d;
  d.x = -NuSinApprox(angle) * o->f1dc;
  d.z = -NuCosApprox(angle) * o->f1dc;
  o->p958.x = d.x + o->p94c.x;
  o->p958.y = o->p94c.y;
  o->p958.z = o->p94c.z + d.z;
  o->p964.x = o->p958.x - o->cam->pos.x;
  o->p964.y = 0.0f;
  o->p964.z = o->p958.z - o->cam->pos.z;
  NuVecRotateY(&o->p964, &o->p964, -o->cam->angle);
  NuVecSub(&o->p970, &o->p94c, &o->cam->pos);
  NuVecRotateY(&o->p970, &o->p970, -o->cam->angle);
}

// FUNCTION: LEGOBATMAN 0x005e0970
static i32 Ledge_LateralMiss(nuvec_s *pos, Unk5e0970Obj *obj) {
  nuvec_s v;
  v.x = pos->x - obj->f5c;
  v.z = pos->z - obj->f64;
  NuVecRotateY(&v, &v, -GameCam->angle);
  f32 a = v.x;
  u32 bits = *(u32 *)&a;
  bits &= 0x7fffffff;
  a = *(f32 *)&bits;
  if (a > obj->f1dc * g_unk009615a0)
    return 1;
  return 0;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x00ac7468
extern i32 g_unk00ac7468;
struct Unk5e09e0Obj {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x1144 - 0x200];
  Unk_GameObject1144 *p1144;
  char pad1148[0x141c - 0x1148];
  LEDGE *p141c;
  u8 b1420;
};
struct Unk5e09e0World {
  char pad0[0x5214];
  LEDGE *ledges;
  i32 count;
};

/* Takes these absolute values through the float's bit pattern. */
static f32 LedgeFabs(f32 value) {
  f32 result;
  *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
  return result;
}

// FUNCTION: LEGOBATMAN 0x005e09e0
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out,
                      i32 *d, i32 *e, i32 f) {
  Unk5e09e0Obj *obj = (Unk5e09e0Obj *)a;
  Unk5e09e0World *world = (Unk5e09e0World *)b;
  nuvec_s *position = (nuvec_s *)pos;
  nuvec_s *bounds_min = (nuvec_s *)dir;
  nuvec_s *bounds_max = (nuvec_s *)c;
  u16 *angle = (u16 *)out;
  i32 *can_right = (i32 *)d;
  i32 *can_left = (i32 *)e;
  LEDGE *forced = (LEDGE *)f;
  LEDGE *ledge = world->ledges;
  LEDGE *nearest_segment;
  LEDGE *nearest_endpoint;
  f32 segment_distance;
  f32 endpoint_distance;
  f32 distance;
  nuvec_s segment_position;
  nuvec_s endpoint_position;
  nuvec_s attach;
  nuvec_s point;
  u16 segment_angle;
  u16 endpoint_angle;
  u16 local_angle;
  i32 check_start;
  i32 check_end;
  i32 snapped;
  i32 check_camera;
  LEDGETYPE *type;

  check_camera = g_unk00ac7468;
  g_unk00ac7468 = 0;
  if (ledge != NULL) {
    endpoint_distance = segment_distance = 100000.0f;
    nearest_segment = NULL;
    nearest_endpoint = NULL;
    segment_angle = 0;
    endpoint_angle = 0;
    if (can_right) {
      *can_right = 0;
    }
    if (can_left) {
      *can_left = 0;
    }
    for (i32 i = 0; i < world->count; i++, ledge++) {
      nuvec_s local;
      if (forced) {
        if (i != 0) {
          break;
        }
        ledge = forced;
      } else if (obj) {
        i32 is_player = (obj->f1fc >> 7) & 1;
        if (!is_player && obj->b1420 == 6 && obj->p141c) {
          if (i != 0) {
            break;
          }
          ledge = obj->p141c;
        }
        if (!ledge->visible || !ledge->active) {
          continue;
        }
        if ((ledge->b49 & 0x10) && is_player) {
          continue;
        }
        if ((ledge->b49 & 1) && (!obj->p1144 || !(obj->p1144->flags14 & 1))) {
          continue;
        }
      }
      if (bounds_min && bounds_max) {
        if (bounds_min->x > ledge->max.x || bounds_max->x < ledge->min.x ||
            bounds_min->z > ledge->max.z || bounds_max->z < ledge->min.z ||
            bounds_min->y > ledge->max.y || bounds_max->y < ledge->min.y) {
          continue;
        }
      }
      type = &LedgeTypes[ledge->type];
      local.x = position->x - ledge->position.x;
      local.y = 0.0f;
      local.z = position->z - ledge->position.z;
      NuVecRotateY(&local, &local, -ledge->angle);
      check_start = 0;
      check_end = 0;
      if (type->straight != 0) {
        nuvec_s start = local;
        snapped = 0;
        if (obj && (obj->f1fc & 0x80)) {
          if (ledge->s4a == -1 && ledge->s4c == -1 &&
              type->v18.x - type->v0c.x <= (f64)0.2f) {
            if (ledge->b49 & 6) {
              snapped = 1;
              local.x = (type->v18.x + type->v0c.x) * 0.5;
              if (can_right) {
                *can_right = 1;
              }
              if (can_left) {
                *can_left = 1;
              }
            }
          } else {
            if (can_right && (ledge->b49 & 4) && ledge->s4c == -1 &&
                local.x + (f64)0.11f > type->v18.x) {
              *can_right = 1;
            }
            if (can_left && (ledge->b49 & 2) && ledge->s4a == -1 &&
                local.x - (f64)0.11f < type->v0c.x) {
              *can_left = 1;
            }
            if ((ledge->b49 & 4) && ledge->s4c == -1 &&
                local.x + (f64)0.1f > type->v18.x) {
              snapped = 1;
              local.x = type->v18.x - (f64)0.1f;
              if (local.x < type->v0c.x + (f64)0.1f) {
                local.x = type->v0c.x + (f64)0.1f;
              }
            } else if ((ledge->b49 & 2) && ledge->s4a == -1 &&
                       local.x - (f64)0.1f < type->v0c.x) {
              snapped = 1;
              local.x = type->v0c.x + (f64)0.1f;
              if (local.x > type->v18.x - (f64)0.1f) {
                local.x = type->v18.x - (f64)0.1f;
              }
            }
          }
        }
        if (local.x >= type->v0c.x && local.x <= type->v18.x) {
          distance = NuVecMag(&start);
          if (distance < segment_distance) {
            local.z = 0.0f;
            NuVecRotateY(&local, &local, ledge->angle);
            NuVecAdd(&attach, &local, &ledge->position);
            if (!check_camera ||
                !Ledge_LateralMiss(&attach, (Unk5e0970Obj *)obj)) {
              segment_distance = distance;
              segment_position = attach;
              nearest_segment = ledge;
              segment_angle = ledge->angle;
            }
          }
          continue;
        }
        if (snapped) {
          continue;
        }
        if (local.x < type->v0c.x) {
          check_start = 1;
        } else {
          check_end = 1;
        }
      } else {
        if (obj && (obj->f1fc & 0x80)) {
          if ((ledge->s4a == -1 && ledge->s4c != -1) ||
              (ledge->s4a != -1 && ledge->s4c == -1)) {
            continue;
          }
        }
        local_angle = NuAtan2D(local.x - type->v0c.x, local.z - type->v18.z);
        if ((u32)(RotDiff(type->arc_mid_angle, local_angle) + 0x2000) <=
            0x4000) {
          point.x =
              LedgeFabs(type->v0c.x) * NuSinApprox(local_angle) + type->v0c.x;
          point.y = 0.0f;
          point.z = LedgeFabs(type->v0c.x) * NuSinApprox(local_angle + 0x4000) +
                    type->v18.z;
          distance = NuVecDist(&local, &point, NULL);
          if (distance < segment_distance) {
            NuVecRotateY(&local, &point, ledge->angle);
            NuVecAdd(&attach, &local, &ledge->position);
            if (!check_camera ||
                !Ledge_LateralMiss(&attach, (Unk5e0970Obj *)obj)) {
              segment_distance = distance;
              segment_position = attach;
              nearest_segment = ledge;
              segment_angle = ledge->angle + local_angle;
              if (type->exit_angle > 0x8000) {
                segment_angle += 0x8000;
              }
            }
          }
          continue;
        }
        check_start = 1;
        check_end = 1;
      }
      if (check_start != 0) {
        distance = NuVecDistSqr(&local, &type->v0c, NULL);
        if (distance < endpoint_distance) {
          NuVecRotateY(&local, &type->v0c, ledge->angle);
          NuVecAdd(&attach, &local, &ledge->position);
          if (check_camera && Ledge_LateralMiss(&attach, (Unk5e0970Obj *)obj)) {
            continue;
          }
          endpoint_distance = distance;
          endpoint_position = attach;
          nearest_endpoint = ledge;
          endpoint_angle = ledge->angle;
        }
      }
      if (check_end != 0) {
        distance = NuVecDistSqr(&local, &type->v18, NULL);
        if (distance < endpoint_distance) {
          NuVecRotateY(&local, &type->v18, ledge->angle);
          NuVecAdd(&attach, &local, &ledge->position);
          if (check_camera && Ledge_LateralMiss(&attach, (Unk5e0970Obj *)obj)) {
            continue;
          }
          endpoint_distance = distance;
          endpoint_position = attach;
          nearest_endpoint = ledge;
          endpoint_angle = ledge->angle;
          if (type->straight == 0) {
            endpoint_angle += type->exit_angle;
          }
        }
      }
    }
    if (nearest_segment != NULL) {
      *position = segment_position;
      *angle = segment_angle;
      return (i32)nearest_segment;
    }
    if (nearest_endpoint != NULL) {
      *position = endpoint_position;
      *angle = endpoint_angle;
      return (i32)nearest_endpoint;
    }
  }
  return 0;
}
struct Unk5e1230Model {
  char pad0[0xc];
  i32 *anims;
};
struct Unk5e1230Pad {
  i32 *pad;
};
struct Unk5e1230Obj {
  char pad0[8];
  f32 f8;
  char padc[0x50 - 0xc];
  Unk5e1230Model *model;
  char pad54[0x58 - 0x54];
  u16 f58;
  u16 f5a;
  char pad5c[0x68 - 0x5c];
  u32 f68, f6c, f70;
  char pad74[0x988 - 0x74];
  f32 f988;
  char pad98c[0x9bc - 0x98c];
  u32 f9bc;
  char pad9c0[0x9d0 - 0x9c0];
  i16 s9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 b9db;
  char pad9dc[0x9e4 - 0x9dc];
  u32 f9e4;
  char pad9e8[0x112c - 0x9e8];
  Unk5e1230Pad *pad112c;
  char pad1130[0x15b0 - 0x1130];
  i16 s15b0;
  char pad15b2[2];
};

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
f32 AnimListFrame(void *model, i32 anim, i32 frame);
void ResetAnimPacket(void *packet, i32 animation);
void NewBuzzFrames(i32 *pad, i32 frames, i32 unused);
void PlayGruntSfx(void *obj);

// GLOBAL: LEGOBATMAN 0x009618f4
extern i16 g_unk009618f4;
// GLOBAL: LEGOBATMAN 0x009618f8
extern i16 g_unk009618f8;
// GLOBAL: LEGOBATMAN 0x009618fc
extern i16 g_unk009618fc;
// GLOBAL: LEGOBATMAN 0x009619c4
extern i16 g_unk009619c4;
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern u32 g_unkab056c[3];

// FUNCTION: LEGOBATMAN 0x005e1230
i32 Ledge_AttachTo(Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle) {
  i32 has8 = g_unk009618f8 != -1 && obj->model->anims[g_unk009618f8] != 0;
  obj->f9bc = a;
  if (g_unk009618f4 == -1 || obj->model->anims[g_unk009618f4] == 0) {
    if (has8)
      goto use8;
  } else {
    if (g_unk0096049c != -1 && (i8)obj->b9db == g_unk0096049c &&
        g_unk009619c4 != -1 && obj->s9d0 == g_unk009619c4) {
      obj->s9d0 = g_unk009618f4;
      obj->f988 = AnimDuration(obj->s15b0, obj->s9d0, 0.0f, 0.0f, 1);
      ResetAnimPacket(&obj->f8, -1);
      obj->f9e4 |= 0x200;
      goto done;
    }
    if (has8)
      goto use8;
    f32 frame = AnimListFrame(obj->model, g_unk009618f4, 0);
    if (frame >= 1.0f) {
      f32 dur = AnimDuration(obj->s15b0, g_unk009618f4, frame, 0.0f, 1);
      if (dur > 0.0f) {
        obj->s9d0 = g_unk009618f4;
        ResetAnimPacket(&obj->f8, obj->s9d0);
        obj->f9e4 |= 0x200;
        obj->f988 = dur;
        obj->f8 = frame;
        goto done;
      }
    }
  }
  obj->s9d0 = g_unk009618fc;
  obj->f9e4 &= 0xfffffdff;
  ResetAnimPacket(&obj->f8, -1);
  goto done;
use8:
  obj->s9d0 = g_unk009618f8;
  obj->f988 = AnimDuration(obj->s15b0, obj->s9d0, 0.0f, 0.0f, 1);
  obj->f9e4 |= 0x200;
  ResetAnimPacket(&obj->f8, -1);
done:
  obj->b9db = (u8)g_unk0096048c;
  obj->f68 = g_unkab056c[0];
  obj->f6c = g_unkab056c[1];
  obj->f70 = g_unkab056c[2];
  Ledge_SetPlayerAttach((Unk5e0870Obj *)obj, pos, (u16)(angle + 0x8000));
  *(u16 *)((char *)obj + 0x246) = obj->f5a;
  obj->f58 = obj->f5a;
  NewBuzzFrames(obj->pad112c->pad, 2, 0);
  PlayGruntSfx(obj);
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00961900
extern i16 g_unk00961900;
// GLOBAL: LEGOBATMAN 0x00961904
extern i16 g_unk00961904;
// GLOBAL: LEGOBATMAN 0x009615a4
extern i32 g_unk009615a4;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;
// GLOBAL: LEGOBATMAN 0x00960478
extern i32 g_unk00960478;
// GLOBAL: LEGOBATMAN 0x00aca1f0
extern u32 g_unk00aca1f0;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
void GameObjectSetCanUse(void *obj, void *user, u8 a, u8 b, f32 time);
void FUN_005cf760(void *obj, i32 a, i32 b);
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);
i32 AnimPlaying(void *packet, i32 animation, i32 target, i32 source);
f32 AnimSpeedZ(void *model, i32 anim);
u16 GamePad_InputAngle(void *obj, void *pad);
f32 PushingTowardsAngle(u16 a, u16 b);
extern "C" f32 NuFsqrt(f32 f);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
void GameCam_Blend(Unk5e0970Cam *camera, f32 duration, f32 curve, i32 mode);
void FUN_00402685(i32 a, void *obj, i32 b, i32 c, i32 d, i32 e);

struct Unk5e1490Type {
  char pad0[0xb8];
  f32 gravity; // 0xb8
  char padbc[0x13c - 0xbc];
  u32 flags13c; // 0x13c
  char pad140[0x14c - 0x140];
  u32 flags14c; // 0x14c
};
struct Unk5e1490Data {
  char pad0[0x24];
  Unk5e1490Type *type; // 0x24
};
struct Unk5e1490Pad {
  char pad0[8];
  u32 pressed; // 0x08
  char padc[0x28 - 0xc];
  f32 magnitude; // 0x28
};
struct Unk5e1490Obj {
  char pad0[8];
  f32 anim_packet[(0x50 - 0x8) / 4]; // 0x08
  Unk5e1230Model *model;             // 0x50
  Unk5e1490Data *data;               // 0x54
  char pad58[0x5a - 0x58];
  u16 angle;        // 0x5a
  nuvec_s position; // 0x5c
  nuvec_s velocity; // 0x68
  char pad74[0xa8 - 0x74];
  f32 scale; // 0xa8
  char padac[0x17c - 0xac];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x190 - 0x18c];
  nuvec_s p190;
  char pad19c[0x1dc - 0x19c];
  f32 radius; // 0x1dc
  f32 height; // 0x1e0
  char pad1e4[0x1fc - 0x1e4];
  u32 b1fc_0 : 7;
  u32 is_player : 1; // 0x1fc bit 7
  u32 b1fc_8 : 24;
  char pad200[0x246 - 0x200];
  u16 facing; // 0x246
  char pad248[0x24a - 0x248];
  i16 platform; // 0x24a
  char pad24c;
  i8 ground; // 0x24d
  char pad24e[0x94c - 0x24e];
  nuvec_s attach; // 0x94c
  nuvec_s body;   // 0x958
  nuvec_s body_offset;
  nuvec_s attach_offset;
  char pad97c[0x988 - 0x97c];
  f32 grab_time; // 0x988
  f32 f98c;
  char pad990[0x9a4 - 0x990];
  f32 jump_y; // 0x9a4
  char pad9a8[0x9bc - 0x9a8];
  LEDGE *ledge; // 0x9bc
  char pad9c0[0x9d0 - 0x9c0];
  i16 anim; // 0x9d0
  char pad9d2[0x9db - 0x9d2];
  i8 context; // 0x9db
  char pad9dc[0x9e4 - 0x9dc];
  u32 b9e4_0 : 9;
  u32 grabbing : 1; // 0x9e4 bit 9
  u32 b9e4_10 : 13;
  u32 end_right : 1; // 0x9e4 bit 23
  u32 end_left : 1;  // 0x9e4 bit 24
  u32 b9e4_25 : 7;
  char pad9e8[0x112c - 0x9e8];
  Unk5e1490Pad *pad; // 0x112c
  char pad1130[0x1144 - 0x1130];
  Unk_GameObject1144 *p1144;
  char pad1148[0x1310 - 0x1148];
  u32 flags1310; // 0x1310
  char pad1314[0x141c - 0x1314];
  LEDGE *ai_ledge; // 0x141c
  u8 ai_state;     // 0x1420
  char pad1421[0x1528 - 0x1421];
  f32 f1528;
  char pad152c[0x15c0 - 0x152c];
  u8 b15c0;
};

static void Ledge_Drop(Unk5e1490Obj *obj) {
  obj->context = -1;
  obj->flags1310 |= 0x400000;
  obj->velocity.x = 0.0f;
  obj->velocity.y = 0.0f;
  obj->velocity.z = 0.0f;
}

static i32 Ledge_Usable(Unk5e1490Obj *obj, LEDGE *ledge) {
  return !(ledge->b49 & 1) || (obj->p1144 && (obj->p1144->flags14 & 1));
}

// FUNCTION: LEGOBATMAN 0x005e1490
void FUN_005e1490(void *world, Unk5e1490Obj *obj) {
  nuvec_s minimum;
  nuvec_s maximum;
  nuvec_s position;
  u16 angle;
  i32 is_player;
  i32 ground;
  f32 radius;
  LEDGE *ledge;
  nuvec_s ray;
  i32 can_right;
  i32 can_left;

  if (g_unk0096048c == -1) {
    return;
  }
  if ((obj->data->type->flags13c & 0x80000000) ||
      (obj->data->type->flags14c & 0x200000)) {
    if (g_unk009618fc == -1 || obj->model->anims[g_unk009618fc] == 0) {
      return;
    }
  }
  if (obj->context == g_unk0096048c && !obj->is_player && obj->ai_state != 6) {
    obj->context = -1;
  }
  is_player = obj->is_player;
  ground = is_player ? obj->ground : 0;
  if (obj->context == g_unk0096048c) {
    if (is_player) {
      GameObjectSetCanUse(obj, 0, 6, 0, 1.0f);
    }
    ledge = obj->ledge;
    f32 magnitude = obj->pad->magnitude;
    i32 held = 0;
    if (ledge->active && ledge->visible) {
      if (g_unk0095f728 & obj->pad->pressed) {
        FUN_005cf760(obj, 0, -1);
        obj->flags1310 |= 0x8000;
        obj->velocity.x = 0.0f;
        obj->velocity.z = 0.0f;
        f32 height = obj->attach.y + (f64)0.2f - obj->jump_y;
        if (height > 0.0f) {
          obj->velocity.y = NuFsqrt(obj->data->type->gravity * -2.0 * height);
        }
        return;
      }
      if (!(g_unk0095f730 & obj->pad->pressed)) {
        if (ground & 2) {
          obj->context = -1;
          return;
        }
        held = 1;
        if (obj->is_player && (ledge->b49 & 8) && obj->b15c0 != 0 &&
            NuSpecialExistsFn(&ledge->special)) {
          i32 platform =
              FindPlatInst(NuSpecialGetInstanceix(&obj->ledge->special));
          if (platform == -1 || obj->platform != platform) {
            held = 0;
          }
        }
        if (held) {
          if (obj->grabbing) {
            if (AnimPlaying(obj->anim_packet, obj->anim, 1, 0)) {
              obj->grab_time -= FRAMETIME;
              if (obj->grab_time <= 0.0f) {
                obj->grabbing = 0;
              } else {
                magnitude = 0.0f;
              }
            } else {
              magnitude = 0.0f;
            }
          }
          if (!(magnitude > 0.0f) && g_unk009615a4 == 0) {
            obj->anim = g_unk009618fc;
            return;
          }
        }
      }
    }
    if (!held) {
      Ledge_Drop(obj);
      return;
    }
    f32 push;
    f32 speed;
    if (magnitude > 0.0f && !obj->grabbing) {
      u16 input = GamePad_InputAngle(obj, obj->pad);
      angle = obj->angle + 0x4000;
      push = PushingTowardsAngle(input, angle);
    } else {
      if (obj->ledge) {
        obj->angle += obj->ledge->turn;
      }
      angle = obj->angle;
      push = 0.0f;
    }
    if (!obj->grabbing && push > NuSinApprox(0x6aaa)) {
      if (g_unk00961904 != -1 && obj->model->anims[g_unk00961904] != 0) {
        if (obj->end_left) {
          obj->anim = g_unk009618fc;
        } else {
          obj->anim = g_unk00961904;
        }
        speed = AnimSpeedZ(obj->model, obj->anim);
      } else {
        speed = 0.5f;
      }
    } else if (!obj->grabbing && push < -NuSinApprox(0x6aaa)) {
      if (g_unk00961900 != -1 && obj->model->anims[g_unk00961900] != 0) {
        if (obj->end_right) {
          obj->anim = g_unk009618fc;
        } else {
          obj->anim = g_unk00961900;
        }
        speed = -AnimSpeedZ(obj->model, obj->anim);
      } else {
        speed = -0.5f;
      }
    } else {
      if (!obj->grabbing) {
        obj->anim = g_unk009618fc;
      }
      speed = 0.0f;
    }
    if (speed == 0.0f && g_unk009615a4 == 0) {
      return;
    }
    nuvec_s offset;
    NuVecRotateY(&offset, &obj->body_offset, obj->ledge->angle);
    NuVecAdd(&obj->body, &offset, &obj->ledge->position);
    NuVecRotateY(&offset, &obj->attach_offset, obj->ledge->angle);
    NuVecAdd(&obj->attach, &offset, &obj->ledge->position);
    radius = obj->radius;
    minimum.x = obj->body.x;
    minimum.x -= radius;
    maximum.x = obj->body.x;
    maximum.x += radius;
    minimum.y = obj->body.y - (obj->f188 - obj->f17c) * 0.5;
    maximum.y = obj->body.y;
    minimum.z = obj->body.z;
    minimum.z -= radius;
    maximum.z = obj->body.z;
    maximum.z += radius;
    nuvec_s move = {NuSinApprox(angle) * (FRAMETIME * speed), 0.0f,
                    NuSinApprox(angle + 0x4000) * (FRAMETIME * speed)};
    NuVecAdd(&position, &obj->attach, &move);
    NuVecAdd(&minimum, &minimum, &move);
    NuVecAdd(&maximum, &maximum, &move);
    nuvec_s previous = obj->attach;
    {
      ledge = (LEDGE *)Ledge_AttachPoint(
          obj, world, (f32 *)&position, (f32 *)&minimum, (f32 *)&maximum,
          (i32 *)&angle, &can_right, &can_left, 0);
      if (ledge != NULL) {
        if (Ledge_Usable(obj, ledge)) {
          obj->ledge = ledge;
          Ledge_SetPlayerAttach((Unk5e0870Obj *)obj, &position, angle + 0x8000);
          obj->end_right = can_right != 0;
          obj->end_left = can_left != 0;
          if (speed != 0.0f) {
            f32 limit = LedgeFabs(speed) * FRAMETIME * 0.75;
            if (NuVecXZDist(&obj->attach, &previous, NULL) < limit) {
              if ((g_unk009618f4 == -1 || obj->anim != g_unk009618f4) &&
                  (g_unk009618f8 == -1 || obj->anim != g_unk009618f8)) {
                obj->anim = g_unk009618fc;
              }
            }
          }
        } else {
          Ledge_Drop(obj);
          FUN_00402685(0, obj, 1, 0, 0, 1);
        }
      } else {
        obj->anim = g_unk009618fc;
      }
    }
    return;
  }
  if (g_unk0096048c == -1 || g_unk009618fc == -1 || ground != 0) {
    return;
  }
  if (!(obj->velocity.y <= 0.0f) && is_player) {
    return;
  }
  if (obj->context != -1 &&
      (g_unk00960494 == -1 || obj->context != g_unk00960494) &&
      (g_unk0096049c == -1 || obj->context != g_unk0096049c ||
       !(obj->f98c >= (f64)0.1f)) &&
      (g_unk00960478 == -1 || obj->context != g_unk00960478)) {
    return;
  }
  if (!is_player && obj->ai_state != 6) {
    return;
  }
  radius = obj->radius * 3.0;
  minimum.x = obj->position.x - radius;
  maximum.x = obj->position.x + radius;
  maximum.y = obj->f1528 * obj->scale + obj->position.y;
  minimum.y = maximum.y - obj->height;
  minimum.z = obj->position.z - radius;
  maximum.z = obj->position.z + radius;
  position.x = (maximum.x + minimum.x) * 0.5;
  position.y = (maximum.y + minimum.y) * 0.5;
  position.z = (maximum.z + minimum.z) * 0.5;
  if (is_player) {
    g_unk00ac7468 = 1;
  }
  {
    ledge = (LEDGE *)Ledge_AttachPoint(obj, world, (f32 *)&position,
                                       (f32 *)&minimum, (f32 *)&maximum,
                                       (i32 *)&angle, &can_right, &can_left, 0);
    if (ledge != NULL) {
      if (obj->flags1310 & 0x400000) {
        return;
      }
      if (!obj->is_player && obj->ai_ledge == NULL) {
        if (abs(RotDiff(obj->facing + 0x8000, angle)) > 0x2000) {
          return;
        }
      }
      if ((ledge->b49 & 8) && obj->is_player) {
        NuVecSub(&ray, &position, &obj->p190);
        if (NewRayCastScaleYMask(&obj->p190, &ray, 0.0f, 1.0f, 0,
                                 g_unk009623b4 | g_unk00aca1f0 | 0x5f)) {
          return;
        }
      }
      Ledge_AttachTo((Unk5e1230Obj *)obj, (u32)ledge, &position, angle);
      obj->end_right = can_right != 0;
      obj->end_left = can_left != 0;
      GameCam_Blend(GameCam, 0.4f, 0.0f, 1);
    } else {
      obj->flags1310 &= 0xffbfffff;
    }
  }
}
#undef OB

// FUNCTION: LEGOBATMAN 0x005e1e80
i32 Unk5e1e80_Calc(Unk5e1e80 *p) {
  p->o1440 = (f32)((p->f958 - p->f190) * 20.0);
  p->o1444 = (f32)((p->f95c - p->f194) * 20.0);
  p->o1448 = (f32)((p->f960 - p->f198) * 20.0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e1ed0
void FUN_005e1ed0(Unk5e1ed0 *p, f32 *out) {
  out[0] = p->f958;
  out[1] = p->f95c - (p->f188 - p->f17c);
  out[2] = p->f960;
}

struct Unk5e1f10Node {
  u32 f0;
  f32 f4, f8, fc;
  u32 f10;
  u32 f14;
  f32 f18;
  u32 f1c;
  f32 f20;
  u8 pad24[0x5c - 0x24];
};
struct Unk5e1f10Tbl {
  u8 pad0[0x7c];
  Unk5e1f10Node *nodes;
};
struct Unk5e1f10Mid {
  u8 pad0[8];
  Unk5e1f10Tbl *tbl;
};
struct Unk5e1f10Ai {
  u8 pad0[0x21c];
  Unk5e1f10Mid *mid;
};
struct Unk5e1f10World {
  u8 pad0[0x2bf8];
  Unk5e1f10Ai *ai;
  u8 pad2bfc[0x4784 - 0x2bfc];
  struct Unk5e2220Table *tbl4784;
};
struct Unk5e1f10Link {
  u8 pad0[0x10];
  u8 a10;
  u8 a11;
  u16 angle12;
};
struct Unk5e2220Entry {
  i32 id;
  i32 f4;
  i32 f8;
  u8 b0c;
  u8 b0d;
  u8 b0e;
  u8 pad0f;
};
struct Unk5e2220Table;
struct Unk5e22c0;
typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8);
Unk5e2220Entry *FUN_005e2220(Unk5e2220Table *t, Unk5e22c0 *p, i32 id, u8 a,
                             u8 b, Unk5e2220Cb cb);
Unk5e2220Entry *FUN_005e2180(Unk5e2220Table *t, i32 id, u8 b, i32 c, u8 d);
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out,
                      i32 *d, i32 *e, i32 f);
// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x008515ec
extern const f32 g_unk008515ec;
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;
// GLOBAL: LEGOBATMAN 0x00961664
extern u8 g_unk00961664;

// FUNCTION: LEGOBATMAN 0x005e1f10
void FUN_005e1f10(Unk5e1f10World *world, Unk5e1f10Link *link, i32 id, i32 a,
                  i32 b, i32 mode) {
  f32 pos[3], dir[3], c[3];
  i32 angle;
  Unk5e1f10Node *nodes, *n1, *n0;
  Unk5e2220Entry *e;
  if (link != 0) {
    nodes = world->ai->mid->tbl->nodes;
    n0 = &nodes[link->a10];
    n1 = &nodes[link->a11];
    pos[0] = (n1->f4 + n0->f4) * g_unk00851018;
    pos[1] = (n1->f8 + n0->f8) * g_unk00851018;
    pos[2] = (n1->fc + n0->fc) * g_unk00851018;
    dir[0] = g_unk008515ec;
    dir[1] = (n1->f18 + n0->f18) * g_unk00851018;
    dir[2] = g_unk008515ec;
    c[0] = g_unk00851344;
    c[1] = (n1->f20 + n0->f20) * g_unk00851018;
    c[2] = g_unk00851344;
    if (mode < 0 || mode > 1) {
      mode = 0;
      i32 hit;
      if (a != 0)
        hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, a);
      else if (b != 0)
        hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, b);
      else
        hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, 0);
      if (hit != 0 && RotDiff(link->angle12, (u16)angle) < 0)
        mode = 1;
    }
    e = FUN_005e2220(world->tbl4784, 0, (i32)link, id, g_unk00961664, 0);
    if (e != 0 || (e = FUN_005e2180(world->tbl4784, (i32)link, id, a,
                                    g_unk00961664)) != 0) {
      e->b0e = (u8)mode;
      e->f4 = a;
      e->f8 = b;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e20b0
void Unk_005e20b0(void) {}
