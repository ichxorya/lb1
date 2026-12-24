// gameapi/unk_006334f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "gameapi_types.h"
#include "gizmo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00633670
static void NuMtxSetRotationYInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00633710
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x006337e0
static void NuMtxRotateZInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x006334f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00633590
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006335a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006335c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// from saga-pc legoapi/gizmopickups.cpp (PickupSetRotationX)
// FUNCTION: LEGOBATMAN 0x006335e0
static void PickupSetRotationX(f32 *matrix, i32 angle) {
  f32 cosine = NuCosApprox(angle);
  f32 sine = NuSinApprox(angle);
  NuVec4Copy(&matrix[0], &((f32 *)&vumtx_identity)[0]);
  matrix[4] = 0.0f;
  matrix[5] = cosine;
  matrix[6] = sine;
  matrix[7] = 0.0f;
  matrix[8] = 0.0f;
  matrix[9] = -sine;
  matrix[10] = cosine;
  matrix[11] = 0.0f;
  NuVec4Copy(&matrix[12], &((f32 *)&vumtx_identity)[12]);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006334f0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_006334f0(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_006334f0(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// GizmoPickup gizmo callbacks (Mac GizmoPickups_* / GizmoPickup_*), named by
// their RegisterGizmo 0x636d40 slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZMOPICKUPPROGRESS_s {
  u32 collected[16]; // 0x00
  u32 enabled[16];   // 0x40
  u32 visible[16];   // 0x80
  u32 activated[16]; // 0xc0
} GIZMOPICKUPPROGRESS;

// GLOBAL: LEGOBATMAN 0x00965300
extern char *GizmoPickup_OutputName;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

struct GIZMOPICKUPSYS_s;

// FUNCTION: LEGOBATMAN 0x006338b0
void Unk_006338b0(GIZMOPICKUPSYS_s *value) { GizmoPickupSys = value; }

// FUNCTION: LEGOBATMAN 0x006338c0
GIZMOPICKUPSYS_s *GetGizmoPickupSys() { return GizmoPickupSys; }

struct PickV2 {
  char pad0[0x7c];
  u32 flags;
};
struct PickV1 {
  char pad0[0x64];
  u32 flags;
};
struct PickV {
  char pad0[0x12c];
  PickV1 *a;
  PickV2 *b;
};
extern i32 g_unk00acd810;
// FUNCTION: LEGOBATMAN 0x006338d0
i32 FUN_006338d0(PickV *o) {
  if (o->a->flags & 0x80000)
    return 1;
  if (o->b) {
    u32 f = o->b->flags;
    if (f & 0x200100)
      return 1;
    if (g_unk00acd810 && (f & 1))
      return 1;
  }
  return 0;
}

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[];
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00aca57c
extern i32 g_unk00aca57c;
// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00ab0848
extern f32 DrawBuildUpTime;
// GLOBAL: LEGOBATMAN 0x009652c8
extern f32 g_unk009652c8;
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00acd9ac
extern i32 (*g_unk00acd9ac)(void);
// GLOBAL: LEGOBATMAN 0x00acd9b0
extern void (*g_unk00acd9b0)(i32 coins, u8 *counts);
// GLOBAL: LEGOBATMAN 0x00acd9b4
extern void (*g_unk00acd9b4)(u8 *counts, nuvec_s *direction, nuvec_s *position,
                             f32 speed, f32 lifetime, f32 scale);

struct PickupValue00633910 {
  i16 icon;
  u16 score;
  char pad4[0x3c - 4];
};
// GLOBAL: LEGOBATMAN 0x0093e358
extern PickupValue00633910 g_unk0093e358[];

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 Arcade_GetMode(u32 *flags);
struct MISSIONDATA *Mission_Active(struct MISSIONSYS *ms);
void PlaySfx(char *name, nuvec_s *position);
i32 qrand(void);
void FUN_005f7f40(nuvec_s *out, nuvec_s *normal, f32 scale);
// The trailing flag is pushed by this caller; the callees never read it.
void FUN_0048e9e0(i32 coins, nuvec_s *position, i32 player, f32 unused,
                  void *owner, i32 random_types, i32 panel);
void FUN_0048d480(void *a, void *b, void *c, f32 d, f32 e, i32 f);
void FUN_0048d2c0(void *a, void *b, f32 c, f32 d, i32 e);
void FUN_0048d870(void *a, void *b, f32 c, f32 d, i32 e);

// FUNCTION: LEGOBATMAN 0x00633910
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel) {
  PickV *world = (PickV *)WorldInfo_CurrentlyActive();
  f32 scale = AreaPickupScale;
  u32 arcade_flags;
  Arcade_GetMode(&arcade_flags);
  if (arcade_flags & 0x10) {
    coins = torpedoes = 0;
  }
  if (world->b) {
    if (world->b->flags & 0x40000) {
      coins = 0;
    }
    if ((world->b->flags & 0x104) == 4) {
      random_types = 0;
    }
  }
  i32 to_panel;
  if (g_unk00aca57c) {
    player_id = qrand() / 32768;
    to_panel = 1;
  } else if (FUN_006338d0(world)) {
    to_panel = 1;
    if (player_id == -1) {
      if (player2) {
        player_id = qrand() / 32768;
      } else if (Player[0] && (*(u32 *)((char *)Player[0] + 0x1fc) & 0x80)) {
        player_id = 0;
      } else {
        player_id = 1;
      }
    }
  } else {
    to_panel = player_id == -1 ? 0 : panel;
  }
  if (ChallengeMode || Mission_Active(NULL)) {
    coins = 0;
  }
  if (speed == 1.0f) {
    speed *= scale;
  }
  u8 counts[32];
  memset(counts, 0, sizeof(counts));
  if (netclient) {
    return;
  }
  i32 remainder = coins % 10;
  if (remainder > 0) {
    coins -= remainder;
  }
  if (coins > 512000) {
    coins = 512000;
  }
  if (coins > 0) {
    PlaySfx("CoinsLand", position);
  }
  i32 remaining = coins;
  if (random_types && g_unk00acd9ac) {
    while (remaining > 0) {
      i32 type;
      i32 score;
      do {
        type = g_unk00acd9ac();
        score = g_unk0093e358[type].score;
      } while (remaining - score < 0);
      ++counts[type];
      remaining -= score;
    }
  } else if (g_unk00acd9b0) {
    g_unk00acd9b0(coins, counts);
  }
  if (player_id != 0 && player_id != 1) {
    player_id = -1;
  }
  nuvec_s velocity;
  if (to_panel) {
    if (coins > 0) {
      DrawBuildUpTime = (f32)(g_unk009652c8 + 1.0);
    }
    FUN_0048e9e0(coins, position, player_id, speed, owner, random_types, 1);
  } else if (g_unk00acd9b4) {
    g_unk00acd9b4(counts, direction, position, speed, lifetime, scale);
  }
  i32 both_players;
  if (hearts > 0 && VehicleArea && Player[0] &&
      (*(u32 *)((char *)Player[0] + 0x1fc) & 0x80) && Player[1] &&
      (*(u32 *)((char *)Player[1] + 0x1fc) & 0x80)) {
    hearts = 2;
    both_players = 1;
  } else {
    both_players = 0;
  }
  for (i32 i = 0; i < hearts; i++) {
    if (to_panel) {
      velocity = v000;
    } else {
      FUN_005f7f40(&velocity, direction, speed);
    }
    GameObject_s *recipient = NULL;
    if (both_players) {
      recipient = i == 0 ? Player[0] : Player[1];
    } else if (owner) {
      recipient = owner;
    } else {
      GameObject_s *eligible[2];
      i32 count = 0;
      if (Player[0] && (*(u32 *)((char *)Player[0] + 0x1fc) & 0x80)) {
        eligible[count++] = Player[0];
      }
      if (Player[1] && (*(u32 *)((char *)Player[1] + 0x1fc) & 0x80)) {
        eligible[count++] = Player[1];
      }
      if (count > 0) {
        recipient = eligible[count == 1 ? 0 : qrand() / 32768];
      }
    }
    FUN_0048d480(recipient, position, &velocity, scale, lifetime, 1);
  }
  for (i32 j = 0; j < torpedoes; j++) {
    FUN_005f7f40(&velocity, direction, speed);
    FUN_0048d2c0(position, &velocity, scale, lifetime, 1);
  }
  if (!FUN_006338d0(world)) {
    for (i32 k = 0; k < powerups; k++) {
      FUN_005f7f40(&velocity, direction, speed);
      FUN_0048d870(position, &velocity, scale, lifetime, 1);
    }
  }
}

void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
struct GIZMOPICKUPSYS_s {
  GIZMOPICKUPTYPE_s *types; // 0x00
  u8 pad4[0x8 - 0x4];
  u16 count; // 0x08
  u8 pada;
  i8 type_b; // 0x0b
  i8 type_c; // 0x0c
  i8 type_d; // 0x0d
  i8 type_e; // 0x0e
};

// GLOBAL: LEGOBATMAN 0x009652e4
extern GIZMOPICKUPSYS_s *GizmoPickupSys;

// FUNCTION: LEGOBATMAN 0x00633e40
static i32 FindPickupTypeIndex(u8 type_code) {
  i32 index;
  for (index = 0; index < GizmoPickupSys->count; ++index) {
    if ((u8)GizmoPickupSys->types[index].code == type_code) {
      return index;
    }
  }
  return 0;
}
// Keeps FindPickupTypeIndex alive and static until its callers are in this
// file.
void Unk_InlineUser_00633e40(u8 *codes, i32 *out) {
  out[0] = FindPickupTypeIndex(codes[0]);
  out[1] = FindPickupTypeIndex(codes[1]);
}
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00633e70
Unk_WorldInfo5220Entry *FUN_00633e70(WORLDINFO_s *world, nuvec_s *position,
                                     f32 *distance_squared) {
  Unk_WorldInfo5220Entry *pickup = world->p5220->list;
  Unk_WorldInfo5220Entry *nearest = NULL;
  f32 best_distance = 1000000000.0f;
  f32 distance;
  i32 index;
  for (index = 0; index < world->p5220->count; ++index, ++pickup) {
    distance = NuVecDistSqr(position, &pickup->position, NULL);
    if (distance < best_distance) {
      best_distance = distance;
      nearest = pickup;
    }
  }
  if (distance_squared != NULL) {
    *distance_squared = best_distance;
  }
  return nearest;
}
struct MISSIONSYS_s;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS_s *MissionSys;
i32 Missions_PickupsOff(MISSIONSYS_s *ms);
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
struct Unk633ef0Cam {
  u8 pad0[0xb8];
  numtx_s *mtx_b8_placeholder;
};
// GLOBAL: LEGOBATMAN 0x0095f624
extern u8 *GameCam;
struct Unk633ef0Bits {
  u16 pad : 4;
  u16 drawn : 1;
  u16 rest : 11;
};
struct Unk633ef0Type { // GIZMOPICKUPTYPE_s
  u8 pad0[0xe];
  u8 flags;           // 0x0e
  u8 disabled;        // 0x0f
  i16 first_model_id; // 0x10
  u8 pad12[2];
  f32 shadow_radius_x; // 0x14
  u8 pad18[0x2e - 0x18];
  i16 overlay_model_id;  // 0x2e
  i16 overlay_model_id2; // 0x30
  u8 pad32[0x3c - 0x32];
};
struct Unk633ef0Level {
  u8 pad0[0xa9];
  u8 intensity; // 0xa9
};
struct Unk633ef0Vec {
  f32 x, y, z;
};
f32 NuFmod(f32 a, f32 b);
void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxMulR(numtx_s *out, numtx_s *a, numtx_s *b);
void NuMtxPreScaleU(numtx_s *m, f32 s);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void FUN_007328a0(f32 *p, f32 r, i32 a, u16 b, u16 c, u16 d);
i32 FUN_0073c990(f32 v);

// from saga-pc legoapi/gizmopickups.cpp (GizmoPickups_DrawList)
// FUNCTION: LEGOBATMAN 0x00633ef0
static void FUN_00633ef0(Unk_WorldInfo5220Entry *pickup, WORLDINFO_s *world,
                         i32 count) {
  i32 index;
  i32 model_index;
  Unk633ef0Type *type;
  f32 matrix[16];
  Unk633ef0Vec shadow_position;
  Unk633ef0Vec scale;
  f32 draw_distance;
  f32 maximum_distance_squared;
  f32 shadow_distance_squared;
  f32 dx;
  f32 dz;
  f32 distance_squared;
  f32 factor;
  if (pickup == NULL || Missions_PickupsOff(MissionSys)) {
    return;
  }
  NuFmod(g_unk00a96028, 0.5f);
  draw_distance = world->p5220->draw_distance;
  if (VehicleArea != 0 && draw_distance < 100.0) {
    draw_distance = 100.0f;
  }
  maximum_distance_squared = draw_distance * draw_distance;
  shadow_distance_squared =
      (f32)((draw_distance * 0.5) * (draw_distance * 0.5));
  for (index = 0; index < count; ++index, ++pickup) {
    if (!(pickup->state & 1)) {
      continue;
    }
    pickup->state &= ~0x10;
    if (!pickup->visible || pickup->collected || !(pickup->state & 0x20) ||
        ((i8)pickup->b24 >= 0 && world->p2ad8[(i8)pickup->b24] == 0)) {
      continue;
    }
    if ((pickup->state & 0x40) && GizmoPickupSys->type_c != -1) {
      type = &((Unk633ef0Type *)GizmoPickupSys->types)[GizmoPickupSys->type_c];
    } else if ((pickup->state & 0x100) && GizmoPickupSys->type_e != -1) {
      type = &((Unk633ef0Type *)GizmoPickupSys->types)[GizmoPickupSys->type_e];
    } else {
      type = &((Unk633ef0Type *)GizmoPickupSys->types)[pickup->type_index];
    }
    if (type->disabled != 0) {
      continue;
    }
    dx = pickup->position.x - *(f32 *)(GameCam + 0x11c);
    dz = pickup->position.z - *(f32 *)(GameCam + 0x124);
    distance_squared = dx * dx + dz * dz;
    if (distance_squared > maximum_distance_squared) {
      continue;
    }
    model_index = type->first_model_id + pickup->b16;
    if (world->lev_objs[model_index].active != 0) {
      if (type->flags & 1) {
        PickupSetRotationX(matrix,
                           (i32)(NuSinApprox(pickup->s26 * 2) * 1820.0));
        NuMtxRotateYInline(matrix, pickup->s26);
        NuMtxTranslate((numtx_s *)matrix, &pickup->position);
      } else if (type->flags & 2) {
        NuMtxSetRotationYInline(matrix, pickup->s26);
        NuMtxTranslate((numtx_s *)matrix, &pickup->position);
      } else {
        NuMtxSetTranslation((numtx_s *)matrix, &pickup->position);
      }
      if (AreaPickupScale != 1.0f) {
        NuMtxPreScaleU((numtx_s *)matrix, AreaPickupScale);
      }
      if (pickup->b15 & 8) {
        ResetShadowMapRendering();
      }
      ((Unk633ef0Bits *)&pickup->state)->drawn =
          NuSpecialDrawAt(&world->lev_objs[model_index].special,
                          (numtx_s *)matrix) != 0;
      if ((pickup->state & 0x10) &&
          (type->overlay_model_id != -1 || type->overlay_model_id2 != -1)) {
        ResetShadowMapRendering();
        scale.x = scale.y = scale.z = AreaPickupScale;
        if (world->lev_objs[type->overlay_model_id].active != 0) {
          NuMtxSetScale((numtx_s *)matrix, (nuvec_s *)&scale);
          NuMtxRotateZInline(
              matrix,
              -(i32)(u16)(i32)(NuFmod(g_unk00a96020, 15.0f) / 15.0 * 65536.0));
          NuMtxMulR((numtx_s *)matrix, (numtx_s *)matrix,
                    (numtx_s *)(GameCam + 0xb8));
          NuMtxTranslate((numtx_s *)matrix, &pickup->position);
          NuSpecialDrawAt(&world->lev_objs[type->overlay_model_id].special,
                          (numtx_s *)matrix);
        }
        if (world->lev_objs[type->overlay_model_id2].active != 0) {
          NuMtxSetScale((numtx_s *)matrix, (nuvec_s *)&scale);
          NuMtxRotateZInline(matrix, (u16)(i32)(NuFmod(g_unk00a96020, 15.0f) /
                                                15.0 * 65536.0));
          NuMtxMulR((numtx_s *)matrix, (numtx_s *)matrix,
                    (numtx_s *)(GameCam + 0xb8));
          NuMtxTranslate((numtx_s *)matrix, &pickup->position);
          NuSpecialDrawAt(&world->lev_objs[type->overlay_model_id2].special,
                          (numtx_s *)matrix);
        }
        EnableShadowMapRendering(0);
      }
      if (pickup->b15 & 8) {
        EnableShadowMapRendering(0);
      }
    }
    if (VehicleArea == 0 && pickup->shadow_y != 2000000.0 &&
        distance_squared < shadow_distance_squared) {
      shadow_position.x = pickup->position.x;
      shadow_position.y = pickup->shadow_y + 0.005f;
      shadow_position.z = pickup->position.z;
      factor = 1.0f - distance_squared / shadow_distance_squared;
      FUN_007328a0(
          (f32 *)&shadow_position, type->shadow_radius_x,
          (i32)(factor * ((Unk633ef0Level *)world->current_level)->intensity),
          pickup->rot_x, 0, pickup->rot_z);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00634420
void FUN_00634420(char *obj) {
  if (obj != 0) {
    if (CUTSTOPGAME == 0 ||
        (*(unsigned char *)(*(char **)(obj + 0x12c) + 0x64) & 0xe0) == 0) {
      EnableShadowMapRendering(0);
      int *p = *(int **)(obj + 0x5220);
      FUN_00633ef0((Unk_WorldInfo5220Entry *)p[0], (WORLDINFO_s *)obj, p[2]);
      FUN_00633ef0((Unk_WorldInfo5220Entry *)(*(int **)(obj + 0x5220))[1],
                   (WORLDINFO_s *)obj, 0x40);
      ResetShadowMapRendering();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00634480
i32 GizmoPickups_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return (u16)world->current_level->max_pickups;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006344a0
void GizmoPickups_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                            void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->p5220->count; i++) {
    Unk_WorldInfo5220Entry *pickup = &world->p5220->list[i];
    if (pickup->b15 & 2)
      AddGizmo(gizmo_sys, type_id, NULL, pickup);
  }
}

// FUNCTION: LEGOBATMAN 0x00634500
char *GizmoPickup_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((Unk_WorldInfo5220Entry *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x00634510
i32 GizmoPickup_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  return ((Unk_WorldInfo5220Entry *)gizmo->object)->collected;
}

// FUNCTION: LEGOBATMAN 0x00634530
char *GizmoPickup_GetOutputName(GIZMO *gizmo, i32 output) {
  return GizmoPickup_OutputName;
}

// FUNCTION: LEGOBATMAN 0x00634540
i32 GizmoPickup_GetNumOutputs(GIZMO *gizmo) { return 1; }

void SuperCounter_ActivateGizmoPickup(GIZMO *gizmo,
                                      Unk_WorldInfo5220Entry *pickup);
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x00634550
void GizmoPickup_Activate(GIZMO *gizmo, i32 active) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (gizmo == NULL)
    return;
  Unk_WorldInfo5220Entry *pickup = (Unk_WorldInfo5220Entry *)gizmo->object;
  pickup->enabled = active != 0;
  if (active) {
    SuperCounter_ActivateGizmoPickup(gizmo, pickup);
    if (pickup->state & 2) {
      pickup->state |= 0x80;
      GIZMOPICKUPSYS_s *sys = GizmoPickupSys;
      i32 type;
      if ((pickup->state & 0x40) && sys->type_c != -1)
        type = sys->type_c;
      else if ((pickup->state & 0x100) && sys->type_e != -1)
        type = sys->type_e;
      else
        type = pickup->type_index;
      GIZMOPICKUPTYPE_s *t = &sys->types[type];
      if (ChallengeMode) {
        if (!(t->flags & 0x20))
          goto done;
      } else if (t->flags & 0x20) {
        goto done;
      }
      if (Mission_Active(NULL) == NULL) {
        if (t->sfx != NULL)
          PlaySfx(t->sfx, &pickup->position);
        if (t->debris != -1)
          AddGameDebris(world->p138, t->debris, &pickup->position);
      }
    done:;
    }
  }
  if (pickup->b17 != 0) {
    Unk_WorldInfo5220Entry *other = world->p5220->list;
    for (i32 i = 0; i < world->p5220->count; i++, other++) {
      if (other->b17 == pickup->b17) {
        u32 on = active & 1;
        other->enabled = on;
        other->visible = on;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006346a0
void *GizmoPickups_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZMOPICKUPPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x006346c0
void GizmoPickups_ClearProgress(void *world, void *progress_ptr) {
  GIZMOPICKUPPROGRESS *progress = (GIZMOPICKUPPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->visible, -1, sizeof(progress->visible));
    memset(progress->enabled, -1, sizeof(progress->enabled));
    memset(progress->collected, 0, sizeof(progress->collected));
    memset(progress->activated, 0, sizeof(progress->activated));
  }
}

// FUNCTION: LEGOBATMAN 0x00634710
void GizmoPickups_StoreProgress(void *world_ptr, void *unused,
                                void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZMOPICKUPPROGRESS *progress = (GIZMOPICKUPPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  memset(progress->visible, -1, sizeof(progress->visible));
  memset(progress->enabled, -1, sizeof(progress->enabled));
  memset(progress->collected, 0, sizeof(progress->collected));
  memset(progress->activated, 0, sizeof(progress->activated));
  if (world == NULL)
    return;
  Unk_WorldInfo5220Entry *pickup = world->p5220->list;
  if (pickup != NULL) {
    for (i32 i = 0; i < world->p5220->count; i++, pickup++) {
      if (i >= 512)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!pickup->visible)
        progress->visible[word] &= ~bit;
      if (!pickup->enabled)
        progress->enabled[word] &= ~bit;
      if (pickup->collected)
        progress->collected[word] |= bit;
      if (pickup->activated)
        progress->activated[word] |= bit;
    }
  }
}

void GizmoPickups_Draw(void *world, void *unused, f32 dt);
void GizmoPickups_Update(void *world, void *unused, f32 dt);

// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *ADataList;
// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;
// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;

// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
// GLOBAL: LEGOBATMAN 0x009652d0
extern f32 AreaPickupGravity;

// FUNCTION: LEGOBATMAN 0x006347e0
static f32 GizmoPickupsAreaScaleUnk006347e0(i32 area) {
  if (area >= 0 && area < AREACOUNT) {
    u32 flags = ADataList[area].flags;
    if (flags & 0x200)
      return 6.0f;
    if (flags & 1) {
      if (BonusArea != 0)
        return 3.0f;
      return 5.0f;
    }
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00634830
static f32 GizmoPickupsAreaGravityUnk00634830(i32 area, i32 level) {
  if (area >= 0 && area < AREACOUNT) {
    u32 flags = ADataList[area].flags;
    if ((flags & 0x200) && !(LDataList[level].flags & 0x400000))
      return 0.0f;
    if (flags & 1)
      return -20.0f;
  }
  return -6.0f;
}

// FUNCTION: LEGOBATMAN 0x00634880
// version is on the stack, area/dist in ecx/edx: version must be the first
// parameter (last, it lands in eax). Mac inlines it; order of the other two
// is unproven.
static void GizmoPickupsFixDrawDistanceUnk00634880(i32 version, i32 area,
                                                   f32 *dist) {
  if (version > 6)
    return;
  if (version <= 5 && *dist < 10.0f)
    *dist = 10.0f;
  if (area >= 0 && area < AREACOUNT && (ADataList[area].flags & 1) &&
      *dist < 100.0)
    *dist = 100.0f;
}

// FUNCTION: LEGOBATMAN 0x006348e0
void GizmoPickups_SetAreaGlobals(WORLDINFO_s *world) {
  if (world->p5220 != NULL) {
    AreaPickupScale = world->p5220->pickup_scale;
    AreaPickupGravity = world->p5220->gravity;
  } else {
    AreaPickupScale = GizmoPickupsAreaScaleUnk006347e0(world->i124);
    AreaPickupGravity =
        GizmoPickupsAreaGravityUnk00634830(world->i124, world->level_idx);
  }
}

// FUNCTION: LEGOBATMAN 0x00634940
void *GizmoPickups_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  world->p5220 = (Unk_WorldInfo5220 *)world->buf104.addr;
  world->buf104.addr += sizeof(Unk_WorldInfo5220);
  memset(world->p5220, 0, sizeof(Unk_WorldInfo5220));
  world->p5220->draw_distance =
      world->area != NULL && (world->area->flags & 1) ? 100.0f : 10.0f;
  f32 scale;
  if (world->i124 >= 0 && world->i124 < AREACOUNT) {
    u32 flags = ADataList[world->i124].flags;
    if (flags & 0x200)
      scale = 6.0f;
    else if (flags & 1)
      scale = BonusArea != 0 ? 3.0f : 5.0f;
    else
      scale = 1.0f;
  } else {
    scale = 1.0f;
  }
  world->p5220->pickup_scale = scale;
  f32 gravity;
  if (world->i124 >= 0 && world->i124 < AREACOUNT) {
    u32 flags = ADataList[world->i124].flags;
    if ((flags & 0x200) && !(LDataList[world->level_idx].flags & 0x400000))
      gravity = 0.0f;
    else if (flags & 1)
      gravity = -20.0f;
    else
      gravity = -6.0f;
  } else {
    gravity = -6.0f;
  }
  world->p5220->gravity = gravity;
  if ((u16)world->current_level->max_pickups > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->p5220->list = (Unk_WorldInfo5220Entry *)world->buf104.addr;
    world->buf104.addr +=
        (u16)world->current_level->max_pickups * sizeof(Unk_WorldInfo5220Entry);
  }
  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  world->p5220->temp_list = (Unk_WorldInfo5220Entry *)world->buf104.addr;
  world->buf104.addr += 0x40 * sizeof(Unk_WorldInfo5220Entry);
  return world->p5220;
}

// FUNCTION: LEGOBATMAN 0x00634af0
void GizmoPickup_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((Unk_WorldInfo5220Entry *)gizmo->object)->visible = visible != 0;
}

struct PICKUPLEVELLIST_s {
  char names[10][8]; // 0x00
  u8 count;          // 0x50
  u8 pad51[3];
};

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)
// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;
// GLOBAL: LEGOBATMAN 0x00aca8fc
extern PICKUPLEVELLIST_s *g_unk00aca8fc;
// GLOBAL: LEGOBATMAN 0x00aca594
extern u8 *g_unk00aca594;

extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *pos);
void *SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO_s *world,
                                        void **pickup);
i32 SuperCounter_AnyCollected(void *counter, WORLDINFO_s *world);

static inline i32 GizmoPickup_FindType(char code) {
  for (i32 i = 0; i < GizmoPickupSys->count; i++) {
    if (GizmoPickupSys->types[i].code == code)
      return i;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00634b20
static void GizmoPickup_Init(WORLDINFO_s *world,
                             Unk_WorldInfo5220Entry *pickup) {
  pickup->type_index = GizmoPickup_FindType(pickup->type_code);
  NewTerrPlatformsOff();
  f32 y = GameShadow(NULL, &pickup->position, g_unk009ca98c, -1);
  pickup->shadow_y = y;
  if (y != 2000000.0) {
    if (pickup->position.y <= y)
      pickup->shadow_y = 2000000.0f;
    else
      FindAnglesZX(&ShadNorm, &pickup->rot_x, &pickup->rot_z);
  }
  pickup->state = (pickup->state & ~0x18) | 7;
  if (GizmoPickupSys->types[pickup->type_index].variants > 0)
    pickup->b16 =
        qrand() /
        (0xffff / GizmoPickupSys->types[pickup->type_index].variants + 1);
  else
    pickup->b16 = 0;
  pickup->b24 = world->scn140 != NULL
                    ? NuPortalWhichRoom(world->scn140, &pickup->position)
                    : -1;
  pickup->s26 = qrand();
  pickup->f28 = 0.0f;
  pickup->state = (pickup->state & ~0x40) | 0x20;
}

// FUNCTION: LEGOBATMAN 0x00634c70
// 2 instructions: type_index/type_d compare loads get edx/ecx swapped.
void GizmoPickups_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  for (i32 i = 0; i < GizmoPickupSys->count; i++) {
    GizmoPickupSys->types[i].f34 =
        GizmoPickupSys->types[i].f1c * GizmoPickupSys->types[i].f14;
    GizmoPickupSys->types[i].f38 =
        GizmoPickupSys->types[i].f1c * GizmoPickupSys->types[i].f18;
  }
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  Unk_WorldInfo5220Entry *pickup = world->p5220->list;
  if (pickup != NULL) {
    GIZMOPICKUPPROGRESS *progress = (GIZMOPICKUPPROGRESS *)progress_ptr;
    for (i32 i = 0; i < world->p5220->count; i++, pickup++) {
      i8 value27;
      GizmoPickup_Init(world, pickup);
      if (progress != NULL && i < 0x200) {
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        pickup->visible = (progress->visible[word] & bit) != 0;
        pickup->enabled = (progress->enabled[word] & bit) != 0;
        pickup->collected = (progress->collected[word] & bit) != 0;
        pickup->activated = (progress->activated[word] & bit) != 0;
        if ((pickup->b15 & 1) && !pickup->activated)
          pickup->state &= ~6;
      } else if (pickup->b15 & 1) {
        pickup->state &= ~6;
      }
      value27 = GizmoPickupSys->type_b;
      if (value27 != -1 && pickup->type_index == value27) {
        if (SuperStory != 0) {
          pickup->state |= 0x40;
        } else if (g_unk00aca8fc != NULL) {
          for (i32 j = 0; j < g_unk00aca8fc[world->level_idx].count; j++) {
            if (NuStrICmp(pickup->name,
                          g_unk00aca8fc[world->level_idx].names[j]) == 0) {
              pickup->state |= 0x40;
              break;
            }
          }
        }
        if (!(pickup->state & 0x40)) {
          void *counter =
              SuperCounter_FindFromNameAndLevel(pickup->name, world, NULL);
          if (counter != NULL && SuperCounter_AnyCollected(counter, world))
            pickup->state |= 0x40;
        }
      }
      if (GizmoPickupSys->type_d != -1 &&
          pickup->type_index == GizmoPickupSys->type_d) {
        if (SuperStory != 0 || (g_unk00aca594 != NULL &&
                                (g_unk00aca594[world->i124 * 12 + 7] & 1)))
          pickup->state |= 0x100;
      }
    }
  }
  if (world->p5220->temp_list != NULL)
    memset(world->p5220->temp_list, 0, 0xb00);
}

// FUNCTION: LEGOBATMAN 0x00634ee0
nuvec_s *GizmoPickup_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((Unk_WorldInfo5220Entry *)gizmo->object)->position;
}

void GizmoPickups_PostLoad(void *a, void *b);

// GLOBAL: LEGOBATMAN 0x009652c4
i32 pickup_gizmotype_id = -1;

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

// FUNCTION: LEGOBATMAN 0x00634ef0
i32 GizmoPickups_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->p5220->count == 0) {
    i32 version = EdFileReadInt();
    world->p5220->count = EdFileReadInt();
    if (version >= 3)
      world->p5220->f10 = EdFileReadInt();
    if (version >= 5) {
      world->p5220->draw_distance = EdFileReadFloat();
      world->p5220->pickup_scale = EdFileReadFloat();
      if (version == 5)
        world->p5220->pickup_scale =
            GizmoPickupsAreaScaleUnk006347e0(world->i124);
    } else {
      world->p5220->pickup_scale = 1.0f;
    }
    GizmoPickupsFixDrawDistanceUnk00634880(version, world->i124,
                                           &world->p5220->draw_distance);
    world->p5220->gravity =
        GizmoPickupsAreaGravityUnk00634830(world->i124, world->level_idx);
    Unk_WorldInfo5220Entry *pickup = world->p5220->list;
    for (i32 i = 0; i < world->p5220->count; i++, pickup++) {
      EdFileRead(pickup->name, 8);
      EdFileReadNuVec(&pickup->position);
      pickup->type_code = EdFileReadChar();
      if (version >= 2)
        pickup->b15 = EdFileReadChar();
      if (version >= 4)
        pickup->b17 = EdFileReadChar();
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00636d40
ADDGIZMOTYPE *GizmoPickups_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x009653c0
  static char *name = "GizmoPickup";
  // GLOBAL: LEGOBATMAN 0x00acd9d0
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZMOPICKUPPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizmoPickups_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizmoPickups_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = GizmoPickups_Update;
  addtype.fns.draw_fn = GizmoPickups_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoPickup_GetGizmoName;
  addtype.fns.get_output_fn = GizmoPickup_GetOutput;
  addtype.fns.get_output_name_fn = GizmoPickup_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoPickup_GetNumOutputs;
  addtype.fns.activate_fn = GizmoPickup_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = GizmoPickup_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoPickup_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = GizmoPickups_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizmoPickups_ClearProgress;
  addtype.fns.store_progress_fn = GizmoPickups_StoreProgress;
  addtype.fns.reset_fn = GizmoPickups_Reset;
  addtype.fns.reserve_buffer_space_fn = GizmoPickups_ReserveBufferSpace;
  addtype.fns.load_fn = GizmoPickups_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizmoPickups_PostLoad;
  addtype.fns.add_level_sfx_fn = NULL;
  pickup_gizmotype_id = type_id;
  return &addtype;
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006337e0(f32 *v, i32 i) {
  NuMtxRotateZInline(v + 16, i);
}
