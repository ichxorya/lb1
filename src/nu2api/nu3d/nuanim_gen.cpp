// nu2api/nu3d/nuanim_gen.cpp: __FILE__ anchor at 0x0072c750
// (NuAnimDataChunkDestroy).

#include "../nucore/nuthread.h"
#include "../numath/nutrig.h"
#include <xmmintrin.h>

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../numath/numath_types.h"
#include "nu3d_types.h"
#include <stdio.h>
#include <string.h>

typedef struct nuanimcurveset_s NUANIMCURVESET;

typedef struct nuanimdatachunk_s {
  int curve_set_count;         // 0x00
  int unk04;                   // 0x04
  NUANIMCURVESET **curve_sets; // 0x08
  void *curve_data;            // 0x0c
  void *shared_data;           // 0x10
} NUANIMDATACHUNK;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

typedef struct nuanimcurve_s {
  void *unk00; // 0x00
  void *data;  // 0x04
} NUANIMCURVE;

struct nuanimcurveset_s {
  void *unk00;          // 0x00
  void *curve_flags;    // 0x04
  NUANIMCURVE **curves; // 0x08
  signed char count;    // 0x0c
  unsigned char pad0d[3];
};

int NuFileRead(int file, void *dst, int size);

// FUNCTION: LEGOBATMAN 0x0070b190
int NuAnimDataFindVersion(char *path) {
  unsigned int header[3] = {0};
  int file = NuFileOpen(path, 0);
  if (file != 0) {
    NuFileRead(file, header, sizeof(header));
    NuFileClose(file);
    return (int)header[0];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0070b1f0
NUANIMDATACHUNK *NuAnimDataChunkCreate(int curve_set_count) {
  NUANIMDATACHUNK *chunk =
      (NUANIMDATACHUNK *)NuMemAllocFn(sizeof(NUANIMDATACHUNK), __FILE__, 0x51d);
  memset(chunk, 0, sizeof(NUANIMDATACHUNK));
  chunk->curve_set_count = curve_set_count;
  chunk->curve_sets = (NUANIMCURVESET **)NuMemAllocFn(
      curve_set_count * sizeof(void *), __FILE__, 0x521);
  memset(chunk->curve_sets, 0, curve_set_count * sizeof(void *));
  return chunk;
}

typedef struct nuanimdata_s {
  unsigned int pad00[2];
  int chunk_count;                // 0x08
  NUANIMDATACHUNK **chunks;       // 0x0c
  NUANIMDATACHUNK *chunk_data[1]; // 0x10
} NUANIMDATA;

// FUNCTION: LEGOBATMAN 0x0070b250
NUANIMDATA *NuAnimDataCreate(int chunk_count) {
  unsigned int size = chunk_count * sizeof(void *) + 0x10;
  NUANIMDATA *animation = (NUANIMDATA *)NuMemAllocFn(size, __FILE__, 0x530);
  memset(animation, 0, size);
  animation->chunks = animation->chunk_data;
  animation->chunk_count = chunk_count;
  return animation;
}

// FUNCTION: LEGOBATMAN 0x0070b290
NUANIMCURVESET *NuAnimCurveSetCreate(int curve_count) {
  NUANIMCURVESET *set = 0;
  if (curve_count != 0) {
    set =
        (NUANIMCURVESET *)NuMemAllocFn(sizeof(NUANIMCURVESET), __FILE__, 0x561);
    memset(set, 0, sizeof(NUANIMCURVESET));
    set->count = (signed char)curve_count;
    set->curves = (NUANIMCURVE **)NuMemAllocFn(curve_count * sizeof(void *),
                                               __FILE__, 0x568);
    memset(set->curves, 0, curve_count * sizeof(void *));
    set->curve_flags =
        NuMemAllocFn(curve_count * sizeof(void *), __FILE__, 0x56d);
    memset(set->curve_flags, 0, curve_count * sizeof(void *));
  }
  return set;
}

// FUNCTION: LEGOBATMAN 0x0070b310
void NuAnimCurveDestroy(NUANIMCURVE *curve) {
  if (curve->data != 0)
    NuMemFreeFn(curve->data, __FILE__, 0x577);
  NuMemFreeFn(curve, __FILE__, 0x578);
}

// FUNCTION: LEGOBATMAN 0x0070b350
void NuAnimCurveSetDestroy(NUANIMCURVESET *set, int destroy_curves) {
  if (set == 0)
    return;
  if (set->curves != 0) {
    if (destroy_curves != 0) {
      for (int i = 0; i < set->count; i++) {
        if (set->curves[i] != 0)
          NuAnimCurveDestroy(set->curves[i]);
      }
    }
    NuMemFreeFn(set->curves, __FILE__, 0x58d);
  }
  if (set->curve_flags != 0)
    NuMemFreeFn(set->curve_flags, __FILE__, 0x591);
  NuMemFreeFn(set, __FILE__, 0x593);
}

// GLOBAL: LEGOBATMAN 0x029f3efc
void *JointProcAnimFn;

// FUNCTION: LEGOBATMAN 0x0070b400
i32 Unk_0070b400(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0070b410
void SetProceduralAnimationFn(void *function) { JointProcAnimFn = function; }

typedef struct nuanimbuff_s {
  int joint_count;  // 0x00
  short max_joints; // 0x04
  short pad06;
  void *joints;               // 0x08
  unsigned char *joint_flags; // 0x0c
} NUANIMBUFF;

// GLOBAL: LEGOBATMAN 0x029f3ef8
extern NUANIMBUFF *globalbuffer;

extern "C" void *NuScratchAlloc32(int size);
extern "C" void NuScratchRelease(void);

#include "../numath/nuvec4.h"

#include "../../gameapi/gameobject_unk.h"

#include "../nucore/common.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
  NUVEC4 translation;       // 0x00
  NUVEC4 rotation;          // 0x10
  NUVEC4 scale;             // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

// GLOBAL: LEGOBATMAN 0x029f3ee8
extern i32 MaxAnimJoints;

#include "nuhgobj_unk.h"

struct AnimBuffAngles {
  i32 x;
  i32 y;
  i32 z;
};

#define LIMIT_JOINT_ANGLE(angle, maximum, minimum)                             \
  do {                                                                         \
    (angle) = (i32)((u32)(angle) & 0xffff);                                    \
    if ((angle) >= 0x8000)                                                     \
      (angle) -= 0x10000;                                                      \
    if ((angle) > (maximum))                                                   \
      (angle) = (maximum);                                                     \
    else if ((angle) < (minimum))                                              \
      (angle) = (minimum);                                                     \
  } while (0)

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070b420
void NuAnimBuffProceduralAnimation(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object,
                                   i32 override_count,
                                   NUHGOBJ_JOINT_OVERRIDE *overrides) {
  i32 i;
  ANI3_BUFFER *target = buffer != NULL ? buffer : (ANI3_BUFFER *)globalbuffer;
  for (i = 0; i < override_count; ++i) {
    NUHGOBJ_JOINT_OVERRIDE *item = &overrides[i];
    ANI3_JOINT *joint;
    i32 index;
    u8 flags;
    AnimBuffAngles angles;
    if (item->joint_index >= object->joint_override_map_count) {
      continue;
    }
    index = object->joint_override_map[item->joint_index];
    if (index == 0xff) {
      continue;
    }
    joint = &target->joints[index];
    flags = item->flags;
    if ((flags & 1) != 0) {
      joint->rotation.x = item->rotation.x + joint->rotation.x;
      joint->rotation.y = item->rotation.y + joint->rotation.y;
      joint->rotation.z = item->rotation.z + joint->rotation.z;
      angles.x = (i32)(joint->rotation.x * 10430.3779296875);
      angles.y = (i32)(joint->rotation.y * 10430.3779296875);
      angles.z = (i32)(joint->rotation.z * 10430.3779296875);
      if ((flags & 8) != 0) {
        LIMIT_JOINT_ANGLE(angles.x, item->rotation_max[0],
                          item->rotation_min[0]);
      }
      if ((flags & 0x10) != 0) {
        LIMIT_JOINT_ANGLE(angles.y, item->rotation_max[1],
                          item->rotation_min[1]);
      }
      if ((flags & 0x20) != 0) {
        LIMIT_JOINT_ANGLE(angles.z, item->rotation_max[2],
                          item->rotation_min[2]);
      }
      joint->rotation.x = (f32)(angles.x * 9.58738019107841e-05);
      joint->rotation.y = (f32)(angles.y * 9.58738019107841e-05);
      joint->rotation.z = (f32)(angles.z * 9.58738019107841e-05);
    }
    if ((flags & 4) != 0) {
      joint->scale.x = item->scale.x + joint->scale.x;
      joint->scale.y = item->scale.y + joint->scale.y;
      joint->scale.z = item->scale.z + joint->scale.z;
    }
    if ((flags & 2) != 0) {
      joint->translation.x = item->translation.x + joint->translation.x;
      joint->translation.y = item->translation.y + joint->translation.y;
      joint->translation.z = item->translation.z + joint->translation.z;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070b610
ANI3_BUFFER *NuAnimBuffCreate(i32 max_joints, VARIPTR *buffer, VARIPTR) {
  ANI3_BUFFER *anim_buffer = (ANI3_BUFFER *)((buffer->addr + 15) & ~15u);
  buffer->addr = ((buffer->addr + 15) & ~15u) + sizeof(ANI3_BUFFER);
  anim_buffer->joints = (ANI3_JOINT *)((buffer->addr + 15) & ~15u);
  buffer->addr = ((buffer->addr + 15) & ~15u) + max_joints * 48;
  anim_buffer->joint_flags = buffer->u8_ptr;
  buffer->addr += max_joints;
  anim_buffer->max_joints = max_joints;
  anim_buffer->joint_count = 0;
  return anim_buffer;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070b660
void NuAnimBuffInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
  MaxAnimJoints = max_joints;
  globalbuffer = (NUANIMBUFF *)NuAnimBuffCreate(max_joints, buffer, end);
}

// FUNCTION: LEGOBATMAN 0x0070b6c0
void NuAnimBuffCreateScratch(NUANIMBUFF *buffer) {
  if (buffer == 0)
    return;
  buffer->max_joints = globalbuffer->max_joints;
  buffer->joint_count = 0;
  buffer->joints = NuScratchAlloc32((buffer->max_joints * 3 + 3) * 0x10);
  buffer->joints = (void *)(((unsigned int)buffer->joints + 0xf) & ~0xf);
  buffer->joint_flags = (unsigned char *)NuScratchAlloc32(buffer->max_joints);
}

// FUNCTION: LEGOBATMAN 0x0070b710
void NuAnimBuffDestroyScratch(NUANIMBUFF *buffer) {
  if (buffer == 0)
    return;
  NuScratchRelease();
  NuScratchRelease();
  buffer->max_joints = 0;
  buffer->joints = 0;
  buffer->joint_flags = 0;
}

// GLOBAL: LEGOBATMAN 0x029f3e02
extern unsigned char ForceEulerToQuat;

// GLOBAL: LEGOBATMAN 0x029f3f00
extern int NumQuatPushes;

// GLOBAL: LEGOBATMAN 0x029ee7a0
extern unsigned char QuatPushes[4];

// FUNCTION: LEGOBATMAN 0x0070b740
void FUN_0070b740(u32 *a, u32 param) {
  u32 ver = *a;
  if ((ver & 0xffffff00) != 0x414e4900 || (ver & 1) != 0)
    return;
  i32 idx = 0;
  u32 *list;
  i32 count;
  if (ver >= 0x414e4938) {
    u32 *t = (u32 *)a[0xf];
    count = 1;
    if (a[0xf] != 0) {
      t = (u32 *)((u32)t + param);
      a[0xf] = (u32)t;
      t[1] += param;
      t = (u32 *)a[0xf];
      count = *(i16 *)t;
      list = (u32 *)t[1];
      for (i32 i = 0; i < count; i++)
        list[i] += param;
    }
  }
  for (;;) {
    if (*((u8 *)a + 0x12) == 0) {
      *((u8 *)a + 0x12) = 1;
      if (a[10] != 0)
        a[10] += param;
      if (a[9] != 0)
        a[9] += param;
      if (a[12] != 0)
        a[12] += param;
      if (a[11] != 0)
        a[11] += param;
      if (a[13] != 0)
        a[13] += param;
      if (a[14] != 0)
        a[14] += param;
    }
    ver = *a;
    if (ver < 0x414e4936)
      return;
    if (ver < 0x414e4938) {
      u32 off = a[0xf];
      if (off == 0)
        return;
      param += off;
      a = (u32 *)((u32)a + off);
    } else {
      idx++;
      if (idx == count)
        return;
      param = list[idx];
      a = (u32 *)param;
    }
  }
}

typedef void (*Unk0072d000JointFn)(NUMTX *matrix, void *data, void *extra);
// GLOBAL: LEGOBATMAN 0x029f3eec
extern Unk0072d000JointFn g_unk029f3eec;
// GLOBAL: LEGOBATMAN 0x029f3ef0
extern void **g_unk029f3ef0;
// GLOBAL: LEGOBATMAN 0x029f3ef4
extern i32 *g_unk029f3ef4;

// FUNCTION: LEGOBATMAN 0x0070b840
void NuAnimBuffEvaluateCallback(Unk0072d000JointFn callback, void **data,
                                i32 *joints) {
  g_unk029f3eec = callback;
  g_unk029f3ef0 = data;
  g_unk029f3ef4 = joints;
}

// FUNCTION: LEGOBATMAN 0x0070b860
unsigned char NuAnimSetUseQuatsFlag(unsigned char enabled) {
  unsigned char previous = ForceEulerToQuat;
  ForceEulerToQuat = enabled;
  return previous;
}

// FUNCTION: LEGOBATMAN 0x0070b870
unsigned char NuAnimGetUseQuatsFlag(void) { return ForceEulerToQuat; }

// FUNCTION: LEGOBATMAN 0x0070b880
unsigned char NuAnimPushSetUseQuatsFlag(unsigned char enabled) {
  unsigned char previous = ForceEulerToQuat;
  if (NumQuatPushes < 4) {
    QuatPushes[NumQuatPushes++] = ForceEulerToQuat;
    ForceEulerToQuat = enabled;
    return previous;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070b8b0
unsigned char NuAnimPopUseQuatsFlag(void) {
  if (NumQuatPushes != 0) {
    ForceEulerToQuat = QuatPushes[--NumQuatPushes];
    return ForceEulerToQuat;
  }
  return 0;
}

typedef struct ani3_animheader_s {
  unsigned int magic;         // 0x00
  unsigned short node_count;  // 0x04
  unsigned short key_count;   // 0x06
  unsigned short key_stride;  // 0x08
  unsigned short frame_count; // 0x0a
  unsigned short curve_count; // 0x0c
  unsigned short first_frame; // 0x0e
} ANI3_ANIMHEADER;

struct AnimLODTable {
  i16 count;
  i16 pad2;
  void **lods;
};

// FUNCTION: LEGOBATMAN 0x0070b8d0
void *_NuAnimGetAnimLOD(void *animation, i32 lod) {
  if (lod > 0 && animation != NULL) {
    u32 magic = *(u32 *)animation;
    if (magic >= 0x414e4936) {
      if (magic >= 0x414e4938) {
        AnimLODTable *table = *(AnimLODTable **)((char *)animation + 0x3c);
        if (table != NULL && lod < table->count) {
          return table->lods[lod];
        }
      } else {
        do {
          i32 offset = *(i32 *)((char *)animation + 0x3c);
          if (offset == 0) {
            return NULL;
          }
          animation = (char *)animation + offset;
        } while (--lod != 0);
      }
    }
  }
  return animation;
}

// FUNCTION: LEGOBATMAN 0x0070b930
int NuAnimNumNodes(void *animation) {
  ANI3_ANIMHEADER *header = (ANI3_ANIMHEADER *)animation;
  if ((header->magic & 0xffffff00) == 0x414e4900)
    return header->node_count;
  return *(short *)((unsigned char *)animation + 4);
}

// FUNCTION: LEGOBATMAN 0x0070b950
extern "C" float NuAnimEndFrame(void *animation_data) {
  ANI3_ANIMHEADER *animation = (ANI3_ANIMHEADER *)animation_data;
  if ((animation->magic & 0xffffff00) == 0x414e4900)
    return (float)animation->first_frame + (float)animation->frame_count;
  return *(float *)animation_data;
}

#include "nuspecial.h"

#include "../numath/nuvec.h"

#include "../numath/numtx.h"

#include "../nucore/common.h"

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// FUNCTION: LEGOBATMAN 0x0070b990
extern "C" float NuAnimEndFrame_0070b990(void *animation_data) {
  ANI3_ANIMHEADER *animation = (ANI3_ANIMHEADER *)animation_data;
  if ((animation->magic & 0xffffff00) == 0x414e4900) {
    unsigned short override_end = *(unsigned short *)((char *)animation + 0x16);
    if (override_end != 0)
      return (float)override_end;
    return (float)(animation->first_frame + animation->frame_count);
  }
  return *(float *)animation_data;
}

struct GScnEndFrameEntry {
  u16 pad0;
  u16 end_frame;
  char pad4[8];
};
struct GScnEndFrameView {
  char pad0[0x54];
  void **instance_animation_data;
  char pad58[0x1e0 - 0x58];
  GScnEndFrameEntry *end_frame_lookup;
};
struct InstAnimEndFrameView {
  char pad0[0x50];
  u32 flags;
  char pad54[8];
  u16 animation_index;
};

// FUNCTION: LEGOBATMAN 0x0070b9d0
f32 NuGScnInstanceAnimEndFrame(GScnEndFrameView *scene,
                               InstAnimEndFrameView *animation_instance) {
  void *animation_data;
  if (animation_instance == NULL) {
    return 0.0f;
  }
  animation_data =
      scene->instance_animation_data[animation_instance->animation_index];
  if (animation_data != NULL) {
    return NuAnimEndFrame_0070b990(animation_data);
  }
  if ((animation_instance->flags >> 22) == 0 ||
      scene->end_frame_lookup == NULL) {
    return 0.0f;
  }
  return scene->end_frame_lookup[(animation_instance->flags >> 22) - 1]
      .end_frame;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070ba20
i32 findrange(NUHGOBJ_EVAL *object, i32 first_joint) {
  i32 joint_count = object->joint_count;
  NUHGOBJ_EVAL_JOINT *joints = object->joints;
  i32 parent_index = joints[first_joint].parent_index;
  i32 end_joint;
  for (end_joint = first_joint + 1; end_joint < joint_count; ++end_joint) {
    if (joints[end_joint].parent_index == parent_index) {
      return end_joint - 1;
    }
  }
  return end_joint - 1;
}

#include "../../gameapi/gameobject_unk.h"

#define NUANIM_1648_LAST_KEY(keys)                                             \
  ((u16)(((keys)[2] & 0xf000) >> 8 | ((keys)[3] & 0xf000) >> 4 |               \
         (keys)[1] >> 12))

#define NUANIM_1648_VALUE(scale_min, start, end, fraction)                     \
  (((f32)((i32)(end) - (i32)(start)) * (fraction) / 4095.0 + (start)) *        \
       (scale_min)->scale +                                                    \
   (scale_min)->minimum)

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070ba70
void CalcValue1648Get2Values(char *data, i32 quarter, i32 stride,
                             ANI3_SCALEMIN *scale_min, f32 *first,
                             f32 *second) {
  u16 *keys = (u16 *)data;
  u16 *next = (u16 *)(data + stride);
  f32 fraction;

  switch (quarter) {
  case 0:
    fraction = keys[1] & 0xfff;
    *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    fraction = keys[2] & 0xfff;
    *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    break;
  case 1:
    fraction = keys[2] & 0xfff;
    *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    fraction = keys[3] & 0xfff;
    *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    break;
  case 2:
    fraction = keys[3] & 0xfff;
    *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    fraction = NUANIM_1648_LAST_KEY(keys);
    *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    break;
  case 3:
    fraction = NUANIM_1648_LAST_KEY(keys);
    *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    fraction = next[1] & 0xfff;
    *second = NUANIM_1648_VALUE(scale_min, next[0],
                                next[(u32)stride / sizeof(u16)], fraction);
    break;
  }
}

#define ANI3_NODE_SCALE_COMPENSATE                                             \
  0x10 /* the parent's scale is divided out                                    \
        */

#define ANI3_NODE_SCALE 0x8

#define ANI3_NODE_BIND_ROTATION                                                \
  0x20 /* the rotation is applied on top of the joint's bind matrix */

#define PC_LEGACY_LIMIT_ANGLE(destination, maximum, minimum)                   \
  do {                                                                         \
    (destination) = (i32)((u32)(destination) & 0xffff);                        \
    if ((destination) >= 0x8000)                                               \
      (destination) -= 0x10000;                                                \
    if ((destination) > (maximum))                                             \
      (destination) = (maximum);                                               \
    else if ((destination) < (minimum))                                        \
      (destination) = (minimum);                                               \
  } while (0)

#define PC_NUANG_PER_RADIAN 10430.3779296875

#define ANI3_NODE_ROTATION 0x1

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef union DWA_CURVE_CELL { // size 0x4
  f32 constant;
  void *encoded;
} DWA_CURVE_CELL;

static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);

void NuMtxTranslate(numtx_s *m, nuvec_s *v);

void NuMtxScaleVU0(NUMTX *, NUVEC *);

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);

static void Nu3dIncludesVecZero(NUVEC *v) { v->x = v->y = v->z = 0.0f; }

void NuMtxMulRVU0(NUMTX *, NUMTX *, NUMTX *);

void NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);

f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);

void NuMtxSetIdentity(numtx_s *m);

struct GlobalBufView {
  char pad0[8];
  f32 *animation_values;
};
typedef struct ani3_playheader_s { // size 0x3c
  i32 magic;                       // 0x00
  u16 node_count;                  // 0x04
  u16 key_count;                   // 0x06
  u16 key_stride;                  // 0x08
  u16 frame_count;                 // 0x0a
  u16 curve_count;                 // 0x0c
  u16 first_frame;                 // 0x0e
  u8 end_frame;                    // 0x10
  u8 constant_index;               // 0x11
  u8 fixed_up;                     // 0x12
  u8 format_flags;                 // 0x13
  u16 next_block;                  // 0x14
  u16 declared_end_frame;          // 0x16
  u32 pad18;                       // 0x18
  f32 minimum;                     // 0x1c
  f32 scale;                       // 0x20
  ANI3_SCALEMIN *scale_min;        // 0x24
  i16 *constants;                  // 0x28
  u16 *curve_types;                // 0x2c
  u8 *keys;                        // 0x30
  u8 *node_flags;                  // 0x34
  void *extra_data;                // 0x38
} ANI3_PLAYHEADER;

extern "C" f32 NuFmax(f32 a, f32 b);
f32 FUN_0070bd00(char *data, i32 quarter, i32 stride, f32 fraction,
                 ANI3_SCALEMIN *scale_min);
f32 FUN_0070bf70(char *data, i32 quarter, i32 stride, f32 fraction,
                 ANI3_SCALEMIN *scale_min);
void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values,
                                  i32 node, char *curve_mask);

static inline f32 Ani3GetBlend6(u32 bits, i32 sub_key) {
  return (f32)((bits >> (sub_key * 6)) & 0x3f) * 0.01587302f;
}

// The fifth 12-bit sample of a type 5 key, spread over the high nibbles of
// the other three.
#define ANI3_1648_LAST_KEY(keys)                                               \
  ((((keys)[2] & 0xf000) >> 8) | (((keys)[3] & 0xf000) >> 4) |                 \
   ((keys)[1] >> 12))

// from saga-pc nu2api/nu3d_includes.cpp (CalcValue1648)
// FUNCTION: LEGOBATMAN 0x0070bd00
f32 FUN_0070bd00(char *data, i32 quarter, i32 stride, f32 fraction,
                 ANI3_SCALEMIN *scale_min) {
  u16 *keys;
  u16 *next;
  i32 start;
  i32 tangent;
  i32 next_value;
  f32 a;
  f32 b;
  f32 value;
  f32 result = 0.0f;

  keys = (u16 *)data;
  next = (u16 *)(data + stride);
  switch (quarter) {
  case 0:
    start = keys[1] & 0xfff;
    tangent = (keys[2] & 0xfff) - start;
    value = (tangent * fraction + start) / 4095.0;
    result = (value * (*next - keys[0]) + keys[0]) * scale_min->scale +
             scale_min->minimum;
    break;
  case 1:
    start = keys[2] & 0xfff;
    tangent = (keys[3] & 0xfff) - start;
    value = (tangent * fraction + start) / 4095.0;
    result = (value * (*next - keys[0]) + keys[0]) * scale_min->scale +
             scale_min->minimum;
    break;
  case 2:
    start = keys[3] & 0xfff;
    tangent = ANI3_1648_LAST_KEY(keys) - start;
    value = (tangent * fraction + start) / 4095.0;
    result = (value * (*next - keys[0]) + keys[0]) * scale_min->scale +
             scale_min->minimum;
    break;
  case 3:
    next_value = *next;
    a = ANI3_1648_LAST_KEY(keys) * (f32)(next_value - keys[0]) / 4095.0 +
        keys[0];
    b = (f32)(((u16 *)data)[stride] - next_value) * (f32)(next[1] & 0xfff) /
            4095.0 +
        next_value;
    result = ((b - a) * fraction + a) * scale_min->scale + scale_min->minimum;
    break;
  }
  return result;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070bf30
static u32 ANI_GetKeyParts2(u8 *keys, u32 *blend_bits) {
  u32 v = *(u32 *)keys;
  *blend_bits = v >> 8;
  return (u8)v;
}

// Keeps ANI_GetKeyParts2 alive until its callers use it.
u32 Unk_InlineUser_0070bf30(u8 *keys, u32 *blend_bits) {
  return ANI_GetKeyParts2(keys, blend_bits);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070bf40
static f32 ANI_GetBlend2(u32 bits, i32 sub_key) {
  return (f32)((bits >> (sub_key * 6)) & 0x3f) * 0.01587302f;
}

// Keeps ANI_GetBlend2 alive until its callers use it.
f32 Unk_InlineUser_0070bf40(u32 *bits, i32 sub_key) {
  return ANI_GetBlend2(bits[0], sub_key) + ANI_GetBlend2(bits[1], sub_key + 1) +
         ANI_GetBlend2(bits[2], sub_key + 2);
}

// A type 6 key (4 bytes: an 8-bit value plus four 6-bit blend weights) mixed
// with the next key `stride` bytes on, at `quarter`/4 of the way.
// FUNCTION: LEGOBATMAN 0x0070bf70
f32 FUN_0070bf70(char *data, i32 quarter, i32 stride, f32 fraction,
                 ANI3_SCALEMIN *scale_min) {
  u32 word = *(u32 *)data;
  u32 blend_bits = word >> 8;
  u32 value0 = (u8)word;
  u32 v = *(u32 *)(data + stride);
  u32 value1 = (u8)v;
  f32 blend = Ani3GetBlend6(blend_bits, quarter);
  f32 start;
  if (quarter < 3) {
    start = (f32)value0;
    blend = (Ani3GetBlend6(blend_bits, quarter + 1) - blend) * fraction + blend;
    return (((f32)value1 - start) * blend + start) * scale_min->scale +
           scale_min->minimum;
  } else {
    f32 a;
    f32 b;
    f32 next = (f32)value1;
    start = (f32)value0;
    a = (next - start) * blend + start;
    b = ((f32)(u8)data[stride * 2] - next) * Ani3GetBlend6(v >> 8, 0) + next;
    return ((b - a) * fraction + a) * scale_min->scale + scale_min->minimum;
  }
}

// STUB: LEGOBATMAN 0x0070c110
void FUN_0070c110(unsigned char *data, int quarter, int stride, float *scale,
                  float *out0, float *out1) {
  unsigned int bits = *(unsigned int *)data;
  unsigned int ulo = bits & 0xff;
  bits >>= 8;
  unsigned int w2 = *(unsigned int *)(data + stride);
  unsigned int uhi = w2 & 0xff;
  int sh = quarter * 6;
  float hi = (float)uhi;
  float lo = (float)ulo;
  float t = (float)((bits >> sh) & 0x3f) * (double)0.01587302f;
  *out0 = (t * (hi - lo) + lo) * scale[0] + scale[1];
  if (quarter < 3) {
    float t2 = (float)((bits >> (sh + 6)) & 0x3f) * (double)0.01587302f;
    *out1 = (t2 * (hi - lo) + lo) * scale[0] + scale[1];
  } else {
    float t3 = (float)((w2 >> 8) & 0x3f) * (double)0.01587302f;
    *out1 = (t3 * ((float)data[stride * 2] - hi) + hi) * scale[0] + scale[1];
  }
}
// GLOBAL: LEGOBATMAN 0x029f3e01
extern u8 ForcePlayEndFrame;
// GLOBAL: LEGOBATMAN 0x029f3e02
extern u8 ForceEulerToQuat;
// GLOBAL: LEGOBATMAN 0x00897c0c
extern u8 CurveGroupMasks[];
// GLOBAL: LEGOBATMAN 0x00897c10
extern u8 KeyStructSizes[];

void NuEulerToQuatUnk(NUQUAT *q, i32 ax, i32 ay, i32 az);
void FUN_0070c110(unsigned char *data, int quarter, int stride, float *scale,
                  float *out0, float *out1);
// GLOBAL: LEGOBATMAN 0x00969630
extern struct numtx_s vumtx_identity;

// Quaternion joint player (saga-pc ANI_SimpleAni3PlayerV4Joint_EulerQuat with
// the original's 6th argument, the object whose int at +0x168 is the joint
// capacity; joints past the clip up to that capacity are reset).
// STUB: LEGOBATMAN 0x0070c240
i32 FUN_0070c240(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 i32 joint_count, i32 first_joint, void *object) {
  u8 *node_flags = anim->node_flags;
  i32 whole;
  i32 quarter;
  f32 fraction;
  f32 *out;
  u16 *curve_types;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  i32 stride;
  i32 count;
  i32 group;
  i32 i;
  u8 *end_flags;
  u8 *joint_flags;
  u8 flags;
  u16 type;
#define ANI_OBJ_MAX_JOINTS (*(i32 *)((char *)object + 0x168))

  buffer->use_quaternions = 1;
  if (anim->key_count == 1) {
    frame = 0.0f;
  } else {
    f32 last_key = (f32)(anim->key_count - 1);
    f32 key = frame - (f32)(i32)anim->first_frame;
    key = key * last_key;
    frame = key / (anim->frame_count - 1);
    if (frame < 0.0f) {
      frame = 0.0f;
    }
    if (frame >= last_key) {
      frame = last_key;
    }
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  fraction = frame - (f32)whole;
  scale_min = anim->scale_min;
  quarter = whole & 3;
  constants = (u16 *)anim->constants - 16;
  curve_types = anim->curve_types;
  stride = anim->key_stride;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (first_joint + count > ANI_OBJ_MAX_JOINTS) {
    count = ANI_OBJ_MAX_JOINTS - first_joint;
  }
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  joint_flags = buffer->joint_flags + first_joint;
  end_flags = node_flags + first_joint;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    for (group = 0; group < 3; ++group) {
      if ((*node_flags & CurveGroupMasks[group]) == 0) {
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          if (type < 16) {
            keys += KeyStructSizes[type];
            ++scale_min;
          }
        }
        out += 4;
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    *joint_flags++ = flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group == 0) {
          out[0] = out[1] = out[2] = 0.0f;
        } else if (group == 1) {
          out[0] = out[1] = out[2] = 0.0f;
          out[3] = 1.0f;
        } else {
          out[0] = out[1] = out[2] = 1.0f;
        }
        out += 4;
        curve_types += 3;
      } else if (group == 1) {
        f32 first[3];
        f32 second[3];
        __declspec(align(16)) NUQUAT first_quat;
        __declspec(align(16)) NUQUAT second_quat;
        i32 constant_count = 0;
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            FUN_0070c110(keys, quarter, stride, (f32 *)scale_min, &first[i],
                         &second[i]);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            CalcValue1648Get2Values((char *)keys, quarter, stride, scale_min,
                                    &first[i], &second[i]);
            keys += 8;
            ++scale_min;
            break;
          default:
            ++constant_count;
            first[i] = second[i] =
                (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
        }
        if (constant_count == 3) {
          NuEulerToQuatUnk((NUQUAT *)out, (i32)(first[0] * (f64)10430.378f),
                           (i32)(first[1] * (f64)10430.378f),
                           (i32)(first[2] * (f64)10430.378f));
        } else {
          __m128 products;
          __m128 result;
          f32 dot;
          NuEulerToQuatUnk(&first_quat, (i32)(first[0] * (f64)10430.378f),
                           (i32)(first[1] * (f64)10430.378f),
                           (i32)(first[2] * (f64)10430.378f));
          NuEulerToQuatUnk(&second_quat, (i32)(second[0] * (f64)10430.378f),
                           (i32)(second[1] * (f64)10430.378f),
                           (i32)(second[2] * (f64)10430.378f));
          products = _mm_mul_ps(_mm_load_ps(&second_quat.x),
                                _mm_load_ps(&first_quat.x));
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          _mm_store_ss(
              &dot,
              _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products));
          if (dot < 0.0f) {
            _mm_store_ps(
                &second_quat.x,
                _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&second_quat.x)));
          }
          result = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(&second_quat.x),
                                                    _mm_load_ps(&first_quat.x)),
                                         _mm_set1_ps(fraction)),
                              _mm_load_ps(&first_quat.x));
          products = _mm_mul_ps(result, result);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
          products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                                _mm_sqrt_ss(products));
          _mm_store_ps(
              out, _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
        }
        out += 4;
      } else {
        for (i = 3; i != 0; --i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            *out = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                scale_min);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            *out = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                scale_min);
            keys += 8;
            ++scale_min;
            break;
          default:
            *out = (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
          ++out;
        }
        ++out;
      }
    }
  }
  if (first_joint + count < ANI_OBJ_MAX_JOINTS) {
    u8 *tail_end = end_flags + (ANI_OBJ_MAX_JOINTS - first_joint - count);
    if (node_flags < tail_end) {
      i32 n = tail_end - node_flags;
      do {
        *joint_flags++ = 0;
        out[2] = out[1] = out[0] = 0.0f;
        out[6] = out[5] = out[4] = 0.0f;
        out[7] = out[10] = out[9] = out[8] = 1.0f;
      } while (--n != 0);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070c860
i32 FUN_0070c860(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 i32 joint_count, i32 first_joint, void *object) {
  i32 whole;
  i32 quarter;
  f32 fraction;
  f32 *out;
  u16 *curve_types;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  i32 stride;
  i32 count;
  i32 group;
  i32 i;
  u8 *node_flags;
  u8 *end_flags;
  u8 *joint_flags;
  u16 type;

  if (ForceEulerToQuat != 0) {
    return FUN_0070c240(anim, frame, buffer, joint_count, first_joint, object);
  }
  buffer->use_quaternions = 0;
  node_flags = anim->node_flags;
  if (anim->key_count == 1) {
    frame = 0.0f;
  } else {
    f32 last_key;
    frame -= (f32)(i32)anim->first_frame;
    last_key = (f32)(anim->key_count - 1);
    frame *= last_key;
    frame /= anim->frame_count - 1;
    frame = NuFmax(frame, 0.0f);
    last_key = (f32)(anim->key_count - 1);
    if (frame >= last_key) {
      frame = last_key;
    }
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  fraction = frame - whole;
  quarter = whole & 3;
  stride = anim->key_stride;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  end_flags = node_flags + first_joint;
  joint_flags = buffer->joint_flags + first_joint;
  for (; node_flags < end_flags; ++node_flags) {
    u8 flags = *node_flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          if (type < 16) {
            keys += 4;
            ++scale_min;
          }
        }
        out += 4;
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    u8 flags = *node_flags;
    *joint_flags++ = flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group != 2) {
          out[0] = out[1] = out[2] = 0.0f;
        } else {
          out[0] = out[1] = out[2] = 1.0f;
        }
        out += 4;
        curve_types += 3;
      } else {
        for (i = 3; i != 0; --i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            *out = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                scale_min);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            *out = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                scale_min);
            keys += 8;
            ++scale_min;
            break;
          default:
            *out = (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
          ++out;
        }
        ++out;
      }
    }
  }
  return 0;
}

extern "C" f32 NuFsqrt(f32 f);
void NuQuatHarmonize(NUQUAT *a, NUQUAT *b);
void FUN_0068a430(NUQUAT *out, NUQUAT *a, NUQUAT *b, f32 blend);

// Blend variant of the Quat3 player (saga-pc
// ANI_SimpleAni3PlayerV4Joint_Blend_Quat3): the quaternion w comes from
// sqrt(1 - x*x - y*y - z*z); sampled rotations are slerped onto the buffer.
// STUB: LEGOBATMAN 0x0070cbb0
i32 FUN_0070cbb0(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root) {
  f32 inverse_blend = 1.0f - blend;
  u8 *node_flags = anim->node_flags;
  f32 key;
  f32 *out;
  i32 whole;
  i32 quarter;
  f32 fraction;
  i32 stride;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  u16 *curve_types;
  i32 count;
  u8 *end_flags;
  u8 *joint_flags;
  i32 group;
  i32 i;
  u8 flags;
  u16 type;

  key = frame - (f32)anim->first_frame;
  key = key * (anim->key_count - 1);
  frame = key / (anim->frame_count - 1);
  frame = NuFmax(frame, 0.0f);
  if (frame >= anim->key_count) {
    frame = (f32)(anim->key_count - 1);
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  fraction = frame - (f32)whole;
  quarter = whole & 3;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  stride = anim->key_stride;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  end_flags = node_flags + first_joint;
  joint_flags = buffer->joint_flags + first_joint;
  if (first_joint != 0) {
    root = 0;
  }
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          if (type < 16) {
            keys += KeyStructSizes[type];
            ++scale_min;
          }
        }
        out += 4;
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    *joint_flags++ |= flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group == 0) {
          out[0] *= inverse_blend;
          out[1] *= inverse_blend;
          out[2] *= inverse_blend;
          curve_types += 3;
          if (root != 0) {
            root[0] = root[1] = root[2] = 0.0f;
            root = 0;
          }
        } else if (group == 1) {
          __m128 rotation;
          __m128 squared;
          out[0] *= inverse_blend;
          out[1] *= inverse_blend;
          out[2] *= inverse_blend;
          out[3] = inverse_blend * out[3] + blend;
          curve_types += 3;
          rotation = _mm_load_ps(out);
          squared = _mm_mul_ps(rotation, rotation);
          squared = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0x4e), squared);
          squared = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0xb1), squared);
          squared = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                               _mm_sqrt_ss(squared));
          _mm_store_ps(
              out, _mm_mul_ps(_mm_shuffle_ps(squared, squared, 0), rotation));
        } else {
          out[0] = out[0] * inverse_blend + blend;
          out[1] = out[1] * inverse_blend + blend;
          out[2] = out[2] * inverse_blend + blend;
          curve_types += 3;
        }
        out += 4;
      } else if (group == 1) {
        __declspec(align(16)) f32 second[4];
        __declspec(align(16)) f32 first[4];
        __declspec(align(16)) NUQUAT sampled;
        __m128 result;
        __m128 squared;
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            FUN_0070c110(keys, quarter, stride, (f32 *)scale_min, &first[i],
                         &second[i]);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            CalcValue1648Get2Values((char *)keys, quarter, stride, scale_min,
                                    &first[i], &second[i]);
            keys += 8;
            ++scale_min;
            break;
          default:
            second[i] = first[i] =
                (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
        }
        first[3] = NuFsqrt(1.0f - (first[0] * first[0] + first[1] * first[1] +
                                   first[2] * first[2]));
        second[3] =
            NuFsqrt(1.0f - (second[0] * second[0] + second[1] * second[1] +
                            second[2] * second[2]));
        NuQuatHarmonize((NUQUAT *)first, (NUQUAT *)second);
        result = _mm_add_ps(
            _mm_mul_ps(_mm_sub_ps(_mm_load_ps(second), _mm_load_ps(first)),
                       _mm_set1_ps(fraction)),
            _mm_load_ps(first));
        squared = _mm_mul_ps(result, result);
        squared = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0x4e), squared);
        squared = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0xb1), squared);
        squared = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                             _mm_sqrt_ss(squared));
        _mm_store_ps(&sampled.x,
                     _mm_mul_ps(_mm_shuffle_ps(squared, squared, 0), result));
        FUN_0068a430((NUQUAT *)out, (NUQUAT *)out, &sampled, blend);
        out += 4;
      } else {
        for (i = 0; i < 3; ++i) {
          f32 value;
          f32 delta;
          type = *curve_types++;
          if (type == 6) {
            value = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 4;
            ++scale_min;
          } else if (type == 7) {
            value = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 8;
            ++scale_min;
          } else {
            value = (f32)constants[type] * anim->scale + anim->minimum;
          }
          delta = value - *out;
          if (root != 0) {
            if (i == 0) {
              root[0] = value;
            } else if (i == 1) {
              root[1] = value;
            } else {
              root[2] = -value;
              root = 0;
            }
          }
          *out = delta * blend + *out;
          ++out;
        }
        ++out;
      }
    }
  }
  return 0;
}

// Blend variant of the quaternion player (saga-pc
// ANI_SimpleAni3PlayerV4Joint_Blend_EulerQuat) with the original's extra
// arguments: `root` is a whole joint (0x30 B) that receives the first joint's
// sampled pose, and `object` holds the joint capacity at +0x168.
// STUB: LEGOBATMAN 0x0070d1e0
i32 FUN_0070d1e0(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object) {
  f32 inverse_blend = 1.0f - blend;
  __declspec(align(16)) NUQUAT identity = {0.0f, 0.0f, 0.0f, 1.0f};
  f32 *root_start = root;
  u8 *node_flags = anim->node_flags;
  f32 *out;
  i32 whole;
  i32 quarter;
  f32 fraction;
  i32 stride;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  u16 *curve_types;
  i32 count;
  u8 *end_flags;
  u8 *joint_flags;
  i32 group;
  i32 i;
  u8 flags;
  u16 type;

  frame = frame - (f32)anim->first_frame;
  frame = frame * (anim->key_count - 1);
  if (anim->frame_count > 1) {
    frame = frame / (anim->frame_count - 1);
  }
  frame = NuFmax(frame, 0.0f);
  if (frame >= anim->key_count) {
    frame = (f32)(anim->key_count - 1);
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  fraction = frame - (f32)whole;
  quarter = whole & 3;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  stride = anim->key_stride;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (first_joint + count > *(i32 *)((char *)object + 0x168)) {
    count = *(i32 *)((char *)object + 0x168) - first_joint;
  }
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  joint_flags = buffer->joint_flags + first_joint;
  end_flags = node_flags + first_joint;
  if (first_joint != 0) {
    root = 0;
  } else if (root != 0) {
    f32 zero = 0.0f;
    f32 one = 1.0f;
    root[2] = zero;
    root[1] = zero;
    root[0] = zero;
    root[6] = zero;
    root[5] = zero;
    root[4] = zero;
    root[7] = one;
    root[10] = one;
    root[9] = one;
    root[8] = one;
  }
  if (node_flags < end_flags) {
    out += (end_flags - node_flags) * 12;
    for (; node_flags < end_flags; ++node_flags) {
      flags = *node_flags;
      for (group = 0; group < 3; ++group) {
        if ((flags & CurveGroupMasks[group]) == 0) {
          curve_types += 3;
        } else {
          for (i = 0; i < 3; ++i) {
            type = *curve_types++;
            if (type < 16) {
              keys += KeyStructSizes[type];
              ++scale_min;
            }
          }
        }
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    *joint_flags++ |= flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group == 0) {
          out[0] *= inverse_blend;
          out[1] *= inverse_blend;
          out[2] *= inverse_blend;
        } else if (group == 1) {
          NUQUAT current = *(NUQUAT *)out;
          __m128 products;
          __m128 result;
          f32 dot;
          products =
              _mm_mul_ps(_mm_load_ps(&identity.x), _mm_load_ps(&current.x));
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          _mm_store_ss(
              &dot,
              _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products));
          if (dot < 0.0f) {
            _mm_store_ps(&identity.x, _mm_sub_ps(_mm_setzero_ps(),
                                                 _mm_load_ps(&identity.x)));
          }
          result = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(&identity.x),
                                                    _mm_load_ps(&current.x)),
                                         _mm_set1_ps(blend)),
                              _mm_load_ps(&current.x));
          products = _mm_mul_ps(result, result);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
          products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                                _mm_sqrt_ss(products));
          _mm_store_ps(
              out, _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
        } else {
          out[0] = out[0] * inverse_blend + blend;
          out[1] = out[1] * inverse_blend + blend;
          out[2] = out[2] * inverse_blend + blend;
        }
        out += 4;
        curve_types += 3;
      } else if (group == 1) {
        __declspec(align(16)) f32 second[3];
        __declspec(align(16)) f32 first[3];
        __declspec(align(16)) NUQUAT first_quat;
        __declspec(align(16)) NUQUAT second_quat;
        __declspec(align(16)) NUQUAT sampled;
        __m128 products;
        __m128 result;
        f32 dot;
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            FUN_0070c110(keys, quarter, stride, (f32 *)scale_min, &first[i],
                         &second[i]);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            CalcValue1648Get2Values((char *)keys, quarter, stride, scale_min,
                                    &first[i], &second[i]);
            keys += 8;
            ++scale_min;
            break;
          default:
            second[i] = first[i] =
                (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
        }
        NuEulerToQuatUnk(&first_quat, (i32)(first[0] * (f64)10430.378f),
                         (i32)(first[1] * (f64)10430.378f),
                         (i32)(first[2] * (f64)10430.378f));
        NuEulerToQuatUnk(&second_quat, (i32)(second[0] * (f64)10430.378f),
                         (i32)(second[1] * (f64)10430.378f),
                         (i32)(second[2] * (f64)10430.378f));
        products =
            _mm_mul_ps(_mm_load_ps(&first_quat.x), _mm_load_ps(&second_quat.x));
        products =
            _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
        _mm_store_ss(&dot, _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1),
                                      products));
        if (dot < 0.0f) {
          _mm_store_ps(&first_quat.x, _mm_sub_ps(_mm_setzero_ps(),
                                                 _mm_load_ps(&first_quat.x)));
        }
        result = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(&first_quat.x),
                                                  _mm_load_ps(&second_quat.x)),
                                       _mm_set1_ps(fraction)),
                            _mm_load_ps(&second_quat.x));
        products = _mm_mul_ps(result, result);
        products =
            _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
        products =
            _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
        products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                              _mm_sqrt_ss(products));
        _mm_store_ps(&sampled.x,
                     _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
        FUN_0068a430((NUQUAT *)out, (NUQUAT *)out, &sampled, blend);
        if (root != 0) {
          *(NUQUAT *)(root + 4) = sampled;
        }
        out += 4;
      } else {
        for (i = 0; i < 3; ++i) {
          f32 value;
          f32 delta;
          type = *curve_types++;
          if (type == 6) {
            value = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 4;
            ++scale_min;
          } else if (type == 7) {
            value = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 8;
            ++scale_min;
          } else {
            value = (f32)constants[type] * anim->scale + anim->minimum;
          }
          if (root != 0) {
            root[group * 4 + i] = value;
          }
          delta = value - *out;
          *out = delta * blend + *out;
          ++out;
        }
        ++out;
      }
    }
    root = 0;
  }
  if (root_start != 0) {
    root_start[2] = -root_start[2];
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0070d900
i32 FUN_0070d900(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object) {
  f32 inverse_blend = 1.0f - blend;
  i32 whole;
  i32 quarter;
  f32 fraction;
  f32 *out;
  u16 *curve_types;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  i32 stride;
  i32 count;
  i32 group;
  i32 i;
  u8 *node_flags;
  u8 *end_flags;
  u8 *joint_flags;
  u8 flags;
  u16 type;

  if (buffer->use_quaternions != 0) {
    return FUN_0070d1e0(anim, frame, buffer, blend, joint_count, first_joint,
                        root, object);
  }
  node_flags = anim->node_flags;
  frame -= (f32)(i32)anim->first_frame;
  frame *= (f32)(anim->key_count - 1);
  frame /= (f32)(anim->frame_count - 1);
  frame = NuFmax(frame, 0.0f);
  if (!((f32)anim->key_count > frame)) {
    frame = (f32)(anim->key_count - 1);
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  fraction = frame - whole;
  stride = anim->key_stride;
  quarter = whole & 3;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (anim->node_count < count) {
    count = anim->node_count;
    joint_flags = buffer->joint_flags + first_joint;
  } else {
    joint_flags = buffer->joint_flags + first_joint;
  }
  end_flags = node_flags + first_joint;
  if (first_joint != 0) {
    root = 0;
  } else if (root != 0) {
    root[0] = root[1] = root[2] = 0.0f;
    root[4] = root[5] = root[6] = 0.0f;
    root[8] = root[9] = root[10] = 1.0f;
  }
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          if (type < 16) {
            keys += KeyStructSizes[type];
            ++scale_min;
          }
        }
        out += 4;
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    *joint_flags++ |= flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group != 2) {
          out[0] *= inverse_blend;
          out[1] *= inverse_blend;
          out[2] *= inverse_blend;
        } else {
          out[0] = out[0] * inverse_blend + blend;
          out[1] = out[1] * inverse_blend + blend;
          out[2] = out[2] * inverse_blend + blend;
        }
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          f32 value;
          f32 delta;
          type = *curve_types++;
          switch (type) {
          case 6:
            value = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            value = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 8;
            ++scale_min;
            break;
          default:
            value = (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
          if (root != 0) {
            root[group * 4 + i] = value;
          }
          delta = value - *out;
          if (group == 1 &&
              (delta > 3.1415927410125732 || delta < -3.1415927410125732)) {
            i32 angle = (i32)(delta * 65536.0 / 6.2831854820251465) & 0xffff;
            if (angle >= 0x8000) {
              angle -= 0x10000;
            }
            delta = (f32)(angle * 9.58738019107841e-05);
          }
          *out = delta * blend + *out;
          ++out;
        }
        ++out;
      }
    }
    root = 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070dd40
void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values,
                                  i32 node, char *curve_mask) {
  i32 curve_count;
  i32 n;
  f32 fraction;
  i32 stride;
  i32 quarter;
  i16 *constants;
  u16 *curve_constants;
  i32 whole_key;
  u16 *types;
  u8 *keys;
  u8 *force_zero;
  ANI3_SCALEMIN *scale_min;
  u16 type;
  i32 curve;

  curve_count = anim->curve_count;
  if (ForcePlayEndFrame != 0 && anim->end_frame != 0) {
    frame = (f32)(anim->key_count + anim->end_frame - 4);
  } else if (anim->key_count == 1) {
    frame = 0.0f;
  } else {
    f32 last_key;
    frame -= (f32)(i32)anim->first_frame;
    last_key = (f32)(anim->key_count - 1);
    frame *= last_key;
    frame /= anim->frame_count - 1;
    frame = NuFmax(frame, 0.0f);
    last_key = (f32)(anim->key_count - 1);
    if (frame >= last_key) {
      frame = last_key;
    }
  }
  whole_key = (i32)frame;
  types = anim->curve_types;
  quarter = whole_key & 3;
  stride = anim->key_stride;
  fraction = frame - whole_key;
  force_zero = (u8 *)(types + anim->node_count * anim->curve_count);
  constants = anim->constants;
  curve_constants = (u16 *)constants + anim->constant_index - 16;
  scale_min = anim->scale_min;
  keys = anim->keys + whole_key / 4 * stride;
  for (n = 0; n < node; ++n) {
    for (curve = 0; curve < curve_count; ++curve) {
      type = *types++;
      ++force_zero;
      if (type < 16) {
        keys += KeyStructSizes[type];
        ++scale_min;
      }
    }
  }

  for (curve = 0; curve < curve_count; ++curve, ++values, ++force_zero) {
    f32 key_fraction;
    type = *types++;
    if (curve_mask != NULL) {
      if (curve != *curve_mask) {
        switch (type) {
        case 6:
          keys += 4;
          ++scale_min;
          break;
        case 7:
          keys += 8;
          ++scale_min;
          break;
        case 8:
        case 10:
          keys += 4;
          break;
        }
        continue;
      }
      ++curve_mask;
    }

    if ((*force_zero & 1) != 0) {
      key_fraction = 0.0f;
    } else {
      key_fraction = fraction;
    }
    switch (type) {
    case 6:
      *values =
          FUN_0070bf70((char *)keys, quarter, stride, fraction, scale_min);
      keys += 4;
      ++scale_min;
      break;
    case 7:
      *values =
          FUN_0070bd00((char *)keys, quarter, stride, key_fraction, scale_min);
      keys += 8;
      ++scale_min;
      break;
    case 8:
      *values = (f32)constants[keys[quarter]];
      keys += 4;
      break;
    case 10: {
      u8 key = keys[quarter];
      *(i32 *)values = constants[key + 1] | (constants[key] << 16);
    }
      keys += 4;
      break;
    default:
      *values = (f32)curve_constants[type] * anim->scale + anim->minimum;
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0070e060
f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame,
                                       char *curve_mask) {
  f32 *values = ((GlobalBufView *)globalbuffer)->animation_values;
  ANI_Ani3ExtractAllNodeCurves((ANI3_PLAYHEADER *)anim, frame - 1.0, values,
                               node, curve_mask);
  return values;
}

extern u8 NuAnimDataBitCount[256];

// Stand-in for 0x0070a550 (lives in nuinstsurfgeom_gen.cpp): a visible callee
// body lets NuAnimCurveSetApplyBlendToJoint2 keep the sets' pointers across
// the calls.
static f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *curve, NUANIM_TIME2 *time) {
  i32 key = 0;
  NUANIM_LEGACY_KEY *first;
  f32 t;
  f32 span;
  f32 tangent0;
  f32 tangent1;
  f32 polynomial;
  f32 result;
  f64 delta;
  switch (time->time_byte) {
  case 0:
    key = NuAnimDataBitCount[curve->key_mask[0] & time->time_mask];
    break;
  case 1:
    key = NuAnimDataBitCount[curve->key_mask[1] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 2:
    key = NuAnimDataBitCount[curve->key_mask[2] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 3:
    key = NuAnimDataBitCount[curve->key_mask[3] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[2]] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  }
  first = &curve->keys[key - 1];
  if (curve->flags & 1) {
    if ((curve->flags & 2) && key - 1 < curve->key_count &&
        (f64)time->time - first->time > (f64)first[1].time - time->time) {
      result = first[1].value;
    } else {
      result = first->value;
    }
    return result;
  }
  t = (time->time - first->time) * first->reciprocal_span;
  span = first[1].time - first->time;
  tangent0 = first->tangent * span;
  tangent1 = first[1].tangent * span;
  delta = first->value - first[1].value;
  polynomial = (delta * 2.0 + tangent0 + tangent1) * t - delta * 3.0 -
               tangent0 * 2.0 - tangent1;
  result = (polynomial * (f64)t + tangent0) * t + first->value;
  return result;
}

// Its address taken, the stand-in keeps the stack arguments of 0x0070a550.
f32 (*Unk_CurveEvalUser_0070e0a0(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *) {
  return NuAnimCurveCalcVal2;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070e0a0
void NuAnimCurveSetApplyBlendToJoint2(NUANIM_LEGACY_SET *first,
                                      NUANIM_TIME2 *first_time,
                                      NUANIM_LEGACY_SET *second,
                                      NUANIM_TIME2 *second_time, f32 blend,
                                      NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                      NUVEC *parent_scale, NUMTX *matrix,
                                      NUHGOBJ_JOINT_OVERRIDE *override_anim) {
  f32 inverse_blend = 1.0f - blend;
  u8 flags = override_anim != NULL ? override_anim->flags : 0;
  NUANGVEC angles;
  f32 r[3];
  f32 r0[3];
  f32 r1[3];
  f32 s0[3];
  f32 s1[3];
  NUVEC translation;
  NUVEC negative_pivot;
  i32 component;

  if ((first->flags & ANI3_NODE_ROTATION) ||
      (second->flags & ANI3_NODE_ROTATION) || (flags & 1)) {
    for (component = 3; component <= 5; ++component) {
      if (first->curves[component] != NULL) {
        r0[component - 3] =
            NuAnimCurveCalcVal2(first->curves[component], first_time);
      } else {
        r0[component - 3] = first->constants[component];
      }
      if (second->curves[component] != NULL) {
        r1[component - 3] =
            NuAnimCurveCalcVal2(second->curves[component], second_time);
      } else {
        r1[component - 3] = second->constants[component];
      }
    }
    r0[0] -= ((f64)r0[0] - r1[0] > 3.1415927410125732) * 6.2831854820251465;
    r1[0] -= ((f64)r1[0] - r0[0] > 3.1415927410125732) * 6.2831854820251465;
    r0[1] -= ((f64)r0[1] - r1[1] > 3.1415927410125732) * 6.2831854820251465;
    r1[1] -= ((f64)r1[1] - r0[1] > 3.1415927410125732) * 6.2831854820251465;
    r0[2] -= ((f64)r0[2] - r1[2] > 3.1415927410125732) * 6.2831854820251465;
    r1[2] -= ((f64)r1[2] - r0[2] > 3.1415927410125732) * 6.2831854820251465;
    r[0] = r0[0] * inverse_blend + r1[0] * blend;
    r[1] = r0[1] * inverse_blend + r1[1] * blend;
    r[2] = r0[2] * inverse_blend + r1[2] * blend;
    if (flags & 1) {
      r[0] += override_anim->rotation.x;
      r[1] += override_anim->rotation.y;
      r[2] += override_anim->rotation.z;
      angles.x = (i32)(r[0] * PC_NUANG_PER_RADIAN);
      angles.y = (i32)(r[1] * PC_NUANG_PER_RADIAN);
      angles.z = (i32)(r[2] * PC_NUANG_PER_RADIAN);
      if (flags & 8) {
        PC_LEGACY_LIMIT_ANGLE(angles.x, override_anim->rotation_max[0],
                              override_anim->rotation_min[0]);
      }
      if (flags & 0x10) {
        PC_LEGACY_LIMIT_ANGLE(angles.y, override_anim->rotation_max[1],
                              override_anim->rotation_min[1]);
      }
      if (flags & 0x20) {
        PC_LEGACY_LIMIT_ANGLE(angles.z, override_anim->rotation_max[2],
                              override_anim->rotation_min[2]);
      }
    } else {
      angles.x = (i32)(r[0] * PC_NUANG_PER_RADIAN);
      angles.y = (i32)(r[1] * PC_NUANG_PER_RADIAN);
      angles.z = (i32)(r[2] * PC_NUANG_PER_RADIAN);
    }
    NuMtxSetRotateXYZVU0(matrix, &angles);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if ((first->flags & ANI3_NODE_BIND_ROTATION) ||
      (second->flags & ANI3_NODE_BIND_ROTATION)) {
    NuMtxMulRVU0(matrix, matrix, &joint->bind_matrix);
  }
  if ((first->flags & ANI3_NODE_SCALE) || (second->flags & ANI3_NODE_SCALE) ||
      (flags & 4)) {
    for (component = 6; component <= 8; ++component) {
      if (first->curves[component] != NULL) {
        s0[component - 6] =
            NuAnimCurveCalcVal2(first->curves[component], first_time);
      } else {
        s0[component - 6] = first->constants[component];
      }
      if (second->curves[component] != NULL) {
        s1[component - 6] =
            NuAnimCurveCalcVal2(second->curves[component], second_time);
      } else {
        s1[component - 6] = second->constants[component];
      }
    }
    scale->x = blend * s0[0] + inverse_blend * s1[0];
    scale->y = blend * s0[1] + inverse_blend * s1[1];
    scale->z = blend * s0[2] + inverse_blend * s1[2];
    if (flags & 4) {
      scale->x += override_anim->scale.x;
      scale->y += override_anim->scale.y;
      scale->z += override_anim->scale.z;
    }
    NuMtxPreScaleVU0(matrix, scale);
    scale->x *= parent_scale->x;
    scale->y *= parent_scale->y;
    scale->z *= parent_scale->z;
  } else {
    *scale = *parent_scale;
  }
  if ((first->flags | second->flags) & ANI3_NODE_SCALE_COMPENSATE) {
    NUVEC inverse_scale;

    if (parent_scale->x != 0.0f && parent_scale->y != 0.0f &&
        parent_scale->z != 0.0f) {
      inverse_scale.x = 1.0f / parent_scale->x;
      inverse_scale.y = 1.0f / parent_scale->y;
      inverse_scale.z = 1.0f / parent_scale->z;
    } else {
      inverse_scale.x = 0.0f;
      inverse_scale.y = 0.0f;
      inverse_scale.z = 0.0f;
    }
    NuMtxScaleVU0(matrix, &inverse_scale);
    scale->x *= inverse_scale.x;
    scale->y *= inverse_scale.y;
    scale->z *= inverse_scale.z;
  }
  for (component = 0; component <= 2; ++component) {
    if (first->curves[component] != NULL) {
      (&translation.x)[component] =
          NuAnimCurveCalcVal2(first->curves[component], first_time) *
          inverse_blend;
    } else {
      (&translation.x)[component] = first->constants[component] * inverse_blend;
    }
    if (second->curves[component] != NULL) {
      (&translation.x)[component] +=
          NuAnimCurveCalcVal2(second->curves[component], second_time) * blend;
    } else {
      (&translation.x)[component] += second->constants[component] * blend;
    }
  }
  if (flags & 2) {
    translation.x += override_anim->translation.x;
    translation.y += override_anim->translation.y;
    translation.z += override_anim->translation.z;
  }
  NuMtxTranslate(matrix, &translation);
  if (joint->flags & 8) {
    NuMtxPreTranslate(matrix, &joint->pivot);
    negative_pivot.x = -joint->pivot.x;
    negative_pivot.y = -joint->pivot.y;
    negative_pivot.z = -joint->pivot.z;
    NuMtxTranslate(matrix, &negative_pivot);
  }
  Nu3dIncludesMtxFlipZ(matrix);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070e760
void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *curves, i8 *formats,
                                u8 node_flags, NUANIM_TIME2 *time,
                                NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                NUVEC *parent_scale, NUMTX *matrix,
                                NUHGOBJ_JOINT_OVERRIDE *override,
                                NUVEC *root_translation,
                                NUVEC *locator_translation) {
  NUVEC translation;
  NUANGVEC angles;
  NUVEC negative_pivot;
  u8 override_flags;
  if (root_translation != NULL) {
    root_translation->x = root_translation->y = root_translation->z = 0.0f;
  }
  if (locator_translation != NULL) {
    locator_translation->x = locator_translation->y = locator_translation->z =
        0.0f;
  }
  override_flags = override != NULL ? override->flags : 0;

  if ((node_flags & ANI3_NODE_ROTATION) == 0 && (override_flags & 1) == 0) {
    NuMtxSetIdentity(matrix);
  } else {
    NUVEC rotation;
    if ((node_flags & ANI3_NODE_ROTATION) != 0) {
      rotation.x = formats[3] == 0 ? curves[3].constant
                                   : NuAnimCurve2CalcValEx(&curves[3], time,
                                                           (u32)formats[3]);
      rotation.y = formats[4] == 0 ? curves[4].constant
                                   : NuAnimCurve2CalcValEx(&curves[4], time,
                                                           (u32)formats[4]);
      rotation.z = formats[5] == 0 ? curves[5].constant
                                   : NuAnimCurve2CalcValEx(&curves[5], time,
                                                           (u32)formats[5]);
    } else {
      rotation.x = rotation.y = rotation.z = 0.0f;
    }
    if ((override_flags & 1) != 0) {
      rotation.x = override->rotation.x + rotation.x;
      rotation.y = override->rotation.y + rotation.y;
      rotation.z = override->rotation.z + rotation.z;
      angles.x = (i32)(rotation.x * PC_NUANG_PER_RADIAN);
      angles.y = (i32)(rotation.y * PC_NUANG_PER_RADIAN);
      angles.z = (i32)(rotation.z * PC_NUANG_PER_RADIAN);
      if ((override_flags & 8) != 0) {
        PC_LEGACY_LIMIT_ANGLE(angles.x, override->rotation_max[0],
                              override->rotation_min[0]);
      }
      if ((override_flags & 0x10) != 0) {
        PC_LEGACY_LIMIT_ANGLE(angles.y, override->rotation_max[1],
                              override->rotation_min[1]);
      }
      if ((override_flags & 0x20) != 0) {
        PC_LEGACY_LIMIT_ANGLE(angles.z, override->rotation_max[2],
                              override->rotation_min[2]);
      }
    } else {
      angles.x = (i32)(rotation.x * PC_NUANG_PER_RADIAN);
      angles.y = (i32)(rotation.y * PC_NUANG_PER_RADIAN);
      angles.z = (i32)(rotation.z * PC_NUANG_PER_RADIAN);
    }
    NuMtxSetRotateXYZVU0(matrix, &angles);
  }
  if ((node_flags & ANI3_NODE_BIND_ROTATION) != 0) {
    NuMtxMulRVU0(matrix, matrix, &joint->bind_matrix);
  }

  if ((node_flags & ANI3_NODE_SCALE) == 0 && (override_flags & 4) == 0) {
    /* Original three DWORD loads/stores: preserve all IEEE payload bits. */
    memcpy(scale, parent_scale, sizeof(*scale));
  } else {
    if ((node_flags & ANI3_NODE_SCALE) != 0) {
      scale->x = formats[6] == 0
                     ? curves[6].constant
                     : NuAnimCurve2CalcValEx(&curves[6], time, (u32)formats[6]);
      scale->y = formats[7] == 0
                     ? curves[7].constant
                     : NuAnimCurve2CalcValEx(&curves[7], time, (u32)formats[7]);
      scale->z = formats[8] == 0
                     ? curves[8].constant
                     : NuAnimCurve2CalcValEx(&curves[8], time, (u32)formats[8]);
    } else {
      Nu3dIncludesVecZero(scale);
    }
    if ((override_flags & 4) != 0) {
      scale->x = (f32)((f64)scale->x + override->scale.x);
      scale->y = scale->y + override->scale.y;
      scale->z = scale->z + override->scale.z;
    }
    NuMtxPreScaleVU0(matrix, scale);
    scale->x = scale->x * parent_scale->x;
    scale->y = scale->y * parent_scale->y;
    scale->z = scale->z * parent_scale->z;
  }
  if ((node_flags & ANI3_NODE_SCALE_COMPENSATE) != 0) {
    NUVEC reciprocal;
    /* Equality detects either signed zero; unordered values proceed to
     * reciprocal just as original x87 parity tests, no NaN safety guard. */
    if (parent_scale->x == 0.0f || parent_scale->y == 0.0f ||
        parent_scale->z == 0.0f) {
      reciprocal.x = 0.0f;
      reciprocal.y = 0.0f;
      reciprocal.z = 0.0f;
    } else {
      reciprocal.x = (f32)(1.0 / parent_scale->x);
      reciprocal.y = (f32)(1.0 / parent_scale->y);
      reciprocal.z = (f32)(1.0 / parent_scale->z);
    }
    NuMtxScaleVU0(matrix, &reciprocal);
    scale->x = scale->x * reciprocal.x;
    scale->y = scale->y * reciprocal.y;
    scale->z = scale->z * reciprocal.z;
  }

  /* Translation is always evaluated, independent of node flag2. */
  translation.x = formats[0] == 0 ? curves[0].constant
                                  : NuAnimCurve2CalcValEx(&curves[0], time,
                                                          (u32)formats[0]);
  translation.y = formats[1] == 0 ? curves[1].constant
                                  : NuAnimCurve2CalcValEx(&curves[1], time,
                                                          (u32)formats[1]);
  translation.z = formats[2] == 0 ? curves[2].constant
                                  : NuAnimCurve2CalcValEx(&curves[2], time,
                                                          (u32)formats[2]);
  if (root_translation != NULL) {
    root_translation->x = translation.x;
    root_translation->y = translation.y;
    root_translation->z = -translation.z;
  }
  if ((override_flags & 2) != 0) {
    translation.x = (f32)((f64)translation.x + override->translation.x);
    translation.y = translation.y + override->translation.y;
    translation.z = translation.z + override->translation.z;
  }
  NuMtxTranslate(matrix, &translation);
  if ((joint->flags & 8) != 0) {
    NuMtxPreTranslate(matrix, &joint->pivot);
    negative_pivot.x = -joint->pivot.x;
    negative_pivot.y = -joint->pivot.y;
    negative_pivot.z = -joint->pivot.z;
    NuMtxTranslate(matrix, &negative_pivot);
    if (locator_translation != NULL) {
      NuVecMtxRotate(locator_translation, &joint->pivot, matrix);
      NuVecSub(locator_translation, locator_translation, &joint->pivot);
      locator_translation->z = (f32)(locator_translation->z * -1.0);
    }
  }
  Nu3dIncludesMtxFlipZ(matrix);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070ece0
void NuAnimCurve2SetApplyToJoint(DWA_CURVE_CELL *curves, i8 *formats,
                                 u8 node_flags, NUANIM_TIME2 *time,
                                 NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                 NUVEC *parent_scale, NUMTX *matrix,
                                 NUHGOBJ_JOINT_OVERRIDE *joint_override) {
  PCBuildLegacySkeletalJoint(curves, formats, node_flags, time, joint, scale,
                             parent_scale, matrix, joint_override, NULL, NULL);
}

// GLOBAL: LEGOBATMAN 0x029f3f04
extern i32 special_debug;

// 0x006fced0: empty, but called with arguments, so a variadic static.
static void NuDebugUnk006fced0(...) {}

struct Unk0070ed20Special { // size 0x50
  char pad0[0x44];
  char *name;
  char pad48[0x50 - 0x48];
};
struct Unk0070ed20Display { // size 0xd0
  char pad0[0xb4];
  char *name;
  char padb8[0xd0 - 0xb8];
};
struct Unk0070ed20List {
  char pad0[0x6c];
  i32 special_count;
  Unk0070ed20Display *specials;
};
struct Unk0070ed20Scene {
  char pad0[0x24];
  i32 special_count;
  Unk0070ed20Special *specials;
  char pad2c[0x110 - 0x2c];
  Unk0070ed20List *display_list;
};

// from saga-pc nu2api/nu3d_includes.cpp (NuSpecialList)
// FUNCTION: LEGOBATMAN 0x0070ed20
void FUN_0070ed20(Unk0070ed20Scene *scene) {
  Unk0070ed20Special *special;
  Unk0070ed20Display *display_special;
  i32 index;

  if (scene == NULL) {
    return;
  }
  special = scene->specials;
  for (index = 0; index < scene->special_count; ++index, ++special) {
    if (special_debug) {
      NuDebugUnk006fced0(index, special->name);
    }
  }
  if (scene->display_list != NULL) {
    display_special = scene->display_list->specials;
    for (index = 0; index < scene->display_list->special_count;
         ++index, ++display_special) {
      if (special_debug) {
        NuDebugUnk006fced0(index, display_special->name);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0072c750
void NuAnimDataChunkDestroy(NUANIMDATACHUNK *chunk) {
  int destroy_curves = chunk->shared_data == 0;

  for (int i = 0; i < chunk->curve_set_count; i++) {
    if (chunk->curve_sets[i] != 0) {
      NuAnimCurveSetDestroy(chunk->curve_sets[i], destroy_curves);
    }
  }

  if (chunk->curve_data != 0) {
    NuMemFreeFn(chunk->curve_data, __FILE__, 0x551);
  }
  if (chunk->shared_data != 0) {
    NuMemFreeFn(chunk->shared_data, __FILE__, 0x553);
  }
  if (chunk->curve_sets != 0) {
    NuMemFreeFn(chunk->curve_sets, __FILE__, 0x556);
  }
  NuMemFreeFn(chunk, __FILE__, 0x558);
}

void NuDisplayListUpdateSpecial(struct nuhspecial_s *special);

#define NUSPECIAL_LEGACY_OF(handle) ((NUSPECIAL_LEGACY *)(handle)->special)

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuspecial_legacy_s { // size 0x4c
  NUMTX matrix;                     // 0x00
  struct nuinstance_s *instance;    // 0x40
  char *name;                       // 0x44
  u32 flags;                        // 0x48
} NUSPECIAL_LEGACY;

void NuDisplayListBurstRndrSpecial(struct nuhspecial_s *handle, u32 count,
                                   struct numtx_s *matrices, i32 clip);

i32 NuRndrGobj(void *object, struct numtx_s *matrix);

struct SpecialEndInstance {
  char pad0[0x48];
  void *animation;
};
struct SpecialEndLegacy {
  char pad0[0x40];
  SpecialEndInstance *instance;
};
struct SpecialEndDisplay {
  char pad0[0xc4];
  void *instance_animation;
};
struct SpecialEndView {
  GScnEndFrameView *scene;
  SpecialEndLegacy *special;
  SpecialEndDisplay *display_special;
};

// FUNCTION: LEGOBATMAN 0x0072c7f0
f32 NuSpecialGetAnimEndFrame(SpecialEndView *special) {
  SpecialEndLegacy *legacy;
  SpecialEndDisplay *display;
  InstAnimEndFrameView *animation_instance;
  GScnEndFrameView *fallback_table;
  void *animation;
  void *animation_data;
  u32 animation_index;

  if (special == NULL || special->scene == NULL) {
    return 0.0f;
  }
  legacy = special->special;
  if (legacy != NULL) {
    animation = legacy->instance->animation;
  } else {
    display = special->display_special;
    if (display == NULL || display->instance_animation == (void *)-1 ||
        display->instance_animation == NULL) {
      return 0.0f;
    }
    animation = display->instance_animation;
  }
  if (animation == NULL) {
    return 0.0f;
  }

  animation_instance = (InstAnimEndFrameView *)animation;
  animation_data =
      special->scene
          ->instance_animation_data[animation_instance->animation_index];
  if (animation_data != NULL) {
    return NuAnimEndFrame_0070b990(animation_data);
  }

  animation_index = animation_instance->flags >> 22;
  if (animation_index == 0) {
    return 0.0f;
  }
  fallback_table = special->scene;
  if (fallback_table->end_frame_lookup == NULL) {
    return 0.0f;
  }
  return (f32)fallback_table->end_frame_lookup[animation_index - 1].end_frame;
}

static __declspec(noinline) void NuMtxCopyRaw(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

typedef void (*Unk0072d000RootFn)(NUMTX *matrix, void *data, NUVEC *values,
                                  NUVEC *out, NUVEC *translation, f32 blend);
// GLOBAL: LEGOBATMAN 0x02a10c68
extern NUVEC g_unk02a10c68[256];
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void *NuScratchAlloc128(i32 size);
void NuMtxPreScale(NUMTX *m, NUVEC *s);
void FUN_006fceb0(void);
NUVEC NuMtxGetScale(NUMTX *m);
void NuMtxToQuat(NUMTX *m, NUQUAT *out);
void NuQuatToMtx(NUQUAT *quat, NUMTX *out);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

// Stand-in for 0x006fd630 (lives in numainfilter_gen_unk.cpp): gives
// FUN_0072c870 its register convention.
static void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation) {
  __m128 q = _mm_load_ps(rotation);
  __m128 p = _mm_load_ps(parent);
  __m128 a = q;
  __m128 b;
  __m128 c;
  __m128 d;
  __m128 lo0;
  __m128 lo1;
  __m128 hi1;
  __m128 sum;
  q = _mm_shuffle_ps(q, q, 0x1b);
  b = q;
  q = _mm_shuffle_ps(q, q, 0xb1);
  c = q;
  a = _mm_sub_ps(_mm_setzero_ps(), _mm_mul_ps(a, p));
  b = _mm_mul_ps(b, p);
  c = _mm_mul_ps(c, p);
  q = _mm_shuffle_ps(q, q, 0x1b);
  d = _mm_mul_ps(q, p);
  c = _mm_shuffle_ps(c, c, 0x36);
  d = _mm_shuffle_ps(d, d, 0x6c);
  b = _mm_shuffle_ps(b, b, 0xb4);
  lo0 = _mm_unpacklo_ps(d, a);
  d = _mm_unpackhi_ps(d, a);
  lo1 = _mm_unpacklo_ps(b, c);
  hi1 = _mm_unpackhi_ps(b, c);
  sum = _mm_add_ps(_mm_add_ps(_mm_movelh_ps(lo1, lo0), _mm_movehl_ps(lo0, lo1)),
                   _mm_movelh_ps(hi1, d));
  _mm_store_ps(out, _mm_sub_ps(sum, _mm_movehl_ps(d, hi1)));
}

static __forceinline void NuMtxMirrorZ(NUMTX *matrix) {
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuAnimBuffEvaluate_3_QuatB)
// STUB: LEGOBATMAN 0x0072c870
void FUN_0072c870(NUMTX *base, ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object,
                  NUMTX *matrices, Unk0072d000RootFn root_fn,
                  NUVEC *root_translation, void *root_data) {
  void *callback_data[256];
  __declspec(align(16)) NUQUAT identity;
  NUQUAT *quaternions;
  NUQUAT *rotation;
  NUVEC *scales;
  NUVEC *scale;
  NUVEC *parent_scale;
  NUVEC *root_scale;
  NUVEC root_values;
  NUVEC *root_unscaled = NULL;
  void *block;
  ANI3_JOINT *joint;
  NUHGOBJ_EVAL_JOINT *nodes;
  NUMTX *matrix;
  i32 count;
  i32 index;
  i32 parent;
  u8 flags;
  u8 *joint_flags;

  count = buffer->joint_count;
  if (count > object->joint_count) {
    count = object->joint_count;
  }
  block = NuScratchAlloc128((count + 2) * sizeof(NUQUAT));
  scales = (NUVEC *)NuScratchAlloc32((count + 2) * sizeof(NUVEC));
  if (block == NULL || scales == NULL) {
    FUN_006fceb0();
  }
  rotation = quaternions = (NUQUAT *)(((u32)block + 15) & ~15);
  identity.x = identity.y = identity.z = 0.0f;
  identity.w = 1.0f;
  if (g_unk029f3ef0 != NULL && g_unk029f3ef4 != NULL) {
    memset(callback_data, 0, object->joint_count * sizeof(void *));
    for (index = 0; g_unk029f3ef0[index] != NULL; ++index) {
      if (g_unk029f3ef4[index] >= 0 &&
          g_unk029f3ef4[index] < object->joint_override_map_count) {
        parent = object->joint_override_map[g_unk029f3ef4[index]];
        if (parent != 255) {
          callback_data[parent] = g_unk029f3ef0[index];
        }
      }
    }
  }
  root_scale = &scales[count];
  if (base != NULL) {
    *root_scale = NuMtxGetScale(base);
    NuMtxToQuat(base, &quaternions[count]);
  } else {
    root_scale->x = root_scale->y = root_scale->z = 1.0f;
    quaternions[count] = identity;
  }
  joint = buffer->joints;
  root_values.x = root_values.y = root_values.z = 0.0f;
  nodes = object->joints;
  joint_flags = buffer->joint_flags;
  matrix = matrices;
  scale = scales;
  for (index = 0; index < count;
       ++index, ++rotation, ++nodes, ++joint, ++matrix, ++scale) {
    parent = nodes->parent_index;
    flags = *joint_flags++;
    if ((flags & 1) != 0) {
      *rotation = *(NUQUAT *)&joint->rotation;
    } else {
      *rotation = identity;
    }
    if (parent != 255) {
      NuQuatMulAligned((f32 *)rotation, (f32 *)&quaternions[parent],
                       (f32 *)rotation);
      parent_scale = &scales[parent];
    } else {
      parent_scale = root_scale;
    }
    NuQuatToMtx(rotation, matrix);
    if ((flags & 0x10) != 0) {
      if ((flags & 8) != 0) {
        scale->x = joint->scale.x;
        scale->y = joint->scale.y;
        scale->z = joint->scale.z;
        if (root_unscaled != NULL) {
          scale->x *= root_unscaled->x;
          scale->y = root_unscaled->y * scale->y;
          scale->z = root_unscaled->z * scale->z;
        }
      } else {
        *scale = *root_scale;
      }
    } else {
      if ((flags & 8) != 0) {
        scale->x = joint->scale.x * parent_scale->x;
        scale->y = parent_scale->y * joint->scale.y;
        scale->z = parent_scale->z * joint->scale.z;
      } else {
        *scale = *parent_scale;
      }
    }
    if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f) {
      NuMtxPreScaleVU0(matrix, scale);
    }
    if ((flags & 2) != 0) {
      root_values.x = joint->translation.x;
      root_values.y = joint->translation.y;
      root_values.z = -joint->translation.z;
      if (parent != 255) {
        NuVecMtxTransform((NUVEC *)&matrix->m30, (NUVEC *)&joint->translation,
                          &matrices[parent]);
      } else if (base != NULL) {
        NuVecMtxTransform((NUVEC *)&matrix->m30, (NUVEC *)&joint->translation,
                          base);
      } else {
        *(NUVEC *)&matrix->m30 = *(NUVEC *)&joint->translation;
      }
    } else if (parent != 255) {
      matrix->m30 = matrices[parent].m30;
      matrix->m31 = matrices[parent].m31;
      matrix->m32 = matrices[parent].m32;
      matrix->m33 = matrices[parent].m33;
    } else if (base != NULL) {
      matrix->m30 = base->m30;
      matrix->m31 = base->m31;
      matrix->m32 = base->m32;
      matrix->m33 = base->m33;
    }
    if (parent == 255) {
      if (root_fn != NULL) {
        root_fn(matrix, root_data, &root_values, &root_values, root_translation,
                0.0f);
        root_fn = NULL;
      }
      if ((flags & 0x40) != 0) {
        root_unscaled = scale;
        *root_scale = *scale;
      }
    }
    if (g_unk029f3eec != NULL && callback_data[index] != NULL) {
      NuMtxMirrorZ(matrix);
      g_unk029f3eec(matrix, callback_data[index], rotation);
      NuMtxMirrorZ(matrix);
      NuMtxToQuat(matrix, rotation);
    }
  }
  matrix -= count;
  for (index = 0; index < count; ++index, ++matrix) {
    NuMtxMirrorZ(matrix);
  }
  for (; index < object->joint_count; ++index, ++matrix) {
    matrix->m00 = vumtx_identity.m00;
    matrix->m01 = vumtx_identity.m01;
    matrix->m02 = vumtx_identity.m02;
    matrix->m03 = vumtx_identity.m03;
    matrix->m10 = vumtx_identity.m10;
    matrix->m11 = vumtx_identity.m11;
    matrix->m12 = vumtx_identity.m12;
    matrix->m13 = vumtx_identity.m13;
    matrix->m20 = vumtx_identity.m20;
    matrix->m21 = vumtx_identity.m21;
    matrix->m22 = vumtx_identity.m22;
    matrix->m23 = vumtx_identity.m23;
    matrix->m30 = vumtx_identity.m30;
    matrix->m31 = vumtx_identity.m31;
    matrix->m32 = vumtx_identity.m32;
    matrix->m33 = vumtx_identity.m33;
  }
  g_unk029f3eec = NULL;
  g_unk029f3ef0 = NULL;
  g_unk029f3ef4 = NULL;
  NuScratchRelease();
  NuScratchRelease();
}

// from saga-pc nu2api/nu3d_includes.cpp (NuAnimBuffEvaluate_3)
// FUNCTION: LEGOBATMAN 0x0072d000
void FUN_0072d000(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, NUMTX *matrices,
                  Unk0072d000RootFn root_fn, NUVEC *root_translation,
                  void *root_data) {
  void *callback_data[256];
  ANI3_BUFFER *current;
  ANI3_JOINT *joint;
  NUHGOBJ_EVAL_JOINT *hierarchy_joint;
  NUVEC *scale;
  NUVEC *parent_scale;
  NUVEC inverse;
  NUVEC translation;
  NUVEC root_values;
  NUVEC rotation;
  NUANGVEC angles;
  NUMTX *matrix;
  i32 index;
  i32 count;
  i32 parent;
  u8 flags;
  u8 *joint_flags;
  ANI3_BUFFER *requested = buffer;

  current = buffer != NULL ? buffer : (ANI3_BUFFER *)globalbuffer;
  if (current->use_quaternions != 0) {
    FUN_0072c870(NULL, current, object, matrices, root_fn, root_translation,
                 root_data);
    return;
  }
  if (g_unk029f3ef0 != NULL && g_unk029f3ef4 != NULL) {
    memset(callback_data, 0, object->joint_count * sizeof(void *));
    for (index = 0; g_unk029f3ef0[index] != NULL; ++index) {
      if (g_unk029f3ef4[index] >= 0 &&
          g_unk029f3ef4[index] < object->joint_override_map_count) {
        parent = object->joint_override_map[g_unk029f3ef4[index]];
        if (parent != 255) {
          callback_data[parent] = g_unk029f3ef0[index];
        }
      }
    }
  }
  g_unk02a10c68[255].x = g_unk02a10c68[255].y = g_unk02a10c68[255].z = 1.0f;
  matrix = matrices;
  hierarchy_joint = object->joints;
  joint = current->joints;
  count = requested->joint_count;
  if (count > object->joint_count) {
    count = object->joint_count;
  }
  root_values.x = root_values.y = root_values.z = 0.0f;
  joint_flags = current->joint_flags;
  scale = g_unk02a10c68;
  for (index = 0; index < count;
       ++index, ++matrix, ++joint, ++scale, ++hierarchy_joint) {
    parent = hierarchy_joint->parent_index;
    flags = *joint_flags++;
    if ((flags & 1) != 0) {
      rotation.x = joint->rotation.x;
      rotation.y = joint->rotation.y;
      rotation.z = joint->rotation.z;
      angles.x = (i32)(rotation.x * 10430.3779296875);
      angles.y = (i32)(rotation.y * 10430.3779296875);
      angles.z = (i32)(rotation.z * 10430.3779296875);
      NuMtxSetRotateXYZVU0(matrix, &angles);
      if ((flags & 0x20) != 0) {
        NuMtxMulRVU0(matrix, matrix, &hierarchy_joint->bind_matrix);
      }
    } else {
      if ((flags & 0x20) != 0) {
        NuMtxCopyRaw((f32 *)matrix, (f32 *)&hierarchy_joint->bind_matrix);
      } else {
        NuMtxCopyRaw((f32 *)matrix, (f32 *)&vumtx_identity);
      }
    }
    if ((flags & 8) != 0) {
      scale->x = joint->scale.x;
      scale->y = joint->scale.y;
      scale->z = joint->scale.z;
      NuMtxPreScaleVU0(matrix, scale);
      parent_scale = &g_unk02a10c68[parent];
      scale->x = parent_scale->x * scale->x;
      scale->y = parent_scale->y * scale->y;
      scale->z = parent_scale->z * scale->z;
    } else {
      *scale = g_unk02a10c68[object->joints[index].parent_index];
    }
    if ((flags & 0x10) != 0) {
      parent_scale = &g_unk02a10c68[parent];
      if (parent_scale->x != 0.0f && parent_scale->y != 0.0f &&
          parent_scale->z != 0.0f) {
        f32 sx = parent_scale->x;
        inverse.x = 1.0f / sx;
        inverse.y = 1.0f / parent_scale->y;
        inverse.z = 1.0f / parent_scale->z;
        scale->x *= inverse.x;
        scale->y *= inverse.y;
        scale->z *= inverse.z;
      } else {
        inverse.x = inverse.y = inverse.z = 0.0f;
        scale->x = scale->y = scale->z = 0.0f;
      }
      NuMtxScaleVU0(matrix, &inverse);
    }
    if ((flags & 2) != 0) {
      translation.x = joint->translation.x;
      translation.y = joint->translation.y;
      translation.z = joint->translation.z;
      root_values.x = translation.x;
      root_values.y = translation.y;
      root_values.z = -translation.z;
      NuMtxTranslate(matrix, &translation);
    }
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    if (root_fn != NULL) {
      root_fn(matrix, root_data, &root_values, &root_values, root_translation,
              0.0f);
      root_fn = NULL;
    }
    if (parent == 255) {
      if ((flags & 0x40) != 0) {
        scale->x = scale->y = scale->z = 1.0f;
      }
    } else {
      NuMtxMulVU0(matrix, matrix, &matrices[parent]);
    }
    if (g_unk029f3eec != NULL && callback_data[index] != NULL) {
      g_unk029f3eec(matrix, callback_data[index], NULL);
    }
  }
  for (; index < object->joint_count; ++index, ++matrix) {
    matrix->m00 = vumtx_identity.m00;
    matrix->m01 = vumtx_identity.m01;
    matrix->m02 = vumtx_identity.m02;
    matrix->m03 = vumtx_identity.m03;
    matrix->m10 = vumtx_identity.m10;
    matrix->m11 = vumtx_identity.m11;
    matrix->m12 = vumtx_identity.m12;
    matrix->m13 = vumtx_identity.m13;
    matrix->m20 = vumtx_identity.m20;
    matrix->m21 = vumtx_identity.m21;
    matrix->m22 = vumtx_identity.m22;
    matrix->m23 = vumtx_identity.m23;
    matrix->m30 = vumtx_identity.m30;
    matrix->m31 = vumtx_identity.m31;
    matrix->m32 = vumtx_identity.m32;
    matrix->m33 = vumtx_identity.m33;
  }
  g_unk029f3eec = NULL;
  g_unk029f3ef0 = NULL;
  g_unk029f3ef4 = NULL;
}

// FUNCTION: LEGOBATMAN 0x0072d530
void FUN_0072d530(ANI3_BUFFER *buffer, ANI3_PLAYHEADER *anim, f32 frame,
                  i32 blend_anim, f32 blend, i32 first_joint, void *object,
                  ANI3_JOINT *out) {
  i32 count;
  NUHGOBJ_EVAL *eval = (NUHGOBJ_EVAL *)object;
  if (buffer == NULL) {
    buffer = (ANI3_BUFFER *)globalbuffer;
  }
  buffer->joint_count = anim->node_count;
  if (first_joint != 0) {
    count = findrange(eval, first_joint) + 1;
  } else {
    count = eval->joint_count;
  }
  count -= first_joint;
  if (blend_anim != 0) {
    FUN_0070c860(anim, frame - 1.0f, buffer, count, first_joint, eval);
    if (out != NULL) {
      out->translation.x = buffer->joints->translation.x;
      out->translation.y = buffer->joints->translation.y;
      out->translation.z = -buffer->joints->translation.z;
      out->rotation.x = buffer->joints->rotation.x;
      out->rotation.y = buffer->joints->rotation.y;
      out->rotation.z = buffer->joints->rotation.z;
      out->scale.x = buffer->joints->scale.x;
      out->scale.y = buffer->joints->scale.y;
      out->scale.z = buffer->joints->scale.z;
    }
  } else {
    FUN_0070d900(anim, frame - 1.0f, buffer, blend, count, first_joint,
                 (f32 *)out, eval);
  }
}

struct Unk0072d640Anim {
  char pad0[0x34];
  unsigned char *node_flags;
};
struct Unk0072d640Vals {
  f32 translation[3];
  f32 rot[3];
  NUVEC scale;
};
struct Unk0072d640Ang {
  i32 x, y, z;
};
void NuMtxSetRotateXYZUnk(numtx_s *m, Unk0072d640Ang *a);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);

// FUNCTION: LEGOBATMAN 0x0072d640
void FUN_0072d640(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix) {
  Unk0072d640Ang angles;
  u32 flags = anim->node_flags[node];
  Unk0072d640Vals *values =
      (Unk0072d640Vals *)((GlobalBufView *)globalbuffer)->animation_values;
  ANI_Ani3ExtractAllNodeCurves((ANI3_PLAYHEADER *)anim, frame - 1.0,
                               (f32 *)values, node, 0);
  if (flags & 1) {
    angles.x = (i32)(i64)(values->rot[0] * 10430.3779296875);
    angles.y = (i32)(i64)(values->rot[1] * 10430.3779296875);
    angles.z = (i32)(i64)(values->rot[2] * 10430.3779296875);
    NuMtxSetRotateXYZUnk(matrix, &angles);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if (flags & 8) {
    NuMtxPreScale(matrix, &values->scale);
  }
  NuMtxTranslate(matrix, (nuvec_s *)values);
  Nu3dIncludesMtxFlipZ(matrix);
}

// Local view of the material at its used offsets.
struct Mtl727b60 {
  u16 in_use : 1;
  u16 unk_bit1 : 1;
  u16 flag_04 : 1;
  u16 unk_bit3 : 1;
  u16 sort_layer : 8;
  u16 unk_bits12 : 4;
  char pad0[0x30 - 2];
  Mtl727b60 *next;
  char pad1[0x3c - 0x34];
  void *display_list;
  union {
    u32 word;
    struct {
      u32 alpha_mode : 4;
    } attribs;
  };
  u32 word2;
  char pad2[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b;
  char pad3[0x70 - 0x60];
  f32 opacity;
  i16 texture_id;
  char pad4[0x1f0 - 0x76];
  u32 flags1f0_lo : 18;
  u32 is_2d : 1;
  u32 flags1f0_hi : 13;
  char pad5[0x2c0 - 0x1f4];
  u16 version;
  u16 pad6;
};

extern "C" void NuMtlUpdatePS(Mtl727b60 *material);

static inline void NuMtlUpdate(Mtl727b60 *material) {
  NuMtlUpdatePS(material);
  ++material->version;
}

struct Unk0072d730Clip {
  i32 material_count;
  i32 *material_ids;
};
struct Unk0072d730Display {
  char pad0[0xb0];
  Unk0072d730Clip *clip_objects;
};
struct Unk0072d730List {
  char pad0[0x50];
  Mtl727b60 **display_materials;
};
struct Unk0072d730Scene {
  char pad0[0x110];
  Unk0072d730List *display_list;
};
struct Unk0072d730Handle {
  Unk0072d730Scene *scene;
  void *special;
  Unk0072d730Display *display_special;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072d730
i32 NuSpecialSetAlphaBlend(Unk0072d730Handle *special) {
  i32 found = 0;
  if (special->scene == NULL) {
    return 0;
  }
  Unk0072d730List *list = special->scene->display_list;
  Unk0072d730Display *display = special->display_special;
  Unk0072d730Clip *clip = display->clip_objects;
  for (i32 i = 0; i < clip->material_count; ++i) {
    Mtl727b60 *material = list->display_materials[clip->material_ids[i]];
    if (material == NULL) {
      break;
    }
    found = 1;
    for (; material != NULL; material = material->next) {
      material->attribs.alpha_mode = 1;
      NuMtlUpdate(material);
    }
  }
  return found;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072d7c0
void NuSpecialBurstDrawAt(nuhspecial_s *special, u32 count, NUMTX *matrices,
                          i32 clip) {
  NUSPECIAL_LEGACY *runtime;
  nuhspecial_s *handle = special;
  if (handle == NULL || handle->scene == NULL) {
    return;
  }

  runtime = NUSPECIAL_LEGACY_OF(handle);
  if (runtime != NULL && runtime->instance != NULL) {
    /* Legacy specials draw their scene object once per matrix. */
    void *object = handle->scene->objects[runtime->instance->object_index];
    i32 i;
    for (i = 0; i < (i32)count; ++i) {
      NuRndrGobj(object, &matrices[i]);
    }
    return;
  }
  if (handle->display_special == NULL) {
    return;
  }
  NuDisplayListBurstRndrSpecial(special, count, matrices, clip);
}

struct SetMtxM {
  f32 m[16];
};
struct SetMtxList {
  char p[0x76];
  u8 vis;
};
struct SetMtxScene {
  char p[0x110];
  SetMtxList *display_list;
};
struct SetMtxLegacy {
  char p[0x40];
  SetMtxM *matrix;
};
struct SetMtxDisplay {
  char p[0x40];
  SetMtxM draw_matrix;
  char p2[0xb8 - 0x80];
  u32 flags;
};
struct SetMtxSpecial {
  SetMtxScene *scene;
  SetMtxLegacy *special;
  SetMtxDisplay *display_special;
};

// FUNCTION: LEGOBATMAN 0x0072d820
void NuSpecialSetDrawMtx(SetMtxSpecial *special, SetMtxM *matrix) {
  SetMtxLegacy *legacy;
  SetMtxDisplay *display;
  SetMtxList *display_list;

  if (special == NULL || special->scene == NULL) {
    return;
  }
  legacy = special->special;
  if (legacy != NULL) {
    *legacy->matrix = *matrix;
    return;
  }
  display = special->display_special;
  display->draw_matrix = *matrix;
  display_list = special->scene->display_list;
  if ((display_list->vis & 1) != 0) {
    NuDisplayListUpdateSpecial((struct nuhspecial_s *)special);
    special->display_special->flags |= 0x400;
  }
}

struct SetPosInstance {
  char pad0[0x30];
  f32 x, y, z;
};
struct SetPosLegacy {
  char pad0[0x40];
  SetPosInstance *instance;
};
struct SetPosDisplay {
  char pad0[0x70];
  f32 x, y, z;
  char pad1[0xb8 - 0x7c];
  u32 flags;
};
struct SetPosList {
  char pad0[0x76];
  u8 vis;
};
struct SetPosScene {
  char pad0[0x110];
  SetPosList *display_list;
};
struct SetPosSpecial {
  SetPosScene *scene;
  SetPosLegacy *special;
  SetPosDisplay *display_special;
};

// FUNCTION: LEGOBATMAN 0x0072d880
void NuSpecialSetDrawPos(SetPosSpecial *special, f32 *position) {
  SetPosList *display_list;
  if (special == NULL || special->scene == NULL) {
    return;
  }
  if (special->special != NULL) {
    special->special->instance->x = position[0];
    special->special->instance->y = position[1];
    special->special->instance->z = position[2];
  } else {
    special->display_special->x = position[0];
    special->display_special->y = position[1];
    special->display_special->z = position[2];
    display_list = special->scene->display_list;
    if ((display_list->vis & 1) != 0) {
      NuDisplayListUpdateSpecial((struct nuhspecial_s *)special);
      special->display_special->flags |= 0x400;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072d910
void NuSpecialUpdate(nuhspecial_s *special) {
  if (special == NULL || special->display_special == NULL ||
      special->scene == NULL) {
    return;
  }
  if (special->scene->display_list == NULL ||
      (special->scene->display_list->instance_visibility_enabled & 1) == 0) {
    return;
  }
  special->display_special->flags |= 0x400;
  NuDisplayListUpdateSpecial(special);
}

struct vufnt_s;
typedef struct vufnt_s VUFNT;

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);

struct QFntGlyphView {
  u32 a;
  u32 b;
  f32 width;
};
struct QFntView {
  u8 pad0[0x10];
  i32 count;
  f32 height;
  u8 pad18[0x2c - 0x18];
  f32 *scale_x;
  f32 *scale_y;
  QFntGlyphView *glyphs;
  void *unicode_map;
};
u16 UnicodeToIndexFast(void *map, i32 count, u16 unicode);
void NuQFntSetScale2d(VUFNT *font, f32 x_scale, f32 y_scale);
extern u32 g_unk029f3f38;
extern QFntView *g_unk029f3f30;

static inline u16 QFntEncodeM(QFntView *font) {
  if (font == NULL) {
    font = g_unk029f3f30;
  }
  if (font == NULL) {
    return 0xffff;
  }
  return UnicodeToIndexFast(font->unicode_map, font->count, 'M');
}

struct QFntDestroyView {
  char pad0[6];
  u8 flags;
  char pad1[0x39];
  char *material;
};
void NuMtlDestroy(void *material);
void NuTexDestroy(int);

// FUNCTION: LEGOBATMAN 0x0072d950
void NuQFntDestroy(VUFNT *fontp) {
  QFntDestroyView *font = (QFntDestroyView *)fontp;
  if (font != NULL) {
    i32 texture_id = *(i16 *)(font->material + 0x74);
    NuMtlDestroy(font->material);
    if ((font->flags & 1) == 0) {
      NuTexDestroy(texture_id);
    }
  }
}

struct QFntLoadResult {
  char pad0[0x24];
  f32 scale;
};
extern char g_unk009a2490[];
QFntLoadResult *FUN_0072db00(const char **path, i32 a, i32 b);

extern "C" void *NuPtrBlockFix(void *block);
i32 NuTexCreateNative(void *tex);
QFntLoadResult *FUN_0072d980(void *a, i32 b, i32 c, i32 d, void *e, i32 f);

extern Mtl727b60 *g_unk029ee864;
extern i32 g_unk029f189c;
extern i32 g_unk029f45f4;
extern i32 g_unk029f44ac;
extern Mtl727b60 **g_unk029f44b0;
struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
extern "C" void NuMtlUpdatePS(Mtl727b60 *material);
void FUN_006fceb0(void);

static void NuErrorUnk006fceb0(...) {}
void Unk_HookUser_006fceb0_0072d980(void *p) { NuErrorUnk006fceb0(p); }

// Stand-in for 0x00727b60 (lives in numtl_unk.cpp): gives the callers here its
// register convention (count in ecx, plane in eax).
static __declspec(noinline) Mtl727b60 *FUN_00727b60(i32 is_3d, i32 count,
                                                    u32 plane) {
  Mtl727b60 *m = NULL;
  Mtl727b60 *prev = NULL;
  i32 i;
  if (count > 0) {
    i32 planebits = (plane & 0xff) << 4;
    i32 n = count;
    do {
      u8 *p = NULL;
      u8 *q = (u8 *)g_unk029ee864;
      for (i = 0; i < g_unk029f189c; i++) {
        if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
          p = (u8 *)g_unk029ee864 + i * 0x2c4;
          break;
        }
        q += 0x2c4;
      }
      if (p == NULL) {
        NuErrorUnk006fceb0();
      }
      m = (Mtl727b60 *)p;
      memset(p, 0, 0x2c4);
      *(f32 *)(p + 0x54) = 1.0f;
      *(f32 *)(p + 0x58) = 1.0f;
      *(f32 *)(p + 0x5c) = 1.0f;
      *(f32 *)(p + 0x70) = 1.0f;
      *(u32 *)(p + 0x44) |= 0x10;
      *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
      *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
      if (is_3d != 0) {
        NuThreadCriticalSectionBegin(g_unk029f45f4);
        if (g_unk029f44ac == 0x80) {
          NuErrorUnk006fceb0();
        } else {
          g_unk029f44b0[g_unk029f44ac] = m;
          g_unk029f44ac++;
          NuThreadCriticalSectionEnd(g_unk029f45f4);
        }
      } else {
        *(u32 *)(p + 0x44) |= 0x800000;
      }
      m->is_2d = is_3d == 0;
      *(Mtl727b60 **)(p + 0x30) = prev;
      prev = m;
    } while (--n != 0);
  }
  NuMtlCreatePS((NUMTL_PS *)m, is_3d);
  return m;
}

struct QDesc {
  u32 flags;
  i32 diffuse_map_ids[1];
  char pad2[0x14 - 8];
  u32 diffuse_colours[1];
  char pad3[0x24 - 0x18];
  f32 default_scale;
  char pad4[0x13c - 0x28];
  u32 vertex_format;
  char pad5[0x1b8 - 0x140];
  u32 layer_flags;
  char pad6[0x208 - 0x1bc];
};
struct NUQFNT_RENDER_DATA {
  u32 colour;
  char pad0[0x50 - 4];
  f32 x_scale;
  f32 y_scale;
};
struct QFntW {
  char pad0[0x2c];
  f32 *x_scale;
  f32 *y_scale;
  char pad1[0x3c - 0x34];
  void *hdr;
  Mtl727b60 *material;
  u32 *color_abgr;
  NUQFNT_RENDER_DATA *platform_data;
};
struct QBuffer {
  u32 addr;
};
struct MtlColourView;
struct MtlShaderDescBlob;
void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);

// FUNCTION: LEGOBATMAN 0x0072d980
QFntLoadResult *FUN_0072d980(void *font, i32 texture_id, i32 flags, i32 plane,
                             void *buffer_in, i32 end) {
  QDesc description;
  QFntW *reader = (QFntW *)font;
  NUQFNT_RENDER_DATA *platform;
  QBuffer *buffer = (QBuffer *)buffer_in;
  reader->material = FUN_00727b60(0, 1, numtl_renderplane);
  reader->material->diffuse_r = 1.0f;
  reader->material->diffuse_g = 1.0f;
  reader->material->diffuse_b = 1.0f;
  reader->material->word = (reader->material->word & ~0x1000U) | 0x2000U;
  reader->material->word |= 0xc000U;
  reader->material->opacity = 1.0f;
  reader->material->word = (reader->material->word & ~14U) | 1U;
  reader->material->word |= 0x40000U;
  reader->material->texture_id = (i16)texture_id;
  reader->material->word = (reader->material->word & ~0x200U) | 0x100U;
  reader->material->word = (reader->material->word & ~0x800U) | 0x400U;
  memset(&description, 0, sizeof(description));
  description.default_scale = 1.0f;
  description.layer_flags |= 0x1000;
  description.flags = 0x1000;
  description.diffuse_map_ids[0] = texture_id;
  description.diffuse_colours[0] = 0xffffffff;
  description.vertex_format = (description.vertex_format & ~0x3000U) | 0x40901U;
  NuMtlSetShaderDesc((MtlColourView *)reader->material,
                     (MtlShaderDescBlob *)&description);
  NuMtlUpdate(reader->material);
  platform = (NUQFNT_RENDER_DATA *)((buffer->addr + 15) & ~15U);
  reader->platform_data = platform;
  buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(*platform);
  platform = reader->platform_data;
  reader->x_scale = &platform->x_scale;
  reader->y_scale = &platform->y_scale;
  reader->color_abgr = &platform->colour;
  reader->hdr = NULL;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0072db00
__declspec(noinline) QFntLoadResult *FUN_0072db00(const char **path, i32 a,
                                                  i32 b) {
  if (*path == NULL) {
    return NULL;
  }
  i32 *blk = (i32 *)NuPtrBlockFix((void *)*path);
  QFntLoadResult *font = (QFntLoadResult *)blk[0];
  i32 v = blk[1];
  char **pp = (char **)a;
  char *tex = *pp;
  *pp = tex + 0x80;
  *(i32 *)(tex + 0x74) = v;
  *(i32 *)(tex + 0x78) = 0x200000;
  i32 id = NuTexCreateNative((void *)tex);
  FUN_0072d980(font, id, 4, 0, pp, b);
  return font;
}

extern "C" i64 NuFileOpenSize(i32 id);
// Stand-in for 0x006fcec0 (lives in numainfilter_gen_unk.cpp): an empty
// report hook that clobbers nothing, so FUN_0072db50 keeps eax across it.
static void Unk_006fcec0(...) {}

void Unk_HookUser_006fcec0(void *p) { Unk_006fcec0(p); }

// FUNCTION: LEGOBATMAN 0x0072db50
QFntLoadResult *FUN_0072db50(char *name, u32 *cursor, u32 limit) {
  char path[0x404];
  if (!NuStrFixExtPlatform(path, name, "fnt", 0x400, "pc")) {
    Unk_006fcec0();
    return 0;
  }
  if (*cursor < limit && *cursor != 0 && limit != 0) {
    i32 file = NuFileOpen(path, 0);
    if (file == 0)
      return 0;
    u32 size = (u32)NuFileOpenSize(file);
    u32 old = *cursor;
    *cursor = (old + 0x1f) & 0xffffffe0;
    const char *buf = (const char *)*cursor;
    *cursor += size;
    if (*cursor > limit) {
      *cursor = old;
      return 0;
    }
    NuFileRead(file, (void *)buf, size);
    NuFileClose(file);
    return FUN_0072db00(&buf, (i32)cursor, limit);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0072dc80
void FUN_0072dc80(i32 a, i32 b) {
  const char *path = g_unk009a2490;
  QFntLoadResult *font = FUN_0072db00(&path, a, b);
  *(QFntLoadResult **)&g_unk029f3f30 = font;
  if (font != NULL) {
    font->scale = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0072dcb0
void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height) {
  u16 glyph_index;
  f32 x_scale;
  f32 y_scale;
  QFntView *font = (QFntView *)fontp;
  if (font == NULL) {
    font = g_unk029f3f30;
  }
  if (font == NULL) {
    return;
  }
  glyph_index = QFntEncodeM(font);
  if (glyph_index != 0xffff) {
    x_scale = (f32)(width * 7.0 / font->glyphs[glyph_index].width);
    y_scale = (f32)(height * 18.0 / font->height);
  } else {
    y_scale = (f32)(height * 18.0 / font->height);
    x_scale = y_scale / height;
  }
  *font->scale_x = x_scale;
  if (g_unk029f3f38 & 4) {
    *font->scale_y = y_scale;
  } else {
    *font->scale_y = (f32)(y_scale * 0.5);
  }
  NuQFntSetScale2d((VUFNT *)font, x_scale, y_scale);
}

// FUNCTION: LEGOBATMAN 0x0072dd90
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z) {
  void *stream;
  if (font == NULL) {
    font = system_qfont;
    if (font == NULL) {
      return;
    }
  }
  if (NuQFntMode & 2) {
    stream = NULL;
  } else {
    stream = (char *)*(void **)((char *)font + 0x40) + 4;
  }
  NuQFntMoveRS(stream, font, x, y, z);
}

void NuVpGetPosition2(f32 *x, f32 *y);

extern u32 g_unk029f2b38;
extern i32 g_unk029f2b3c;
extern f32 g_unk029f2b40;
extern f32 g_unk029f2b44;
extern f32 g_unk029f2b48;
extern f32 g_unk029f2b4c;
extern f32 g_unk029f2b50;
extern i32 g_unk029e3ae8;
extern i32 g_unk029e3aec;
extern i32 g_unk029f3f74;
extern i32 g_unk029f3f78;
extern i32 g_unk009a1e40;
extern i32 g_unk009a1e44;

struct QfMtl {
  char pad0[0x40];
  u32 word;
  u32 word2;
  char pad1[0x74 - 0x48];
  i16 texture_id;
  i16 sort_priority;
  char pad2[0x2c0 - 0x78];
  u16 count;
  char pad3[2];
};
struct QfGlyph {
  f32 u0, v0, u1, v1;
  u32 unk;
};
struct QfLegacy {
  char pad0[0xc];
  i16 height;
  char pad1[6];
  i16 baseline;
  i16 ic_gap;
  QfMtl *material;
  i32 glyph_count;
  u8 character_map[256];
  QfGlyph glyphs[256];
};
struct QfRender {
  u32 colour;
  f32 x, y, z;
  char pad[0x40];
  f32 x_scale, y_scale;
};
struct QfDim {
  i32 width;
  i32 height;
};
struct QfVucharidx {
  u16 unicode;
  u16 index;
};
struct QfVufntChar {
  f32 x, y, width;
};
struct QfVufnt {
  u8 unknown_0000[6];
  u16 flags;
  i32 size;
  i32 glyph_count;
  i32 unicode_count;
  f32 height;
  f32 baseline;
  f32 space_width;
  i32 mode;
  f32 ic_gap;
  void *legacy_font;
  f32 *x_scale;
  f32 *y_scale;
  QfVufntChar *glyphs;
  QfVucharidx *unicode_map;
  void *hdr;
  QfMtl *material;
  u32 *color_abgr;
  QfRender *platform_data;
};
extern QfDim **g_unk029f1884;
void Unk_006f01e0(QfMtl *mtl, i32 plane);
void _NuMtlUpdatePS(QfMtl *mtl);
extern "C" void *FUN_0073cb80(void *p, int v, u32 n);

// FUNCTION: LEGOBATMAN 0x0072dde0
QfVufnt *NuQFntCreate(QfLegacy *font, i32 flags, i32 options, VARIPTR *buffer,
                      VARIPTR *end) {
  i32 sort_priority = options >> 16;
  options &= 0xffff;
  f32 width = (f32)g_unk029f1884[font->material->texture_id - 1]->width;
  f32 height = (f32)g_unk029f1884[font->material->texture_id - 1]->height;
  QfVufnt *result = (QfVufnt *)((buffer->addr + 15) & ~15U);
  i32 i;
  i32 index;
  buffer->addr =
      ((buffer->addr + 15) & ~15U) + sizeof(*result) + sizeof(QfRender);
  FUN_0073cb80(result, 0, sizeof(*result) + sizeof(QfRender));
  result->platform_data = (QfRender *)(result + 1);
  result->glyph_count = font->glyph_count;
  result->legacy_font = font;
  result->height = font->height;
  result->baseline = font->baseline;
  result->ic_gap = font->ic_gap;
  result->space_width = font->glyphs[0].u1 * width - font->glyphs[0].u0 * width;
  result->hdr = buffer->void_ptr;
  *buffer->f32_ptr = result->ic_gap;
  buffer->addr += 4;
  *buffer->f32_ptr = result->height;
  buffer->addr += 4;
  *buffer->f32_ptr = 1.0f / width;
  buffer->addr += 4;
  *buffer->f32_ptr = 1.0f / height;
  buffer->addr += 4;
  *(i32 *)buffer->void_ptr = 0;
  buffer->addr += 4;
  *(i32 *)buffer->void_ptr = 0;
  buffer->addr += 4;
  *buffer->f32_ptr = result->space_width;
  buffer->addr += 4;
  *(i32 *)buffer->void_ptr = 0;
  buffer->addr += 4;
  result->x_scale = buffer->f32_ptr;
  *buffer->f32_ptr = 1.0f;
  buffer->addr += 4;
  result->y_scale = buffer->f32_ptr;
  *buffer->f32_ptr = 0.5f;
  buffer->addr += 4;
  result->glyphs = (QfVufntChar *)buffer->void_ptr;
  for (i = 0; i < (font->glyph_count < 256 ? font->glyph_count : 256); ++i) {
    f32 x = font->glyphs[i].u0 * width;
    *buffer->f32_ptr = x;
    buffer->addr += 4;
    *buffer->f32_ptr = font->glyphs[i].v0 * height;
    buffer->addr += 4;
    *buffer->f32_ptr = font->glyphs[i].u1 * width - font->glyphs[i].u0 * width;
    buffer->addr += 4;
  }
  result->unicode_map = (QfVucharidx *)buffer->void_ptr;
  for (i = 0; i < 256; ++i) {
    index = font->character_map[i];
    if (index == 255) {
      index = 0;
    }
    *buffer->char_ptr++ = (char)(i == 32 ? font->glyph_count : index);
  }
  result->material = (QfMtl *)((buffer->addr + 15) & ~15U);
  buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(QfMtl);
  memcpy(result->material, font->material, sizeof(QfMtl));
  Unk_006f01e0(result->material, options);
  if (flags & 8) {
    result->material->word2 &= ~4U;
  } else {
    result->material->word2 |= 4U;
  }
  result->material->word = (result->material->word & ~0x10000U) | 0x20000U;
  if (flags & 2) {
    result->material->word &= ~15U;
  } else {
    result->material->word = (result->material->word & ~14U) | 1U;
  }
  if (flags & 0x40) {
    result->material->word &= ~0xc000U;
  } else if (flags & 0x20) {
    result->material->word = (result->material->word & ~0x8000U) | 0x4000U;
  } else {
    result->material->word |= 0xc000U;
  }
  if (flags & 4) {
    result->material->word = (result->material->word & ~0x20U) | 0x10U;
  } else if (flags & 0x10) {
    result->material->word = (result->material->word & ~0x10U) | 0x20U;
  } else {
    result->material->word &= ~0x30U;
  }
  result->material->sort_priority = (i16)sort_priority;
  QfMtl *m = result->material;
  _NuMtlUpdatePS(m);
  m->count += 1;
  result->platform_data->x = result->platform_data->y =
      result->platform_data->z = 0.0f;
  return result;
}

#include "../numath/nuinline_unk.h"

// The original calls this header static at every site in this TU.
static __declspec(noinline) void NuPrim2DAddCLR(u32 c);

struct PrimMtl;
// GLOBAL: LEGOBATMAN 0x029f3f2c
extern f32 g_unk029f3f2c;
void FUN_006ef3d0(i32 mode);
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, PrimMtl *material,
                  NUMTX *matrix);
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material);
// Stand-in for 0x007103f0 (lives in nuspecial_unk.cpp): gives the copy below
// its x87 usage.
static __declspec(noinline) u16 UnicodeToIndexFast(QfVucharidx *map, i32 count,
                                                   u16 unicode) {
  i32 middle = count / 2;
  i32 low;
  i32 high;
  if (unicode > map[count - 1].unicode) {
    return 0xffff;
  }
  low = 0;
  high = count - 1;
  while (map[middle].unicode != unicode) {
    if (high == low + 1) {
      if (map[high].unicode == unicode) {
        return map[high].index;
      }
      if (map[low].unicode == unicode) {
        return map[low].index;
      }
      return 0xffff;
    }
    if (map[middle].unicode > unicode) {
      high = middle;
      middle = (low + high) >> 1;
    } else if (map[middle].unicode < unicode) {
      low = middle;
      middle = (low + high) >> 1;
    } else if (high == low) {
      return 0xffff;
    }
  }
  return map[middle].index;
}

// Stand-in for 0x00710490 (lives in nuspecial_unk.cpp): lets
// NuQFntPrintCharW keep its x87 registers live across the call. The namespace
// keeps the stack convention without a second NuQFntEncodeUnicodeChar symbol.
namespace {
__declspec(noinline) u16 NuQFntEncodeUnicodeChar(VUFNT *fontp, u16 character) {
  QfVufnt *font = (QfVufnt *)fontp;
  if (font == NULL) {
    font = (QfVufnt *)system_qfont;
  }
  if (font == NULL) {
    return 0xffff;
  }
  return UnicodeToIndexFast(font->unicode_map, font->unicode_count, character);
}
} // namespace

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void NuPrimFlushCount2(void);

#define QFNT_VERTEX(colour, X, Y, Z, U, V)                                     \
  do {                                                                         \
    NuPrim2DAddCLR(colour);                                                    \
    NuPrim2DAddUVInline(U, V);                                                 \
    NuPrim2DAddXYZInline(X, Y, Z);                                             \
  } while (0)

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintCharW)
// The font behind the opaque VUFNT. A cast to a QfVufnt local would add a
// symbol and change the order of the float operands.
struct vufnt_s : QfVufnt {};

// FUNCTION: LEGOBATMAN 0x0072e430
void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags) {
  QfRender *render_data = font->platform_data;
  f32 x = render_data->x;
  f32 y = render_data->y;
  f32 z = render_data->z;
  f32 inverse_texture_width;
  f32 inverse_texture_height;
  f32 height;
  f32 space_width;
  u32 colour;
  u32 is_3d;
  u16 character;

  if (text != NULL) {
    if (font->material->texture_id > 0) {
      inverse_texture_width =
          1.0f / g_unk029f1884[font->material->texture_id - 1]->width;
      inverse_texture_height =
          1.0f / g_unk029f1884[font->material->texture_id - 1]->height;
    } else {
      inverse_texture_width = 1.0f;
      inverse_texture_height = 1.0f;
    }

    height = font->height * *font->y_scale;
    if (g_unk029f3f2c != 0.0f) {
      space_width = g_unk029f3f2c * *font->x_scale;
    } else {
      space_width = font->space_width * *font->x_scale;
    }

    g_unk029dcd40++;
    FUN_006ef3d0(0);
    is_3d = flags & 4;
    if (is_3d) {
      FUN_006f5cc0(12, 7, (PrimMtl *)font->material,
                   (NUMTX *)font->platform_data->pad);
    } else {
      FUN_006f5b20(16, 7, (PrimMtl *)font->material);
    }

    colour = render_data->colour;
    while ((character = *text) != 0) {
      ++text;
      QfVufntChar *glyph = &font->glyphs[character];
      f32 glyph_width;
      if (character == 0x20) {
        glyph_width = space_width;
      } else {
        glyph_width = glyph->width * *font->x_scale;
      }
      f32 left;
      f32 top;
      f32 bottom;
      f32 right;

      if (is_3d) {
        top = y - height;
        bottom = y;
      } else {
        top = y;
        bottom = y + height;
      }
      if ((flags & 1) != 0 && (u16)(character - 0x30) <= 9) {
        i16 zero_index = (i16)NuQFntEncodeUnicodeChar(font, 0x30);
        QfVufntChar *zero = &font->glyphs[zero_index];
        f32 digit_width = zero->width * *font->x_scale;
        f32 offset = digit_width - glyph_width;
        left = offset + x;
        right = offset + x + glyph_width;
        glyph_width = digit_width;
      } else {
        left = x;
        right = left + glyph_width;
      }
      if (character != 0x20) {
        if (is_3d) {
          f32 u0 = inverse_texture_width * glyph->x;
          f32 v0 = inverse_texture_height * glyph->y;
          f32 u1 = (glyph->width + glyph->x) * inverse_texture_width;
          f32 v1 = (glyph->y + font->height) * inverse_texture_height;
          QFNT_VERTEX(colour, left, top, z, u0, v1);
          QFNT_VERTEX(colour, right, top, z, u1, v1);
          QFNT_VERTEX(colour, right, bottom, z, u1, v0);
          QFNT_VERTEX(colour, right, bottom, z, u1, v0);
          QFNT_VERTEX(colour, left, bottom, z, u0, v0);
          QFNT_VERTEX(colour, left, top, z, u0, v1);
        } else {
          struct Unk029dcd34 *vertex;
          f32 u0;
          f32 v0;
          f32 u1;
          f32 v1;
          NuPrim2DAddCLR(colour);
          v0 = inverse_texture_height * glyph->y;
          u0 = inverse_texture_width * glyph->x;
          vertex = *g_unk029dcd34;
          vertex->u = u0;
          vertex->v = v0;
          NuPrim2DAddXYZ(left, top, 0.0f);
          NuPrim2DAddCLR(colour);
          v1 = (glyph->y + font->height) * inverse_texture_height;
          u1 = (glyph->x + glyph->width) * inverse_texture_width;
          vertex = *g_unk029dcd34;
          vertex->u = u1;
          vertex->v = v1;
          NuPrim2DAddXYZ(right, bottom, 0.0f);
        }
      }
      x += font->ic_gap * *font->x_scale + glyph_width;
    }

    if (is_3d) {
      NuPrimFlushCount2();
    } else {
      NuPrimFlushCount();
    }
    g_unk029dcd40--;
    FUN_006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
  }
}

// FUNCTION: LEGOBATMAN 0x0072f040
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha) {
  g_unk029f2b40 = alpha;
  g_unk029f2b38 |= clear_flags;
  g_unk029f2b3c = background_colour;
  NuVpGetPosition2(&g_unk029f2b44, &g_unk029f2b48);
  g_unk029f2b4c =
      (f32)(g_unk029e3ae8 * 0.0625 / ((f64)g_unk029f3f74 / g_unk009a1e40));
  g_unk029f2b50 =
      (f32)(g_unk029e3aec * 0.0625 / ((f64)g_unk029f3f78 / g_unk009a1e44));
}

struct Unk029f2cbcBlur {
  i32 enabled;
  NUMTX previous;
  NUMTX current;
  f32 frame_time;
  f32 scale;
};
// GLOBAL: LEGOBATMAN 0x029f2cbc
extern Unk029f2cbcBlur g_unk029f2cbc;
// GLOBAL: LEGOBATMAN 0x009a6ea8
extern i32 g_unk009a6ea8;
// GLOBAL: LEGOBATMAN 0x02a11868
extern NUMTX g_unk02a11868;
// GLOBAL: LEGOBATMAN 0x02a118a8
extern NUMTX g_unk02a118a8;
extern NUMTX vmtx;
extern NUMTX g_unk009a6f10;
extern f32 g_unk00adf688;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072f0b0
void NuLightSpeedBlur(i32 reuse_camera, f32 scale) {
  Unk029f2cbcBlur *parameters = &g_unk029f2cbc;
  f32 frame_time;
  if (g_unk009a6ea8 == 0) {
    return;
  }
  parameters->enabled = 1;
  if (reuse_camera == 0) {
    NuMtxMulH(&g_unk02a118a8, &parameters->current, &g_unk009a6f10);
    NuMtxMulH(&g_unk02a11868, &vmtx, &g_unk009a6f10);
  }
  frame_time = g_unk00adf688;
  parameters->previous = g_unk02a11868;
  parameters->current = g_unk02a118a8;
  parameters->frame_time = frame_time;
  parameters->scale = scale;
}

NUMTX *NuCameraGetViewMtx(void);

f32 NuVecNorm(NUVEC *out, NUVEC *input);

void NuMtxGetTranslation(NUMTX *matrix, NUVEC *translation);

NUMTX *NuCameraGetMtx(void);

void NuVecCross(NUVEC *dst, const NUVEC *a, const NUVEC *b);

extern NUMTX g_unk029f3d20;

// GLOBAL: LEGOBATMAN 0x029f3f94
static Mtl727b60 *g_unk029f3f94 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f98
static Mtl727b60 *g_unk029f3f98 = 0;
void RenderPostViewportReset(void);

// FUNCTION: LEGOBATMAN 0x0072f140
void NuRndrInitGeneric(void) {
  i32 saved_plane = (i32)numtl_renderplane;
  numtl_renderplane = 22;
  if (g_unk029f3f94 == NULL) {
    Mtl727b60 *material;
    g_unk029f3f94 = FUN_00727b60(0, 1, numtl_renderplane);
    material = g_unk029f3f94;
    material->word = (material->word & 0xff9fbff2u) | 0x00108002;
    NuMtlUpdate(g_unk029f3f94);
  }
  if (g_unk029f3f98 == NULL) {
    Mtl727b60 *material;
    g_unk029f3f98 = FUN_00727b60(0, 1, numtl_renderplane);
    material = g_unk029f3f98;
    material->word2 &= ~3u;
    material->word = (material->word & 0x806fbff2u) | 0x00608002;
  }
  if (saved_plane >= 24 || saved_plane < 0) {
    FUN_006fceb0();
  }
  numtl_renderplane = saved_plane;
  RenderPostViewportReset();
}

struct SCREENGRAB_TILE_PARAMS {
  i8 channels[4];
  u16 width; // 0x4
};

// The BMP headers, as in wingdi.h.
#pragma pack(push, 2)
struct ScreenGrabBmpFileHeader {
  u16 bfType;
  u32 bfSize;
  u16 bfReserved1;
  u16 bfReserved2;
  u32 bfOffBits;
};
#pragma pack(pop)

struct ScreenGrabBmpInfoHeader {
  u32 biSize;
  i32 biWidth;
  i32 biHeight;
  u16 biPlanes;
  u16 biBitCount;
  u32 biCompression;
  u32 biSizeImage;
  i32 biXPelsPerMeter;
  i32 biYPelsPerMeter;
  u32 biClrUsed;
  u32 biClrImportant;
};

// GLOBAL: LEGOBATMAN 0x009a6eb0
static i32 dump_state = -1;
// GLOBAL: LEGOBATMAN 0x029f3f9c
extern i32 NuRndrDoingScreenGrab;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;
// GLOBAL: LEGOBATMAN 0x009a1e40
extern i32 PS2_VREZ_W;
// GLOBAL: LEGOBATMAN 0x009a1e44
extern i32 PS2_VREZ_H;

float NuFmod(float a, float b);
__int64 NuFileSize(char *filepath);
int NuFileWrite(int file, void *data, int size);
__int64 NuFileSeek(int file, __int64 offset, int whence);
void Unk_006ed650(SCREENGRAB_TILE_PARAMS *params, i32 tiles, f32 b, f32 a,
                  f32 c);
void Unk_006ed660(SCREENGRAB_TILE_PARAMS *params);
void Unk_ClearOut_006ed670(i32 *out);
void Unk_006ed680(i32 *out);
void NuVpSetRegions(f32 source_x, f32 source_y, f32 source_right,
                    f32 source_bottom, f32 dest_x, f32 dest_y, f32 dest_right,
                    f32 dest_bottom);

// FUNCTION: LEGOBATMAN 0x0072f1f0
i32 NuRndrHighResScreenGrab(char *prefix, f32 scale, f32 a, f32 b, f32 c,
                            i32 number) {
  static f32 yTiles;
  static f32 xTiles;
  static SCREENGRAB_TILE_PARAMS params;
  static i32 fh;
  static f32 yPos;
  static f32 xPos;
  static i32 header_size;
  static i32 delay;
  static i32 xOffsetHack;
  char path[256];
  ScreenGrabBmpFileHeader file_header;
  ScreenGrabBmpInfoHeader info_header;
  u8 *tile = NULL;
  f32 remainder;
  f32 w;
  f32 h;
  u8 *data;
  i32 bytes;
  i32 width;
  i32 height;
  i32 y;
  i32 row;
  __int64 offset;

  remainder = NuFmod(scale, 0.5f);
  scale -= remainder;
  if (remainder > 0.25f) {
    scale += 0.5;
  }
  if (scale < 0.5f) {
    scale = 0.5f;
  } else if (scale > 4.0f) {
    scale = 4.0f;
  }
  {
    f32 n = scale / 0.75;
    f32 whole = (f32)(i32)n;
    xTiles = yTiles = n > whole ? whole + 1.0 : whole;
  }
  if (dump_state == -1) {
    NuRndrDoingScreenGrab = 1;
    Unk_006ed650(&params, (i32)(xTiles * xTiles), b, a, c);
    if (number >= 0) {
      sprintf(path, "%s%d.bmp", prefix, number);
    } else {
      i32 index;
      sprintf(path, "%s.bmp", prefix);
      index = 0;
      while (NuFileSize(path) > 0) {
        sprintf(path, "%s%03d.bmp", prefix, index++);
      }
    }
    width = (u32)(PS2_REZ_W * scale);
    height = (u32)(scale * PS2_REZ_H);
    file_header.bfType = 0x4d42;
    file_header.bfSize = PS2_REZ_W * PS2_REZ_H * 12 + 0x36;
    file_header.bfReserved1 = 0;
    file_header.bfReserved2 = 0;
    file_header.bfOffBits = 0x36;
    info_header.biSize = 0x28;
    info_header.biWidth = width;
    info_header.biHeight = height;
    info_header.biPlanes = 1;
    info_header.biBitCount = 0x18;
    info_header.biCompression = 0;
    info_header.biSizeImage = info_header.biWidth * info_header.biHeight * 3;
    info_header.biXPelsPerMeter = 1;
    info_header.biYPelsPerMeter = 1;
    info_header.biClrUsed = 0;
    info_header.biClrImportant = 0;
    fh = NuFileOpen(path, 1);
    if (fh == 0) {
      Unk_006ed660(&params);
      dump_state = -1;
      xTiles = yTiles = xPos = yPos = 0.0f;
      RenderPostViewportReset();
      return 0;
    }
    NuFileWrite(fh, &file_header, sizeof(file_header));
    NuFileWrite(fh, &info_header, sizeof(info_header));
    NuFileSeek(fh, info_header.biSizeImage - 1, 1);
    // Only extends the file to its full size: the byte itself is never set.
    NuFileWrite(fh, &row, 1);
    yPos = xPos = 0.0f;
    header_size = file_header.bfOffBits;
    dump_state = 0;
    delay = 3;
    xOffsetHack = 0;
    h = (f32)PS2_VREZ_H;
    w = (f32)PS2_VREZ_W;
    {
      f64 sy = h * yPos * 0.75;
      f64 border_y = -0.125 * h;
      f64 sx = w * xPos * 0.75;
      f64 border_x = -0.125 * w;
      NuVpSetRegions((sx + border_x) / scale, (sy + border_y) / scale,
                     (w + sx + border_x) / scale, (h + sy + border_y) / scale,
                     0.0f, 0.0f, w, h);
    }
    return 1;
  }
  if (delay != 0) {
    --delay;
    return 1;
  }
  Unk_ClearOut_006ed670((i32 *)&tile);
  if (tile == NULL) {
    Unk_006ed660(&params);
    dump_state = -1;
    NuFileClose(fh);
    xTiles = yTiles = xPos = yPos = 0.0f;
    RenderPostViewportReset();
    return 0;
  }
  if (params.channels[3] != -1 || params.channels[0] != 0 ||
      params.channels[1] != 1 || params.channels[2] != 2) {
    u8 *out;
    i32 x;
    bytes = params.channels[3] != -1 ? 4 : 3;
    out = tile;
    for (row = 0; row < PS2_REZ_H; ++row) {
      for (x = 0; x < bytes * PS2_REZ_W; x += bytes) {
        u8 rgba[4];
        rgba[0] = tile[params.width * bytes * row + x];
        rgba[1] = tile[params.width * bytes * row + x + 1];
        rgba[2] = tile[params.width * bytes * row + x + 2];
        rgba[3] = tile[params.width * bytes * row + x + 3];
        *out++ = rgba[params.channels[0]];
        *out++ = rgba[params.channels[1]];
        *out++ = rgba[params.channels[2]];
      }
    }
  }
  f32 rez_w = (f32)PS2_REZ_W;
  width = (i32)(rez_w * 0.75);
  f32 rez_h = (f32)PS2_REZ_H;
  height = (i32)(rez_h * 0.75);
  if (xPos == xTiles - 1.0f) {
    width = (i32)(scale * rez_w - (xTiles - 1.0f) * 0.75 * rez_w);
  }
  if (yPos == yTiles - 1.0f) {
    height = (i32)(scale * rez_h - (yTiles - 1.0f) * 0.75 * rez_h);
  }
  data = tile + (u32)(xOffsetHack * 3 * rez_w / PS2_VREZ_W * scale) -
         (u32)(params.width * -3.0 * 0.125 * rez_h) -
         (u32)(rez_w * -0.125 * 3.0);
  if (yPos == yTiles - 1.0f) {
    data += (u32)((rez_h * 0.75 - height) * rez_w * 3.0);
  }
  offset = (__int64)(i32)((scale * rez_h - yPos * 0.75 * rez_h) * rez_w *
                          scale * 3.0) -
           (i32)(height * PS2_REZ_W * scale * 3.0) +
           (i32)(xPos * 0.75 * rez_w * 3.0) + header_size;
  for (y = 0; y < height; ++y) {
    NuFileSeek(fh, offset, 0);
    offset += (i32)(PS2_REZ_W * scale * 3.0);
    NuFileWrite(fh, data, width * 3);
    data += params.width * 3;
  }
  Unk_006ed680((i32 *)&tile);
  ++dump_state;
  if ((f32)dump_state < yTiles * xTiles) {
    f32 left;
    f32 right;
    f64 x0;
    f64 border_x;
    f64 y0;
    f64 border_y;
    xPos += 1.0f;
    if (xPos >= xTiles) {
      xPos = 0.0f;
      yPos += 1.0f;
    }
    w = (f32)PS2_VREZ_W;
    x0 = w * xPos * 0.75;
    border_x = -0.125 * w;
    left = (f32)((x0 + border_x) / scale);
    right = (f32)((w + x0 + border_x) / scale);
    if (right > w) {
      xOffsetHack = (i32)(right - w);
      right = w;
      left -= xOffsetHack;
    } else {
      xOffsetHack = 0;
    }
    h = (f32)PS2_VREZ_H;
    y0 = h * yPos * 0.75;
    border_y = -0.125 * h;
    NuVpSetRegions(left, (f32)((y0 + border_y) / scale), right,
                   (f32)((h + y0 + border_y) / scale), 0.0f, 0.0f, w, h);
    delay = 3;
    return 1;
  }
  Unk_006ed660(&params);
  dump_state = -1;
  NuFileClose(fh);
  xTiles = yTiles = xPos = yPos = 0.0f;
  h = (f32)PS2_VREZ_H;
  w = (f32)PS2_VREZ_W;
  NuVpSetRegions(0.0f, 0.0f, w, h, 0.0f, 0.0f, w, h);
  NuRndrDoingScreenGrab = 0;
  return 0;
}

struct NUVISIOCTREENODE {
  NUVEC minimum;
  u32 pad0c;
  NUVEC maximum;
  u32 pad1c;
  NUVISIOCTREENODE *children[8];
  i32 child_count;
  i32 inside_count;       // 0x44
  i32 *inside_instances;  // 0x48
  i32 partial_count;      // 0x4c
  i32 *partial_instances; // 0x50
  i32 pad54;
  f32 far_clip;
};
struct OCTREE_STACK_ENTRY {
  NUVISIOCTREENODE *node;
  i32 next_child;
};
extern i32 OctreeDrawBounds;
i32 FUN_00715be0(NUVEC *, NUVEC *, NUMTX *, f32, i32, f32 *);

// FUNCTION: LEGOBATMAN 0x00715140
static void OctreeSetClipResults(u8 *results, i32 *instances, i32 clip,
                                 i32 count) {
  i32 i;
  for (i = 0; i < count; ++i) {
    i32 instance = instances[i];
    results[instance >> 2] |= (u8)(clip << ((instance & 3) * 2));
  }
}

void NuRndrBoundingBox(NUVEC *, NUVEC *, NUMTX *, u32);

// FUNCTION: LEGOBATMAN 0x0072fc40
void OctreeRndr(u8 *results, NUVISIOCTREENODE *root, i32 instance_count) {
  OCTREE_STACK_ENTRY stack[128];
  i32 depth;
  if (root == NULL || instance_count == 0) {
    return;
  }
  depth = 0;
  stack[0].node = root;
  stack[0].next_child = 0;
  do {
    NUVISIOCTREENODE *node = stack[depth].node;
    f32 distance;
    i32 clip = FUN_00715be0(&node->minimum, &node->maximum, &numtx_identity,
                            node->far_clip, 1, &distance);
    if (clip != 0) {
      if (clip == 1) {
        if (OctreeDrawBounds != 0) {
          NuRndrBoundingBox(&node->minimum, &node->maximum, &numtx_identity,
                            0xff0000ff);
        }
        OctreeSetClipResults(results, node->inside_instances, 1,
                             node->inside_count);
      } else {
        i32 child;
        OctreeSetClipResults(results, node->partial_instances, 2,
                             node->partial_count);
        if (node->child_count == 0 && OctreeDrawBounds != 0) {
          NuRndrBoundingBox(&node->minimum, &node->maximum, &numtx_identity,
                            0xff00ff00);
        }
        child = stack[depth].next_child++;
        if (child != node->child_count) {
          ++depth;
          stack[depth].next_child = 0;
          stack[depth].node = node->children[child];
          continue;
        }
      }
    }
    --depth;
  } while (depth >= 0);
}

#include "../numath/nutrig_unk.h"

struct Unk0072fd50Octree {
  NUVISIOCTREENODE *root;
};
struct Unk0072fd50Result {
  i32 instance_count;        // 0x00
  Unk0072fd50Octree *octree; // 0x04
  char pad8[0x20 - 8];
  u8 *clip_results; // 0x20
  u32 pad24;
  u32 flags; // 0x28
};
// GLOBAL: LEGOBATMAN 0x029f3fa8
extern i32 do_octree;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072fd50
void NuVisiOctree(Unk0072fd50Result *result) {
  if (result->octree != NULL && do_octree != 0) {
    OctreeRndr(result->clip_results, result->octree->root,
               result->instance_count);
    result->flags |= 4;
  } else {
    result->flags &= ~4u;
  }
}

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
extern f32 g_unk009a6ecc;
extern f32 g_unk029e3b10;
extern f32 g_unk029e3b14;
// GLOBAL: LEGOBATMAN 0x009a7090
static NUMTX g_unk009a7090 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                              0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};

struct Unk0072fd90Cam {
  NUMTX mtx;
  f32 f40;
  f32 f44;
  f32 f48;
  f32 f4c;
  f32 f50;
  f32 f54;
  f32 f58;
  char pad5c[4];
  NUVEC scale;
};

// FUNCTION: LEGOBATMAN 0x0072fd90
void FUN_0072fd90(NUMTX *out, NUMTX *in, Unk0072fd90Cam *cam, i32 flag) {
  if (flag == 0) {
    f32 far_clip;
    f32 near_clip;
    f32 half_fov;
    f32 cotangent;
    f32 horizontal;
    i32 angle;
    if (cam->f58 == 0.0f) {
      far_clip = cam->f50 - g_unk009a6ecc;
    } else {
      far_clip = cam->f58 - g_unk009a6ecc;
    }
    if (cam->f54 == 0.0f) {
      near_clip = cam->f4c;
    } else {
      near_clip = cam->f54;
    }
    half_fov = cam->f40 * 0.5;
    angle = (i32)((f64)half_fov * 10430.3779296875);
    cotangent = NuSinApprox(angle + 0x4000) / NuSinApprox(angle);
    horizontal = (cam->f48 * cotangent) * g_unk029e3b10;
    memset(&g_unk009a7090, 0, sizeof(g_unk009a7090));
    g_unk009a7090.m00 = horizontal;
    g_unk009a7090.m11 = g_unk029e3b14 * cotangent;
    g_unk009a7090.m22 = (far_clip + near_clip) / (far_clip - near_clip);
    g_unk009a7090.m23 = 1.0f;
    g_unk009a7090.m32 =
        ((-2.0f * far_clip) * near_clip) / (far_clip - near_clip);
    g_unk009a7090.m33 = 0.0f;
  }
  NuMtxMulVU0(out, in, &g_unk009a7090);
}

// GLOBAL: LEGOBATMAN 0x029e3b18
extern f32 g_unk029e3b18;
// GLOBAL: LEGOBATMAN 0x029e3b1c
extern f32 g_unk029e3b1c;
// GLOBAL: LEGOBATMAN 0x02a11910
extern f32 g_unk02a11910[16];

// Scissor clip matrix: rebuilds the cached projection unless `fast` is set.
// FUNCTION: LEGOBATMAN 0x0072feb0
void FUN_0072feb0(NUMTX *out, NUMTX *view, Unk0072fd90Cam *cam, i32 fast) {
  if (fast == 0) {
    f32 far_clip;
    f32 near_clip;
    if (cam->f58 == 0.0f) {
      far_clip = cam->f50 - g_unk009a6ecc;
    } else {
      far_clip = cam->f58 - g_unk009a6ecc;
    }
    if (cam->f54 == 0.0f) {
      near_clip = cam->f4c;
    } else {
      near_clip = cam->f54;
    }
    f32 half_fov = cam->f40 * 0.5;
    i32 angle = (i32)(half_fov * 10430.3779296875);
    f32 cotangent = NuSinApprox(angle + 0x4000) / NuSinApprox(angle);
    f32 horizontal = cam->f48 * g_unk029e3b18 * cotangent;
    memset(g_unk02a11910, 0, sizeof(g_unk02a11910));
    g_unk02a11910[0] = horizontal;
    g_unk02a11910[5] = g_unk029e3b1c * cotangent;
    g_unk02a11910[10] = (far_clip + near_clip) / (far_clip - near_clip);
    g_unk02a11910[11] = 1.0f;
    g_unk02a11910[14] = far_clip * -2.0 * near_clip / (far_clip - near_clip);
  }
  NuMtxMulVU0(out, view, (NUMTX *)g_unk02a11910);
}

struct Unk0072ffc0Occlusion {
  u8 initialized;
  u8 enabled;
  char pad2[0x152];
  struct Set {
    char pad0[0x14];
    u8 queries_prepared;
  } *current_set;
};

void Unk_006edfe0(void);
void FUN_006ed9a0(void);
void FUN_006922f0(NUMTX *m, NUMTX *m0);
void NuMtxInv(NUMTX *m, NUMTX *m0);
void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
void NuMtxSetPerspectiveUnk(f32 *m, f32 fov, f32 aspect, f32 n, f32 f);
void NuMtxSetOrthoUnk(f32 *m, f32 a, f32 b, f32 n, f32 f);
NUMTX *NuMtxMulH(NUMTX *dst, const NUMTX *a, const NUMTX *b);
void FUN_00715310();
int Unk_ReturnZero_006edfd0(void);
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);
void FUN_006eb340(void);
// GLOBAL: LEGOBATMAN 0x009a6ed0
extern NUMTX vmtx;
// GLOBAL: LEGOBATMAN 0x009a6f10
extern NUMTX g_unk009a6f10;
// GLOBAL: LEGOBATMAN 0x009a6f90
extern NUMTX g_unk009a6f90;
// GLOBAL: LEGOBATMAN 0x009a6fd0
extern NUMTX g_unk009a6fd0;
// GLOBAL: LEGOBATMAN 0x009a7010
extern NUMTX g_unk009a7010;
// GLOBAL: LEGOBATMAN 0x009a7050
extern NUMTX g_unk009a7050;
// GLOBAL: LEGOBATMAN 0x009a70d0
extern NUMTX g_unk009a70d0;
// GLOBAL: LEGOBATMAN 0x009a7110
extern NUMTX g_unk009a7110;
// GLOBAL: LEGOBATMAN 0x009a7150
extern NUMTX g_unk009a7150;
// GLOBAL: LEGOBATMAN 0x029f19d8
extern NUMTX g_unk029f19d8;
// GLOBAL: LEGOBATMAN 0x029f3394
extern NUMTX g_unk029f3394;
// GLOBAL: LEGOBATMAN 0x029f3fb0
extern i32 g_unk029f3fb0;
// GLOBAL: LEGOBATMAN 0x029f3fbc
extern i32 g_unk029f3fbc;
// GLOBAL: LEGOBATMAN 0x029f3fc0
extern i32 g_unk029f3fc0;
// GLOBAL: LEGOBATMAN 0x029f3414
extern f32 zy;
// GLOBAL: LEGOBATMAN 0x029e640c
extern f32 zx;
// GLOBAL: LEGOBATMAN 0x029e3c6c
extern f32 g_unk029e3c6c;
// GLOBAL: LEGOBATMAN 0x029edc9c
extern f32 g_unk029edc9c;
// GLOBAL: LEGOBATMAN 0x009a1e48
extern i32 g_unk009a1e48;
// GLOBAL: LEGOBATMAN 0x009a1e4c
extern i32 g_unk009a1e4c;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 g_unk029f3f74;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 g_unk029f3f78;
// GLOBAL: LEGOBATMAN 0x029f1be8
extern i32 g_unk029f1be8;
// GLOBAL: LEGOBATMAN 0x029f1bfc
extern i32 g_unk029f1bfc;
// GLOBAL: LEGOBATMAN 0x009a7330
extern Unk0072ffc0Occlusion g_unk009a7330;

// from saga-pc nu2api/nu3d_includes.cpp (NuCameraSetEx)
// FUNCTION: LEGOBATMAN 0x0072ffc0
void FUN_0072ffc0(Unk0072fd90Cam *camera, i32 fast) {
  Unk0072fd90Cam *global_camera = (Unk0072fd90Cam *)&g_unk029f3d20;
  *global_camera = *camera;
  ((void (*)(i32))Unk_006edfe0)(
      NuAtan2D(-global_camera->mtx.m20, -global_camera->mtx.m22));
  if (fast == 0) {
    FUN_006ed9a0();
  }
  if (g_unk029f3fb0 == 0) {
    FUN_006922f0(&vmtx, &global_camera->mtx);
    NuMtxScaleVU0(&vmtx, &global_camera->scale);
  } else {
    NUMTX mirror;
    NUMTX camera_inverse;
    NUMTX reflection_inverse;
    NuMtxCopyRaw((f32 *)&mirror, (f32 *)&vumtx_identity);
    mirror.m11 = -1.0f;
    NuMtxInv(&camera_inverse, &global_camera->mtx);
    NuMtxInv(&reflection_inverse, &g_unk029f3394);
    vmtx = reflection_inverse;
    if (g_unk029f3fb0 == 1) {
      NuMtxMul(&vmtx, &vmtx, &mirror);
    }
    NuMtxMul(&vmtx, &vmtx, &g_unk029f3394);
    NuMtxMul(&vmtx, &vmtx, &camera_inverse);
  }
  if (fast == 0) {
    if (global_camera->f44 == 0.0f) {
      NuMtxSetPerspectiveUnk((f32 *)&g_unk009a6f10, global_camera->f40,
                             global_camera->f48, global_camera->f4c,
                             global_camera->f50);
    } else {
      NuMtxSetOrthoUnk((f32 *)&g_unk009a6f10, global_camera->f44,
                       global_camera->f48, global_camera->f4c,
                       global_camera->f50);
    }
  }
  FUN_0072fd90(&g_unk009a7050, &vmtx, global_camera, fast);
  if (g_unk029f3fbc != g_unk029f3fc0) {
    fast = 0;
    g_unk029f3fc0 = g_unk029f3fbc;
  }
  if (g_unk029f3fbc != 0) {
    FUN_0072fd90(&g_unk009a7010, &vmtx, global_camera, fast);
  } else {
    FUN_0072feb0(&g_unk009a7010, &vmtx, global_camera, fast);
  }
  g_unk009a6f90 = g_unk029f19d8;
  NuMtxMulH(&g_unk009a6fd0, &vmtx, &g_unk009a6f10);
  NuMtxMulH(&g_unk009a70d0, &g_unk009a6fd0, &g_unk009a6f90);
  NuMtxMulH(&g_unk009a7110, &g_unk009a6f10, &g_unk009a6f90);
  if (fast == 0) {
    f32 half_fov = (f32)((f64)global_camera->f40 * 0.5);
    i32 angle = (i32)((f64)half_fov * 10430.3779296875);
    f32 side;
    f32 squared;
    f32 reciprocal;
    zy = NuSinApprox(angle) / NuSinApprox(angle + 0x4000);
    zx = zy / global_camera->f48;
    g_unk029e3c6c = g_unk009a1e48 * zx / g_unk029f3f74;
    g_unk029edc9c = zy * g_unk009a1e4c / g_unk029f3f78;
    g_unk009a7150.m02 = 0.0f;
    g_unk009a7150.m12 = NuSinApprox(angle + 0x4000);
    g_unk009a7150.m22 = NuSinApprox(angle);
    g_unk009a7150.m32 = 0.0f;
    g_unk009a7150.m03 = 0.0f;
    g_unk009a7150.m13 = -g_unk009a7150.m12;
    g_unk009a7150.m23 = g_unk009a7150.m22;
    g_unk009a7150.m33 = 0.0f;
    side = (g_unk009a7150.m22 / g_unk009a7150.m12) / camera->f48;
    squared = side * side + 1.0;
    reciprocal = 1.0f / NuFsqrt(squared);
    g_unk009a7150.m00 = -reciprocal;
    g_unk009a7150.m10 = 0.0f;
    g_unk009a7150.m20 = reciprocal * side;
    g_unk009a7150.m30 = 0.0f;
    g_unk009a7150.m11 = 0.0f;
    g_unk009a7150.m01 = reciprocal;
    g_unk009a7150.m21 = g_unk009a7150.m20;
    g_unk009a7150.m31 = 0.0f;
    FUN_00715310();
  }
  ((int (*)(NUMTX *, NUMTX *, NUMTX *))Unk_ReturnZero_006edfd0)(
      &g_unk009a70d0, &g_unk009a7050, &g_unk009a7010);
  g_unk029f1be8 = 1;
  g_unk029f1bfc = 0;
  NuRndrSetSpecularLightPS(NULL, NULL);
  FUN_006eb340();
  if (g_unk009a7330.initialized != 0 && g_unk009a7330.enabled != 0) {
    g_unk009a7330.current_set->queries_prepared = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007303c0
void NuMtxCalcFaceY(NUMTX *m, NUVEC *v) {
  NUVEC world_up = {0.0f, 1.0f, 0.0f};
  NUVEC right;
  NUVEC up;
  NUVEC forward;
  NUVEC camera_position;

  NuMtxGetTranslation(&g_unk029f3d20, &camera_position);
  NuVecSub(&forward, &camera_position, v);
  NuVecCross(&right, &world_up, &forward);
  NuVecNorm(&right, &right);
  NuVecCross(&up, &world_up, &right);
  NuVecNorm(&up, &up);

  m->m00 = right.x;
  m->m10 = world_up.x;
  m->m20 = up.x;
  m->m01 = right.y;
  m->m11 = world_up.y;
  m->m21 = up.y;
  m->m02 = right.z;
  m->m12 = world_up.z;
  m->m22 = up.z;
  m->m23 = 0.0f;
  m->m13 = 0.0f;
  m->m03 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = v->x;
  m->m31 = v->y;
  m->m32 = v->z;
}

f32 NuVecDot(NUVEC *a, NUVEC *b);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007304b0
void NuMtxCalcFaceOn(NUMTX *m, NUVEC *v) {
  NUVEC world_up = {0.0f, 1.0f, 0.0f};
  NUVEC right;
  NUVEC up;
  NUVEC forward;
  NUVEC camera_position;
  f32 projection;

  NuMtxGetTranslation(&g_unk029f3d20, &camera_position);
  NuVecSub(&forward, &camera_position, v);
  NuVecNorm(&forward, &forward);

  projection = NuVecDot(&world_up, &forward);
  up.x = world_up.x - forward.x * projection;
  up.y = world_up.y - forward.y * projection;
  up.z = world_up.z - forward.z * projection;
  NuVecNorm(&up, &up);
  NuVecCross(&right, &up, &forward);

  m->m00 = right.x;
  m->m10 = up.x;
  m->m20 = forward.x;
  m->m01 = right.y;
  m->m11 = up.y;
  m->m21 = forward.y;
  m->m02 = right.z;
  m->m12 = up.z;
  m->m22 = forward.z;
  m->m23 = 0.0f;
  m->m13 = 0.0f;
  m->m03 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = v->x;
  m->m31 = v->y;
  m->m32 = v->z;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007305d0
void NuMtxCalcCheapFaceOn(NUMTX *m, NUVEC *position) {
  NUMTX *view = &vmtx;

  m->m00 = -view->m00;
  m->m10 = view->m01;
  m->m20 = -view->m02;
  m->m01 = -view->m10;
  m->m11 = view->m11;
  m->m21 = -view->m12;
  m->m02 = -view->m20;
  m->m12 = view->m21;
  m->m22 = -view->m22;
  m->m03 = m->m13 = m->m23 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = position->x;
  m->m31 = position->y;
  m->m32 = position->z;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730660
extern "C" void NuMtxCalcCheapFaceY(NUMTX *m, NUVEC *position) {
  NUMTX *view = &g_unk009a6ed0;
  NUVEC right;
  NUVEC forward;

  right.x = -view->m00;
  right.y = 0.0f;
  right.z = -view->m20;
  NuVecNorm(&right, &right);
  m->m00 = right.x;
  m->m01 = right.y;
  m->m02 = right.z;
  m->m10 = 0.0f;
  m->m11 = 1.0f;
  m->m12 = 0.0f;
  forward.x = -view->m02;
  forward.y = 0.0f;
  forward.z = -view->m22;
  NuVecNorm(&forward, &forward);
  m->m20 = forward.x;
  m->m21 = forward.y;
  m->m22 = forward.z;
  m->m23 = 0.0f;
  m->m13 = 0.0f;
  m->m03 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = position->x;
  m->m31 = position->y;
  m->m32 = position->z;
}

void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
extern NUVEC g_unk029f3d40;

// FUNCTION: LEGOBATMAN 0x00730730
void FUN_00730730(f32 *m, NUVEC *dir) {
  NUVEC *row0 = (NUVEC *)m;
  NUVEC *row1 = (NUVEC *)(m + 4);
  NuVecCross(row0, dir, &g_unk029f3d40);
  NuVecNorm(row0, row0);
  *row1 = *dir;
  NuVecCross((NUVEC *)(m + 8), row0, row1);
  m[11] = 0.0f;
  m[7] = 0.0f;
  m[3] = 0.0f;
  m[14] = 0.0f;
  m[13] = 0.0f;
  m[12] = 0.0f;
  m[15] = 1.0f;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730790
void NuMtxCalcDebrisFaceOn(NUMTX *m) {
  NUMTX *view = &g_unk009a6ed0;

  m->m00 = -view->m00;
  m->m10 = view->m01;
  m->m20 = -view->m02;
  m->m01 = -view->m10;
  m->m11 = view->m11;
  m->m21 = -view->m12;
  m->m02 = -view->m20;
  m->m12 = view->m21;
  m->m22 = -view->m22;
  m->m03 = m->m13 = m->m23 = 0.0f;
  m->m33 = 1.0f;
}

extern char g_unk029f1a60[0x40];
extern i32 g_nuTimeBarEnabled;
// GLOBAL: LEGOBATMAN 0x029f3fdc
static Mtl727b60 *g_unk029f3fdc = 0;
void Unk_006fceb0(void);

struct TbView {
  i32 uses_buffer;
  i32 slot_count;
  i32 *a[8];
  i32 visible;
};

extern TbView *g_timeBarTable[16];
extern i32 g_timeBarEngineColours[];
extern i32 g_timeBarDefaultColours[];

#define TB_ALIGN(x) (((x) + 3) & ~3)
#define TB_FILE                                                                \
  "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\nutimebar_gen.cpp"

// Stand-in for 0x007173c0 (lives in nuportal_unk.cpp): gives FUN_00730810 its
// register convention.
static i32 CreateTimeBar(VARIPTR *buffer, VARIPTR unused, i32 *colours,
                         i32 slot_count) {
  TbView *timebar;
  i32 set;
  i32 i;

  if (buffer != NULL) {
    timebar = (TbView *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + 0x2c;
    memset(timebar, 0, 0x2c);
    timebar->a[0] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[1] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[2] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 8;
    timebar->a[3] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[4] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[5] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[6] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[7] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->uses_buffer = 1;
  } else {
    timebar = (TbView *)NuMemAllocFn(0x2c, TB_FILE, 0xf0);
    memset(timebar, 0, 0x2c);
    timebar->a[0] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf3);
    timebar->a[1] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf4);
    timebar->a[2] = (i32 *)NuMemAllocFn(slot_count * 8, TB_FILE, 0xf5);
    timebar->a[3] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf6);
    timebar->a[4] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf7);
    timebar->a[5] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf8);
    timebar->a[6] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf9);
    timebar->a[7] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xfa);
    timebar->uses_buffer = 0;
  }
  memset(timebar->a[0], 0, slot_count * 4);
  memset(timebar->a[1], 0, slot_count * 4);
  memset(timebar->a[2], 0, slot_count * 4);
  memset(timebar->a[3], 0, slot_count * 4);
  memset(timebar->a[4], 0, slot_count * 4);
  memset(timebar->a[5], 0, slot_count * 4);
  memset(timebar->a[6], 0, slot_count * 4);
  memset(timebar->a[7], 0, slot_count * 4);
  for (i = 0; i < 16; i++) {
    if (g_timeBarTable[i] == NULL) {
      g_timeBarTable[i] = timebar;
      set = i - 1;
      goto found;
    }
  }
  Unk_006fceb0();
  set = 0;
found:
  if (colours != NULL) {
    memcpy(timebar->a[5], colours, slot_count * 4);
  } else if (set == -1) {
    memcpy(timebar->a[5], g_timeBarEngineColours, slot_count * 4);
  } else {
    memcpy(timebar->a[5], g_timeBarDefaultColours, slot_count * 4);
  }
  timebar->slot_count = slot_count;
  timebar->visible = set > 0;
  return set;
}

// FUNCTION: LEGOBATMAN 0x00730810
void FUN_00730810(i32 a, i32 b) {
  memset(g_unk029f1a60, 0, 0x40);
  CreateTimeBar((VARIPTR *)a, *(VARIPTR *)&b, NULL, 10);
  CreateTimeBar((VARIPTR *)a, *(VARIPTR *)&b, NULL, 0x10);
  g_unk029f3fdc = FUN_00727b60(0, 1, numtl_renderplane);
  g_unk029f3fdc->word = (g_unk029f3fdc->word & 0xfffffff2u) | 2;
  NuMtlUpdate(g_unk029f3fdc);
  g_nuTimeBarEnabled = 1;
}
