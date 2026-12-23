// gameapi/unk_005caa40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numath_types.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "gameapi_types.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x005caa40
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005caa60
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005caaa0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005cab40
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005cab50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005caa40(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's GizBuildIt file (saga
// legoapi/gizmo/object/gizbuildit.cpp, .. GizBuildIts_RegisterGizmo
// 0x5ce220); callbacks named by their RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZBUILDIT_s {
  char name[0x10];        // 0x00
  void *parts;            // 0x10
  void *p14;              // 0x14
  void *p18;              // 0x18
  nuvec_s v1c;            // 0x1c
  nuvec_s start_position; // 0x28
  nuvec_s position;       // 0x34
  f32 bounds_radius;      // 0x40
  f32 step_timer;         // 0x44
  f32 step_duration;      // 0x48
  f32 f4c;                // 0x4c
  f32 f50;                // 0x50
  f32 f54;                // 0x54
  i16 s58;                // 0x58
  u16 completion_score;   // 0x5a
  i16 s5c;                // 0x5c
  i16 s5e;                // 0x5e
  nuvec_s v60;            // 0x60
  f32 f6c;                // 0x6c
  u8 anim_object_count;   // 0x70
  u8 build_state;         // 0x71, 2 = complete
  u8 b72;                 // 0x72
  u8 built_object_count;  // 0x73
  u8 b74;                 // 0x74
  u8 b75;                 // 0x75
  union {
    struct {
      u8 b76_0 : 1;
      u8 turn_off_when_complete : 1; // 0x76 bit 1
    };
    u16 flags76; // 0x76
  };
  i16 s78;         // 0x78
  i16 room_index;  // 0x7a
  i16 s7c;         // 0x7c
  u16 active : 1;  // 0x7e
  u16 visible : 1; // 0x7e bit 1
  u16 b2 : 1;      // 0x7e bit 2
  u16 b3 : 1;
  u16 b4 : 1;
  u16 b5 : 1;
  u16 b6 : 1;
  u16 b7 : 1; // 0x7e bit 7, s7c needs resolving in PostLoad
  u16 b8 : 1;
  u16 b9 : 1; // 0x7e bit 9
} GIZBUILDIT;

typedef struct GIZBUILDITSYS_s {
  GIZBUILDIT *buildits; // 0x00
  u16 count;            // 0x04
  u16 max;              // 0x06
  u16 max_parts;        // 0x08
  void *p0c;            // 0x0c
  void *p10;            // 0x10
} GIZBUILDITSYS;

typedef struct GIZBUILDITPROGRESS_s {
  u32 complete[2]; // 0x00
  u32 active[2];   // 0x08
  u32 visible[2];  // 0x10
  u32 b9[2];       // 0x18
  u8 built[0x40];  // 0x20
} GIZBUILDITPROGRESS;

// GLOBAL: LEGOBATMAN 0x009604c8
extern i32 g_unk009604c8; // the build-it special move
// GLOBAL: LEGOBATMAN 0x00abe218
extern void (*GizBuildIt_FinishFn)(GIZBUILDIT *buildit);

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
i32 Player_HasFastBuild(GameObject_s *player);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void Unk00604f10(void *parts, i32 visible);
void *Unk00603df0(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
void *Unk00603bc0(variptr_u *buf, variptr_u *buf_end, void *pool,
                  struct GAMEANIMSYS_s *anim_sys);
i16 Unk005de820(void *world, i32 id);

struct Byte71View {
  char pad0[0x71];
  char v;
};

extern GameObject_s *Player[8];

struct Unk005cab70Table {
  char *entries;
  u16 count;
};
struct Unk005cab70Obj {
  char pad0[0x47b8];
  Unk005cab70Table *table;
};

// FUNCTION: LEGOBATMAN 0x005cab70
char *FUN_005cab70(Unk005cab70Obj *obj, const char *name) {
  Unk005cab70Table *t = obj->table;
  if (t != NULL) {
    char *p = t->entries;
    i32 i;
    for (i = 0; i < t->count; i++) {
      if (!NuStrICmp(p, name)) {
        return p;
      }
      t = obj->table;
      p += 0x80;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005cabd0
static GameObject_s *BuildItFindActiveBuilder(GIZBUILDIT *buildit) {
  i32 index;
  if (g_unk009604c8 == -1) {
    return NULL;
  }
  for (index = 0; index < 8; ++index) {
    GameObject_s *player = Player[index];
    if (player != NULL && (player->b1fc & 0x80) &&
        player->b9db == g_unk009604c8 &&
        player->techno == (TECHNO_s *)buildit) {
      return player;
    }
  }
  return NULL;
}

extern "C" {
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
void NuMtxGetXAxis(NUMTX *m, nuvec_s *axis);
void NuMtxGetYAxis(NUMTX *m, nuvec_s *axis);
void NuMtxGetZAxis(NUMTX *m, nuvec_s *axis);
void NuVecRotateY(nuvec_s *out, nuvec_s *v, i32 angle);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
NUMTX *NuSpecialGetDrawMtx(void *special);
void NuSpecialSetDrawMtx(void *special, NUMTX *mtx);
}
// GLOBAL: LEGOBATMAN 0x00abe208
extern i32 (*GizBuildit_AutoBuildPosFn)(void *context, nuvec_s *position,
                                        nuvec_s *result, u16 *angle);

// GLOBAL: LEGOBATMAN 0x0095fd20
extern nuvec_s g_unk0095fd20;

// FUNCTION: LEGOBATMAN 0x005cac20
static f32 FUN_005cac20(nuvec_s *axis) {
  nuvec_s normal;
  f32 vertical;
  NuVecNorm(&normal, axis);
  vertical = NuFabs(NuVecDot(&normal, &g_unk0095fd20));
  f32 product =
      (1.0f - NuSinApprox(0x4000 - (i32)(vertical * -16384.0))) * vertical;
  f32 factor = 1.0f - product;
  return factor;
}

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

// The nearest build-it in reach. mode 1: only ones nobody is building;
// mode 2: any.
// FUNCTION: LEGOBATMAN 0x005cac90
GIZBUILDIT *FUN_005cac90(WORLDINFO_s *world, GameObject_s *player, i32 mode) {
  if (world->giz_buildit_sys == NULL || player == NULL) {
    return NULL;
  }
  nuvec_s position = player->v80;
  f32 lower_y = player->lower_position.y;
  f32 upper_y = player->upper_position.y;
  f32 nearest_distance = 1000000.0f;
  GIZBUILDIT *nearest = NULL;
  nuvec_s direction;
  NuVecRotateY(&direction, &v001, (u16)player->facing_angle);
  GIZBUILDIT *buildit = world->giz_buildit_sys->buildits;
  for (i32 i = 0; i < world->giz_buildit_sys->count; i++, buildit++) {
    if (mode != 2) {
      if (!buildit->visible || !buildit->active ||
          ((u8 *)buildit->parts)[9] == 0) {
        continue;
      }
      if (mode == 1) {
        if (buildit->build_state != 0 || g_unk009604c8 == -1) {
          continue;
        }
        i32 p;
        for (p = 0; p < 8; p++) {
          GameObject_s *object = Player[p];
          if (object != NULL && object->b9db == g_unk009604c8 &&
              object->techno == (TECHNO_s *)buildit) {
            break;
          }
        }
        if (p < 8) {
          continue;
        }
      }
    }
    f32 height = buildit->b75 / 100.0 * buildit->bounds_radius;
    if (upper_y < buildit->start_position.y - height ||
        lower_y > buildit->start_position.y + height) {
      continue;
    }
    f32 radius = buildit->bounds_radius + (f64)0.3f;
    nuvec_s delta;
    f32 distance = NuVecXZDistSqr(&buildit->start_position, &position, &delta);
    radius = radius * radius;
    if (distance < radius && distance < nearest_distance) {
      nearest_distance = distance;
      nearest = buildit;
    }
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x005cae80
GIZBUILDIT *FUN_005cae80(WORLDINFO_s *world) {
  GIZBUILDITSYS *system = world->giz_buildit_sys;
  if (system != NULL) {
    GIZBUILDIT *buildit = system->buildits;
    i32 count = system->count;
    for (i32 index = 0; index < count; ++index, ++buildit) {
      u16 flags = *(u16 *)((u8 *)buildit + 0x7e);
      if ((flags & 2) != 0 && (flags & 4) != 0 && buildit->b72 == 0 &&
          (flags & 1) != 0) {
        return buildit;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005caed0
i32 Unk_005caed0(GIZBUILDIT *buildit) {
  if (buildit != NULL && buildit->built_object_count == 0 &&
      buildit->b72 == 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005caef0
int IsByte71Two(Byte71View *p) {
  if (p && p->v == 2)
    return 1;
  return 0;
}

void GameAnimSet_SetVisibility(void *set, i32 visibility);

// FUNCTION: LEGOBATMAN 0x005caf10
void Unk_005caf10(GIZBUILDIT *buildit) {
  if (buildit != NULL) {
    if (buildit->p18 == NULL) {
      GameAnimSet_SetVisibility(buildit->parts, 0);
    }
    buildit->visible = 0;
  }
}

struct Unk5caf40Entry {
  char pad0[0x24];
  char *p24;
};

struct Unk5caf40Obj {
  char pad0[0x14];
  Unk5caf40Entry **entries;
  char pad18[0x70 - 0x18];
  u8 count;
  char pad71[2];
  u8 index;
};

extern void SetHeadTarget(void *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                          f32 a6);

// FUNCTION: LEGOBATMAN 0x005caf40
void FUN_005caf40(Unk5caf40Obj *self, void *o) {
  if (self->count != 0) {
    i32 i = self->index;
    if (i >= (i32)self->count)
      i = self->count - 1;
    SetHeadTarget(o, (nuvec_s *)(self->entries[i]->p24 + 0x30), 0, 2.0f, 1.0f,
                  2.0f);
  }
}

extern nuvec_s v000;
extern WORLDINFO_s *WORLD;
// Build-it anim pieces: the object list of a GIZBUILDIT's anim set.
struct BuildItAnimData {
  NUMTX start_mtx; // 0x00
  NUMTX end_mtx;   // 0x40
  NUMTX draw_mtx;  // 0x80
  f32 wobble_time; // 0xc0
  u8 wobble_axis;  // 0xc4
  u8 pad_c5;
  u8 was_drawn; // 0xc6
  u8 pad_c7;
};

struct BuildItPiece {
  BuildItPiece *next; // 0x00
  u32 special;        // 0x04, nuhspecial_s starts here
  u8 pad8[0x24 - 8];
  BuildItAnimData *data; // 0x24
};

extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);
void NuSpecialGetRadius(void *special, nuvec_s *center, f32 *radius);
void PushAway(nuvec_s *centre, f32 radius, nuvec_s *min, nuvec_s *max,
              GameObject_s *player, void *a, i32 b, f32 c, i32 d);

extern "C" {
void NuMtxToQuat(NUMTX *m, NUQUAT *q);
void NuQuatSlerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t);
void NuQuatToMtx(NUQUAT *quat, NUMTX *out);
i32 NuSpecialDrawAt(void *sp, NUMTX *mtx);
void NuRndrStartReflectionRender(i32 value);
void NuRndrEndReflectionRender(void);
}
i32 MatrixReflection(NUMTX *matrix, i32 axis, f32 plane, f32 override_plane,
                     NUMTX *out);

// Flies a piece towards its place while the player builds.
// FUNCTION: LEGOBATMAN 0x005caf90
void FUN_005caf90(GIZBUILDIT *buildit, BuildItPiece *piece) {
  BuildItAnimData *data = piece->data;
  f32 progress = 1.0f - NuFdiv(buildit->step_timer, buildit->step_duration);
  NUMTX *draw;
  NUMTX result;
  NUMTX from;
  NUMTX to;
  NUQUAT rotation;
  NUQUAT from_rotation;
  NUQUAT to_rotation;
  nuvec_s from_position;
  nuvec_s to_position;
  nuvec_s position;
  if (GizBuildit_AutoBuildPosFn != NULL) {
    draw = NuSpecialGetDrawMtx(&piece->special);
    GizBuildit_AutoBuildPosFn(NULL, &buildit->start_position, &position, NULL);
    draw->m30 = position.x;
    draw->m31 = position.y;
    draw->m32 = position.z;
  } else {
    draw = NuSpecialGetDrawMtx(&piece->special);
  }
  if (progress > 0.0f) {
    from = *draw;
    from.m30 = from.m31 = from.m32 = 0.0f;
    to = data->end_mtx;
    to.m30 = to.m31 = to.m32 = 0.0f;
    NuMtxToQuat(&from, &from_rotation);
    NuMtxToQuat(&to, &to_rotation);
    NuQuatSlerp(&rotation, &from_rotation, &to_rotation, progress);
    NuQuatToMtx(&rotation, &result);
    from_position = *(nuvec_s *)&draw->m30;
    to_position = *(nuvec_s *)&data->end_mtx.m30;
    result.m30 = (to_position.x - from_position.x) * progress + from_position.x;
    result.m31 = (to_position.y - from_position.y) * progress +
                 from_position.y +
                 NuSinApprox((i32)(progress * 32768.0)) * (f64)0.1f;
    result.m32 = (to_position.z - from_position.z) * progress + from_position.z;
    *draw = result;
  }
  if (buildit->p18 != NULL) {
    data->draw_mtx = *draw;
  } else {
    NuSpecialSetDrawMtx(&piece->special, draw);
  }
}

// STUB: LEGOBATMAN 0x005cb1f0
void GizDrawBuildItPiece(GameObject_s *object, i32 draw_reflection) {
  GIZBUILDIT *buildit;
  BuildItPiece *piece;
  BuildItAnimData *data;
  f32 progress;
  NUMTX matrix;
  NUMTX from;
  NUMTX to;
  NUMTX result;
  NUMTX reflected;
  NUQUAT from_rotation;
  NUQUAT to_rotation;
  NUQUAT rotation;
  nuvec_s to_position;
  if ((buildit = (GIZBUILDIT *)object->techno) == NULL || buildit->b72 == 0 ||
      buildit->build_state != 0 || buildit->anim_object_count == 0) {
    return;
  }
  progress = 1.0f - buildit->step_timer / buildit->step_duration;
  piece = ((BuildItPiece **)buildit->p14)[buildit->built_object_count];
  data = piece->data;
  matrix = data->start_mtx;
  if (progress > 0.0f) {
    from = matrix;
    from.m30 = from.m31 = from.m32 = 0.0f;
    to = data->end_mtx;
    to.m30 = to.m31 = to.m32 = 0.0f;
    NuMtxToQuat(&from, &from_rotation);
    NuMtxToQuat(&to, &to_rotation);
    NuQuatSlerp(&rotation, &from_rotation, &to_rotation, progress);
    NuQuatToMtx(&rotation, &result);
    to_position = *(nuvec_s *)&data->end_mtx.m30;
    result.m30 = (to_position.x - matrix.m30) * progress + matrix.m30;
    result.m31 = (to_position.y - matrix.m31) * progress + matrix.m31 +
                 NuSinApprox((i64)(progress * 32768.0)) * 0.1f;
    result.m32 = (to_position.z - matrix.m32) * progress + matrix.m32;
    matrix = result;
  }
  if (buildit->p18 != NULL) {
    data->draw_mtx = matrix;
    return;
  }
  NuSpecialDrawAt(&piece->special, &matrix);
  if (draw_reflection != 0) {
    if (MatrixReflection(&matrix, *(u8 *)((char *)object + 0x15c3),
                         object->f1548, WORLD->current_level->reflect_y,
                         &reflected) != 0) {
      NuRndrStartReflectionRender(0);
      NuSpecialDrawAt(&piece->special, &reflected);
      NuRndrEndReflectionRender();
    }
  }
}

extern "C++" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *dst, nuvec_s *src, f32 scale);

#define BUILDIT_OF(o) ((GIZBUILDIT *)(o)->techno)
#define BUILDIT_DATA(o, i) (((BuildItPiece **)BUILDIT_OF(o)->p14)[i]->data)

// FUNCTION: LEGOBATMAN 0x005cb470
void GizGetBuildItPlayerPos(GameObject_s *player, nuvec_s *position,
                            nuvec_s *target) {
  BuildItAnimData *data;
  i32 count;
  i32 index;
  i32 batch_count;
  i32 end;
  nuvec_s total;
  nuvec_s *end_position;
  f32 dx;
  f32 dz;
  f32 inverse_distance;
  if (BUILDIT_OF(player) == NULL || BUILDIT_OF(player)->parts == NULL ||
      BUILDIT_OF(player)->anim_object_count == 0) {
    return;
  }
  count = BUILDIT_OF(player)->anim_object_count;
  index = BUILDIT_OF(player)->built_object_count;
  if (index >= count) {
    index = count - 1;
  }
  if (position != NULL) {
    index = (index / BUILDIT_OF(player)->b74) * BUILDIT_OF(player)->b74;
    batch_count = 0;
    end = index;
    while (batch_count < BUILDIT_OF(player)->b74 && end < count) {
      ++batch_count;
      ++end;
    }
    total = v000;
    for (; index < end; ++index) {
      data = BUILDIT_DATA(player, index);
      NuVecAdd(&total, &total, (nuvec_s *)&data->start_mtx.m30);
    }
    if (batch_count > 1) {
      NuVecScale(position, &total, 1.0f / batch_count);
    } else {
      *position = total;
    }
    position->x = (BUILDIT_OF(player)->start_position.x + position->x) * 0.5;
    position->z = (BUILDIT_OF(player)->start_position.z + position->z) * 0.5;
    batch_count = BUILDIT_OF(player)->built_object_count;
    if (batch_count >= BUILDIT_OF(player)->anim_object_count) {
      batch_count = BUILDIT_OF(player)->anim_object_count - 1;
    }
    data = BUILDIT_DATA(player, batch_count);
    end_position = (nuvec_s *)&data->end_mtx.m30;
    dx = position->x - end_position->x;
    dz = position->z - end_position->z;
    inverse_distance = 1.0f / NuFsqrt(dx * dx + dz * dz);
    position->x += inverse_distance * dx * player->radius;
    position->z += inverse_distance * dz * player->radius;
  }
  if (target != NULL) {
    data = BUILDIT_DATA(player, index);
    *target = *(nuvec_s *)&data->end_mtx.m30;
  }
}

// FUNCTION: LEGOBATMAN 0x005cb680
void GizBuildItPushAwayFromStart(GameObject_s *player, GIZBUILDIT *buildit) {
  BuildItAnimData *data;
  BuildItPiece *object;
  nuvec_s maximum = v000;
  nuvec_s minimum = v000;
  nuvec_s start_position;
  nuvec_s centre;
  nuvec_s radius_centre;
  nuvec_s player_position;
  nuvec_s position;
  f32 radius;
  f32 nearest_distance;
  f32 dx;
  f32 dz;
  f32 distance;
  i32 nearest = 0;
  i32 i;
  if (player == NULL || buildit == NULL || buildit->parts == NULL ||
      buildit->anim_object_count == 0) {
    return;
  }
  minimum.x = 1.0e9f;
  minimum.z = 1.0e9f;
  player_position = player->v80;
  maximum.x = -1.0e9f;
  maximum.z = -1.0e9f;
  start_position = buildit->start_position;
  if (buildit->flags76 & 0x10) {
    nearest_distance = 1.0e9f;
    for (i = 0; i < buildit->anim_object_count; ++i) {
      data = ((BuildItPiece **)buildit->p14)[i]->data;
      position = *(nuvec_s *)&data->start_mtx.m30;
      dx = position.x - player_position.x;
      dz = position.z - player_position.z;
      distance = dz * dz + dx * dx;
      if (distance < nearest_distance) {
        nearest_distance = distance;
        centre = position;
        nearest = i;
      }
    }
    object = ((BuildItPiece **)buildit->p14)[nearest];
    NuSpecialGetBounds(&object->special, &minimum, &maximum);
    NuSpecialGetRadius(&object->special, &radius_centre, &radius);
  } else {
    centre = start_position;
    for (i = 0; i < buildit->anim_object_count; ++i) {
      data = ((BuildItPiece **)buildit->p14)[i]->data;
      position = *(nuvec_s *)&data->start_mtx.m30;
      dx = position.x - start_position.x;
      dz = position.z - start_position.z;
      if (!(maximum.x > dx)) {
        maximum.x = dx;
      }
      if (!(maximum.z > dz)) {
        maximum.z = dz;
      }
      if (!(minimum.x < dx)) {
        minimum.x = dx;
      }
      if (!(minimum.z < dz)) {
        minimum.z = dz;
      }
    }
    radius = maximum.z * maximum.z + maximum.x * maximum.x;
    radius = NuFsqrt(radius);
  }
  maximum.x += centre.x;
  maximum.z += centre.z;
  minimum.x += centre.x;
  minimum.z += centre.z;
  PushAway(&centre, radius, &minimum, &maximum, player, NULL, 0, 1.0f, 0);
}

// FUNCTION: LEGOBATMAN 0x005cbd70
void GizBuildItPushAwayFromEnd(GameObject_s *player) {
  GIZBUILDIT *buildit;
  BuildItAnimData *data;
  nuvec_s centre;
  nuvec_s end_position;
  nuvec_s minimum;
  nuvec_s maximum;
  nuvec_s radius_centre;
  nuvec_s player_position;
  nuvec_s position;
  BuildItPiece *object;
  f32 radius;
  f32 radius_squared = -1.0e9f;
  f32 nearest_distance;
  f32 dx;
  f32 dz;
  f32 distance;
  i32 i;
  i32 j;
  i32 nearest = 0;
  if (WORLD->giz_buildit_sys == NULL) {
    return;
  }
  player_position = player->v80;
  buildit = ((GIZBUILDITSYS *)WORLD->giz_buildit_sys)->buildits;
  for (i = 0; i < ((GIZBUILDITSYS *)WORLD->giz_buildit_sys)->count;
       ++i, ++buildit) {
    centre = v000;
    if ((buildit->flags76 & 8) == 0 || !buildit->visible ||
        buildit->built_object_count <= 0) {
      continue;
    }
    end_position = buildit->position;
    minimum.x = 1.0e9f;
    minimum.z = 1.0e9f;
    maximum.x = -1.0e9f;
    maximum.z = -1.0e9f;
    if ((buildit->flags76 & 0x10) != 0) {
      nearest_distance = 1.0e9f;
      for (j = 0; j < buildit->built_object_count; ++j) {
        data = ((BuildItPiece **)buildit->p14)[j]->data;
        position = *(nuvec_s *)&data->end_mtx.m30;
        dx = position.x - player_position.x;
        dz = position.z - player_position.z;
        distance = dz * dz + dx * dx;
        if (distance < nearest_distance) {
          nearest_distance = distance;
          centre = position;
          nearest = j;
        }
      }
      object = ((BuildItPiece **)buildit->p14)[nearest];
      NuSpecialGetBounds(&object->special, &minimum, &maximum);
      NuSpecialGetRadius(&object->special, &radius_centre, &radius);
    } else {
      centre.y = end_position.y;
      for (j = 0; j < buildit->built_object_count; ++j) {
        data = ((BuildItPiece **)buildit->p14)[j]->data;
        position = *(nuvec_s *)&data->end_mtx.m30;
        centre.x += position.x;
        centre.z += position.z;
        dx = position.x - end_position.x;
        dz = position.z - end_position.z;
        if (!(maximum.x > dx)) {
          maximum.x = dx;
        }
        if (!(maximum.z > dz)) {
          maximum.z = dz;
        }
        if (!(minimum.x < dx)) {
          minimum.x = dx;
        }
        if (!(minimum.z < dz)) {
          minimum.z = dz;
        }
        distance = dx * dx + dz * dz;
        if (distance > radius_squared) {
          radius_squared = distance;
        }
      }
      centre.x /= buildit->built_object_count;
      centre.z /= buildit->built_object_count;
      radius = NuFsqrt(radius_squared);
    }
    maximum.x += centre.x;
    maximum.y = centre.y + 0.01f;
    maximum.z += centre.z;
    minimum.x += centre.x;
    minimum.y = centre.y;
    minimum.z += centre.z;
    PushAway(&centre, radius, &minimum, &maximum, player, NULL, 0, 1.0f, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005cc110
// Register swap: the original keeps player in edi and build_amount in esi.
f32 GizBuildItMul(GameObject_s *player) {
  if ((player->b1fc & 0x80) && Player_HasFastBuild(player))
    return 3.0f;
  GIZBUILDIT *buildit;
  i32 amount;
  i32 completed;
  i32 total;
  amount = player->b9da;
  buildit = (GIZBUILDIT *)player->techno;
  completed = buildit->built_object_count - amount;
  total = buildit->anim_object_count;
  if (completed + amount >= (total + completed) / 2)
    amount = total - completed - amount;
  if (amount > 10)
    amount = 10;
  else if (amount < 0)
    amount = 0;
  return (f64)amount / 10.0 + 1.0;
}

// FUNCTION: LEGOBATMAN 0x005cc1a0
void ReleaseBuildIt(GameObject_s *player, i32 blend) {
  if (g_unk009604c8 != -1 && player->b9db == g_unk009604c8) {
    player->b9db = -1;
    GameCam_Blend(g_unk0095f624, 0.5f, blend ? 0.6f : 0.0f, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x005cc200
void GizBuildIts_PostLoad(void *world, void *sys_ptr) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZBUILDIT *buildit = sys->buildits;
  for (i32 i = 0; i < sys->count; i++, buildit++) {
    if (buildit->b7) {
      buildit->s7c = Unk005de820(world, buildit->s7c);
      buildit->b7 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005cc260
void *GizBuildIts_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sizeof(GIZBUILDITSYS));
  sys->max = world->current_level->max_buildits;
  sys->max_parts = world->current_level->max_buildit_objects;
  sys->buildits = (GIZBUILDIT *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sys->max * sizeof(GIZBUILDIT));
  sys->p0c =
      Unk00603df0(&world->buf104, &world->bufEnd108, 200, sys->max_parts);
  sys->p10 =
      GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max_parts * 4);
  for (i32 i = 0; i < sys->max; i++)
    sys->buildits[i].parts = Unk00603bc0(&world->buf104, &world->bufEnd108,
                                         sys->p0c, world->game_anim_sys);
  world->giz_buildit_sys = sys;
  return sys;
}

// FUNCTION: LEGOBATMAN 0x005cc340
void GizBuildit_SetVisibility(GIZBUILDIT *buildit, i32 visible) {
  if (buildit != NULL) {
    Unk00604f10(buildit->parts, visible);
    buildit->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005cc380
void GizmoBuildit_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    GizBuildit_SetVisibility((GIZBUILDIT *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x005cc3c0
nuvec_s *GizmoBuildit_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZBUILDIT *)gizmo->object)->position;
  return NULL;
}

typedef struct BUILDITANIMOBJ_s {
  struct BUILDITANIMOBJ_s *next; // 0x00
  u32 special;                   // 0x04, inline nuhspecial_s
  u8 pad8[0x10 - 8];
  void *p10;       // 0x10
  void *p14;       // 0x14
  f32 start_frame; // 0x18
  f32 end_frame;   // 0x1c
  u32 pad20;
  BuildItAnimData *data; // 0x24
} BUILDITANIMOBJ;

typedef struct BUILDITANIMSET_s {
  u8 pad0[0x24];
  BUILDITANIMOBJ *objects; // 0x24
} BUILDITANIMSET;

extern "C" void *memset(void *, int, unsigned int);
void EvalAnim(void *special, f32 frame, NUMTX *matrix, i32 flags);
void NuMtxRotateY(NUMTX *m, i32 a);
i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x005cc3e0
void GizBuildit_Reset(GIZBUILDIT *buildit, WORLDINFO_s *world) {
  buildit->active = 1;
  buildit->visible = 1;
  buildit->b9 = 0;
  buildit->start_position = buildit->position = buildit->v1c;
  buildit->bounds_radius = NuSinApprox(0x6000);
  if (buildit->parts != NULL &&
      ((BUILDITANIMSET *)buildit->parts)->objects != NULL) {
    BUILDITANIMOBJ *object;
    f32 span;
    f32 span_z;
    struct {
      nuvec_s start_max;
      nuvec_s start_min;
      nuvec_s end_max;
      nuvec_s end_min;
    } box;
    box.start_min.x = box.end_min.x = 1000000000.0f;
    box.start_max.x = box.end_max.x = -1000000000.0f;
    box.start_min.y = box.end_min.y = 1000000000.0f;
    box.start_max.y = box.end_max.y = -1000000000.0f;
    box.start_min.z = box.end_min.z = 1000000000.0f;
    box.start_max.z = box.end_max.z = -1000000000.0f;
    for (object = ((BUILDITANIMSET *)buildit->parts)->objects; object != NULL;
         object = object->next) {
      NUMTX evaluated;
      BuildItAnimData *data = object->data;
      memset(data, 0, 0xc8);
      EvalAnim(&object->special, object->start_frame, &evaluated, 1);
      data->start_mtx = evaluated;
      if (buildit->p18 != NULL) {
        data->start_mtx.m30 -= ((GIZBUILDIT *)buildit->p18)->v1c.x;
        data->start_mtx.m31 -= ((GIZBUILDIT *)buildit->p18)->v1c.y;
        data->start_mtx.m32 -= ((GIZBUILDIT *)buildit->p18)->v1c.z;
        NuMtxRotateY(&data->start_mtx, (u16)buildit->s78);
        data->start_mtx.m30 = buildit->v1c.x + data->start_mtx.m30;
        data->start_mtx.m31 = buildit->v1c.y + data->start_mtx.m31;
        data->start_mtx.m32 = buildit->v1c.z + data->start_mtx.m32;
        data->draw_mtx = data->start_mtx;
      }
      EvalAnim(&object->special, object->end_frame, &evaluated, 1);
      data->end_mtx = evaluated;
      if (buildit->p18 != NULL) {
        data->end_mtx.m30 -= ((GIZBUILDIT *)buildit->p18)->v1c.x;
        data->end_mtx.m31 -= ((GIZBUILDIT *)buildit->p18)->v1c.y;
        data->end_mtx.m32 -= ((GIZBUILDIT *)buildit->p18)->v1c.z;
        NuMtxRotateY(&data->end_mtx, (u16)buildit->s78);
        data->end_mtx.m30 = buildit->v1c.x + data->end_mtx.m30;
        data->end_mtx.m31 = buildit->v1c.y + data->end_mtx.m31;
        data->end_mtx.m32 = buildit->v1c.z + data->end_mtx.m32;
      }
      if (data->start_mtx.m30 < box.start_min.x)
        box.start_min.x = data->start_mtx.m30;
      if (data->start_mtx.m30 > box.start_max.x)
        box.start_max.x = data->start_mtx.m30;
      if (data->start_mtx.m31 < box.start_min.y)
        box.start_min.y = data->start_mtx.m31;
      if (data->start_mtx.m31 > box.start_max.y)
        box.start_max.y = data->start_mtx.m31;
      if (data->start_mtx.m32 < box.start_min.z)
        box.start_min.z = data->start_mtx.m32;
      if (data->start_mtx.m32 > box.start_max.z)
        box.start_max.z = data->start_mtx.m32;
      if (data->end_mtx.m30 < box.end_min.x)
        box.end_min.x = data->end_mtx.m30;
      if (data->end_mtx.m30 > box.end_max.x)
        box.end_max.x = data->end_mtx.m30;
      if (data->end_mtx.m31 < box.end_min.y)
        box.end_min.y = data->end_mtx.m31;
      if (data->end_mtx.m31 > box.end_max.y)
        box.end_max.y = data->end_mtx.m31;
      if (data->end_mtx.m32 < box.end_min.z)
        box.end_min.z = data->end_mtx.m32;
      if (data->end_mtx.m32 > box.end_max.z)
        box.end_max.z = data->end_mtx.m32;
      data->wobble_time = 0.2f;
    }
    buildit->start_position.x = (box.start_max.x + box.start_min.x) * 0.5;
    buildit->start_position.y = (box.start_min.y + box.start_max.y) * 0.5;
    buildit->start_position.z = (box.start_min.z + box.start_max.z) * 0.5;
    span = box.start_max.x - box.start_min.x;
    span_z = box.start_max.z - box.start_min.z;
    if (span > span_z) {
      buildit->bounds_radius = span;
    } else {
      buildit->bounds_radius = span_z;
    }
    buildit->bounds_radius *= NuSinApprox(0x6000);
    buildit->position.x = (box.end_max.x + box.end_min.x) * 0.5;
    buildit->position.y = (box.end_min.y + box.end_max.y) * 0.5;
    buildit->position.z = (box.end_min.z + box.end_max.z) * 0.5;
  }
  if (buildit->s58 != 0) {
    buildit->flags76 |= 1;
  } else {
    buildit->flags76 &= 0xfffe;
  }
  buildit->build_state = 0;
  buildit->built_object_count = 0;
  if (world != NULL) {
    buildit->room_index = world->scn140 != NULL
                              ? NuPortalWhichRoom(world->scn140, &buildit->v1c)
                              : -1;
  }
}

// FUNCTION: LEGOBATMAN 0x005cc7e0
void GizBuildIts_Reset(void *world, void *sys_ptr, void *progress_ptr) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  GIZBUILDITPROGRESS *progress = (GIZBUILDITPROGRESS *)progress_ptr;
  GIZBUILDIT *buildit = sys->buildits;
  for (i32 i = 0; i < sys->count; i++, buildit++) {
    GizBuildit_Reset(buildit, (WORLDINFO_s *)world);
    if (progress != NULL && i < 64) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      buildit->build_state = (progress->complete[word] & bit) ? 2 : 0;
      buildit->visible = (progress->visible[word] & bit) != 0;
      buildit->active = (progress->active[word] & bit) != 0;
      buildit->b9 = (progress->b9[word] & bit) != 0;
      buildit->built_object_count = progress->built[i];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005cc8c0
void GizBuildIts_EarlyUpdate(void *world, void *sys_ptr, f32 dt) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZBUILDIT *buildit = sys->buildits;
  for (i32 i = 0; i < sys->count; i++, buildit++) {
    buildit->b2 = 0;
    buildit->b72 = 0;
  }
}

void GizBuildIts_Draw(void *world, void *sys, f32 dt);

void ResetShadowMapRendering(void);
void EnableShadowMapRendering(i32 enable);
struct Unk5cc900Obj {
  char pad0[0x16];
  u8 b16;
};

// FUNCTION: LEGOBATMAN 0x005cc900
i32 FUN_005cc900(Unk5cc900Obj *obj) {
  if (obj->b16 != 0)
    return 0;
  if (g_unk00960894->area != NULL && (g_unk00960894->area->flags & 0x40))
    return 0;
  return FUN_005cae80(WorldInfo_CurrentlyActive()) != NULL;
}

void GameAnimSet_DrawReflection(struct GAMEANIMSET_s *set, i32 axis, f32 offset,
                                NUMTX *matrix);
// GLOBAL: LEGOBATMAN 0x00abe214
extern void (*g_unk00abe214)(WORLDINFO_s *world, GIZBUILDIT *buildit,
                             i32 reflect);

// FUNCTION: LEGOBATMAN 0x005cca60
void GizBuildIts_Draw(void *world_ptr, void *sys_ptr, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  NUMTX matrix;
  if (sys == NULL)
    return;
  GIZBUILDIT *buildit = sys->buildits;
  for (i32 i = 0; i < sys->count; i++, buildit++) {
    if (!buildit->visible ||
        (buildit->room_index >= 0 && world->p2ad8[buildit->room_index] == 0))
      continue;
    if (!(buildit->flags76 & 0x400))
      ResetShadowMapRendering();
    else
      EnableShadowMapRendering(0);
    if (g_unk00abe214 != NULL)
      g_unk00abe214(world, buildit, buildit->flags76 & 0x100);
    if (buildit->p18 != NULL) {
      BUILDITANIMSET *set = (BUILDITANIMSET *)buildit->parts;
      if (set == NULL)
        continue;
      f32 reflection_height = 0.0f;
      if ((buildit->flags76 & 0x100) && set->objects != NULL &&
          set->objects->data != NULL)
        reflection_height = buildit->f50 + set->objects->data->start_mtx.m31;
      for (BUILDITANIMOBJ *object = set->objects; object != NULL;
           object = object->next) {
        BuildItAnimData *data = object->data;
        matrix = data->draw_mtx;
        data->was_drawn = (u8)NuSpecialDrawAt(&object->special, &matrix);
        if ((buildit->flags76 & 0x100) && !(object->pad20 & 2) &&
            MatrixReflection(&data->draw_mtx, 2, reflection_height,
                             WORLD->current_level->reflect_y, &matrix))
          NuSpecialDrawAt(&object->special, &matrix);
      }
    } else {
      ResetShadowMapRendering();
      if (buildit->flags76 & 0x100)
        GameAnimSet_DrawReflection((struct GAMEANIMSET_s *)buildit->parts, 2,
                                   buildit->f50, NULL);
    }
  }
  ResetShadowMapRendering();
}

struct KPMtx {
  f32 m[16];
};
struct KPAnimData {
  char pad0[0x40];
  KPMtx end_mtx;
};
struct KPObj {
  KPObj *next;
  u32 special;
  char pad8[0x24 - 8];
  KPAnimData *data;
};
struct KPAnimSet {
  char pad0[0x24];
  KPObj *objects;
};
struct KPAddPart {
  KPMtx *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc[2];
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  void *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void *impact_fn;
  u32 pad40[(0x50 - 0x40) / 4];
  void *stop_fn;
  u32 pad54;
  void *draw_fn;
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;
  u32 pada0[(0xd4 - 0xa0) / 4];
  u8 flicker_flags;
  u8 padd5a;
  u8 padd5b;
  u8 padd5c;
};
struct KPPart {
  char pad0[0x100];
  f32 time_remaining;
};
extern KPAddPart Default_ADDPART;
extern nuvec_s v000;
extern f32 FRAMETIME;
KPPart *AddPart(KPAddPart *part);
extern "C" void PartStop_Flickerer(PART_s *part);
extern "C" void PartDraw_Flickerer(void);
extern "C" void PartImpact_Brick(void);

// FUNCTION: LEGOBATMAN 0x005cc940
void GizBuildIt_KillParts(GIZBUILDIT *buildit) {
  nuvec_s velocity;
  KPObj *object;
  if (buildit == NULL) {
    return;
  }
  velocity = v000;
  if (buildit->parts == NULL) {
    return;
  }
  object = ((KPAnimSet *)buildit->parts)->objects;
  while (object != NULL) {
    KPPart *part;
    KPMtx matrix;
    KPAddPart params = Default_ADDPART;
    KPAnimData *data = object->data;
    matrix = data->end_mtx;
    params.matrix = &matrix;
    params.velocity = &velocity;
    params.special = &object->special;
    params.start_radius = 0.2f;
    params.end_radius = 0.2f;
    params.gravity = -4.0f;
    params.flags = 0x90;
    params.flicker_flags = 1;
    params.stop_fn = (void *)PartStop_Flickerer;
    params.draw_fn = (void *)PartDraw_Flickerer;
    params.impact_fn = (void *)PartImpact_Brick;
    params.time_step = FRAMETIME;
    part = AddPart(&params);
    if (part != NULL) {
      part->time_remaining = qrand() * 1.5259021893143654e-05 * 2.0 + 7.0;
    }
    object = object->next;
  }
}

// FUNCTION: LEGOBATMAN 0x005ccc30
i32 GizBuildIts_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_buildits;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ccc50
void GizBuildIts_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                           void *sys_ptr) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->buildits[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->buildits[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005cccb0
char *GizmoBuildit_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZBUILDIT *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005cccc0
i32 GizmoBuildit_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  GIZBUILDIT *buildit = (GIZBUILDIT *)gizmo->object;
  if (((buildit->visible && buildit->active) || b != 0) &&
      buildit->build_state == 2)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005cccf0
char *GizmoBuildit_GetOutputName(GIZMO *gizmo, i32 output) {
  return "Finished";
}

// FUNCTION: LEGOBATMAN 0x005ccd00
i32 GizmoBuildit_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x005ccd10
void *GizBuildIts_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZBUILDITPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005ccd30
void GizBuildIts_ClearProgress(void *world, void *progress_ptr) {
  GIZBUILDITPROGRESS *progress = (GIZBUILDITPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->complete, 0, sizeof(progress->complete));
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->b9, 0, sizeof(progress->b9));
    memset(progress->built, 0, sizeof(progress->built));
  }
}

// FUNCTION: LEGOBATMAN 0x005ccd70
void GizBuildIts_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  GIZBUILDITPROGRESS *progress = (GIZBUILDITPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  GizBuildIts_ClearProgress(NULL, progress);
  GIZBUILDIT *buildit = sys->buildits;
  for (i32 i = 0; i < sys->count; i++, buildit++) {
    if (i >= 64)
      break;
    i32 word = i / 32;
    u32 bit = 1 << (i & 31);
    if (buildit->build_state != 0)
      progress->complete[word] |= bit;
    if (!buildit->visible)
      progress->visible[word] &= ~bit;
    if (!buildit->active)
      progress->active[word] &= ~bit;
    if (buildit->b9)
      progress->b9[word] |= bit;
    progress->built[i] = buildit->built_object_count;
  }
}

// FUNCTION: LEGOBATMAN 0x005cce30
u32 GizBuildIts_TotalScore(void *world) {
  u32 total = 0;
  GIZBUILDITSYS *sys = ((WORLDINFO_s *)world)->giz_buildit_sys;
  if (sys != NULL) {
    GIZBUILDIT *buildit = sys->buildits;
    if (buildit != NULL) {
      for (i32 i = 0; i < sys->count; i++, buildit++)
        total += buildit->completion_score;
    }
  }
  return total;
}

// FUNCTION: LEGOBATMAN 0x005cce70
void GizBuildIt_Finish(GIZBUILDIT *buildit) {
  buildit->build_state = 2;
  if (buildit->turn_off_when_complete) {
    if (buildit->p18 == NULL)
      Unk00604f10(buildit->parts, 0);
    buildit->visible = 0;
  }
  if (GizBuildIt_FinishFn != NULL)
    GizBuildIt_FinishFn(buildit);
}

// FUNCTION: LEGOBATMAN 0x005cceb0
void GizBuildIt_SetStepTime(GIZBUILDIT *buildit, GameObject_s *player) {
  buildit->step_duration = 0.3f;
  if (player != NULL)
    buildit->step_duration /= GizBuildItMul(player);
  buildit->step_timer = buildit->step_duration;
}

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void GizmoFileReadGameAnimSet(void *set, void *world, void *fn, u8 version,
                              char *type_name, char *name);
i32 GizmoBlowupGetNameTableId(char *name);

struct Unk5cd0b0Mat {
  u8 b[0x40];
};
struct Unk5cd0b0Obj {
  u8 pad0[0x24];
  Unk5cd0b0Mat *mat;
};
i32 GameAnimSet_JumpToEnd(void *set);
void GameAnimSet_SetVisibility(void *set, i32 visibility);

struct Unk5ccee0InstAnim {
  u8 pad0[0x4c];
  f32 ltime; // 0x4c
  u32 flags; // 0x50, 1 playing
};
struct Unk5ccee0Part {
  u8 pad0[0x10];
  Unk5ccee0InstAnim *instance_animation; // 0x10
  u8 pad14[4];
  f32 start_frame; // 0x18
  u8 pad1c[0x24 - 0x1c];
  BuildItAnimData *data; // 0x24
};
struct Unk5ccee0Obj {
  u8 pad0[0x10];
  void *set;
  Unk5ccee0Part **parts;
  u32 p18;
  u8 pad1c[0x44 - 0x1c];
  f32 f44;
  f32 f48;
  u8 pad4c[0x70 - 0x4c];
  u8 count;
  u8 b71;
  u8 b72;
  u8 cur;
  u8 pad74[0x7e - 0x74];
  u16 flags;
};
extern f32 g_unk008510d4;
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x005ccee0
void GizBuildIt_SetToStart(Unk5ccee0Obj *obj, i32 a, i32 b) {
  i32 restored_count;
  i32 i;
  f32 progress;
  if (obj == NULL || obj->set == NULL) {
    return;
  }
  if (b && obj->count != 0) {
    progress = (f32)obj->cur / obj->count;
    if (progress < 0.25f) {
      restored_count = 0;
    } else if (progress < 0.5f) {
      restored_count = obj->count >> 2;
    } else if (progress < 0.75f) {
      restored_count = obj->count * 2 / 4;
    } else {
      restored_count = obj->count * 3 / 4;
    }
  } else {
    restored_count = 0;
  }
  obj->flags |= 2;
  for (i = 0; i < obj->count; ++i) {
    BuildItAnimData *data = obj->parts[i]->data;
    if (a && i < obj->cur) {
      AddGameDebris(WORLD->p138,
                    g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)],
                    (nuvec_s *)&data->end_mtx.m30);
    }
  }
  if (obj->p18 != 0) {
    for (i = restored_count; i < obj->count; ++i) {
      BuildItAnimData *data = obj->parts[i]->data;
      data->draw_mtx = data->start_mtx;
    }
  } else {
    GameAnimSet_SetVisibility(obj->set, 1);
    for (i = restored_count; i < obj->count; ++i) {
      obj->parts[i]->instance_animation->flags &= ~1;
      obj->parts[i]->instance_animation->ltime = obj->parts[i]->start_frame;
    }
    obj->f44 = obj->f48 = 0.3f;
  }
  obj->flags &= ~4;
  obj->cur = (u8)restored_count;
  obj->b72 = 0;
  obj->b71 = 0;
}

// FUNCTION: LEGOBATMAN 0x005cd0b0
void FUN_005cd0b0(GIZBUILDIT *buildit) {
  if (buildit == NULL)
    return;
  buildit->visible = 1;
  if (buildit->p18 != NULL) {
    for (i32 i = 0; i < buildit->anim_object_count; i++) {
      Unk5cd0b0Mat *m = ((Unk5cd0b0Obj **)buildit->p14)[i]->mat;
      *(Unk5cd0b0Mat *)((u8 *)m + 0x80) = *m;
    }
  } else {
    GameAnimSet_SetVisibility(buildit->parts, 1);
    GameAnimSet_JumpToEnd(buildit->parts);
    buildit->step_timer = buildit->step_duration = 0.3f;
  }
  buildit->built_object_count = 0;
  if (buildit->parts != NULL)
    buildit->built_object_count = buildit->anim_object_count;
  buildit->b2 = 0;
  buildit->b72 = 0;
  buildit->build_state = 2;
  if (buildit->turn_off_when_complete) {
    if (buildit->p18 == NULL)
      GameAnimSet_SetVisibility(buildit->parts, 0);
    buildit->visible = 0;
  }
  if (GizBuildIt_FinishFn != NULL)
    GizBuildIt_FinishFn(buildit);
}

// FUNCTION: LEGOBATMAN 0x005cd170
i32 GizBuildIts_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  char name[0x10];
  char blowup_name[32];
  i32 total = 0;
  u8 version = EdFileReadChar();
  sys->count = EdFileReadShort();
  if (sys->count != 0) {
    GIZBUILDIT *b = sys->buildits;
    for (i32 i = 0; i < sys->count; i++, b++) {
      EdFileRead(b->name, 0x10);
      EdFileReadNuVec(&b->v1c);
      GizmoFileReadGameAnimSet(b->parts, world, NULL, version, "GizBuildit",
                               b->name);
      b->f4c = EdFileReadFloat();
      if (version <= 6)
        EdFileReadFloat();
      b->completion_score = EdFileReadShort();
      b->s58 = EdFileReadShort();
      b->b74 = EdFileReadChar();
      b->b75 = EdFileReadChar();
      if (version > 9)
        b->f54 = EdFileReadFloat();
      else
        b->f54 = 1.0f;
      if (version >= 6)
        b->f50 = EdFileReadFloat();
      b->s7c = -1;
      if (version >= 7) {
        if (version >= 8) {
          i32 len = EdFileReadChar();
          if (len != 0) {
            EdFileRead(blowup_name, len);
            b->s7c = GizmoBlowupGetNameTableId(blowup_name);
            if (b->s7c != -1)
              b->b7 = 1;
          }
        } else {
          b->s7c = EdFileReadShort();
        }
        b->s5c = EdFileReadShort();
        b->s5e = EdFileReadShort();
        EdFileReadNuVec(&b->v60);
      }
      if (version >= 9)
        b->f6c = EdFileReadFloat();
      else if (world->area != NULL && (world->area->flags & 1))
        b->f6c = 12.0f;
      else
        b->f6c = 1.75f;
      if (version < 4) {
        b->flags76 = EdFileReadChar();
        if (version >= 2) {
          if (EdFileReadChar())
            b->flags76 |= 0x40;
          if (version >= 3 && EdFileReadChar())
            b->flags76 |= 0x80;
        }
      } else {
        b->flags76 = EdFileReadShort();
      }
      if (version > 4) {
        b->s78 = EdFileReadShort();
        if (EdFileReadChar()) {
          EdFileRead(name, 0x10);
          for (i32 j = 0; j < sys->count; j++) {
            if (!NuStrICmp(sys->buildits[j].name, name)) {
              b->p18 = &sys->buildits[j];
              b->active = 1;
              b->visible = 1;
              break;
            }
          }
        }
      }
      b->anim_object_count = 0;
      b->p14 = &((void **)sys->p10)[total];
      for (BUILDITANIMOBJ *obj = ((BUILDITANIMSET *)b->parts)->objects;
           obj != NULL; obj = obj->next) {
        if ((obj->p14 != NULL && obj->p10 != NULL) || (b->flags76 & 0x40)) {
          ((void **)b->p14)[b->anim_object_count] = obj;
          b->anim_object_count++;
          total++;
        }
      }
      GizBuildit_Reset(b, world);
    }
  }
  return 1;
}
struct SetPosSpecial;
void NuSpecialSetDrawPos(SetPosSpecial *special, f32 *position);
i32 GameAnimSet_JumpToStart(struct GAMEANIMSET_s *set);

// FUNCTION: LEGOBATMAN 0x005cd460
void GizmoBuildit_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo == NULL)
    return;
  GIZBUILDIT *buildit = (GIZBUILDIT *)gizmo->object;
  buildit->active = active != 0;
  if (!buildit->active)
    return;
  if (buildit->flags76 & 0x200)
    buildit->b9 = 0;
  if (buildit->p18 == NULL)
    GameAnimSet_JumpToStart((struct GAMEANIMSET_s *)buildit->parts);
  i32 reward_released = buildit->b9;
  GizBuildit_Reset(buildit, NULL);
  buildit->b9 = reward_released != 0;
  if (!(buildit->flags76 & 0x40) || GizBuildit_AutoBuildPosFn == NULL)
    return;
  nuvec_s position;
  if (!GizBuildit_AutoBuildPosFn(NULL, &buildit->start_position, &position,
                                 NULL))
    return;
  buildit->step_timer = buildit->step_duration = 0.3f;
  for (i32 i = 0; i < buildit->anim_object_count; i++) {
    if (buildit->p18 != NULL) {
      BuildItAnimData *data = ((BUILDITANIMOBJ **)buildit->p14)[i]->data;
      *(nuvec_s *)&data->draw_mtx.m30 = position;
    } else {
      NuSpecialSetDrawPos(
          (SetPosSpecial *)&((BUILDITANIMOBJ **)buildit->p14)[i]->special,
          &position.x);
    }
    AddGameDebris(WORLD->p138,
                  g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)],
                  &position);
  }
}

extern "C" {
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
nuvec_s *NuSpecialGetPos(void *special);
nuvec_s *NuSpecialGetDrawPos(void *special);
NUMTX *NuSpecialGetMtx(void *special);
void NuSpecialSetVisibility(void *special, i32 visible);
i32 NuSpecialGetOnScreenFn(void *special);
void NuSpecialUpdate(void *special);
void NuMtxPreRotateX(NUMTX *m, i32 a);
void NuMtxPreRotateY(NUMTX *m, i32 a);
void NuMtxPreRotateZ(NUMTX *m, i32 a);
}
void EvalAnim2(void *special, f32 frame);
void Hint_SetComplete(i32 id);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32);
void NewBuzz(void *pad, f32 duration, i32);
void NewBuzzFrames(void *pad, i32 frames, i32);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
i32 FUN_0048dc20(void); // Mac: ReleaseHearts
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 flags);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index,
                           nuvec_s *position);
void Unk_ObjAction00402685(void *a, void *obj, i32 b, i32 c, i32 d, i32 e);

// GLOBAL: LEGOBATMAN 0x00960da4
extern i32 g_unk00960da4; // the build-it hint
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730; // special button
// GLOBAL: LEGOBATMAN 0x00960a24
extern f32 GIZBUILDITWOBBLEJUMPHEIGHT;
// GLOBAL: LEGOBATMAN 0x00abe204
extern f32 BuilditHopSfxWait;
// GLOBAL: LEGOBATMAN 0x00abe20c
extern void (*g_unk00abe20c)(GIZBUILDIT *buildit);

// A set piece with its running animation (Unk5ccee0Part with the special).
struct BuildItAnimPiece {
  BuildItAnimPiece *next;                // 0x00
  u32 special;                           // 0x04, nuhspecial_s starts here
  u8 pad8[0x10 - 8];                     // 0x08
  Unk5ccee0InstAnim *instance_animation; // 0x10
  u8 pad14[0x1c - 0x14];                 // 0x14
  f32 end_frame;                         // 0x1c
  u8 pad20[4];                           // 0x20
  BuildItAnimData *data;                 // 0x24
};
#define BUILDIT_PIECES(b) ((BuildItAnimPiece **)(b)->p14)

// Runs the finish hop, the building itself and the wobble of loose pieces.
// FUNCTION: LEGOBATMAN 0x005cd5d0
void GizBuildIts_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
  // GLOBAL: LEGOBATMAN 0x00960ae0
  static i32 shown_piece = -1;
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  GIZBUILDIT *buildit;
  nuvec_s displacement;
  nuvec_s reward_direction;
  nuvec_s finish_position;
  nuvec_s axis;
  nuvec_s centre;
  NUMTX matrix;
  i32 index;
  if (sys == NULL) {
    return;
  }
  if (BuilditHopSfxWait > 0.0f) {
    BuilditHopSfxWait -= FRAMETIME;
  }
  buildit = sys->buildits;
  for (index = 0; index < sys->count; ++index, ++buildit) {
    if (!buildit->visible || !buildit->active || buildit->parts == NULL ||
        buildit->anim_object_count == 0) {
      continue;
    }
    f32 progress;
    f32 amount;
    if (buildit->build_state == 1) {
      f32 timer = buildit->step_timer + FRAMETIME;
      i32 i;
      buildit->step_timer = timer;
      if (timer >= 0.6f) {
        i32 hearts;
        Hint_SetComplete(g_unk00960da4);
        GizBuildIt_Finish(buildit);
        NuVecAdd(&finish_position, &buildit->position, &buildit->v60);
        GameAudio_PlaySfx(0x4d, &finish_position, 0, 0);
        NewRumbleAllPlayers(0.75f, 0.1f, 0, 0);
        GameCam_Judder(g_unk0095f624, -0.4f, 0, NULL);
        if (!buildit->b9) {
          buildit->b9 = 1;
          hearts = FUN_0048dc20();
          if (buildit->completion_score > 0 || hearts != 0) {
            NuVecRotateX(&reward_direction, &g_unk0095fd20, (u16)buildit->s5c);
            NuVecRotateY(&reward_direction, &reward_direction,
                         (u16)buildit->s5e);
            AddPickups(buildit->completion_score, hearts, 0, 0,
                       &finish_position, &reward_direction, 2.0f, -1, 1.75f,
                       2000000.0f, NULL, 1, 0);
          }
        }
        if (buildit->s7c != -1) {
          GizmoBlowUpTypeBlowUp(world, buildit->s7c, &buildit->position);
          GameAnimSet_SetVisibility(buildit->parts, 0);
        }
        progress = 1.0f;
      } else {
        f32 ratio = (f64)timer / (f64)0.6f;
        progress = ratio;
      }
      for (i = 0; i < buildit->anim_object_count; ++i) {
        BuildItAnimPiece *piece = BUILDIT_PIECES(buildit)[i];
        BuildItAnimData *data = piece->data;
        if (buildit->p18 != NULL) {
          finish_position = *(nuvec_s *)&data->end_mtx.m30;
        } else {
          finish_position = *NuSpecialGetPos(&piece->special);
        }
        amount = NuSinApprox((i32)(progress * 32768.0)) * (f64)0.2f;
        if (buildit->flags76 & 1) {
          displacement.x = displacement.y = 0.0f;
          displacement.z = amount;
          NuVecRotateY(&displacement, &displacement,
                       (i32)((u32)(u16)buildit->s58 << 16) / 360);
        } else {
          displacement.x = displacement.z = 0.0f;
          displacement.y = amount;
        }
        NuVecAdd(&finish_position, &finish_position, &displacement);
        if (buildit->p18 != NULL) {
          *(nuvec_s *)&data->draw_mtx.m30 = finish_position;
        } else {
          NuSpecialSetDrawPos((SetPosSpecial *)&piece->special,
                              &finish_position.x);
        }
      }
    } else if (buildit->build_state == 0) {
      f32 buzz_time = 0.0f;
      i32 buzz_frames = 0;
      f32 previous_timer;
      f32 timer;
      if (buildit->flags76 & 0x40) {
        if (GizBuildit_AutoBuildPosFn != NULL) {
          u16 facing;
          if (GizBuildit_AutoBuildPosFn(world, &buildit->start_position,
                                        &centre, &facing) != 0) {
            i32 i;
            for (i = buildit->anim_object_count - 1;
                 i >= buildit->built_object_count; --i) {
              if (buildit->p18 != NULL) {
                BuildItAnimData *data = BUILDIT_PIECES(buildit)[i]->data;
                *(nuvec_s *)&data->draw_mtx.m30 = buildit->start_position;
              } else if (i == buildit->built_object_count) {
                if (i != shown_piece) {
                  NuSpecialSetVisibility(&BUILDIT_PIECES(buildit)[i]->special,
                                         1);
                  shown_piece = i;
                }
              } else {
                NuSpecialSetVisibility(&BUILDIT_PIECES(buildit)[i]->special, 0);
              }
            }
            buildit->b72 = 1;
          }
        }
        previous_timer = buildit->step_timer;
        timer = buildit->step_timer - FRAMETIME;
        buildit->step_timer = timer;
        if (timer <= 0.0f) {
          BuildItAnimPiece *piece =
              BUILDIT_PIECES(buildit)[buildit->built_object_count];
          if (buildit->p18 != NULL) {
            BuildItAnimData *data = piece->data;
            data->draw_mtx = data->end_mtx;
            GameAudio_PlaySfx(0x4e, (nuvec_s *)&data->draw_mtx.m30, 0, 0);
          } else {
            NuSpecialSetVisibility(&piece->special, 1);
            if (piece->instance_animation != NULL) {
              piece->instance_animation->flags &= ~1;
              piece->instance_animation->ltime = piece->end_frame;
              EvalAnim2(&piece->special, piece->instance_animation->ltime);
            }
            GameAudio_PlaySfx(0x4e, NuSpecialGetDrawPos(&piece->special), 0, 0);
            NuSpecialSetDrawPos((SetPosSpecial *)&piece->special,
                                &NuSpecialGetPos(&piece->special)->x);
          }
          ++buildit->built_object_count;
          if (buildit->built_object_count == buildit->anim_object_count) {
            i32 i;
            buildit->step_timer = 0.0f;
            buildit->b72 = 0;
            buildit->build_state = 1;
            for (i = 0; i < buildit->anim_object_count; ++i) {
              BuildItAnimData *data = BUILDIT_PIECES(buildit)[i]->data;
              AddGameDebris(
                  world->p138,
                  g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)],
                  (nuvec_s *)&data->end_mtx.m30);
            }
          } else if (g_unk00abe20c != NULL) {
            g_unk00abe20c(buildit);
          }
        } else {
          BuildItAnimPiece *piece =
              BUILDIT_PIECES(buildit)[buildit->built_object_count];
          if (previous_timer == buildit->step_duration) {
            AddGameDebris(world->p138,
                          g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)],
                          NuSpecialGetDrawPos(&piece->special));
          }
          FUN_005caf90(buildit, (BuildItPiece *)piece);
        }
      } else if (buildit->b72 != 0) {
        GameObject_s *builder = BuildItFindActiveBuilder(buildit);
        previous_timer = buildit->step_timer;
        timer = buildit->step_timer - FRAMETIME;
        buildit->step_timer = timer;
        if (timer <= 0.0f) {
          BuildItAnimPiece *piece =
              BUILDIT_PIECES(buildit)[buildit->built_object_count];
          if (buildit->p18 != NULL) {
            BuildItAnimData *data = piece->data;
            data->draw_mtx = data->end_mtx;
            GameAudio_PlaySfx(0x4e, (nuvec_s *)&data->draw_mtx.m30, 0, 0);
          } else {
            NuSpecialSetVisibility(&piece->special, 1);
            piece->instance_animation->flags &= ~1;
            piece->instance_animation->ltime = piece->end_frame;
            EvalAnim2(&piece->special, piece->instance_animation->ltime);
            GameAudio_PlaySfx(0x4e, NuSpecialGetDrawPos(&piece->special), 0, 0);
          }
          ++buildit->built_object_count;
          if (buildit->built_object_count == buildit->anim_object_count) {
            i32 i;
            buildit->step_timer = 0.0f;
            buildit->build_state = 1;
            for (i = 0; i < buildit->anim_object_count; ++i) {
              BuildItAnimData *data = BUILDIT_PIECES(buildit)[i]->data;
              AddGameDebris(
                  world->p138,
                  g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)],
                  (nuvec_s *)&data->end_mtx.m30);
            }
            buzz_time = 0.1f;
          } else {
            GizBuildIt_SetStepTime(buildit, builder);
            buzz_frames = 1;
          }
          if (builder != NULL) {
            if (buzz_time > 0.0f) {
              NewBuzz(*(void **)builder->p112c, buzz_time, 0);
            } else if (buzz_frames != 0) {
              NewBuzzFrames(*(void **)builder->p112c, buzz_frames, 0);
            }
            if (buildit->build_state == 0 &&
                ((*(u32 *)((u8 *)builder->p112c + 4) & g_unk0095f730) ||
                 (*(u32 *)((u8 *)builder + 0x1f8) & 0x40000))) {
              builder->flags130c =
                  ((~builder->flags130c ^ builder->flags130c) & 0x8000) ^
                  builder->flags130c;
              if (builder->b9da < 10) {
                ++builder->b9da;
              }
            } else {
              ReleaseBuildIt(builder, buildit->build_state);
              if ((BUILDIT_OF(builder)->flags76 & 0x80) &&
                  (builder->p1144 == NULL ||
                   !(*((u8 *)builder->p1144 + 0x14) & 1))) {
                BUILDIT_OF(builder)->b72 = 0;
                --BUILDIT_OF(builder)->built_object_count;
                Unk_ObjAction00402685(NULL, builder, 1, 0, 0, 1);
              }
            }
          }
        } else {
          BuildItAnimPiece *piece =
              BUILDIT_PIECES(buildit)[buildit->built_object_count];
          if (previous_timer == buildit->step_duration) {
            AddGameDebris(world->p138,
                          g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)],
                          NuSpecialGetDrawPos(&piece->special));
          }
          if (buildit->p18 == NULL) {
            NuSpecialSetVisibility(&piece->special, 0);
          }
        }
      } else {
        GizBuildIt_SetStepTime(buildit, NULL);
        if (buildit->p18 == NULL) {
          NuSpecialSetVisibility(
              &BUILDIT_PIECES(buildit)[buildit->built_object_count]->special,
              1);
        }
      }
    }
    if (buildit->build_state != 0 || (buildit->flags76 & 0x40)) {
      continue;
    }
    {
      amount = (f64)0.1f -
               (buildit->anim_object_count - buildit->built_object_count) *
                   (f64)0.002f;
      i32 i;
      if (amount < 0.01f) {
        amount = 0.01f;
      }
      if (!buildit->b2) {
        amount = (f64)amount * (f64)0.1f;
      }
      for (i = 0; i < buildit->anim_object_count; ++i) {
        BuildItAnimPiece *piece;
        BuildItAnimData *data;
        if (buildit->p18 != NULL && i < buildit->built_object_count) {
          continue;
        }
        piece = BUILDIT_PIECES(buildit)[i];
        data = piece->data;
        if (buildit->p18 != NULL) {
          matrix = data->start_mtx;
        } else {
          matrix = *NuSpecialGetMtx(&piece->special);
        }
        if (data->wobble_time > 0.0f) {
          f32 wobble_time = data->wobble_time - FRAMETIME;
          data->wobble_time = wobble_time;
          if (wobble_time <= 0.0f && BuilditHopSfxWait <= 0.0f &&
              (buildit->b2 || qrand() < 0x8000)) {
            GameAudio_PlaySfx(0x4f, &buildit->start_position, 0, 0);
            BuilditHopSfxWait =
                (f64)qrand() * 1.5259021893143654e-05 * (f64)0.2f + (f64)0.1f;
          }
        } else if (i >= buildit->built_object_count &&
                   ((buildit->p18 != NULL && data->was_drawn != 0) ||
                    (buildit->p18 == NULL &&
                     NuSpecialGetOnScreenFn(&piece->special) != 0))) {
          if (qrand() * 1.5259021893143654e-05 < amount) {
            data->wobble_time = 0.2f;
            data->wobble_axis = (u8)(qrand() / 0x2aab);
          }
        }
        if (data->wobble_time > 0.0f) {
          progress = (f64)data->wobble_time / (f64)0.2f;
          i32 angle =
              (i32)(NuSinApprox((i32)((1.0f - progress) * 65536.0)) * 3640.0);
          if (data->wobble_axis & 1) {
            angle = -angle;
          }
          if (data->wobble_axis == 0 || data->wobble_axis == 1) {
            NuMtxGetXAxis(&matrix, &axis);
            NuMtxPreRotateX(&matrix, (i32)(angle * FUN_005cac20(&axis)));
          } else if (data->wobble_axis == 2 || data->wobble_axis == 3) {
            NuMtxGetYAxis(&matrix, &axis);
            NuMtxPreRotateY(&matrix, (i32)(angle * FUN_005cac20(&axis)));
          } else {
            NuMtxGetZAxis(&matrix, &axis);
            NuMtxPreRotateZ(&matrix, (i32)(angle * FUN_005cac20(&axis)));
          }
          matrix.m31 += NuSinApprox((i32)(progress * 32768.0)) *
                        GIZBUILDITWOBBLEJUMPHEIGHT * buildit->f4c;
        }
        if (buildit->p18 != NULL) {
          data->draw_mtx = matrix;
        } else {
          NuSpecialSetDrawMtx(&piece->special, &matrix);
          NuSpecialUpdate(&piece->special);
        }
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00960a3c
i32 buildit_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x005ce220
ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00960ae4
  static char *name = "GizBuildit";
  // GLOBAL: LEGOBATMAN 0x00abe220
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZBUILDITPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizBuildIts_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizBuildIts_AddGizmos;
  addtype.fns.early_update_fn = GizBuildIts_EarlyUpdate;
  addtype.fns.late_update_fn = GizBuildIts_LateUpdate;
  addtype.fns.draw_fn = GizBuildIts_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoBuildit_GetGizmoName;
  addtype.fns.get_output_fn = GizmoBuildit_GetOutput;
  addtype.fns.get_output_name_fn = GizmoBuildit_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoBuildit_GetNumOutputs;
  addtype.fns.activate_fn = GizmoBuildit_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = GizmoBuildit_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoBuildit_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = GizBuildIts_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizBuildIts_ClearProgress;
  addtype.fns.store_progress_fn = GizBuildIts_StoreProgress;
  addtype.fns.reset_fn = GizBuildIts_Reset;
  addtype.fns.reserve_buffer_space_fn = GizBuildIts_ReserveBufferSpace;
  addtype.fns.load_fn = GizBuildIts_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizBuildIts_PostLoad;
  addtype.fns.add_level_sfx_fn = NULL;
  buildit_gizmotype_id = type_id;
  return &addtype;
}

struct BuildItMoveBoltSys {
  char pad0[0xc];
  void (*stop_targeting)(GameObject_s *player, nuvec_s *position,
                         i32 flag); // 0x0c
};
// GLOBAL: LEGOBATMAN 0x00962094
extern BuildItMoveBoltSys *BoltSys;
// GLOBAL: LEGOBATMAN 0x00961944
extern i16 g_unk00961944; // build animation
// GLOBAL: LEGOBATMAN 0x00abe210
extern i32 (*GizBuildIt_CanStartBuildingFn)(GIZBUILDIT *buildit,
                                            GameObject_s *player);
i32 Unk_objInNetWaitContext004019ba(void *obj, i32 context);
i32 Unk_ObjLandReady005cfd10(void *obj);
i32 Unk_0062bf50(void *obj, i32 kind);
GIZBUILDIT *FUN_005cac90(WORLDINFO_s *world, GameObject_s *player, i32 a);
void Unk_0062c880(void *obj, void *buildit, i32 kind);
GIZBUILDIT *Unk_0062c240(void *obj);

struct ANIMPACKET_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

#define BI_OFS(T, p, o) (*(T *)((u8 *)(p) + (o)))

// FUNCTION: LEGOBATMAN 0x005ce350
void BuildIt_MoveCode(GameObject_s *player) {
  GIZBUILDIT *buildit;
  GIZBUILDIT *target;
  f32 timer;
  if (g_unk009604c8 == -1) {
    return;
  }
  if (player->p54->model_flags & 0x2010) {
    return;
  }
  if (player->b9db == g_unk009604c8) {
    if (BoltSys->stop_targeting != NULL) {
      BoltSys->stop_targeting(player, &player->v80, 1);
    }
    if (player->techno == NULL) {
      return;
    }
    FUN_005caf40((Unk5caf40Obj *)player->techno, player);
    if (((void **)player->p50->p0c)[player->s9d0] != NULL &&
        AnimPlaying((ANIMPACKET_s *)((u8 *)player + 8), player->s9d0, 1, 0) ==
            NULL) {
      return;
    }
    buildit = (GIZBUILDIT *)player->techno;
    if (buildit->build_state == 0 &&
        (BI_OFS(u32, player->p112c, 4) & g_unk0095f730) &&
        (f64)player->f98c < (f64)0.2f) {
      if (buildit->flags76 & 0x80) {
        if (player->p1144 == NULL || !(BI_OFS(u8, player->p1144, 0x14) & 1)) {
          player->b9db = -1;
          buildit->b72 = 0;
          Unk_ObjAction00402685(NULL, player, 1, 0, 0, 1);
        }
      }
      player->f98c = 0.2f;
    } else {
      timer = (f64)player->f98c - FRAMETIME;
      player->f98c = timer;
      if (timer <= 0.0f) {
        player->b9db = -1;
      }
    }
    if (player->b9db != -1) {
      ((GIZBUILDIT *)player->techno)->b72 = 1;
      BI_OFS(u16, player->techno, 0x7e) |= 4;
    }
    return;
  }
  if (g_unk00961944 == -1 ||
      ((void **)player->p50->p0c)[g_unk00961944] == NULL) {
    return;
  }
  if (AnimPlaying((ANIMPACKET_s *)((u8 *)player + 8), g_unk00961944, 1, 1) !=
      NULL) {
    return;
  }
  if (player->b24d == 0) {
    return;
  }
  if (Unk_ObjLandReady005cfd10(player) == 0 &&
      Unk_objInNetWaitContext004019ba(player, g_unk009604c8) == 0) {
    return;
  }
  if (Unk_0062bf50(player, 0x1c)) {
    target = FUN_005cac90(WORLD, player, 1);
    if (target != NULL && !(target->flags76 & 0x40)) {
      Unk_0062c880(player, target, 0x1c);
    }
  }
  buildit = NULL;
  if (BI_OFS(void *, player, 0xb64) != NULL &&
      BI_OFS(u8, player, 0xb82) == 0x1c) {
    buildit = Unk_0062c240(player);
  }
  if (Unk_objInNetWaitContext004019ba(player, g_unk009604c8) != 0) {
    timer = (f64)player->f98c - FRAMETIME;
    player->f98c = timer;
    if (timer <= 0.0f) {
      player->b9db = -1;
      BI_OFS(void *, player, 0x9c4) = NULL;
    }
  }
  if (buildit == NULL || buildit->anim_object_count == 0 ||
      !(player->b1fc & 0x80)) {
    return;
  }
  if (player->b24d != 0 && (buildit->flags76 & 4)) {
    GizBuildItPushAwayFromStart(player, buildit);
  }
  FUN_005caf40((Unk5caf40Obj *)buildit, player);
  BI_OFS(u16, buildit, 0x7e) |= 4;
  if ((BI_OFS(u32, player->p112c, 8) & g_unk0095f730) ||
      (Unk_objInNetWaitContext004019ba(player, g_unk009604c8) != 0 &&
       (BI_OFS(u32, player->p112c, 4) & g_unk0095f730))) {
    if (GizBuildIt_CanStartBuildingFn != NULL &&
        GizBuildIt_CanStartBuildingFn(buildit, player) == 0) {
      return;
    }
    player->b9db = (i8)g_unk009604c8;
    player->s9d0 = g_unk00961944;
    player->f98c = 0.4f;
    player->flags130c &= ~0x8000;
    player->techno = (TECHNO_s *)buildit;
    player->b9da = 0;
    GizBuildIt_SetStepTime(buildit, player);
    GameCam_Blend(g_unk0095f624, 0.5f, 0.0f, 1);
    Hint_SetComplete(g_unk00960da4);
  }
  if ((player->b1fc & 0x80) && player->b24d != 0) {
    GizBuildItPushAwayFromEnd(player);
  }
}
