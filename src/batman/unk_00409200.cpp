// batman/unk_00409200.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/ai/aisys_alloc.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00409200
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00409200(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Obj004099f0 {
  u8 pad0[0x9bc];
  i32 f9bc;
  u8 pad9c0[0x9db - 0x9c0];
  u8 f9db;
};

struct AITriggerSetView00409230 { // size 0x254
  i32 owner;                      // 0x00
  u8 pad4[0x244 - 4];
  i8 trigger_indices[8]; // 0x244
  u8 pad24c[0x250 - 0x24c];
  u16 flags; // 0x250
  u8 pad252[0x254 - 0x252];
};
struct AITriggerSetSys00409230 { // size 0x4b04
  AITriggerSetView00409230 sets[32];
  i8 assigned_set[64];     // 0x4a80
  i8 assigned_trigger[64]; // 0x4ac0
  u8 pad4b00[4];
};

// FUNCTION: LEGOBATMAN 0x004092a0
static AITriggerSetView00409230 *FUN_004092a0(AITriggerSetSys00409230 *system,
                                              i32 index, i32 owner) {
  if (system != 0 && (u32)index <= 31) {
    AITriggerSetView00409230 *set = &system->sets[index];
    if (!(set->flags & 1)) {
      set->flags |= 1;
      set->owner = owner;
    }
    return set;
  }
  return 0;
}

// Keeps FUN_004092a0 alive and static; the exe has no reference to it.
i32 Unk_InlineUser_004092a0(AITriggerSetSys00409230 *system, i32 *index,
                            i32 *owner) {
  return FUN_004092a0(system, index[0], owner[0])->owner +
         FUN_004092a0(system, index[1], owner[1])->owner;
}

// FUNCTION: LEGOBATMAN 0x00409230
void FUN_00409230(char *p) {
  AITriggerSetSys00409230 *system = (AITriggerSetSys00409230 *)p;
  i32 index;
  if (system == 0) {
    return;
  }
  memset(system, 0, sizeof(*system));
  for (index = 0; index < 64; ++index) {
    system->assigned_set[index] = -1;
    system->assigned_trigger[index] = -1;
  }
  for (index = 0; index < 32; ++index) {
    memset(system->sets[index].trigger_indices, 0xff,
           sizeof(system->sets[index].trigger_indices));
  }
}

extern u32 g_unk00960048, obstacle_gizmotype_id, spinner_gizmotype_id,
    force_gizmotype_id, grapple_gizmotype_id, g_unk0095fb5c;
char *FindGameObjectByOwner(char *a, char *skip, i32 c);
i32 FUN_005a7b30(char *obj);

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
struct GameObject_s;
struct GIZMO_s;
struct AISYS_s;
struct AILOCATOR_s;
struct AIPATHINFO_s;
struct AIPATHSET_s;

char *GizmoGetName(GIZMO_s *gizmo);
AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
void AISysGetPathPos2(AISYS_s *sys, nuvec_s *pos, AIPATHINFO_s *info,
                      nuvec_s *out, AIPATHSET_s *path, i32 a);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
extern f32 g_unk009ca98c;

struct Gizmo004092e0 {
  void *object;
  u8 pad4[2];
  u8 type_id; // 0x6
};
struct PathInfo004092e0 {
  void *path;
  void *connection;
};
struct Locator004092e0 { // size 0x44
  u8 pad0[0x10];
  nuvec_s position;           // 0x10
  i32 angle;                  // 0x1c
  PathInfo004092e0 path_info; // 0x20
  u8 pad28[0x44 - 0x28];
};
struct TriggerSet004092e0 {
  u32 f0;
  Gizmo004092e0 *gizmos[8];    // 0x4
  Locator004092e0 locators[8]; // 0x24
  u8 pad244[8];
  u8 trigger_count; // 0x24c
  u8 pad24d[3];
  u8 flags; // 0x250
};
struct Lever004092e0 {
  u8 pad0[0x40];
  nuvec_s floor_position; // 0x40
  u8 pad4c[0x68 - 0x4c];
  nuvec_s position; // 0x68
};
struct Obstacle004092e0 {
  u8 pad0[0x1c];
  nuvec_s secondary_position; // 0x1c
  u8 pad28[0xc5 - 0x28];
  u8 mode; // 0xc5
};
struct Spinner004092e0 {
  u8 pad0[0x5c];
  nuvec_s position; // 0x5c
};
struct Force004092e0 {
  u8 pad0[0x10];
  nuvec_s file_position; // 0x10
};
struct Grapple004092e0 {
  u8 pad0[0x24];
  nuvec_s ground_position; // 0x24
};

#define SET_LOCATOR (set->locators[set->trigger_count])
#define GET_PATH_POS                                                           \
  AISysGetPathPos2(system, &SET_LOCATOR.position,                              \
                   (AIPATHINFO_s *)&SET_LOCATOR.path_info,                     \
                   &SET_LOCATOR.position, 0, 0xff)
#define ADD_TRIGGER                                                            \
  if (SET_LOCATOR.path_info.connection == 0)                                   \
    return 0;                                                                  \
  ++set->trigger_count;                                                        \
  return 1;
#define SHADOW_SNAP                                                            \
  f32 height = GameShadow(0, &SET_LOCATOR.position, g_unk009ca98c, -1);        \
  if (height != 2000000.0 && height > SET_LOCATOR.position.y)                  \
    SET_LOCATOR.position.y = height;

// from saga-pc legogame/aitrigger.cpp (AITriggerSetAddTrigger)
// FUNCTION: LEGOBATMAN 0x004092e0
i32 FUN_004092e0(AISYS_s *system, TriggerSet004092e0 *set,
                 Gizmo004092e0 *gizmo) {
  AILOCATOR_s *locator = 0;
  if (system == 0 || set == 0 || (set->flags & 1) == 0 ||
      set->trigger_count >= 8 || gizmo == 0)
    return 0;

  char *name = GizmoGetName((GIZMO_s *)gizmo);
  if (name != 0)
    locator = AIPathFindLocator(system, name);

  if (gizmo->type_id == g_unk00960048) {
    Lever004092e0 *lever = (Lever004092e0 *)gizmo->object;
    set->gizmos[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *(Locator004092e0 *)locator;
    } else {
      SET_LOCATOR.position = lever->floor_position;
      GET_PATH_POS;
      SET_LOCATOR.angle = NuAtan2D(lever->position.x - lever->floor_position.x,
                                   lever->position.z - lever->floor_position.z);
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == obstacle_gizmotype_id) {
    Obstacle004092e0 *obstacle = (Obstacle004092e0 *)gizmo->object;
    if (obstacle->mode != 1 && obstacle->mode != 2 && obstacle->mode != 5 &&
        obstacle->mode != 6 && obstacle->mode != 7)
      return 0;
    set->gizmos[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *(Locator004092e0 *)locator;
    } else {
      SET_LOCATOR.position = obstacle->secondary_position;
      GET_PATH_POS;
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == spinner_gizmotype_id) {
    Spinner004092e0 *spinner = (Spinner004092e0 *)gizmo->object;
    set->gizmos[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *(Locator004092e0 *)locator;
    } else {
      SET_LOCATOR.position = spinner->position;
      GET_PATH_POS;
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == force_gizmotype_id) {
    Force004092e0 *force = (Force004092e0 *)gizmo->object;
    set->gizmos[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *(Locator004092e0 *)locator;
    } else {
      SET_LOCATOR.position = force->file_position;
      SHADOW_SNAP
      GET_PATH_POS;
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == grapple_gizmotype_id) {
    Grapple004092e0 *grapple = (Grapple004092e0 *)gizmo->object;
    set->gizmos[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *(Locator004092e0 *)locator;
    } else {
      SET_LOCATOR.position = grapple->ground_position;
      SHADOW_SNAP
      GET_PATH_POS;
      set->gizmos[set->trigger_count] = gizmo;
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == g_unk0095fb5c) {
    Spinner004092e0 *object = (Spinner004092e0 *)gizmo->object;
    set->gizmos[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *(Locator004092e0 *)locator;
    } else {
      SET_LOCATOR.position = object->position;
      SHADOW_SNAP
      GET_PATH_POS;
      set->gizmos[set->trigger_count] = gizmo;
    }
    ADD_TRIGGER
  }
  return 0;
}
#undef SET_LOCATOR
#undef GET_PATH_POS
#undef ADD_TRIGGER
#undef SHADOW_SNAP

struct LeverFlags004098e0 {
  u8 pad0[0x94];
  u16 flags; // 0x94
};
struct AnimSet004098e0 {
  u8 pad0[0x18];
  i32 state; // 0x18
};
struct ObstacleFlags004098e0 {
  u8 pad0[0x34];
  AnimSet004098e0 *anim_set; // 0x34
  u8 pad38[0xc8 - 0x38];
  u8 progress_flags; // 0xc8
};
struct SpinnerRoom004098e0 {
  u8 pad0[0x89];
  i8 room_index; // 0x89
};
struct ForceFlags004098e0 {
  u8 pad0[0x38];
  void *using_object; // 0x38
  i32 reset_word;     // 0x3c
  u8 pad40[0xa0 - 0x40];
  u8 runtime_flags; // 0xa0
};

// FUNCTION: LEGOBATMAN 0x004098e0
static i32 FUN_004098e0(Gizmo004092e0 *gizmo) {
  if (gizmo->type_id == g_unk00960048) {
    LeverFlags004098e0 *lever = (LeverFlags004098e0 *)gizmo->object;
    if ((lever->flags & 0x80) && !(lever->flags & 2)) {
      return 1;
    }
  } else if (gizmo->type_id == obstacle_gizmotype_id) {
    ObstacleFlags004098e0 *obstacle = (ObstacleFlags004098e0 *)gizmo->object;
    if ((obstacle->progress_flags & 1) && obstacle->anim_set->state != 2) {
      return 1;
    }
  } else if (gizmo->type_id == spinner_gizmotype_id) {
    if (((SpinnerRoom004098e0 *)gizmo->object)->room_index == -1) {
      return 1;
    }
  } else if (gizmo->type_id == force_gizmotype_id) {
    ForceFlags004098e0 *force = (ForceFlags004098e0 *)gizmo->object;
    if ((force->runtime_flags & 1) && force->using_object == 0 &&
        force->reset_word == 0) {
      return 1;
    }
  } else if (gizmo->type_id == grapple_gizmotype_id) {
    void *grapple = gizmo->object;
    if (FindGameObjectByOwner((char *)grapple, 0, 0) == 0) {
      return 1;
    }
  } else if (gizmo->type_id == g_unk0095fb5c) {
    if (FUN_005a7b30((char *)gizmo->object)) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004099f0
i32 Obj004099f0Check(Obj004099f0 *o, i32 v) {
  if (o->f9db == 0x4a && o->f9bc == v) {
    return 1;
  }
  return 0;
}

struct LEVER_s;
struct TechnoViewWorld;
struct TechnoViewTech;
i32 Lever_BeingPulled(LEVER_s *lever);
i32 Techno_CheckFlag(TechnoViewWorld *world, TechnoViewTech *techno);
i32 FUN_0040202c(char *obj, char *force);
i32 FUN_004014d8(char *force);

// GLOBAL: LEGOBATMAN 0x00ab3980
extern struct Object00409a20 *g_unk00ab3980;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern struct Object00409a20 *g_unk00ab3984;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern struct Object00409a20 *g_unk00ab364c;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab083c
extern u32 g_unk00ab083c;
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x009604e4
extern i32 g_unk009604e4;
// GLOBAL: LEGOBATMAN 0x009604e8
extern i32 g_unk009604e8;
// GLOBAL: LEGOBATMAN 0x00960558
extern i32 LEGOCONTEXT_TECHNO;
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;

struct Object00409a20 { // size 0x1648
  u8 pad0[0x1fc];
  u32 flags_1fc; // 0x1fc
  u8 pad200[0x257 - 0x200];
  u8 dead; // 0x257
  u8 pad258[0x3c0 - 0x258];
  u64 route_mask; // 0x3c0
  u8 pad3c8[0x3dc - 0x3c8];
  nuvec_s terrain_origin; // 0x3dc
  u8 pad3e8[0x48c - 0x3e8];
  u32 capabilities; // 0x48c
  u8 pad490[0x9bc - 0x490];
  void *grapple; // 0x9bc
  u8 pad9c0[0x9db - 0x9c0];
  i8 character_context; // 0x9db
  u8 pad9dc[0x1408 - 0x9dc];
  u32 ignore_trigger_sets; // 0x1408
  u32 flags_140c;          // 0x140c
  u32 flags_1410;          // 0x1410
  u32 flags_1414;          // 0x1414
  u8 pad1418[0x1628 - 0x1418];
  struct TriggerSet00409a20 *active_trigger_set; // 0x1628
  u8 pad162c[0x1648 - 0x162c];
};
struct Obstacle00409a20 {
  u8 pad0[0x34];
  AnimSet004098e0 *anim_set;         // 0x34
  Object00409a20 *triggering_object; // 0x38
  u8 pad3c[0xc8 - 0x3c];
  u32 progress_flags; // 0xc8
};
struct Spinner00409a20 {
  u8 pad0[0x70];
  f32 progress; // 0x70
  u8 pad74[0x84 - 0x74];
  u8 state_flags; // 0x84
  u8 pad85[0x89 - 0x85];
  i8 room_index; // 0x89
  u8 pad8a[0xaa - 0x8a];
  u16 b0 : 1; // 0xaa
  u16 b1 : 1;
  u16 b2 : 1;
};
struct Techno00409a20 {
  u8 pad0[0x70];
  Object00409a20 *user; // 0x70
};
struct Gizmo00409a20 {
  union {
    void *object;
    Obstacle00409a20 *obstacle;
    Spinner00409a20 *spinner;
    Techno00409a20 *techno;
  };
  u8 pad4[2];
  u8 type_id; // 0x6
};
struct Route00409a20 { // size 0x28
  u8 pad0[0x18];
  u64 character_mask; // 0x18
  u8 pad20[8];
};
struct Path00409a20 {
  u8 pad0[0x14];
  u8 route_count; // 0x14
  u8 pad15[0x88 - 0x15];
  Route00409a20 *routes; // 0x88
};
struct Connection00409a20 {
  u8 pad0[0x14];
  u16 route_mask; // 0x14
};
struct Locator00409a20 { // size 0x44
  u8 pad0[0x10];
  nuvec_s position; // 0x10
  i32 angle;        // 0x1c
  struct {
    Path00409a20 *path;             // 0x20
    Connection00409a20 *connection; // 0x24
  } path_info;
  u8 pad28[0x44 - 0x28];
};
struct FlowBox00409a20 {
  u8 pad0[0xa];
  u8 b0 : 1; // 0xa
  u8 finished : 1;
};
struct TriggerSet00409a20 { // size 0x254
  FlowBox00409a20 *flowbox;
  Gizmo00409a20 *gizmos[8];    // 0x4
  Locator00409a20 locators[8]; // 0x24
  i8 trigger_indices[8];       // 0x244
  u8 trigger_count;            // 0x24c
  u8 pad24d;
  u16 occupied;   // 0x24e
  u16 flags_word; // 0x250
  u8 pad252[2];
};
struct TriggerSetSys00409a20 { // size 0x4b04
  TriggerSet00409a20 sets[32];
  i8 assigned_set[64];     // 0x4a80
  i8 assigned_trigger[64]; // 0x4ac0
  u8 pad4b00[4];
};

// Per frame update of the AI trigger sets (32 sets of up to 8 trigger
// gizmos): tracks which gizmos the players occupy, drops stale AI
// assignments, and sends the nearest free AI character to each free gizmo.
// Twin: saga-pc AITriggerSetSysProcess.
// FUNCTION: LEGOBATMAN 0x00409a20
void FUN_00409a20(char *sys) {
  TriggerSetSys00409a20 *system = (TriggerSetSys00409a20 *)sys;
  u64 character_mask = 0;
  TriggerSet00409a20 *set;
  i32 set_index;
  i32 complete;
  i32 has_assignments;
  i32 index;
  i32 player_count;
  i32 count;
  i8 assigned;
  Object00409a20 *object;
  if (system == 0 || g_unk00ab3980 == 0) {
    return;
  }
  set = system->sets;
  for (set_index = 0; set_index < 32; ++set_index, ++set) {
    if ((set->flags_word & 1) == 0) {
      continue;
    }
    complete = has_assignments = 0;
    if (set->flowbox != 0 && set->flowbox->finished) {
      complete = 1;
    }
    for (index = 0; index < set->trigger_count; ++index) {
      assigned = set->trigger_indices[index];
      if (assigned != -1) {
        has_assignments = 1;
      }
      if (set->gizmos[index] != 0) {
        if (set->gizmos[index]->type_id == g_unk00960048) {
          LEVER_s *lever = (LEVER_s *)set->gizmos[index]->object;
          if (g_unk00ab3980->character_context == 0x4a &&
              g_unk00ab3980->grapple == lever) {
            set->occupied |= 1 << index;
          } else if (g_unk00ab3984 != 0 &&
                     (g_unk00ab3984->character_context == 0x4a &&
                      g_unk00ab3984->grapple == lever)) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0 &&
                     !Lever_BeingPulled(lever)) {
            set->occupied &= ~(1 << index);
          }
          if (Lever_BeingPulled(lever) && set->trigger_indices[index] != -1) {
            object = &g_unk00ab364c[set->trigger_indices[index]];
            if ((object->flags_1fc & 1) == 0 ||
                (object->flags_1fc & 0x1000) == 0 ||
                !Obj004099f0Check((Obj004099f0 *)object, (i32)lever)) {
              if (set->trigger_indices[index] != -1) {
                system->assigned_set[set->trigger_indices[index]] = -1;
                system->assigned_trigger[set->trigger_indices[index]] = -1;
                set->trigger_indices[index] = -1;
              }
            }
          }
        } else if (set->gizmos[index]->type_id == obstacle_gizmotype_id) {
          if (g_unk00ab3980 ==
              set->gizmos[index]->obstacle->triggering_object) {
            set->occupied |= 1 << index;
          } else if (g_unk00ab3984 != 0 &&
                     g_unk00ab3984 ==
                         set->gizmos[index]->obstacle->triggering_object) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0) {
            if (set->gizmos[index]->obstacle->anim_set != 0 &&
                (set->gizmos[index]->obstacle->anim_set->state == 0 ||
                 set->gizmos[index]->obstacle->anim_set->state == 3 ||
                 set->gizmos[index]->obstacle->anim_set->state == 4 ||
                 (set->gizmos[index]->obstacle->progress_flags & 0x2000))) {
              set->occupied &= ~(1 << index);
            }
          } else if ((set->gizmos[index]->obstacle->progress_flags & 2) == 0 ||
                     (set->gizmos[index]->obstacle->progress_flags & 1) == 0) {
            if (set->trigger_indices[index] != -1) {
              system->assigned_set[set->trigger_indices[index]] = -1;
              system->assigned_trigger[set->trigger_indices[index]] = -1;
              set->trigger_indices[index] = -1;
            }
          }
        } else if (set->gizmos[index]->type_id == spinner_gizmotype_id) {
          Spinner00409a20 *spinner = set->gizmos[index]->spinner;
          if (spinner->b1 || spinner->b2 || spinner->progress == 1.0f ||
              (spinner->state_flags & 0x20) != 0) {
            set->occupied &= ~(1 << index);
          } else if (g_unk00ab3980->character_context == 0x28 &&
                     g_unk00ab3980->grapple == spinner) {
            set->occupied |= 1 << index;
          } else if (g_unk00ab3984 != 0 &&
                     g_unk00ab3984->character_context == 0x28 &&
                     g_unk00ab3984->grapple == spinner) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0 &&
                     spinner->room_index == -1) {
            set->occupied &= ~(1 << index);
          }
        } else if (set->gizmos[index]->type_id == force_gizmotype_id) {
          char *force = (char *)set->gizmos[index]->object;
          if (FUN_0040202c((char *)g_unk00ab3980, force)) {
            set->occupied |= 1 << index;
          } else if (FUN_0040202c((char *)g_unk00ab3984, force)) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0) {
            set->occupied &= ~(1 << index);
          } else if (FUN_004014d8(force)) {
            if (set->trigger_indices[index] != -1) {
              system->assigned_set[set->trigger_indices[index]] = -1;
              system->assigned_trigger[set->trigger_indices[index]] = -1;
              set->trigger_indices[index] = -1;
            }
          }
        } else if (set->gizmos[index]->type_id == grapple_gizmotype_id) {
          void *grapple = set->gizmos[index]->object;
          object = assigned != -1 ? &g_unk00ab364c[assigned] : 0;
          if (g_unk00ab3980->character_context != -1 &&
              (g_unk00ab3980->character_context == g_unk009604e0 ||
               g_unk00ab3980->character_context == g_unk009604e4 ||
               g_unk00ab3980->character_context == g_unk009604e8) &&
              g_unk00ab3980->grapple == grapple) {
            set->occupied |= 1 << index;
          } else if (g_unk00ab3984 != 0 &&
                     g_unk00ab3984->character_context != -1 &&
                     (g_unk00ab3984->character_context == g_unk009604e0 ||
                      g_unk00ab3984->character_context == g_unk009604e4 ||
                      g_unk00ab3984->character_context == g_unk009604e8) &&
                     g_unk00ab3984->grapple == grapple) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0) {
            set->occupied &= ~(1 << index);
          } else if (FindGameObjectByOwner((char *)grapple, (char *)object,
                                           0) != 0) {
            if (set->trigger_indices[index] != -1) {
              system->assigned_set[set->trigger_indices[index]] = -1;
              system->assigned_trigger[set->trigger_indices[index]] = -1;
              set->trigger_indices[index] = -1;
            }
          }
        } else if (set->gizmos[index]->type_id == g_unk0095fb5c) {
          Techno00409a20 *techno = set->gizmos[index]->techno;
          object = assigned != -1 ? &g_unk00ab364c[assigned] : 0;
          if (LEGOCONTEXT_TECHNO != -1 &&
              g_unk00ab3980->character_context == LEGOCONTEXT_TECHNO &&
              g_unk00ab3980->grapple == techno) {
            set->occupied |= 1 << index;
          } else if (g_unk00ab3984 != 0 && LEGOCONTEXT_TECHNO != -1 &&
                     g_unk00ab3984->character_context == LEGOCONTEXT_TECHNO &&
                     g_unk00ab3984->grapple == techno) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0) {
            set->occupied &= ~(1 << index);
          } else if (techno->user != 0 && techno->user != object &&
                     assigned != -1) {
            system->assigned_set[assigned] = -1;
            system->assigned_trigger[set->trigger_indices[index]] = -1;
            set->trigger_indices[index] = -1;
          }
        } else {
          set->occupied &= ~(1 << index);
        }
      } else {
        set->occupied &= ~(1 << index);
        if (set->trigger_indices[index] != -1) {
          system->assigned_set[set->trigger_indices[index]] = -1;
          system->assigned_trigger[set->trigger_indices[index]] = -1;
          set->trigger_indices[index] = -1;
        }
      }
    }
    player_count = (g_unk00ab3984 != 0) + 1;
    if ((set->occupied != 0 || (set->flags_word & 2) != 0) && complete == 0) {
      if (has_assignments != 0 && set->occupied == 0) {
        for (index = 0; index < set->trigger_count; ++index) {
          if (set->trigger_indices[index] != -1 &&
              g_unk00ab364c[set->trigger_indices[index]].active_trigger_set !=
                  set) {
            system->assigned_set[set->trigger_indices[index]] = -1;
            system->assigned_trigger[set->trigger_indices[index]] = -1;
            set->trigger_indices[index] = -1;
          }
        }
      }
      count = 0;
      for (index = 0; index < set->trigger_count &&
                      set->trigger_count > count + player_count;
           ++index) {
        if ((set->occupied & (1 << index)) == 0 &&
            set->trigger_indices[index] == -1 &&
            FUN_004098e0((Gizmo004092e0 *)set->gizmos[index])) {
          u16 routes = set->locators[index].path_info.connection->route_mask;
          Locator00409a20 *locator = &set->locators[index];
          f32 best_distance = g_unk00851344;
          i32 best = -1;
          i32 object_index;
          if (routes != 0) {
            Path00409a20 *path = locator->path_info.path;
            i32 route;
            for (route = 0; route < path->route_count; ++route) {
              if (((i64)routes & ((i64)1 << route)) != 0) {
                character_mask |= path->routes[route].character_mask;
              }
            }
          }
          object = g_unk00ab364c;
          for (object_index = 0; object_index < HIGHGAMEOBJECT;
               ++object_index, ++object) {
            nuvec_s difference;
            f32 distance;
            if (system->assigned_trigger[object_index] != -1) {
              continue;
            }
            if ((object->flags_1fc & 1) == 0 ||
                (object->flags_1fc & 0x1000) == 0 || object->dead != 0 ||
                (object->flags_1fc & 0x80) != 0 ||
                (object->flags_1410 & 0x10000000) != 0) {
              continue;
            }
            if (character_mask != 0 &&
                (object->route_mask & character_mask) == 0) {
              continue;
            }
            if ((object->flags_1414 & 0x100000) == 0) {
              continue;
            }
            if ((object->ignore_trigger_sets & (1 << set_index)) != 0) {
              continue;
            }
            if (set->occupied == 0 && object->active_trigger_set != set) {
              continue;
            }
            if (FreePlay == 0) {
              if (set->gizmos[index]->type_id == g_unk00960048 &&
                  (g_unk00ab364c[object_index].flags_1410 & 0x8000000) == 0) {
                continue;
              }
              if (set->gizmos[index]->type_id != force_gizmotype_id &&
                  set->gizmos[index]->type_id != obstacle_gizmotype_id) {
                if (set->gizmos[index]->type_id == grapple_gizmotype_id) {
                  if ((object->capabilities & g_unk00ab083c) == 0) {
                    continue;
                  }
                } else if (set->gizmos[index]->type_id == g_unk0095fb5c) {
                  if (!Techno_CheckFlag(
                          (TechnoViewWorld *)object,
                          (TechnoViewTech *)set->gizmos[index]->techno)) {
                    continue;
                  }
                }
              }
            }
            distance = NuVecDistSqr(&locator->position, &object->terrain_origin,
                                    &difference);
            if (distance < best_distance) {
              best_distance = distance;
              best = object_index;
            }
          }
          if (best != -1) {
            set->trigger_indices[index] = (i8)best;
            system->assigned_set[best] = (i8)set_index;
            system->assigned_trigger[best] = (i8)index;
          }
        }
        if (set->trigger_indices[index] != -1) {
          ++count;
        }
      }
    } else if (has_assignments != 0) {
      for (index = 0; index < set->trigger_count; ++index) {
        if (set->trigger_indices[index] != -1) {
          system->assigned_set[set->trigger_indices[index]] = -1;
          system->assigned_trigger[set->trigger_indices[index]] = -1;
          set->trigger_indices[index] = -1;
        }
      }
    }
    set->flags_word &= ~2;
  }
}

extern "C" void FUN_004016d1(void *p);

struct FlowBoxData0040a6b0 {
  i32 gizmo_count;
  u8 pad4[4];
  Gizmo004092e0 ***gizmos; // 0x8, each points to a {gizmo, ...} record
};
struct FlowBox0040a6b0 { // size 0x20
  u8 pad0[3];
  u8 type;             // 0x3
  u8 ai_trigger_group; // 0x4
  u8 pad5[7];
  FlowBoxData0040a6b0 *data; // 0xc
  u8 pad10[0x10];
};
struct GizFlow0040a6b0 {
  u8 pad0[4];
  i32 flowbox_count;          // 0x4
  FlowBox0040a6b0 *flowboxes; // 0x8
};
struct World0040a6b0 {
  u8 pad0[0x2b10];
  GizFlow0040a6b0 *giz_flow; // 0x2b10
  u8 pad2b14[0x2bf8 - 0x2b14];
  AISYS_s *ai_sys; // 0x2bf8
};

static inline TriggerSet004092e0 *AITriggerSetCreate(TriggerSet004092e0 *system,
                                                     i32 index,
                                                     FlowBox0040a6b0 *box) {
  if (system != 0) {
    if (!(*(u16 *)&system[index].flags & 1)) {
      *(u16 *)&system[index].flags |= 1;
      system[index].f0 = (u32)box;
    }
    return &system[index];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0040a6b0
void FUN_0040a6b0(char *a, char *objs) {
  World0040a6b0 *world = (World0040a6b0 *)a;
  TriggerSet004092e0 *system = (TriggerSet004092e0 *)objs;
  TriggerSet004092e0 *groups[32] = {0};
  GizFlow0040a6b0 *flow;
  FlowBox0040a6b0 *box;
  FlowBoxData0040a6b0 *data;
  TriggerSet004092e0 *set;
  i32 index;
  i32 group_index;
  i32 gizmo_index;
  if (world != 0 && world->giz_flow != 0) {
    flow = world->giz_flow;
    box = flow->flowboxes;
    for (index = 0; index < flow->flowbox_count; ++index, ++box) {
      if (box->type == 0 && box->ai_trigger_group != 0 &&
          box->ai_trigger_group <= 32) {
        group_index = box->ai_trigger_group - 1;
        data = box->data;
        if (group_index >= 0 && group_index < 32) {
          if (groups[group_index] == 0) {
            groups[group_index] = AITriggerSetCreate(system, group_index, 0);
          }
          set = groups[group_index];
          if (set != 0) {
            for (gizmo_index = 0; gizmo_index < data->gizmo_count;
                 ++gizmo_index) {
              FUN_004092e0(world->ai_sys, set, *data->gizmos[gizmo_index]);
            }
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040a820
void *FUN_0040a820(void *a, void *b) {
  void *p = AISysBufferAlloc((VARIPTR *)a, (VARIPTR *)b, 0x4b04);
  FUN_004016d1(p);
  return p;
}

// FUNCTION: LEGOBATMAN 0x0040a850
void Unk_0040a850(void) {}
