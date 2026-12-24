// gameapi/unk_00637650.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "anim_unk.h"
#include "gameapi_types.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006375b0
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00637650
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00637660
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00637650(f32 *v, f32 a, i32 i) {
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00637650(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
}

#include "gameobject_unk.h"

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"

// TCS layout, from saga-pc legoapi/actions/character/tagging.h
typedef struct tag_transfer_s { // size 0x38
  GameObject_s *source;         // 0x00
  NUVEC previous[3];            // 0x04
  f32 height_fraction[3];       // 0x28
  f32 elapsed;                  // 0x34
} TAG_TRANSFER;

static TAG_TRANSFER Tag_Transfer[2];

#define Tag_TransferResetTimer 0.5f

extern i32 g_unk00ace070;

extern i32 g_unk00965484;
extern f32 g_unk00ace06c;

// FUNCTION: LEGOBATMAN 0x00637680
void Tag_SetMode(i32 mode, f32 a, i32 b) {
  g_unk00965484 = mode;
  if (mode == 2) {
    g_unk00ace06c = a;
    g_unk00ace070 = b;
  } else {
    g_unk00ace070 = b;
  }
}

// FUNCTION: LEGOBATMAN 0x006376b0
i32 GetUnk00ace070() { return g_unk00ace070; }

// FUNCTION: LEGOBATMAN 0x006376c0
void Tag_SetDone(char *obj) {
  if (*(u32 *)(obj + 0x1fc) & 0x80) {
    if (g_unk009c9f54 == 0) {
      g_unk009c9f54 = 1;
    } else if (g_unk009c9f54 == 1) {
      g_unk009c9f54 = 2;
    }
    g_unk009c9f50 = 1;
  }
}

struct TagEntry00637c00 {
  char *obj;
  char pad4[0x14 - 4];
  char name[0x10];
  u16 w24;
  u8 b26;
  i8 b27;
  i8 b28;
  char pad29[3];
};
struct TagWorldInner00637c00 {
  char pad0[0x64];
  u32 f64;
  char pad68[0xd8 - 0x68];
  i8 b_d8;
};
struct TagWorld00637c00 {
  char pad0[0x12c];
  TagWorldInner00637c00 *p12c;
};
// GLOBAL: LEGOBATMAN 0x00acde98
extern TagEntry00637c00 g_unk00acde98[8];
extern i32 g_unk00ace068;
extern TagWorld00637c00 *WORLD;

i32 Collection_Got(i32 id);
struct Unk637a70Info {
  i32 pad0[2];
  u64 f8;
};
extern Unk637a70Info *CInfo;
extern i32 g_unk0096058c;
extern i32 g_unk00960590;
extern char *g_unk00ace07c;
extern const f32 g_unk0085948c;

extern i32 g_unk00965484;
extern i32 g_unk00ab3648;
extern char *g_unk00ab364c;
extern f32 g_unk00965488;
extern const f32 g_unk0086e0c8;
extern char *Player[];

// GLOBAL: LEGOBATMAN 0x00960544
extern i32 g_unk00960544;

// FUNCTION: LEGOBATMAN 0x00637710
// Returns the cached target slot in obj+0x9ef (and clears it), otherwise scans
// the object table round-robin from obj+0x259 for the next valid target and
// returns its obj+0x24c; -1 when none qualifies.
i32 Tag_FindGameObject_TOGGLE(char *obj) {
  i32 n = g_unk00ab3648 - 1;
  i32 idx = *(u8 *)(obj + 0x259);
  if (*(i8 *)(obj + 0x9ef) != -1) {
    u16 r = *(i8 *)(obj + 0x9ef);
    *(i8 *)(obj + 0x9ef) = -1;
    return (i16)r;
  }
  if (n > 0) {
    do {
      idx++;
      if (idx == g_unk00ab3648)
        idx = 0;
      n--;
      char *o = g_unk00ab364c + idx * 0x1648;
      if (o == 0 || o == obj)
        continue;
      u32 flags = *(u32 *)(o + 0x1fc);
      if (!(flags & 1) || !(flags & 0x1000))
        continue;
      if (*(u8 *)(o + 0x257) != 0 || *(u8 *)(o + 0x24c) == 0xff ||
          (flags & 0x80))
        continue;
      if ((g_unk00ace070 & 1) && *(u8 *)(o + 0x254) == 0)
        continue;
      if ((*(u8 *)(o + 0x9ed) & 2) || (*(u8 *)(o + 0x1414) & 0x10))
        continue;
      if (CInfo[*(i8 *)(o + 0x9db)].f8 & 0x8800ULL)
        continue;
      if (g_unk00ace06c > 0.0f) {
        f64 range = g_unk00ace06c;
        if (NuVecDistSqr((NUVEC *)(o + 0x5c), (NUVEC *)(obj + 0x5c), 0) >
            range * range)
          continue;
      }
      if (g_unk00960544 == -1 || *(i8 *)(o + 0x9db) != g_unk00960544)
        return *(i8 *)(o + 0x24c);
    } while (n > 0);
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00637880
char *Tag_FindGameObject_TRANSFER(char *me) {
  f32 dist2;
  if (g_unk0096058c != -1 && *(i8 *)(me + 0x9db) == g_unk0096058c) {
    dist2 = g_unk0086e0c8;
  } else {
    dist2 = g_unk00965488 * g_unk00965488;
  }
  f32 dist1 = dist2;
  char *best1 = 0;
  char *best2 = 0;
  i32 n;
  if (g_unk00965484 == 3) {
    n = g_unk00ab3648;
  } else {
    n = 8;
  }
  for (i32 i = 0; i < n; i++) {
    char *o;
    if (g_unk00965484 == 3) {
      o = g_unk00ab364c + i * 0x1648;
    } else {
      o = Player[i];
    }
    if (o != 0 && (*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) &&
        o != me && *(u8 *)(o + 0x257) == 0 && !(*(u8 *)(o + 0x9ed) & 2) &&
        (g_unk0096058c == -1 || *(i8 *)(o + 0x9db) != g_unk0096058c) &&
        (g_unk00960590 == -1 || *(i8 *)(o + 0x9db) != g_unk00960590) &&
        !(CInfo[*(i8 *)(o + 0x9db)].f8 & 0x8800ULL) &&
        !(*(u8 *)(o + 0x1414) & 0x10)) {
      NUVEC d;
      f32 dist = NuVecDistSqr((NUVEC *)(me + 0x5c), (NUVEC *)(o + 0x5c), &d);
      if (dist < dist1) {
        NuVecRotateY(&d, &d, -*(u16 *)(me + 0x246));
        if (d.z < 0.0f) {
          dist1 = dist;
          best1 = o;
        }
      }
      if (g_unk00ace070 & 0x10) {
        if (dist < dist2) {
          dist2 = dist;
          best2 = o;
        }
      }
    }
  }
  if (best1)
    return best1;
  return best2;
}

// FUNCTION: LEGOBATMAN 0x00637a70
char *Tag_FindGameObject_HUBTOGGLE(char *src) {
  char *best = 0;
  i32 n = HIGHGAMEOBJECT;
  for (i32 i = 0; i < n; i++) {
    char *o = (char *)Obj + i * 0x1648;
    if (o != 0 && (*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) &&
        o != src && *(u8 *)(o + 0x257) == 0 && !(*(u8 *)(o + 0x9ed) & 2) &&
        (g_unk0096058c == -1 || *(i8 *)(o + 0x9db) != g_unk0096058c) &&
        (g_unk00960590 == -1 || *(i8 *)(o + 0x9db) != g_unk00960590) &&
        !(CInfo[*(i8 *)(o + 0x9db)].f8 & 0x8800ULL) &&
        !(*(u8 *)(o + 0x1414) & 0x10) && Collection_Got(*(i16 *)(o + 0x15b0))) {
      NUVEC d;
      if (NuVecDistSqr((NUVEC *)(src + 0x5c), (NUVEC *)(o + 0x5c), &d) < 1.2f) {
        best = o;
        if (g_unk00ace07c == 0 ||
            *(i16 *)(o + 0x15b0) != *(i16 *)(g_unk00ace07c + 0x15b0)) {
          g_unk00ace07c = src;
          return o;
        }
      }
    }
  }
  g_unk00ace07c = src;
  return best;
}

// FUNCTION: LEGOBATMAN 0x00637be0
void ClearTakeOverObjectSys(void) {
  memset(g_unk00acde98, 0, 0x160);
  g_unk00ace068 = 0;
}

// FUNCTION: LEGOBATMAN 0x00637c00
void RegisterTakeOverObject(char *obj) {
  if (!(*(u8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x13c) & 0x80) &&
      (*(u32 *)(obj + 0x1f8) & 0x4000) && !(WORLD->p12c->f64 & 0x100000)) {
    i32 v = WORLD->p12c->b_d8;
    if (g_unk00ace068 < 8 && (*(u32 *)(obj + 0x1f8) & 0x400)) {
      i32 i;
      for (i = 0; i < g_unk00ace068; i++) {
        if (g_unk00acde98[i].obj == obj) {
          return;
        }
      }
      g_unk00acde98[i].obj = obj;
      char *p = *(char **)(obj + 0x294);
      if (p != 0 && *(char **)(p + 8) != 0) {
        NuStrNCpy(g_unk00acde98[i].name, *(char **)(p + 8), 16);
      }
      g_unk00acde98[i].w24 = *(u16 *)(obj + 0x15b0);
      g_unk00acde98[i].b26 = *(u8 *)(obj + 0x3c8);
      g_unk00acde98[i].b27 = v;
      g_unk00acde98[i].b28 = v;
      g_unk00ace068++;
    }
  }
}

extern u64 g_unk0095fd48;
extern i32 g_unk009604c0;
struct Unk00637cf0Area {
  char pad0[0x108];
  u64 mask;
};
extern Unk00637cf0Area *g_unk00acaff8;
extern "C" i8 Area_CharIDInCurrentList(i32 character_id);

// g_unk00acde98 as the take-over store and restore passes see it.
struct TakeOver00637e50 {
  GameObject_s *object; // 0x00
  NUVEC position;       // 0x04
  i32 heading;          // 0x10
  char script_name[16]; // 0x14
  i16 character_id;     // 0x24
  u8 source_creature;   // 0x26
  u8 registered_level;  // 0x27
  u8 current_level;     // 0x28
  u8 hitpoints;         // 0x29
  u8 contact_index;     // 0x2a
  u8 pad2b;
};

#define takeoverobjects ((TakeOver00637e50 *)g_unk00acde98)

// FUNCTION: LEGOBATMAN 0x00637cf0
void FUN_00637cf0(void) {
  i32 index;
  i32 level;
  u8 character_index;
  GameObject_s *object;
  if (netclient != 0) {
    return;
  }
  level = WORLD->p12c->b_d8;
  for (index = 0; index < g_unk00ace068; ++index) {
    object = takeoverobjects[index].object;
    if (object == NULL) {
      continue;
    }
    takeoverobjects[index].position = object->last_safe_position;
    takeoverobjects[index].heading = object->u246;
    if (object->p1158 != NULL && g_unk009604c0 != -1 &&
        object->p1158->b9db == g_unk009604c0 && object->b24c != -1 &&
        g_unk00acaff8 != NULL && g_unk00acaff8->mask != 0 &&
        (g_unk00acaff8->mask == g_unk0095fd48 ||
         ((character_index =
               (u8)Area_CharIDInCurrentList((i16)object->type15b0)) < 63 &&
          (g_unk00acaff8->mask & ((u64)1 << character_index)) != 0))) {
      takeoverobjects[index].contact_index =
          takeoverobjects[index].object->b24c;
    } else {
      takeoverobjects[index].contact_index = 0xff;
    }
    takeoverobjects[index].hitpoints =
        takeoverobjects[index].object->current_hp;
    if (takeoverobjects[index].hitpoints == 0 &&
        takeoverobjects[index].object->hitpoints != 0) {
      takeoverobjects[index].hitpoints =
          takeoverobjects[index].object->hitpoints;
    }
    takeoverobjects[index].current_level = (u8)level;
  }
}

struct nugspline_s;
struct DynPathInfo;
struct DynGroup;
struct PLAYERITEMTYPE_s;
struct AIPATHINFO;
GameObject_s *FUN_00448f80(i32 model, NUVEC *position, i32 angle,
                           char *script_name, DynPathInfo *path_info,
                           DynGroup *group, i32 set_on_surface,
                           nugspline_s *spline, NUVEC *spline_offset,
                           i32 spline_mode, i32 creature_set,
                           PLAYERITEMTYPE_s *item);
void KillGameObject(GameObject_s *object, i32 reason, i32 a);
void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle,
                     AIPATHINFO *path_info, i32 set_on_surface);
void InitPlayerAI(char *object);
void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle,
                        i32 blend_camera, i32 immediate);

// FUNCTION: LEGOBATMAN 0x00637e50
void FUN_00637e50(i32 restore_progress) {
  if (netclient != 0)
    return;
  i32 level = WORLD->p12c->b_d8;
  TakeOver00637e50 *takeover = (TakeOver00637e50 *)g_unk00acde98;
  for (i32 i = 0; i < g_unk00ace068; ++i) {
    if (restore_progress != 0 || takeover[i].current_level != level)
      takeover[i].object = 0;
    if (takeover[i].contact_index != 0xff)
      takeover[i].current_level = (u8)level;
    if (takeover[i].registered_level == level) {
      if (takeover[i].object == 0) {
        if (takeover[i].source_creature == 0xff) {
          if (takeover[i].current_level == level) {
            takeover[i].object =
                FUN_00448f80(takeover[i].character_id, &takeover[i].position,
                             takeover[i].heading, takeover[i].script_name, 0, 0,
                             1, 0, 0, 0, 0, 0);
          }
        } else {
          GameObject_s *candidate = (GameObject_s *)g_unk00ab364c;
          for (i32 j = 0; j < g_unk00ab3648; ++j, ++candidate) {
            if (candidate->b3c8 == takeover[i].source_creature) {
              takeover[i].object = candidate;
              break;
            }
          }
        }
      }
      if (takeover[i].object != 0 && takeover[i].current_level != level) {
        KillGameObject(takeover[i].object, 5, 0);
        takeover[i].object = 0;
      }
    } else if (takeover[i].current_level == level && takeover[i].object == 0) {
      takeover[i].object = FUN_00448f80(
          takeover[i].character_id, &takeover[i].position, takeover[i].heading,
          takeover[i].script_name, 0, 0, 1, 0, 0, 0, 0, 0);
    }
    if (takeover[i].object != 0) {
      takeover[i].object->current_hp = takeover[i].hitpoints;
      GameObject_s *controller;
      if (!(takeover[i].contact_index != 0xff &&
            (controller = (GameObject_s *)Player[takeover[i].contact_index]) !=
                0)) {
        SnapCreaturePos(takeover[i].object, &takeover[i].position,
                        takeover[i].heading, 0, 1);
      } else {
        takeover[i].object->b257 = 0;
        takeover[i].object->flags1fc |= 0x1000;
        takeover[i].object->flags1fc |= 1;
        takeover[i].object->b3ce = 2;
        SnapCreaturePos(takeover[i].object, &controller->position,
                        controller->u246,
                        (AIPATHINFO *)((char *)controller + 0x3e8), 1);
        InitPlayerAI((char *)controller);
        TakeOverGameObject(controller, takeover[i].object, 0, 1);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00638040
static void TagGetPoint(GameObject_s *object, nuvec_s *point, f32 height) {
  f32 lower;
  point->x = object->v80.x;
  point->z = object->v80.z;
  lower = object->collision_min.y;
  point->y = lower + (object->collision_max.y - lower) * height;
}

// Keeps TagGetPoint alive and static until its callers are in this file.
void Unk_InlineUser_00638040(GameObject_s **objects, nuvec_s *points, f32 h) {
  TagGetPoint(objects[0], &points[0], h);
  TagGetPoint(objects[1], &points[1], h);
}

// from saga-pc legoapi/tagging.cpp
// FUNCTION: LEGOBATMAN 0x00638080
void Tag_ResetTransfers(void) {
  Tag_Transfer[0].elapsed = Tag_TransferResetTimer;
  Tag_Transfer[1].elapsed = Tag_TransferResetTimer;
}

struct TagObjDef {
  char pad0[0x144];
  u32 flags;
};
struct TagObjInner {
  char pad0[0x24];
  TagObjDef *def;
};
struct TagObjList {
  char pad0[0xc];
  i32 *entries;
};
struct TagObj {
  char pad0[0x50];
  TagObjList *list;
  TagObjInner *inner;
};

extern i32 g_unk00960530;
extern i16 g_unk009619e8;

extern i32 HIGHGAMEOBJECT;
extern char *dat_00ab364c;

struct Unk006380a0Entry {
  void *src;
  nuvec_s pts[3];
  f32 r[3];
  f32 f34;
};
extern Unk006380a0Entry g_unk00acdff8[2];
struct Unk006380a0Src {
  char pad0[0x80];
  f32 f80;
  char pad84[4];
  f32 f88;
  char pad8c[0x17c - 0x8c];
  f32 f17c;
  char pad180[8];
  f32 f188;
};
struct Unk006380a0Player {
  char pad0[0x24c];
  i8 b24c;
};

// FUNCTION: LEGOBATMAN 0x006380a0
void FUN_006380a0(Unk006380a0Src *s, Unk006380a0Player *p) {
  if (g_unk00ace070 & 2) {
    if (p->b24c == 0 || p->b24c == 1) {
      g_unk00acdff8[p->b24c].src = s;
      g_unk00acdff8[p->b24c].f34 = 0.0f;
      for (i32 i = 0; i < 3; i++) {
        g_unk00acdff8[p->b24c].r[i] =
            (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.4f + 0.4f);
        f32 r = g_unk00acdff8[p->b24c].r[i];
        nuvec_s *pt = &g_unk00acdff8[p->b24c].pts[i];
        pt->x = s->f80;
        pt->z = s->f88;
        f32 a = s->f17c;
        pt->y = a + (s->f188 - a) * r;
      }
    }
  }
}

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
extern f32 FRAMETIME;

static inline void TagGetPoint(char *obj, NUVEC *out, f32 fraction) {
  out->x = *(f32 *)(obj + 0x80);
  out->z = *(f32 *)(obj + 0x88);
  f32 bottom = *(f32 *)(obj + 0x17c);
  out->y = (*(f32 *)(obj + 0x188) - bottom) * fraction + bottom;
}

// from saga-pc legoapi/tagging.cpp Tag_UpdateTransfers
// FUNCTION: LEGOBATMAN 0x006381c0
void FUN_006381c0(i32 effect0, i32 effect1, i32 count) {
  f32 phase;
  TAG_TRANSFER *transfer = Tag_Transfer;
  for (i32 player = 0; player < 2; ++player, ++transfer) {
    if (Player[player] == 0) {
      transfer->elapsed = Tag_TransferResetTimer;
      continue;
    }
    if (!(transfer->elapsed < Tag_TransferResetTimer))
      continue;
    f64 t = transfer->elapsed + FRAMETIME;
    phase = t;
    transfer->elapsed = t;
    if (phase > Tag_TransferResetTimer) {
      transfer->elapsed = Tag_TransferResetTimer;
      continue;
    }
    phase = phase + phase;
    for (i32 particle = 0; particle < 3; ++particle) {
      NUVEC from;
      NUVEC to;
      TagGetPoint((char *)transfer->source, &from,
                  transfer->height_fraction[particle]);
      TagGetPoint(Player[player], &to, transfer->height_fraction[particle]);
      if (particle == 1) {
        phase = NuSinApprox((i32)(phase * 16384.0));
      } else if (particle == 2) {
        phase = 1.0f - NuSinApprox((i32)(phase * 16384.0 + 16384.0));
      }
      to.x = from.x + (to.x - from.x) * phase;
      to.y = from.y + (to.y - from.y) * phase;
      f32 target_z = to.z;
      to.z = from.z + (target_z - from.z) * phase;
      if (particle == 1) {
        to.y += NuSinApprox((i32)(phase * 65536.0)) * (f64)0.005f;
      } else if (particle == 2) {
        to.y += NuSinApprox(0x4000 - (i32)(phase * -32768.0)) * (f64)0.01f;
      }
      AddVariableShotDebrisEffectTimed1(player == 0 ? effect0 : effect1, &to,
                                        count, FRAMETIME, 0, 0, 0);
      transfer->previous[particle] = to;
    }
  }
}

extern f32 g_unk0096549c;
struct Unk00638420Inner {
  char padb8[0xb8];
  f32 fb8;
  char padbc[0xc8 - 0xbc];
  f32 fc8;
};
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void PlayGruntSfx(void *object);

// FUNCTION: LEGOBATMAN 0x00638420
void FUN_00638420(char *obj, char *target) {
  u16 a = qrand();
  f32 s = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.09f + 0.01f);
  *(f32 *)(obj + 0x68) = NuSinApprox(a) * s;
  *(f32 *)(obj + 0x70) = NuSinApprox(a + 0x4000) * s;
  FUN_005cf760(obj, 0, -1);
  *(f32 *)(obj + 0x68) = 0.0f;
  *(u8 *)(obj + 0x9ed) |= 1;
  *(f32 *)(obj + 0x70) = 0.0f;
  *(char **)(obj + 0x11b8) = target;
  *(i32 *)(*(char **)(obj + 0x112c) + 4) = 0;
  *(i32 *)(*(char **)(obj + 0x112c) + 8) = 0;
  f32 h = *(f32 *)(target + 0x194);
  if ((*(u32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0x144) &
       0x20000000) &&
      g_unk00960530 != -1 && *(i8 *)(target + 0x9db) == g_unk00960530) {
    h += g_unk0096549c;
    PlayGruntSfx(target);
  }
  h -= *(f32 *)(obj + 0x1a0);
  h += 0.1f;
  Unk00638420Inner *c = *(Unk00638420Inner **)(*(char **)(obj + 0x54) + 0x24);
  if (h > c->fc8) {
    *(f32 *)(obj + 0x6c) = NuFsqrt((f32)(c->fb8 * -2.0 * h));
  }
}

// FUNCTION: LEGOBATMAN 0x00638560
void FUN_00638560(char *target) {
  if (target != 0 && (*(u8 *)(target + 0x140f) & 1) == 0) {
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
      char *o = dat_00ab364c + i * 0x1648;
      if (o != 0 && (*(u8 *)(o + 0x1580) & 8) == 0) {
        u32 f = *(u32 *)(o + 0x1fc);
        if ((f & 1) != 0 && (f & 0x1000) != 0 &&
            *(char **)(o + 0x115c) == target) {
          *(char **)(o + 0x115c) = 0;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006385d0
i32 TagHasEntry(TagObj *obj) {
  if (g_unk00960530 != -1 && (obj->inner->def->flags & 0x20000000) &&
      g_unk009619e8 != -1 && obj->list->entries[g_unk009619e8] != 0) {
    return 1;
  }
  return 0;
}

struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
f32 AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
extern void (*g_unk00ace080)(char *);
// FUNCTION: LEGOBATMAN 0x00638620
i32 FUN_00638620(char *obj, char *player) {
  if (!TagHasEntry((TagObj *)obj)) {
    return 0;
  }
  if (player != 0) {
    NewRumble(**(nupad_s ***)(player + 0x112c), 0.6f, 0);
  }
  *(u8 *)(obj + 0x9db) = (u8)g_unk00960530;
  *(i16 *)(obj + 0x9d0) = g_unk009619e8;
  *(f32 *)(obj + 0x998) = AnimDuration(*(i16 *)(obj + 0x15b0),
                                       *(i16 *)(obj + 0x9d0), 0.0f, 0.0f, 1);
  *(u32 *)(obj + 0x9e4) &= 0xffffffbf;
  *(f32 *)(obj + 0x98c) = 0.0f;
  if (g_unk00ace080 != 0) {
    g_unk00ace080(obj);
  }
  return 1;
}

extern f32 FRAMETIME;
extern i32 g_unk00960e4c;
extern char *Player[];
void FUN_0040215d(char *obj, i32 a);
void Hint_SetComplete(i32 id);

// FUNCTION: LEGOBATMAN 0x006386f0
void FUN_006386f0(char *obj, i32 flag) {
  if (g_unk00960530 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960530) {
    i32 playing = 0;
    f32 *p =
        AnimPlaying((ANIMPACKET_s *)(obj + 8), *(i16 *)(obj + 0x9d0), 1, 0);
    if (p != 0) {
      f64 d = *p;
      if (AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50),
                        *(i16 *)(obj + 0x9d0), 0) <= d) {
        playing = 1;
      }
    }
    f32 t = FRAMETIME + *(f32 *)(obj + 0x98c);
    *(f32 *)(obj + 0x98c) = t;
    if ((t >= *(f32 *)(obj + 0x998) &&
         (*(i8 *)(obj + 0x9db) = -1, !(*(u32 *)(obj + 0x9e4) & 0x40))) ||
        playing) {
      i32 idx = *(i8 *)(obj + 0x24c);
      *(u32 *)(obj + 0x9e4) |= 0x40;
      FUN_0040215d(obj, 1);
      if (idx != -1) {
        char *pl = Player[idx];
        if (pl != 0 && g_unk0096049c != -1 &&
            *(i8 *)(pl + 0x9db) == g_unk0096049c) {
          i32 a = *(u16 *)(pl + 0x5a);
          char *q = *(char **)(pl + 0x54);
          *(f32 *)(pl + 0x68) =
              NuSinApprox(a) * *(f32 *)(*(char **)(q + 0x24) + 0xb0);
          *(f32 *)(pl + 0x70) =
              NuSinApprox(a + 0x4000) * *(f32 *)(*(char **)(q + 0x24) + 0xb0);
          *(f32 *)(pl + 0x133c) = 0.0f;
          Hint_SetComplete(g_unk00960e4c);
        }
      }
    }
  } else if (*(u8 *)(obj + 0x9db) == 0xff && flag != 0) {
    FUN_00638620(obj, *(char **)(obj + 0x1158));
  }
}

extern i32 g_unk00960e44;
extern i32 g_unk00960e48;

// Whether a player on a takeover can use the sound effect *sfx.
// FUNCTION: LEGOBATMAN 0x00638860
i32 FUN_00638860(i16 *sfx) {
  for (i32 i = 0; i < 8; i++) {
    char *obj = Player[i];
    if (obj != 0 && (*(u8 *)(obj + 0x1fc) & 0x80) &&
        *(i32 *)(obj + 0x1158) != 0) {
      char *info = *(char **)(obj + 0x54);
      if (*(u32 *)(info + 4) & 0x40000000) {
        char *data = *(char **)(info + 0x24);
        if ((*(u32 *)(data + 0x144) & 0x20000000) && *sfx == g_unk00960e4c) {
          return 1;
        }
        if ((*(u32 *)(data + 0x148) & 0x1000) &&
            (*sfx == g_unk00960e44 ||
             (*sfx == g_unk00960e48 && (*(u32 *)(data + 0x13c) & 0x4000000)))) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct Unk638900Msg {
  char *text;                 // 0x00
  void *position;             // 0x04
  void *target;               // 0x08
  f32 scale;                  // 0x0c
  f32 target_scale;           // 0x10
  u8 red, green, blue, alpha; // 0x14
  u32 flags;                  // 0x18
  f32 duration;               // 0x1c
  f32 delay;                  // 0x20
  u16 id24;                   // 0x24
  u16 id26;                   // 0x26
  void *p28;                  // 0x28
  u32 pad2c[2];               // 0x2c
  f32 f34;                    // 0x34
  void *end_fn;               // 0x38
  u32 pad3c[4];               // 0x3c
  i8 player;                  // 0x4c
  u8 b4d;
  u8 b4e;
  u8 b4f;
};

struct Unk638900Ent {
  f32 x, m, y;
  f32 pad[13];
};

struct Unk638900Tab {
  char pad0[0x14];
  i32 present[20];
};

struct Unk638900World {
  char pad0[0x130];
  char *area;
  char pad134[0x2b04 - 0x134];
  char *items;
};

// GLOBAL: LEGOBATMAN 0x00960c98
extern Unk638900Msg AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x009631b0
extern u32 g_unk009631b0;
// GLOBAL: LEGOBATMAN 0x009631ac
extern u32 g_unk009631ac;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;
// GLOBAL: LEGOBATMAN 0x009654a0
extern f32 g_unk009654a0;
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 g_unk00943810;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern char *CDataList;
Unk638900World *WorldInfo_CurrentlyActive(void);
void *AddGameMsg(Unk638900Msg *message);

// STUB: LEGOBATMAN 0x00638900
void FUN_00638900(char *obj, u8 alpha) {
  Unk638900Msg msg;
  Unk638900World *world = WorldInfo_CurrentlyActive();
  nuvec_s pos;
  f32 half;
  nuvec_s hi, lo;
  nuvec_s sum;
  f32 factor, inv;
  u32 red, green, blue;
  u32 id;
  i32 n;
  msg = AddGameMsg_Default;
  if (*(char **)((char *)world + 0x130) != 0) {
    factor = *(f32 *)(*(char **)((char *)world + 0x130) + 0xb8);
  } else {
    factor = 1.0f;
  }
  factor *= 2.0f;
  f32 sc;
  if (*(u8 *)(obj + 0x24c) == 0) {
    red = 0;
    green = 0x7f;
    blue = 0xff;
    id = g_unk009631b0;
    sc = 0.002f;
  } else {
    red = 0x3f;
    green = 0xff;
    blue = 0;
    id = g_unk009631ac;
    sc = 0.0f;
  }
  char *o = obj;
  if (*(char **)(obj + 0x1158) != 0 && g_unk009604c0 != -1 &&
      *(i8 *)(*(char **)(obj + 0x1158) + 0x9db) == g_unk009604c0) {
    o = *(char **)(obj + 0x1158);
  }
  pos.x = *(f32 *)(o + 0x190);
  pos.y = *(f32 *)(o + 0x1528) * *(f32 *)(o + 0xa8) + *(f32 *)(o + 0x60) +
          factor * 0.5 * (f64)0.05f;
  pos.z = *(f32 *)(o + 0x198);
  if (*(u8 *)(o + 0x1310) & 0x20) {
    half = *(f32 *)(o + 0x1dc);
    if (*(f32 *)(o + 0x1e0) > half) {
      half = *(f32 *)(o + 0x1e0);
    }
    half = half + (g_unk00aca574 != 0 ? 3.0f : 1.0f);
    lo.x = ((nuvec_s *)(o + 0x80))->x - half;
    lo.y = ((nuvec_s *)(o + 0x80))->y - half;
    lo.z = ((nuvec_s *)(o + 0x80))->z - half;
    hi.x = ((nuvec_s *)(o + 0x80))->x + half;
    hi.y = ((nuvec_s *)(o + 0x80))->y + half;
    hi.z = ((nuvec_s *)(o + 0x80))->z + half;
    sum.z = 0.0f;
    sum.x = 0.0f;
    sum.y = *(f32 *)(o + 0x84);
    n = 0;
    for (i32 k = 0; k < 20; k++) {
      nuvec_s *p = (nuvec_s *)(o + 0xbc8 + k * 0x40);
      if ((*(Unk638900Tab **)(o + 0x50))->present[k] && !(p->x < lo.x) &&
          !(p->x > hi.x) && !(p->y < lo.y) && !(p->y > hi.y) &&
          !(p->z < lo.z) && !(p->z > hi.z)) {
        n++;
        sum.x += p->x;
        sum.z += p->z;
        if (p->y > sum.y) {
          sum.y = p->y;
        }
      }
    }
    if (n > 0) {
      inv = 1.0f / (f32)n;
      pos.x = (inv * sum.x + pos.x) * 0.5;
      pos.z = (pos.z + inv * sum.z) * 0.5;
      pos.y = (sum.y + (f64)0.05f + pos.y) * 0.5;
    }
  }
  msg = AddGameMsg_Default;
  msg.position = (f32 *)&pos;
  msg.f34 = sc;
  msg.scale = factor;
  msg.red = red;
  msg.green = green;
  msg.blue = blue;
  msg.b4e = 2;
  msg.alpha = alpha;
  msg.text = g_unk00a95800;
  msg.flags = 0x1087;
  AddGameMsg(&msg);
  msg.text = 0;
  msg.flags = 0x11087;
  pos.y = g_unk009654a0 * half * 0.5 + pos.y;
  msg.scale = half * g_unk00943810;
  {
    msg.id26 = *(u16 *)(CDataList + *(i16 *)(o + 0x15b0) * 0x48 + 0x16);
    if (msg.id26 != 0xffff) {
      msg.p28 = *(char **)((char *)world + 0x2b04) + (i16)msg.id26 * 16;
      AddGameMsg(&msg);
    }
  }
  {
    msg.id26 = (u16)id;
    if (msg.id26 != 0xffff) {
      msg.p28 = *(char **)((char *)world + 0x2b04) + (i16)msg.id26 * 16;
      AddGameMsg(&msg);
    }
  }
}
