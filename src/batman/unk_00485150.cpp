// batman/unk_00485150.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <string.h>

// FUNCTION: LEGOBATMAN 0x00485150
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00485150(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's GizBombGen file (saga
// legoapi/gizmos/traps/gizbombgen.cpp, Gizbombgen_ReadAnimSetData ..
// GizBombGen_RegisterGizmo 0x485e90); callbacks named by their
// RegisterGizmo slot.

#include "../gameapi/gameobject_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"

typedef struct GIZBOMBGEN_s {
  char name[0x10];    // 0x00
  nuvec_s position;   // 0x10
  nuvec_s v1c;        // 0x1c, position at the last reset
  void *anim_set;     // 0x28
  i32 interval;       // 0x2c
  GameObject_s *bomb; // 0x30
  f32 f34;            // 0x34
  u8 pad38[0x3a - 0x38];
  u16 active : 1;  // 0x3a
  u16 visible : 1; // 0x3a bit 1
} GIZBOMBGEN;

typedef struct GIZBOMBGENSYS_s {
  GIZBOMBGEN *bomb_generators; // 0x00
  u16 count;                   // 0x04
  u16 capacity;                // 0x06
  void *anim_object_pool;      // 0x08
  i16 reset : 1;               // 0x0c
  i16 kill_bombs_on_reset : 1; // 0x0c bit 1
  void *progress;              // 0x10
} GIZBOMBGENSYS;

typedef struct GIZBOMBGENPROGRESS_s {
  u32 active_masks[3];  // 0x00
  u32 visible_masks[3]; // 0x0c
} GIZBOMBGENPROGRESS;

typedef struct GIZMOSYS_s GIZMOSYS;

// GLOBAL: LEGOBATMAN 0x009c5a60
extern i32 g_unk009c5a60; // saga: come_from_an_editor

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
struct GAMEANIMSET_s;
void GameAnimSet_SetVisibility(struct GAMEANIMSET_s *set, i32 visible);
i32 GameAnimSet_ResetUnk00604730(struct GAMEANIMSET_s *set);
i32 GameAnimSet_Play(struct GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);
void GameAnimSet_EvalAnim(struct GAMEANIMSET_s *set);

extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 type,
                                   u16 count);
void *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, void *pool,
                         struct GAMEANIMSYS_s *sys);
void GizmoFileReadGameAnimSet(void *anim_set, void *world,
                              void (*read)(void *obj, u8 version), u8 version,
                              char *type, char *name);

typedef struct GAMEANIMOBJ_s {
  u8 pad0[0x24];
  i16 *data; // 0x24
} GAMEANIMOBJ;

// FUNCTION: LEGOBATMAN 0x00485180
static void Gizbombgen_ReadAnimSetData(void *obj_ptr, u8 version) {
  GAMEANIMOBJ *obj = (GAMEANIMOBJ *)obj_ptr;
  if (obj != NULL) {
    i16 dummy;
    i16 *data = obj->data;
    if (data == NULL)
      data = &dummy;
    if (version > 1)
      *data = EdFileReadShort();
  }
}

// FUNCTION: LEGOBATMAN 0x004851b0
i32 GizBombGens_Load(void *world_ptr, void *system_ptr) {
  u8 version = EdFileReadChar();
  GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
  system->count = EdFileReadShort();
  if (system->count != 0) {
    GIZBOMBGEN *generator = system->bomb_generators;
    for (i32 i = 0; i < system->count; i++, generator++) {
      EdFileRead(generator->name, sizeof(generator->name));
      EdFileReadNuVec(&generator->position);
      generator->interval = EdFileReadInt();
      if (version > 1)
        generator->f34 = EdFileReadFloat();
      generator->active = 1;
      generator->visible = 1;
      GizmoFileReadGameAnimSet(generator->anim_set, world_ptr,
                               Gizbombgen_ReadAnimSetData, version,
                               "BombGenerator", generator->name);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00485290
void *GizBombGens_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sizeof(GIZBOMBGENSYS));
  system->capacity = world->current_level->max_bombgens;
  system->bomb_generators = (GIZBOMBGEN *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, system->capacity * sizeof(GIZBOMBGEN));
  system->anim_object_pool =
      GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 4,
                                   world->current_level->max_bombgen_objects);
  for (i32 i = 0; i < system->capacity; i++) {
    system->bomb_generators[i].anim_set =
        GameAnimSet_Create(&world->buf104, &world->bufEnd108,
                           system->anim_object_pool, world->game_anim_sys);
  }
  world->giz_bombgen_sys = system;
  return system;
}

// FUNCTION: LEGOBATMAN 0x00485390
void GizmoBombGen_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    GIZBOMBGEN *bomb_generator = (GIZBOMBGEN *)gizmo->object;
    bomb_generator->active = active != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004853c0
static void Unk_004853c0(GIZBOMBGEN *bomb_generator, i32 visible) {
  if (bomb_generator != NULL) {
    GameAnimSet_SetVisibility((GAMEANIMSET_s *)bomb_generator->anim_set,
                              visible);
    bomb_generator->visible = visible != 0;
  }
}

// Keeps Unk_004853c0 alive and static: no caller of it is known.
void Unk_InlineUser_004853c0(GIZBOMBGEN *a, GIZBOMBGEN *b, i32 v) {
  Unk_004853c0(a, v);
  Unk_004853c0(b, v);
}

// FUNCTION: LEGOBATMAN 0x004853f0
void GizmoBombGen_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL && gizmo->object != NULL) {
    GIZBOMBGEN *bomb_generator = (GIZBOMBGEN *)gizmo->object;
    GameAnimSet_SetVisibility((GAMEANIMSET_s *)bomb_generator->anim_set,
                              visible);
    bomb_generator->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00485440
nuvec_s *GizmoBombGen_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return NULL;
  return &((GIZBOMBGEN *)gizmo->object)->position;
}

void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);
i32 GameAnimSet_GetAveragePos(GAMEANIMSET_s *set, nuvec_s *position,
                              i32 frame_selection, i32 include_animated,
                              i32 include_static);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);

static __forceinline void Unk_BombGeneratorReset(GIZBOMBGEN *generator,
                                                 GIZBOMBGENSYS *system) {
  generator->active = 1;
  generator->visible = 1;
  if (generator->anim_set != NULL) {
    GameAnimSet_EvaluateState((GAMEANIMSET_s *)generator->anim_set);
    generator->v1c = generator->position;
    GameAnimSet_GetAveragePos((GAMEANIMSET_s *)generator->anim_set,
                              &generator->v1c, 0, 1, 1);
  }
  if (generator->bomb != NULL && system->kill_bombs_on_reset) {
    KillGameObject(generator->bomb, 4, 0);
  }
  generator->bomb = NULL;
}

// FUNCTION: LEGOBATMAN 0x00485460
static __declspec(noinline) void FUN_00485460(GIZBOMBGEN *generator,
                                              GIZBOMBGENSYS *system) {
  Unk_BombGeneratorReset(generator, system);
}

// Keeps FUN_00485460 static and in its register convention until its caller is
// in this file.
void Unk_InlineUser_00485460(GIZBOMBGENSYS *system) {
  FUN_00485460(system->bomb_generators, system);
}

// View of WORLDINFO_s reset words.
struct Unk4854e0World {
  u8 pad0[0x118];
  u32 reset_words[2]; // 0x118
};

// FUNCTION: LEGOBATMAN 0x004854e0
void GizBombGens_SetResetFlag(void *world_ptr, void *system_ptr,
                              void *progress_ptr) {
  Unk4854e0World *world = (Unk4854e0World *)world_ptr;
  GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
  system->reset = 1;
  if (g_unk009c5a60 != 0) {
    system->kill_bombs_on_reset = 0;
  } else {
    system->kill_bombs_on_reset = world->reset_words[1];
  }
  system->progress = progress_ptr;
}

struct CABLE_s {
  GameObject_s *source; // 0x00
  GameObject_s *target; // 0x04
  u8 pad8[0x1d0 - 8];
  f32 max_length; // 0x1d0
};

// View of APICHARACTERSYS_s.
struct Unk485540CharSys {
  u8 pad0[0x1c];
  i16 *playermodelids; // 0x1c
};

// GLOBAL: LEGOBATMAN 0x00a94740
extern Unk485540CharSys *apicharsys;
// GLOBAL: LEGOBATMAN 0x009364a4
extern i16 id_DRAGBOMBGROUND;
// GLOBAL: LEGOBATMAN 0x009364a8
extern i16 id_DRAGBOMBAIR;
// GLOBAL: LEGOBATMAN 0x009364ac
extern i16 id_DRAGBOMBWATER;
// GLOBAL: LEGOBATMAN 0x009364b0
extern i16 id_DRAGBOMBLAND;
// GLOBAL: LEGOBATMAN 0x009364b4
extern i16 id_DRAGBOMBSPACE;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x009c6234
extern void *BombGenerator_PlayerBomb[2];

typedef struct GAMEANIMOBJLINK_s {
  struct GAMEANIMOBJLINK_s *next; // 0x00
  nuhspecial_s special;           // 0x04
  u8 pad10[0x24 - 0x10];
  i16 *data; // 0x24
} GAMEANIMOBJLINK;

struct GAMEANIMSET_s {
  u8 pad0[0x18];
  i32 state; // 0x18
  u8 pad1c[0x24 - 0x1c];
  GAMEANIMOBJLINK *objects; // 0x24
};
struct DynPathInfo;
struct DynGroup;
struct nugspline_s;
struct PLAYERITEMTYPE_s;

void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);
i32 GameAnimSet_GetAveragePos(GAMEANIMSET_s *set, nuvec_s *position,
                              i32 frame_selection, i32 include_animated,
                              i32 include_static);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
GameObject_s *FUN_00448f80(i32 model, NUVEC *position, i32 angle,
                           char *script_name, DynPathInfo *path_info,
                           DynGroup *group, i32 set_on_surface,
                           struct nugspline_s *spline, NUVEC *spline_offset,
                           i32 spline_mode, i32 creature_set,
                           struct PLAYERITEMTYPE_s *item);
CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx,
                     u8 flags);

// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
// GLOBAL: LEGOBATMAN 0x00ab3988
extern i32 PLAYERCOUNT;
struct CHEAT_s;
// GLOBAL: LEGOBATMAN 0x00936f60
extern CHEAT_s g_unk00936f60;
struct APIDEBRISSYS_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

static __forceinline i32 Unk_DragBombModel() {
  if (apicharsys->playermodelids[id_DRAGBOMBGROUND] != -1)
    return id_DRAGBOMBGROUND;
  if (apicharsys->playermodelids[id_DRAGBOMBAIR] != -1)
    return id_DRAGBOMBAIR;
  if (apicharsys->playermodelids[id_DRAGBOMBWATER] != -1)
    return id_DRAGBOMBWATER;
  if (apicharsys->playermodelids[id_DRAGBOMBLAND] != -1)
    return id_DRAGBOMBLAND;
  if (apicharsys->playermodelids[id_DRAGBOMBSPACE] != -1)
    return id_DRAGBOMBSPACE;
  return id_DRAGBOMBGROUND;
}

// FUNCTION: LEGOBATMAN 0x00485540
static void FUN_00485540(GIZBOMBGENSYS *system, GIZBOMBGENPROGRESS *progress) {
  GIZBOMBGEN *generator = system->bomb_generators;
  i32 index;
  i32 shared_bomb;
  for (index = 0; index < system->count; ++index, ++generator) {
    Unk_BombGeneratorReset(generator, system);
    if (progress != NULL && index < 96) {
      i32 word = index / 32;
      u32 mask = 1u << (index & 31);
      generator->visible = (progress->visible_masks[word] & mask) != 0;
      generator->active = (progress->active_masks[word] & mask) != 0;
    }
  }
  shared_bomb = BombGenerator_PlayerBomb[0] != NULL &&
                BombGenerator_PlayerBomb[0] == BombGenerator_PlayerBomb[1];
  for (index = 0; index < 2; ++index) {
    GameObject_s *player;
    CABLE_s *cable;
    GameObject_s *bomb;
    player = Player[index];
    if (player == NULL || (player->b1fc & 0x80) == 0 ||
        BombGenerator_PlayerBomb[index] == NULL || player->cable157c != NULL) {
      continue;
    }
    if (index != 0 && shared_bomb != 0 && Player[0]->cable157c != NULL &&
        Player[0]->cable157c->target != NULL &&
        (Player[0]->cable157c->target->p54->p24->flags144 & 8)) {
      bomb = Player[0]->cable157c->target;
    } else {
      nuvec_s position;
      position.x = 0.0f;
      position.y = 0.0f;
      position.z = -2.0f;
      NuVecRotateY(&position, &position, Player[index]->u246);
      NuVecAdd(&position, &position, &Player[index]->v80);
      i32 model = Unk_DragBombModel();
      if (model == id_DRAGBOMBSPACE) {
        bomb = FUN_00448f80(model, &position, 0, "dragbombbonus", NULL, NULL, 0,
                            NULL, NULL, 0, 0, NULL);
      } else {
        bomb = FUN_00448f80(model, &position, 0, "dragbomb", NULL, NULL, 0,
                            NULL, NULL, 0, 0, NULL);
      }
    }
    if (bomb != NULL) {
      Player[index]->cable157c = CreateCable(Player[index], bomb, 0, 0);
      cable = Player[index]->cable157c;
      if (cable != NULL) {
        cable->max_length = 1000000000.0f;
      }
    }
  }
}

static __forceinline void Unk_SetAnimSetVisibility(GAMEANIMSET_s *set,
                                                   i32 visible) {
  GAMEANIMOBJLINK *obj;
  for (obj = set->objects; obj != NULL; obj = obj->next) {
    if (visible || !(*obj->data & 1))
      NuSpecialSetVisibility(&obj->special, visible);
  }
}

// FUNCTION: LEGOBATMAN 0x00485890
static __declspec(noinline) void FUN_00485890(GAMEANIMSET_s *set, i32 visible) {
  if (set != NULL)
    Unk_SetAnimSetVisibility(set, visible);
}

// Keeps FUN_00485890 static and in its register convention until its caller is
// in this file.
void Unk_InlineUser_00485890(GAMEANIMSET_s **sets, i32 *visible) {
  FUN_00485890(sets[0], visible[0]);
  FUN_00485890(sets[1], visible[1]);
}

static __forceinline i32 Unk_PlayerNearBombGenerator(GIZBOMBGEN *generator) {
  f32 range = generator->f34 * generator->f34;
  for (i32 i = 0; i < PLAYERCOUNT; i++) {
    GameObject_s *player = Player[i];
    if (player != NULL && (player->flags1fc & 1) &&
        (player->flags1fc & 0x1000) &&
        NuVecXZDistSqr(&generator->v1c, &player->v80, NULL) < range)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004858d0
void GizBombGens_Update(void *world_ptr, void *system_ptr, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
  if (system != NULL) {
    if (system->reset) {
      FUN_00485540(system, (GIZBOMBGENPROGRESS *)system->progress);
      system->reset = 0;
    }
    GIZBOMBGEN *generator = system->bomb_generators;
    for (i32 i = 0; i < system->count; i++, generator++) {
      if (!generator->visible || !generator->active ||
          generator->anim_set == NULL)
        continue;
      if (generator->bomb != NULL) {
        Unk_SetAnimSetVisibility((GAMEANIMSET_s *)generator->anim_set, 0);
        if (generator->bomb->b257 != 0 ||
            !(generator->bomb->flags1fc & 0x1000)) {
          generator->bomb = NULL;
          GameAnimSet_ResetUnk00604730((GAMEANIMSET_s *)generator->anim_set);
          GameAnimSet_EvalAnim((GAMEANIMSET_s *)generator->anim_set);
          GameAnimSet_SetVisibility((GAMEANIMSET_s *)generator->anim_set, 1);
        }
      } else {
        if (!(generator->f34 > 0.0f) || Unk_PlayerNearBombGenerator(generator))
          GameAnimSet_Play((GAMEANIMSET_s *)generator->anim_set, 1.0f, 1);
        if (((GAMEANIMSET_s *)generator->anim_set)->state == 2) {
          nuvec_s position;
          GameAnimSet_GetAveragePos((GAMEANIMSET_s *)generator->anim_set,
                                    &position, 2, 1, 1);
          if (netclient == 0) {
            i32 model = Unk_DragBombModel();
            if (model == id_DRAGBOMBSPACE) {
              generator->bomb =
                  FUN_00448f80(model, &position, 0, "dragbombbonus", NULL, NULL,
                               1, NULL, NULL, 0, 0, NULL);
            } else {
              generator->bomb =
                  FUN_00448f80(model, &position, 0, "dragbomb", NULL, NULL, 1,
                               NULL, NULL, 0, 0, NULL);
            }
            if (Cheat_IsOn(&g_unk00936f60)) {
              AddGameDebris((APIDEBRISSYS_s *)world->p138, 0x40, &position);
              AddGameDebris((APIDEBRISSYS_s *)world->p138, 0x41, &position);
            }
          }
        }
      }
    }
  }
  for (i32 i = 0; i < 2; i++) {
    BombGenerator_PlayerBomb[i] = NULL;
    GameObject_s *player = Player[i];
    if (player != NULL && player->cable157c != NULL &&
        player->cable157c->target != NULL &&
        (player->cable157c->target->p54->p24->flags144 & 8))
      BombGenerator_PlayerBomb[i] = player->cable157c->target;
  }
}

// FUNCTION: LEGOBATMAN 0x00485c50
i32 GizBombGens_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  return world != NULL ? world->current_level->max_bombgens : 0;
}

// FUNCTION: LEGOBATMAN 0x00485c70
void GizBombGens_AddGizmos(GIZMOSYS *gizmo_sys, i32 type_id, void *world,
                           void *system_ptr) {
  GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
  if (system == NULL)
    return;
  for (i32 i = 0; i < system->count; i++) {
    if (NuStrLen(system->bomb_generators[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &system->bomb_generators[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x00485ce0
char *GizmoBombGen_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZBOMBGEN *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x00485d00
i32 GizmoBombGen_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  return ((GIZBOMBGEN *)gizmo->object)->active;
}

// FUNCTION: LEGOBATMAN 0x00485d20
char *GizmoBombGen_GetOutputName(GIZMO *gizmo, i32 output) { return "Active"; }

// FUNCTION: LEGOBATMAN 0x00485d30
i32 GizmoBombGen_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x00485d40
void *GizBombGens_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZBOMBGENPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x00485d60
void GizBombGens_ClearProgress(void *world, void *progress_ptr) {
  GIZBOMBGENPROGRESS *progress = (GIZBOMBGENPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active_masks, 0xff, sizeof(progress->active_masks));
    memset(progress->visible_masks, 0xff, sizeof(progress->visible_masks));
  }
}

// FUNCTION: LEGOBATMAN 0x00485d90
GIZBOMBGEN *GizBombGen_FindByName(GIZBOMBGENSYS *system, char *name) {
  GIZBOMBGEN *generator = NULL;
  i32 index;
  if (system != NULL && name != NULL) {
    generator = system->bomb_generators;
    for (index = 0; index < system->count; ++index, ++generator) {
      if (NuStrICmp(generator->name, name) == 0) {
        return generator;
      }
    }
  }
  // The original returns the end pointer when no generator has this name.
  return generator;
}

// FUNCTION: LEGOBATMAN 0x00485df0
void GizBombGens_StoreProgress(void *world, void *system_ptr,
                               void *progress_ptr) {
  GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
  GIZBOMBGENPROGRESS *progress = (GIZBOMBGENPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  memset(progress->active_masks, 0xff, sizeof(progress->active_masks));
  memset(progress->visible_masks, 0xff, sizeof(progress->visible_masks));
  GIZBOMBGEN *generator = system->bomb_generators;
  for (i32 i = 0; i < system->count && i < 96; i++, generator++) {
    i32 word = i / 32;
    u32 mask = 1 << (i & 31);
    if (!generator->visible)
      progress->visible_masks[word] &= ~mask;
    if (!generator->active)
      progress->active_masks[word] &= ~mask;
  }
}

// GLOBAL: LEGOBATMAN 0x0093e064
i32 bombgen_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x00485e90
ADDGIZMOTYPE *GizBombGen_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x0093e134
  static char *name = "BombGenerator";
  // GLOBAL: LEGOBATMAN 0x009c6240
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZBOMBGENPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizBombGens_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizBombGens_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = GizBombGens_Update;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoBombGen_GetGizmoName;
  addtype.fns.get_output_fn = GizmoBombGen_GetOutput;
  addtype.fns.get_output_name_fn = GizmoBombGen_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoBombGen_GetNumOutputs;
  addtype.fns.activate_fn = GizmoBombGen_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = GizmoBombGen_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoBombGen_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = GizBombGens_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizBombGens_ClearProgress;
  addtype.fns.store_progress_fn = GizBombGens_StoreProgress;
  addtype.fns.reset_fn = GizBombGens_SetResetFlag;
  addtype.fns.reserve_buffer_space_fn = GizBombGens_ReserveBufferSpace;
  addtype.fns.load_fn = GizBombGens_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  bombgen_gizmotype_id = type_id;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x00486000
void Unk_00486000(void) {}
