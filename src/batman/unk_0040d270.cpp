// batman/unk_0040d270.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/anim_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"

// FUNCTION: LEGOBATMAN 0x0040d270
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0040d290
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0040d2e0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x0040d320
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x0040d4b0
static __declspec(noinline) u16 NuACos(f32 cos) {
  return (u16)(0x4000 - NuASin(cos));
}

// Keeps NuACos alive and static until its callers are in this file.
u16 Unk_InlineUser_0040d4b0(f32 a) { return NuACos(a); }

// FUNCTION: LEGOBATMAN 0x0040d4e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0040d5a0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0040d5c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0040d270(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_0040d320(f32 a) { return NuASin(a); }

extern i16 g_unk009363c0;
extern i16 g_unk009364e4;

struct Unk0040e190Inner {
  char pad0[0x208];
  i8 v208;
  char pad1[0x219 - 0x209];
  i8 v219;
};
struct Unk0040e190Ref {
  char pad0[0x24];
  Unk0040e190Inner *inner;
};
struct Unk0040e190Slots {
  char pad0[0x14];
  i32 slots[1];
};
struct Unk0040e190Obj {
  char pad0[0x50];
  Unk0040e190Slots *slots;
  Unk0040e190Ref *ref;
  char pad1[0x9db - 0x58];
  u8 type;
};

struct Slot40d5f0 {
  i32 id;
  char pad4[0x14 - 4];
};

struct Group40d5f0 {
  Slot40d5f0 slots[19];
  char pad17c[0x188 - 0x17c];
  u8 count;
  char pad189[0x190 - 0x189];
};

extern Group40d5f0 DAT_009be678[8];

// FUNCTION: LEGOBATMAN 0x0040d5f0
static i32 FUN_0040d5f0(Group40d5f0 *g, i32 id) {
  i32 n;
  if (g != 0) {
    n = 1;
  } else {
    g = DAT_009be678;
    n = 8;
  }
  for (i32 i = 0; i < n; i++, g = (Group40d5f0 *)((char *)g + 0x190)) {
    for (i32 j = 0; j < g->count; j++) {
      if (g->slots[j].id == id) {
        return 1;
      }
    }
  }
  return 0;
}

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
// GLOBAL: LEGOBATMAN 0x00937300
extern CHEAT_s g_unk00937300;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00a96024
extern f32 g_unk00a96024;

struct Slot40d670 {
  void *object;
  u8 type;
  u8 lost;
  u8 pad6[0x14 - 6];
};

struct Batarang40d670 {
  Slot40d670 slots[18];
  u8 pad168[0x170 - 0x168];
  f32 f170;
  u8 pad174[0x188 - 0x174];
  u8 count;
};

// FUNCTION: LEGOBATMAN 0x0040d670
static i32 FUN_0040d670(Batarang40d670 *b, void *selected, i32 type) {
  i32 limit = 5;
  if (selected == 0)
    return 0;
  if (Cheat_IsOn(&g_unk00937300))
    limit = 10;
  if (b->count >= limit) {
    if ((i32)(g_unk00a96020 / (f64)0.2f) == (i32)(g_unk00a96024 / (f64)0.2f))
      return 1;
    for (i32 i = 0; i < b->count - 1; i++)
      b->slots[i] = b->slots[i + 1];
    b->count--;
  }
  b->slots[b->count].object = selected;
  b->slots[b->count].type = (u8)type;
  b->slots[b->count].lost = 0;
  b->count++;
  b->f170 = g_unk00a96020;
  return 2;
}

struct Unk40f6a0V {
  f32 x, y, z;
};
extern "C" f32 NuVecDistSqr(Unk40f6a0V *a, Unk40f6a0V *b, Unk40f6a0V *d);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);

typedef struct DETONATOR_s {
  nuvec_s pos;  // 0x00
  nuvec_s v0c;  // 0x0c
  f32 screen_x; // 0x18
  f32 screen_y; // 0x1c
  u8 pad20[0x29 - 0x20];
  u8 flags; // 0x29
  u8 pad2a[0x30 - 0x2a];
  f32 timer; // 0x30
  u8 pad34[0x60 - 0x34];
} DETONATOR_s;
DETONATOR_s *DetonatorSys_GetList(int *count);

struct Ctx40d7a0Inner {
  u8 pad0[0x14c];
  u32 pad_bits : 17;
  u32 any_side : 1;
};
struct Blowup40d7a0 {
  u8 pad0[0x4c];
  f32 screen_x; // 0x4c
  f32 screen_y; // 0x50
  u8 pad54[4];
  nuvec_s mid; // 0x58
  u8 pad64[0xa0 - 0x64];
  u32 status; // 0xa0
  u8 ba4;     // 0xa4
  u8 pada5[0x10e - 0xa5];
  i16 platform; // 0x10e
  u8 pad110[0x123 - 0x110];
  u8 b123; // 0x123
  u8 pad124[0x12c - 0x124];
};
struct Level40d7a0 {
  u8 pad0[0x7c];
  u8 b7c;
};
struct World40d7a0 {
  u8 pad0[0x12c];
  i32 level; // 0x12c
  Level40d7a0 *p130;
  u8 pad134[0x5228 - 0x134];
  i32 blowup_count;      // 0x5228
  u8 pad522c[4];         // 0x522c
  Blowup40d7a0 *blowups; // 0x5230
};

extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;
// GLOBAL: LEGOBATMAN 0x009363b4
extern i16 g_unk009363b4;
// GLOBAL: LEGOBATMAN 0x009363b8
extern i16 g_unk009363b8;
// GLOBAL: LEGOBATMAN 0x00936410
extern i16 g_unk00936410;
// GLOBAL: LEGOBATMAN 0x00936418
extern i16 g_unk00936418;
// GLOBAL: LEGOBATMAN 0x00936420
extern i16 g_unk00936420;
// GLOBAL: LEGOBATMAN 0x009ca814
extern i32 g_unk009ca814;
// GLOBAL: LEGOBATMAN 0x009ca870
extern i32 g_unk009ca870;
// GLOBAL: LEGOBATMAN 0x009ca878
extern i32 g_unk009ca878;
// GLOBAL: LEGOBATMAN 0x00851130
extern const f64 g_unk00851130;

// NuFabs through an f32 result, as in saga-pc's batarang.cpp: 12 B more frame.
static __forceinline f32 Unk_Fabs_0040d7a0(f32 f) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}
static __forceinline i32 Unk_WorldFlag_0040d7a0(void) {
  if (WORLD && ((World40d7a0 *)WORLD)->p130 &&
      (((World40d7a0 *)WORLD)->p130->b7c & 0x40))
    return 1;
  return 0;
}
static __forceinline i32 Unk_IsBat_0040d7a0(GameObject_s *o) {
  i32 r;
  if (o->type15b0 == g_unk009363b4 || o->type15b0 == g_unk009363b8)
    r = 1;
  else
    r = 0;
  return r;
}
static __forceinline i32 Unk_IsTarget_0040d7a0(GameObject_s *o) {
  i32 r;
  if (o->type15b0 == g_unk00936418 || o->type15b0 == g_unk00936410 ||
      o->type15b0 == g_unk00936420)
    r = 1;
  else
    r = 0;
  return r;
}
static __forceinline i32 Unk_AnySide_0040d7a0(GameObject_s *o) {
  return ((Ctx40d7a0Inner *)o->p54->p24)->any_side;
}

// STUB: LEGOBATMAN 0x0040d7a0
i32 FUN_0040d7a0(WORLDINFO_s *w, char *obj, i32 automatic) {
  World40d7a0 *world = (World40d7a0 *)w;
  GameObject_s *object = (GameObject_s *)obj;
  nuvec_s delta;
  Batarang40d670 *batarang = *(Batarang40d670 **)(obj + 0x1148);
  i32 selected_type = -1;
  i32 platform = -1;
  nuvec_s forward;
  nuvec_s selected_position;
  nuvec_s origin;
  nuvec_s ray;
  void *selected;
  f32 selected_distance;
  f32 nearest_distance;
  f32 distance;
  GameObject_s *first_object;
  GameObject_s *nearest_object;
  GameObject_s *candidate;
  i32 i;
  NuVecRotateY(&forward, &v001, (u16)object->facing_angle);
  selected = 0;
  selected_distance = 64.0f;
  first_object = 0;
  nearest_object = 0;
  nearest_distance = 16.0f;
  candidate = Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
    if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) ||
        candidate->b257 != 0 || (CInfo[candidate->b9db].flags & 0x8000) ||
        candidate->b254 == 0 || candidate == object || candidate->b24c != -1 ||
        candidate->b9db == 0x3b || candidate->b9db == 0x39 ||
        candidate->b9db == 0x3c)
      continue;
    if (!Unk_AnySide_0040d7a0(candidate) &&
        !(Unk_WorldFlag_0040d7a0() & Unk_IsBat_0040d7a0(object) &
          Unk_IsTarget_0040d7a0(candidate)) &&
        ((object->flags1f8 & 0x10004) ||
         !((candidate->flags1f8 ^ object->flags1f8) & 0x10001)))
      continue;
    if (FUN_0040d5f0((Group40d5f0 *)batarang, (i32)candidate))
      continue;
    if (world->level == g_unk009ca814 && (candidate->flags140c & 0x80000000))
      continue;
    if (world->level == g_unk009ca878 && (candidate->flags140c & 0x80000000))
      continue;
    if (world->level == g_unk009ca870 && (candidate->flags140c & 0x80000000) &&
        candidate->b9db == 0x5b)
      continue;
    if (automatic != 0) {
      distance = NuVecDistSqr((Unk40f6a0V *)&candidate->v80,
                              (Unk40f6a0V *)&object->v80, (Unk40f6a0V *)&delta);
      if (!(delta.x * forward.x + delta.z * forward.z > g_unk00851130))
        continue;
      if (distance < nearest_distance) {
        nearest_distance = distance;
        nearest_object = candidate;
      }
    } else {
      if (Unk_Fabs_0040d7a0(*(f32 *)((char *)candidate + 0x10f0) -
                            *(f32 *)((char *)batarang + 0xe0)) < (f64)0.1f &&
          Unk_Fabs_0040d7a0(*(f32 *)((char *)candidate + 0x10f4) -
                            *(f32 *)((char *)batarang + 0xe4)) < (f64)0.2f &&
          NuVecDistSqr((Unk40f6a0V *)&candidate->v80,
                       (Unk40f6a0V *)&object->v80,
                       (Unk40f6a0V *)&delta) < 64.0f) {
        first_object = candidate;
        break;
      }
    }
  }
  if (nearest_object != 0 && nearest_distance < 64.0f) {
    selected_distance = nearest_distance;
    first_object = nearest_object;
  }
  if (first_object != 0) {
    selected = first_object;
    selected_position.x = first_object->v80.x;
    selected_type = 0;
    platform = -1;
    selected_position.y =
        (f32)((first_object->upper_position.y + first_object->v80.y) * 0.5);
    selected_position.z = first_object->v80.z;
  }
  if (automatic == 0) {
    i32 count;
    DETONATOR_s *detonator = DetonatorSys_GetList(&count);
    if (detonator != 0) {
      for (i = 0; i < count; ++i, ++detonator) {
        if (!(detonator->flags & 1) || !(detonator->flags & 2) ||
            detonator->timer == 0.0f)
          continue;
        if (FUN_0040d5f0((Group40d5f0 *)batarang, (i32)detonator))
          continue;
        if (Unk_Fabs_0040d7a0(detonator->screen_x -
                              *(f32 *)((char *)batarang + 0xe0)) < (f64)0.1f &&
            Unk_Fabs_0040d7a0(detonator->screen_y -
                              *(f32 *)((char *)batarang + 0xe4)) < (f64)0.1f) {
          distance = NuVecDistSqr((Unk40f6a0V *)&detonator->v0c,
                                  (Unk40f6a0V *)&object->v80, 0);
          if (distance < selected_distance) {
            selected_distance = distance;
            selected_position = detonator->v0c;
            selected = detonator;
            selected_type = 1;
            platform = -1;
          }
        }
      }
    }
  }
  Blowup40d7a0 *blowup = 0;
  Blowup40d7a0 *nearest_blowup = 0;
  Blowup40d7a0 *candidate_blowup = world->blowups;
  nearest_distance = 16.0f;
  for (i = 0; i < world->blowup_count; ++i, ++candidate_blowup) {
    // the original tests the object-loop pointer here, not `object`
    if (*(u32 **)((char *)candidate + 0xb94)) {
      if (!((*(u32 **)((char *)candidate + 0xb94))[i >> 5] & (1 << (i & 0x1f))))
        continue;
    } else {
      if ((candidate_blowup->status & 1) ||
          !(candidate_blowup->status & 0x800000) ||
          !(candidate_blowup->status & 0x4000) ||
          !(candidate_blowup->status & 0x8000) || !(candidate_blowup->ba4 & 1))
        continue;
    }
    if (FUN_0040d5f0((Group40d5f0 *)batarang, (i32)candidate_blowup))
      continue;
    if (automatic != 0) {
      distance = NuVecDistSqr((Unk40f6a0V *)&candidate_blowup->mid,
                              (Unk40f6a0V *)&object->v80, (Unk40f6a0V *)&delta);
      if (!(delta.x * forward.x + delta.z * forward.z > g_unk00851130))
        continue;
      if (distance < nearest_distance) {
        nearest_distance = distance;
        nearest_blowup = candidate_blowup;
      }
    } else {
      if (Unk_Fabs_0040d7a0(candidate_blowup->screen_x -
                            *(f32 *)((char *)batarang + 0xe0)) < (f64)0.1f &&
          Unk_Fabs_0040d7a0(candidate_blowup->screen_y -
                            *(f32 *)((char *)batarang + 0xe4)) < (f64)0.1f &&
          NuVecDistSqr((Unk40f6a0V *)&candidate_blowup->mid,
                       (Unk40f6a0V *)&object->v80,
                       (Unk40f6a0V *)&delta) < selected_distance) {
        blowup = candidate_blowup;
        break;
      }
    }
  }
  if (nearest_blowup != 0 && nearest_distance < selected_distance) {
    blowup = nearest_blowup;
  }
  if (blowup != 0) {
    selected_position = blowup->mid;
    selected = blowup;
    selected_type = 2;
    platform = blowup->platform;
  }
  if (selected != 0) {
    if (!(selected_type == 2 && (((Blowup40d7a0 *)selected)->b123 & 1))) {
      origin.x = object->v80.x;
      origin.y = (f32)((object->upper_position.y + object->v80.y) * 0.5);
      origin.z = object->v80.z;
      NuVecSub(&ray, &selected_position, &origin);
      if (NewRayCastScaleYMask(&origin, &ray, 0.0f, 1.0f, 0, 0x1f) != 0 &&
          (platform == -1 || TerrainPlatId() != platform))
        return 0;
      if (selected_type == -1)
        return 0;
    }
    if (FUN_0040d670(batarang, selected, selected_type) == 2)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0040e190
i32 Unk_SelectIndex_0040e190(Unk0040e190Obj *obj) {
  Unk0040e190Inner *inner = obj->ref->inner;
  i32 i = inner->v208;
  if ((obj->type == 0x6b || obj->type == 0x6c || obj->type == 0x46) &&
      i != -1 && obj->slots->slots[i] != 0) {
    return i;
  }
  return inner->v219;
}

struct BatarangSlot40e1e0 {
  nuvec_s *object;
  u8 type;
  u8 lost;
  char pad6[2];
  nuvec_s fallback;
};
struct BatarangView40e1e0 {
  union {
    BatarangSlot40e1e0 slots[10];
    struct {
      char pad0[0xc8];
      nuvec_s position;
      nuvec_s velocity;
    } state;
  };
  char pade0[0x164 - 0xe0];
  char *owner;
  char pad168[0x16c - 0x168];
  f32 flightTime;
  char pad170[0x188 - 0x170];
  u8 count;
  u8 inFlight;
  u8 currentTarget;
};

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00937320;
extern WORLDINFO_s *WORLD;
void HitRumble(char *object);
void Hint_SetComplete(i32 id);
i32 FUN_0040d7a0(WORLDINFO_s *w, char *obj, i32 a);

// FUNCTION: LEGOBATMAN 0x0040e1e0
void FUN_0040e1e0(char *object, i32 mode) {
  (*(BatarangView40e1e0 **)(object + 0x1148))->owner = object;
  (*(BatarangView40e1e0 **)(object + 0x1148))->inFlight = 1;
  (*(BatarangView40e1e0 **)(object + 0x1148))->currentTarget = 0;
  (*(BatarangView40e1e0 **)(object + 0x1148))->flightTime = 0.0f;
  f32 scale = Cheat_IsOn(&g_unk00937320) ? 2.0f : 1.0f;
  (*(BatarangView40e1e0 **)(object + 0x1148))->state.velocity.x =
      (f32)(NuSinApprox(*(u16 *)(object + 0x5a)) * 4.0 * scale);
  (*(BatarangView40e1e0 **)(object + 0x1148))->state.velocity.y =
      (f32)(*(f32 *)(object + 0x6c) * 0.5);
  (*(BatarangView40e1e0 **)(object + 0x1148))->state.velocity.z =
      (f32)(NuSinApprox(*(u16 *)(object + 0x5a) + 0x4000) * 4.0 * scale);
  HitRumble(object);
  Hint_SetComplete(0x19b);
  (*(BatarangView40e1e0 **)(object + 0x1148))->state.position =
      *(nuvec_s *)(object + 0x80);
  if (*(u8 *)(object + 0x1310) & 0x20) {
    i32 i = Unk_SelectIndex_0040e190((Unk0040e190Obj *)object);
    if (i != -1 &&
        ((Unk0040e190Slots *)*(char **)(object + 0x50))->slots[i] != 0) {
      (*(BatarangView40e1e0 **)(object + 0x1148))->state.position =
          *(nuvec_s *)(object + 0xbc8 + i * 0x40);
    }
  }
  if ((*(BatarangView40e1e0 **)(object + 0x1148))->count == 0 && mode == 2) {
    FUN_0040d7a0(WORLD, object, 1);
    if ((*(BatarangView40e1e0 **)(object + 0x1148))->count == 0) {
      (*(BatarangView40e1e0 **)(object + 0x1148))
          ->slots[(*(BatarangView40e1e0 **)(object + 0x1148))->count]
          .fallback.x = (f32)(NuSinApprox(*(u16 *)(object + 0x5a)) * 2.0 +
                              *(f32 *)(object + 0x80));
      (*(BatarangView40e1e0 **)(object + 0x1148))
          ->slots[(*(BatarangView40e1e0 **)(object + 0x1148))->count]
          .fallback.y = *(f32 *)(object + 0x84);
      (*(BatarangView40e1e0 **)(object + 0x1148))
          ->slots[(*(BatarangView40e1e0 **)(object + 0x1148))->count]
          .fallback.z =
          (f32)(NuSinApprox(*(u16 *)(object + 0x5a) + 0x4000) * 2.0 +
                *(f32 *)(object + 0x88));
      BatarangView40e1e0 *b = *(BatarangView40e1e0 **)(object + 0x1148);
      b->slots[b->count].object = &b->slots[b->count].fallback;
      b = *(BatarangView40e1e0 **)(object + 0x1148);
      b->slots[b->count].type = 3;
      b = *(BatarangView40e1e0 **)(object + 0x1148);
      b->slots[b->count].lost = 0;
      (*(BatarangView40e1e0 **)(object + 0x1148))->count++;
    }
  }
}

struct nuvec_s40eee0 {
  f32 x, y, z;
};
struct Unk0040eee0Obj {
  char pad0[0x158];
  nuvec_s40eee0 vec;
  char pad164[4];
  f32 timer;
  char pad16c[0x18c - 0x16c];
  u8 flags;
};
extern nuvec_s40eee0 v000;
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00851048
extern const f64 g_unk00851048;

extern u32 g_unk00ab0570;
extern u32 g_unk00ab0574;
void NuCameraTransformScreenClip(f32 *screen, f32 *world, i32 count,
                                 void *clip);

struct Vec3_40e510 {
  f32 x, y, z;
};
struct Unk40e510Slot {
  char *ptr;
  u8 kind;
  u8 f5;
  char pad6[14];
};
struct Unk40e510Inner {
  char pad0[0x50];
  char **f50;
  char pad54[0x2c];
  Vec3_40e510 pos80;
  char pad8c[0xbc8 - 0x8c];
  Vec3_40e510 vecs[1];
};
struct Unk40e510 {
  Unk40e510Slot slots[1];
  char pad14[0x164 - 0x14];
  Unk40e510Inner *f164;
  char pad168[0x188 - 0x168];
  u8 f188;
  u8 f189;
};
i32 FUN_0040e190(Unk40e510Inner *p);

// FUNCTION: LEGOBATMAN 0x0040e510
static i32 FUN_0040e510(Unk40e510 *o, i32 idx, Vec3_40e510 *out) {
  if (o->f189 != 0 && o->f188 > 0 && idx == o->f188) {
    *out = o->f164->pos80;
    if (*(u8 *)((char *)o->f164 + 0x1310) & 0x20) {
      Unk40e510Inner *p = o->f164;
      i32 joint = FUN_0040e190(p);
      if (joint != -1 && *(i32 *)(p->f50 + joint + 5) != 0) {
        *out = *(Vec3_40e510 *)((char *)p + 0xbc8 + joint * 64);
      }
    }
    return 1;
  }
  if (idx >= o->f188) {
    return 0;
  }
  Unk40e510Slot *target = &o->slots[idx];
  if (target->f5 != 0) {
    return 0;
  }
  if (target->kind == 0) {
    *out = *(Vec3_40e510 *)(target->ptr + 0x80);
    return 1;
  }
  if (target->kind == 1) {
    *out = *(Vec3_40e510 *)(target->ptr + 0xc);
    return 1;
  }
  if (target->kind == 2) {
    *out = *(Vec3_40e510 *)(target->ptr + 0x58);
    return 1;
  }
  if (target->kind == 3) {
    *out = *(Vec3_40e510 *)target->ptr;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0040e630
static void FUN_0040e630(char *p) {
  p[0x189] = 0;
  p[0x188] = 0;
  *(i32 *)(p + 0x164) = 0;
  *(i16 *)(p + 0x184) = 0x1f;
  *(i16 *)(p + 0x186) = 0x20;
  *(i32 *)(p + 0x174) = 0;
}

// Keeps FUN_0040e630 static, out of line and in its register convention.
void Unk_InlineUser_0040e630(char *a, char *b) {
  FUN_0040e630(a);
  FUN_0040e630(b);
}

// FUNCTION: LEGOBATMAN 0x0040e670
static void FUN_0040e670(char *obj) {
  char *p = *(char **)(obj + 0x1148);
  *(f32 *)(p + 0xe0) = *(f32 *)(obj + 0x10f0);
  *(f32 *)(*(char **)(obj + 0x1148) + 0xe4) = *(f32 *)(obj + 0x10f4);
  *(f32 *)(*(char **)(obj + 0x1148) + 0xe8) = 1.0f;
  if (*(u8 *)(obj + 0x1310) & 0x20) {
    char *q = *(char **)(*(char **)(obj + 0x54) + 0x24);
    u8 c = *(u8 *)(obj + 0x9db);
    i32 idx = *(signed char *)(q + 0x208);
    if ((c == 0x6b || c == 0x6c || c == 0x46) && idx != -1 &&
        (*(i32 **)(obj + 0x50))[5 + idx] != 0) {
    } else {
      idx = *(signed char *)(q + 0x219);
    }
    if (idx != -1 && (*(i32 **)(obj + 0x50))[5 + idx] != 0) {
      NuCameraTransformScreenClip((f32 *)(*(char **)(obj + 0x1148) + 0xe0),
                                  (f32 *)(obj + 0xbc8 + idx * 64), 1, 0);
      *(f32 *)(*(char **)(obj + 0x1148) + 0xe8) = 1.0f;
    }
  }
  u32 *d = (u32 *)(*(char **)(obj + 0x1148) + 0x14c);
  d[0] = *(u32 *)&v000;
  d[1] = g_unk00ab0570;
  d[2] = g_unk00ab0574;
}

// FUNCTION: LEGOBATMAN 0x0040e790
i32 FUN_0040e790(char *obj) {
  char *p = *(char **)(obj + 0x1148);
  if (p != 0 && p[0x189] == 0) {
    return 1;
  }
  return 0;
}

struct Unk0040e990Ent {
  i32 f0;
  char pad4[0xc];
  i32 f10;
  char pad14[0xc];
  i16 f20;
  i16 f22;
  u8 f24;
  u8 f25;
  char pad26[0x190 - 0x26];
};
extern Unk0040e990Ent g_unk009be7dc[8];

extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
struct ANIMPACKET_s;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

// FUNCTION: LEGOBATMAN 0x0040e7c0
void FUN_0040e7c0(char *o) {
  ResetAnimPacket((ANIMPACKET_s *)(o + 8), -1);
  *(u8 *)(o + 0x9db) = 0x5e;
  *(i16 *)(o + 0x9d0) = 0xb3;
  *(f32 *)(o + 0x98c) = AnimDuration(*(i16 *)(o + 0x15b0), 0xb3, 0.0f, 0.0f, 1);
}

// FUNCTION: LEGOBATMAN 0x0040e830
void FUN_0040e830(char *o) {
  *(u32 *)(o + 0x9e4) &= 0xfffdffff;
  *(u8 *)(o + 0x9d9) = 1;
  if (*(char *)(o + 0x9db) == 0x4d) {
    *(i16 *)(o + 0x9d0) = 0x65;
  }
  if (*(char *)(o + 0x9db) == 0x6b &&
      *(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) + 0x574) != 0) {
    *(i16 *)(o + 0x9d0) = 0x15d;
  }
  if (*(char *)(o + 0x9db) == 0x6e &&
      *(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) + 0x588) != 0) {
    *(i16 *)(o + 0x9d0) = 0x162;
  }
  *(f32 *)(o + 0x998) =
      AnimDuration(*(i16 *)(o + 0x15b0), *(i16 *)(o + 0x9d0), 0.0f, 0.0f, 1);
  if (*(f32 *)(o + 0x998) <= 0.0f) {
    *(f32 *)(o + 0x998) = 0.5f;
  }
  *(u32 *)(o + 0x9e4) &= 0xffffffbf;
  *(f32 *)(o + 0x98c) = 0.0f;
  i32 anim = *(i16 *)(o + 0x9d0);
  if (*(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) + anim * 4) != 0 &&
      AnimListFrame(*(CHARACTERMODEL_s **)(o + 0x50), anim, 0) == 0.0f) {
    *(u32 *)(o + 0x9e4) &= 0xffffffbf;
  } else {
    *(u32 *)(o + 0x9e4) |= 0x40;
    *(u8 *)(o + 0x1326) = 1;
  }
  GameAudio_PlaySfx(0x7c, o + 0x80, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x0040e990
void Unk_0040e990(void) {
  g_unk009be7dc[0].f25 = 0;
  g_unk009be7dc[0].f24 = 0;
  g_unk009be7dc[0].f0 = 0;
  g_unk009be7dc[0].f20 = 0x1f;
  g_unk009be7dc[0].f22 = 0x20;
  g_unk009be7dc[0].f10 = 0;
  g_unk009be7dc[1].f25 = 0;
  g_unk009be7dc[1].f24 = 0;
  g_unk009be7dc[1].f0 = 0;
  g_unk009be7dc[1].f20 = 0x1f;
  g_unk009be7dc[1].f22 = 0x20;
  g_unk009be7dc[1].f10 = 0;
  g_unk009be7dc[2].f25 = 0;
  g_unk009be7dc[2].f24 = 0;
  g_unk009be7dc[2].f0 = 0;
  g_unk009be7dc[2].f20 = 0x1f;
  g_unk009be7dc[2].f22 = 0x20;
  g_unk009be7dc[2].f10 = 0;
  g_unk009be7dc[3].f25 = 0;
  g_unk009be7dc[3].f24 = 0;
  g_unk009be7dc[3].f0 = 0;
  g_unk009be7dc[3].f20 = 0x1f;
  g_unk009be7dc[3].f22 = 0x20;
  g_unk009be7dc[3].f10 = 0;
  g_unk009be7dc[4].f25 = 0;
  g_unk009be7dc[4].f24 = 0;
  g_unk009be7dc[4].f0 = 0;
  g_unk009be7dc[4].f20 = 0x1f;
  g_unk009be7dc[4].f22 = 0x20;
  g_unk009be7dc[4].f10 = 0;
  g_unk009be7dc[5].f25 = 0;
  g_unk009be7dc[5].f24 = 0;
  g_unk009be7dc[5].f0 = 0;
  g_unk009be7dc[5].f20 = 0x1f;
  g_unk009be7dc[5].f22 = 0x20;
  g_unk009be7dc[5].f10 = 0;
  g_unk009be7dc[6].f25 = 0;
  g_unk009be7dc[6].f24 = 0;
  g_unk009be7dc[6].f0 = 0;
  g_unk009be7dc[6].f20 = 0x1f;
  g_unk009be7dc[6].f22 = 0x20;
  g_unk009be7dc[6].f10 = 0;
  g_unk009be7dc[7].f25 = 0;
  g_unk009be7dc[7].f24 = 0;
  g_unk009be7dc[7].f0 = 0;
  g_unk009be7dc[7].f20 = 0x1f;
  g_unk009be7dc[7].f22 = 0x20;
  g_unk009be7dc[7].f10 = 0;
}

struct Unk40eb00Eff {
  char pad0[0x370];
  i32 e370;
  char pad374[0x384 - 0x374];
  i32 e384;
};
struct Unk40eb00Mid {
  char pad0[8];
  Unk40eb00Eff *p8;
};
struct Unk40eb00Plr {
  char pad0[0x15b0];
  u16 chr;
};
extern WORLDINFO_s *WORLD;
extern u16 g_unk009363bc;
extern u16 g_unk009364e8;
void _AddVariableShotDebrisEffect(i32 a, i32 b, i32 c, i32 d, i32 e);

// FUNCTION: LEGOBATMAN 0x0040eb00
static void FUN_0040eb00(Unk40eb00Plr *plr, i32 arg) {
  u16 c = plr->chr;
  if (c == g_unk009363bc || c == g_unk009364e8) {
    _AddVariableShotDebrisEffect(((Unk40eb00Mid *)WORLD->p138)->p8->e384, arg,
                                 3, 0, 0);
  } else {
    _AddVariableShotDebrisEffect(((Unk40eb00Mid *)WORLD->p138)->p8->e370, arg,
                                 3, 0, 0);
  }
}

struct numtx_s;
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);
float NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuVecMag(nuvec_s *v);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuMtxSetIdentity(numtx_s *m);
void FUN_006858d0(numtx_s *m, i32 angle, nuvec_s *axis);
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00937320;

struct BatarangRicochet40eb80 {
  char pad0[0xd4];
  nuvec_s velocity;
  char pade0[0x158 - 0xe0];
  nuvec_s normal;
  char pad164[4];
  f32 timer;
  char pad16c[0x18b - 0x16c];
  i8 count;
  u8 flags;
};

// Returns an i16 in the original, as jumping_unk.cpp's Jumping_AcosFromSin.
static __inline i16 BatarangACos(f32 ratio) {
  return 0x4000 - ((i16 (*)(f32))NuASin)(ratio);
}

// FUNCTION: LEGOBATMAN 0x0040eb80
i32 FUN_0040eb80(BatarangRicochet40eb80 *batarang, nuvec_s *normal) {
  if (batarang == 0 || normal == 0) {
    return 0;
  }
  u32 step = Cheat_IsOn(&g_unk00937320) ? 25 : 10;
  if (batarang->count > 4) {
    batarang->flags &= ~1u;
    --batarang->count;
    *(nuvec_s40eee0 *)&batarang->normal = v000;
    return 0;
  }
  batarang->flags |= 1;
  batarang->normal = *normal;
  ++batarang->count;
  batarang->timer = 0.0f;
  nuvec_s original_velocity = batarang->velocity;
  nuvec_s reflected_velocity = batarang->velocity;
  nuvec_s axis;
  NuVecCross(&axis, &batarang->normal, &reflected_velocity);
  NuVecNorm(&axis, &axis);
  f32 rotation[16];
  NuMtxSetIdentity((numtx_s *)rotation);
  f32 magnitudes = NuVecMag(&batarang->normal) * NuVecMag(&reflected_velocity);
  f32 dot = NuVecDot(&batarang->normal, &reflected_velocity);
  f32 cosine = NuFdiv(dot, magnitudes);
  i32 angle = BatarangACos(cosine);
  FUN_006858d0((numtx_s *)rotation, 0x8000 - angle * 2, &axis);
  NuVecMtxRotate(&reflected_velocity, &reflected_velocity, (numtx_s *)rotation);
  f32 speed = NuVecNorm(&original_velocity, &original_velocity);
  NuVecNorm(&reflected_velocity, &reflected_velocity);
  NuVecAdd(&reflected_velocity, &reflected_velocity, &original_velocity);
  NuVecNorm(&reflected_velocity, &reflected_velocity);
  NuVecScale(&reflected_velocity, &reflected_velocity,
             (f32)(speed * (f64)0.8f));
  batarang->velocity.x =
      SeekLinearF(batarang->velocity.x, reflected_velocity.x, (f32)step);
  batarang->velocity.y =
      SeekLinearF(batarang->velocity.y, reflected_velocity.y, (f32)step);
  batarang->velocity.z =
      SeekLinearF(batarang->velocity.z, reflected_velocity.z, (f32)step);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0040eee0
void Unk_0040eee0(Unk0040eee0Obj *o) {
  if (o && (o->flags & 1)) {
    if (o->timer < g_unk00851048) {
      o->timer += FRAMETIME;
    } else {
      o->flags &= 0xfe;
      o->vec = v000;
      o->timer = 0.0f;
    }
  }
}

struct nuvec_s;
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);
struct Unk40ef70Ent {
  void *ptr;
  u8 type;
  char pad5[0x14 - 5];
};

// FUNCTION: LEGOBATMAN 0x0040ef70
static i32 Unk_0040ef70(char *o) {
  nuvec_s tmp2;
  nuvec_s tmp1;
  NuVecScale(&tmp1, (nuvec_s *)(o + 0xd4), FRAMETIME * 2.0f);
  NuVecAdd(&tmp2, (nuvec_s *)(o + 0xc8), &tmp1);
  if (NewRayCastScaleYMask((nuvec_s *)(o + 0xc8), &tmp1, 0.0f, 1.0f, 0, 0x1f)) {
    i32 id = TerrainPlatId();
    if (*(u8 *)(o + 0x189) != 0 && *(u8 *)(o + 0x18a) >= *(u8 *)(o + 0x188))
      return 1;
    Unk40ef70Ent *e = &((Unk40ef70Ent *)o)[*(u8 *)(o + 0x18a)];
    u8 t = e->type;
    if (t == 0 || t == 1)
      return 1;
    if (t == 2)
      return *(i16 *)((char *)e->ptr + 0x10e) != id;
    if (t == 3)
      return 1;
  }
  return 0;
}

void NuMtxSetRotationZ(void *m, i32 a);
void NuMtxRotateY(void *m, i32 a);
void NuMtxPreRotateY(void *m, i32 a);
void NuMtxTranslate(void *m, void *v);
i32 NuSpecialDrawAt(void *sp, void *mtx);
i32 NuSpecialDrawAtAlpha(void *sp, void *mtx, f32 alpha);
extern const f32 g_unk008510a4;

struct Unk40f070Rec {
  char pad0[0xc8];
  NUVEC pos;
  char padd4[0x17c - 0xd4];
  i32 rot;
  u16 ry;
  u16 pry;
  i16 s1;
  i16 s2;
  char pad188[1];
  u8 active;
  char pad18a[0x190 - 0x18a];
};

// FUNCTION: LEGOBATMAN 0x0040f070
void FUN_0040f070(void) {
  f32 mtx[16];
  f32 alpha =
      (f32)(NuSinApprox((i32)((NuFmod(g_unk00a96028, 0.5f) * 2.0f) * 65536.0)) *
                (f64)0.15f +
            (f64)0.85f);
  Unk40f070Rec *r = (Unk40f070Rec *)DAT_009be678;
  for (i32 i = 0; i < 8; i++, r++) {
    if (r->active) {
      NuMtxSetRotationZ(mtx, r->rot);
      NuMtxRotateY(mtx, r->ry);
      NuMtxPreRotateY(mtx, r->pry);
      NuMtxTranslate(mtx, &r->pos);
      if (r->s1 != -1) {
        if (((char *)WORLD->lev_objs)[r->s1 * 16 + 0xe]) {
          NuSpecialDrawAt((char *)WORLD->lev_objs + r->s1 * 16, mtx);
        }
      }
      if (r->s2 != -1) {
        if (((char *)WORLD->lev_objs)[r->s2 * 16 + 0xe]) {
          NuSpecialDrawAtAlpha((char *)WORLD->lev_objs + r->s2 * 16, mtx,
                               alpha);
        }
      }
    }
  }
}

struct Unk40f1e0Slot {
  void *object;
  u8 type;
  u8 lost;
  u8 pad6[2];
  nuvec_s fallback;
};
struct Unk40f1e0Rec { // size 0x190, the DAT_009be678 entries
  Unk40f1e0Slot slots[10];
  u8 padc8[0x164 - 0xc8];
  void *owner;
  u8 pad168[0x174 - 0x168];
  i32 f174;
  u8 pad178[0x184 - 0x178];
  i16 s1;
  i16 s2;
  u8 count;
  u8 inFlight;
  u8 pad18a[0x190 - 0x18a];
};

static __forceinline void Unk_ResetRec_0040f1e0(Unk40f1e0Rec *r) {
  r->inFlight = 0;
  r->count = 0;
  r->owner = 0;
  r->s1 = 0x1f;
  r->s2 = 0x20;
  r->f174 = 0;
}

// from saga-pc legogame/batarang.cpp Batarangs_CheckLostData
// FUNCTION: LEGOBATMAN 0x0040f1e0
void FUN_0040f1e0(void *data) {
  Unk40f1e0Rec *r = (Unk40f1e0Rec *)DAT_009be678;
  for (i32 i = 0; i < 8; ++i, ++r) {
    if (r->owner == data) {
      Unk_ResetRec_0040f1e0(r);
    } else if (r->count > 0) {
      for (i32 j = 0; j < r->count; ++j) {
        if (r->slots[j].object != data) {
          continue;
        }
        if (data == r->owner) {
          Unk_ResetRec_0040f1e0(r);
        } else if (r->inFlight != 0) {
          r->slots[j].lost = 1;
        } else if (*(char *)((char *)r->slots[j].object + 0x9db) == 0x3b) {
          r->slots[j].lost = 1;
        } else {
          for (i32 k = j; k < r->count - 1; ++k) {
            r->slots[k] = r->slots[k + 1];
          }
          --r->count;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040f330
void SelectModeValues(i32 mode, i16 *a, i16 *b) {
  if (mode == g_unk009363c0 || mode == g_unk009364e4) {
    if (a) {
      *a = 0x21;
    }
    if (b) {
      *b = 0x22;
    }
  } else {
    if (a) {
      *a = 0x1f;
    }
    if (b) {
      *b = 0x20;
    }
  }
}

extern char g_unk00851574[];

// FUNCTION: LEGOBATMAN 0x0040f3a0
void Unk0040f3a0(i32 mode, i32 *a, i32 *b, i32 *c, char *name) {
  if (mode == g_unk009363c0 || mode == g_unk009364e4) {
    *a = 0xff;
    *b = 0;
    *c = 0x1f;
    if (name) {
      NuStrCpy(name, g_unk00851574);
    }
  } else {
    *a = 0xff;
    *b = 0xdf;
    *c = 0;
    if (name) {
      NuStrCpy(name, g_unk00851578);
    }
  }
}

struct Obj0040f450 {
  u8 pad0[0xb8c];
  i32 fb8c;
  u8 padb90[4];
  void *fb94;
};

// FUNCTION: LEGOBATMAN 0x0040f450
void FUN_0040f450(Obj0040f450 *o) {
  if (o->fb8c != 0) {
    memset(o->fb94, 0, 0x630);
  }
}

struct Unk40f6a0Obj {
  u8 pad0[0x80];
  Unk40f6a0V pos80;
  u8 pad8c[0x1fc - 0x8c];
  u32 f1fc;
  u8 pad200[0x257 - 0x200];
  u8 f257;
  u8 pad258[0x278 - 0x258];
  u64 f278;
  u8 pad280[0x9a8 - 0x280];
  Unk40f6a0Obj *f9a8;
  u8 pad9ac[0x1144 - 0x9ac];
  i32 f1144;
};
struct Unk40f6a0Sys {
  u8 pad0[0x244];
  char *f244;
};
extern Unk40f6a0Obj *Player[8];
extern Unk40f6a0Obj *player;
extern Unk40f6a0Obj *player2;
extern i32 g_unk009ca7bc;
extern i32 g_unk009ca7c0;
extern "C" char *AISysFindArea(Unk40f6a0Sys *sys, const char *name);
extern "C" f32 NuVecDistSqr(Unk40f6a0V *a, Unk40f6a0V *b, Unk40f6a0V *d);

struct Unk40f480Sys {
  char pad0[0x5228];
  i32 count;
  char pad522c[4];
  char *ents;
};
static inline void SetBit40f480(u32 *m, i32 i) { m[i >> 5] |= 1 << (i & 0x1f); }
static inline void ClearBit40f480(u32 *m, i32 i) {
  m[i >> 5] &= ~(1 << (i & 0x1f));
}
struct Unk40f480Obj {
  char pad0[0x80];
  char pos[12];
  char pad8c[0xb94 - 0x8c];
  u32 *mask;
};
extern f32 g_unk00851344;
extern i32 g_unk00a9606c;
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x0040f480
void Unk_0040f480(Unk40f480Sys *sys, Unk40f480Obj *obj) {
  f32 best = g_unk00851344;
  char *bestEnt = 0;
  i32 bestIdx = -1;
  u32 *mask = obj->mask;
  if (mask != 0) {
    char *e = sys->ents;
    if (e != 0) {
      for (i32 i = 0; i < sys->count; i++, e += 0x12c) {
        if (e[0x123] & 1) {
          SetBit40f480(mask, i);
        } else {
          u32 fl = *(u32 *)(e + 0xa0);
          if (!(fl & 1) && (fl & 0x800000) && (fl & 0x4000)) {
            if ((fl & 0x8000) && (e[0xa4] & 1)) {
              u32 u = obj->mask[i + 0x10];
              f32 v = (f32)u;
              if (v < best) {
                best = v;
                bestEnt = e;
                bestIdx = i;
              }
            }
          } else {
            ClearBit40f480(mask, i);
          }
        }
      }
      if (bestEnt != 0) {
        struct {
          f32 x, y, z;
        } tmp;
        mask[bestIdx + 0x10] = g_unk00a9606c;
        ClearBit40f480(mask, bestIdx);
        NuVecSub((nuvec_s *)&tmp, (nuvec_s *)(bestEnt + 0x58),
                 (nuvec_s *)obj->pos);
        if (!NewRayCastScaleYMask((nuvec_s *)obj->pos, (nuvec_s *)&tmp, 0.0f,
                                  1.0f, 0, 0) ||
            (*(i16 *)(bestEnt + 0x10e) != -1 &&
             TerrainPlatId() == *(i16 *)(bestEnt + 0x10e)))
          SetBit40f480(mask, bestIdx);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040f6a0
i32 Batarang_UpdateHint(void *hint) {
  WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < 8; i++) {
    Unk40f6a0Obj *p = Player[i];
    i32 fl;
    if (p != 0 && (fl = p->f1fc, (fl & 0x80)) && (fl & 0x1000) &&
        p->f257 == 0 && p->f1144 != 0) {
      if ((i32)WORLD->current_level == g_unk009ca7bc ||
          (i32)WORLD->current_level == g_unk009ca7c0) {
        char *area =
            AISysFindArea(((Unk40f6a0Sys *)WORLD->aiSys2bf8), "SniperArea");
        i32 idx = (area - ((Unk40f6a0Sys *)WORLD->aiSys2bf8)->f244) >> 6;
        if (area != 0) {
          if (player != 0 && ((1ULL << idx) & player->f278) != 0) {
            return 1;
          }
          if (player2 != 0 && ((1ULL << idx) & player2->f278) != 0) {
            return 1;
          }
        }
      } else {
        if (p->f9a8 == 0) {
          return 1;
        }
        if (NuVecDistSqr(&p->f9a8->pos80, &p->pos80, 0) > 5.0f) {
          return 1;
        }
      }
    }
  }
  return 0;
}

#include "../nu2api/numath/nuvec.h"
void KeepPointOnScreen(NUVEC *position, NUVEC *velocity);

struct Unk40f840Obj {
  char pad0[0x50];
  char *f50;
  char *f54;
  char pad58[0x98c - 0x58];
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  i16 f9d0;
  char pad9d2[0x9d7 - 0x9d2];
  u8 f9d7;
  char pad9d8;
  u8 f9d9;
  char pad9da;
  char f9db;
  char pad9dc[0x9e4 - 0x9dc];
  u32 f9e4;
  char pad9e8[0x1148 - 0x9e8];
  char *f1148;
  char pad114c[0x15b0 - 0x114c];
  i16 f15b0;
};

// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

// FUNCTION: LEGOBATMAN 0x0040f840
i32 Unk_0040f840(Unk40f840Obj *obj) {
  char t;
  if ((*(u32 *)(*(char **)(obj->f54 + 0x24) + 0x13c) & 0x20000000) == 0) {
    return 0;
  }
  SelectModeValues(obj->f15b0, (i16 *)(obj->f1148 + 0x184),
                   (i16 *)(obj->f1148 + 0x186));
  if (((char *)WORLD->lev_objs)[*(i16 *)(obj->f1148 + 0x184) * 16 + 0xe] != 0) {
    t = obj->f9db;
    if (t == 'F' || t == 'k' || t == 'l') {
      goto A;
    }
    if (t == 'D') {
      goto N;
    }
    if (t == 'n' || t == 'o') {
    A:
      if (t != 'D' && t != 'n' && t != 'o') {
        obj->f9db = 'k';
        goto done;
      }
    N:
      obj->f9db = 'n';
    } else {
      obj->f9db = 'M';
    }
  done:
    if (obj->f9db != 'n' && obj->f9db != 'o') {
      obj->f9d0 = 0x90;
    }
    if (obj->f9db == 'k' && *(i32 *)(*(char **)(obj->f50 + 0xc) + 0x570) != 0) {
      obj->f9d0 = 0x15c;
    }
    if (obj->f9db == 'n' && *(i32 *)(*(char **)(obj->f50 + 0xc) + 0x584) != 0) {
      obj->f9d0 = 0x161;
    }
    obj->f98c = 0.0f;
    obj->f9e4 = (obj->f9e4 & 0xfffffdff) | 0x20000;
    obj->f9d9 = 0;
    obj->f9d7 = 0;
    *(Unk40f840Obj **)(obj->f1148 + 0x164) = obj;
    *(u8 *)(obj->f1148 + 0x188) = 0;
    FUN_0040e670((char *)obj);
    *(i32 *)(obj->f1148 + 0x178) = 0;
    memset(obj->f1148 + 0xec, 0, 0x60);
    KeepPointOnScreen((NUVEC *)(obj->f1148 + 0xe0),
                      (NUVEC *)(obj->f1148 + 0x14c));
    return 1;
  }
  return 0;
}

struct Unk40fa30Msg {
  char *text;
  void *pos;
  u32 pad8;
  f32 scale;
  u32 pad10;
  u8 r, g, b, a;
  u32 flags;
  char pad1c[0x34];
};
extern Unk40fa30Msg AddGameMsg_Default;
f32 FUN_0068fd60(f32 base, f32 exponent);
void AddGameMsg(Unk40fa30Msg *m);
f32 NuVecDistSqr(void *a, void *b, void *d);

// FUNCTION: LEGOBATMAN 0x0040fa30
void Unk0040fa30(char *obj, Unk40fa30Msg *msg, u8 alpha, f32 scale) {
  i32 b, c, a;
  char name[32];
  Unk0040f3a0(*(i16 *)(obj + 0x15b0), &a, &b, &c, name);
  *msg = AddGameMsg_Default;
  msg->scale = scale;
  msg->r = (u8)a;
  msg->g = (u8)b;
  msg->b = (u8)c;
  msg->text = name;
  msg->flags = 0x1080;
  i32 i = *(i32 *)(*(char **)(obj + 0x1148) + 0x178) - 1;
  if (i > 0) {
    i32 j = i * 2;
    do {
      if (NuVecDistSqr(*(char **)(obj + 0x1148) + i * 12 + 0xec,
                       *(char **)(obj + 0x1148) + i * 12 + 0xe0, 0) != 0.0f) {
        msg->pos = *(char **)(obj + 0x1148) + i * 12 + 0xec;
        msg->a = (u8)(FUN_0068fd60(0.75f, (f32)j) *
                      ((g_unk00a96078 * (f64)0.2f + (f64)0.8f) * 128.0));
        AddGameMsg(msg);
      }
      j -= 2;
      i--;
    } while (i > 0);
  }
  msg->pos = *(char **)(obj + 0x1148) + 0xe0;
  msg->a = alpha;
  AddGameMsg(msg);
}

// GLOBAL: LEGOBATMAN 0x00935884
extern i32 g_unk00935884;
// GLOBAL: LEGOBATMAN 0x00935888
extern f32 g_unk00935888;
// GLOBAL: LEGOBATMAN 0x00936e70
extern char *g_unk00936e70;
// GLOBAL: LEGOBATMAN 0x00937300
extern CHEAT_s g_unk00937300;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x009604e4
extern i32 g_unk009604e4;
// GLOBAL: LEGOBATMAN 0x009604f0
extern i32 g_unk009604f0;
i32 FUN_00401064(char *obj);
void FUN_0040101e(WORLDINFO_s *w, char *obj);
void FUN_004019d3(char *obj);
i32 FUN_0040d7a0(WORLDINFO_s *w, char *obj, i32 a);
i32 ObjLandReady(char *obj);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void NewBuzzFrames(void *pad, i32 frames, i32 unused);
i32 FUN_0073c990(f32 v);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 Cheat_IsOn(CHEAT_s *cheat);

#define OB(T, off) (*(T *)(o + (off)))

struct Unk40fc20Msg {
  char *text;
  void *pos;
  u32 pad8;
  f32 scale;
  u32 pad10;
  u8 r, g, b, a;
  u32 flags;
  u32 p1c, p20, p24, p28, p2c, p30, p34, p38, p3c, p40, p44, p48;
  u8 b4c, b4d, b4e;
  u8 b4f;
};

// FUNCTION: LEGOBATMAN 0x0040fc20
void FUN_0040fc20(char *o) {
  i32 i;
  Unk40fc20Msg msg;
  nuvec_s vec;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  f32 amp = 1.0f;
  FUN_0040101e(world, o);
  i8 st = OB(i8, 0x9db);
  if (st == 0x50 || st == 0x6c || st == 0x6f) {
    OB(u32, 0x130c) |= 0x1000000;
    if (OB(f32, 0x1270) >= 0.25f) {
      FUN_00401064(o);
    } else if (AnimPlaying((ANIMPACKET_s *)(o + 8), OB(i16, 0x9d0), 0, 0)) {
      if (*(f32 *)(OB(char *, 0x112c) + 0x28) > 0.0f && OB(u8, 0x9db) == 0x50) {
        OB(u8, 0x9db) = 0xff;
      } else {
        OB(f32, 0x98c) -= FRAMETIME;
        if (OB(f32, 0x98c) <= 0.0f) {
          if (*(u32 *)(OB(char *, 0x112c) + 4) & g_unk0095f72c) {
            if (!FUN_00401064(o)) {
              OB(f32, 0x1270) = 0.0f;
              OB(u8, 0x9db) = 0xff;
            }
          } else if (OB(u8, 0x9db) == 0x6c) {
            OB(u32, 0x9e4) &= 0xfffffdff;
            OB(u8, 0x9d9) = 0;
            OB(u8, 0x9db) = 0x46;
          } else if (OB(u8, 0x9db) == 0x6f) {
            OB(u8, 0x9d9) = 0;
            OB(u8, 0x9db) = 0x44;
          } else {
            OB(u8, 0x9db) = 0xff;
          }
        }
      }
    }
  } else if (st == 0x4d || st == 0x6b || st == 0x6e) {
    if (OB(u8, 0x9d9) == 0) {
      if (OB(f32, 0x98c) <= 0.15f) {
        amp = NuSinApprox(
            (i32)(OB(f32, 0x98c) * 6.666666507720947 * 16384.0 + 49152.0) +
            0x4000);
      }
      if (st != 0x6e ||
          (*(u32 *)(*(char **)(OB(char *, 0x54) + 0x24) + 0x13c) & 0x80000)) {
        OB(u32, 0x130c) |= 0x1000000;
        OB(u32, 0x9e4) |= 0x20000;
        if (*(u32 *)(OB(char *, 0x112c) + 8) & g_unk0095f728) {
          FUN_0040e630(OB(char *, 0x1148));
          OB(u32, 0x130c) &= 0xfeffffff;
          OB(f32, 0x1270) = 0.0f;
          FUN_005cf760(o, 0, -1);
          return;
        }
      }
      i32 hold = (*(u32 *)(OB(char *, 0x112c) + 4) & g_unk0095f72c) ||
                 OB(f32, 0x98c) < 0.3f;
      if (hold) {
        if ((*(i32 **)(OB(char *, 0x50) + 0xc))[OB(i16, 0x9d0)] == 0 ||
            AnimPlaying((ANIMPACKET_s *)(o + 8), OB(i16, 0x9d0), 1, 0)) {
          OB(f32, 0x98c) = OB(f32, 0x98c) + FRAMETIME;
          f32 fx = *(f32 *)(OB(char *, 0x112c) + 0x2c) * 1.25;
          f32 fy = *(f32 *)(OB(char *, 0x112c) + 0x30) * 1.25;
          if (fx != 0.0f || fy != 0.0f) {
            OB(u32, 0x9e4) |= 0x200;
          }
          if ((OB(u32, 0x9e4) & 0x200) && !(OB(f32, 0x98c) < 0.25f)) {
            for (i = *(i32 *)(OB(char *, 0x1148) + 0x178) - 1; i >= 0; i--) {
              if (i < 7) {
                *(nuvec_s *)(OB(char *, 0x1148) + i * 12 + 0xf8) =
                    *(nuvec_s *)(OB(char *, 0x1148) + i * 12 + 0xec);
              }
            }
          } else {
            *(i32 *)(OB(char *, 0x1148) + 0x178) = 0;
          }
          if (!(OB(u32, 0x9e4) & 0x200)) {
            FUN_0040e670(o);
          } else {
            if (OB(f32, 0x98c) < 0.25f) {
              f32 t = OB(f32, 0x98c) * 4.0;
              fx *= t;
              fy *= t;
            }
            *(f32 *)(OB(char *, 0x1148) + 0x14c) =
                SeekValF(*(f32 *)(OB(char *, 0x1148) + 0x14c), fx, 10.0f);
            *(f32 *)(OB(char *, 0x1148) + 0x150) =
                SeekValF(*(f32 *)(OB(char *, 0x1148) + 0x150), fy, 10.0f);
            *(f32 *)(OB(char *, 0x1148) + 0xe0) +=
                *(f32 *)(OB(char *, 0x1148) + 0x14c) * FRAMETIME;
            *(f32 *)(OB(char *, 0x1148) + 0xe4) +=
                *(f32 *)(OB(char *, 0x1148) + 0x150) * FRAMETIME;
          }
          KeepPointOnScreen((NUVEC *)(OB(char *, 0x1148) + 0xe0),
                            (NUVEC *)(OB(char *, 0x1148) + 0x14c));
          if ((OB(u32, 0x9e4) & 0x200) && !(OB(f32, 0x98c) < 0.25f)) {
            *(nuvec_s *)(OB(char *, 0x1148) + 0xec) =
                *(nuvec_s *)(OB(char *, 0x1148) + 0xe0);
            if (*(i32 *)(OB(char *, 0x1148) + 0x178) < 8) {
              *(i32 *)(OB(char *, 0x1148) + 0x178) += 1;
            }
          } else {
            *(i32 *)(OB(char *, 0x1148) + 0x178) = 0;
          }
        }
        if (*(u8 *)(OB(char *, 0x1148) + 0x188) < 5 ||
            (Cheat_IsOn(&g_unk00937300) &&
             *(u8 *)(OB(char *, 0x1148) + 0x188) < 10)) {
          if (FUN_0040d7a0(WORLD, o, 0) && (OB(u32, 0x1fc) & 0x80)) {
            NewBuzzFrames(*(void **)OB(char *, 0x112c), 1, 0);
            GameAudio_PlaySfx(OB(u8, 0x24c) == 1 ? 0x7b : 0x7a, o + 0x80, 0, 0);
          }
        }
        f64 ramp = OB(f32, 0x98c) < 0.25f ? OB(f32, 0x98c) * 4.0 : 1.0f;
        Unk0040fa30(o, (Unk40fa30Msg *)&msg,
                    (u8)(ramp * ((g_unk00a96078 * 0.2f + 0.8f) * 128.0)),
                    amp * 0.5 + 0.5);
        if (g_unk00935884 != 0) {
          msg.text = "[  ]";
          msg.b4f = 0;
        } else {
          msg.text = g_unk00936e70;
          msg.b4f = 4;
        }
        msg.scale = g_unk00935888;
        msg.flags = 0x87;
        msg.a = (u8)((0.8f - g_unk00a96078 * 0.2f) * 128.0);
        for (i = 0; i < *(u8 *)(OB(char *, 0x1148) + 0x188); i++) {
          if (FUN_0040e510((Unk40e510 *)OB(char *, 0x1148), i,
                           (Vec3_40e510 *)&vec)) {
            msg.pos = &vec;
            AddGameMsg((Unk40fa30Msg *)&msg);
          }
        }
      } else {
        if (*(u8 *)(OB(char *, 0x1148) + 0x188) > 0) {
          FUN_004019d3(o);
        } else if (st == g_unk009604e4) {
          OB(u32, 0x9e4) &= 0xfffffdff;
          OB(u8, 0x9db) = 0x46;
        } else if (st == g_unk009604f0) {
          OB(u8, 0x9db) = 0x44;
        } else if (st == 0x4d) {
          OB(u8, 0x9db) = 0xff;
        }
      }
    } else if (OB(u8, 0x9d9) == 1) {
      f32 *anim = 0;
      OB(u32, 0x9e4) &= 0xfffdffff;
      if (*(u32 *)(OB(char *, 0x112c) + 8) & g_unk0095f728) {
        OB(u8, 0x9d7) = 1;
      }
      if (((OB(u32, 0x9e4) >> 6) & 1) && OB(u8, 0x9d7) == 1 &&
          OB(f32, 0x98c) >= 0.2f) {
        FUN_005cf760(o, 0, -1);
        OB(u32, 0x1310) |= 0x8000;
      } else if (((OB(u32, 0x9e4) >> 6) & 1) &&
                 *(f32 *)(OB(char *, 0x112c) + 0x28) > 0.0f &&
                 OB(f32, 0x98c) >= 0.3f && st == 0x4d) {
        OB(u8, 0x9db) = 0xff;
      } else if ((*(i32 **)(OB(char *, 0x50) + 0xc))[OB(i16, 0x9d0)] == 0 ||
                 (anim = AnimPlaying((ANIMPACKET_s *)(o + 8), OB(i16, 0x9d0), 1,
                                     0)) != 0) {
        OB(f32, 0x98c) = OB(f32, 0x98c) + FRAMETIME;
        if (OB(f32, 0x98c) >= OB(f32, 0x998)) {
          if (OB(u8, 0x9db) == 0x4d) {
            OB(u8, 0x9db) = 0xff;
          }
          if (OB(u8, 0x9db) == 0x6b &&
              (*(i32 **)(OB(char *, 0x50) + 0xc))[0xbb] != 0) {
            OB(u32, 0x9e4) &= 0xfffffdff;
            OB(i16, 0x9d0) = 0xbb;
            OB(u8, 0x9db) = 0x46;
            OB(u8, 0x9d9) = 0;
          } else if (OB(u8, 0x9db) == 0x6e &&
                     (*(i32 **)(OB(char *, 0x50) + 0xc))[0xbb] != 0) {
            OB(i16, 0x9d0) = 0x88;
            OB(u8, 0x9db) = 0x44;
            OB(u8, 0x9d9) = 0;
          }
        } else if (!(OB(u32, 0x9e4) & 0x40)) {
          f32 frame;
          if ((*(i32 **)(OB(char *, 0x50) + 0xc))[OB(i16, 0x9d0)] == 0 ||
              (frame = AnimListFrame(OB(CHARACTERMODEL_s *, 0x50),
                                     OB(i16, 0x9d0), 2),
               anim && *anim > 0.0f && *anim >= frame)) {
            OB(u32, 0x9e4) |= 0x40;
            OB(u8, 0x1326) = 1;
          }
        }
      }
    }
    if (!(OB(u32, 0x9e4) & 0x40) && OB(u8, 0x1326) == 0) {
      OB(u32, 0x130c) |= 0x1000000;
    }
  } else if ((OB(u32, 0x1fc) & 0x80) &&
             (*(u32 *)(*(char **)(OB(char *, 0x54) + 0x24) + 0x13c) &
              0x20000000) &&
             OB(char *, 0x1148) != 0 &&
             *(u8 *)(OB(char *, 0x1148) + 0x189) == 0 && OB(u8, 0x15c1) > 0 &&
             (OB(u32, 0x1310) & 0x20) && OB(u8, 0x254) != 0 &&
             OB(f32, 0x10f8) > 0.0f && OB(f32, 0x1270) >= 0.25f &&
             OB(u8, 0x24d) != 0 && ObjLandReady(o) &&
             (OB(f32, 0x1270) - FRAMETIME) < 0.25 && FUN_00401064(o)) {
    OB(u32, 0x130c) |= 0x1000000;
  }
}
#undef OB

#define SB_AT(p, o, T) (*(T *)((char *)(p) + (o)))

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
f32 SeekValF(f32 current, f32 target, f32 rate);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void FUN_00684ad0(nuvec_s *out, nuvec_s *v, i32 a);
void NuMtxSetRotationX(void *m, i32 a);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);
void FUN_004016e5(char *obj, nuvec_s *normal);
void FUN_00401ea6(char *obj);
void FUN_005d7a10(nuvec_s *segment, f32 width, u32 colour, f32 *state, i32 a,
                  char *obj);
void _AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position, i32 a,
                                        nuvec_s *velocity, i32 count, f32 time,
                                        void *matrix, i32 b, i32 c, i32 d);

// GLOBAL: LEGOBATMAN 0x00937320
extern CHEAT_s g_unk00937320;
// GLOBAL: LEGOBATMAN 0x00937350
extern CHEAT_s g_unk00937350;
// GLOBAL: LEGOBATMAN 0x00937360
extern CHEAT_s g_unk00937360;

// Moves a hovering craft toward the point FUN_0040e510 picks for it: steers
// its velocity, banks and spins it, draws the trail and debris sprays.
// Returns 1 once it is within 0.25 of the point.
// STUB: LEGOBATMAN 0x004108c0
i32 FUN_004108c0(char *obj, nuvec_s *out) {
  f32 amount[2] = {0.0f, 0.0f};
  i32 effect[2] = {-1, -1};
  i32 arrived = 0;
  i32 pos[3];
  f32 dir[3];
  f32 normal[3];
  f32 seg[2][3];
  f32 lift[3];
  f32 mtx[16];
  i32 lean;
  i32 i;
  if (obj == 0) {
    return 0;
  }
  pos[0] = SB_AT(SB_AT(obj, 0x164, char *), 0x80, i32);
  pos[1] = SB_AT(SB_AT(obj, 0x164, char *), 0x84, i32);
  pos[2] = SB_AT(SB_AT(obj, 0x164, char *), 0x88, i32);
  FUN_0040e510((Unk40e510 *)obj, SB_AT(obj, 0x18a, u8), (Vec3_40e510 *)pos);
  if (out != 0) {
    ((i32 *)out)[0] = pos[0];
    ((i32 *)out)[1] = pos[1];
    ((i32 *)out)[2] = pos[2];
  }
  amount[1] = Cheat_IsOn(&g_unk00937320) ? 10.0f : 5.0f;
  if (SB_AT(obj, 0x16c, f32) > 1.0f) {
    amount[1] += (SB_AT(obj, 0x16c, f32) - 1.0) * 5.0;
  }
  if (4.0f > SB_AT(obj, 0x16c, f32) && Unk_0040ef70(obj)) {
    NewRayCastGetImpactNormal((nuvec_s *)normal);
    FUN_004016e5(obj, (nuvec_s *)normal);
  }
  if (!(SB_AT(obj, 0x18c, u8) & 1)) {
    NuVecSub((nuvec_s *)dir, (nuvec_s *)pos, (nuvec_s *)(obj + 0xc8));
    NuVecNorm((nuvec_s *)dir, (nuvec_s *)dir);
    NuVecScale((nuvec_s *)dir, (nuvec_s *)dir,
               Cheat_IsOn(&g_unk00937320) ? 7.5f : 5.0f);
    SB_AT(obj, 0xd4, f32) = SeekValF(SB_AT(obj, 0xd4, f32), dir[0], amount[1]);
    SB_AT(obj, 0xd8, f32) = SeekValF(SB_AT(obj, 0xd8, f32), dir[1], amount[1]);
    SB_AT(obj, 0xdc, f32) = SeekValF(SB_AT(obj, 0xdc, f32), dir[2], amount[1]);
    SB_AT(obj, 0x168, f32) += FRAMETIME;
    if (SB_AT(obj, 0x168, f32) > (f64)0.2f && SB_AT(obj, 0x18b, i8) > 0) {
      SB_AT(obj, 0x168, f32) = 0.0f;
      SB_AT(obj, 0x18b, u8) -= 1;
    }
    SB_AT(obj, 0xc8, f32) += FRAMETIME * SB_AT(obj, 0xd4, f32);
  } else {
    FUN_00401ea6(obj);
    SB_AT(obj, 0xc8, f32) += FRAMETIME * SB_AT(obj, 0xd4, f32);
  }
  SB_AT(obj, 0xcc, f32) += SB_AT(obj, 0xd8, f32) * FRAMETIME;
  SB_AT(obj, 0xd0, f32) += SB_AT(obj, 0xdc, f32) * FRAMETIME;
  if (NuVecDistSqr(obj + 0xc8, pos, 0) < 0.0625f) {
    arrived = 1;
  }
  SB_AT(obj, 0x180, u16) =
      (u16)NuAtan2D(SB_AT(obj, 0xd4, f32), SB_AT(obj, 0xdc, f32));
  SB_AT(obj, 0x182, u16) += (u16)(i32)(FRAMETIME * 131072.0);
  if (SB_AT(obj, 0x18c, u8) & 1) {
    lean = 0;
  } else {
    NuVecSub((nuvec_s *)lift, (nuvec_s *)pos, (nuvec_s *)(obj + 0xc8));
    NuVecRotateY((nuvec_s *)lift, (nuvec_s *)lift,
                 -(i32)SB_AT(obj, 0x180, u16));
    lift[1] = 0.0f;
    NuVecNorm((nuvec_s *)lift, (nuvec_s *)lift);
    lean = (i32)(lift[0] * -16384.0);
  }
  SB_AT(obj, 0x17c, i32) =
      (i32)SeekValF((f32)SB_AT(obj, 0x17c, i32), (f32)lean, 10.0f);
  lift[0] = 0.1f;
  lift[1] = 0.0f;
  lift[2] = 0.0f;
  FUN_00684ad0((nuvec_s *)lift, (nuvec_s *)lift, SB_AT(obj, 0x17c, i32));
  NuVecRotateY((nuvec_s *)lift, (nuvec_s *)lift,
               SB_AT(obj, 0x182, u16) + SB_AT(obj, 0x180, u16));
  NuVecAdd((nuvec_s *)seg[0], (nuvec_s *)(obj + 0xc8), (nuvec_s *)lift);
  NuVecSub((nuvec_s *)seg[1], (nuvec_s *)(obj + 0xc8), (nuvec_s *)lift);
  {
    char *owner = SB_AT(obj, 0x164, char *);
    u32 colour;
    char *info;
    if (owner != 0 && (info = SB_AT(owner, 0x1144, char *)) != 0) {
      if ((SB_AT(info, 0x14, u8) & 1) && Cheat_IsOn(&g_unk00937350)) {
        effect[0] = 0x75;
        amount[0] = 20.0f;
        effect[1] = 0x7d;
        amount[1] = 75.0f;
        colour = 0xff007fff;
      } else if ((SB_AT(SB_AT(obj, 0x164, char *), 0x1144, char *)[0x14] &
                  0x10) &&
                 Cheat_IsOn(&g_unk00937360)) {
        effect[0] = 0x7e;
        amount[0] = 75.0f;
        colour = 0xffffbf00;
      } else {
        goto plain;
      }
      FUN_005d7a10((nuvec_s *)seg, 0.25f, colour, (f32 *)(obj + 0x174), 0, obj);
    } else {
    plain:
      if (SB_AT(obj, 0x184, u16) == 0x1f) {
        colour = 0xff64ffff;
      } else if (SB_AT(obj, 0x184, u16) == 0x21) {
        colour = 0xff6464e6;
      } else {
        colour = 0xffffffff;
      }
      FUN_005d7a10((nuvec_s *)seg, 0.25f, colour, (f32 *)(obj + 0x174), 0, obj);
    }
  }
  for (i = 0; i < 2; i++) {
    if (amount[i] > 0.0f && effect[i] != -1) {
      char *tbl = SB_AT(SB_AT(WORLD, 0x138, char *), 8, char *);
      if (SB_AT(tbl, effect[i] * 40, i32) != -1) {
        NuMtxSetRotationX(mtx, 0x4000);
        NuMtxRotateY(mtx, SB_AT(obj, 0x180, u16));
        _AddVariableShotDebrisEffectTimed5(
            SB_AT(tbl, effect[i] * 40, i32), (nuvec_s *)(obj + 0xc8), 0,
            (nuvec_s *)(obj + 0xd4), (i32)amount[i], FRAMETIME, mtx, 0, 0x4e20,
            0);
      }
    }
  }
  return arrived;
}

// The 8 craft records at 0x9be678 (0x190 bytes each).
struct Unk410fe0Slot {
  char *target;
  u8 type;
  u8 flag;
  u16 pad6;
  Vec3_40e510 v;
};
struct Unk410fe0Ent {
  Unk410fe0Slot slots[17];
  u32 pad154[4];
  char *owner;
  u32 pad168;
  f32 timer;
  u32 pad170;
  i32 f10;
  u32 pad178[3];
  i16 f20;
  i16 f22;
  u8 count;
  u8 active;
  u8 idx;
  u8 pad18b;
  u32 pad18c;
};
struct Unk410fe0Msg {
  char *text;
  char *pos;
  u32 pad8;
  f32 scale;
  f32 f10;
  u8 r, g, b, a;
  u32 flags;
  f32 f1c;
  u32 pad20[10];
  u16 w48;
  u16 w4a;
  u16 w4c;
  u8 b4e;
  u8 b4f;
};

// GLOBAL: LEGOBATMAN 0x009be678
extern Unk410fe0Ent g_unk009be678[8];
// GLOBAL: LEGOBATMAN 0x00ab3980
extern char *g_unk00ab3980;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern char *g_unk00ab3984;
// GLOBAL: LEGOBATMAN 0x009c3500
extern f32 g_unk009c3500;
// GLOBAL: LEGOBATMAN 0x009363e8
extern u16 g_unk009363e8;
// GLOBAL: LEGOBATMAN 0x00936438
extern u16 g_unk00936438;
// GLOBAL: LEGOBATMAN 0x009363fc
extern u16 g_unk009363fc;
// GLOBAL: LEGOBATMAN 0x009ca7cc
extern i32 g_unk009ca7cc;
// GLOBAL: LEGOBATMAN 0x009ca80c
extern i32 g_unk009ca80c;
// GLOBAL: LEGOBATMAN 0x00935890
extern f32 g_unk00935890;
// GLOBAL: LEGOBATMAN 0x00937310
extern CHEAT_s g_unk00937310;
// GLOBAL: LEGOBATMAN 0x00ac7460
extern i32 g_unk00ac7460;
// GLOBAL: LEGOBATMAN 0x009612e4
extern f32 g_unk009612e4;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x009c34fc
extern i32 g_unk009c34fc;
// GLOBAL: LEGOBATMAN 0x00ac73a8
extern i32 g_unk00ac73a8;
// GLOBAL: LEGOBATMAN 0x009bf2f8
extern u32 g_unk009bf2f8[];
// GLOBAL: LEGOBATMAN 0x009bfb38
extern u32 g_unk009bfb38[];
// GLOBAL: LEGOBATMAN 0x0093588c
extern f32 g_unk0093588c;
// GLOBAL: LEGOBATMAN 0x008510d4
extern f32 g_unk008510d4;
// GLOBAL: LEGOBATMAN 0x00960c98
extern Unk410fe0Msg g_unk00960c98;

f32 SeekLinearF(f32 current, f32 target, f32 step);
void HitRumble(GameObject_s *object);
void GameCam_HitJudder(void);
i32 FUN_00401f32(char *obj, f32 *out);
i32 FUN_00401cbc(char *obj, char *src, f32 amount, i32 a);
i32 FUN_0040137f(char *obj, f32 amount, char *src);
void FUN_00401eb0(char *obj);
i32 FUN_00402685(char *a, char *b, i32 c, i32 d, i32 e, i32 f);
void FUN_005d5c70(char *a, char *b, i32 c);
i32 GizmoBlowupBlowup(char *g, i32 a, i32 b, i32 c, char *d, i32 e);
i32 ParticlesPerSecond(f32 pps, f32 frame_time);
i32 qrand(void);
i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144,
                      i32 weapon, i32 (*fn)(struct GAMECHARACTERDATA_s *),
                      i32 require_all);
i32 FindGameMsgs(i32 a, i32 b, i32 c, i32 d, void *e, void **f);

static __inline char *Unk410fe0Weapon(char *o) {
  return SB_AT(o, 0x1144, char *);
}

// STUB: LEGOBATMAN 0x00410fe0
void FUN_00410fe0(char *pl) {
  f32 target;
  f32 step;
  f32 pps;
  f32 pos[3];
  char *list[512];
  Unk410fe0Msg msg;
  Unk410fe0Ent *e;
  i32 n;
  i32 cnt;
  if ((g_unk00ab3980 != 0 && (SB_AT(g_unk00ab3980, 0x9db, u8) == 0x4d ||
                              SB_AT(g_unk00ab3980, 0x9db, u8) == 0x6b ||
                              SB_AT(g_unk00ab3980, 0x9db, u8) == 0x6e)) ||
      (g_unk00ab3984 != 0 && (SB_AT(g_unk00ab3984, 0x9db, u8) == 0x4d ||
                              SB_AT(g_unk00ab3984, 0x9db, u8) == 0x6b ||
                              SB_AT(g_unk00ab3984, 0x9db, u8) == 0x6e))) {
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  step = FRAMETIME * 3.0;
  g_unk009c3500 = SeekLinearF(g_unk009c3500, target, step);
  for (n = 0, e = g_unk009be678; n < 8; n++, e++) {
    if (e->active) {
      f32 t;
      GameAudio_PlaySfx(0x7e, (char *)e + 0xc8, 0, 0);
      t = e->timer + FRAMETIME;
      e->timer = e->timer + FRAMETIME;
      if (t >= 2.0f && t > 4.0f) {
        e->timer = 4.0f;
      }
      while (e->slots[e->idx].flag != 0 && e->idx < e->count) {
        e->idx++;
      }
      if (FUN_00401f32((char *)e, pos)) {
        if (e->idx >= e->count) {
          char *o;
          SB_AT(e->owner, 0x1270, f32) = 0.0f;
          HitRumble(e->owner);
          FUN_0040eb00((Unk40eb00Plr *)e->owner, (i32)pos);
          o = e->owner;
          if (SB_AT(SB_AT(o, 0x112c, char *), 4, u32) & g_unk0095f72c) {
            FUN_00401064(o);
          } else if (SB_AT(SB_AT(o, 0x112c, char *), 0x28, f32) == 0.0f) {
            u8 c = SB_AT(o, 0x9db, u8);
            if (c == 0xff ||
                ((c == 0x46 || c == 0x6b || c == 0x44 || c == 0x6e) &&
                 SB_AT(o, 0x9db, u8) == 0xff)) {
              if (AnimPlaying((ANIMPACKET_s *)(o + 8), 0x97, 1, 0) &&
                  SB_AT(SB_AT(SB_AT(e->owner, 0x50, char *), 0xc, char *),
                        0x260, i32) != 0) {
                SB_AT(e->owner, 0x9db, u8) = 0x50;
                SB_AT(e->owner, 0x9d0, u16) = 0x98;
                SB_AT(e->owner, 0x98c, f32) =
                    AnimDuration(SB_AT(e->owner, 0x15b0, i16),
                                 SB_AT(e->owner, 0x9d0, i16), 0.0f, 0.0f, 1);
              }
            }
          }
          GameAudio_PlaySfx(0x7d, e->owner + 0x80, 0, 0);
          e->active = 0;
          e->count = 0;
          e->owner = 0;
          e->f20 = 0x1f;
          e->f22 = 0x20;
          e->f10 = 0;
        } else {
          Unk410fe0Slot sl = e->slots[e->idx];
          char *tgt = sl.target;
          u8 type = sl.type;
          if (type != 3) {
            HitRumble(e->owner);
            GameCam_HitJudder();
          }
          e->timer = 0.0f;
          e->idx++;
          if (type == 0) {
            u16 chr = SB_AT(tgt, 0x15b0, u16);
            u16 ga = g_unk009363e8;
            i32 gb = g_unk009ca7cc;
            if (chr == ga && SB_AT(pl, 0x12c, i32) == gb &&
                SB_AT(tgt, 0x24c, u8) == 0xff) {
              SB_AT(tgt, 0x140c, u32) |= 2;
              FUN_00401cbc(tgt, e->owner, g_unk00935890, 0);
            } else if (chr == ga && SB_AT(tgt, 0x24c, u8) == 0xff) {
              SB_AT(tgt, 0x140c, u32) |= 1;
              FUN_00401cbc(tgt, e->owner, g_unk00935890, 0);
            } else if (SB_AT(pl, 0x12c, i32) == g_unk009ca80c &&
                       chr == g_unk00936438 &&
                       (SB_AT(tgt, 0x140c, u32) & 0x80000000) &&
                       SB_AT(tgt, 0x24c, u8) == 0xff &&
                       (SB_AT(e->owner, 0x1fc, u8) & 0x80)) {
              SB_AT(tgt, 0x140c, u32) |= 2;
            } else if (SB_AT(pl, 0x12c, i32) == gb && chr == g_unk009363fc &&
                       SB_AT(tgt, 0x24c, u8) == 0xff) {
              SB_AT(tgt, 0x140c, u32) |= 2;
            } else if (SB_AT(tgt, 0x140c, u32) & 0x80000000) {
              FUN_00401eb0(tgt);
            } else if (Cheat_IsOn(&g_unk00937310) ||
                       (Cheat_IsOn(&g_unk00937350) && e->owner != 0 &&
                        Unk410fe0Weapon(e->owner) != 0 &&
                        (SB_AT(Unk410fe0Weapon(e->owner), 0x14, u8) & 1))) {
              g_unk00ac7460 = 1;
              FUN_00402685(e->owner, tgt, -1, 0, 0, 1);
            } else if (Cheat_IsOn(&g_unk00937360) && e->owner != 0 &&
                       Unk410fe0Weapon(e->owner) != 0 &&
                       (SB_AT(Unk410fe0Weapon(e->owner), 0x14, u8) & 0x10)) {
              if (!FUN_0040137f(tgt, g_unk009612e4, e->owner)) {
                FUN_00402685(e->owner, tgt, 1, 0, 0, 1);
              }
            } else {
              FUN_00402685(e->owner, tgt, 1, 0, 0, 1);
            }
          } else if (type == 1) {
            FUN_005d5c70(pl, tgt, 0);
          } else if (type == 2) {
            GizmoBlowupBlowup(tgt, 1, 2, 2, 0, 1);
          }
        }
      }
    }
  }
  if (g_unk009c34fc != 0 && g_unk00ac73a8 == 0 &&
      AvailableToPlayer(0, 0x20000000, 0, -1, 0, 1) &&
      FindGameMsgs(8, 0, 0, -1, 0, 0) < 3) {
    char *p = SB_AT(pl, 0x5230, char *);
    i32 total = SB_AT(pl, 0x5228, i32);
    i32 i;
    cnt = 0;
    for (i = 0; i < total; i++, p += 0x12c) {
      if ((g_unk009bf2f8[i >> 5] & (1 << (i & 31))) ||
          (g_unk009bfb38[i >> 5] & (1 << (i & 31)))) {
        list[cnt++] = p;
      }
    }
    if (cnt > 0) {
      char *chosen;
      pps = cnt <= 1 ? 1.0f : cnt * 0.5;
      if (ParticlesPerSecond(pps, FRAMETIME) > 0) {
        chosen = list[qrand() / (0xffff / cnt + 1)];
        if (!FUN_0040d5f0(0, (i32)chosen)) {
          msg = g_unk00960c98;
          msg.scale = g_unk00935888;
          chosen += 0x58;
          msg.pos = chosen;
          msg.flags = 0xc007;
          if (g_unk00935884 != 0) {
            msg.text = "[  ]";
            msg.f10 = g_unk0093588c;
            msg.b4f = 0;
            msg.flags = 0xc047;
          } else {
            msg.text = g_unk00936e70;
            msg.b4f = 4;
          }
          msg.f1c = g_unk008510d4;
          msg.b4e = 8;
          msg.a = 0x40;
          AddGameMsg((Unk40fa30Msg *)&msg);
        }
      }
    }
  }
}
