// batman/, file unknown: tow cable (0x00416460).

#include "../gameapi/sfx_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <math.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00415fe0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00416030
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004160f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// CABLE_s after ref/saga/src/legoapi/legoapi_types.h; Batman's layout is
// wider (points at +0x14, velocities at +0xd8, byte flags at +0x1f9).
struct CABLE_s {
  GameObject_s *source; // 0x00
  GameObject_s *target; // 0x04
  u8 pad0[0x0c - 0x08];
  GameObject_s *target2; // 0x0c
  u8 pad0b[0x14 - 0x10];
  nuvec_s points[1]; // 0x14
  u8 pad1[0xd8 - 0x20];
  nuvec_s velocities[1]; // 0xd8
  u8 pad2[0x1f7 - 0xe4];
  u8 point_count; // 0x1f7
  u8 pad3[1];
  u8 flags1f9; // 0x1f9
  u8 flags1fa; // 0x1fa
  u8 pad4[1];
};

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

void GameCam_Blend(GAMECAMERA_s *cam, f32 time, f32 delay, i32 flags);

// GLOBAL: LEGOBATMAN 0x009c44c0
extern CABLE_s g_unk009c44c0[8];

struct CableWorldView {
  char pad[0x130];
  struct CableWorldInner *inner;
};
struct CableWorldInner {
  char pad[0x7c];
  u32 flags;
};
struct Unk418870World;
extern CableWorldInner *g_unk009ca900;
extern f32 g_unk009c54ac;
extern f32 g_unk00936028, g_unk0093602c, g_unk00936030, g_unk00936034;
extern f32 g_unk00936038, g_unk0093603c, g_unk00936040, g_unk00936044;

// FUNCTION: LEGOBATMAN 0x004161e0
CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx,
                     u8 flags) {
  if (source && target) {
    CABLE_s *cable = g_unk009c44c0;
    i32 i = 0;
    do {
      if (!(cable->flags1fa & 1)) {
        cable->flags1fa |= 1;
        cable->source = source;
        cable->target = target;
        if (source == player || source == player2)
          GameCam_Blend(g_unk0095f624, 1.0f, 0.0f, 1);
        if (sfx)
          PlaySfx("TowCable_Fire", &source->v80);
        cable->flags1f9 = flags;
        return cable;
      }
      i++;
      cable++;
    } while (i < 8);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004162b0
CABLE_s *CreateCable2(GameObject_s *source, GameObject_s *target, i32 sfx,
                      u8 flags) {
  if (source && target) {
    CABLE_s *cable = g_unk009c44c0;
    i32 i = 0;
    do {
      if (!(cable->flags1fa & 1)) {
        cable->flags1fa |= 1;
        cable->source = source;
        cable->target2 = target;
        if (source == player || source == player2)
          GameCam_Blend(g_unk0095f624, 1.0f, 0.0f, 1);
        if (sfx)
          PlaySfx("TowCable_Fire", &source->v80);
        cable->flags1f9 = flags;
        return cable;
      }
      i++;
      cable++;
    } while (i < 8);
  }
  return 0;
}

struct CableObjView {
  u8 pad0[0x50];
  u8 *p50;
  u8 *p54;
  u8 pad1[0x80 - 0x58];
  nuvec_s pos;
  u8 pad2[0xbc8 - 0x8c];
  struct {
    nuvec_s v;
    u8 pad[0x40 - 0xc];
  } slots[1];
};

struct Unk416380Obj {
  char pad0[0x1414];
  u32 flags1414;
  char pad1[0x157c - 0x1418];
  CABLE_s *cable;
};

// FUNCTION: LEGOBATMAN 0x00416380
void FUN_00416380(CABLE_s *c) {
  if (c == 0) {
    return;
  }
  if (c->target != 0) {
    ((Unk416380Obj *)c->target)->flags1414 &= ~0x1000;
  }
  Unk416380Obj *s = (Unk416380Obj *)c->source;
  if (s != 0 && s->cable == c) {
    s->cable = 0;
  }
  memset(c, 0, 0x1fc);
}

// FUNCTION: LEGOBATMAN 0x004163e0
static void GetCableObjPos(CableObjView *o, nuvec_s *out) {
  if (o) {
    if (o->p54) {
      i32 idx = *(char *)(*(u8 **)(o->p54 + 0x24) + 0x223);
      if (idx != -1 && *(i32 *)(o->p50 + idx * 4 + 0x14) != 0 &&
          (*(u8 *)((u8 *)o + 0x1310) & 0x20)) {
        *out = *(nuvec_s *)((u8 *)o + 0xbc8 + idx * 0x40);
        return;
      }
    }
    *out = o->pos;
  }
}
// Keeps GetCableObjPos alive and static until its caller (0x004165a0) is in
// this file.
void Unk_InlineUser_004163e0(CableObjView *o, nuvec_s *a, nuvec_s *b,
                             nuvec_s *c) {
  GetCableObjPos(o, a);
  GetCableObjPos(o, b);
  GetCableObjPos(o, c);
}

// FUNCTION: LEGOBATMAN 0x00416460
void ReleaseCable(CABLE_s *cable, int snap) {
  i32 i;
  if (cable->flags1f9 & 4)
    cable->flags1fa |= 8;
  else
    cable->flags1fa |= 4;
  if (cable->target) {
    cable->target->flags1414 &= ~0x100;
    cable->target->flags1414 &= ~0x1000;
  }
  if (snap)
    GameAudio_PlaySfxById(GetSfxId("TowCable_Snap"), &cable->points[0], 1, 0);
  else
    GameAudio_PlaySfxById(GetSfxId("TowCable_Detach"), &cable->points[0], 1, 0);
  if (cable->source && (cable->source == player || cable->source == player2))
    GameCam_Blend(g_unk0095f624, 1.0f, 0.0f, 1);
  if ((cable->flags1fa & 4) && cable->source &&
      cable->source->cable157c == cable) {
    cable->source->cable157c = 0;
    cable->source = 0;
  }
  cable->target = 0;
  for (i = 0; i < cable->point_count; i++)
    cable->velocities[i].x = 0.0f;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_cable_unk(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct CableDrawVtx {
  nuvec_s pos;
  u32 pad0c[3];
  u32 colour;
  f32 u, v;
};
struct CableDrawSource {
  u8 pad[0x15b0];
  u16 w15b0;
};
struct CableDrawView {
  CableDrawSource *source; // 0x00
  u8 pad04[0x14 - 4];
  nuvec_s points[16]; // 0x14
  u8 pad0d4[0x194 - 0xd4];
  f32 seglen[16];   // 0x194
  f32 total_length; // 0x1d4
  f32 f1d8;
  f32 slack; // 0x1dc
  f32 f1e0;
  f32 reach; // 0x1e4
  u8 pad1e8[0x1f7 - 0x1e8];
  u8 point_count; // 0x1f7
  u8 pad1f8[2];
  u8 flags1fa; // 0x1fa
  u8 pad1fb;
};
struct CableDebrisA {
  u8 pad[0x50];
  i32 effect;
};
struct CableDebrisC {
  u8 pad[8];
  CableDebrisA *a;
};

// GLOBAL: LEGOBATMAN 0x009c54a8
extern i32 g_unk009c54a8;
// GLOBAL: LEGOBATMAN 0x009c54b0
extern i32 g_unk009c54b0;
// GLOBAL: LEGOBATMAN 0x0093605c
extern f32 g_unk0093605c;
// GLOBAL: LEGOBATMAN 0x00936058
extern f32 g_unk00936058;
// GLOBAL: LEGOBATMAN 0x00936018
extern f32 g_unk00936018;
// GLOBAL: LEGOBATMAN 0x00936054
extern f32 g_unk00936054;
// GLOBAL: LEGOBATMAN 0x00936024
extern f32 g_unk00936024;
// GLOBAL: LEGOBATMAN 0x00936134
extern f32 g_unk00936134;
// GLOBAL: LEGOBATMAN 0x00936138
extern f32 g_unk00936138;
// GLOBAL: LEGOBATMAN 0x0093613c
extern f32 g_unk0093613c;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x009364fc
extern u16 g_unk009364fc;
// GLOBAL: LEGOBATMAN 0x009c57e4
extern i32 g_unk009c57e4;
// GLOBAL: LEGOBATMAN 0x00aca5b0
extern void *g_unk00aca5b0;
// GLOBAL: LEGOBATMAN 0x00ab05a8
extern void *g_unk00ab05a8;
f32 NuFmin(f32 a, f32 b);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
i32 NuRndrLine3d(CableDrawVtx *vertices, void *material, void *unused);
void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos,
                nuvec_s *dir, u32 col, f32 endw, f32 len);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void FUN_005ffa50(nuvec_s *a, nuvec_s *b, f32 amount, void *material, f32 t,
                  f32 g, f32 spacing, f32 scale);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos, i32 count,
                                       f32 time, i32 a, i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x00417720
void FUN_00417720(void) {
  f32 fraction;
  f32 length;
  CableDrawView *cable = (CableDrawView *)g_unk009c44c0;
  CableDrawVtx vertices[2];
  nuvec_s step;
  nuvec_s laser_end;
  nuvec_s delta;
  i32 index;

  g_unk0093605c = g_unk009c54ac;
  g_unk00936058 = g_unk009c54ac;
  g_unk009c54a8 = 0;
  vertices[0].colour = 0xffc8c8c8;
  vertices[1].colour = 0xffc8c8c8;
  for (index = 0; index < 8; index++, cable++) {
    if (!(cable->flags1fa & 1)) {
      continue;
    }
    f32 laser_length = cable->reach / g_unk00936018;
    laser_length = NuFmin(1.0f, laser_length);
    laser_length = cable->total_length * laser_length;
    f32 laser_along = 0.0f;
    f32 y_span = cable->points[cable->point_count - 1].y - cable->points[0].y;
    f32 distance_along = 0.0f;
    i32 segment;
    if (cable->flags1fa & 4) {
      cable->slack += g_unk00a95fe0 * g_unk00936058 * g_unk0093605c;
      if (cable->slack > g_unk00936058) {
        cable->slack = g_unk00936058;
      }
    } else if (cable->total_length >= g_unk00936044) {
      cable->slack = 0.0f;
    } else {
      fraction = cable->total_length / g_unk00936044;
      if (fraction > 1.0f) {
        fraction = 1.0f;
      }
      cable->slack = (1.0f - fraction) * g_unk00936058;
    }
    if (cable->slack == 0.0f ||
        (cable->source && cable->source->w15b0 == g_unk009364fc)) {
      for (segment = 0; segment < cable->point_count - 1; segment++) {
        fraction = NuFdiv(distance_along, cable->total_length);
        vertices[0].pos = cable->points[segment];
        vertices[0].pos.y = fraction * y_span + cable->points[0].y;
        distance_along += cable->seglen[segment];
        fraction = NuFdiv(distance_along, cable->total_length);
        vertices[1].pos = cable->points[segment + 1];
        vertices[1].pos.y = y_span * fraction + cable->points[0].y;
        if (g_unk009c54b0) {
          FUN_005ffa50(&vertices[0].pos, &vertices[1].pos, 1.0f, g_unk00aca5b0,
                       fraction, fraction, 10.0f, 5.0f);
        } else {
          NuRndrLine3d(vertices, g_unk00ab05a8, 0);
        }
        if (laser_along < laser_length) {
          length = NuVecDist(&vertices[1].pos, &vertices[0].pos, &delta);
          if (laser_along + length > laser_length) {
            f32 scale = laser_along + length - laser_length;
            scale = scale / length;
            NuVecScale(&delta, &delta, scale);
            NuVecAdd(&vertices[1].pos, &vertices[0].pos, &delta);
          }
          NuLgtLaser(g_unk009c57e4, 0.02f, g_unk00936134, g_unk00936138,
                     &vertices[0].pos, &delta, 0xff808040, g_unk0093613c,
                     length);
          laser_along += length;
        }
      }
    } else {
      f32 subdivision_scale = cable->total_length * g_unk00936054;
      nuvec_s endpoint = cable->points[0];
      f32 ground_start;
      f32 ground_end;
      endpoint.y = NuFdiv(distance_along, cable->total_length) * y_span +
                   cable->points[0].y;
      ground_end = GameShadow(0, &endpoint, g_unk00936024, -1);
      if (ground_end == 2000000.0) {
        ground_end = endpoint.y;
      }
      for (segment = 0; segment < cable->point_count - 1; segment++) {
        nuvec_s previous;
        nuvec_s cursor;
        f32 subdivisions;
        f32 step_length;
        f32 local_distance;
        ground_start = ground_end;
        previous = endpoint;
        fraction = NuFdiv(distance_along + cable->seglen[segment],
                          cable->total_length);
        endpoint = cable->points[segment + 1];
        endpoint.y = fraction * y_span + cable->points[0].y;
        ground_end = GameShadow(0, &endpoint, g_unk00936024, -1);
        if (ground_end == 2000000.0) {
          ground_end = endpoint.y;
        }
        NuVecSub(&step, &endpoint, &previous);
        subdivisions = NuFdiv(cable->seglen[segment], cable->total_length) *
                       subdivision_scale;
        subdivisions = ceil(subdivisions);
        step_length = NuFdiv(cable->seglen[segment], subdivisions);
        NuVecScale(&step, &step, NuFdiv(step_length, cable->seglen[segment]));
        cursor = previous;
        for (local_distance = 0.0f;
             local_distance + step_length * 0.5 < cable->seglen[segment];
             local_distance += step_length) {
          f32 sag;
          vertices[0].pos = cursor;
          sag = NuSinApprox((i32)(NuFdiv(distance_along + local_distance,
                                         cable->total_length) *
                                  32768.0)) *
                cable->slack;
          vertices[0].pos.y -= sag;
          fraction = NuFdiv(local_distance, cable->seglen[segment]);
          fraction =
              fraction * ground_end + (1.0f - fraction) * ground_start + 0.05f;
          if (vertices[0].pos.y < fraction) {
            vertices[0].pos.y = fraction;
          }
          NuVecAdd(&cursor, &cursor, &step);
          vertices[1].pos = cursor;
          sag = NuFdiv(distance_along + local_distance + step_length,
                       cable->total_length);
          if (sag > 1.0f) {
            sag = 1.0f;
          }
          sag = NuSinApprox((i32)(sag * 32768.0)) * cable->slack;
          vertices[1].pos.y -= sag;
          fraction =
              NuFdiv(local_distance + step_length, cable->seglen[segment]);
          fraction =
              fraction * ground_end + (1.0f - fraction) * ground_start + 0.05f;
          if (vertices[1].pos.y < fraction) {
            vertices[1].pos.y = fraction;
          }
          if (g_unk009c54b0) {
            FUN_005ffa50(&vertices[0].pos, &vertices[1].pos, 1.0f,
                         g_unk00aca5b0, sag, sag, 10.0f, 5.0f);
          } else {
            NuRndrLine3d(vertices, g_unk00ab05a8, 0);
          }
          if (laser_along < laser_length) {
            length = NuVecDist(&vertices[1].pos, &vertices[0].pos, &delta);
            if (laser_along + length > laser_length) {
              f32 scale = laser_along + length - laser_length;
              scale = scale / length;
              NuVecScale(&delta, &delta, scale);
              NuVecAdd(&vertices[1].pos, &vertices[0].pos, &delta);
            }
            laser_end.x = delta.x + vertices[0].pos.x;
            laser_end.y = delta.y + vertices[0].pos.y;
            laser_end.z = delta.z + vertices[0].pos.z;
            NuLgtLaser(g_unk009c57e4, 0.02f, g_unk00936134, g_unk00936138,
                       &vertices[0].pos, &delta, 0xff808040, g_unk0093613c,
                       length);
            laser_along += length;
          }
          g_unk009c54a8++;
        }
        distance_along += cable->seglen[segment];
      }
      AddVariableShotDebrisEffectTimed1(
          ((CableDebrisC *)g_unk00960894->p138)->a->effect, &laser_end, 100,
          g_unk00a95fe0, 0, 0, 0);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009c54a4
extern f32 g_cableUnk009c54a4;

struct CableCharData {
  u8 pad0[0x144];
  u8 flags144; // 0x144
};
struct CableCharModel {
  u8 pad0[0x24];
  CableCharData *data; // 0x24
};
struct CableTargetView {
  u8 pad0[0x54];
  CableCharModel *model; // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s pos; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x257 - 0x200];
  u8 dead; // 0x257
  u8 pad258[0x9db - 0x258];
  i8 context; // 0x9db
  u8 pad9dc[0x1414 - 0x9dc];
  u32 flags1414; // 0x1414
  u8 pad1418[0x15b0 - 0x1418];
  i16 id; // 0x15b0
  u8 pad15b2[0x1648 - 0x15b2];
};
struct CableContextInfo {
  u8 pad0[8];
  unsigned __int64 flags; // 0x08
};
struct CableTargetWorld {
  u8 pad0[0x12c];
  i32 level;  // 0x12c
  i32 level2; // 0x130
};
// GLOBAL: LEGOBATMAN 0x00ab364c
extern CableTargetView *g_unk00ab364c;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 g_unk00ab3648;
// GLOBAL: LEGOBATMAN 0x0094176c
extern CableContextInfo *CInfo;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x009c5a04
extern i32 g_unk009c5a04;
extern "C++" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x009ca8d8
extern i32 g_unk009ca8d8;
// GLOBAL: LEGOBATMAN 0x009364c4
extern i16 g_unk009364c4;
// GLOBAL: LEGOBATMAN 0x009ca864
extern i32 g_unk009ca864;

// FUNCTION: LEGOBATMAN 0x00418550
GameObject_s *FUN_00418550(GameObject_s *source, nuvec_s *position,
                           f32 radius) {
  f32 radius_squared = radius * radius;
  CableTargetView *nearest = 0;
  CableTargetView *candidate = g_unk00ab364c;
  f32 nearest_distance = 100000000.0f;
  nuvec_s minimum;
  nuvec_s maximum;
  i32 i;
  minimum.x = position->x - radius;
  minimum.z = position->z - radius;
  maximum.x = position->x + radius;
  maximum.z = position->z + radius;
  for (i = 0; i < g_unk00ab3648; ++i, ++candidate) {
    if (candidate == (CableTargetView *)source ||
        !(candidate->flags1fc & 0x1000) || candidate->dead ||
        candidate == (CableTargetView *)Player[0] ||
        candidate == (CableTargetView *)Player[1]) {
      continue;
    }
    i8 context = candidate->context;
    if (CInfo[context].flags & 0x8000) {
      continue;
    }
    if (g_unk009c5a04 != 0) {
      if (context == 0x3b || context == 0x17 || context == 0x41 ||
          context == 0x3d) {
        continue;
      }
    } else if (g_unk00936e34 != 0) {
      i32 special = 0;
      if (((CableTargetWorld *)g_unk00960894)->level2 == g_unk009ca8d8) {
        special = 1;
      }
      if (context == 0x41 || context == 0x3d ||
          (special && context != 0x17 &&
           (candidate->model->data->flags144 & 0x40)) ||
          (candidate->flags1414 & 0x1000)) {
        continue;
      }
    } else {
      if (context == 0x41 || context == 0x3d) {
        continue;
      }
    }
    if (!(candidate->model->data->flags144 & 1)) {
      continue;
    }
    if (candidate->id == g_unk009364c4 &&
        ((CableTargetWorld *)g_unk00960894)->level != g_unk009ca864) {
      continue;
    }
    if (candidate->pos.x < minimum.x || candidate->pos.x > maximum.x ||
        candidate->pos.z < minimum.z || candidate->pos.z > maximum.z) {
      continue;
    }
    nuvec_s delta;
    f32 distance = NuVecDistSqr(&candidate->pos, position, &delta);
    if (candidate->model->data->flags144 & 8) {
      distance *= 0.8f;
    }
    if (distance < radius_squared && distance < nearest_distance) {
      nearest_distance = distance;
      nearest = candidate;
      g_cableUnk009c54a4 = distance;
    }
  }
  return (GameObject_s *)nearest;
}

// FUNCTION: LEGOBATMAN 0x00418860
f32 CableUnkGet009c54a4(void) { return g_cableUnk009c54a4; }

struct Unk418870Slot {
  char pad0[0x10];
  nuvec_s pos;
  char pad1c[0x34 - 0x1c];
  struct {
    char pad0[0x18];
    i32 f18;
  } *f34;
  char pad38[0x94 - 0x38];
  u32 f94;
  char pad98[0xc8 - 0x98];
  u8 fc8;
  char padc9[0xcc - 0xc9];
};
struct Unk418870Table {
  Unk418870Slot *slots;
  char pad4[4];
  u16 count;
};
struct Unk418870World {
  char pad0[0x47b4];
  Unk418870Table *table;
};
extern Unk418870World *WORLD;
// FUNCTION: LEGOBATMAN 0x00416120
void CableInitScale(void) {
  memset(g_unk009c44c0, 0, 0xfe0);
  CableWorldView *w = (CableWorldView *)WORLD;
  if (w && *(i32 *)((u8 *)w + 0x130) != 0 &&
      (((CableWorldView *)WORLD)->inner->flags & 4)) {
    g_unk009c54ac = 0.15f;
  } else if (w->inner == g_unk009ca900) {
    g_unk009c54ac = 0.7f;
  } else {
    g_unk009c54ac = 1.0f;
  }
  g_unk00936038 = g_unk00936028 * g_unk009c54ac;
  g_unk0093603c = g_unk0093602c * g_unk009c54ac;
  g_unk00936040 = g_unk00936030 * g_unk009c54ac;
  g_unk00936044 = g_unk00936034 * g_unk009c54ac;
}

// GLOBAL: LEGOBATMAN 0x009c54a0
extern f32 g_cableUnk009c54a0;

// FUNCTION: LEGOBATMAN 0x00418870
Unk418870Slot *Unk_00418870(char *obj, i32 unused, f32 radius) {
  f32 r2 = radius * radius;
  Unk418870Slot *s = WORLD->table->slots;
  Unk418870Slot *result = 0;
  f32 best = 100000000.0f;
  nuvec_s tmp;
  for (i32 i = 0; i < WORLD->table->count; i++, s++) {
    if (s && (s->f94 & 0x10) && s->f34->f18 != 2 && (s->fc8 & 1)) {
      f32 d = NuVecDistSqr(&s->pos, (nuvec_s *)(obj + 0x5c), &tmp);
      if (d < r2 && d < best) {
        best = d;
        result = s;
        g_cableUnk009c54a0 = d;
      }
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00418970
f32 Unk_00418970(void) { return g_cableUnk009c54a0; }

// GLOBAL: LEGOBATMAN 0x00936444
extern u16 g_unk00936444;
// GLOBAL: LEGOBATMAN 0x00936448
extern u16 g_unk00936448;
// GLOBAL: LEGOBATMAN 0x00936470
extern u16 g_unk00936470;
// GLOBAL: LEGOBATMAN 0x009364cc
extern u16 g_unk009364cc;
// GLOBAL: LEGOBATMAN 0x00936504
extern u16 g_unk00936504;
// GLOBAL: LEGOBATMAN 0x009c61d4
extern u32 g_unk009c61d4;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;

static __forceinline i32 CableUnkUsing(GameObject_s *go) {
  char *object = (char *)go;
  return object != 0 && (*(u8 *)(object + 0x1fc) & 0x80) != 0 &&
         *(u8 *)(object + 0x257) == 0 && (*(u8 *)(object + 0x1310) & 0x40) != 0;
}

static __forceinline i32 CableUnkIsType(GameObject_s *go, u16 type) {
  return CableUnkUsing(go) && *(u16 *)((char *)go + 0x15b0) == type;
}

static __forceinline i32 CableUnkFlaggedIsType(i32 bit, GameObject_s *go,
                                               u16 type) {
  return ((g_unk009c61d4 >> bit) & 1) && CableUnkIsType(go, type);
}

static __forceinline i32 CableUnkIsEitherType(GameObject_s *go, u16 a, u16 b) {
  if (CableUnkUsing(go)) {
    u16 type = *(u16 *)((char *)go + 0x15b0);
    if (type == a || type == b) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00418980
i32 FUN_00418980(i16 *ability) {
  switch (*ability) {
  case 0x1e9:
    if (g_unk00aca574 != 0) {
      u16 type = g_unk00936448;
      if (CableUnkFlaggedIsType(3, Player[0], type) ||
          CableUnkFlaggedIsType(3, Player[1], type)) {
        g_unk009c61d4 &= ~8;
        return 1;
      }
    }
    break;
  case 0x1ea:
    if (g_unk00aca574 != 0) {
      u16 type = g_unk00936448;
      if (CableUnkFlaggedIsType(2, Player[0], type) ||
          CableUnkFlaggedIsType(2, Player[1], type)) {
        g_unk009c61d4 &= ~4;
        return 1;
      }
    }
    break;
  case 0x1eb:
    if (g_unk00aca574 != 0) {
      u16 type = g_unk00936444;
      if (CableUnkIsType(Player[0], type) || CableUnkIsType(Player[1], type)) {
        return 1;
      }
    }
    break;
  case 0x1ec:
    if (g_unk00aca574 != 0) {
      u16 type = g_unk00936470;
      if (CableUnkIsType(Player[0], type) || CableUnkIsType(Player[1], type)) {
        return 1;
      }
    }
    break;
  case 0x1ef:
    if (g_unk00aca574 != 0) {
      u16 a = g_unk009364cc;
      u16 b = g_unk00936504;
      if (CableUnkIsEitherType(Player[0], a, b) ||
          CableUnkIsEitherType(Player[1], a, b)) {
        return 1;
      }
    }
    break;
  }
  return 0;
}
