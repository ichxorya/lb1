// gameapi/unk_00659930.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <stdlib.h>

// FUNCTION: LEGOBATMAN 0x00659930
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00659950
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006599f0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00659a00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00659930(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk0065a0a0Entry {
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  char pad[0x18];
};
extern Unk0065a0a0Entry g_unk00ad1d60[];

struct Unk0065a0a0Obj {
  char pad0[0x5c];
  f32 f5c;
  f32 pad60;
  f32 f64;
  char pad68[0x24c - 0x68];
  char kind;
  char pad24d[0x1440 - 0x24d];
  f32 o1440;
  f32 pad1444;
  f32 o1448;
};

extern double g_unk00851078;

struct Unk00659cc0Sys;
struct Unk00659cc0World {
  char pad0[0x2b0c];
  Unk00659cc0Sys *gizmoSys;
};
struct Unk00659cc0Data {
  char pad0[0xc4];
  char f_c4;
};
typedef void *(*Unk00659cc0Fn)(void *, void *);
extern Unk00659cc0Fn g_unk00ad1d58;
extern i32 obstacle_gizmotype_id;
extern Unk00659cc0World *g_unk00960894;
void *GizmoFindByData(Unk00659cc0Sys *sys, i32 type_id, void *data);
i32 GizmoGetOutput(Unk00659cc0Sys *sys, void *gizmo, i32 a, i32 b);

struct Unk659c10Inner {
  char pad0[0x84];
  u32 flags;
};
struct Unk659c10Obj {
  char pad0[0x5a];
  i16 f5a;
  char pad5c[0x9bc - 0x5c];
  Unk659c10Inner *f9bc;
  char pad9c0[0x9db - 0x9c0];
  char b9db;
};
extern i32 g_unk009604b4;
extern i32 g_unk009675c4;
i32 FUN_00659a20(Unk659c10Obj *obj, i32 *out_angle, i32 *out_type,
                 i32 *out_diff, i32 force);

struct Unk659a20Pad {
  char pad0[0x28];
  f32 f28;
};
struct Unk659a20Obj {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x24c - 0x5c];
  u8 b24c;
  char pad24d[0x8b4 - 0x24d];
  f32 f8b4;
  f32 f8b8;
  f32 f8bc;
  char b8c0;
  char pad8c1[0x9d0 - 0x8c1];
  u16 h9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[0x9df - 0x9dc];
  u8 b9df;
  char pad9e0[0x112c - 0x9e0];
  Unk659a20Pad *f112c;
  char pad1130[0x1414 - 0x1130];
  u32 f1414;
  char pad1418[0x15c0 - 0x1418];
  u8 b15c0;
};
struct Unk659a20Climb {
  u32 flags;
  char pad4[0x1c - 4];
};
extern i32 g_unk009604bc;
extern i32 g_unk009604b8;
extern i16 g_unk00961928;
extern i16 g_unk0096192c;
extern Unk659a20Climb ClimbTypes[];
i32 ClimbType_Allowed(void *obj, u32 type);
u16 GamePad_InputAngle(void *object, void *pad);
i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x00659a20
i32 FUN_00659a20(Unk659c10Obj *o, i32 *out_angle, i32 *out_type, i32 *out_diff,
                 i32 force) {
  Unk659a20Obj *obj = (Unk659a20Obj *)o;
  i32 pushing_obstacle;
  i32 difference;
  u16 input_angle;
  u16 angle;
  if ((g_unk009604bc != -1 && obj->b9db == g_unk009604bc) ||
      (g_unk009604b8 != -1 && obj->b9db == g_unk009604b8) ||
      (g_unk0096049c != -1 && obj->b9db == g_unk0096049c && obj->b9df == 9)) {
    pushing_obstacle = 1;
  } else {
    pushing_obstacle = 0;
  }
  if ((obj->b24c != 0xff || (obj->f1414 & 0xc0000)) &&
      (obj->f112c->f28 > 0.0f || pushing_obstacle) && obj->b15c0 &&
      ClimbType_Allowed(obj, obj->b8c0) == 0 &&
      !(obj->b8c0 >= 0 && obj->b8c0 < 0x20 &&
        (ClimbTypes[obj->b8c0].flags & 0x800000)) &&
      NuFabs(obj->f8b8) < NuSinApprox(0x78e3)) {
    input_angle =
        pushing_obstacle ? obj->f5a : GamePad_InputAngle(obj, obj->f112c);
    angle = NuAtan2D(obj->f8b4, obj->f8bc);
    difference = RotDiff(input_angle, angle);
    if (out_diff != NULL) {
      *out_diff = difference;
    }
    if (force || (difference = abs(difference)) > 0x4e38 ||
        (difference > 0x1555 && obj->h9d0 != 0xffff &&
         (obj->h9d0 == (u16)g_unk0096192c ||
          obj->h9d0 == (u16)g_unk00961928))) {
      if (out_angle != NULL) {
        *(u16 *)out_angle = angle;
      }
      if (out_type != NULL) {
        *out_type = obj->b8c0;
      }
      return 1;
    }
  }
  if (out_type != NULL) {
    *out_type = -1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00659c10
void FUN_00659c10(Unk659c10Obj *obj) {
  i32 base;
  if (FUN_00659a20(obj, &base, 0, 0, 0)) {
    i32 v = 0;
    if (obj->f9bc && g_unk009604b4 != -1 && obj->b9db == g_unk009604b4) {
      u32 fl = obj->f9bc->flags;
      if (fl & 0x40) {
        v = g_unk009675c4;
        if (fl & 1) {
          v = -v;
        }
      }
    }
    obj->f5a = base + ((v + 180) << 16) / 360;
  }
}

struct Unk659d40Model {
  char pad0[0xc];
  void **anims; // 0x0c
};
struct Unk659d40Part {
  char pad0[0x24];
  struct {
    char pad0[0x14c];
    u8 f14c;
  } *f24;
};
struct Unk659d40Obj {
  char pad0[0x50];
  Unk659d40Model *f50;
  Unk659d40Part *f54;
  u16 f58;
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
  char pad248[0x998 - 0x248];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[0x112c - 0x9dc];
  f32 *f112c;
  char pad1130[0x1440 - 0x1130];
  f32 f1440;
  char pad1444[0x1448 - 0x1444];
  f32 f1448;
  char pad144c[0x15c0 - 0x144c];
  u8 b15c0;
};

// FUNCTION: LEGOBATMAN 0x00659c90
static void FUN_00659c90(Unk659d40Obj *obj) {
  if ((obj->f54->f24->f14c & 4) == 0) {
    obj->f5a = obj->f58 = obj->f246 = obj->f5a + 0x8000;
  }
  obj->b9db = (i8)0xff;
}

// FUNCTION: LEGOBATMAN 0x00659cc0
i32 FUN_00659cc0(void *a, Unk00659cc0Data *data, void **out) {
  void **dst = out;
  if (dst == 0) {
    dst = (void **)&out;
  }
  if (g_unk00ad1d58 == 0 || (*dst = g_unk00ad1d58(a, data)) != 0) {
    if (GizmoGetOutput(g_unk00960894->gizmoSys,
                       GizmoFindByData(g_unk00960894->gizmoSys,
                                       obstacle_gizmotype_id, data),
                       0, 1) == 0 ||
        data->f_c4 != 0) {
      return 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00961924
extern i16 g_unk00961924;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
f32 AnimSpeedZ(void *model, i32 animation);

// FUNCTION: LEGOBATMAN 0x00659d40
i32 FUN_00659d40(Unk659d40Obj *obj, u16 input) {
  u16 ang = obj->f5a;
  obj->f1440 = NuSinApprox(ang);
  obj->f1448 = NuSinApprox(ang + 0x4000);
  u16 side = (u16)(ang + 0x4000);
  f32 a = PushingTowardsAngle(input, side);
  f32 b = PushingTowardsAngle(input, obj->f5a);
  f32 speed;
  if (obj->f112c[10] != 0.0f) {
    f32 lim = NuSinApprox(0x6aaa);
    if (a > lim) {
      if (g_unk0096192c != -1 && obj->f50->anims[g_unk0096192c] != 0) {
        obj->f9d0 = g_unk0096192c;
        speed = AnimSpeedZ(obj->f50, g_unk0096192c);
      } else {
        speed = 0.5f;
      }
      obj->f998 = 0.0f;
    } else if (a < -lim) {
      if (g_unk00961928 != -1 && obj->f50->anims[g_unk00961928] != 0) {
        obj->f9d0 = g_unk00961928;
        speed = -AnimSpeedZ(obj->f50, g_unk00961928);
      } else {
        speed = (-0.5f);
      }
      obj->f998 = 0.0f;
    } else {
      if ((f64)b < NuSinApprox(0x5555)) {
        speed = 0.0f;
        obj->f9d0 = g_unk00961924;
        obj->f998 = obj->f998 + FRAMETIME;
        if (obj->f998 > 0.075f) {
          FUN_00659c90(obj);
          obj->f998 = 0.0f;
          return 0;
        }
      } else {
        speed = 0.0f;
        obj->f9d0 = g_unk00961924;
        obj->f998 = 0.0f;
      }
    }
  } else {
    speed = 0.0f;
    obj->f9d0 = g_unk00961924;
    obj->f998 = 0.0f;
  }
  if (obj->b9db == g_unk009604a4 && obj->b15c0 == 0) {
    FUN_00659c90(obj);
  }
  if (speed != 0.0f) {
    obj->f1440 = NuSinApprox(side) * speed + obj->f1440;
    obj->f1448 = NuSinApprox(side + 0x4000) * speed + obj->f1448;
  }
  return 0;
}

struct Unk659fb0Info {
  char pad0[8];
  u64 flags;
};
struct Unk659fb0Inner {
  char pad0[0xaa];
  u8 faa;
};
struct Unk659fb0Obj {
  char pad0[0x9bc];
  Unk659fb0Inner *f9bc;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
  char pad9dc[0x1250 - 0x9dc];
  f32 f1250;
};
extern Unk659fb0Info *CInfo;
extern i32 g_unk009604bc;
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 duration, f32 curve,
                   i32 mode);

static __inline void EndForce_00659fb0(Unk659fb0Obj *obj) {
  obj->f1250 = 0.0f;
  obj->b9db = -1;
}

// FUNCTION: LEGOBATMAN 0x00659fb0
void FUN_00659fb0(Unk659fb0Obj *obj) {
  i32 id = obj->b9db;
  if (CInfo[id].flags & 0x2000) {
    if (g_unk009604bc != -1 && id == g_unk009604bc) {
      GameCam_Blend(0, 0.5f, 0.0f, 1);
    } else if (g_unk009604b4 != -1 && id == g_unk009604b4) {
      if (obj->f9bc && (obj->f9bc->faa & 0x80)) {
        GameCam_Blend(0, 1.0f, 0.0f, 1);
      }
    } else if (g_unk009604a4 != -1 && id == g_unk009604a4) {
      FUN_00659c90((Unk659d40Obj *)obj);
    }
    EndForce_00659fb0(obj);
  }
}

// FUNCTION: LEGOBATMAN 0x0065a0a0
int FUN_0065a0a0(Unk0065a0a0Obj *obj) {
  char k = obj->kind;
  if (k == 0 || k == 1) {
    Unk0065a0a0Entry *e = &g_unk00ad1d60[k];
    if (e->a > 0.0f) {
      obj->o1440 = (e->b - obj->f5c) * 5.0;
      obj->o1448 = (e->d - obj->f64) * 5.0;
    }
  }
  return 0;
}

struct Unk65a100Entry {
  f32 timer;      // 0x00
  nuvec_s pos;    // 0x04
  nuvec_s normal; // 0x10
  i32 plat_id;    // 0x1c
  void *obstacle; // 0x20
  u16 angle;      // 0x24
  char pad26[0x28 - 0x26];
};
struct Unk65a100Inner {
  char pad0[0x13c];
  u32 flags13c;
};
struct Unk65a100Part {
  char pad0[0x24];
  Unk65a100Inner *f24;
};
struct Unk65a100Obj {
  char pad0[0x54];
  Unk65a100Part *f54;
  u16 pad58;
  u16 f5a;
  f32 f5c;
  f32 f60;
  f32 f64;
  char pad68[0xa8 - 0x68];
  f32 fa8;
  char padac[0x17c - 0xac];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x1fc - 0x18c];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  i8 b24c;
  u8 b24d;
  char pad24e[0x98c - 0x24e];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  u16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[0x1524 - 0x9dc];
  f32 f1524;
};
struct Unk65a100Input {
  char pad0[8];
  u32 f8;
};
struct Unk65a100Msg {
  char *text;
  nuvec_s *position;
  void *target;
  f32 scale;
  f32 target_scale;
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  u32 flags;
  u32 p1c, p20, p24, p28, p2c, p30, p34, p38, p3c, p40, p44, p48;
  u8 b4c, b4d, b4e;
  u8 b4f;
};
struct Unk65a100Obstacle {
  char pad0[0x94];
  u32 f94;
};
struct Unk65a100World {
  char pad0[0x47b4];
  void *obstacles;
};

// GLOBAL: LEGOBATMAN 0x009604b8
extern i32 g_unk009604b8;
// GLOBAL: LEGOBATMAN 0x009604bc
extern i32 g_unk009604bc;
// GLOBAL: LEGOBATMAN 0x00ad1d60
extern Unk65a100Entry g_unk65a100_entries[];
// GLOBAL: LEGOBATMAN 0x0094176c
extern Unk659fb0Info *CInfo;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x009618ac
extern u16 g_unk009618ac;
// GLOBAL: LEGOBATMAN 0x00a9602c
extern u32 g_unk00a9602c;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *g_unk0095eb6c;
// GLOBAL: LEGOBATMAN 0x00960c98
extern Unk65a100Msg AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00960694
extern u8 g_unk00960694[][3];
// GLOBAL: LEGOBATMAN 0x00ab06d4
extern u32 g_unk00ab06d4;

extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 c, f32 d, i32 e,
                                    i32 f);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(nuvec_s *normal);
extern "C" i32 TerrainPlatId(void);
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" i32 Players_BothActive();
void *GizSpinner_Find(void *world, nuvec_s *position, i32 flag);
void *GizObstacle_FindNearest(void *sys, nuvec_s *position, void *obj,
                              f32 *dist, i32 mask);
i32 ObjLandReady(char *obj);
void *AddGameMsg(Unk65a100Msg *message);

// FUNCTION: LEGOBATMAN 0x0065a100
i32 FUN_0065a100(Unk65a100Obj *obj, Unk65a100Input *input) {
  if (g_unk009604b8 == -1) {
    return 0;
  }
  if (obj->b24c != 0 && obj->b24c != 1) {
    return 0;
  }
  Unk65a100Entry *e = &g_unk65a100_entries[obj->b24c];
  if (g_unk009604bc != -1 && obj->b9db == g_unk009604bc) {
    e->timer = 0.0f;
  } else if (obj->b9db == g_unk009604b8) {
    obj->f98c = obj->f98c + FRAMETIME;
    if (obj->f998 <= obj->f98c) {
      obj->b9db = (i8)0xff;
    }
  } else if ((obj->f1fc & 0x80) == 0 ||
             (obj->f54->f24->flags13c & 0x800000) == 0 ||
             ObjLandReady((char *)obj) == 0 ||
             (CInfo[obj->b9db].flags & 0x2000)) {
    e->timer = 0.0f;
  } else {
    if (e->timer > 0.0f) {
      e->timer = e->timer - FRAMETIME;
    }
    if (obj->b24d != 0 && e->timer > 0.0f && (input->f8 & g_unk0095f730)) {
      obj->b9db = (i8)g_unk009604b8;
      obj->f9d0 = g_unk009618ac;
      obj->f98c = 0.0f;
      obj->f998 = 1.0f;
      obj->f5a = e->angle + 0x8000;
      return 1;
    }
    i32 both = Players_BothActive();
    if (obj->b24d != 0 &&
        (!both || (i32)(g_unk00a9602c & 1) == (i32)obj->b24c)) {
      nuvec_s a;
      nuvec_s b;
      a.x = obj->f5c;
      a.y = obj->f1524 * obj->fa8 + obj->f60 + (obj->f188 - obj->f17c) * 0.5;
      a.z = obj->f64;
      b.x = NuSinApprox(obj->f5a) * (f64)0.3f;
      b.y = 0.0f;
      b.z = NuSinApprox(obj->f5a + 0x4000) * (f64)0.3f;
      if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, 0, 0x1f)) {
        i32 type = NewRayCastGetImpactTerrainType();
        if (type == 0x1e || type == 0x1f) {
          void *prev = e->timer > 0.0f ? e->obstacle : 0;
          f32 dist;
          NuVecAdd(&e->pos, &a, &b);
          if (!GizSpinner_Find(g_unk00960894, &e->pos, 1)) {
            Unk65a100Obstacle *ob =
                (Unk65a100Obstacle *)GizObstacle_FindNearest(
                    ((Unk65a100World *)g_unk00960894)->obstacles, &e->pos, obj,
                    &dist, 7);
            e->obstacle = ob;
            if (ob && (ob->f94 & g_unk00ab06d4) &&
                FUN_00659cc0(obj, (Unk00659cc0Data *)ob, 0) && dist < 5.0625f) {
              e->timer = 0.4f;
              if (e->obstacle == prev) {
                e->timer = 0.3f;
              }
              e->plat_id = TerrainPlatId();
              if (e->plat_id != -1) {
                NewRayCastGetImpactNormal(&e->normal);
                e->angle = NuAtan2D(e->normal.x, e->normal.z);
              }
            }
          }
        }
      }
    }
    if (e->timer > 0.0f) {
      f32 ratio;
      if (e->timer > 0.3f) {
        ratio = 1.0 - (e->timer - (f64)0.3f) / (f64)0.1f;
      } else if (e->timer > (f64)0.1f) {
        ratio = 1.0f;
      } else {
        ratio = e->timer / (f64)0.1f;
      }
      if (ratio > 0.0f) {
        Unk65a100Msg msg = AddGameMsg_Default;
        msg.text = g_unk00a95800 ? g_unk00a95800 : g_unk0095eb6c;
        msg.position = &e->pos;
        msg.scale = 2.5f;
        msg.flags = 0x87;
        msg.b4f = 4;
        if (both) {
          msg.b4f = ((obj->b24c ? 2 : 8) | 4);
        }
        msg.red = g_unk00960694[obj->b24c][0];
        msg.green = g_unk00960694[obj->b24c][1];
        msg.blue = g_unk00960694[obj->b24c][2];
        u8 s = (u8)(i32)(NuSinApprox((u16)(i32)(NuFmod(g_unk00a96028, 0.5f) *
                                                2.0f * 65536.0)) *
                             48.0 +
                         80.0);
        msg.alpha = (u8)(i32)(s * ratio);
        AddGameMsg(&msg);
      }
    }
  }
  return 0;
}

struct PushAnimSet {
  char pad0[0x18];
  i32 state; // 0x18: 0 = at start, 2 = at end
};
struct PushObstacle {
  char pad0[0x34];
  PushAnimSet *anim_set; // 0x34
  char pad38[0x94 - 0x38];
  u32 flags94;
};
struct PushSpinner {
  char pad0[0x84];
  u32 state_flags; // 0x84
  char pad88[0x89 - 0x88];
  i8 room_index; // 0x89
  char pad8a[0x90 - 0x8a];
  f32 spin_timer; // 0x90
  char pad94[0xaa - 0x94];
  u8 baa;
};
struct PushPad {
  struct nupad_s *pad; // 0x00
  u32 buttons_held;    // 0x04
  u32 buttons_pressed; // 0x08
  char padc[0x28 - 0xc];
  f32 input_magnitude; // 0x28
};
struct PushCharacter {
  char pad0[0xac];
  f32 walk_speed; // 0xac
  f32 run_speed;  // 0xb0
  char padb4[0x13c - 0xb4];
  union {
    u32 flags13c;
    struct {
      u32 : 12;
      u32 b13c_12 : 1;
      u32 : 18;
      u32 b13c_31 : 1;
    };
  };
  char pad140[0x14c - 0x140];
  union {
    u32 flags14c;
    struct {
      u32 : 21;
      u32 b14c_21 : 1;
    };
  };
};
struct PushCharacterData {
  char pad0[0x24];
  PushCharacter *character; // 0x24
};
struct PushObj {
  char pad0[0x8];
  char anim_packet[0x50 - 0x8]; // 0x08
  Unk659d40Model *model;        // 0x50
  PushCharacterData *data;      // 0x54
  u16 facing_angle;             // 0x58
  u16 movement_facing_angle;    // 0x5a
  char pad5c[0x68 - 0x5c];
  nuvec_s velocity; // 0x68
  char pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  char pad8c[0x17c - 0x8c];
  f32 collision_min_y; // 0x17c
  char pad180[0x1fc - 0x180];
  union {
    u32 flags1fc;
    struct {
      u32 : 7;
      u32 player_active : 1; // 0x1fc bit 7
    };
  };
  char pad200[0x21c - 0x200];
  f32 floor_height; // 0x21c
  char pad220[0x22c - 0x220];
  f32 horizontal_velocity_magnitude; // 0x22c
  char pad230[0x246 - 0x230];
  u16 movement_angle; // 0x246
  char pad248[0x24a - 0x248];
  i16 supporting_platform_id; // 0x24a
  i8 player_index;            // 0x24c
  u8 ground_flags;            // 0x24d
  char pad24e[0x251 - 0x24e];
  i8 floor_surface; // 0x251
  char pad252[0x96c - 0x252];
  f32 obstacle_timer; // 0x96c
  char pad970[0x98c - 0x970];
  f32 context_timer; // 0x98c
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9a0 - 0x99c];
  f32 airborne_action_timer; // 0x9a0
  char pad9a4[0x9bc - 0x9a4];
  union {
    PushObstacle *obstacle; // 0x9bc
    PushSpinner *spinner;   // 0x9bc
  };
  char pad9c0[0x9ca - 0x9c0];
  u16 takeover_start_angle; // 0x9ca
  u16 h9cc;
  char pad9ce[0x9d0 - 0x9ce];
  i16 context_animation; // 0x9d0
  char pad9d2[0x9d7 - 0x9d2];
  u8 landing_followup; // 0x9d7
  char pad9d8[0x9db - 0x9d8];
  i8 character_context; // 0x9db
  char pad9dc[0x9dd - 0x9dc];
  i8 context_variant; // 0x9dd
  char pad9de[0x9df - 0x9de];
  u8 action_movement_state; // 0x9df
  u8 jump_sequence;         // 0x9e0
  char pad9e1[0x112c - 0x9e1];
  PushPad *pad; // 0x112c
  char pad1130[0x1250 - 0x1130];
  f32 platform_push_timer; // 0x1250
  char pad1254[0x1310 - 0x1254];
  u32 flags1310;
  char pad1314[0x1414 - 0x1314];
  u32 flags1414;
  char pad1418[0x1420 - 0x1418];
  u8 use_action; // 0x1420
  char pad1421[0x1578 - 0x1421];
  void *p1578;
  char pad157c[0x15b0 - 0x157c];
  i16 type15b0;
};
struct GameObject_s;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct GAMEPAD_s;
struct GAMECAMERA_s;
struct GIZOBSTACLE;
struct SPINNER;
struct AiAlertObj;
struct Unk609660Src;

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x009604b0
extern i32 g_unk009604b0;
// GLOBAL: LEGOBATMAN 0x009604dc
extern i32 g_unk009604dc;
// GLOBAL: LEGOBATMAN 0x009619b4
extern i16 g_unk009619b4;
// GLOBAL: LEGOBATMAN 0x00961930
extern i16 g_unk00961930;
// GLOBAL: LEGOBATMAN 0x00961934
extern i16 g_unk00961934;
// GLOBAL: LEGOBATMAN 0x00961938
extern i16 g_unk00961938;
// GLOBAL: LEGOBATMAN 0x0096193c
extern i16 g_unk0096193c;
// GLOBAL: LEGOBATMAN 0x00961940
extern i16 g_unk00961940;
// GLOBAL: LEGOBATMAN 0x00961958
extern i16 g_unk00961958;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern PushObj *Player[8];
// GLOBAL: LEGOBATMAN 0x00960e40
extern i32 g_unk00960e40;
// GLOBAL: LEGOBATMAN 0x00960da0
extern i32 g_unk00960da0;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x00ad1fd8
extern i32 g_unk00ad1fd8;

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b,
                         f32 time);
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 mode);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void Unk005cf920(char *obj);
void FUN_005d0bf0(char *obj, f32 x, f32 y);
void PlayGruntSfx(GameObject_s *object);
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void NewBuzzFrames(struct nupad_s *pad, i32 frames, i32);
void NewRumble(struct nupad_s *pad, f32 strength, i32);
u16 SeekRot(u16 current, u16 target, f32 rate);
i32 qrand(void);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
void AiSetAlert(AiAlertObj *obj, nuvec_s *pos, int flag);
void Hint_SetComplete(i32 id);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 unk);
void GizObstacle_SetPushControlled(GIZOBSTACLE *obstacle, GameObject_s *pusher,
                                   f32 speed);
i32 FUN_005b46a0(SPINNER *spinner, i32 context);
void GizSpinner_PushFail(GameObject_s *object, SPINNER *unused);
i32 FUN_00609660(Unk609660Src *src);
void *FUN_0065f4b0(char *ctx, nuvec_s *pos, f32 *outDist, f32 *outPt, i32 mode,
                   void **outEntry);

// from saga-pc legoapi/pushing.cpp PushCode; Batman adds the wall shuffle
// context, slopes that force a push and the obstacle animation while pushing
// FUNCTION: LEGOBATMAN 0x0065a600
void PushCode(PushObj *object, i32 allow_push) {
  void *path = NULL;
  i32 terrain_flags;
  i32 slide;
  i32 saved_context;
  f32 saved_push_timer;
  u16 wall_angle;
  i32 pushing;
  i32 surface;
  i32 angle_difference;
  f32 distance;
  if (VehicleArea != 0 || object->player_index == -1) {
    return;
  }
  i32 always_push;
  if (object->data->character->b13c_31) {
    always_push = 1;
  } else if (object->data->character->b13c_12) {
    always_push = 1;
  } else if (object->data->character->b14c_21) {
    always_push = 1;
  } else {
    always_push = allow_push;
  }
  terrain_flags = object->floor_surface >= 0 && object->floor_surface < 0x20
                      ? ClimbTypes[object->floor_surface].flags
                      : 0;
  if (object->character_context == g_unk009604a4 && !object->player_active &&
      object->use_action != 7) {
    FUN_00659c90((Unk659d40Obj *)object);
  }
  saved_context = object->character_context;
  saved_push_timer = object->platform_push_timer;
  slide = terrain_flags & 0x2000;
  if (!FUN_00659a20((Unk659c10Obj *)object, (i32 *)&wall_angle, &surface,
                    &angle_difference, slide) &&
      object->character_context != g_unk009604a4) {
    pushing = 0;
    if (object->pad->input_magnitude > 0.0f ||
        (g_unk009604bc != -1 && object->character_context == g_unk009604bc) ||
        (g_unk009604b8 != -1 && object->character_context == g_unk009604b8)) {
      object->platform_push_timer -= FRAMETIME;
      if (object->platform_push_timer < 0.0f) {
        object->platform_push_timer = 0.0f;
      }
    } else {
      object->platform_push_timer = 0.0f;
    }
  } else {
    if (object->player_active) {
      GameObjectSetCanUse((GameObject_s *)object, NULL, 7, 0, 1.0f);
    }
    pushing = 1;
    wall_angle += 0x8000;
    if (!object->player_active || (terrain_flags & 0x20000)) {
      object->platform_push_timer = 0.4f;
    } else if (object->ground_flags == 0 &&
               GameObjectNearFloor((GameObject_s *)object, 1.25f, NULL) == 0) {
      object->platform_push_timer = 0.01f;
    } else {
      if (FRAMETIME > 1.0f / 30.0f) {
        object->platform_push_timer += FRAMETIME * 2.0f;
      } else {
        object->platform_push_timer +=
            1.0f / FRAMETIME / 30.0 * 2.0 * FRAMETIME;
      }
      if (object->platform_push_timer >= 0.25f) {
        object->platform_push_timer = 0.4f;
      }
    }
  }

  if (CInfo[object->character_context].flags & 0x2000) {
    if (g_unk009604dc != -1 && object->character_context == g_unk009604dc) {
      if (object->pad->buttons_pressed & g_unk0095f728) {
        object->landing_followup = 1;
        if (object->context_timer > (f64)0.1f) {
          object->context_timer = 0.1f;
        }
      } else if ((object->pad->buttons_pressed & g_unk0095f72c) &&
                 g_unk009619b4 != -1 &&
                 object->model->anims[g_unk009619b4] != NULL) {
        object->landing_followup = 3;
        if (object->context_timer > (f64)0.1f) {
          object->context_timer = 0.1f;
        }
      }
      if (object->model->anims[object->context_animation] == NULL ||
          AnimPlaying((ANIMPACKET_s *)object->anim_packet,
                      object->context_animation, 1, 0) != NULL) {
        object->context_timer -= FRAMETIME;
        if (object->context_timer <= 0.0f) {
          if (object->landing_followup == 1) {
            FUN_005cf760((char *)object, 9, -1);
            object->airborne_action_timer = 1.2f;
            object->movement_facing_angle += 0x8000;
            object->facing_angle = object->movement_facing_angle;
            object->movement_angle = object->movement_facing_angle;
            PlayGruntSfx((GameObject_s *)object);
            NewBuzzFrames(object->pad->pad, 1, 0);
          } else if (object->landing_followup == 3) {
            object->movement_facing_angle += 0x8000;
            object->facing_angle = object->movement_facing_angle;
            object->movement_angle = object->movement_facing_angle;
            FUN_005d0bf0((char *)object, 1.0f, 0.0f);
            PlayGruntSfx((GameObject_s *)object);
          } else {
            Unk005cf920((char *)object);
          }
        }
      }
    } else {
      if (pushing) {
        object->takeover_start_angle = wall_angle;
      }
      if (object->platform_push_timer <= 0.0f) {
        FUN_00659fb0((Unk659fb0Obj *)object);
      }
      if (g_unk009604a4 != -1 && object->character_context == g_unk009604a4) {
        object->h9cc = SeekRot(object->h9cc, 0x8000, 12.5f);
      }
    }
  } else if ((object->player_active) &&
             (object->ground_flags != 0 ||
              GameObjectNearFloor((GameObject_s *)object, 1.25f, NULL) != 0) &&
             (object->character_context == -1 ||
              (g_unk009604b8 != 0 &&
               object->character_context == g_unk009604b8)) &&
             (always_push == 0 ||
              (g_unk00961930 != -1 &&
               object->model->anims[g_unk00961930] != NULL))) {
    if (pushing) {
      if (object->platform_push_timer > 0.0f &&
          object->platform_push_timer < 0.25f && slide) {
        object->platform_push_timer = 0.25f;
      } else if (object->platform_push_timer > 0.0f &&
                 object->platform_push_timer < 0.25f &&
                 (g_unk009604b8 != -1 &&
                  object->character_context == g_unk009604b8)) {
        object->platform_push_timer = 0.25f;
      }
    }
    if (object->platform_push_timer >= 0.25f) {
      if (surface == 0x1e || surface == 0x1f || (object->flags1414 & 0x80000)) {
        PushSpinner *spinner;
        if (g_unk009604b4 != -1 &&
            (spinner = (PushSpinner *)GizSpinner_Find(
                 g_unk00960894, &object->collision_position, 1)) != NULL) {
          if (spinner->room_index == -1 && spinner->spin_timer <= 0.0f) {
            i32 i;
            for (i = 0; i < 8; i++) {
              if (Player[i] != NULL && Player[i] != object &&
                  Player[i]->character_context == g_unk009604b4 &&
                  Player[i]->spinner == spinner) {
                break;
              }
            }
            if (i == 8) {
              object->character_context = (i8)g_unk009604b4;
              object->spinner = spinner;
              object->context_variant = (i8)surface;
              object->context_timer = 0.0f;
              if (pushing) {
                object->takeover_start_angle = wall_angle;
              }
              FastWeaponIn((GameObject_s *)object, 0);
              AiSetAlert((AiAlertObj *)object, &object->collision_position, 0);
              if (object->spinner->baa & 0x80) {
                GameCam_Blend(NULL, 1.0f, 0.0f, 1);
              }
              if (object->spinner->state_flags & 8) {
                Hint_SetComplete(g_unk00960e40);
              }
            }
          }
        } else if (g_unk009604bc != -1) {
          PushObstacle *obstacle = (PushObstacle *)GizObstacle_FindNearest(
              ((Unk65a100World *)g_unk00960894)->obstacles,
              &object->collision_position, object, &distance, 7);
          if (obstacle != NULL && distance < 5.0625f &&
              ((obstacle->flags94 & g_unk00ab06d4) == 0 ||
               !object->player_active ||
               (g_unk009604b8 != -1 &&
                object->character_context == g_unk009604b8))) {
            object->character_context = (i8)g_unk009604bc;
            object->obstacle_timer = 0.75f;
            object->obstacle = obstacle;
            object->context_variant = (i8)surface;
            object->context_timer = 0.0f;
            if (pushing) {
              object->takeover_start_angle = wall_angle;
            }
            FastWeaponIn((GameObject_s *)object, 0);
            GameCam_Blend(NULL, 0.5f, 0.0f, 1);
            AiSetAlert((AiAlertObj *)object, &object->collision_position, 0);
          }
        }
      } else if (object->supporting_platform_id == -1 &&
                 object->platform_push_timer >= saved_push_timer) {
        object->character_context = (i8)g_unk009604b0;
      } else {
        object->character_context = (i8)g_unk009604b0;
      }
      if (object->character_context != -1) {
        object->context_animation = g_unk00961930;
        FUN_00659c10((Unk659c10Obj *)object);
      }
    }
  } else {
    i32 jump_nine = g_unk0096049c != -1 &&
                    object->character_context == g_unk0096049c &&
                    object->action_movement_state == 9;
    if ((object->data->character->flags13c & 0x8000000) &&
        g_unk009604dc != -1 && object->supporting_platform_id == -1 &&
        !((u32)surface <= 31 && (ClimbTypes[surface].flags & 0x810581)) &&
        (object->pad->input_magnitude == object->data->character->run_speed ||
         jump_nine) &&
        pushing && abs(angle_difference) > 0x6aaa &&
        object->horizontal_velocity_magnitude >
            (object->data->character->run_speed +
             object->data->character->walk_speed) *
                0.5 &&
        object->ground_flags == 0 &&
        object->collision_min_y - object->floor_height > (f64)0.15f &&
        g_unk0096049c != -1 && object->character_context == g_unk0096049c &&
        ((object->action_movement_state == 0 && object->jump_sequence < 2) ||
         object->action_movement_state == 9) &&
        object->velocity.y > -1.25f && object->context_timer >= 0.25f) {
      object->character_context = (i8)g_unk009604dc;
      ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
      object->context_animation = g_unk00961958;
      object->context_timer = AnimDuration(
          object->type15b0, object->context_animation, 0.0f, 0.0f, 0);
      if (object->context_timer <= 0.0f) {
        object->context_timer = 0.3f;
      }
      object->landing_followup = 0;
      object->movement_facing_angle = wall_angle;
      object->velocity = v000;
      NewBuzzFrames(object->pad->pad, 1, 0);
    }
  }

  if (g_unk009604bc != -1 && object->character_context == g_unk009604bc) {
    f32 direction = 0.0f;
    f32 old_timer = object->context_timer;
    i32 forward = 0;
    i32 backward = 0;
    i32 stopped = 0;
    i32 moving = 0;
    i32 can_push;
    f32 path_distance;
    object->context_timer += FRAMETIME;
    if ((object->pad->buttons_pressed & g_unk0095f728) &&
        (object->player_active)) {
      FUN_005cf760((char *)object, 0, -1);
      object->platform_push_timer = 0.0f;
      object->flags1310 |= 0x8000;
      GameCam_Blend(NULL, 0.5f, 0.0f, 1);
      return;
    }
    if (FUN_00659cc0(object, (Unk00659cc0Data *)object->obstacle,
                     (void **)&can_push)) {
      if (FUN_0065f4b0((char *)g_unk00960894, &object->collision_position,
                       &path_distance, NULL, g_unk00ad1fd8, &path) != NULL &&
          path_distance < (f64)0.2f) {
        object->p1578 = path;
      } else {
        object->p1578 = NULL;
      }
      object->context_animation = g_unk00961934;
      if (object->pad->input_magnitude > 0.0f) {
        u16 input_angle = GamePad_InputAngle(object, object->pad);
        i32 difference =
            abs(RotDiff(input_angle, object->takeover_start_angle));
        if (difference < 0x31c7) {
          forward = 1;
          object->context_animation = g_unk00961930;
          if ((can_push & 2) && g_unk00961938 != -1 &&
              object->model->anims[g_unk00961938] != NULL) {
            object->context_animation = g_unk00961938;
          }
        } else if ((can_push & 2) && difference > 0x4e38) {
          backward = 1;
          object->context_animation = g_unk0096193c;
        }
      } else if (object->pad->buttons_held & g_unk0095f730) {
        u16 input_angle;
        direction = 1.0f;
        input_angle = GamePad_InputAngle(object, object->pad);
        RotDiff(input_angle, object->takeover_start_angle);
        object->context_animation = g_unk0096193c;
      }
      if (((object->obstacle->flags94 & g_unk00ab06d4) == 0 ||
           g_unk009604b8 == -1) &&
          object->context_animation == g_unk00961934) {
        if (g_unk00961934 != -1 &&
            object->model->anims[g_unk00961934] != NULL) {
          object->obstacle_timer -= FRAMETIME;
          if (object->obstacle_timer <= 0.0f) {
            GameCam_Blend(NULL, 0.5f, 0.0f, 1);
            object->character_context = -1;
            return;
          }
        } else {
          GameCam_Blend(NULL, 0.5f, 0.0f, 1);
          object->character_context = -1;
          return;
        }
      }
    } else {
      f32 frame;
      object->context_animation = g_unk00961940;
      object->obstacle_timer -= FRAMETIME;
      frame = AnimListFrame((CHARACTERMODEL_s *)object->model,
                            object->context_animation, 0);
      if (old_timer < frame && object->context_timer > frame) {
        GameCam_NewShake(GameCam, 0.75f, 1.0f, 1.0f);
        NewRumble(object->pad->pad,
                  qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f, 0);
        NewBuzzFrames(object->pad->pad, 1, 0);
      }
      if (object->context_timer > AnimDuration(object->type15b0,
                                               object->context_animation, 0.0f,
                                               0.0f, 1)) {
        if (g_unk009604bc != -1 && object->character_context == g_unk009604bc) {
          Hint_SetComplete(g_unk00960da0);
        }
        GameCam_Blend(NULL, 0.5f, 0.0f, 1);
        object->character_context = -1;
        return;
      }
    }
    if (forward || backward) {
      object->obstacle_timer = 0.75f;
      if (object->context_variant == 0x1e) {
        direction = forward ? 1.0f : -1.0f;
      } else {
        direction = forward ? -1.0f : 1.0f;
      }
    }
    if (direction == 1.0f) {
      if (g_unk00ad1d58 != NULL &&
          ((i32)g_unk00ad1d58(object, object->obstacle) & 1)) {
        if (object->obstacle->anim_set->state == 2) {
          stopped = 1;
        } else {
          moving = 1;
        }
        GizObstacle_SetPushControlled((GIZOBSTACLE *)object->obstacle,
                                      (GameObject_s *)object, 1.0f);
      } else if (object->context_timer < 1.0f) {
        moving = 1;
      }
    } else if (direction == -1.0f) {
      if (g_unk00ad1d58 != NULL &&
          ((i32)g_unk00ad1d58(object, object->obstacle) & 2)) {
        if (object->obstacle->anim_set->state == 0) {
          stopped = 1;
        } else {
          moving = 1;
        }
        GizObstacle_SetPushControlled((GIZOBSTACLE *)object->obstacle,
                                      (GameObject_s *)object, -1.0f);
      }
    }
    if (stopped) {
      PushObstacle *obstacle = (PushObstacle *)GizObstacle_FindNearest(
          ((Unk65a100World *)g_unk00960894)->obstacles,
          &object->collision_position, object, &distance, 7);
      if (obstacle != NULL && distance < 6.25) {
        object->obstacle = obstacle;
        GameCam_Blend(NULL, 0.5f, 0.0f, 1);
        AiSetAlert((AiAlertObj *)object, &object->collision_position, 0);
      } else if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
        NewBuzzFrames(object->pad->pad, 1, 0);
      }
    } else if (moving) {
      GameCam_NewShake(GameCam, 0.75f, 1.0f, 1.0f);
      if (ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
        NewBuzzFrames(object->pad->pad, 2, 0);
      }
    }
  } else if (g_unk009604b4 != -1 &&
             object->character_context == g_unk009604b4) {
    if ((object->pad->buttons_pressed & g_unk0095f728) &&
        (object->player_active)) {
      if (object->spinner != NULL && (object->spinner->baa & 0x80)) {
        GameCam_Blend(NULL, 1.0f, 0.0f, 1);
      }
      FUN_005cf760((char *)object, 0, -1);
      object->platform_push_timer = 0.0f;
      object->flags1310 |= 0x8000;
      return;
    }
    if (FUN_005b46a0((SPINNER *)object->spinner, object->context_variant) !=
        0) {
      if (object->player_active) {
        NewRumble(object->pad->pad,
                  qrand() * (f64)(1.0f / 65535.0f) * (f64)0.4f, 0);
      }
      GameAudio_PlaySfx(0x4b, &object->collision_position, 0, 0);
    } else if (qrand() < 0x800) {
      GizSpinner_PushFail((GameObject_s *)object, (SPINNER *)object->spinner);
    } else {
      object->spinner->state_flags &= ~0x300;
    }
  } else if (g_unk009604b0 != -1 &&
             object->character_context == g_unk009604b0) {
    if (FUN_00609660((Unk609660Src *)object) == 0 && pushing) {
      if (g_unk009604a4 != -1 && (terrain_flags & 0x800000) == 0 &&
          surface != 0x1e && surface != 0x1f && g_unk00961924 != -1 &&
          object->model->anims[g_unk00961924] != NULL &&
          (abs(angle_difference) > 0x78e3 || slide) &&
          object->character_context != g_unk009604a4 &&
          (object->player_active || object->use_action == 6)) {
        if (object->player_active == 1) {
          if (slide) {
            object->f998 = 0.5f;
          } else {
            object->f998 += FRAMETIME;
          }
          if (object->f998 >= 0.5f) {
            object->character_context = (i8)g_unk009604a4;
            object->context_animation = g_unk00961924;
            object->f998 = 0.0f;
          }
        } else {
          object->character_context = (i8)g_unk009604a4;
          object->context_animation = g_unk00961924;
        }
        if (object->character_context == g_unk009604a4 &&
            (object->data->character->flags14c & 4) == 0) {
          object->h9cc =
              RotDiff(object->movement_facing_angle, object->movement_angle);
        }
      } else if (object->platform_push_timer <= 0.0f) {
        object->f998 = 0.0f;
        object->character_context = -1;
      }
    }
  }
  if (object->character_context != saved_context &&
      (CInfo[object->character_context].flags & 0x2000)) {
    FastWeaponIn((GameObject_s *)object, 0);
    if (g_unk009604dc != -1 && object->character_context == g_unk009604dc) {
      PlayLandSfx((GameObject_s *)object, 0, 0);
    } else {
      PlayGruntSfx((GameObject_s *)object);
    }
    if (pushing) {
      object->takeover_start_angle = wall_angle;
    }
  }
}
