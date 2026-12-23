// gameapi/cutscene/unk_006c8f30.cpp: TU of unknown name, found by its
// header-static copies (the functions after them are not matched yet).

#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "cutscene_types.h"
#include <float.h>
#include <string.h>

// FUNCTION: LEGOBATMAN 0x006c8f30
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006c9000
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x006c9010
static void NuPrimPopCoordSystemInline(void);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006c8f30(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006c9000(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

struct CsLocType {
  u32 a;
  u32 flags;
  u32 c;
};
struct CsLocator {
  char pad[0x59];
  u8 type_index;
  char pad2[0x0a];
};
struct CsLocSys {
  CsLocator *locators;
  CsLocType *types;
  u8 count;
};
struct CsCamSys {
  char pad[0x20];
  void *focus_state_animation;
};
struct CsLoad {
  i32 version;
  char pad0[0xc];
  CsCamSys *camera_system;
  char pad1[0x8];
  CsLocSys *locator_system;
  char pad2[0x34];
  u16 *focus_indices;
};
struct CsVariptr {
  u32 addr;
};

// FUNCTION: LEGOBATMAN 0x006c9030
void Unk_006c9030(void) {}

struct numtx_s {
  f32 m[16];
};
void NuMtxSetIdentity(numtx_s *m);
struct ListNodeView {
  ListNodeView *next;
  ListNodeView *prev;
};
// GLOBAL: LEGOBATMAN 0x00ad74d0
static ListNodeView *g_listA_ad74d0 = 0;
// GLOBAL: LEGOBATMAN 0x00ad7534
static ListNodeView *g_listB_ad7534 = 0;
extern i32 g_unk00ad75c4;
extern numtx_s g_unk00ad75f0;

// FUNCTION: LEGOBATMAN 0x006c9040
void Unk_006c9040(void) { g_listA_ad74d0 = 0; }

// FUNCTION: LEGOBATMAN 0x006c9050
void Unk_006c9050(i32 v) {
  g_listA_ad74d0 = 0;
  g_listB_ad7534 = 0;
  g_unk00ad75c4 = v;
  NuMtxSetIdentity(&g_unk00ad75f0);
}

struct Unk006c9ca0Alloc;
// GLOBAL: LEGOBATMAN 0x00ad7584
extern Unk006c9ca0Alloc *g_unk00ad7584_6c9ca0;

// FUNCTION: LEGOBATMAN 0x006c9080
void Unk_006c9080(Unk006c9ca0Alloc *alloc) { g_unk00ad7584_6c9ca0 = alloc; }

// GLOBAL: LEGOBATMAN 0x00ad7520
extern i32 g_unk00ad7520;
// GLOBAL: LEGOBATMAN 0x00ad7504
extern i32 g_unk00ad7504;
// GLOBAL: LEGOBATMAN 0x00ad750c
extern i32 g_unk00ad750c;
// GLOBAL: LEGOBATMAN 0x00ad74fc
extern i32 g_unk00ad74fc;

// FUNCTION: LEGOBATMAN 0x006c9090
void Unk_006c9090(i32 a, i32 b, i32 c, i32 d) {
  g_unk00ad7520 = a;
  g_unk00ad7504 = b;
  g_unk00ad750c = c;
  g_unk00ad74fc = d;
}

// GLOBAL: LEGOBATMAN 0x00ad7540
extern i32 g_unk00ad7540;

// FUNCTION: LEGOBATMAN 0x006c90c0
i32 Unk_006c90c0(void) { return g_unk00ad7540; }

struct FlagNodeView {
  FlagNodeView *next;
  char pad0[0x84];
  u32 flags;
};
extern FlagNodeView *g_flagList_ad7534;

// FUNCTION: LEGOBATMAN 0x006c90d0
i32 AnyNodeFlagged(void) {
  for (FlagNodeView *n = g_flagList_ad7534; n != 0; n = n->next) {
    u32 f = n->flags;
    if ((f & 2) && !(f & 4) && !(f & 0x1000) && (f & 0x400)) {
      return 1;
    }
  }
  return 0;
}

struct Unk006c9110Target {
  u8 pad0[9];
  i8 unk9;
};
struct Unk006c9110CutScene {
  u8 pad0[0x9c];
  Unk006c9110Target *target;
};

// FUNCTION: LEGOBATMAN 0x006c9110
void instNuGCutSceneResetCamLock(Unk006c9110CutScene *cs) {
  if (cs != NULL && cs->target != NULL && cs->target->unk9 >= 0) {
    g_unk00ad7555 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006c91b0
void ListMoveAllToFront(void) {
  while (g_listA_ad74d0 != NULL) {
    ListNodeView *set = g_listA_ad74d0;
    g_listA_ad74d0 = set->next;
    set->next = g_listB_ad7534;
    if (g_listB_ad7534 != NULL) {
      g_listB_ad7534->prev = set;
    }
    set->prev = NULL;
    g_listB_ad7534 = set;
  }
}

// FUNCTION: LEGOBATMAN 0x006c91f0
void Unk_006c91f0(void) { g_listB_ad7534 = 0; }

// FUNCTION: LEGOBATMAN 0x006c9200
void Unk_006c9200(f32 *src) { NuMtxCopyInline((f32 *)&g_unk00ad75f0, src); }

// FUNCTION: LEGOBATMAN 0x006c9210
i32 instNuGCutSceneIsFinished(void *cutscene) {
  i32 flags = *(i32 *)((char *)cutscene + 0x88);
  i32 bit = (flags << 19) >> 31;
  return bit;
}

struct CsTimeScene {
  i32 version;
  u8 pad4[4];
  f32 duration;
  u8 padc[0x38 - 0xc];
  u8 flags;
  u8 pad39[7];
  u8 last_stream;
  u8 pad41;
  u16 total_stream_frames;
};
struct CsTimeInst {
  u8 pad0[0x58];
  CsTimeScene *scene;
  CsTimeScene *saved_scene;
  u8 pad60[0x90 - 0x60];
  f32 current_frame;
  u8 pad94[4];
  f32 rate;
  u8 pad9c[0xe0 - 0x9c];
  f32 accumulated_duration;
};

// FUNCTION: LEGOBATMAN 0x006c9230
f32 instNuGCutSceneTimeLeft(CsTimeInst *instance) {
  CsTimeScene *scene;
  f32 frames_left;
  f32 time_left = 0.0f;

  if (instance != NULL && instance->scene != NULL) {
    scene = instance->scene;
    if (scene->version >= 10) {
      frames_left = scene->total_stream_frames - instance->current_frame;
    } else {
      if (scene->version >= 2 && (scene->flags & 1) != 0 &&
          scene->last_stream != 0) {
        return FLT_MAX;
      }
      frames_left = scene->duration - 1.0 - instance->current_frame;
    }
    if (frames_left > time_left) {
      if (instance->rate == 0.0f) {
        return FLT_MAX;
      }
      return NuFdiv(frames_left, instance->rate);
    }
  }
  return time_left;
}

// FUNCTION: LEGOBATMAN 0x006c92c0
f32 instCutSceneTimeElapsed(CsTimeInst *instance) {
  if (instance == 0 || instance->scene == 0) {
    return 0.0f;
  }
  if (instance->rate == 0.0f) {
    return 0.0f;
  }
  return NuFdiv(instance->accumulated_duration + instance->current_frame - 1.0,
                instance->rate);
}

// FUNCTION: LEGOBATMAN 0x006c9320
f32 instNuGCutSceneTotalTime(CsTimeInst *instance) {
  if (instance == 0 || instance->scene == 0 || instance->scene->version < 10 ||
      instance->rate == 0.0f) {
    return 0.0f;
  }
  return NuFdiv((f32)instance->saved_scene->total_stream_frames,
                instance->rate);
}

// GLOBAL: LEGOBATMAN 0x0099f18c
extern i32 g_unk0099f18c;
// GLOBAL: LEGOBATMAN 0x0099f190
extern i32 g_unk0099f190;

// FUNCTION: LEGOBATMAN 0x006c9370
void FUN_006c9370(i32 a, i32 b) {
  g_unk0099f18c = a;
  g_unk0099f190 = b;
}

struct Unk006c9390CutScene {
  u8 pad0[0x88];
  u32 flags0 : 2;
  u32 paused : 1;
};

// FUNCTION: LEGOBATMAN 0x006c9390
void instNuGCutScenePause(Unk006c9390CutScene *cutscene, i32 pause) {
  cutscene->paused = pause;
}

struct Unk006c93b0Sub {
  u8 pad0[8];
  f32 f8;
};

struct Unk006c93b0Aux {
  u8 pad0[9];
  i8 b9;
};

struct Unk006c93b0CutScene {
  u8 pad0[0x58];
  Unk006c93b0Sub *sub;
  u8 pad1[0x88 - 0x5c];
  u32 flags88;
  u32 flags8c;
  f32 f90;
  f32 f94;
  u8 pad2[0x9c - 0x98];
  Unk006c93b0Aux *aux;
  u8 pad3[0xb0 - 0xa0];
  void *chained;      // 0xb0
  void *end_callback; // 0xb4
};

// FUNCTION: LEGOBATMAN 0x006c93b0
void instNuGCutSceneEndButNotSystems(Unk006c93b0CutScene *cs) {
  cs->f90 = cs->sub->f8;
  cs->f94 = cs->sub->f8;
  cs->flags8c &= ~0x40;
  cs->flags88 = (cs->flags88 & ~2) | 0x1000;
  if (cs->aux && cs->aux->b9 >= 0)
    g_Unk00ad7555 = 0;
}

// FUNCTION: LEGOBATMAN 0x006c9400
void instNuGCutSceneResume(Unk006c93b0CutScene *cs) { cs->flags88 &= ~0x800; }

// FUNCTION: LEGOBATMAN 0x006c9410
void instNuGCutSceneSuspend(Unk006c93b0CutScene *cs) { cs->flags88 |= 0x800; }

struct Unk006c9420CutScene {
  u8 pad0[0x88];
  u32 flags0 : 13;
  u32 repeat_count : 5;
};

// FUNCTION: LEGOBATMAN 0x006c9420
void instNuGCutSceneSetRepeatCount(Unk006c9420CutScene *cs, i32 count) {
  if (count > 0x1f) {
    count = 0x1f;
  }
  cs->repeat_count = count;
}

// FUNCTION: LEGOBATMAN 0x006c9450
void FUN_006c9450(Unk006c93b0CutScene *cs, i32 on) {
  cs->flags8c = (cs->flags8c & ~0x40) | ((on & 1) << 6);
  cs->flags88 = (cs->flags88 & ~0x20) | ((on & 1) << 5);
}

// FUNCTION: LEGOBATMAN 0x006c9490
void instNuGCutSceneSetChained(Unk006c93b0CutScene *cs, void *chained) {
  cs->chained = chained;
}

// FUNCTION: LEGOBATMAN 0x006c94a0
void instNuGCutSceneSetEndCallback(Unk006c93b0CutScene *cs, void *callback) {
  cs->end_callback = callback;
}

struct CsCamTarget {
  void *target;
  f32 start_frame;
  f32 duration;
  i8 target_index;
  u8 padd[3];
};
struct CsCamState {
  u8 flags;
  u8 event_index;
  u8 pad2[2];
};
struct CsCamInst {
  CsCamTarget *targets;
  CsCamState *states;
  u8 state_index;
  u8 camera_index;
  u8 next_target_index;
  u8 target_capacity;
  u8 target_count;
};
struct CsCamOwner {
  u8 pad0[0x9c];
  CsCamInst *camera_instance;
};

// FUNCTION: LEGOBATMAN 0x006c94b0
void instNuGCutSceneAllocCameraTargets(CsCamOwner *instance, i32 count,
                                       CsVariptr *buffer) {
  CsCamInst *camera = instance->camera_instance;
  if (camera != 0 && count != 0) {
    camera->target_capacity = count;
    buffer->addr = (buffer->addr + 15) & ~15;
    camera->targets = (CsCamTarget *)buffer->addr;
    buffer->addr += count * sizeof(CsCamTarget);
    memset(camera->targets, 0, count * sizeof(CsCamTarget));
  }
}

struct Unk006c9c40Bounds {
  f32 min[3];
  f32 max[3];
};

struct Unk006c9c40Model {
  u8 pad0[0x20];
  Unk006c9c40Bounds *bounds; // 0x20
};

struct Unk006c9c40CutScene {
  u8 pad0[0x58];
  Unk006c9c40Model *model; // 0x58
  u8 pad1[0x60 - 0x5c];
  f32 center[3]; // 0x60
};

void NuVecMtxTransform(f32 *out, f32 *v, f32 *m);

struct CutLoc {
  u8 pad0[0x50];
  void *animation;
  u8 pad54[0x10];
};
struct CutLocSys {
  CutLoc *locators;
  u8 pad4[4];
  u8 count;
};
struct CutRigid {
  u8 pad0[0x4c];
  void *animation;
  void *state_animation;
  u8 pad54[8];
};
struct CutRigidSys {
  CutRigid *rigids;
  u16 count;
};
struct CutChar {
  numtx_s matrix;
  char *name;
  void *animation;
  void *face_animation;
  void *extra_animation;
  u8 pad50[0x14];
};
struct CutCharSys {
  CutChar *characters;
  u16 count;
};
struct CutTrig {
  u8 pad0[8];
  void *state_animation;
};
struct CutTrigSys {
  i32 count;
  CutTrig *events;
};
struct CutCam {
  u8 pad0[8];
  void *animation;
  void *state_animation;
  u8 pad10[0xc];
  void *focus_animation;
  void *focus_state_animation;
};
struct CUT_SCENE_LOAD {
  i32 version;
  u8 pad4[4];
  f32 duration;
  u8 padc[4];
  CutCam *camera_system;
  CutRigidSys *rigid_system;
  CutCharSys *character_system;
  CutLocSys *locator_system;
  u8 pad20[4];
  CutTrigSys *trigger_system;
};
#define NULL 0
#define CUT_LOAD_CAMERA_SYSTEM CutCam
#define CUT_LOAD_LOCATOR_SYSTEM CutLocSys
#define CUT_LOAD_RIGID_SYSTEM CutRigidSys
#define CUT_LOAD_CHARACTER_SYSTEM CutCharSys
#define CUT_LOAD_TRIGGER_SYSTEM CutTrigSys
#define CUT_LOAD_LOCATOR CutLoc
#define CUT_LOAD_RIGID CutRigid
#define CUT_LOAD_CHARACTER CutChar

struct SwLoc {
  u8 pad0[0x50];
  void *animation;
  u8 pad54[0x64 - 0x54];
};
struct SwLocSys {
  SwLoc *locators;
  void *types;
  u8 count;
};
struct SwRigid {
  u8 pad0[0x4c];
  void *animation;
  void *state_animation;
  void *locator;
  u8 pad58;
  u8 uses_locator;
  u8 locator_index;
  u8 pad5b;
};
struct SwRigidSys {
  SwRigid *rigids;
  u16 count;
};
struct SwChar {
  u8 pad0[0x44];
  void *animation;
  void *face_animation;
  void *extra_animation;
  u8 pad50[4];
  void *locator;
  u8 pad58[6];
  u8 locator_count;
  u8 pad5f;
  u8 locator_index;
  u8 pad61[3];
};
struct SwCharSys {
  SwChar *characters;
  u16 count;
};
struct SwTrig {
  u8 pad0[8];
  void *state_animation;
};
struct SwTrigSys {
  i32 count;
  SwTrig *events;
};
struct SwScene {
  u8 pad0[0x14];
  SwRigidSys *rigid_system;
  SwCharSys *character_system;
  SwLocSys *locator_system;
  u8 pad20[4];
  SwTrigSys *trigger_system;
  u8 pad28[4];
  u32 filename;
  u32 stream_buffer_0;
  u32 stream_buffer_1;
  u32 flags;
};
struct SwInstance {
  u8 pad0[0x58];
  SwScene *scene;
  SwScene *saved_scene;
  u8 pad60[0x88 - 0x60];
  i32 pad_bits : 28;
  i32 active_stream_buffer : 1;
  u8 pad8c[0xbc - 0x8c];
  SwScene *stream_buffers[2];
};

struct ActInst {
  ActInst *next;
  int pad4;
  char name[1];
};
extern ActInst *active_cutscene_instances;
void Unk_006c8d40(char *name);

// FUNCTION: LEGOBATMAN 0x006c94f0
void Unk_006c94f0(void) {}

// FUNCTION: LEGOBATMAN 0x006c9500
ActInst *instNuGCutSceneFindActive(char *name) {
  ActInst *instance;
  for (instance = active_cutscene_instances; instance != NULL;
       instance = instance->next) {
    if (NuStrICmp(name, instance->name) == 0) {
      return instance;
    }
  }
  Unk_006c8d40(name);
  return NULL;
}

struct CsUserView {
  u32 pad0;
  i32 f4;
  i32 f8;
};

// FUNCTION: LEGOBATMAN 0x006c9540
i32 Unk_006c9540(CsUserView *a, CsUserView *b) {
  return a != NULL && b != NULL && a->f8 == b->f8 && a->f4 == b->f4;
}

struct Unk006c9570Table {
  u8 pad0[4];
  u16 count; // 0x4
};

struct Unk006c9570Scene {
  u8 pad0[0x14];
  Unk006c9570Table *table; // 0x14
};

struct Unk006c9570Entry {
  u8 pad0[0x10];
};

struct Unk006c9570Node {
  Unk006c9570Node *next;
  u8 pad4[0x58 - 0x4];
  Unk006c9570Scene *scene; // 0x58
  u8 pad5c[0xa0 - 0x5c];
  Unk006c9570Entry **entries; // 0xa0
};

extern Unk006c9570Node *g_unk00ad7534;

// FUNCTION: LEGOBATMAN 0x006c9570
Unk006c9570Node *FUN_006c9570(CsUserView *key) {
  for (Unk006c9570Node *node = g_unk00ad7534; node != NULL; node = node->next) {
    if (node->scene != NULL && node->scene->table != NULL) {
      for (i32 i = 0; i < node->scene->table->count; i++) {
        CsUserView *entry = (CsUserView *)&(*node->entries)[i];
        if (Unk_006c9540(entry, key)) {
          return node;
        }
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006c95d0
i32 instNuGCutSceneAddCamTgt(CsCamOwner *owner, void *target, f32 start_frame,
                             f32 duration, i8 target_index) {
  CsCamInst *camera = owner->camera_instance;
  CsCamTarget *entry;
  if (camera == NULL || camera->target_count >= camera->target_capacity) {
    return 0;
  }
  entry = &camera->targets[camera->target_count++];
  entry->target = target;
  entry->start_frame = start_frame;
  entry->duration = duration;
  entry->target_index = target_index;
  return 1;
}

struct SwBounds {
  u8 pad0[0xc];
  f32 min[3];
  f32 max[3];
};
struct SwClipScene {
  u8 pad0[0x20];
  SwBounds *bounds;
};
struct SwClipInstance {
  u8 pad0[0x18];
  f32 matrix[16];
  SwClipScene *scene;
  u8 pad5c[4];
  f32 center[3];
  u8 pad6c[0x84 - 0x6c];
  f32 radius_squared;
  u32 flags;
};
extern f32 numtx_identity[16];
f32 DistSqrToUnk716a80(f32 *a);
i32 FUN_006f2490(SwBounds *b, f32 *min, f32 *mtx, f32 r, i32 z);

// FUNCTION: LEGOBATMAN 0x006c9620
static void instNuGCutSceneClipTest(SwClipInstance *instance) {
  SwClipScene *scene = instance->scene;
  instance->flags |= 0x400;
  if (scene->bounds == NULL) {
    return;
  }
  if ((instance->flags & 0x200) != 0) {
    f32 distance = DistSqrToUnk716a80(instance->center);
    if (distance > instance->radius_squared) {
      instance->flags &= ~0x400;
      return;
    }
  }
  if ((instance->flags & 0x100) != 0) {
    if ((instance->flags & 0x80) != 0) {
      if (FUN_006f2490(scene->bounds, scene->bounds->min, instance->matrix,
                       0.0f, 0) == 0) {
        instance->flags &= ~0x400;
      }
    } else if (FUN_006f2490(scene->bounds, scene->bounds->min, numtx_identity,
                            0.0f, 0) == 0) {
      instance->flags &= ~0x400;
    }
  }
}

// Keeps instNuGCutSceneClipTest alive and static until its callers
// (0x006d16b4, 0x006d1b92) are in this file.
void Unk_InlineUser_006c9620(SwClipInstance *a, SwClipInstance *b) {
  instNuGCutSceneClipTest(a);
  instNuGCutSceneClipTest(b);
}

// FUNCTION: LEGOBATMAN 0x006c96b0
void CutSceneSwapStreamAsset(SwInstance *instance) {
  SwScene *saved = instance->saved_scene;
  SwScene *scene = instance->stream_buffers[instance->active_stream_buffer & 1];
  SwLocSys *locators;
  SwLocSys *saved_locators;
  SwRigidSys *rigids;
  SwRigidSys *saved_rigids;
  SwCharSys *characters;
  SwCharSys *saved_characters;
  SwTrigSys *triggers;
  i32 i;
  instance->scene = scene;
  scene->filename = saved->filename;
  scene->stream_buffer_0 = saved->stream_buffer_0;
  scene->stream_buffer_1 = saved->stream_buffer_1;
  scene->flags = (scene->flags & ~2U) | (saved->flags & 2);
  saved_locators = saved->locator_system;
  locators = scene->locator_system;
  if (locators != NULL) {
    for (i32 locator = 0; locator < locators->count; ++locator) {
      void *animation = locators->locators[locator].animation;
      locators->locators[locator] = saved_locators->locators[locator];
      locators->locators[locator].animation = animation;
    }
    locators->types = saved_locators->types;
  }
  saved_rigids = saved->rigid_system;
  rigids = scene->rigid_system;
  if (rigids != NULL && rigids->rigids != NULL) {
    for (i = 0; i < rigids->count; ++i) {
      void *animation = rigids->rigids[i].animation;
      void *state_animation = rigids->rigids[i].state_animation;
      rigids->rigids[i] = saved_rigids->rigids[i];
      rigids->rigids[i].animation = animation;
      rigids->rigids[i].state_animation = state_animation;
      if (rigids->rigids[i].locator != NULL &&
          rigids->rigids[i].uses_locator != 0 &&
          rigids->rigids[i].locator_index != 0xff) {
        rigids->rigids[i].locator =
            &scene->locator_system->locators[rigids->rigids[i].locator_index];
      }
    }
  }
  saved_characters = saved->character_system;
  characters = scene->character_system;
  if (characters != NULL) {
    for (i = 0; i < characters->count; ++i) {
      void *animation = characters->characters[i].animation;
      void *face = characters->characters[i].face_animation;
      void *extra = characters->characters[i].extra_animation;
      void *locator = characters->characters[i].locator;
      characters->characters[i] = saved_characters->characters[i];
      characters->characters[i].animation = animation;
      characters->characters[i].face_animation = face;
      characters->characters[i].extra_animation = extra;
      if (locator != NULL && characters->characters[i].locator_count != 0 &&
          characters->characters[i].locator_index != 0xff) {
        characters->characters[i].locator =
            &scene->locator_system
                 ->locators[characters->characters[i].locator_index];
      }
    }
  }
  triggers = scene->trigger_system;
  if (triggers != NULL) {
    SwTrig *from = saved->trigger_system->events;
    SwTrig *to = triggers->events;
    for (i = 0; i < triggers->count; ++i) {
      void *animation = to[i].state_animation;
      to[i] = from[i];
      to[i].state_animation = animation;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006c98e0
// from saga-pc nu2api/cutscene_include.cpp
void copyAnims(CUT_SCENE_LOAD *target, CUT_SCENE_LOAD *source) {
  i32 i;
  CUT_LOAD_CAMERA_SYSTEM *source_camera = source->camera_system;
  CUT_LOAD_CAMERA_SYSTEM *target_camera = target->camera_system;
  CUT_LOAD_LOCATOR_SYSTEM *source_locators;
  CUT_LOAD_LOCATOR_SYSTEM *target_locators;
  CUT_LOAD_RIGID_SYSTEM *source_rigids;
  CUT_LOAD_RIGID_SYSTEM *target_rigids;
  CUT_LOAD_CHARACTER_SYSTEM *source_characters;
  CUT_LOAD_CHARACTER_SYSTEM *target_characters;
  CUT_LOAD_TRIGGER_SYSTEM *source_triggers;
  CUT_LOAD_TRIGGER_SYSTEM *target_triggers;

  if ((target->version & 0xff) >= 5) {
    target_camera->focus_animation = source_camera->focus_animation;
    target_camera->focus_state_animation = source_camera->focus_state_animation;
  }
  if (source_camera->animation != NULL) {
    target_camera->animation = source_camera->animation;
  }
  target_camera->state_animation = source_camera->state_animation;
  source_locators = source->locator_system;
  if (source_locators != NULL) {
    target_locators = target->locator_system;
    if (source_locators->locators != NULL) {
      for (i = 0; i < source_locators->count; ++i) {
        CUT_LOAD_LOCATOR *from = &source_locators->locators[i];
        if (from->animation != NULL) {
          target_locators->locators[i].animation = from->animation;
        }
      }
    }
  }
  source_rigids = source->rigid_system;
  if (source_rigids != NULL) {
    target_rigids = target->rigid_system;
    if (source_rigids->rigids != NULL) {
      for (i = 0; i < source_rigids->count; ++i) {
        CUT_LOAD_RIGID *from = &source_rigids->rigids[i];
        CUT_LOAD_RIGID *to = &target_rigids->rigids[i];
        if (from->animation != NULL) {
          to->animation = from->animation;
        }
        to->state_animation = from->state_animation;
      }
    }
  }
  source_characters = source->character_system;
  if (source_characters != NULL) {
    target_characters = target->character_system;
    if (source_characters->characters != NULL) {
      for (i = 0; i < source_characters->count; ++i) {
        CUT_LOAD_CHARACTER *from = &source_characters->characters[i];
        CUT_LOAD_CHARACTER *to = &target_characters->characters[i];
        if (from->animation != NULL) {
          to->animation = from->animation;
        }
        if (from->face_animation != NULL) {
          to->face_animation = from->face_animation;
        }
        if (from->extra_animation != NULL) {
          to->extra_animation = from->extra_animation;
        }
      }
    }
  }
  source_triggers = source->trigger_system;
  if (source_triggers != NULL) {
    target_triggers = target->trigger_system;
    if (source_triggers->events != NULL) {
      for (i = 0; i < source_triggers->count; ++i) {
        target_triggers->events[i].state_animation =
            source_triggers->events[i].state_animation;
      }
    }
  }
  target->duration = source->duration;
}

struct HoldScene {
  char pad0[8];
  f32 duration;
  char pad1[0x20];
  char *filename;
};
struct HoldInst {
  char pad0[0x58];
  HoldScene *scene;
  char pad1[0x34];
  f32 current_frame;
  void Hold();
};
void Unk_006c8d40(void);

void Unk_006c8d50(i32 arg);

struct Unk006c9a80Scene {
  char pad0[0x2c];
  i32 v2c;
};
struct Unk006c9a80Obj {
  char pad0[0x58];
  Unk006c9a80Scene *scene;
  char pad5c[0x88 - 0x5c];
  u32 flags88;
  u32 flags8c;
  char pad90[0xbc - 0x90];
  i32 vbc;
  i32 vc0;
  char padc4[0xec - 0xc4];
  volatile i32 vec;
};

// FUNCTION: LEGOBATMAN 0x006c9a50
i32 Unk_006c9a50(void) { return 1; }

extern int g_cutSceneLoadingInstance_ad7578;

// FUNCTION: LEGOBATMAN 0x006c9a60
i32 instNuGCutScenePreload(i32 inst) {
  if (g_cutSceneLoadingInstance_ad7578 != 0) {
    return 0;
  }
  g_cutSceneLoadingInstance_ad7578 = inst;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006c9a80
i32 FUN_006c9a80(Unk006c9a80Obj *o, i32 arg) {
  if ((o->flags8c & 0x80) != 0 && arg == 0) {
    Unk_006c8d50(o->scene->v2c);
    return 0;
  }
  if (o->vec != 0) {
    Unk_006c8d50(o->scene->v2c);
    return 0;
  }
  if ((o->flags88 & 0x10000000) != 0) {
    o->flags88 &= ~0x10000000;
    o->vec = o->vc0;
  } else {
    o->flags88 |= 0x10000000;
    o->vec = o->vbc;
  }
  Unk_006c8d50(o->scene->v2c);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x0099f194
extern i32 g_unk0099f194;

// FUNCTION: LEGOBATMAN 0x006c9b10
void Unk_006c9b10(i32 v) { g_unk0099f194 = v; }

// FUNCTION: LEGOBATMAN 0x006c9b20
void HoldInst::Hold() {
  current_frame = scene->duration - 1.0f;
  Unk_006c8d40(scene->filename);
}

// FUNCTION: LEGOBATMAN 0x006c9b40
i32 instNuGCutSceneCharGetStartMtx(CsTimeInst *owner, char *name,
                                   numtx_s *out) {
  CutCharSys *system = ((CUT_SCENE_LOAD *)owner->scene)->character_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    CutChar *character = &system->characters[i];
    if (NuStrICmp(name, character->name) == 0) {
      *out = character->matrix;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006c9c40
static void NuGCutSceneUpdateMtx(Unk006c9c40CutScene *cs, f32 *mtx) {
  if (cs->model->bounds != 0) {
    cs->center[0] =
        (f32)((cs->model->bounds->max[0] + cs->model->bounds->min[0]) * 0.5);
    cs->center[1] =
        (f32)((cs->model->bounds->max[1] + cs->model->bounds->min[1]) * 0.5);
    cs->center[2] =
        (f32)((cs->model->bounds->max[2] + cs->model->bounds->min[2]) * 0.5);
  } else {
    cs->center[0] = 0.0f;
    cs->center[1] = 0.0f;
    cs->center[2] = 0.0f;
  }
  if (mtx != 0)
    NuVecMtxTransform(cs->center, cs->center, mtx);
}

// Keeps the register-convention static above alive until its real callers
// are matched.
void Unk_InlineUser_006c9c40(Unk006c9c40CutScene *cs, f32 *mtx) {
  NuGCutSceneUpdateMtx(cs, mtx);
}

struct Unk006c9ca0Alloc {
  void *Alloc(i32 size, i32 flags, const char *file, i32 line);
};

struct Unk006c9ca0Out {
  u32 w0;
  u32 data;
  u32 w8;
  u32 wc;
};

// FUNCTION: LEGOBATMAN 0x006c9ca0
static Unk006c9ca0Out *Unk_006c9ca0(u32 *arena, i32 *count) {
  Unk006c9ca0Out *out = 0;
  if (count != 0 && *count != 0) {
    if (arena != 0) {
      out = (Unk006c9ca0Out *)((*arena + 0xf) & 0xfffffff0);
      *arena = (u32)(out + 1);
      memset(out, 0, sizeof(*out));
      *arena = (*arena + 0xf) & 0xfffffff0;
      out->data = *arena;
      *arena += *count * 4;
      memset((void *)out->data, 0, *count * 4);
    } else {
      out = (Unk006c9ca0Out *)g_unk00ad7584_6c9ca0->Alloc(
          0x10, 1,
          "c:\\tt\\legobatman1_clean\\batman_"
          "resub2\\gameapi\\cutscene\\gcutscn."
          "cpp",
          0xbb4);
      out->data = (u32)g_unk00ad7584_6c9ca0->Alloc(
          *count * 4, 1,
          "c:\\tt\\legobatman1_clean\\batman_"
          "resub2\\gameapi\\cutscene\\gcutscn.cpp",
          0xbb5);
    }
  }
  return out;
}

// Keeps the register-convention static above alive until its real caller
// is matched.
Unk006c9ca0Out *__fastcall Unk_InlineUser_006c9ca0(u32 *arena, i32 *count) {
  return Unk_006c9ca0(arena, count);
}

struct CsCamStartSys {
  u32 count;
  u8 pad4[0x10 - 4];
  u8 starting_camera;
};

// FUNCTION: LEGOBATMAN 0x006c9d40
static void CutCameraSysStart(CsCamInst *state, CsCamStartSys *system) {
  u32 i;
  state->state_index = 0;
  state->camera_index = system->starting_camera;
  state->next_target_index = 0;
  for (i = 0; i < system->count; ++i) {
    CsCamState *camera_state = &state->states[i];
    camera_state->flags &= ~2;
    camera_state->event_index = 0;
  }
}

// Keeps CutCameraSysStart alive and static until its caller (0x006cf190,
// gcutscn.cpp) can share it.
void Unk_InlineUser_006c9d40(CsCamInst *a, CsCamStartSys *b, CsCamInst *c,
                             CsCamStartSys *d) {
  CutCameraSysStart(a, b);
  CutCameraSysStart(c, d);
}
