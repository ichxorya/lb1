// gameapi/unk_0066ddd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nu2api_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0066ddd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0066ddd0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>
#include <string.h>

#include "../nu2api/numath/numtx.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct nuinstanim_s { // size 0x60
  NUMTX matrix;               // 0x00
  f32 tfactor;                // 0x40
  f32 first_frame;            // 0x44
  f32 interval;               // 0x48
  f32 ltime;                  // 0x4c
  u32 flags;                  // 0x50
  f32 fparam1;                // 0x54
  f32 prev_eval_time;         // 0x58
  u16 animation_index;        // 0x5c
  u16 instance_index;         // 0x5e
} NUINSTANIM;

// from saga-pc legoapi/edbobs.cpp
// FUNCTION: LEGOBATMAN 0x0066ddf0
i32 GetAnimDirection(NUINSTANIM *animation) {
  f32 tfactor;
  if (animation == NULL) {
    return -1;
  }
  tfactor = animation->tfactor;
  if (tfactor < 0.0f) {
    return 1;
  }
  if (tfactor > 0.0f) {
    return 0;
  }
  return -1;
}

void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1,
                     i32 colour);
struct numtl_cross_s {
  u8 pad0[0x54];
  f32 r; // 0x54
  f32 g; // 0x58
  f32 b; // 0x5c
};

// from saga-pc legoapi/edbobs.cpp
// FUNCTION: LEGOBATMAN 0x0066de30
extern "C" void DrawCross(NUVEC *position, f32 size, numtl_cross_s *material,
                          i32 colour) {
  if (material != NULL) {
    colour =
        ((u8)(i32)(material->b * 255.0) << 8 | (u8)(i32)(material->g * 255.0))
            << 8 |
        (u8)(i32)(material->r * 255.0);
  }
  NuRndrLine3dDbg(position->x - size, position->y, position->z,
                  position->x + size, position->y, position->z, colour);
  NuRndrLine3dDbg(position->x, position->y - size, position->z, position->x,
                  position->y + size, position->z, colour);
  NuRndrLine3dDbg(position->x, position->y, position->z - size, position->x,
                  position->y, position->z + size, colour);
}

// from saga-pc legoapi/edbobs.cpp
// FUNCTION: LEGOBATMAN 0x0066dfd0
extern "C" void edbobsDrawBox(NUVEC *minimum, NUVEC *maximum, i32 colour) {
  NuRndrLine3dDbg(minimum->x, minimum->y, minimum->z, maximum->x, minimum->y,
                  minimum->z, colour);
  NuRndrLine3dDbg(maximum->x, minimum->y, minimum->z, maximum->x, minimum->y,
                  maximum->z, colour);
  NuRndrLine3dDbg(maximum->x, minimum->y, maximum->z, minimum->x, minimum->y,
                  maximum->z, colour);
  NuRndrLine3dDbg(minimum->x, minimum->y, maximum->z, minimum->x, minimum->y,
                  minimum->z, colour);
  NuRndrLine3dDbg(minimum->x, maximum->y, minimum->z, maximum->x, maximum->y,
                  minimum->z, colour);
  NuRndrLine3dDbg(maximum->x, maximum->y, minimum->z, maximum->x, maximum->y,
                  maximum->z, colour);
  NuRndrLine3dDbg(maximum->x, maximum->y, maximum->z, minimum->x, maximum->y,
                  maximum->z, colour);
  NuRndrLine3dDbg(minimum->x, maximum->y, maximum->z, minimum->x, maximum->y,
                  minimum->z, colour);
  NuRndrLine3dDbg(minimum->x, minimum->y, minimum->z, minimum->x, maximum->y,
                  minimum->z, colour);
  NuRndrLine3dDbg(maximum->x, minimum->y, minimum->z, maximum->x, maximum->y,
                  minimum->z, colour);
  NuRndrLine3dDbg(maximum->x, minimum->y, maximum->z, maximum->x, maximum->y,
                  maximum->z, colour);
  NuRndrLine3dDbg(minimum->x, minimum->y, maximum->z, minimum->x, maximum->y,
                  maximum->z, colour);
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format,
                   ...);

// from saga-pc legoapi/edbobs.cpp
// FUNCTION: LEGOBATMAN 0x0066e250
extern "C" void edbobs_DrawCoordinateInfo(NUVEC *position, i32 x, i32 y) {
  const i32 row = 1000 + y * 8;
  NuQFntPrintEx(system_qfont, (x + 10) * 16, row, 0x10, "%.3f", position->x);
  NuQFntPrintEx(system_qfont, (x + 80) * 16, row, 0x10, "%.3f", position->y);
  NuQFntPrintEx(system_qfont, (x + 150) * 16, row, 0x10, "%.3f", position->z);
}

extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);

typedef struct GAMEANIMPOOL_s {
  u8 pad00[0xc];
  void *free_objects; // 0x0c
} GAMEANIMPOOL;

typedef struct GAMEANIMOBJ_s { // size 0x28
  u8 pad00[0x20];
  u16 serialized_flags; // 0x20
  u8 pad22[6];
} GAMEANIMOBJ;

typedef struct GAMEANIMSET_s {
  u8 pad00[0x1c];
  GAMEANIMPOOL *object_pool; // 0x1c
} GAMEANIMSET;

void *FUN_00605570(void *set, void *scene, char *name, f32 a, f32 b, i32 c,
                   void *ptr, char *prefix, char *suffix, i32 d);
void GameAnimSet_GetFrameRangeUnk00603ea0(GAMEANIMSET *set);

// from saga-pc legoapi/edbobs.cpp (GizmoFileReadGameAnimSet)
// FUNCTION: LEGOBATMAN 0x0066e2e0
i32 GizmoFileReadGameAnimSet(GAMEANIMSET *set, char *world,
                             void (*read_data)(GAMEANIMOBJ *, u8), u8 version,
                             char *prefix, char *suffix) {
  i32 success = 1;
  i32 i;
  u8 file_version = EdFileReadChar();
  u8 count = EdFileReadChar();
  for (i = 0; i < count; ++i) {
    char name[64];
    i32 length = EdFileReadChar();
    f32 start_frame;
    f32 end_frame;
    u32 flags;
    GAMEANIMOBJ *object;
    GAMEANIMOBJ missing;
    if (length) {
      EdFileRead(name, length);
    }
    start_frame = EdFileReadFloat();
    end_frame = EdFileReadFloat();
    flags = file_version > 1 ? EdFileReadInt() : 0;
    if (!length) {
      continue;
    }
    if (!set->object_pool || !set->object_pool->free_objects) {
      success = 0;
    }
    object = (GAMEANIMOBJ *)FUN_00605570(
        set, *(void **)(world + 0x140), name, start_frame, end_frame, 0,
        *(void **)(world + 0x2b0c), prefix, suffix, 0);
    if (!object) {
      memset(&missing, 0, sizeof(missing));
      object = &missing;
    }
    object->serialized_flags = flags;
    if (read_data) {
      read_data(object, version);
    }
    if (file_version < 3) {
      object->serialized_flags &= ~2u;
    }
  }
  GameAnimSet_GetFrameRangeUnk00603ea0(set);
  return success;
}

// FUNCTION: LEGOBATMAN 0x0066e480
void Unk_0066e480(void) {}
