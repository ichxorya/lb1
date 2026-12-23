// gameapi/unk_005b2ce0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005b2df0
static void NuMtxSetRotationYInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005b2e90
static void NuMtxRotateYInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x005b2ce0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005b2d00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b2da0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b2db0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005b2dd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005b2ce0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_005b2ce0(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_005b2ce0(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// The rest of this TU is the Mac's Spinner file (GizSpinner_Load 0x5b30f0 ..
// Spinner_RegisterGizmo 0x5b6b00); callbacks named by their RegisterGizmo
// slot.

#include "../batman/batman_types.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "gameobject_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct SPINNERARM_s {
  numtx_s mtx;     // 0x00
  i16 platform_id; // 0x40
  u8 pad42[2];
} SPINNERARM;

struct SpinnerAntiNode {
  u8 pad0[0x37];
  u8 flags37; // 0x37
};

typedef struct SPINNER_s {
  numtx_s mtx;          // 0x00
  char name[0x10];      // 0x40
  nuhspecial_s special; // 0x50
  nuvec_s position;     // 0x5c
  void *parts;          // 0x68
  void *anim_obj;       // 0x6c
  f32 f70;              // 0x70
  u8 pad74[0x78 - 0x74];
  f32 f78;     // 0x78
  u16 s7c;     // 0x7c
  u16 s7e;     // 0x7e
  u16 s80;     // 0x80
  u16 s82;     // 0x82
  u32 flags84; // 0x84
  u8 pad88;
  u8 b89;  // 0x89
  u8 b8a;  // 0x8a
  u8 type; // 0x8b, arm count
  u16 s8c; // 0x8c
  u8 pad8e[2];
  f32 f90; // 0x90
  f32 f94; // 0x94, arm length
  f32 f98; // 0x98, arm height
  f32 f9c; // 0x9c, half extent
  f32 fa0; // 0xa0
  u8 pada4[0xa8 - 0xa4];
  u8 num_outputs; // 0xa8
  u8 pada9;
  union {
    struct {
      u16 add_gizmo : 1; // 0xaa
      u16 paused : 1;    // 0xaa bit 1
      u16 baa_2 : 1;     // 0xaa bit 2
      u16 baa_3 : 2;     // 0xaa bits 3-4
      u16 baa_5 : 1;     // 0xaa bit 5
      u16 baa_6 : 1;     // 0xaa bit 6
      u16 baa_7 : 1;     // 0xaa bit 7
      u16 baa_8 : 1;     // 0xaa bit 8
      u16 baa_9 : 1;     // 0xaa bit 9
    };
    i16 flagsaa;  // 0xaa
    u16 uflagsaa; // 0xaa
  };
  i16 platform_id; // 0xac
  u8 padae[2];
  SPINNERARM arms[8];               // 0xb0
  f32 f2d0;                         // 0x2d0
  f32 f2d4;                         // 0x2d4
  f32 f2d8;                         // 0x2d8, spring-back speed
  i32 i2dc;                         // 0x2dc, frame the animation is driven to
  f32 output_frames[8];             // 0x2e0
  f32 f300;                         // 0x300
  struct SpinnerAntiNode *antinode; // 0x304
  nuhspecial_s special308;          // 0x308
} SPINNER;

typedef struct SPINNERPROGRESS_s {
  u8 data[0x100];
} SPINNERPROGRESS;

// GLOBAL: LEGOBATMAN 0x0095fe64
extern char Spinner_OutputNameBuf[];

char *NuIToA(i32 value, char *buffer, i32 radix);
GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void *Unk00603df0(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
void *Unk00603bc0(variptr_u *buf, variptr_u *buf_end, void *pool,
                  struct GAMEANIMSYS_s *anim_sys);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
extern nuhspecial_s g_unk00ab05ac;
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern nuhspecial_s thingsSceneBase;
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

struct Unk5b2ff0Obj {
  char pad0[0x50];
  nuhspecial_s special;
  char pad_after[0x78 - 0x50 - sizeof(nuhspecial_s)];
  f32 f78;
  u16 s7c;
  char pad7e[4];
  u16 s82;
  u32 f84;
  char pad88[3];
  u8 b8b;
  u16 s8c;
  char pad8e[6];
  f32 f94;
  f32 f98;
  f32 f9c;
  char pada0[8];
  u8 ba8;
  char pada9[0x2d8 - 0xa9];
  f32 f2d8;
};

// FUNCTION: LEGOBATMAN 0x005b2ff0
static void FUN_005b2ff0(Unk5b2ff0Obj *o) {
  nuvec_s min;
  nuvec_s max;
  nuvec_s min2;
  nuvec_s max2;
  f32 a;
  f32 b;
  NuSpecialGetBounds(&o->special, &min, &max);
  if (NuSpecialCompare(&thingsSceneBase, &o->special) != 0) {
    NuSpecialGetBounds(&g_unk00ab05ac, &min2, &max2);
    NuVecAdd(&min, &min, &min2);
    NuVecAdd(&max, &max, &max2);
  }
  a = max.x - min.x;
  b = max.z - min.z;
  if (a > b) {
    o->f94 = a;
  } else {
    o->f94 = b;
  }
  o->f84 |= 8;
  o->f78 = 1.0f;
  o->b8b = 4;
  o->f2d8 = 1.0f;
  o->s8c = 0;
  o->s7c = o->s82;
  o->ba8 = 1;
  o->f9c = o->f94 * 0.5;
  o->f94 = o->f94 * 0.4f;
  o->f98 = 0.0f;
}

typedef struct SPINNERANIM_s {
  u8 pad0[0x4c];
  f32 frame; // 0x4c
  u8 pad50[4];
  f32 rate; // 0x54
} SPINNERANIM;

typedef struct SPINNERANIMOBJ_s {
  struct SPINNERANIMOBJ_s *next; // 0x00
  nuhspecial_s special;          // 0x04
  SPINNERANIM *anim;             // 0x10
  void *animation;               // 0x14
  f32 f18;                       // 0x18
  f32 f1c;                       // 0x1c
} SPINNERANIMOBJ;

struct GAMEANIMSET_s {
  u8 pad0[8];
  u8 object_count; // 0x08
  u8 pad9;
  u8 b0a; // 0x0a
  u8 padb[0x18 - 0xb];
  i32 state; // 0x18
  u8 pad1c[0x24 - 0x1c];
  SPINNERANIMOBJ *nodes; // 0x24
};

extern "C" void EdFileRead(void *buf, i32 len);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);
int NuSpecialExistsFn(nuhspecial_s *sp);
void Unk_005b2cd0(char *name, char *special_name);
void GameAnimSet_RemoveAllObjects(GAMEANIMSET_s *set);
SPINNERANIMOBJ *GameAnimSet_AddObject(GAMEANIMSET_s *set, nuhspecial_s *sp,
                                      f32 start, f32 end, i32 append,
                                      i32 update_range);
i32 GizmoFileReadGameAnimSet(GAMEANIMSET_s *set, void *world,
                             void (*read_data)(SPINNERANIMOBJ *, u8),
                             u8 version, char *prefix, char *suffix);
static i32 SpinnerFindSpecial(WORLDINFO_s *world, nuhspecial_s *special,
                              char *name);
extern void *g_unk00a958ac;

// FUNCTION: LEGOBATMAN 0x005b30f0
i32 GizSpinner_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  f32 longest = 0.0f;
  if (world->spinners != NULL) {
    NuSpecialFind((nugscn_s *)g_unk00a958ac, &thingsSceneBase,
                  "Spinner_default_Base", 0);
    NuSpecialFind((nugscn_s *)g_unk00a958ac, &g_unk00ab05ac,
                  "Spinner_default_Arm", 0);
    if (world->spinner_count == 0) {
      i32 version = EdFileReadInt();
      world->spinner_count = EdFileReadInt();
      for (i32 index = 0; index < world->spinner_count; ++index) {
        nuhspecial_s special;
        SPINNERANIMOBJ *object;
        i32 length;
        i32 point;
        f32 anim_speed = 1.0f;
        i32 special_missing = 0;
        i32 type = 4;
        u32 state_flags = 0;
        i32 flags = 0;
        char special_name[128] = {0};
        void *parts = world->spinners[index].parts;
        memset(&world->spinners[index], 0, sizeof(SPINNER));
        world->spinners[index].parts = parts;
        length = EdFileReadChar();
        EdFileRead(world->spinners[index].name, length);
        EdFileReadNuVec(&world->spinners[index].position);
        world->spinners[index].s82 = EdFileReadShort();
        memset(special_name, 0, sizeof(special_name));
        length = EdFileReadChar();
        EdFileRead(special_name, length);
        NuSpecialFind(world->scn140, &special, special_name, 0);
        if (NuSpecialExistsFn(&special) == 0) {
          NuSpecialFind((nugscn_s *)g_unk00a958ac, &special, special_name, 0);
          if (NuSpecialExistsFn(&special) == 0)
            special_missing = 1;
        }
        world->spinners[index].special = special;
        i32 num_outputs = EdFileReadChar();
        if (version >= 2) {
          type = EdFileReadChar();
          if (version >= 3) {
            state_flags = (u32)EdFileReadInt() & ~0x360u;
            world->spinners[index].f2d4 = EdFileReadFloat();
            if (version >= 4) {
              anim_speed = EdFileReadFloat();
              if (version >= 11)
                flags = EdFileReadShort();
              else if (version >= 6)
                flags = EdFileReadChar();
            }
          }
        }
        GameAnimSet_RemoveAllObjects(
            (GAMEANIMSET_s *)world->spinners[index].parts);
        if (version >= 5) {
          GizmoFileReadGameAnimSet(
              (GAMEANIMSET_s *)world->spinners[index].parts, world, NULL,
              (u8)version, "Spinner", world->spinners[index].name);
          for (object = ((GAMEANIMSET_s *)world->spinners[index].parts)->nodes;
               object != NULL; object = object->next) {
            if (world->spinners[index].anim_obj == NULL) {
              if (object != NULL && object->animation != NULL) {
                world->spinners[index].anim_obj = object;
                longest = NuFabs(object->f1c - object->f18);
              }
            } else if (object != NULL && object->animation != NULL) {
              f32 duration = NuFabs(object->f1c - object->f18);
              if (duration > longest) {
                longest = duration;
                world->spinners[index].anim_obj = object;
              }
            }
          }
        } else {
          i32 object_count = EdFileReadChar();
          for (i32 i = 0; i < object_count; ++i) {
            f32 start = 1.0f;
            f32 end = 1.0e9f;
            length = EdFileReadChar();
            memset(special_name, 0, sizeof(special_name));
            EdFileRead(special_name, length);
            SpinnerFindSpecial(world, &special, special_name);
            if (version >= 3) {
              start = EdFileReadFloat();
              end = EdFileReadFloat();
            }
            object = GameAnimSet_AddObject(
                (GAMEANIMSET_s *)world->spinners[index].parts, &special, start,
                end, 0, 1);
            if (world->spinners[index].anim_obj == NULL) {
              if (object != NULL && object->animation != NULL) {
                world->spinners[index].anim_obj = object;
                longest = NuFabs(object->f1c - object->f18);
              }
            } else if (object != NULL && object->animation != NULL) {
              f32 duration = NuFabs(object->f1c - object->f18);
              if (duration > longest) {
                longest = duration;
                world->spinners[index].anim_obj = object;
              }
            }
          }
        }
        if (version >= 7) {
          for (point = 0; point < num_outputs; ++point)
            world->spinners[index].output_frames[point] = EdFileReadFloat();
          for (point = num_outputs; point < 8; ++point)
            world->spinners[index].output_frames[point] = -1.0f;
        } else if (world->spinners[index].parts != NULL &&
                   world->spinners[index].anim_obj != NULL) {
          object = (SPINNERANIMOBJ *)world->spinners[index].anim_obj;
          f32 start = object->f18;
          f32 duration = object->f1c - start;
          for (point = 0; point < num_outputs; ++point) {
            f32 frame =
                (i32)(point * (duration / (num_outputs - 1))) + object->f18;
            world->spinners[index].output_frames[point] = frame;
          }
          for (point = num_outputs; point < 8; ++point)
            world->spinners[index].output_frames[point] = -1.0f;
        }
        f32 height = version >= 8 ? EdFileReadFloat() : 0.0f;
        f32 return_speed = version >= 9 ? EdFileReadFloat() : anim_speed;
        if (version >= 10) {
          length = EdFileReadChar();
          if (length != 0) {
            memset(special_name, 0, sizeof(special_name));
            EdFileRead(special_name, length);
            NuSpecialFind(world->scn140, &world->spinners[index].special308,
                          special_name, 0);
            if (NuSpecialExistsFn(&world->spinners[index].special308) == 0)
              memset(&world->spinners[index].special308, 0,
                     sizeof(nuhspecial_s));
          }
        }
        f32 v300 = version >= 12 ? EdFileReadFloat() : 1.0f;
        i32 target_frame;
        if (version >= 13)
          target_frame = EdFileReadInt();
        else if (world->spinners[index].anim_obj != NULL)
          target_frame =
              (i32)((SPINNERANIMOBJ *)world->spinners[index].anim_obj)->f1c;
        else
          target_frame = 0;
        if (special_missing) {
          world->spinners[index].flagsaa &= ~1; // add_gizmo
          Unk_005b2cd0(world->spinners[index].name, special_name);
          --world->spinner_count;
          --index;
          continue;
        }
        FUN_005b2ff0((Unk5b2ff0Obj *)&world->spinners[index]);
        world->spinners[index].type = (u8)type;
        world->spinners[index].f78 = anim_speed;
        world->spinners[index].f2d8 = return_speed;
        world->spinners[index].num_outputs = (u8)num_outputs;
        world->spinners[index].flags84 = state_flags;
        world->spinners[index].flagsaa = (i16)flags;
        world->spinners[index].f98 = height;
        world->spinners[index].f300 = v300;
        world->spinners[index].i2dc = target_frame;
        world->spinners[index].add_gizmo = 1;
        world->spinners[index].flagsaa &= ~0x22; // paused, baa_5
      }
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b39b0
void *GizSpinner_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->spinners = NULL;
  world->spinner_count = 0;
  if (world->current_level->max_spinners != 0) {
    world->spinner_pool =
        Unk00603df0(&world->buf104, &world->bufEnd108, 4,
                    world->current_level->max_spinneranim_objs);
    world->spinners = (SPINNER *)GameBufferAlloc(
        &world->buf104, &world->bufEnd108,
        world->current_level->max_spinners * sizeof(SPINNER));
    for (i32 i = 0; i < world->current_level->max_spinners; i++)
      world->spinners[i].parts =
          Unk00603bc0(&world->buf104, &world->bufEnd108, world->spinner_pool,
                      world->game_anim_sys);
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
  }
  return world->spinners;
}

i32 NuSpecialGetInstanceix(nuhspecial_s *special);
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
void NuMtxSetIdentity(numtx_s *m);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" i16 NewPlatPickupInst(numtx_s *m, i32 type);
extern "C" void PlatInstRotate(i32 id, i32 rotate);
extern "C" i32 NewPlatInst(numtx_s *m, i32 instance);

// GLOBAL: LEGOBATMAN 0x00ab05b8
extern nuhspecial_s thingsSceneBase;
// GLOBAL: LEGOBATMAN 0x0095fe54
extern i32 LEGOTHINGSSCENE_TER_SPINBASE;
// GLOBAL: LEGOBATMAN 0x0095fe58
extern i32 LEGOTHINGSSCENE_TER_SPINARM;

// from saga legoapi/gizmos/door/gizspinner.cpp
// FUNCTION: LEGOBATMAN 0x005b3a90
void GizSpinners_InitTerrain(WORLDINFO_s *world) {
  i32 use_default_terrain = 0;
  if (world->spinners == NULL)
    return;

  for (i32 index = 0; index < world->current_level->max_spinners; ++index) {
    if (world->spinners[index].add_gizmo) {
      i32 instance = NuSpecialGetInstanceix(&world->spinners[index].special);
      FindPlatInst(instance);
      numtx_s matrix;
      NuMtxSetIdentity(&matrix);
      NuMtxSetRotationY(&matrix, 0);
      NuMtxRotateY(&matrix, world->spinners[index].s7c);
      NuMtxTranslate(&matrix, &world->spinners[index].position);
      world->spinners[index].mtx = matrix;

      if (NuSpecialCompare(&world->spinners[index].special, &thingsSceneBase) !=
          0)
        use_default_terrain = 1;
      if (use_default_terrain != 0) {
        if (LEGOTHINGSSCENE_TER_SPINBASE != -1)
          world->spinners[index].platform_id = NewPlatPickupInst(
              &world->spinners[index].mtx, LEGOTHINGSSCENE_TER_SPINBASE);
        else
          world->spinners[index].platform_id = -1;
        for (i32 arm = 0; arm < world->spinners[index].type; ++arm) {
          if (LEGOTHINGSSCENE_TER_SPINARM != -1)
            world->spinners[index].arms[arm].platform_id =
                NewPlatPickupInst(&world->spinners[index].arms[arm].mtx,
                                  LEGOTHINGSSCENE_TER_SPINARM);
          else
            world->spinners[index].arms[arm].platform_id = -1;
          PlatInstRotate(world->spinners[index].arms[arm].platform_id, 1);
        }
      } else {
        world->spinners[index].platform_id =
            (i16)NewPlatInst(&world->spinners[index].mtx, instance);
        for (i32 arm = 0; arm < world->spinners[index].type; ++arm)
          world->spinners[index].arms[arm].platform_id = -1;
      }
    }
  }
}

char *NuSpecialGetName(nuhspecial_s *sp);
int NuSpecialExistsFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane,
                              numtx_s *result);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;

// FUNCTION: LEGOBATMAN 0x005b3ce0
SPINNER *GizSpinner_FindBySpecialName(void *world_ptr, char *name) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL || name == NULL)
    return NULL;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    SPINNER *spinner = &world->spinners[i];
    if (spinner != NULL && spinner->add_gizmo &&
        NuStrCmp(NuSpecialGetName(&spinner->special), name) == 0)
      return spinner;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005b3d70
void GizSpinner_Draw(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  numtx_s reflection;
  if (world->spinners == NULL)
    return;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    EnableShadowMapRendering(0);
    SPINNER *spinner = &world->spinners[i];
    if (!spinner->add_gizmo || (spinner->baa_2 && g_unk009cabf4 == 0))
      continue;
    numtx_s *mtx;
    if (NuSpecialExistsFn(&spinner->special308))
      mtx = NuSpecialGetDrawMtx(&spinner->special308);
    else
      mtx = &spinner->mtx;
    if (NuSpecialExistsFn(&spinner->special)) {
      NuSpecialDrawAt(&spinner->special, mtx);
      if (spinner->type > 0 &&
          NuSpecialCompare(&spinner->special, &thingsSceneBase) != 0 &&
          NuSpecialExistsFn(&g_unk00ab05ac)) {
        for (i32 arm = 0; arm < spinner->type; arm++)
          NuSpecialDrawAt(&g_unk00ab05ac, &spinner->arms[arm].mtx);
      }
    }
    ResetShadowMapRendering();
    if (!(spinner->flags84 & 0x800) || !NuSpecialExistsFn(&spinner->special) ||
        spinner->baa_2)
      continue;
    f32 ground_height = spinner->fa0;
    if (!MatrixReflectionVU0_AXISY(mtx, ground_height,
                                   g_unk00960894->current_level->reflect_y,
                                   &reflection))
      continue;
    NuRndrStartReflectionRender(0);
    NuSpecialDrawAt(&spinner->special, &reflection);
    if (spinner->type > 0 &&
        NuSpecialCompare(&spinner->special, &thingsSceneBase) != 0 &&
        NuSpecialExistsFn(&g_unk00ab05ac)) {
      for (i32 arm = 0; arm < spinner->type; arm++)
        NuSpecialDrawAt(&g_unk00ab05ac, &spinner->arms[arm].mtx);
    }
    NuRndrEndReflectionRender();
  }
}

// FUNCTION: LEGOBATMAN 0x005b3fb0
void GizSpinner_PanelDraw(void *world, void *unused, f32 dt) {}

// FUNCTION: LEGOBATMAN 0x005b3fc0
i32 GizSpinner_GetMaxGizmos(void *world_ptr) {
  return ((WORLDINFO_s *)world_ptr)->current_level->max_spinners;
}

// FUNCTION: LEGOBATMAN 0x005b3fe0
void GizSpinner_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                          void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->spinners == NULL)
    return;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    if (world->spinners[i].add_gizmo && NuStrLen(world->spinners[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->spinners[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005b4070
char *GizSpinner_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((SPINNER *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005b4090
char *GizSpinner_GetOutputName(GIZMO *gizmo, i32 output) {
  SPINNER *spinner = (SPINNER *)gizmo->object;
  if (output < 0 || output > spinner->num_outputs)
    return NULL;
  if (spinner->num_outputs >= 2) {
    f32 pct = (f32)output / (spinner->num_outputs - 1);
    pct *= 100.0f;
    NuIToA((i32)pct, Spinner_OutputNameBuf, 10);
    NuStrCat(Spinner_OutputNameBuf, "%% Complete");
    return Spinner_OutputNameBuf;
  }
  if (spinner->num_outputs != 0) {
    NuStrCpy(Spinner_OutputNameBuf, "100%% Complete");
    return Spinner_OutputNameBuf;
  }
  NuStrCpy(Spinner_OutputNameBuf, "");
  return Spinner_OutputNameBuf;
}

// FUNCTION: LEGOBATMAN 0x005b4140
i32 GizSpinner_GetNumOutputs(GIZMO *gizmo) {
  return ((SPINNER *)gizmo->object)->num_outputs;
}

i32 GameAnimSet_IsAnimationReset(struct GAMEANIMSET_s *set);
i32 GameAnimSet_GetAveragePos(struct GAMEANIMSET_s *set, nuvec_s *position,
                              i32 frame_selection, i32 include_animated,
                              i32 include_static);

// GLOBAL: LEGOBATMAN 0x009604b4
extern i32 g_unk009604b4;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x005b4560
i32 GizSpinner_GetState(SPINNER *spinner) {
  if (GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts))
    return 0;
  return (((struct GAMEANIMSET_s *)spinner->parts)->state == 2) + 1;
}

// FUNCTION: LEGOBATMAN 0x005b4590
i32 GizSpinner_LookAtPos(GameObject_s *object, nuvec_s *position) {
  if (object == NULL || position == NULL)
    return 0;
  if (object->b9db != g_unk009604b4)
    return 0;
  SPINNER *spinner = (SPINNER *)object->techno;
  if (spinner == NULL || !spinner->baa_7)
    return 0;
  return GameAnimSet_GetAveragePos((struct GAMEANIMSET_s *)spinner->parts,
                                   position, 2, 1, 1);
}

void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void AddGameDebris(void *page, i32 id, nuvec_s *pos);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// GLOBAL: LEGOBATMAN 0x0095fe5c
extern i16 GizSpinnerGDeb_Fail[3];

// FUNCTION: LEGOBATMAN 0x005b45e0
void GizSpinner_PushFail(GameObject_s *object, SPINNER *unused) {
  nuvec_s position;
  NewBuzzFrames(object->p112c->pad0, 1, 0);
  position.x = ((SPINNER *)object->techno)->position.x;
  position.y = ((SPINNER *)object->techno)->position.y +
               (qrand() * (1.0f / 65535.0f) * 0.25f + 0.15f);
  position.z = ((SPINNER *)object->techno)->position.z;
  AddGameDebris(g_unk00960894->p138, GizSpinnerGDeb_Fail[1], &position);
  AddGameDebris(g_unk00960894->p138, GizSpinnerGDeb_Fail[2], &position);
  GameAudio_PlaySfx(0x4c, &((SPINNER *)object->techno)->position, 0, 0);
}

typedef struct SPINNERSAVE_s {
  f32 anim_pos;  // 0x00
  u16 s7e;       // 0x04
  u8 stored : 1; // 0x06
  u8 b6_1 : 1;
  u8 b6_2 : 1;
  u8 b6_3 : 5;
  u8 pad7;
} SPINNERSAVE;

f32 GameAnimSet_GetAnimPos(void *object);

static inline SPINNERANIMOBJ *SpinnerAnimObj(SPINNER *spinner) {
  return (SPINNERANIMOBJ *)spinner->anim_obj;
}

// FUNCTION: LEGOBATMAN 0x005b4150
static i32 GizSpinner_WithinOutput(SPINNER *spinner) {
  SPINNERANIMOBJ *obj;
  SPINNERANIM *anim;
  if (spinner == NULL || spinner->parts == NULL ||
      (obj = (SPINNERANIMOBJ *)spinner->anim_obj) == NULL ||
      (anim = obj->anim) == NULL)
    return -1;
  f32 hi = SpinnerAnimObj(spinner)->f18 > SpinnerAnimObj(spinner)->f1c
               ? obj->f18
               : obj->f1c;
  f32 lo = SpinnerAnimObj(spinner)->f18 < SpinnerAnimObj(spinner)->f1c
               ? obj->f18
               : obj->f1c;
  f32 range = hi - lo + 1.0f;
  f32 tolerance = range / 40.0f;
  i32 i;
  for (i = 0; i < spinner->num_outputs - 1; i++) {
    f32 frame = spinner->output_frames[i];
    if (anim->frame < frame + tolerance && anim->frame > frame - tolerance)
      return i;
  }
  if (anim->frame < range + tolerance && anim->frame > range - tolerance)
    return spinner->num_outputs - 1;
  return -1;
}

i32 GameAnimSet_Stop(GAMEANIMSET_s *set);
void GameAnimSet_JumpToPosUnk00604b80(void *set, f32 pos);
i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

// FUNCTION: LEGOBATMAN 0x005b4270
static void SpinnerSeekOutput(SPINNER *spinner, i32 output) {
  SPINNERANIMOBJ *obj;
  SPINNERANIM *anim;
  if (spinner == NULL || spinner->parts == NULL ||
      (obj = (SPINNERANIMOBJ *)spinner->anim_obj) == NULL ||
      (anim = obj->anim) == NULL || output == -1 || (spinner->flags84 & 0x40))
    return;
  f32 rate = anim->rate;
  u32 flags = spinner->flags84;
  i32 direction = ((flags & 2) != 0 && (flags & 4) == 0) ||
                          ((flags & 2) == 0 && (flags & 4) != 0)
                      ? 1
                      : -1;
  f32 hi = obj->f18 > obj->f1c ? obj->f18 : obj->f1c;
  f32 lo = obj->f18 < obj->f18 ? obj->f18 : obj->f18;
  f32 length = (f64)hi - lo + 1.0;
  f32 target;
  if (spinner->num_outputs == 1) {
    target = 1.0f;
  } else {
    target =
        ((f64)spinner->output_frames[output] - obj->f18) / ((f64)length - 1.0);
  }
  target = target < 0.0f ? 0.0f : (target > 100.0 ? 100.0f : target);
  f32 duration = NuFabs(length / ((f64)spinner->f78 * rate * 60.0));
  f32 frequency = NuFabs(60.0 * spinner->f78 * rate / length);
  f32 difference = NuFabs((f64)target - spinner->f70);
  if (difference < 0.001f) {
    GameAnimSet_Stop((GAMEANIMSET_s *)spinner->parts);
    GameAnimSet_JumpToPosUnk00604b80(spinner->parts, target);
    f32 rotation = (f64)duration * 30.0;
    rotation = rotation / length;
    rotation = rotation * (length / 100.0);
    spinner->s7c = (u16)((i32)(direction * ((f64)target * 100.0 * rotation *
                                            65536.0 / 360.0)) +
                         spinner->s82);
  } else if (spinner->f70 > target) {
    GameAnimSet_Play((GAMEANIMSET_s *)spinner->parts, -0.25f, 1);
    spinner->s7c -= (i32)(direction * ((f64)frequency * difference * 5461.0));
  } else if (target > spinner->f70) {
    GameAnimSet_Play((GAMEANIMSET_s *)spinner->parts, 0.25f, 1);
    spinner->s7c += (i32)(direction * ((f64)frequency * difference * 5461.0));
  }
}

// FUNCTION: LEGOBATMAN 0x005b46a0
i32 FUN_005b46a0(SPINNER *spinner, i32 context) {
  f32 frame_time = FRAMETIME;
  i32 rotation_step = (i32)((f64)frame_time * 5461.0);
  i32 result = 0;
  if ((spinner->flags84 & 8) == 0)
    return 0;
  spinner->flags84 &= ~(0x100 | 0x200);

  if ((spinner->flags84 & 0x20) != 0) {
    spinner->flags84 &= ~0x20;
  } else {
    i32 at_start =
        GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts);
    i32 at_end = ((GAMEANIMSET_s *)spinner->parts)->state == 2;
    u32 flags = spinner->flags84;
    i32 clear_context = 0;
    i32 stop = 0;
    i32 at_limit = 0;
    u32 end_flag = flags & 0x400;

    if (context == 0x1e) {
      if ((flags & 4) != 0) {
        if (at_start != 0) {
          at_limit = 1;
        } else if (at_end && end_flag != 0) {
          clear_context = 1;
          stop = 1;
        }
      } else if (at_end) {
        at_limit = 1;
      }
      if (at_limit && ((GAMEANIMSET_s *)spinner->parts)->object_count != 0) {
        stop = 1;
      }
      if (!stop) {
        if ((flags & 2) != 0) {
          spinner->s7c += rotation_step;
        } else {
          spinner->s7c -= rotation_step;
        }
        spinner->flags84 = flags | 0x40;
        result = 1;
      } else {
        flags &= ~0x40;
        spinner->flags84 = flags;
        if ((flags & 2) != 0) {
          flags |= 0x100;
        } else {
          flags |= 0x200;
        }
        spinner->flags84 = flags;
        if (clear_context != 0) {
          context = -1;
        }
      }
    } else {
      if ((flags & 4) != 0) {
        if (at_end) {
          at_limit = 1;
        }
      } else if (at_start != 0) {
        at_limit = 1;
      } else if (at_end && end_flag != 0) {
        clear_context = 1;
        stop = 1;
      }
      if (at_limit && ((GAMEANIMSET_s *)spinner->parts)->object_count != 0) {
        stop = 1;
      }
      if (!stop) {
        if ((flags & 2) != 0) {
          spinner->s7c -= rotation_step;
        } else {
          spinner->s7c += rotation_step;
        }
        spinner->flags84 = flags | 0x40;
        result = 1;
      } else {
        flags &= ~0x40;
        spinner->flags84 = flags;
        if ((flags & 2) != 0) {
          flags |= 0x200;
        } else {
          flags |= 0x100;
        }
        spinner->flags84 = flags;
        if (clear_context != 0) {
          context = -1;
        }
      }
    }
  }

  if (RotDiff(spinner->s7c, spinner->s80) >= 0)
    spinner->flags84 &= ~1;
  else
    spinner->flags84 |= 1;
  spinner->s7e = spinner->s7c;
  spinner->f90 = 0.0f;
  spinner->s80 = spinner->s7c;
  spinner->b89 = context;
  return result;
}

struct SpinnerAnimObj5b4870 {
  char pad0[0x68];
  GAMEANIMSET_s *set;
  char pad6c[0x78 - 0x6c];
  f32 f78;

  i16 s7c;
  i16 s7e;
  i16 s80;
  char pad82[2];
  u32 flags;
  char pad88;
  u8 b89;
  char pad8a;
  u8 b8b;
  char pad8c[4];
  f32 f90;
};

i32 GameAnimSet_GetVisibility(GAMEANIMSET_s *set);
i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);
extern f32 g_unk008510d4;

// FUNCTION: LEGOBATMAN 0x005b4870
i32 FUN_005b4870(SpinnerAnimObj5b4870 *p, i32 dir) {
  if ((p->flags & 0x4000) != 0 && dir != 0x1e) {
    return 2;
  }
  if ((p->flags & 0x8000) != 0 && dir != 0x1f) {
    return 2;
  }
  if (p->s7c != p->s7e || p->f90 > 0.0f || p->set == 0 || p->b89 != 0xff) {
    return 0;
  }
  if (GameAnimSet_GetVisibility(p->set) != 2) {
    return 1;
  }

  f32 speed;
  if ((dir == 0x1e && (p->flags & 4) == 0) ||
      (dir != 0x1e && (p->flags & 4) != 0)) {
    if (p->set->state == 2) {
      return 2;
    }
    speed = p->f78;
    if (dir == 0x1e) {
      if ((p->flags & 2) != 0) {
        p->flags |= 1;
      } else {
        p->flags &= ~1;
      }
    } else {
      if ((p->flags & 2) == 0) {
        p->flags |= 1;
      } else {
        p->flags &= ~1;
      }
    }
  } else {
    if (GameAnimSet_IsAnimationReset(p->set) != 0) {
      return 2;
    }
    speed = -p->f78;
    if (dir == 0x1f) {
      if ((p->flags & 2) == 0) {
        p->flags |= 1;
      } else {
        p->flags &= ~1;
      }
    } else {
      if ((p->flags & 2) != 0) {
        p->flags |= 1;
      } else {
        p->flags &= ~1;
      }
    }
  }

  i32 step = 0x10000 / p->b8b;
  if (p->flags & 1) {
    p->s7e = p->s7c + step;
  } else {
    p->s7e = p->s7c - step;
  }
  GameAnimSet_Play(p->set, speed, 1);
  p->f90 = g_unk008510d4;
  p->s80 = p->s7c;
  return 3;
}

// FUNCTION: LEGOBATMAN 0x005b49d0
i32 GizSpinner_FillRingPoints(char *obj, f32 *out, f32 *out2) {
  if (obj == NULL)
    return 0;
  i32 mode = *(u32 *)(obj + 0x84) & 6;
  if (*(u8 *)(obj + 0x8b) == 0)
    return 0;
  f32 h = *(f32 *)(obj + 0x98) + *(f32 *)(obj + 0x60);
  i32 step = 0x10000 / *(u8 *)(obj + 0x8b);
  u16 a = *(u16 *)(obj + 0x8c) + *(u16 *)(obj + 0x82) + *(u16 *)(obj + 0x7c) +
          0x8000;
  i32 ang = a;
  i32 ang2;
  if (mode != 0 && mode != 6)
    ang2 = (u16)(ang - 0x4000);
  else
    ang2 = (u16)(ang + 0x4000);
  i32 i;
  for (i = 0; i < *(u8 *)(obj + 0x8b); i++, ang += step) {
    if (out2 != NULL) {
      out2[i * 3] = NuSinApprox((u16)ang2);
      out2[i * 3 + 1] = 0.0f;
      out2[i * 3 + 2] = NuSinApprox((u16)ang2 + 0x4000);
    }
    if (out != NULL) {
      out[i * 3] =
          NuSinApprox((u16)ang) * *(f32 *)(obj + 0x94) + *(f32 *)(obj + 0x5c);
      out[i * 3 + 1] = h;
      out[i * 3 + 2] = NuSinApprox((u16)ang + 0x4000) * *(f32 *)(obj + 0x94) +
                       *(f32 *)(obj + 0x64);
    }
    ang2 += step;
  }
  return i;
}

// FUNCTION: LEGOBATMAN 0x005b4b20
// differs: the 0x7e copy loads with `mov ax`, orig `movzx eax`; the two later
// argument loads pick another register.
void GizSpinner_StoreProgressData(void *world_ptr, void *unused,
                                  void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SPINNERSAVE *progress = (SPINNERSAVE *)progress_ptr;
  SPINNER *spinner;
  i32 index;
  if (progress == NULL) {
    return;
  }
  if (world->spinners == NULL) {
    return;
  }
  for (index = 0; index < world->current_level->max_spinners; ++index) {
    if (world->spinners[index].flagsaa & 1) {
      spinner = &world->spinners[index];
      progress[index].stored = 1;
      progress[index].s7e = spinner->s7e;
      progress[index].b6_2 = (spinner->flagsaa & 2) == 0;
      progress[index].b6_1 = (spinner->flagsaa & 4) == 0;
      if (GameAnimSet_IsAnimationReset(
              (struct GAMEANIMSET_s *)spinner->parts)) {
        progress[index].anim_pos = 0.0f;
      }
      if (((struct GAMEANIMSET_s *)spinner->parts)->state == 2) {
        progress[index].anim_pos = 1.0f;
      } else if (spinner->parts != NULL) {
        progress[index].anim_pos = GameAnimSet_GetAnimPos(spinner->anim_obj);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005b4c10
void *GizSpinner_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(SPINNERPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005b4c30
void GizSpinner_ClearProgress(void *world, void *progress_ptr) {
  SPINNERPROGRESS *progress = (SPINNERPROGRESS *)progress_ptr;
  if (progress != NULL)
    memset(progress, 0, sizeof(SPINNERPROGRESS));
}

void Unk00604b40(void *parts);

i32 GameAnimSet_JumpToEnd(void *set);
void GameAnimSet_JumpToPosUnk00604b80(void *set, f32 pos);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" void NewTerrPlatformsOff(void);
extern "C" i32 ShadowInfo(void);
int NuSpecialExistsFn(nuhspecial_s *sp);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;

// FUNCTION: LEGOBATMAN 0x005b4c50
static void GizSpinner_ResetUnk005b4c50(SPINNER *spinner, SPINNERSAVE *save) {
  if (save != NULL && save->stored) {
    spinner->s7c = save->s7e;
    if (save->anim_pos == 1.0f)
      GameAnimSet_JumpToEnd(spinner->parts);
    else
      GameAnimSet_JumpToPosUnk00604b80(spinner->parts, save->anim_pos);
    if (save->b6_2)
      spinner->flagsaa &= ~2;
    else
      spinner->flagsaa |= 2;
    if (save->b6_1)
      spinner->flagsaa &= ~4;
    else
      spinner->flagsaa |= 4;
  } else {
    spinner->s7c = spinner->s82;
    GameAnimSet_JumpToPosUnk00604b80(spinner->parts, 0.0f);
  }
  spinner->f90 = 0.0f;
  spinner->s7e = spinner->s7c;
  spinner->s80 = spinner->s7c;
  spinner->b89 = 0xff;
  spinner->b8a = GizSpinner_GetState(spinner);
  spinner->flags84 = (spinner->flags84 & ~0x300) | 0x10;
  NuMtxSetRotationY(&spinner->mtx, spinner->s82);
  NuMtxTranslate(&spinner->mtx, &spinner->position);
  NewTerrPlatformsOff();
  if (NuSpecialExistsFn(&spinner->special))
    spinner->fa0 = GameShadow(NULL, &spinner->position, g_unk009ca98c, -1);
  else
    spinner->fa0 = 2000000.0f;
  if (spinner->fa0 != 2000000.0f && ShadowInfo() == 2)
    spinner->flags84 |= 0x800;
}

// FUNCTION: LEGOBATMAN 0x005b4dc0
void GizSpinner_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo == NULL)
    return;
  SPINNER *spinner = (SPINNER *)gizmo->object;
  if (active) {
    if (spinner->paused) {
      spinner->f70 = 0.0f;
      spinner->s7c = spinner->s82;
      Unk00604b40(spinner->parts);
    }
    spinner->flagsaa &= ~0x22;
    spinner->flags84 &= ~0x20;
  } else {
    spinner->paused = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x005b4e20
nuvec_s *GizSpinner_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return NULL;
  return &((SPINNER *)gizmo->object)->position;
}

extern "C" i32 DeletePlatinst(i32 index);
void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position,
                                    f32 radius, f32 extent_x, f32 extent_z,
                                    u16 angle, i32 shape, f32 duration);
void GameAntinode_UnregisterAntiNode(void *system, void *node);

// FUNCTION: LEGOBATMAN 0x005b4e40
static void SpinnerSetVisibilityUnk005b4e40(SPINNER *spinner, i32 visible) {
  numtx_s matrix;
  if (visible != 0) {
    spinner->flagsaa &= ~4;
    if (spinner->platform_id == -1) {
      i32 instance = NuSpecialGetInstanceix(&spinner->special);
      FindPlatInst(instance);
      NuMtxSetIdentity(&matrix);
      NuMtxSetRotationY(&matrix, 0);
      NuMtxRotateY(&matrix, spinner->s7c);
      NuMtxTranslate(&matrix, &spinner->position);
      spinner->mtx = matrix;
      if (NuSpecialCompare(&spinner->special, &thingsSceneBase) != 0) {
        if (LEGOTHINGSSCENE_TER_SPINBASE != -1)
          spinner->platform_id =
              NewPlatPickupInst(&spinner->mtx, LEGOTHINGSSCENE_TER_SPINBASE);
        else
          spinner->platform_id = -1;
        for (i32 arm = 0; arm < spinner->type; ++arm) {
          if (LEGOTHINGSSCENE_TER_SPINARM != -1)
            spinner->arms[arm].platform_id = NewPlatPickupInst(
                &spinner->arms[arm].mtx, LEGOTHINGSSCENE_TER_SPINARM);
          else
            spinner->arms[arm].platform_id = -1;
          PlatInstRotate(spinner->arms[arm].platform_id, 1);
        }
      } else {
        spinner->platform_id = (i16)NewPlatInst(&spinner->mtx, instance);
      }
    }
    if (spinner->antinode == NULL) {
      spinner->antinode =
          spinner->uflagsaa & 0x100
              ? (SpinnerAntiNode *)GameAntinode_RegisterAntiNode(
                    g_unk00960894->game_antinode_sys, &spinner->position,
                    0.165f, 1.0f, 1.0f, spinner->s7c, 0, 0.0f)
              : (SpinnerAntiNode *)GameAntinode_RegisterAntiNode(
                    g_unk00960894->game_antinode_sys, &spinner->position, 0.66f,
                    1.0f, 1.0f, spinner->s7c, 0, 0.0f);
      spinner->antinode->flags37 |= 8;
    }
  } else {
    spinner->flagsaa |= 4;
    DeletePlatinst(spinner->platform_id);
    spinner->platform_id = -1;
    for (i32 arm = 0; arm < spinner->type; ++arm) {
      if (spinner->arms[arm].platform_id != -1) {
        DeletePlatinst(spinner->arms[arm].platform_id);
        spinner->arms[arm].platform_id = -1;
      }
    }
    if (spinner->antinode != NULL) {
      GameAntinode_UnregisterAntiNode(g_unk00960894->game_antinode_sys,
                                      spinner->antinode);
      spinner->antinode = NULL;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005b5090
void GizSpinner_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    SpinnerSetVisibilityUnk005b4e40((SPINNER *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x005b50b0
void GizSpinner_GetSpinnerPos(SPINNER *spinner, nuvec_s *position) {
  if (position != NULL && spinner != NULL)
    *position = spinner->position;
}

// FUNCTION: LEGOBATMAN 0x005b50e0
i32 GizSpinner_UsingSpecial(GIZMO **out, void *world_ptr, i32 max, char *name) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 type_id = -1;
  i32 count = 0;
  nuhspecial_s special;
  if (out == NULL || world == NULL || world->spinners == NULL)
    return 0;
  NuSpecialFind(world->scn140, &special, name, 0);
  if (NuSpecialExistsFn(&special) == 0)
    return 0;
  SPINNER *spinner = world->spinners;
  for (i32 i = 0; i < world->current_level->max_spinners; i++, spinner++) {
    if (count >= max)
      break;
    if (world->spinners[i].add_gizmo) {
      i32 searching = 1;
      for (SPINNERANIMOBJ *node = ((GAMEANIMSET_s *)spinner->parts)->nodes;
           node != NULL && searching; node = node->next) {
        if (NuSpecialCompare(&special, &node->special) != 0) {
          GIZMO *gizmo = GizmoFindByName(world->gizmoSys2b0c, type_id, name);
          if (gizmo != NULL) {
            type_id = gizmo->type_id;
            out[count++] = gizmo;
            searching = 0;
          }
        }
      }
    }
  }
  return count;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// The bolt-type fields the spinners' bolt hit and auto-aim read.
struct BoltTypeKw_s {
  u8 pad0[0x58];
  u64 flags58; // 0x58
  u8 pad60[0x64 - 0x60];
  f32 near_distance_squared; // 0x64
  f32 mid_distance_squared;  // 0x68
  u16 near_angle;            // 0x6c
  u16 mid_angle;             // 0x6e
  u16 far_angle;             // 0x70
};

struct BOLT_s {
  BoltTypeKw_s *type;
  GameObject_s *owner; // 0x04
  u8 pad8[0x88 - 8];
  nuvec_s position; // 0x88
  u8 pad94[0xa0 - 0x94];
  nuvec_s velocity; // 0xa0
  u8 padac[0x100 - 0xac];
  u16 platform_id; // 0x100
  u8 pad102[0x106 - 0x102];
  i8 b106; // 0x106
  u8 pad107[0x120 - 0x107];
  nuvec_s normal; // 0x120
};

void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void Bolt_AddDeflectedBolt(BOLT_s *bolt, nuvec_s *incoming, nuvec_s *normal,
                           u8 *flags);
void Bolt_PlayHitSfx(BOLT_s *bolt);

// FUNCTION: LEGOBATMAN 0x005b5230
static void FUN_005b5230(SPINNER *spinner, BOLT_s *bolt, u8 *hit_flags) {
  GameObject_s *owner = bolt->owner;
  if (spinner == NULL || (spinner->flags84 & 8))
    return;
  i32 state = FUN_005b4870((SpinnerAnimObj5b4870 *)spinner, bolt->b106);
  if ((state == 2 || state == 1) && hit_flags != NULL) {
    GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
    Bolt_AddDeflectedBolt(bolt, &bolt->velocity, &bolt->normal, hit_flags);
  }
  NewRumble(owner->p112c->pad0, 0.5f, 0);
  Bolt_PlayHitSfx(bolt);
}

// FUNCTION: LEGOBATMAN 0x005b52c0
i32 FUN_005b52c0(WORLDINFO_s *world, void *unused, BOLT_s *bolt,
                 u8 *hit_flags) {
  SPINNER *spinner = world->spinners;
  i32 count = world->spinner_count;
  for (i32 i = 0; i < count; i++, spinner++) {
    if (spinner != NULL && spinner->add_gizmo && !spinner->baa_2) {
      if (spinner->paused || spinner->baa_5 ||
          (spinner->baa_9 && !(bolt->type->flags58 & 0x200000000ULL))) {
        if ((u16)spinner->platform_id == bolt->platform_id)
          return 1;
      }
      if ((u16)spinner->platform_id == bolt->platform_id) {
        FUN_005b5230(spinner, bolt, hit_flags);
        return 1;
      }
      for (i32 arm = 0; arm < spinner->type; arm++) {
        if ((u16)spinner->arms[arm].platform_id == bolt->platform_id) {
          FUN_005b5230(spinner, bolt, hit_flags);
          return 1;
        }
      }
    }
  }
  return 0;
}

struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);

typedef struct GIZMOSET_s {
  struct GIZMOTYPE_s *type; // 0x00
  i32 count;                // 0x04
  i32 max_count;            // 0x08
  GIZMO *gizmos;            // 0x0c
  void *data;               // 0x10
} GIZMOSET;

struct GIZMOSYS_s {
  GIZMOSET *sets; // 0x00
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
extern nuvec_s v000;
extern nuvec_s v001;
extern i32 spinner_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x005b53b0
i32 *FUN_005b53b0(void *unused_set, f32 *unused_point, nuvec_s *result_position,
                  nuvec_s *result_velocity, void *unused, nuvec_s *position,
                  nuvec_s *direction, f32 radius, f32 range_squared,
                  i32 directional, i32 unused_a, i32 bolt_id) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  GIZMO *result = NULL;
  BoltTypeKw_s *bolt_type =
      BoltType_FindByID(bolt_id, (BTWorld_s *)g_unk00960894);
  nuvec_s target_position = v000;
  nuvec_s aim = *direction;
  if (world->spinners == NULL || bolt_type == NULL) {
    return NULL;
  }
  f32 best_alignment = 0.0f;
  nuvec_s minimum;
  nuvec_s maximum;
  minimum.x = position->x - radius;
  minimum.z = position->z - radius;
  maximum.x = position->x + radius;
  maximum.z = position->z + radius;
  i32 index = 0;
  GIZMOSET *set = &world->gizmoSys2b0c->sets[spinner_gizmotype_id];
  for (; index < set->count;
       ++index, set = &world->gizmoSys2b0c->sets[spinner_gizmotype_id]) {
    GIZMO *gizmo = &set->gizmos[index];
    SPINNER *spinner = &world->spinners[index];
    if ((spinner->uflagsaa & 1) == 0 || (spinner->uflagsaa & 0x26) != 0 ||
        (spinner->flags84 & 8) != 0 || spinner->position.x < minimum.x ||
        spinner->position.x > maximum.x || spinner->position.z < minimum.z ||
        spinner->position.z > maximum.z) {
      continue;
    }
    target_position.y = spinner->position.y + spinner->f98;
    u16 step =
        spinner->type != 0 ? (u16)(0x10000 / spinner->type) : (u16)0x4000;
    u16 angle = (u16)(spinner->s8c + spinner->s82 + spinner->s7c + 0x8000);
    u16 tangent_angle = (u16)(angle + 0x4000);
    for (i32 arm = 0; arm < spinner->type;
         ++arm, angle += step, tangent_angle += step) {
      target_position.x =
          spinner->position.x + NuSinApprox(angle) * spinner->f94;
      target_position.z =
          spinner->position.z + NuCosApprox(angle) * spinner->f94;
      nuvec_s tangent;
      tangent.x = NuSinApprox(tangent_angle);
      tangent.z = NuCosApprox(tangent_angle);
      nuvec_s facing;
      f32 alignment;
      if (directional == 0) {
        NuVecRotateY(&facing, &v001,
                     NuAtan2D(spinner->position.x - position->x,
                              spinner->position.z - position->z));
        alignment = NuFabs(facing.z * tangent.z + facing.x * tangent.x);
      } else {
        alignment = NuFabs(direction->z * tangent.z + direction->x * tangent.x);
      }
      if (!(alignment > NuSinApprox(0x6000))) {
        continue;
      }
      nuvec_s delta;
      f32 distance = NuVecDistSqr(&target_position, position, &delta);
      if (!(distance < range_squared)) {
        continue;
      }
      if (directional == 0) {
        NuVecRotateY(&aim, &v001,
                     NuAtan2D(target_position.x - position->x,
                              target_position.z - position->z));
      } else {
        aim = *direction;
      }
      NuVecNorm(&delta, &delta);
      f32 dot = NuVecDot(&delta, &aim);
      u16 target_angle;
      if (distance < bolt_type->near_distance_squared && directional != 0) {
        target_angle = bolt_type->near_angle;
      } else if (bolt_type->mid_distance_squared > distance) {
        target_angle = bolt_type->mid_angle;
      } else {
        target_angle = bolt_type->far_angle;
      }
      if (!(dot > NuCosApprox(target_angle))) {
        continue;
      }
      NuVecRotateY(&delta, &v001,
                   NuAtan2D(target_position.x - position->x,
                            target_position.z - position->z));
      alignment = delta.x * aim.x + delta.z * aim.z;
      if (!(alignment > best_alignment)) {
        continue;
      }
      best_alignment = alignment;
      *result_velocity = v000;
      *result_position = target_position;
      result = gizmo;
    }
  }
  return (i32 *)result;
}

// FUNCTION: LEGOBATMAN 0x005b5900
SPINNER *GizSpinner_Find(WORLDINFO_s *world, nuvec_s *position,
                         i32 include_pushed) {
  f32 best = 1.5625f;
  SPINNER *found = NULL;
  nuvec_s spinner_pos;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    SPINNER *spinner = &world->spinners[i];
    if ((spinner->uflagsaa & 1) && !(spinner->uflagsaa & 0x26) &&
        (include_pushed || !(spinner->flags84 & 8))) {
      spinner_pos = spinner->position;
      f32 distance = NuVecDistSqr(position, &spinner_pos, NULL);
      if (distance < best) {
        best = distance;
        found = spinner;
      }
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005b59e0
SPINNER *GizSpinner_FindNearest(nuvec_s *position, WORLDINFO_s *world,
                                f32 *distance_out) {
  f32 best = 1000000000.0f;
  SPINNER *found = NULL;
  nuvec_s spinner_pos;
  if (world->spinners == NULL)
    return NULL;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    SPINNER *spinner = &world->spinners[i];
    if ((spinner->uflagsaa & 1) && !(spinner->uflagsaa & 0x26)) {
      spinner_pos = spinner->position;
      f32 distance = NuVecDistSqr(position, &spinner_pos, NULL);
      if (distance < best) {
        best = distance;
        found = spinner;
      }
    }
  }
  if (distance_out != NULL)
    *distance_out = best;
  return found;
}

// FUNCTION: LEGOBATMAN 0x005b5ac0
i32 GizSpinner_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  SPINNER *spinner = (SPINNER *)gizmo->object;
  if (spinner != NULL)
    return GizSpinner_WithinOutput(spinner) == output;
  return 0;
}

extern "C" f32 NuFsqrt(f32 f);
i32 qrand(void);
f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET_s *set);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
void GameCam_Judder(struct GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x0095f624
extern struct GAMECAMERA_s *GameCam;

// FUNCTION: LEGOBATMAN 0x005b5ae0
void GizSpinner_Update(SPINNER *spinner) {
  u32 flags = spinner->flags84;
  i32 no_judder = flags & 0x10;
  flags &= ~0x10;
  i32 nudge_positive = flags & 0x100;
  i32 nudge_negative = flags & 0x200;
  flags &= ~0x300;
  spinner->flags84 = flags;
  i32 stopped = 0;
  if (flags & 0x20) {
    GameAnimSet_Stop((GAMEANIMSET_s *)spinner->parts);
    stopped = 1;
  }
  nuvec_s minimum;
  nuvec_s maximum;
  minimum.x = spinner->position.x - spinner->f9c;
  maximum.x = spinner->f9c + spinner->position.x;
  minimum.z = spinner->position.z - spinner->f9c;
  maximum.z = spinner->f9c + spinner->position.z;
  if (!(spinner->flags84 & 0xc)) {
    GameObject_s *object = Obj;
    for (i32 index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
      if (!(object->flags1fc & 1) || !(object->flags1fc & 0x1000) ||
          object->b257 != 0 || (object->flags130c & 0x20) ||
          (CInfo[object->b9db].flags & 0x40000000) ||
          (CInfo[object->b9db].flags & 0x8000) ||
          minimum.x > object->collision_max.x ||
          maximum.x < object->collision_min.x ||
          minimum.z > object->collision_max.z ||
          maximum.z < object->collision_min.z)
        continue;
      f32 radius = (f32)(object->radius + (spinner->f9c + 0.5));
      f32 dx = object->position.x - spinner->position.x;
      f32 dz = object->position.z - spinner->position.z;
      f32 radius_squared = radius * radius;
      if (!(dx * dx + dz * dz < radius_squared))
        continue;
      u16 radial = dx != 0.0f || dz != 0.0f ? NuAtan2D(dx, dz) : qrand();
      u16 movement;
      f32 speed;
      if (object->velocity.x == 0.0f && object->velocity.z == 0.0f) {
        movement = object->yaw58;
        speed = object->p54->p24->tiptoe_speed;
      } else {
        movement = NuAtan2D(object->velocity.x, object->velocity.z);
        speed = NuFsqrt(object->velocity.x * object->velocity.x +
                        object->velocity.z * object->velocity.z);
        if (speed < object->p54->p24->tiptoe_speed)
          speed = object->p54->p24->tiptoe_speed;
        else if (speed < object->p54->p24->run_speed)
          speed = object->p54->p24->run_speed;
      }
      if (RotDiff(radial, movement) < 0)
        radial += 0xcaab;
      else
        radial += 0x3555;
      object->velocity.x = NuSinApprox(radial) * speed;
      object->velocity.z = NuCosApprox(radial) * speed;
    }
  }
  if (stopped) {
    spinner->b89 = 0xff;
    spinner->f70 =
        GameAnimSet_GetCompletionRatio((GAMEANIMSET_s *)spinner->parts);
    return;
  } else {
    i32 previous_state = spinner->b8a;
    i32 direction = 0;
    SPINNERANIMOBJ *obj = (SPINNERANIMOBJ *)spinner->anim_obj;
    if (obj != NULL && ((GAMEANIMSET_s *)spinner->parts)->state != 2 &&
        spinner->i2dc != 0) {
      if (obj->f18 < obj->f1c) {
        if (obj->anim->frame >= spinner->i2dc)
          direction = 1;
      } else if (obj->f18 > obj->f1c) {
        if (obj->anim->frame <= spinner->i2dc)
          direction = -1;
      } else {
        direction = 0;
      }
    }
    f32 play_speed;
    if (spinner->f90 > 0.0f) {
      f32 remaining = spinner->f90 - FRAMETIME;
      spinner->f90 = remaining;
      if (remaining <= 0.0f) {
        spinner->s7c = spinner->s7e;
        GameAnimSet_Stop((GAMEANIMSET_s *)spinner->parts);
        spinner->f90 = 0.0f;
      } else {
        f32 phase = (f32)(1.0 - remaining * 4.0);
        f32 blend = NuSinApprox((i32)(phase * 16384.0));
        i32 difference = RotDiff(spinner->s80, spinner->s7e);
        if ((spinner->flags84 & 1) && difference < 0)
          difference += 0x10000;
        else if (!(spinner->flags84 & 1) && difference > 0)
          difference -= 0x10000;
        spinner->s7c = (u16)(difference * blend + spinner->s80);
      }
    } else if (direction != 0) {
      if ((spinner->flags84 & 6) != 0 && (spinner->flags84 & 6) != 6)
        spinner->s7c +=
            (u16)(spinner->f2d8 / spinner->f78 * (FRAMETIME * 5461.0));
      else
        spinner->s7c +=
            (u16)(spinner->f2d8 / spinner->f78 * (FRAMETIME * -5461.0));
      if ((direction > 0 && !(spinner->flags84 & 4)) ||
          (direction < 0 && (spinner->flags84 & 4)))
        play_speed =
            ((GAMEANIMSET_s *)spinner->parts)->state == 2 ? 0.0f : spinner->f78;
      else
        play_speed =
            GameAnimSet_IsAnimationReset((GAMEANIMSET_s *)spinner->parts)
                ? 0.0f
                : -spinner->f78;
      if (play_speed != 0.0f)
        GameAnimSet_Play((GAMEANIMSET_s *)spinner->parts, play_speed, 1);
      else
        GameAnimSet_Stop((GAMEANIMSET_s *)spinner->parts);
    } else if (spinner->b89 != 0xff && MiniCutCam == 0) {
      if ((spinner->b89 == 0x1e && !(spinner->flags84 & 4)) ||
          (spinner->b89 != 0x1e && (spinner->flags84 & 4)))
        play_speed =
            ((GAMEANIMSET_s *)spinner->parts)->state == 2 ? 0.0f : spinner->f78;
      else
        play_speed =
            GameAnimSet_IsAnimationReset((GAMEANIMSET_s *)spinner->parts)
                ? 0.0f
                : -spinner->f78;
      if (play_speed != 0.0f)
        GameAnimSet_Play((GAMEANIMSET_s *)spinner->parts, play_speed, 1);
      else
        GameAnimSet_Stop((GAMEANIMSET_s *)spinner->parts);
    } else if ((spinner->uflagsaa & 0x10) &&
               (!(spinner->flags84 & 0x400) ||
                ((GAMEANIMSET_s *)spinner->parts)->state != 2) &&
               spinner->f90 <= 0.0f) {
      if (spinner->f90 > -0.0f) {
        spinner->f90 -= FRAMETIME;
        GameAnimSet_Stop((GAMEANIMSET_s *)spinner->parts);
      } else {
        if (GameAnimSet_IsAnimationReset((GAMEANIMSET_s *)spinner->parts)) {
          play_speed = 0.0f;
        } else {
          play_speed = -spinner->f2d8;
          if ((spinner->flags84 & 6) != 0 && (spinner->flags84 & 6) != 6)
            spinner->s7c +=
                (u16)(spinner->f2d8 / spinner->f78 * (FRAMETIME * -5461.0));
          else
            spinner->s7c +=
                (u16)(spinner->f2d8 / spinner->f78 * (FRAMETIME * 5461.0));
        }
        if (play_speed != 0.0f)
          GameAnimSet_Play((GAMEANIMSET_s *)spinner->parts, play_speed, 1);
        else
          GameAnimSet_Stop((GAMEANIMSET_s *)spinner->parts);
      }
    } else if ((((GAMEANIMSET_s *)spinner->parts)->b0a & 1) ||
               (spinner->flags84 & 0x40)) {
      GameAnimSet_Stop((GAMEANIMSET_s *)spinner->parts);
      spinner->flags84 &= ~0x40;
    }
    numtx_s matrix;
    NuMtxSetRotationYInline((f32 *)&matrix, spinner->s7c);
    if (nudge_positive)
      NuMtxRotateYInline((f32 *)&matrix, 0x222);
    else if (nudge_negative)
      NuMtxRotateYInline((f32 *)&matrix, -0x222);
    NuMtxTranslate(&matrix, &spinner->position);
    spinner->b8a = GameAnimSet_IsAnimationReset((GAMEANIMSET_s *)spinner->parts)
                       ? 0
                       : (((GAMEANIMSET_s *)spinner->parts)->state == 2) + 1;
    if (!no_judder && previous_state == 1 && spinner->b8a != 1) {
      NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
      GameCam_Judder(GameCam, -0.2f, 0, NULL);
      GameAudio_PlaySfx(0x4c, &spinner->position, 0, 0);
      spinner->flags84 |= 0x2000;
    }
  }
  spinner->b89 = 0xff;
  spinner->f70 =
      GameAnimSet_GetCompletionRatio((GAMEANIMSET_s *)spinner->parts);
}

i32 GizSpinner_Load(void *world, void *unused);
void GizSpinners_Update(void *world, void *unused, f32 dt);
void GizSpinner_Draw(void *world, void *unused, f32 dt);
void GizSpinner_BoltHitPlat(void);
void GizSpinner_GetBestBoltTarget(void);
struct BOLT_s;
i32 GizSpinner_HasBoltHit(void *world, void *a, void *b, nuvec_s *position,
                          i32 c, f32 d, nuvec_s *e, nuvec_s *f, BOLT_s *bolt,
                          u32 g, u8 *h);

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x005b2f60
static GameObject_s *FUN_005b2f60(void *key) {
  if (g_unk009604b4 == -1)
    return 0;
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] && Player[i]->b9db == g_unk009604b4 &&
        Player[i]->techno == key)
      return Player[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b2fa0
static i32 SpinnerFindSpecial(WORLDINFO_s *world, nuhspecial_s *special,
                              char *name) {
  NuSpecialFind(world->scn140, special, name, 0);
  if (NuSpecialExistsFn(special) != 0) {
    return 1;
  }
  NuSpecialFind((nugscn_s *)g_unk00a958ac, special, name, 0);
  return NuSpecialExistsFn(special) != 0;
}

// Keeps SpinnerFindSpecial alive and static until its caller is in this file.
void Unk_InlineUser_005b2fa0(WORLDINFO_s *world, nuhspecial_s *special,
                             char *name, i32 *out) {
  out[0] = SpinnerFindSpecial(world, special, name);
  out[1] = SpinnerFindSpecial(world, special + 1, name);
  out[2] = SpinnerFindSpecial(world, special + 2, name);
}

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
SPINNER *GizSpinner_FindNearest(nuvec_s *position, WORLDINFO_s *world,
                                f32 *distance);
struct HINT_s;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 FUN_005b49d0(SPINNER *s, nuvec_s *p, nuvec_s *d);

struct SpinnerDebris {
  i32 effect;
  u8 pad4[0x14 - 4];
};
struct SpinnerDebrisSys {
  u8 pad0[8];
  SpinnerDebris *entries;
};

i32 qrand(void);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
i32 FUN_00402685(char *a, char *b, i32 c, i32 d, i32 e, i32 f);
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;

// FUNCTION: LEGOBATMAN 0x005b63c0
void GizSpinners_Update(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL || world->spinners == NULL)
    return;
  nuvec_s position;
  for (i32 index = 0; index < world->current_level->max_spinners; ++index) {
    SPINNER *spinner = &world->spinners[index];
    if (!spinner->add_gizmo)
      continue;
    u16 step = spinner->type != 0 ? (u16)(0x10000 / spinner->type) : 0;
    if (NuSpecialExistsFn(&spinner->special308)) {
      numtx_s *m = NuSpecialGetDrawMtx(&spinner->special308);
      spinner->position.x = m->m30;
      spinner->position.y = m->m31;
      spinner->position.z = m->m32;
      if (NuSpecialGetVisibilityFn(&spinner->special308) != !spinner->baa_2)
        SpinnerSetVisibilityUnk005b4e40(
            spinner, NuSpecialGetVisibilityFn(&spinner->special308));
    }
    numtx_s matrix;
    NuMtxSetRotationY(&matrix, 0);
    NuMtxRotateY(&matrix, spinner->s82 + spinner->s7c);
    NuMtxTranslate(&matrix, &spinner->position);
    spinner->mtx = matrix;
    for (i32 arm = 0; arm < spinner->type; ++arm) {
      NuMtxSetRotationY(&matrix, 0);
      NuMtxRotateY(&matrix, spinner->s82 + spinner->s7c);
      NuMtxRotateY(&matrix, arm * step);
      NuMtxTranslate(&matrix, &spinner->position);
      spinner->arms[arm].mtx = matrix;
    }
    if (GameAnimSet_GetVisibility((GAMEANIMSET_s *)spinner->parts) == 0)
      spinner->flagsaa |= 0x20;
    else if (spinner->uflagsaa & 0x20)
      spinner->flagsaa &= ~0x20;
    if (spinner->uflagsaa & 0x22) {
      spinner->flags84 = (spinner->flags84 & ~0x40) | 0x20;
      if (!(spinner->uflagsaa & 4) && qrand() < 0x800) {
        position = spinner->position;
        position.y = (f32)(position.y + (f64)0.3f);
        if (GizSpinnerGDeb_Fail[0] != -1)
          AddVariableShotDebrisEffect(((SpinnerDebrisSys *)g_unk00960894->p138)
                                          ->entries[GizSpinnerGDeb_Fail[0]]
                                          .effect,
                                      &position, 2, 0, 0);
        if (GizSpinnerGDeb_Fail[2] != -1)
          AddVariableShotDebrisEffect(((SpinnerDebrisSys *)g_unk00960894->p138)
                                          ->entries[GizSpinnerGDeb_Fail[2]]
                                          .effect,
                                      &position, 2, 0, 0);
      }
    }
    if (spinner->uflagsaa & 8) {
      GameObject_s *owner = FUN_005b2f60(spinner);
      if (owner != NULL &&
          (owner->p1144 == NULL || !(((u8 *)owner->p1144)[0x14] & 1))) {
        spinner->flags84 = (spinner->flags84 & ~0x40) | 0x20;
        owner->b9db = -1;
        owner->techno = NULL;
        FUN_00402685(NULL, (char *)owner, 1, 0, 0, 1);
      }
    }
    if (spinner->f2d0 > 0.0f) {
      spinner->f2d0 -= FRAMETIME;
      spinner->flags84 = (spinner->flags84 & ~0x40) | 0x20;
      if (spinner->f2d0 <= 0.0f) {
        spinner->f2d0 = 0.0f;
        spinner->flags84 &= ~0x20;
      }
    }
    GizSpinner_Update(spinner);
    i32 output = GizSpinner_WithinOutput(spinner);
    if (!spinner->baa_6 && output != -1 && spinner->f2d4 > 0.0f) {
      spinner->f2d0 = spinner->f2d4;
      spinner->flagsaa |= 0x40;
      player = FUN_005b2f60(spinner);
      if (player != NULL)
        NewRumble(player->p112c->pad0, 0.8f, 0);
    }
    if (output != -1) {
      if (spinner->f90 == 0.0f && !spinner->paused &&
          !(spinner->uflagsaa & 0x30) && (spinner->flags84 & 8) &&
          (!(spinner->flags84 & 0x400) ||
           ((GAMEANIMSET_s *)spinner->parts)->state != 2))
        SpinnerSeekOutput(spinner, output);
    } else {
      spinner->flagsaa &= ~0x40;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005b6800
f32 GizSpinner_GetNearestTargetPoint(SPINNER *spinner, nuvec_s *origin,
                                     nuvec_s *position, nuvec_s *direction,
                                     i32 check_direction) {
  nuvec_s positions[8];
  nuvec_s directions[8];
  f32 nearest_distance = 1000000000.0f;
  nuvec_s *nearest_position = NULL;
  nuvec_s *nearest_direction = NULL;
  i32 in_front = 0;
  i32 count = FUN_005b49d0(spinner, positions, directions);
  if (count == 0 || origin == NULL) {
    return -1.0f;
  }
  for (i32 i = 0; i < count; ++i) {
    f32 distance = NuVecDistSqr(origin, &positions[i], NULL);
    if (check_direction != 0) {
      u16 angle = spinner->s8c - (0x10000 / spinner->type) * i - spinner->s82 -
                  spinner->s7c + 0x4000;
      nuvec_s offset;
      in_front = 0;
      NuVecSub(&offset, origin, &spinner->position);
      NuVecRotateY(&offset, &offset, angle);
      if (offset.z >= 0.0f) {
        in_front = 1;
      }
    }
    if (distance < nearest_distance) {
      if (check_direction != 0) {
        if (in_front != 0) {
          nearest_distance = distance;
          nearest_position = &positions[i];
          nearest_direction = &directions[i];
        }
      } else {
        nearest_distance = distance;
        nearest_position = &positions[i];
        nearest_direction = &directions[i];
      }
    }
  }
  if (nearest_position == NULL) {
    return -1.0f;
  }
  *position = *nearest_position;
  *direction = *nearest_direction;
  return nearest_distance;
}

// FUNCTION: LEGOBATMAN 0x005b69d0
void GizSpinner_ResetAll(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SPINNERSAVE *save = (SPINNERSAVE *)progress_ptr;
  if (world == NULL || world->spinners == NULL || save == NULL)
    return;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    if (world->spinners[i].add_gizmo)
      GizSpinner_ResetUnk005b4c50(&world->spinners[i], &save[i]);
  }
  GizSpinners_Update(world, NULL, FRAMETIME);
}

// FUNCTION: LEGOBATMAN 0x005b6a70
i32 Spinners_UpdateHint(HINT_s *hint) {
  f32 distance;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world->spinner_count < 1)
    return 0;
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && (Player[i]->b1fc & 0x80)) {
      SPINNER *spinner =
          GizSpinner_FindNearest(&Player[i]->position, world, &distance);
      if (spinner != NULL && (spinner->flags84 & 8) && distance < 2.25f)
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b6af0
i32 GizSpinner_HasBoltHit(void *world, void *a, void *b, nuvec_s *position,
                          i32 c, f32 d, nuvec_s *e, nuvec_s *f, BOLT_s *bolt,
                          u32 g, u8 *h) {
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0095fe74
i32 spinner_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x005b6b00
ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ab05c8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  spinner_gizmotype_id = type_id;
  addtype.name = "Spinner";
  addtype.prefix = "";
  addtype.progress_size = sizeof(SPINNERPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizSpinner_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizSpinner_AddGizmos;
  addtype.fns.early_update_fn = GizSpinners_Update;
  addtype.fns.draw_fn = GizSpinner_Draw;
  addtype.fns.panel_draw_fn = GizSpinner_PanelDraw;
  addtype.fns.get_gizmo_name_fn = GizSpinner_GetGizmoName;
  addtype.fns.get_output_fn = GizSpinner_GetOutput;
  addtype.fns.get_output_name_fn = GizSpinner_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizSpinner_GetNumOutputs;
  addtype.fns.activate_fn = GizSpinner_Activate;
  addtype.fns.set_visibility_fn = GizSpinner_SetVisibility;
  addtype.fns.get_pos_fn = GizSpinner_GetPos;
  addtype.fns.using_special_fn = (GIZMOUSINGSPECIALFN)GizSpinner_UsingSpecial;
  addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)GizSpinner_BoltHitPlat;
  addtype.fns.get_best_bolt_target_fn = (void *)GizSpinner_GetBestBoltTarget;
  addtype.fns.bolt_hit_fn = (void *)GizSpinner_HasBoltHit;
  addtype.fns.allocate_progress_data_fn = GizSpinner_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizSpinner_ClearProgress;
  addtype.fns.store_progress_fn = GizSpinner_StoreProgressData;
  addtype.fns.reset_fn = GizSpinner_ResetAll;
  addtype.fns.reserve_buffer_space_fn = GizSpinner_ReserveBufferSpace;
  addtype.fns.load_fn = GizSpinner_Load;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x005b6c40
void Unk_005b6c40(void) {}
