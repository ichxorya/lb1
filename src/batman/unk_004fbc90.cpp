// batman/unk_004fbc90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004fc0e0
static void NuMtxSetRotationYInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004fc060
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004fc1a0
static void NuMtxRotateYInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x004fbc90
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004fbcb0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x004fbd00
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004fbd40
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x004fbf00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004fbfc0
static f32 NuCosApprox(i32 angle);

struct numtx_s;
void FUN_006921e0(numtx_s *m, i32 *a);

// FUNCTION: LEGOBATMAN 0x004fbfe0
static void FUN_004fbfe0(numtx_s *m, i32 x, i32 y) {
  i32 angles[3];

  angles[0] = x;
  angles[1] = y;
  FUN_006921e0(m, angles);
}

// Keeps FUN_004fbfe0 alive and static until its caller is in this file.
void Unk_InlineUser_004fbfe0(numtx_s *m, i32 *a, i32 *b) {
  FUN_004fbfe0(m, a[0], b[0]);
  FUN_004fbfe0(m, a[1], b[1]);
}

// FUNCTION: LEGOBATMAN 0x004fc010
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004fc030
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004fbc90(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_004fbc90(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_004fbc90(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004fbd40(f32 a) { return NuASin(a); }

#include "../nu2api/numath/nuvec.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct TORPEDOPACKET { // size 0x88
  u8 count;                    // 0x00
  u8 flags;                    // 0x01
  u8 ricochet_count;           // 0x02
  u8 pickup_state;             // 0x03
  u8 target_type;              // 0x04
  u8 unknown_05[3];            // 0x05
  f32 pickup_timer;            // 0x08
  f32 ricochet_time;           // 0x0c
  f32 steal_timer;             // 0x10
  u32 pickup_data[5];          // 0x14
  u32 pickup_flags[5];         // 0x28
  NUVEC pickup_positions[5];   // 0x3c
  NUVEC ricochet_position;     // 0x78

  union { // size 0x4 by target_type (TORPEDO_TARGET_*)
    void *target;
    struct GIZMOBLOWUP *target_blowup;
    struct GIZTURRET_s *target_turret;
    struct gizobstacle_s *target_obstacle;
  }; // 0x84
} TORPEDOPACKET;

static TORPEDOPACKET TorpedoPackets[16] = {0};

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc2a0
extern "C" void InitTorpedoPackets(void) {
  memset(TorpedoPackets, 0, sizeof(TorpedoPackets));
}

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc2c0
TORPEDOPACKET *GetTorpedoPacket(void) {
  i32 index;
  for (index = 0; index < 16; ++index) {
    if ((TorpedoPackets[index].flags & 1) == 0) {
      TorpedoPackets[index].flags |= 1;
      return &TorpedoPackets[index];
    }
  }
  return NULL;
}

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc310
void FreeTorpedoPacket(TORPEDOPACKET **packet) {
  i32 index;
  if (packet == NULL || *packet == NULL) {
    return;
  }
  for (index = 0; index < 16; ++index) {
    if (*packet == &TorpedoPackets[index] &&
        (TorpedoPackets[index].flags & 1) != 0) {
      memset(&TorpedoPackets[index], 0, sizeof(TorpedoPackets[index]));
      *packet = NULL;
      return;
    }
  }
}

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel);

extern NUVEC v010;

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc3a0
void DropTorpedoPickups(TORPEDOPACKET *packet, i32 count) {
  i32 index;
  if (packet == NULL || count == 0) {
    return;
  }
  if (count > packet->count) {
    count = packet->count;
  } else if (count < 0) {
    return;
  }
  for (index = 1; index <= count; ++index) {
    AddPickups(0, 0, 1, 0, &packet->pickup_positions[packet->count - index],
               &v010, 5.0f, -1, 1.0f, 2000000.0f, NULL, 1, 0);
  }
  packet->count = (u8)(packet->count - count);
}

struct Unk004fc450Obj {
  char pad[0x15b0];
  u16 f15b0;
};
extern u16 g_unk00936474;

// FUNCTION: LEGOBATMAN 0x004fc450
i32 Unk_004fc450(Unk004fc450Obj *obj) {
  if (obj != 0 && obj->f15b0 == g_unk00936474) {
    return 1;
  }
  return 3;
}

struct nuvec_s;
struct nuhspecial_s;
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" f32 NuSpecialGetOriginRadius(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x004fc480
static nuvec_s *Unk_004fc480(char *obj, u8 type, f32 *radius) {
  if (obj != NULL) {
    switch (type) {
    case 1:
      if (radius != NULL) {
        *radius = *(f32 *)(obj + 0xb4);
      }
      return (nuvec_s *)(obj + 0x58);
    case 2:
      if (radius != NULL) {
        *radius = NuSpecialGetOriginRadius(
            (nuhspecial_s *)(*(char **)(obj + 0x1c) + 4));
      }
      return NuSpecialGetDrawPos((nuhspecial_s *)(*(char **)(obj + 0x1c) + 4));
    case 3:
      if (radius != NULL) {
        *radius = *(f32 *)(obj + 0x6c);
      }
      return (nuvec_s *)(obj + 0x28);
    case 4:
      if (radius != NULL) {
        *radius = *(f32 *)(obj + 0x1dc);
      }
      return (nuvec_s *)(obj + 0x80);
    }
  }
  return NULL;
}

extern WORLDINFO_s *WORLD;
struct Unk004fdf00Mtx {
  f32 m[16];
};
extern "C" int FUN_005f7d00(void *);
extern void NuMtxPreScaleU(void *m, f32 s);
extern int NuSpecialDrawAt(void *sp, void *mtx);

extern "C" int GizObstacles_Hit(void *world, void *obstacle, void *position,
                                void *dir, int a);
extern int GizTurrets_Hit(void *world, void *turret, void *position, void *dir,
                          int a);
extern int GizmoBlowupBlowup(void *blowup, int effects, int hit_type, int a,
                             int b, int c);

// FUNCTION: LEGOBATMAN 0x004fc520
static void FUN_004fc520(void *obj, void *pos, void *dir, u8 type) {
  if (obj != NULL) {
    switch (type) {
    case 1:
      GizmoBlowupBlowup(obj, 1, 0x0b, 1, 0, 1);
      break;
    case 2:
      GizTurrets_Hit(WORLD, obj, pos, dir, -1);
      break;
    case 3:
      GizObstacles_Hit(WORLD, obj, pos, dir, -1);
      break;
    }
  }
}

extern f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// 0x12c-byte entries of the list at world+0x5230
struct Unk004fcca0Ent {
  char pad0[0x58];
  f32 pos[3]; // 0x58
  char pad64[0xa0 - 0x64];
  u32 fa0; // 0xa0
  u32 fa4; // 0xa4
  char pada8[0x126 - 0xa8];
  u16 f126; // 0x126
  char pad128[0x12c - 0x128];
};
// 0x13c-byte entries of the list at world+0x47cc
struct Unk004fcca0Anim {
  char pad0[0x1c];
  char *f1c; // 0x1c, special at +4
  char pad20[0x108 - 0x20];
  u32 f108; // 0x108
  char pad10c[0x13a - 0x10c];
  u16 f13a; // 0x13a
};
struct Unk004fcca0AnimList {
  Unk004fcca0Anim *items; // 0x00
  char pad4[4];
  u16 count; // 0x08
};
struct Unk004fcca0World {
  char pad0[0x12c];
  u32 f12c; // 0x12c
  char pad130[0x47cc - 0x130];
  Unk004fcca0AnimList *anims; // 0x47cc
  char pad47d0[0x5228 - 0x47d0];
  i32 count; // 0x5228
  char pad522c[4];
  Unk004fcca0Ent *list; // 0x5230
};
struct CInfoEntry {
  char pad0[8];
  u64 f8; // 0x08
};
// 0x1648-byte game objects
struct Unk004fcca0Info {
  char pad0[0x24];
  u8 *f24; // 0x24, byte at +0x144
};
struct Unk004fcca0Obj {
  char pad0[0x54];
  Unk004fcca0Info *f54; // 0x54
  char pad58[0x80 - 0x58];
  f32 pos80[3]; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 f1fc; // 0x1fc
  char pad200[0x24c - 0x200];
  i8 f24c; // 0x24c
  char pad24d[0x257 - 0x24d];
  u8 f257; // 0x257
  char pad258[0x9db - 0x258];
  i8 f9db; // 0x9db
  char pad9dc[0x1310 - 0x9dc];
  u32 f1310; // 0x1310
  char pad1314[0x15b0 - 0x1314];
  u16 f15b0; // 0x15b0
  char pad15b2[0x1648 - 0x15b2];
};

// GLOBAL: LEGOBATMAN 0x009364c4
extern u16 g_unk009364c4;
// GLOBAL: LEGOBATMAN 0x009364fc
extern u16 g_unk009364fc;
// GLOBAL: LEGOBATMAN 0x0094176c
extern CInfoEntry *CInfo;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x009ca8c0
extern u32 g_unk009ca8c0;
// GLOBAL: LEGOBATMAN 0x009ce590
extern i8 g_unk009ce590;
// GLOBAL: LEGOBATMAN 0x009ce591
extern i8 g_unk009ce591;
// GLOBAL: LEGOBATMAN 0x009ce592
extern i8 g_unk009ce592;
// GLOBAL: LEGOBATMAN 0x009ce593
extern i8 g_unk009ce593;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern Unk004fcca0Obj *Player;
// GLOBAL: LEGOBATMAN 0x00ab3964
extern Unk004fcca0Obj *g_ab3964;
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

struct TorpObj {
  char pad0[0x50];
  char *f50; // 0x50
  char *f54; // 0x54
  char pad58[0x5c - 0x58];
  NUVEC position; // 0x5c
  char pad68[0x80 - 0x68];
  NUVEC collision_position; // 0x80
  char pad8c[0x1dc - 0x8c];
  f32 radius; // 0x1dc
  char pad1e0[0x1fc - 0x1e0];
  u32 flags1fc; // 0x1fc
  char pad200[0x246 - 0x200];
  u16 angle; // 0x246
  char pad248[0x24c - 0x248];
  i8 player_index; // 0x24c
  char pad24d[0x257 - 0x24d];
  u8 dead; // 0x257
  char pad258[0x114c - 0x258];
  TORPEDOPACKET *packet; // 0x114c
  char pad1150[0x1306 - 0x1150];
  i16 lean; // 0x1306
  char pad1308[0x130c - 0x1308];
  u8 f130c; // 0x130c
  char pad130d[0x1323 - 0x130d];
  u8 f1323; // 0x1323
  char pad1324[0x15b0 - 0x1324];
  u16 model; // 0x15b0
};

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00944ffc
extern f32 g_unk00944ffc;
// GLOBAL: LEGOBATMAN 0x00945000
extern f32 g_unk00945000;

extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 NuAngAdd(i32 a, i32 b);
void GetRotationAngles(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
u16 SeekRot(u16 current, u16 target, f32 rate);
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, u16 a, u16 b, void *c);

// The twin's object is the parameter itself (a local copy changes operand
// order), but GameObject_s is the shared header's type: view it in place.
#define object ((TorpObj *)obj)

// FUNCTION: LEGOBATMAN 0x004fc590
void Torpedo_UpdateJobbies(struct GameObject_s *obj) {
  TorpObj *player;
  NUVEC position;
  NUVEC direction;
  f32 distance;
  f32 distance_squared;
  f32 scale;
  f32 cos_y;
  u16 target_z;
  u16 target_y;
  i32 index;
  i32 phase;

  if (object->packet->steal_timer > 0.0f) {
    object->packet->steal_timer -= FRAMETIME;
    if (object->packet->steal_timer < 0.0f) {
      object->packet->steal_timer = 0.0f;
    }
  }

  for (index = 0; index < object->packet->count; ++index) {
    cos_y = NuCosApprox(object->packet->pickup_flags[index]);
    if (object->model == g_unk009364fc &&
        *(u32 *)((char *)g_unk00960894 + 0x12c) == g_unk009ca8c0) {
      i32 locator =
          *(i8 *)(*(char **)(object->f54 + 0x24) + object->f1323 + 0x1ee);
      if (locator >= 0 && *(i32 *)(object->f50 + locator * 4 + 0x14) != 0) {
        position = *(NUVEC *)((char *)object + locator * 0x40 + 0xbc8);
      }
    } else {
      if (object->model == g_unk00936474) {
        i32 angle = object->angle + 0x8000;
        distance = -(object->radius * (f64)1.2f);
        f64 height = object->collision_position.y;
        position.y =
            (f32)(height -
                  NuSinApprox((i32)(angle * (1.0 / 65536.0) * 360.0)) * 2.0f);
      } else {
        distance = (f32)(index * object->radius * 1.25 + object->radius * 3.0);
        position.y =
            (f32)(NuSinApprox(object->packet->pickup_flags[index]) * distance +
                  object->collision_position.y - (f64)0.075f);
      }
      position.x =
          NuSinApprox(object->packet->pickup_data[index]) * cos_y * distance +
          object->collision_position.x;
      position.z =
          NuCosApprox(object->packet->pickup_data[index]) * cos_y * distance +
          object->collision_position.z;
    }

    if (object->packet->pickup_timer < (f64)0.4f &&
        index + 1 == object->packet->count) {
      NuVecSub(&direction, &position, &object->packet->pickup_positions[index]);
      phase = (i32)(-32768.0 * (object->packet->pickup_timer / (f64)0.4f));
      scale = (f32)(1.0 - (NuSinApprox(0x4000 - phase) + 1.0) * 0.5);
      NuVecScale(&direction, &direction, scale);
      NuVecAdd(&object->packet->pickup_positions[index],
               &object->packet->pickup_positions[index], &direction);
    } else {
      object->packet->pickup_positions[index] = position;
    }

    if (index != 0) {
      target_z = (u16)object->packet->pickup_data[index - 1];
      target_y = (u16)object->packet->pickup_flags[index - 1];
    } else {
      target_z = NuAngAdd(object->angle, 0x8000);
      target_y = (u16)-object->lean;
    }
    object->packet->pickup_data[index] =
        SeekRot((u16)object->packet->pickup_data[index], target_z, 5.0f);
    object->packet->pickup_flags[index] =
        SeekRot((u16)object->packet->pickup_flags[index], target_y, 5.0f);

    if (index != 0) {
      NuVecSub(&direction, &object->packet->pickup_positions[index],
               &object->packet->pickup_positions[index - 1]);
      GetRotationAngles(&direction, &target_y, &target_z);
      AddVariableShotDebrisEffectTimed1(
          *(i32 *)(*(char **)((char *)g_unk00960894->p138 + 8) + 0x53c),
          &object->packet->pickup_positions[index - 1], 90, FRAMETIME, target_y,
          target_z, NULL);
    } else {
      AddVariableShotDebrisEffectTimed1(
          *(i32 *)(*(char **)((char *)g_unk00960894->p138 + 8) + 0x53c),
          &object->position, 90, FRAMETIME,
          (u16)(object->packet->pickup_flags[0] - 0x4000),
          (u16)(object->packet->pickup_data[0] - 0x4000), NULL);
    }
  }

  if ((object->packet->flags & 0x20) == 0 || object->packet->count == 0 ||
      object->player_index != -1) {
    return;
  }

  for (index = 0; index < 2; ++index) {
    player = ((TorpObj **)&Player)[index];
    if (player == NULL || (player->flags1fc & 0x1000) == 0 ||
        player->dead != 0 || (player->flags1fc & 0x80) == 0 ||
        (player->f130c & 0x20) != 0) {
      continue;
    }
    if (player->packet->count >= 5 || player->packet->steal_timer != 0.0f) {
      continue;
    }
    distance_squared = NuVecXZDistSqr(
        &object->packet->pickup_positions[object->packet->count - 1],
        &player->collision_position, &direction);
    if (distance_squared < g_unk00945000 * g_unk00945000) {
      ((TorpObj **)&Player)[index]
          ->packet
          ->pickup_positions[((TorpObj **)&Player)[index]->packet->count] =
          object->packet->pickup_positions[object->packet->count - 1];
      ((TorpObj **)&Player)[index]
          ->packet->pickup_data[((TorpObj **)&Player)[index]->packet->count] =
          object->packet->pickup_data[object->packet->count - 1];
      ((TorpObj **)&Player)[index]
          ->packet->pickup_flags[((TorpObj **)&Player)[index]->packet->count] =
          object->packet->pickup_flags[object->packet->count - 1];
      ++((TorpObj **)&Player)[index]->packet->count;
      ((TorpObj **)&Player)[index]->packet->pickup_timer = 0.0f;
      ((TorpObj **)&Player)[index]->packet->pickup_state = 1;
      --object->packet->count;
      ((TorpObj **)&Player)[index]->packet->steal_timer = g_unk00944ffc;
      return;
    }
  }
}
#undef object

// STUB: LEGOBATMAN 0x004fcca0
void *Unk_004fcca0(Unk004fcca0World *world, nuvec_s *pos, f32 radius,
                   u8 *out_type, i32 unused, u32 mask, Unk004fcca0Obj *self) {
  void *result;
  u8 type;
  f32 best;
  f32 d;
  i32 i;
  if (world->count == 0) {
    return 0;
  }
  result = 0;
  type = 0;
  best = radius;
  if (self == 0 || self->f24c != -1) {
    for (i = 0; i < world->count; i++) {
      Unk004fcca0Ent *e = &world->list[i];
      if ((e->fa0 & 0x4000) && (e->fa0 & 0x8000) && !(e->fa0 & 1) &&
          (e->fa0 & 0x800000) && (e->fa4 & 0x1000000)) {
        u16 t = e->f126;
        if ((t & 7) == 0 ||
            ((t &= 7) == g_unk009ce590 && *(u64 *)&mask & 0x40) ||
            (t == g_unk009ce591 && *(u64 *)&mask & 0x80) ||
            (t == g_unk009ce592 && *(u64 *)&mask & 0x100) ||
            (t == g_unk009ce593 && *(u64 *)&mask & 0x200)) {
          nuvec_s tmp;
          d = NuVecDistSqr((nuvec_s *)e->pos, pos, &tmp);
          if (d < best) {
            best = d;
            result = e;
            type = 1;
          }
        }
      }
    }
  }
  Unk004fcca0Obj *p = (Unk004fcca0Obj *)Obj;
  for (i = 0; i < HIGHGAMEOBJECT; i++, p++) {
    if ((p->f1fc & 0x1000) && p->f257 == 0) {
      if (world->f12c == g_unk009ca8c0) {
        if (self == 0 || self->f15b0 != g_unk009364fc || MiniCutCam != 0 ||
            p->f24c == -1) {
          continue;
        }
        if ((CInfo[p->f9db].f8 & 0x8000) != 0) {
          continue;
        }
      } else {
        if (p == Player || p == g_ab3964 || (CInfo[p->f9db].f8 & 0x8000) != 0 ||
            !(p->f54->f24[0x144] & 0x20) ||
            (p->f15b0 == g_unk009364c4 && !(p->f1310 & 0x20000000))) {
          continue;
        }
      }
      {
        nuvec_s tmp;
        d = NuVecDistSqr((nuvec_s *)p->pos80, pos, &tmp);
        if (d < radius && d < best) {
          best = d;
          result = p;
          type = 4;
        }
      }
    }
  }
  if (WORLD->area != 0 && world->anims != 0) {
    Unk004fcca0Anim *q = world->anims->items;
    for (i = 0; i < world->anims->count; i++, q++) {
      if ((q->f13a & 4) && (q->f13a & 2) && !(q->f13a & 0x30) && q->f1c != 0) {
        if (self != 0 && self->f15b0 == g_unk009364fc) {
          if (!MiniCutCam)
            continue;
        } else if (!(q->f108 & 0x80000))
          continue;
        nuvec_s *p = NuSpecialGetDrawPos((nuhspecial_s *)(q->f1c + 4));
        if (p != 0) {
          nuvec_s tmp;
          d = NuVecDistSqr(p, pos, &tmp);
          if (d < best) {
            best = d;
            result = q;
            type = 2;
          }
        }
      }
    }
  }
  if (result != 0) {
    if (out_type != 0) {
      *out_type = type;
    }
    return result;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ab056c
extern NUVEC v000;

extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" f32 NuVecDot(nuvec_s *a, nuvec_s *b);
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern "C" void NuMtxSetIdentity(numtx_s *m);
void FUN_006858d0(numtx_s *m, i32 angle, NUVEC *axis);
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, u16 a, u16 b, void *c);

struct TorpBoltOwner {
  char pad0[0x80];
  NUVEC position; // 0x80
  char pad8c[0x1dc - 0x8c];
  f32 bounds_radius; // 0x1dc
  char pad1e0[0x24c - 0x1e0];
  i8 player_index; // 0x24c
  char pad24d[0x964 - 0x24d];
  f32 f964; // 0x964
  char pad968[0x114c - 0x968];
  TORPEDOPACKET *packet; // 0x114c
};
struct TorpBolt {
  char pad0[4];
  TorpBoltOwner *owner; // 0x04
  f32 orientation[16];  // 0x08
  char pad48[0x88 - 0x48];
  NUVEC position; // 0x88
  char pad94[0xa0 - 0x94];
  NUVEC velocity;  // 0xa0
  NUVEC direction; // 0xac
  char padb8[0xc8 - 0xb8];
  f32 time;     // 0xc8
  f32 speed;    // 0xcc
  f32 lifetime; // 0xd0
  char padd4[4];
  f32 collision_radius; // 0xd8
  char paddc[0xf0 - 0xdc];
  i32 target_arg;  // 0xf0
  u32 target_mask; // 0xf4
  char padf8[0x108 - 0xf8];
  NUVEC bounds_min; // 0x108
  NUVEC bounds_max; // 0x114
};
struct TorpBoltType {
  char pad0[0x14];
  f32 lifetime; // 0x14
};

float SeekLinearF(float current, float target, float step);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
u16 SeekRot(u16 current, u16 target, f32 rate);
struct BoltTypeKw_s *BoltType_FindByName(char *name, struct BTWorld_s *world);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x009450dc
extern f32 g_unk009450dc;

// FUNCTION: LEGOBATMAN 0x004fd180
void HomeNearestTorpTarget(TorpBolt *bolt, TORPEDOPACKET *packet) {
  TorpBoltType *type = (TorpBoltType *)BoltType_FindByName(
      *(char **)bolt, (struct BTWorld_s *)g_unk00960894);
  u16 target_y;
  u16 target_x;
  void *target;
  u8 target_type;
  i32 angles[3];
  NUVEC delta;
  u16 current_x;
  f32 range;
  f32 seek;
  f32 matrix[16];
  u16 current_y;
  f32 height;
  nuvec_s *target_position = NULL;
  f32 time;
  f32 lifetime_now;

  if (packet == NULL || (packet->flags & 8) != 0) {
    return;
  }
  time = bolt->time;
  lifetime_now = bolt->lifetime;
  range = bolt->speed * (lifetime_now - time);
  if (packet->target != NULL) {
    target_type = packet->target_type;
    target = packet->target;
  } else {
    target = Unk_004fcca0((Unk004fcca0World *)g_unk00960894, &bolt->position,
                          range * range, &target_type, bolt->target_arg,
                          bolt->target_mask, (Unk004fcca0Obj *)bolt->owner);
  }
  if (target != NULL) {
    switch (target_type) {
    case 1:
      target_position = (nuvec_s *)((char *)target + 0x58);
      break;
    case 2:
      target_position = NuSpecialGetDrawPos(
          (nuhspecial_s *)(*(char **)((char *)target + 0x1c) + 4));
      break;
    case 3:
      target_position = (nuvec_s *)((char *)target + 0x28);
      break;
    case 4:
      target_position = (nuvec_s *)((char *)target + 0x80);
      break;
    }
    if (target_position != NULL) {
      NuVecSub(&delta, target_position, &bolt->position);
    } else {
      delta = v000;
    }
    height = (f32)(delta.y + (f64)0.1f);
    delta.y = 0.0f;
    f32 travel_time = (f32)(NuVecMag(&delta) / bolt->speed + (f64)0.05f);
    if (bolt->time == 0.0f) {
      bolt->velocity.y = -2.0f;
    } else if ((!(bolt->time < 0.5f) || bolt->owner == NULL ||
                !(bolt->owner->f964 <= 0.0f)) &&
               (packet->flags & 0x10) == 0) {
      FindAnglesXY(&bolt->velocity, &current_x, &current_y);
      bolt->velocity.x = 0.0f;
      bolt->velocity.y = 0.0f;
      bolt->velocity.z = bolt->speed;
      delta.y = height;
      NuVecNorm(&delta, &delta);
      FindAnglesXY(&delta, &target_x, &target_y);
      seek = (f32)((NuCosApprox((i32)(bolt->time / type->lifetime * 16384.0 +
                                      32768.0)) +
                    1.0) *
                   (bolt->time * 25.0));
      target_x = SeekRot(current_x, target_x, seek);
      target_y = SeekRot(current_y, target_y, seek);
      NuMtxSetIdentity((numtx_s *)matrix);
      angles[0] = target_x;
      angles[1] = target_y;
      FUN_006921e0((numtx_s *)matrix, angles);
      NuVecMtxRotate(&bolt->velocity, &bolt->velocity, (numtx_s *)matrix);
      NuVecNorm(&bolt->direction, &bolt->velocity);
      f64 lifetime = (f64)bolt->time + (f64)travel_time;
      if (bolt->lifetime < lifetime && (packet->flags & 8) == 0) {
        bolt->lifetime = (f32)lifetime;
      }
    }
    packet->flags |= 4;
    packet->target = target;
    packet->target_type = target_type;
  } else if (bolt->time == 0.0f) {
    bolt->velocity.y = (f32)(bolt->velocity.y - 2.0);
  } else if (!(bolt->time < 0.5f) && bolt->owner != NULL) {
    NuVecDist(&bolt->owner->position, &bolt->position, &delta);
    bolt->velocity.y =
        SeekLinearF(bolt->velocity.y, delta.y, FRAMETIME * g_unk009450dc);
  }
}

// Returns an i16 in the original, as jumping_unk.cpp's Jumping_AcosFromSin.
static __inline i16 TorpedoACos(f32 ratio) {
  return 0x4000 - ((i16 (*)(f32))NuASin)(ratio);
}

void *GetTurretTorpedoPacket();

// FUNCTION: LEGOBATMAN 0x004fd630
void Torpedo_InitRicochet(TorpBolt *bolt, NUVEC *position) {
  TORPEDOPACKET *packet;
  if (bolt != NULL &&
      ((bolt->owner != NULL && (packet = bolt->owner->packet) != NULL) ||
       (packet = (TORPEDOPACKET *)GetTurretTorpedoPacket()) != NULL) &&
      packet->target == NULL) {
    if (packet->ricochet_count > 0) {
      packet->flags |= 0x10;
    } else {
      packet->flags |= 8;
      packet->ricochet_position = *position;
      packet->ricochet_time = 0.0f;
      packet->ricochet_count++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004fd6b0
void Torpedo_Ricochet(TorpBolt *bolt, TORPEDOPACKET *packet) {
  NUVEC axis;
  f32 matrix[16];
  f32 lengths;
  f32 dot;
  f32 ratio;
  f64 velocity_length;
  i32 angle;
  u8 flags;

  if (bolt == NULL || packet == NULL) {
    return;
  }
  flags = packet->flags;
  if ((flags & 8) != 0 && packet->ricochet_time == 0.0f) {
    NuVecCross(&axis, &packet->ricochet_position, &bolt->velocity);
    NuVecNorm(&axis, &axis);
    NuMtxSetIdentity((numtx_s *)matrix);
    velocity_length = NuVecMag(&bolt->velocity);
    lengths = (f32)(NuVecMag(&packet->ricochet_position) * velocity_length);
    dot = NuVecDot(&packet->ricochet_position, &bolt->velocity);
    ratio = NuFdiv(dot, lengths);
    angle = TorpedoACos(ratio);
    FUN_006858d0((numtx_s *)matrix, 2 * (0x4000 - angle), &axis);
    NuVecMtxRotate(&bolt->velocity, &bolt->velocity, (numtx_s *)matrix);
    NuVecScale(&bolt->velocity, &bolt->velocity, 0.8f);
    bolt->speed = (f32)(bolt->speed * (f64)0.8f);
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(char **)((char *)g_unk00960894->p138 + 8) + 0x2a8),
        &bolt->position, 60, FRAMETIME, 0, 0, NULL);
    packet->ricochet_time += FRAMETIME;
    packet->flags |= 0x10;
  } else if ((flags & 8) != 0 && packet->ricochet_time < (f64)0.2f) {
    packet->ricochet_time += FRAMETIME;
  } else if ((flags & 8) != 0) {
    packet->flags = flags & ~0x18;
    packet->ricochet_position = v000;
  }
  bolt->lifetime = (f32)(bolt->time + (f64)0.0001f);
}

extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" f32 NuVecMagSqr(nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x004fd8e0
void TorpedoHitTarget(TorpBolt *bolt, TORPEDOPACKET *packet) {
  nuvec_s *target_position;
  NUVEC delta;
  f32 radius;
  i32 player;
  if (packet == NULL) {
    return;
  }
  if (packet->target != NULL) {
    target_position =
        Unk_004fc480((char *)packet->target, packet->target_type, &radius);
    if (target_position != NULL) {
      NuVecSub((nuvec_s *)&delta, target_position, (nuvec_s *)&bolt->position);
      if (NuVecMagSqr((nuvec_s *)&delta) < radius * radius) {
        player = bolt->owner != NULL ? bolt->owner->player_index : -1;
        FUN_004fc520(packet->target, &bolt->position, (void *)player,
                     packet->target_type);
      }
    }
  }
  packet->flags = 1;
}

void HomeNearestTorpTarget(TorpBolt *bolt, TORPEDOPACKET *packet);
void Bolt_End(struct bolt_s *bolt, i32 run_callback);
i32 FUN_005eb160(struct bolt_s *bolt, NUVEC *points, NUVEC *minimum,
                 NUVEC *maximum, f32 radius, i32 flags);

// FUNCTION: LEGOBATMAN 0x004fd9a0
void Unk_004fd9a0(void) {}

// FUNCTION: LEGOBATMAN 0x004fda20
void Torpedo_UpdateBolt(TorpBolt *bolt) {
  TORPEDOPACKET *packet;
  f32 radius;

  packet = bolt->owner != NULL && bolt->owner->packet != NULL
               ? bolt->owner->packet
               : (TORPEDOPACKET *)GetTurretTorpedoPacket();
  if (packet == NULL) {
    return;
  }

  HomeNearestTorpTarget(bolt, packet);

  if (packet->target != NULL) {
    nuvec_s *target =
        Unk_004fc480((char *)packet->target, packet->target_type, &radius);
    if (target != NULL) {
      NUVEC diff;
      NuVecSub(&diff, target, &bolt->position);
      if (NuVecMagSqr(&diff) < radius * radius) {
        Bolt_End((struct bolt_s *)bolt, 1);
      }
    }
  }

  if (bolt->time >= bolt->lifetime && (packet->flags & 8) != 0) {
    NUVEC offset;
    NUVEC points;
    offset.x = offset.y = 0.0f;
    offset.z = bolt->collision_radius * 2.0f;
    NuVecMtxRotate(&offset, &offset, (numtx_s *)bolt->orientation);
    NuVecSub(&points, &bolt->position, &offset);
    if (!FUN_005eb160((struct bolt_s *)bolt, &points, &bolt->bounds_min,
                      &bolt->bounds_max, bolt->collision_radius, 0)) {
      Torpedo_Ricochet(bolt, packet);
    }
  }

  if (bolt->time > 20.0f) {
    Bolt_End((struct bolt_s *)bolt, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x004fdbc0
f32 Torpedo_Scale(TorpBolt *bolt) {
  if (bolt != NULL && bolt->owner != NULL) {
    f32 scale = bolt->owner->bounds_radius * 8.0;
    return scale;
  }
  return 3.0f;
}

struct Unk004fdce0BoltSys {
  char pad0[0x18];
  i32 (*shoot_direction)(char *object, nuvec_s *direction, void *bolt); // 0x18
};
struct Unk004fdce0Bolt {
  char pad0[0xf0];
  u64 f0; // 0xf0
  u32 f8; // 0xf8
};
extern Unk004fdce0BoltSys *g_unk00962094;
extern i32 g_unk00961c0c, g_unk00961c10, g_unk00961c38, g_unk00961c3c,
    g_unk00961c40, g_unk00961c44;
extern u16 g_unk009364c0, g_unk0093648c, g_unk009364c4, g_unk00936548;
Unk004fdce0Bolt *FUN_005ebf50(char *owner, nuvec_s *pos, f32 *mtx, i32 type_id,
                              u32 hit_flags);
void Hint_SetComplete(i32 id);

struct Unk004fdce0Obj {
  char pad0[0x1fc];
  union {
    u32 f1fc; // 0x1fc
    struct {
      u32 f1fc_low : 7;
      u32 player_active : 1;
    };
  };
  char pad1[0x114c - 0x200];
  char *f114c; // 0x114c
  char pad2[0x15b0 - 0x1150];
  u16 f15b0; // 0x15b0
  char pad3[0x1600 - 0x15b2];
  i16 f1600; // 0x1600
};

// FUNCTION: LEGOBATMAN 0x004fdce0
void FUN_004fdce0(Unk004fdce0Obj *obj) {
  nuvec_s pos;
  f32 m[16];
  Unk004fdce0Bolt *bolt;
  u16 angle;
  nuvec_s dir;
  pos = *(nuvec_s *)(obj->f114c + (*(u8 *)obj->f114c + 4) * 0xc);
  angle = g_unk00962094->shoot_direction((char *)obj, &dir, 0);
  NuMtxSetRotationYInline(m, angle);
  bolt = 0;
  if (obj->f1600 >= 0) {
    bolt = FUN_005ebf50((char *)obj, &pos, m, obj->f1600, 0);
  } else if (WORLD != 0 && WORLD->area != 0 &&
             (*((u8 *)WORLD->area + 0x7c) & 4) != 0) {
    bolt = FUN_005ebf50((char *)obj, &pos, m, g_unk00961c0c, 0);
  } else if (obj->f15b0 == g_unk009364c0) {
    bolt = FUN_005ebf50((char *)obj, &pos, m, g_unk00961c38, 0);
  } else if (obj->f15b0 == g_unk00936474) {
    bolt = FUN_005ebf50((char *)obj, &pos, m, g_unk00961c3c, 0);
  } else if (obj->f15b0 == g_unk0093648c) {
    bolt = FUN_005ebf50((char *)obj, &pos, m, g_unk00961c40, 0);
  } else if (obj->f15b0 == g_unk009364c4 || obj->f15b0 == g_unk00936548) {
    bolt = FUN_005ebf50((char *)obj, &pos, m, g_unk00961c44, 0);
  }
  if (bolt == 0) {
    bolt = FUN_005ebf50((char *)obj, &pos, m, g_unk00961c10, 0);
  }
  if (bolt != 0) {
    bolt->f0 |= 0x400000000ULL;
    bolt->f8 |= 0x100000;
  }
  obj->f114c[0]--;
  obj->f114c[1] |= 2;
  if (obj->player_active && obj->f15b0 == g_unk0093648c) {
    Hint_SetComplete(0x1f2);
  } else if (obj->player_active && obj->f15b0 == g_unk00936474) {
    Hint_SetComplete(0x1ed);
  }
}

// FUNCTION: LEGOBATMAN 0x004fdf00
int Unk_004fdf00(Unk004fdf00Mtx *mtx) {
  int r = FUN_005f7d00(mtx);
  if (r != 0) {
    if (WORLD->lev_objs[0x6e].active != 0) {
      Unk004fdf00Mtx tmp = *mtx;
      NuMtxPreScaleU(&tmp, 4.0f);
      NuSpecialDrawAt(&WORLD->lev_objs[0x6e].special, &tmp);
    }
  }
  return r;
}

struct nuvec_s;
struct numtx_s {
  f32 m[16];
};
struct BTWorld_s;
struct BoltTypeKw_s {
  u8 pad0[0x20];
  f32 scale; // 0x20
};
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
i32 RotDiff(u16 current, u16 target);
i32 FUN_0073c990(f64 v);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxPreScaleU(numtx_s *m, f32 s);

// GLOBAL: LEGOBATMAN 0x00969630
extern numtx_s g_unk00969630;
// GLOBAL: LEGOBATMAN 0x009364fc
extern u16 g_unk009364fc;
// GLOBAL: LEGOBATMAN 0x009364c0
extern u16 g_unk009364c0;
// GLOBAL: LEGOBATMAN 0x00936474
extern u16 g_unk00936474;
// GLOBAL: LEGOBATMAN 0x0093648c
extern u16 g_unk0093648c;
// GLOBAL: LEGOBATMAN 0x009364c4
extern u16 g_unk009364c4;
// GLOBAL: LEGOBATMAN 0x00936548
extern u16 g_unk00936548;
// GLOBAL: LEGOBATMAN 0x00961c34
extern i32 g_unk00961c34;
// GLOBAL: LEGOBATMAN 0x00961c38
extern i32 g_unk00961c38;
// GLOBAL: LEGOBATMAN 0x00961c3c
extern i32 g_unk00961c3c;
// GLOBAL: LEGOBATMAN 0x00961c40
extern i32 g_unk00961c40;
// GLOBAL: LEGOBATMAN 0x00961c44
extern i32 g_unk00961c44;

struct BoltSlotFind;
BoltSlotFind *Bolt_Find(i32 type, nuvec_s *pos, void *owner);
struct nupad_s;
struct CHEAT_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumble(nupad_s *pad, float strength, i32);
void NewBuzz(nupad_s *pad, float duration, i32);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 qrand(void);
void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);
// GLOBAL: LEGOBATMAN 0x00961c0c
extern i32 g_unk00961c0c;
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);
struct Owner004919b0;
struct Entry004919b0 {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  f32 f1c;     // 0x1c
  char pad20[0x28 - 0x20];
  u16 type; // 0x28
  char pad2a[0x2d - 0x2a];
  u8 flags; // 0x2d
  char pad2e[2];
};
Entry004919b0 *GizTorpMachine_FindNearest(Owner004919b0 *owner, nuvec_s *pos,
                                          f32 *out_dist);
void FUN_005d4220(void);
// GLOBAL: LEGOBATMAN 0x009371d0
extern CHEAT_s g_unk009371d0;
// GLOBAL: LEGOBATMAN 0x0093e824
extern f32 g_unk0093e824;
// GLOBAL: LEGOBATMAN 0x009c8fe8
extern f32 g_unk009c8fe8;
// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
// GLOBAL: LEGOBATMAN 0x00960ce8
extern f32 g_unk00960ce8;
// GLOBAL: LEGOBATMAN 0x00859b84
extern char g_unk00859b84[];

struct Unk004fe0c0Info {
  char pad0[4];
  u8 f4; // 0x04
  char pad5[0x24 - 5];
  u8 *f24; // 0x24, byte at +0x144
};
struct Unk004fe0c0Obj {
  char pad0[0x54];
  Unk004fe0c0Info *f54; // 0x54
  char pad58[0x5c - 0x58];
  NUVEC position; // 0x5c
  char pad68[0x80 - 0x68];
  NUVEC collision_position; // 0x80
  char pad8c[0x1fc - 0x8c];
  union {
    u32 flags1fc; // 0x1fc
    struct {
      u32 flags1fc_low : 7;
      u32 player_active : 1;
    };
  };
  char pad200[0x24c - 0x200];
  i8 player_index; // 0x24c
  char pad24d[0x257 - 0x24d];
  u8 dead; // 0x257
  char pad258[0x9db - 0x258];
  i8 f9db; // 0x9db
  char pad9dc[0xb6c - 0x9dc];
  f32 target_timer; // 0xb6c
  char padb70[0x112c - 0xb70];
  nupad_s **pad; // 0x112c
  char pad1130[0x114c - 0x1130];
  TORPEDOPACKET *packet; // 0x114c
  char pad1150[0x1208 - 0x1150];
  f32 cooldown; // 0x1208
  char pad120c[0x130c - 0x120c];
  u32 f130c; // 0x130c
  char pad1310[0x1323 - 0x1310];
  u8 f1323; // 0x1323
  char pad1324[0x140c - 0x1324];
  u32 f140c; // 0x140c
  char pad1410[0x15b0 - 0x1410];
  u16 model; // 0x15b0
  char pad15b2[0x1600 - 0x15b2];
  i16 bolt_type; // 0x1600
};

// FUNCTION: LEGOBATMAN 0x004fe0b0
static __declspec(noinline) void Unk_004fe0b0(f32 *dst) {
  NuMtxCopyInline(dst, (f32 *)&g_unk00969630);
}

// Keeps Unk_004fe0b0 alive and static until its caller is in this file.
void Unk_InlineUser_004fe0b0(f32 *dst) { Unk_004fe0b0(dst); }

// FUNCTION: LEGOBATMAN 0x004fe0c0
void Unk_004fe0c0(Unk004fe0c0Obj *obj, i32 fire, f32 fire_cooldown) {
  if (obj->packet == NULL) {
    return;
  }
  f32 distance;
  if (obj->cooldown > 0.0f) {
    obj->cooldown -= FRAMETIME;
  }
  if (obj->bolt_type >= 0 && Bolt_Find(obj->bolt_type, 0, obj) != 0) {
    obj->packet->flags |= 2;
  } else if (g_unk00960894 != 0 && g_unk00960894->area != 0 &&
             (*((u8 *)g_unk00960894->area + 0x7c) & 4) != 0 &&
             Bolt_Find(g_unk00961c0c, 0, obj) != 0) {
    obj->packet->flags |= 2;
  } else if (Bolt_Find(g_unk00961c38, 0, obj) != 0) {
    obj->packet->flags |= 2;
  } else if (Bolt_Find(g_unk00961c3c, 0, obj) != 0) {
    obj->packet->flags |= 2;
  } else if (Bolt_Find(g_unk00961c40, 0, obj) != 0) {
    obj->packet->flags |= 2;
  } else if (Bolt_Find(g_unk00961c44, 0, obj) != 0) {
    obj->packet->flags |= 2;
  } else if (Bolt_Find(g_unk00961c34, 0, obj) != 0) {
    obj->packet->flags |= 2;
  } else {
    obj->packet->flags &= ~2;
  }
  if (fire != 0 && (obj->f9db == -1 || (CInfo[obj->f9db].f8 & 0x20) != 0) &&
      obj->cooldown <= 0.0f && obj->dead == 0 &&
      (obj->packet->flags & 2) == 0 && obj->packet->pickup_timer >= (f64)0.4f &&
      (obj->player_index == -1 || (obj->flags1fc & 0x80) != 0) &&
      obj->packet->count > 0 && obj->packet->pickup_timer >= (f64)0.4f) {
    if (obj->model == g_unk009364fc &&
        *(u32 *)((char *)g_unk00960894 + 0x12c) == g_unk009ca8c0) {
      obj->f1323 ^= 1;
    }
    GameAudio_PlaySfx(0xc8, &obj->collision_position, 0, 0);
    NewRumble(*obj->pad, 0.25f, 0);
    NewBuzzFrames(*obj->pad, 2, 0);
    obj->f130c |= 0x10000000;
    obj->cooldown = fire_cooldown;
    obj->f140c |= 0x8000;
    obj->packet->ricochet_count = 0;
    if (obj->player_active && obj->model == g_unk0093648c) {
      Hint_SetComplete(0x1f2);
    } else if (obj->player_active && obj->model == g_unk00936474) {
      Hint_SetComplete(0x1ed);
    } else if (obj->player_active && obj->model == g_unk009364c0) {
      Hint_SetComplete(0x1ee);
    } else if (obj->player_active && obj->model == g_unk009364c4) {
      Hint_SetComplete(0x1f0);
    }
  }
  i32 maximum = obj->model == g_unk00936474 ? 1 : 3;
  while (obj->packet->count > maximum) {
    if (g_unk00960894 != 0 && g_unk00960894->area != 0 &&
        (*((u8 *)g_unk00960894->area + 0x7c) & 4) != 0) {
      AddVariableShotDebrisEffect(
          *(i32 *)(*(char **)((char *)g_unk00960894->p138 + 8) + 0x2bc),
          &obj->packet->pickup_positions[obj->packet->count], 30, 0, 0);
    } else {
      AddVariableShotDebrisEffect(
          *(i32 *)(*(char **)((char *)g_unk00960894->p138 + 8) + 0x2a8),
          &obj->packet->pickup_positions[obj->packet->count], 30, 0, 0);
    }
    --obj->packet->count;
  }
  if (obj->packet->pickup_timer < (f64)0.4f) {
    obj->packet->pickup_timer += FRAMETIME;
    if (obj->packet->pickup_timer >= (f64)0.4f) {
      obj->packet->pickup_state = 0;
    }
  } else if (obj->model == g_unk00936474 && (obj->flags1fc & 0x80) != 0 &&
             obj->cooldown <= 0.0f && obj->dead == 0 &&
             (obj->packet->flags & 2) == 0 && obj->packet->count < maximum) {
    obj->packet->pickup_positions[obj->packet->count] = obj->position;
    ++obj->packet->count;
    obj->packet->pickup_timer = 0.0f;
  } else if (Cheat_IsOn(&g_unk009371d0) != 0 && (obj->flags1fc & 0x80) != 0 &&
             obj->cooldown <= 0.0f && obj->dead == 0 &&
             (obj->packet->flags & 2) == 0 && obj->packet->count < maximum &&
             (obj->f54->f24[0x144] & 4) != 0) {
    obj->packet->pickup_positions[obj->packet->count] = obj->position;
    ++obj->packet->count;
    obj->packet->pickup_timer = 0.0f;
    obj->packet->pickup_state = 0;
  } else if (obj->packet->count < maximum && (obj->f54->f24[0x144] & 4) != 0) {
    Entry004919b0 *machine = GizTorpMachine_FindNearest(
        (Owner004919b0 *)g_unk00960894, &obj->collision_position, &distance);
    if (machine != NULL && (machine->flags & 1) != 0 &&
        (machine->type == 0 ||
         (machine->type == 1 && (obj->f54->f4 & 4) == 0) ||
         (machine->type == 2 && (obj->f54->f4 & 4) != 0))) {
      if (distance < g_unk0093e824 ||
          ((machine->flags & 8) != 0 && distance < g_unk009c8fe8)) {
        if (distance < g_unk0093e824) {
          machine->flags |= 8;
        }
        NewRumble(*obj->pad,
                  (f32)(qrand() * (f64)(1.0f / 65535.0f) * (f64)0.4f), 0);
        if (obj->packet->count < maximum) {
          NewBuzz(*obj->pad, 0.1f, 0);
          obj->packet->pickup_positions[obj->packet->count] = machine->pos;
          ++obj->packet->count;
          machine->f1c = 0.0f;
          obj->packet->pickup_timer = 0.0f;
          obj->packet->pickup_state = 0;
        }
      }
      if (distance >= g_unk009c8fe8) {
        machine->flags &= ~8;
      }
    }
  }
  Torpedo_UpdateJobbies((struct GameObject_s *)obj);
  if (obj->packet->count == 0) {
    return;
  }
  BoltTypeKw_s *type;
  if (obj->bolt_type >= 0) {
    type = BoltType_FindByID(obj->bolt_type, (BTWorld_s *)g_unk00960894);
  } else if (g_unk00960894 != 0 && g_unk00960894->area != 0 &&
             (*((u8 *)g_unk00960894->area + 0x7c) & 4) != 0) {
    type = BoltType_FindByID(g_unk00961c0c, (BTWorld_s *)g_unk00960894);
  } else if (obj->model == g_unk009364c0) {
    type = BoltType_FindByID(g_unk00961c38, (BTWorld_s *)g_unk00960894);
  } else if (obj->model == g_unk00936474) {
    type = BoltType_FindByID(g_unk00961c3c, (BTWorld_s *)g_unk00960894);
  } else if (obj->model == g_unk0093648c) {
    type = BoltType_FindByID(g_unk00961c40, (BTWorld_s *)g_unk00960894);
  } else if (obj->model == g_unk009364c4 || obj->model == g_unk00936548) {
    type = BoltType_FindByID(g_unk00961c44, (BTWorld_s *)g_unk00960894);
  } else {
    return;
  }
  if (type == NULL) {
    return;
  }
  f32 range = *(f32 *)((char *)type + 0x14) * *(f32 *)((char *)type + 0x10);
  range *= range;
  void *target;
  u8 target_type;
  if ((obj->packet->flags & 2) != 0 && obj->packet->target != NULL) {
    target = obj->packet->target;
    target_type = obj->packet->target_type;
  } else {
    target = Unk_004fcca0((Unk004fcca0World *)g_unk00960894, &obj->position,
                          range, &target_type, *(i32 *)((char *)type + 0x58),
                          *(u32 *)((char *)type + 0x5c), (Unk004fcca0Obj *)obj);
  }
  if (target != NULL) {
    if (target == obj->packet->target) {
      f32 timer = FRAMETIME + obj->target_timer;
      obj->target_timer = timer;
      if (obj->target_timer > 0.25f) {
        obj->target_timer = 0.25f;
      }
    } else if (!(obj->target_timer > 0.0f) || obj->packet->target == NULL) {
      obj->packet->target = target;
      obj->packet->target_type = target_type;
      obj->target_timer = 0.0f;
    } else {
      f32 timer = obj->target_timer - 2.0f * FRAMETIME;
      obj->target_timer = timer;
      if (timer < 0.0f) {
        obj->target_timer = 0.0f;
      }
    }
  } else if ((obj->packet->flags & 6) == 0) {
    if (obj->target_timer > 0.0f) {
      f32 timer = obj->target_timer - 2.0f * FRAMETIME;
      obj->target_timer = timer;
      if (timer < 0.0f) {
        obj->target_timer = 0.0f;
      }
    } else {
      obj->packet->target = NULL;
      obj->packet->target_type = 0;
    }
  }
  if ((obj->flags1fc & 0x80) != 0 && obj->packet->target != NULL &&
      obj->target_timer > 0.0f) {
    nuvec_s *position = NULL;
    switch (obj->packet->target_type) {
    case 1:
      position = (nuvec_s *)((char *)obj->packet->target + 0x58);
      break;
    case 2:
      position = NuSpecialGetDrawPos(
          (nuhspecial_s *)(*(char **)((char *)obj->packet->target + 0x1c) + 4));
      break;
    case 3:
      position = (nuvec_s *)((char *)obj->packet->target + 0x28);
      break;
    case 4:
      position = (nuvec_s *)((char *)obj->packet->target + 0x80);
      break;
    }
    if (position != NULL) {
      f64 scale = g_unk00960894->area != 0
                      ? *(f32 *)((char *)g_unk00960894->area + 0xb8)
                      : AreaPickupScale;
      void *message =
          AddGameMessage(g_unk00859b84, position, scale * g_unk00960ce8, 0,
                         0.0f, 0xff, 0, 0xff, 0x10c7, 0.0f);
      if (message != NULL) {
        ((char *)message)[0x102] = 4;
        *(void **)((char *)message + 0x110) = (void *)FUN_005d4220;
      }
    }
  }
}

struct Unk004fecd0Obj {
  char pad0[0x246];
  u16 f246; // 0x246
  char pad248[0x114c - 0x248];
  TORPEDOPACKET *packet; // 0x114c
  char pad1150[0x159e - 0x1150];
  u16 f159e; // 0x159e
  char pad15a0[0x15b0 - 0x15a0];
  u16 f15b0; // 0x15b0
};

// FUNCTION: LEGOBATMAN 0x004fecd0
void Unk_004fecd0(Unk004fecd0Obj *obj) {
  f32 mbuf[16];
  numtx_s &matrix = *(numtx_s *)mbuf;
  i32 index;
  if (obj->packet == 0 || obj->f15b0 == g_unk009364fc) {
    return;
  }
  for (index = 0; index < obj->packet->count; index++) {
    u16 pitch = obj->f159e;
    i32 id;
    BoltTypeKw_s *bolt;
    f32 scale;
    if (obj->packet->pickup_timer < (f64)0.4f &&
        index == obj->packet->count - 1) {
      pitch = (u16)((f64)RotDiff(0, pitch) *
                    (f64)NuSinApprox((i32)(obj->packet->pickup_timer /
                                           (f64)0.4f * 16384.0)));
    }
    matrix.m[0] = g_unk00969630.m[0];
    matrix.m[1] = g_unk00969630.m[1];
    matrix.m[2] = g_unk00969630.m[2];
    matrix.m[3] = g_unk00969630.m[3];
    matrix.m[4] = g_unk00969630.m[4];
    matrix.m[5] = g_unk00969630.m[5];
    matrix.m[6] = g_unk00969630.m[6];
    matrix.m[7] = g_unk00969630.m[7];
    matrix.m[8] = g_unk00969630.m[8];
    matrix.m[9] = g_unk00969630.m[9];
    matrix.m[10] = g_unk00969630.m[10];
    matrix.m[11] = g_unk00969630.m[11];
    matrix.m[12] = g_unk00969630.m[12];
    matrix.m[13] = g_unk00969630.m[13];
    matrix.m[14] = g_unk00969630.m[14];
    matrix.m[15] = g_unk00969630.m[15];
    NuMtxPreRotateX(&matrix, 0x4000 - pitch);
    NuMtxRotateYInline(matrix.m, obj->f246);
    NuMtxTranslate(&matrix, (nuvec_s *)&obj->packet->pickup_positions[index]);
    if (obj->f15b0 == g_unk009364c0) {
      id = g_unk00961c38;
    } else if (obj->f15b0 == g_unk00936474) {
      id = g_unk00961c3c;
    } else if (obj->f15b0 == g_unk0093648c) {
      id = g_unk00961c40;
    } else if (obj->f15b0 == g_unk009364c4 || obj->f15b0 == g_unk00936548) {
      id = g_unk00961c44;
    } else {
      id = g_unk00961c34;
    }
    bolt = BoltType_FindByID(id, (BTWorld_s *)WORLD);
    scale = bolt ? bolt->scale : 1.0f;
    NuMtxPreScaleU(&matrix, scale);
    if (WORLD->lev_objs[0x68].active && obj->f15b0 == g_unk009364c0) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x68].special, &matrix);
    }
    if (WORLD->lev_objs[0x69].active && obj->f15b0 == g_unk00936474) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x69].special, &matrix);
    }
    if (WORLD->lev_objs[0x6a].active && obj->f15b0 == g_unk0093648c) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x6a].special, &matrix);
    }
    if (WORLD->lev_objs[0x6b].active &&
        (obj->f15b0 == g_unk009364c4 || obj->f15b0 == g_unk00936548)) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x6b].special, &matrix);
      if (WORLD->lev_objs[0x6f].active) {
        NuSpecialDrawAt(&WORLD->lev_objs[0x6f].special, &matrix);
      }
    } else if (WORLD->lev_objs[0x6d].active) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x6d].special, &matrix);
    }
  }
}
