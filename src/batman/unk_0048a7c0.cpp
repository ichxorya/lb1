// batman/unk_0048a7c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x0048a7c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0048a7c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);

typedef struct GIZMOTYPE_s {
  char name[0x20];   // 0x00
  char prefix[8];    // 0x20
  i16 progress_size; // 0x28
  u16 pad2a;
  GIZMOFNS fns;  // 0x2c
  void **buffer; // 0x9c
} GIZMOTYPE;

typedef struct GIZMOTYPES_s {
  i32 count;        // 0x00
  i32 unk4;         // 0x04
  GIZMOTYPE *types; // 0x08
} GIZMOTYPES;

typedef struct GIZMOSET_s {
  GIZMOTYPE *type; // 0x00
  i32 count;       // 0x04
  i32 max_count;   // 0x08
  GIZMO *gizmos;   // 0x0c
  void *data;      // 0x10
} GIZMOSET;

struct GIZMOSYS_s {
  GIZMOSET *sets; // 0x00
};

// GLOBAL: LEGOBATMAN 0x00ab07f4
extern GIZMOTYPES *gizmotypes;

void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end,
                        REGISTERGIZMOTYPEFN *register_gizmo_type_fns,
                        i32 unknown);

ADDGIZMOTYPE *GizObstacles_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *NewBlowup_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizmoPickups_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Shards_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Signals_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Grapples_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *TightRopes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Ledges_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Levers_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Technos_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *SecurityDoors_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Attractos_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizMiniCut_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *ZipUps_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTimer_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizRandom_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizSpecial_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Door_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *PushBlocks_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *EdGizShadowMachine_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Portal_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizFlock_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Plugs_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizPanel_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBombGen_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTorpMachine_RegisterGizmo(i32 type_id);

// FUNCTION: LEGOBATMAN 0x0048a7f0
void RegisterLswGizmoTypes(variptr_u *buffer, variptr_u *buffer_end) {
  REGISTERGIZMOTYPEFN functions[33];
  functions[0] = GizObstacles_RegisterGizmo;
  functions[1] = GizBuildIts_RegisterGizmo;
  functions[2] = NewBlowup_RegisterGizmo;
  functions[3] = GizmoPickups_RegisterGizmo;
  functions[4] = Shards_RegisterGizmo;
  functions[5] = Signals_RegisterGizmo;
  functions[6] = Grapples_RegisterGizmo;
  functions[7] = TightRopes_RegisterGizmo;
  functions[8] = Ledges_RegisterGizmo;
  functions[9] = Levers_RegisterGizmo;
  functions[10] = Spinner_RegisterGizmo;
  functions[11] = Technos_RegisterGizmo;
  functions[12] = SecurityDoors_RegisterGizmo;
  functions[13] = Attractos_RegisterGizmo;
  functions[14] = GizMiniCut_RegisterGizmo;
  functions[15] = Tubes_RegisterGizmo;
  functions[16] = ZipUps_RegisterGizmo;
  functions[17] = GizTurrets_RegisterGizmo;
  functions[18] = AIProcessor_RegisterGizmo;
  functions[19] = GizTimer_RegisterGizmo;
  functions[20] = GizRandom_RegisterGizmo;
  functions[21] = GizSpecial_RegisterGizmo;
  functions[22] = Door_RegisterGizmo;
  functions[23] = GizAIMessage_RegisterGizmo;
  functions[24] = PushBlocks_RegisterGizmo;
  functions[25] = EdGizShadowMachine_RegisterGizmo;
  functions[26] = Portal_RegisterGizmo;
  functions[27] = GizFlock_RegisterGizmo;
  functions[28] = Plugs_RegisterGizmo;
  functions[29] = GizPanel_RegisterGizmo;
  functions[30] = GizBombGen_RegisterGizmo;
  functions[31] = GizTorpMachine_RegisterGizmo;
  functions[32] = NULL;
  RegisterGizmoTypes(buffer, buffer_end, functions, 12);
}

struct GameObject_s;
struct BOLT_s;
struct nupad_s;

// The fields of a bolt that the gizmo hit test reads.
struct Unk0048acaBolt {
  u8 pad000[4];
  char *owner; // 0x04
  u8 pad008[0xf0 - 8];
  unsigned __int64 flags; // 0xf0
  u32 hit_flags;          // 0xf8
};

struct Unk0048acaBoltSys {
  u8 pad00[0x10];
  void (*debris)(Unk0048acaBolt *bolt, nuvec_s *points, i32 a, void *b,
                 i32 c); // 0x10
};

// GLOBAL: LEGOBATMAN 0x00962094
extern Unk0048acaBoltSys *BoltSys;
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;
// GLOBAL: LEGOBATMAN 0x00851108
extern const f32 g_unk00851108;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;

i32 ObjHitObj_Flags(GameObject_s *object);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void Bolt_End(BOLT_s *bolt, i32 run_callback);
void Bolt_PlayHitSfx(BOLT_s *bolt);

typedef void *(*UnkGizmoBestBoltTargetFn)(GIZMOSET *set, f32 *distance,
                                          nuvec_s *target_position,
                                          nuvec_s *target_velocity,
                                          char *object, nuvec_s *position,
                                          nuvec_s *direction, f32 radius,
                                          f32 range_squared, i32 directional,
                                          i32 planar, i32 bolt_id);
typedef i32 (*UnkGizmoBoltHitFn)(void *world, void *data, void *owner,
                                 nuvec_s *points, i32 mode, f32 radius,
                                 nuvec_s *minimum, nuvec_s *maximum,
                                 Unk0048acaBolt *bolt, i32 a, u8 *hit_flags);

// FUNCTION: LEGOBATMAN 0x0048a980
i32 GizmoSys_SetBestBoltTarget(GIZMOSYS_s *system, void *world, char *object,
                               nuvec_s *position, nuvec_s *direction,
                               f32 radius, f32 range_squared, i32 directional,
                               i32 planar, i32 bolt_id) {
  GIZMOTYPE *type;
  GIZMOSET *set;
  void *best = NULL;
  void *previous = NULL;
  void *target;
  f32 best_distance = g_unk00851344;
  f32 distance;
  nuvec_s best_position;
  nuvec_s best_velocity;
  nuvec_s previous_position;
  nuvec_s previous_velocity;
  nuvec_s target_position;
  nuvec_s target_velocity;
  i32 i;
  if (gizmotypes != NULL && system != NULL && object != NULL &&
      (ObjHitObj_Flags((GameObject_s *)object) & 0x800) != 0) {
    type = gizmotypes->types;
    set = system->sets;
    for (i = 0; i < gizmotypes->count; ++i, ++type, ++set) {
      if (type->fns.get_best_bolt_target_fn == NULL) {
        continue;
      }
      target = ((UnkGizmoBestBoltTargetFn)type->fns.get_best_bolt_target_fn)(
          set, &distance, &target_position, &target_velocity, object, position,
          direction, radius, range_squared, directional, planar, bolt_id);
      if (target == NULL) {
        continue;
      }
      if (target == *(void **)(object + 0x1150)) {
        previous = target;
        previous_position = target_position;
        previous_velocity = target_velocity;
      } else if (distance < best_distance) {
        best = target;
        best_position = target_position;
        best_velocity = target_velocity;
        best_distance = distance;
      }
    }
    if (best != NULL) {
      *(nuvec_s *)(object + 0x1108) = best_position;
      *(nuvec_s *)(object + 0x1114) = best_velocity;
      *(u32 *)(object + 0x130c) |= 0x800;
      *(void **)(object + 0x1150) = g_unk00aca574 != 0 ? NULL : best;
      return 1;
    }
    if (previous != NULL) {
      *(nuvec_s *)(object + 0x1108) = previous_position;
      *(nuvec_s *)(object + 0x1114) = previous_velocity;
      *(u32 *)(object + 0x130c) |= 0x800;
      *(void **)(object + 0x1150) = g_unk00aca574 != 0 ? NULL : previous;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0048aca0
i32 GizmoSys_BoltHit(GIZMOSYS_s *system, void *world, Unk0048acaBolt *bolt,
                     nuvec_s *points, nuvec_s *minimum, nuvec_s *maximum,
                     f32 radius, u8 *hit_flags) {
  nuvec_s *hit_points;
  i32 mode;
  i32 i;
  GIZMOTYPE *type;
  GIZMOSET *set;
  if (bolt->flags & 0x200) {
    hit_points = points + 1;
    mode = 1;
  } else {
    hit_points = points;
    mode = 3;
  }
  if (gizmotypes != NULL && system != NULL && (bolt->hit_flags & 0x800) != 0) {
    type = gizmotypes->types;
    set = system->sets;
    for (i = 0; i < gizmotypes->count; ++i, ++set, ++type) {
      if (type->fns.bolt_hit_fn != NULL &&
          ((UnkGizmoBoltHitFn)type->fns.bolt_hit_fn)(
              world, set->data, bolt->owner, hit_points, mode, radius, minimum,
              maximum, bolt, 1, hit_flags) != 0) {
        BoltSys->debris(bolt, points, -1, NULL, 0);
        if (bolt->owner != NULL) {
          NewRumble(**(nupad_s ***)(bolt->owner + 0x112c), g_unk00851108, 0);
        }
        Bolt_End((BOLT_s *)bolt, 1);
        Bolt_PlayHitSfx((BOLT_s *)bolt);
        return 1;
      }
    }
  }
  return 0;
}

void FUN_004d8380(void *object);

// FUNCTION: LEGOBATMAN 0x0048ae10
i32 FUN_0048ae10(char *obstacle, char *object) {
  i32 flags = *(i32 *)(obstacle + 0x94);
  if ((flags & 1) &&
      *(u8 *)(*(char **)(*(char **)(object + 0x54) + 0x24) + 0x22b) != 5) {
    return 1;
  }
  if ((flags & 2) &&
      *(void (**)(void *))(*(char **)(object + 0x54) + 0x18) != FUN_004d8380) {
    return 1;
  }
  return 0;
}

void Unk_0048aea0(void *world, void *obstacle);
void Unk_00401b7c(void *world, void *obstacle);

extern void (*g_unk00ab06d8)(void *world, void *obstacle);
extern void (*g_unk00ab06e4)(void *world, void *obstacle);

void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);
f32 FUN_0068fd60(f32 base, f32 exponent);
void FUN_005d4480(struct FancyView_005d4480 *v, struct nuvec_s *pos, f32 scale);
extern char *WORLD;
extern f32 AreaPickupScale;
extern const f32 g_unk00960c94;
extern i8 g_unk009ce749;

// FUNCTION: LEGOBATMAN 0x0048af80
void Unk0048af80(void *unused, char *obj) {
  if ((*(u8 *)(obj + 0x94) & 2) && (*(u8 *)(obj + 0xc8) & 1) &&
      *(i32 *)(*(char **)(obj + 0x34) + 0x18) != 2 &&
      !(*(u8 *)(obj + 0x98) & 1)) {
    Transform_DrawTarget(g_unk009ce749, 0, (nuvec_s *)(obj + 0x28),
                         (f32)(*(f32 *)(obj + 0x6c) * (f64)1.4f), 0.4f);
  }
  if ((*(u8 *)(obj + 0x94) & 0x10) && (*(u8 *)(obj + 0xc8) & 1) &&
      *(i32 *)(*(char **)(obj + 0x34) + 0x18) != 2) {
    u32 pos[3];
    pos[0] = *(u32 *)(obj + 0x28);
    pos[1] = *(u32 *)(obj + 0x2c);
    pos[2] = *(u32 *)(obj + 0x30);
    f64 scale = *(char **)(WORLD + 0x130) != 0
                    ? *(f32 *)(*(char **)(WORLD + 0x130) + 0xb8)
                    : AreaPickupScale;
    char *m = (char *)AddGameMessage(g_unk00936e70, (nuvec_s *)pos,
                                     scale * g_unk00960c94, 0, 0.0f, 0, 0x7f,
                                     0xff, 0x10c7, 0.0f);
    if (m != 0) {
      *(void **)(m + 0x110) = (void *)FUN_005d4480;
      *(u8 *)(m + 0xf4) = 0;
      *(u8 *)(m + 0xf5) = 0x7f;
      *(u8 *)(m + 0xf6) = 0xff;
      *(u8 *)(m + 0xf7) =
          (u8)(FUN_0068fd60(0.75f, 1.0f) *
               ((g_unk00a96078 * (f64)0.2f + (f64)0.8f) * 128.0));
    }
  }
  *(u32 *)(obj + 0x98) = 0;
}

// FUNCTION: LEGOBATMAN 0x0048b190
void InitObstacleCallbacks(void) {
  g_unk00ab06d8 = Unk_0048aea0;
  g_unk00ab06e4 = Unk_00401b7c;
}
