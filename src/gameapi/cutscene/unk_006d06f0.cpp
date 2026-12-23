// gameapi/cutscene/unk_006d06f0.cpp: TU of unknown name after gcutscn.cpp
// (cutscene event dispatch by name; "Fn" names go to a global table).

#include "../../nu2api/nu3d/nu3d_types.h"
#include "../../nu2api/nu3d/nuspecial.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "cutscene_types.h"
#include <stddef.h>
#include <stdio.h>

int NuStrNICmp(const char *a, const char *b, int n);

// Empty debug prints. The linker folds every empty function into 0x006c8d40
// (identical COMDAT folding), so one address hides several functions: an
// external one-argument hook (call kept) and this TU's own varargs print
// (known empty here, so the caller keeps edx live across the call).
void Unk006c8d40(char *name);
void CutsceneDebugPrintf(char *fmt, ...) {}
void Unk006d0330(void *data, i32 a, i32 b);

struct CutsceneFnEntry_s {
  char *name;          // 0x0
  void (*fn)(i32 arg); // 0x4
};

struct CutsceneNamedNode_s {
  CutsceneNamedNode_s *next; // 0x0
  char *name;                // 0x4
  void *data;                // 0x8
};

// GLOBAL: LEGOBATMAN 0x00ad75dc
extern CutsceneFnEntry_s *g_unk00ad75dc;

// FUNCTION: LEGOBATMAN 0x006d06f0
i32 Unk006d06f0(CutsceneNamedNode_s *list, char *name, i32 a, i32 b) {
  CutsceneFnEntry_s *entry = g_unk00ad75dc;
  if (NuStrNICmp(name, "Fn", 2) == 0) {
    for (; entry != NULL && entry->name != NULL; entry++) {
      if (NuStrICmp(name + 2, entry->name) == 0) {
        Unk006c8d40(name);
        if (entry->fn != NULL)
          entry->fn(0);
        return 0;
      }
    }
    return 0;
  }
  for (CutsceneNamedNode_s *node = list; node != NULL; node = node->next) {
    if (NuStrICmp(node->name, name) == 0) {
      Unk006c8d40(name);
      Unk006d0330(node->data, a, b);
      return 0;
    }
  }
  Unk006c8d40(name);
  return 0;
}

// 0x34-byte timed events.
struct CutsceneEvent_s {
  char *name; // 0x00
  i32 type;   // 0x04, 0 = always, 1 = timed
  u8 pad8[0xc - 8];
  u8 flags; // 0x0c, 4 = resettable, 8 = not on the first update
  u8 pad0d[0x2e - 0xd];
  i16 item; // 0x2e, index into the owner's item table, -1 = none
  u8 pad30[0x34 - 0x30];
};

struct CutsceneEvents_s {
  u8 pad0[8];
  i32 count;               // 0x08
  CutsceneEvent_s *events; // 0x0c
};

// 0x50-byte items.
struct CutsceneItem_s {
  u8 pad0[0x44];
  u8 flags; // 0x44, bit 0 = active
  u8 pad45[0x48 - 0x45];
  void *data; // 0x48
  u8 pad4c[0x50 - 0x4c];
};

struct CutsceneItems_s {
  u8 pad0[0x20];
  CutsceneItem_s *items; // 0x20
};

struct CutsceneEventOwner_s {
  CutsceneEventOwner_s *next; // 0x00
  u8 pad4[8 - 4];
  CutsceneEvents_s *events;  // 0x08
  u8 (*states)[4];           // 0x0c, [2] 0xff = live, [3] bit 0 = fired
  i32 i10;                   // 0x10, CutsceneItems_s *
  CutsceneNamedNode_s *list; // 0x14
  u8 pad18[0x38 - 0x18];
  u8 flags; // 0x38, bit 0 = paused
};

// FUNCTION: LEGOBATMAN 0x006d07b0
void Unk006d07b0(CutsceneEventOwner_s *owner, char **name, u8 *flags, i32 on) {
  char buf[32];
  if (on) {
    CutsceneDebugPrintf(*name, *name);
    flags[3] |= 1;
    Unk006d06f0(owner->list, *name, owner->i10, (i32)owner);
  } else {
    sprintf(buf, "reset_%s", *name);
    CutsceneDebugPrintf(*name, buf);
    flags[3] &= ~1;
    Unk006d06f0(owner->list, buf, owner->i10, (i32)owner);
  }
}

i32 Unk006ce030(CutsceneEvent_s *event, void *item, f32 *pos, f32 t);
i32 Unk006ce380(CutsceneEvent_s *event, f32 *pos, f32 t);

// GLOBAL: LEGOBATMAN 0x00ad74d4
extern CutsceneEventOwner_s *g_unk00ad74d4;

// FUNCTION: LEGOBATMAN 0x006d0850
void Unk006d0850(f32 *a, f32 t, i32 first) {
  for (CutsceneEventOwner_s *owner = g_unk00ad74d4; owner != NULL;
       owner = owner->next) {
    CutsceneEvents_s *events = owner->events;
    CutsceneItems_s *items = (CutsceneItems_s *)owner->i10;
    if (owner->flags & 1)
      continue;
    for (i32 i = 0; i < events->count; i++) {
      CutsceneEvent_s *event = &events->events[i];
      u8 *state = owner->states[i];
      i32 fire = 0;
      if (state[2] == 0xff && (!(state[3] & 1) || (event->flags & 4))) {
        switch (event->type) {
        case 0:
          fire = 1;
          break;
        case 1:
          if ((event->flags & 8) && first == 0 && !(state[3] & 1))
            break;
          if (event->item >= 0) {
            CutsceneItem_s *item = &items->items[event->item];
            if (!(item->flags & 1))
              break;
            if (item->data != NULL)
              fire = Unk006ce030(event, item->data, a, t);
            else
              fire = Unk006ce030(event, item, a, t);
          } else {
            fire = Unk006ce380(event, a, t);
          }
          break;
        }
      }
      if (fire) {
        if (!(state[3] & 1))
          Unk006d07b0(owner, &event->name, state, 1);
      } else if ((state[3] & 1) && (event->flags & 4)) {
        Unk006d07b0(owner, &event->name, state, 0);
      }
    }
  }
}

struct CutLocType_s {
  char *name;         // 0x0
  u8 flags;           // 0x4
  u8 pad5;            // 0x5
  u16 function_index; // 0x6
  u32 pad8;           // 0x8
};
struct CutLocSys_s {
  char *locators;      // 0x0
  CutLocType_s *types; // 0x4
  u8 count;            // 0x8
};
struct CutLocScene_s {
  char pad0[0x1c];
  CutLocSys_s *locator_system;
};
struct CutLocStates_s {
  char *locators;
};
struct INSTNUGCUTSCENE {
  INSTNUGCUTSCENE *next;
  char pad4[0x14];
  char matrix[0x40]; // 0x18
  char pad58[0x58 - 0x58];
};
struct INSTNUGCUTSCENE_V {
  char pad0[0x18];
  char matrix[0x40];
  CutLocScene_s *scene; // 0x58
  char pad5c[0x88 - 0x5c];
  u32 flags_88;
  char pad8c[0xa8 - 0x8c];
  CutLocStates_s *locator_instance;
};
extern INSTNUGCUTSCENE *g_unk00ad7534;
void FUN_006d0ba0(void *inst, void *sys, void *state, void *loc, f32 frame,
                  void *matrix, i32 paused);

// FUNCTION: LEGOBATMAN 0x006d0a00
i32 CutTriggerHit(f32 *pos, f32 radius, i16 amount) {
  for (CutsceneEventOwner_s *owner = g_unk00ad74d4; owner != NULL;
       owner = owner->next) {
    CutsceneEvents_s *events = owner->events;
    CutsceneItems_s *items = (CutsceneItems_s *)owner->i10;
    if (owner->flags & 1)
      continue;
    for (i32 i = 0; i < events->count; i++) {
      CutsceneEvent_s *event = &events->events[i];
      u8 *state = owner->states[i];
      if ((state[3] & 1) || state[2] != 0xff)
        continue;
      switch (event->type) {
      case 2:
        if (event->item >= 0) {
          CutsceneItem_s *item = &items->items[event->item];
          if (!(item->flags & 1))
            break;
          if (item->data != NULL) {
            if (Unk006ce030(event, item->data, pos, radius) != 0) {
              *(i16 *)state += amount;
              if (*(i16 *)state >= *(i16 *)((u8 *)event + 8))
                Unk006d07b0(owner, &event->name, state, 1);
              return 1;
            }
          } else if (Unk006ce030(event, item, pos, radius) != 0) {
            *(i16 *)state += amount;
            if (*(i16 *)state >= *(i16 *)((u8 *)event + 8))
              Unk006d07b0(owner, &event->name, state, 1);
            return 1;
          }
        } else if (Unk006ce380(event, pos, radius) != 0) {
          *(i16 *)state += amount;
          if (*(i16 *)state >= *(i16 *)((u8 *)event + 8))
            Unk006d07b0(owner, &event->name, state, 1);
          return 1;
        }
        break;
      }
    }
  }
  return 0;
}

struct CutLocLocator_s {
  char matrix[0x40];
  nuvec_s pivot; // 0x40
  char pad4c[4];
  void *animation; // 0x50
  u32 pad54;
  u8 flags;      // 0x58
  u8 type_index; // 0x59
  char pad5a[0xa];
};
struct CutLocState_s {
  f32 frame; // 0x0
  i32 index; // 0x4
};
struct CutDebrisType_s {
  char pad0[0x40];
  i16 frequency;
};
extern CutDebrisType_s **debtab;
extern void (*UpdateLocatorVfxFn)(i32, numtx_s *);
extern i32 (*TriggerLocatorVfxFn)(i32, numtx_s *);
extern void (*ReleaseLocatorVfxFn)(i32);
extern i32 CutSceneDebrisProcessMode;
extern f32 CutSceneDebrisAxisSize;
extern f32 debris_time_increment;
void Unk_006c8d20(char *name);
void NuAnimDataCalcTimeV2(void *animation, f32 frame, NUANIM_TIME2 *time);
i32 NuGCutLocatorIsVisble(CutLocLocator_s *locator, f32 frame,
                          NUANIM_TIME2 *time, f32 *scale, f32 *rate);
f32 *NuGCutLocatorCalcMtx(CutLocLocator_s *locator, f32 frame, numtx_s *matrix,
                          NUANIM_TIME2 *time);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
void AddDebrisEffect(i32 *index, i32 effect, f32 x, f32 y, f32 z);
void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position,
                                     NUVEC *orientation, NUVEC *momentum,
                                     i32 count, f32 scale);
void DebrisEmitterOrientationMtx(i32 index, numtx_s *m);
void DebrisEmitterPos(i32 index, f32 x, f32 y, f32 z);
void DebrisOrientationMtx(i32 index, numtx_s *m);
void DebrisPosOrientationMtx(i32 index, numtx_s *m);
void FUN_0057dd70(i32 index, f32 value);
void NuRndrAxisArrowsMtx(numtx_s *m, f32 size, i32 flags);
i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count,
                                       f32 time, NUMTX *emitter,
                                       NUMTX *particle, f32 scale);
void instGetLookAtLocatorInfo(void *instance, void *state);
void DebFreeInstantly(i32 *p);

// Stand-in for 0x006cabb0 (lives in gcutscn.cpp): gives FUN_006d0ba0 its
// register convention (locator in ecx, system in eax).
static void CutSceneLocatorDebrisUpdate(CutLocLocator_s *locator,
                                        CutLocSys_s *system,
                                        CutLocState_s *instance, f32 frame,
                                        numtx_s *parent) {
  CutLocType_s *type = &system->types[locator->type_index];
  u16 effect = type->function_index;
  NUANIM_TIME2 time;
  f32 scale;
  f32 rate;
  numtx_s matrix;
  nuvec_s *position;
  if (effect == 0xffff) {
    return;
  }
  if (debtab[effect] == NULL) {
    Unk_006c8d20(type->name);
  }
  if (locator->animation != NULL) {
    NuAnimDataCalcTimeV2(locator->animation, frame, &time);
  }
  if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, &rate) != 0) {
    if (scale < 0.0f && (locator->flags & 0x10) == 0) {
      scale = (f32)debtab[effect]->frequency * (0.0f - scale);
    }
    if ((f64)scale > 0.10000000149011612) {
      if ((locator->flags & 0x10) != 0 && instance->index != 0) {
        return;
      }
      NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
      if ((locator->flags & 0x4) != 0) {
        NuMtxPreTranslate(&matrix, &locator->pivot);
      }
      if (parent != NULL) {
        NuMtxMul(&matrix, &matrix, parent);
      }
      position = (nuvec_s *)&matrix.m30;
      if ((locator->flags & 0x10) != 0) {
        i32 finite = -1;
        AddScaledFiniteShotDebrisEffect(&finite, effect, position, 0, 0, 1,
                                        rate);
        DebrisEmitterOrientationMtx(finite, &matrix);
        instance->index = 1;
      } else if ((locator->flags & 0x20) != 0) {
        if (instance->index == -1) {
          AddDebrisEffect(&instance->index, effect, position->x, position->y,
                          position->z);
          FUN_0057dd70(instance->index, 0.0f);
        }
        if (instance->index > -1) {
          if (CutSceneDebrisProcessMode == 1) {
            DebrisEmitterPos(instance->index, position->x, position->y,
                             position->z);
          } else if (CutSceneDebrisProcessMode == 2) {
            DebrisOrientationMtx(instance->index, &matrix);
          } else {
            DebrisPosOrientationMtx(instance->index, &matrix);
          }
        }
        if (CutSceneDebrisAxisSize > 0.0f) {
          NuRndrAxisArrowsMtx(&matrix, CutSceneDebrisAxisSize, 0);
        }
      } else {
        AddScaledVariableShotDebrisEffect2(effect, position, (i32)scale,
                                           debris_time_increment, &matrix, 0,
                                           rate);
      }
      return;
    }
  }
  if ((locator->flags & 0x20) != 0) {
    if (instance->index > -1) {
      DebFreeInstantly(&instance->index);
    }
  } else {
    instance->index = 0;
  }
  instance->frame = 0.0f;
}

// Stand-in for 0x006cae70 (lives in gcutscn.cpp): gives FUN_006d0ba0 its
// register convention (locator in eax, system in ecx).
static void CutSceneLocatorVfxUpdate(CutLocLocator_s *locator,
                                     CutLocSys_s *system,
                                     CutLocState_s *instance, f32 frame,
                                     numtx_s *parent) {
  i32 effect = system->types[locator->type_index].function_index;
  NUANIM_TIME2 time;
  f32 scale = 0.0f;
  numtx_s matrix;
  __declspec(align(16)) numtx_s aligned_matrix;
  if (effect < 0 || TriggerLocatorVfxFn == NULL ||
      ReleaseLocatorVfxFn == NULL) {
    return;
  }
  if (locator->animation != NULL) {
    NuAnimDataCalcTimeV2(locator->animation, frame, &time);
  }
  if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, NULL) != 0 &&
      (f64)scale > 0.10000000149011612) {
    NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
    if ((locator->flags & 0x4) != 0) {
      NuMtxPreTranslate(&matrix, &locator->pivot);
    }
    if (parent != NULL) {
      NuMtxMul(&matrix, &matrix, parent);
    }
    NuMtxCopyInline((f32 *)&aligned_matrix, (f32 *)&matrix);
    if (instance->index >= 0 && UpdateLocatorVfxFn != NULL) {
      UpdateLocatorVfxFn(instance->index, &aligned_matrix);
    } else {
      instance->index = TriggerLocatorVfxFn(effect, &aligned_matrix);
    }
  } else {
    if (instance->index >= 0) {
      ReleaseLocatorVfxFn(instance->index);
    }
    instance->index = -1;
  }
}

// Stand-in for 0x006cfdf0 (lives in gcutscn.cpp): gives FUN_006d0ba0 its
// register convention (instance in edx).
static void CutSceneLocatorLookAtUpdate(CutLocLocator_s *locator,
                                        CutLocState_s *instance, f32 frame,
                                        numtx_s *parent, void *owner) {
  numtx_s locator_matrix;
  numtx_s joints[256];
  i32 magic = *(i32 *)locator->animation;
  if ((magic & 0xffffff00) != 0x414e4900) {
    return;
  }
  char *state = (char *)instance->index;
  instGetLookAtLocatorInfo(owner, state);
  if (*(u16 *)(state + 8) == 0 || *(void **)state == NULL) {
    return;
  }
  f32 *values = NuGCutLocatorCalcMtx(locator, frame, &locator_matrix, NULL);
  if ((locator->flags & 0x4) != 0) {
    NuMtxPreTranslate(&locator_matrix, &locator->pivot);
  }
  if (parent != NULL) {
    NuMtxMul(&locator_matrix, &locator_matrix, parent);
  }
  NuMtxMul(&joints[0], &locator_matrix, (numtx_s *)values);
}

typedef void (*CutLocFunction_t)(void *owner, CutLocSys_s *system,
                                 CutLocState_s *instance,
                                 CutLocLocator_s *locator, f32 frame,
                                 numtx_s *parent, i32 paused);
struct CutLocFunctionEntry_s {
  char *name;
  char pad4[0xc];
  CutLocFunction_t update; // 0x10
};
struct CutLocOwner_s {
  char pad0[0x98];
  f32 rate; // 0x98
};
// GLOBAL: LEGOBATMAN 0x00ad75bc
extern void (*g_unk00ad75bc)(CutLocSys_s *system, CutLocState_s *instance,
                             CutLocLocator_s *locator, f32 frame,
                             numtx_s *parent, i32 paused);
// GLOBAL: LEGOBATMAN 0x00ad75c4
extern CutLocFunctionEntry_s *CutSceneLocatorFunctions;

// STUB: LEGOBATMAN 0x006d0ba0
void FUN_006d0ba0(void *inst, void *sys, void *state, void *loc, f32 frame,
                  void *matrix, i32 paused) {
  CutLocLocator_s *locator = (CutLocLocator_s *)loc;
  CutLocSys_s *system = (CutLocSys_s *)sys;
  CutLocState_s *instance = (CutLocState_s *)state;
  CutLocType_s *type = &system->types[locator->type_index];
  if (type->flags & 0x1) {
    if (paused == 0) {
      CutSceneLocatorDebrisUpdate(locator, system, instance, frame,
                                  (numtx_s *)matrix);
    }
  } else if (type->flags & 0x2) {
    if (type->function_index != 0xffff) {
      CutLocFunction_t update =
          CutSceneLocatorFunctions[type->function_index].update;
      if (update != NULL) {
        update(inst, system, instance, locator, frame, (numtx_s *)matrix,
               paused);
      }
    }
  } else if (type->flags & 0x10) {
    if (paused == 0) {
      CutSceneLocatorVfxUpdate(locator, system, instance, frame,
                               (numtx_s *)matrix);
    }
  } else if (type->flags & 0x4) {
    if (g_unk00ad75bc != NULL && ((CutLocOwner_s *)inst)->rate != 0.0f) {
      g_unk00ad75bc(system, instance, locator, frame, (numtx_s *)matrix,
                    paused);
    }
  } else if (type->flags & 0x8) {
    if (paused == 0) {
      CutSceneLocatorLookAtUpdate(locator, instance, frame, (numtx_s *)matrix,
                                  inst);
    }
  }
}

struct CutRigidAnim_s;
struct CutRigid_s {
  char pad0[0x50];
  void *state_animation; // 0x50
  u32 pad54;
  u8 flags;         // 0x58
  u8 uses_locator;  // 0x59
  u8 locator_index; // 0x5a
  u8 pad5b;
};
struct CutRigidSys_s {
  CutRigid_s *rigids; // 0x0
  u16 count;          // 0x4
};
struct CutRigidObject_s {
  nuhspecial_s special; // 0x0
  u8 state_index;       // 0xc
  u8 visible;           // 0xd
  u8 pade[2];
};
struct CutRigidObjects_s {
  CutRigidObject_s *rigids;
};
struct CutRigidScene_s {
  char pad0[0x14];
  CutRigidSys_s *rigid_system; // 0x14
  u32 pad18;
  CutLocSys_s *locator_system; // 0x1c
};
struct CutLocStateList_s {
  CutLocState_s *locators;
};
struct CutRigidInst_s {
  char pad0[0x18];
  numtx_s matrix;         // 0x18
  CutRigidScene_s *scene; // 0x58
  char pad5c[0x88 - 0x5c];
  u32 flags_88;
  u32 flags_8c;
  char pad90[0xa0 - 0x90];
  CutRigidObjects_s *rigid_instance; // 0xa0
  u32 pada4;
  CutLocStateList_s *locator_instance; // 0xa8
  char padac[0xe8 - 0xac];
  f32 alpha; // 0xe8
};

i32 FUN_00719950(void *animation, u8 *index, u8 *out, f32 frame);
extern "C" void NuSpecialSetVisibility(void *special, int visible);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
void NuGCutRigidCalcMtx(CutRigid_s *rigid, f32 frame, numtx_s *matrix);
void NuSpecialSetDrawMtx(nuhspecial_s *special, numtx_s *matrix);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
// GLOBAL: LEGOBATMAN 0x00ad75b4
extern void (*g_unk00ad75b4)(CutRigid_s *rigid, nuhspecial_s *special,
                             numtx_s *matrix);
// GLOBAL: LEGOBATMAN 0x00ad75b0
extern void (*g_unk00ad75b0)(CutRigid_s *rigid, numtx_s *matrix);

// FUNCTION: LEGOBATMAN 0x006d0ce0
void FUN_006d0ce0(void *inst_p, f32 frame, i32 paused) {
  CutRigidInst_s *inst = (CutRigidInst_s *)inst_p;
  CutRigidScene_s *scene = inst->scene;
  CutRigidSys_s *system = scene->rigid_system;
  CutRigidObjects_s *objects = inst->rigid_instance;
  u8 visible = 0;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    CutRigid_s *rigid = &system->rigids[i];
    CutRigidObject_s *object = &objects->rigids[i];
    numtx_s matrix;
    if ((rigid->flags & 2) && !(inst->flags_8c & 0x2000)) {
      continue;
    }
    if (!(rigid->flags & 4) || (inst->flags_8c & 0x2000)) {
      continue;
    }
    if (rigid->state_animation != NULL &&
        FUN_00719950(rigid->state_animation, &object->state_index, &visible,
                     frame) != 0) {
      if (visible != 0) {
        NuSpecialSetVisibility(&object->special, 1);
      } else {
        NuSpecialSetVisibility(&object->special, 0);
      }
    }
    if (NuSpecialGetVisibilityFn(&object->special) == 0) {
      continue;
    }
    NuGCutRigidCalcMtx(rigid, frame, &matrix);
    if (inst->flags_88 & 0x80) {
      NuMtxMul(&matrix, &matrix, &inst->matrix);
    }
    NuSpecialSetDrawMtx(&object->special, &matrix);
    if (NuSpecialGetVisibilityFn(&object->special) != 0 &&
        rigid->locator_index != 0xff) {
      CutLocSys_s *locators = scene->locator_system;
      CutLocStateList_s *states = inst->locator_instance;
      for (i32 j = 0; j < rigid->uses_locator; ++j) {
        i32 index = rigid->locator_index + j;
        FUN_006d0ba0(inst, locators, &states->locators[index],
                     (CutLocLocator_s *)locators->locators + index, frame,
                     &matrix, paused);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006d0e90
static __declspec(noinline) void FUN_006d0e90(void *inst, f32 frame) {
  FUN_006d0ce0(inst, frame, 0);
}

// Keeps FUN_006d0e90 alive and static until its caller is in this file.
void Unk_InlineUser_006d0e90(void *inst, f32 frame) {
  FUN_006d0e90(inst, frame);
}

// FUNCTION: LEGOBATMAN 0x006d0eb0
void FUN_006d0eb0(void *inst_p, f32 frame, i32 paused) {
  CutRigidInst_s *inst = (CutRigidInst_s *)inst_p;
  CutRigidScene_s *scene = inst->scene;
  CutRigidSys_s *system = scene->rigid_system;
  CutRigidObjects_s *objects = inst->rigid_instance;
  u8 visible;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    CutRigid_s *rigid = &system->rigids[i];
    CutRigidObject_s *object = &objects->rigids[i];
    numtx_s matrix;
    if (!(rigid->flags & 2) || !(rigid->flags & 4)) {
      continue;
    }
    if (rigid->state_animation != NULL &&
        FUN_00719950(rigid->state_animation, &object->state_index, &visible,
                     frame) != 0) {
      object->visible = visible != 0;
    }
    if (object->visible == 0) {
      continue;
    }
    NuGCutRigidCalcMtx(rigid, frame, &matrix);
    if (inst->flags_88 & 0x80) {
      NuMtxMul(&matrix, &matrix, &inst->matrix);
    }
    if (inst->alpha == 1.0f) {
      NuSpecialDrawAt(&object->special, &matrix);
    } else {
      NuSpecialDrawAtAlpha(&object->special, &matrix, inst->alpha);
    }
    if (g_unk00ad75b4 != NULL) {
      g_unk00ad75b4(rigid, &object->special, &matrix);
    }
    if (g_unk00ad75b0 != NULL) {
      g_unk00ad75b0(rigid, &matrix);
    }
    if (rigid->locator_index != 0xff) {
      CutLocSys_s *locators = scene->locator_system;
      CutLocStateList_s *states = inst->locator_instance;
      for (i32 j = 0; j < rigid->uses_locator; ++j) {
        i32 index = rigid->locator_index + j;
        FUN_006d0ba0(inst, locators, &states->locators[index],
                     (CutLocLocator_s *)locators->locators + index, frame,
                     &matrix, paused);
      }
    }
  }
}

struct CutEndScene_s {
  char pad0[8];
  f32 f8;
  char padc[0x14 - 0xc];
  i32 i14;
  char pad18[4];
  void *i1c;
};
struct CutEndInst_s {
  char pad0[0x58];
  CutEndScene_s *scene;
  char pad5c[0x88 - 0x5c];
  u32 flags_88;
  u32 flags_8c;
  f32 f90;
  f32 f94;
  char pad98[4];
  u8 *p9c;
  char pada0[4];
  i32 ia4;
  void *ia8;
};
void FUN_006d0ce0(void *inst, f32 t, i32 a);
void CutSceneEndCharactersPC(void *inst, f32 frame);

extern u8 g_unk029f3e01;
void instNuGCutSceneEndButNotSystems(void *cs);

struct StEndVoice_s {
  u8 unknown_00[0x80];
  f32 first;
  f32 second;
};
struct StEndOwner_s {
  u8 unknown_00[0xc];
  StEndVoice_s **voices;
};
struct StEndSound_s {
  StEndOwner_s *owner;
  u8 unknown_04[4];
  i16 active;
  u16 third_voice;
  u8 unknown_0c[2];
  u16 first_voice;
  u16 second_voice;
};
struct StEndLoc_s {
  u8 unknown_00[0x58];
  u8 flags;
  u8 type_index;
  u8 unknown_5a[0xa];
};
struct StEndType_s {
  char *name;
  u8 flags;
  u8 unknown_05;
  u16 function_index;
  u32 unknown_08;
};
struct StEndSys_s {
  StEndLoc_s *locators;
  StEndType_s *types;
  u8 count;
};
struct StEndState_s {
  f32 frame;
  union {
    i32 index;
    StEndSound_s *sound;
  } effect;
};
struct StEndStates_s {
  StEndState_s *locators;
};
// Stand-in for 0x006ca890 (lives in gcutscn.cpp): gives FUN_006d1200 its
// register convention (system in edi).
static void FUN_006ca890(StEndStates_s *instance, StEndSys_s *system) {
  u32 i;
  for (i = 0; i < system->count; ++i) {
    StEndState_s *state = &instance->locators[i];
    StEndLoc_s *locator;
    StEndType_s *type;
    state->frame = 0.0f;
    locator = &system->locators[i];
    type = &system->types[locator->type_index];
    if ((type->flags & 0x8) != 0) {
      StEndSound_s *sound = state->effect.sound;
      StEndOwner_s *owner;
      if (sound->active != 0 && (owner = sound->owner) != NULL) {
        StEndVoice_s *voice;
        if (sound->first_voice != 0) {
          voice = owner->voices[sound->first_voice - 1];
          voice->first = 0.0f;
          voice->second = 0.0f;
        }
        if (sound->second_voice != 0) {
          voice = owner->voices[sound->second_voice - 1];
          voice->first = 0.0f;
          voice->second = 0.0f;
        }
        if (sound->third_voice != 0) {
          voice = owner->voices[sound->third_voice - 1];
          voice->first = 0.0f;
          voice->second = 0.0f;
        }
      }
    } else if ((type->flags & 0x1) != 0) {
      if ((locator->flags & 0x20) != 0 && state->effect.index > -1) {
        DebFreeInstantly(&state->effect.index);
      }
    } else if ((type->flags & 0x10) != 0) {
      if (ReleaseLocatorVfxFn != NULL) {
        ReleaseLocatorVfxFn(state->effect.index);
      }
      state->effect.index = -1;
      state->frame = 0.0f;
    }
  }
}

struct instnugcutscene_s;
struct GCutscene;
struct CutUpdateInst_s;

// GLOBAL: LEGOBATMAN 0x0099f178
extern i32 g_unk0099f178;
extern i32 g_unk0099f17c;
extern i32 g_unk0099f180;

void FUN_006cf820(instnugcutscene_s *instance, f32 frame);
void GCutsceneFireItemCallback2(GCutscene *cs, float t, void *user);
static void CutSceneTriggerSysUpdate(CutUpdateInst_s *instance, f32 frame);

struct CutDrawScene_s {
  char pad0[8];
  f32 duration;
};
struct CutDrawInst_s {
  char pad0[0x58];
  CutDrawScene_s *scene; // 0x58
  char pad5c[0x88 - 0x5c];
  u32 flags_88;
  u32 flags_8c;
  f32 current_frame; // 0x90
  f32 render_frame;  // 0x94
  char pad98[4];
  void *camera_instance;    // 0x9c
  void *rigid_instance;     // 0xa0
  void *character_instance; // 0xa4
  void *locator_instance;   // 0xa8
  void *trigger_instance;   // 0xac
};

// FUNCTION: LEGOBATMAN 0x006d1080
void FUN_006d1080(CutDrawInst_s *instance) {
  instance->render_frame = instance->current_frame;
  CutDrawScene_s *scene = instance->scene;
  if (instance->flags_88 & 0x40000) {
    if (g_unk0099f178 != 0 && instance->camera_instance != NULL) {
      FUN_006cf820((instnugcutscene_s *)instance,
                   scene->duration - instance->current_frame);
    }
    if (g_unk0099f180 != 0 && instance->character_instance != NULL) {
      GCutsceneFireItemCallback2((GCutscene *)instance,
                                 scene->duration - instance->render_frame,
                                 (void *)1);
    }
    if (instance->trigger_instance != NULL) {
      CutSceneTriggerSysUpdate((CutUpdateInst_s *)instance,
                               scene->duration - instance->render_frame);
    }
    if (g_unk0099f17c != 0 && instance->rigid_instance != NULL) {
      FUN_006d0ce0(instance, scene->duration - instance->render_frame, 1);
    }
  } else {
    if (g_unk0099f178 != 0 && instance->camera_instance != NULL) {
      FUN_006cf820((instnugcutscene_s *)instance, instance->current_frame);
    }
    if (g_unk0099f180 != 0 && instance->character_instance != NULL) {
      GCutsceneFireItemCallback2((GCutscene *)instance, instance->render_frame,
                                 (void *)1);
    }
    if (instance->trigger_instance != NULL) {
      CutSceneTriggerSysUpdate((CutUpdateInst_s *)instance,
                               instance->render_frame);
    }
    if (g_unk0099f17c != 0 && instance->rigid_instance != NULL) {
      FUN_006d0ce0(instance, instance->render_frame, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006d1200
void FUN_006d1200(CutEndInst_s *inst) {
  CutEndScene_s *scene = inst->scene;
  instNuGCutSceneEndButNotSystems(inst);
  inst->f90 = scene->f8;
  inst->flags_8c &= 0xffffffbf;
  inst->flags_88 = (inst->flags_88 & 0xfffffffd) | 0x1000;
  g_unk029f3e01 = 1;
  if (inst->flags_88 & 0x40000) {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, (f32)(inst->scene->f8 - inst->f90), 0);
    }
    if (inst->ia4 != 0) {
      CutSceneEndCharactersPC(inst, inst->scene->f8 - inst->f90);
    }
  } else {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, inst->f90, 0);
    }
    if (inst->ia4 != 0) {
      CutSceneEndCharactersPC(inst, inst->f90);
    }
  }
  void *ia8 = inst->ia8;
  if (ia8 != NULL) {
    FUN_006ca890((StEndStates_s *)ia8, (StEndSys_s *)scene->i1c);
  }
  g_unk029f3e01 = 0;
  {
    u8 *q = inst->p9c;
    if (q != NULL && (i8)q[9] >= 0) {
      g_unk00ad7555 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006d1300
void FUN_006d1300(CutEndInst_s *inst) {
  inst->f90 = 1.0f;
  inst->flags_88 &= 0xffffeffd;
  inst->f94 = 1.0f;
  inst->flags_8c &= 0xffffffbf;
  CutEndScene_s *scene = inst->scene;
  if (inst->flags_88 & 0x40000) {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, (f32)(scene->f8 - 1.0), 0);
    }
    if (inst->ia4 != 0) {
      CutSceneEndCharactersPC(inst, inst->scene->f8 - inst->f90);
    }
  } else {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, 1.0f, 0);
    }
    if (inst->ia4 != 0) {
      CutSceneEndCharactersPC(inst, inst->f90);
    }
  }
  if (inst->ia8 != NULL) {
    FUN_006ca890((StEndStates_s *)inst->ia8, (StEndSys_s *)scene->i1c);
  }
  u8 *q = inst->p9c;
  if (q != NULL && (i8)q[9] >= 0) {
    g_unk00ad7555 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006d13f0
static void FUN_006d13f0(CutEndInst_s *inst, u16 flag) {
  u32 flags = (inst->flags_88 & 0xfffffffd) | ((flag & 1) << 1) | 0x1000 | 1;
  CutEndScene_s *scene = inst->scene;
  inst->f90 = scene->f8;
  inst->flags_88 = flags;
  inst->flags_8c = (inst->flags_8c & 0xffffffbf) | ((flag & 1) << 6);
  g_unk029f3e01 = 1;
  if (inst->flags_88 & 0x40000) {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, (f32)(inst->scene->f8 - inst->f90), 0);
    }
  } else {
    if (scene->i14 != 0) {
      FUN_006d0ce0(inst, inst->f90, 0);
    }
  }
  if (inst->ia8 != NULL) {
    FUN_006ca890((StEndStates_s *)inst->ia8, (StEndSys_s *)scene->i1c);
  }
  g_unk029f3e01 = 0;
  u8 *q = inst->p9c;
  if (q != NULL && (i8)q[9] >= 0) {
    g_unk00ad7555 = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x006d14c0
void instNuGCutSceneJumpToEnd(CutEndInst_s *inst) { FUN_006d13f0(inst, 0); }

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x006d14d0
void instNuGCutSceneJumpToEndFlagged(CutEndInst_s *inst) {
  FUN_006d13f0(inst, 1);
}

// The cutscene instance and its scene as the per-frame update sees them.
struct CutTrigEvent_s {
  i16 index; // 0x0
  u8 pad2[6];
  void *state_animation; // 0x8
};
struct CutTrigSystem_s {
  i32 count;
  CutTrigEvent_s *events;
};
struct CutTrigState_s {
  u8 state_index;
};
struct CutTrigFlag_s {
  u16 pad0;
  u8 flags; // 0x2
  u8 pad3;
};
struct CutTrigOwner_s {
  u8 pad0[0xc];
  CutTrigFlag_s *trigger_states; // 0xc
};
struct CutTrigInst_s {
  CutTrigState_s *states; // 0x0
  CutTrigOwner_s *owner;  // 0x4
};
struct CutUpdateScene_s {
  i32 version; // 0x00
  u8 pad4[4];
  f32 duration; // 0x08
  u8 padc[0x24 - 0xc];
  CutTrigSystem_s *trigger_system; // 0x24
  u8 pad28[4];
  char *filename; // 0x2c
  u8 pad30[0x38 - 0x30];
  u32 flags; // 0x38, 1 = streamed, 4 = has sfx, 8 = stream pending
  u8 pad3c[4];
  u8 last_stream; // 0x40
};
struct CutUpdateInst_s {
  CutUpdateInst_s *next; // 0x00
  u8 pad4[0x18 - 4];
  f32 matrix[16];                // 0x18
  CutUpdateScene_s *scene;       // 0x58
  CutUpdateScene_s *saved_scene; // 0x5c
  f32 center[3];                 // 0x60
  f32 bounds_min[3];             // 0x6c
  f32 bounds_max[3];             // 0x78
  f32 radius_squared;            // 0x84
  union {
    i32 flags_88;
    struct {
      u32 advancing : 1;        // 0x1
      u32 playing : 1;          // 0x2
      u32 paused_flag : 1;      // 0x4
      u32 loop : 1;             // 0x8
      u32 ping_pong : 1;        // 0x10
      u32 hold_first_frame : 1; // 0x20
      u32 auto_start : 1;       // 0x40
      u32 flags_88_bits_7_9 : 3;
      u32 visible : 1;              // 0x400
      u32 suspended : 1;            // 0x800
      u32 ended : 1;                // 0x1000
      i32 repeat_count : 5;         // 0x88:13
      u32 reverse : 1;              // 0x40000
      u32 synchro : 8;              // 0x88:19
      u32 next_stream_ready : 1;    // 0x8000000
      i32 active_stream_buffer : 1; // 0x88:28
      u32 streamed : 1;             // 0x20000000
      u32 skipping : 1;             // 0x40000000
      u32 flags_88_bit_31 : 1;
    };
  };
  union {
    u32 flags_8c;
    struct {
      i32 skip_frames : 4;
      u32 skippable : 1;       // 0x10
      u32 sfx_fixup : 1;       // 0x20
      u32 hold_last_frame : 1; // 0x40
      u32 stream_loading : 1;  // 0x80
      u32 flags_8c_bit_8 : 1;
      u32 lock_player : 1; // 0x200
      u32 stream_skip : 1; // 0x400
      u32 flags_8c_bit_11 : 1;
      u32 camera_changed : 1; // 0x1000
    };
  };
  f32 current_frame;                       // 0x90
  f32 render_frame;                        // 0x94
  f32 rate;                                // 0x98
  void *camera_instance;                   // 0x9c
  void *rigid_instance;                    // 0xa0
  void *character_instance;                // 0xa4
  void *locator_instance;                  // 0xa8
  CutTrigInst_s *trigger_instance;         // 0xac
  CutUpdateInst_s *chained_instance;       // 0xb0
  void (*end_callback)(CutUpdateInst_s *); // 0xb4
  u32 pad_b8;
  void *stream_buffers[2]; // 0xbc
  u8 padc4[0xd8 - 0xc4];
  u16 skip_countdown; // 0xd8
  u8 padda[5];
  u8 stream_index;          // 0xdf
  f32 accumulated_duration; // 0xe0
  f32 elapsed;              // 0xe4
  f32 alpha;                // 0xe8
  void *pending_stream;     // 0xec
  u8 padf0[4];
  CutUpdateInst_s *queued_stream_instance; // 0xf4
};
extern CutUpdateInst_s *g_cutNodeList_ad7534;
extern i32 g_cutCounter_ad754c;
extern i32 g_cutAnyFlagged_ad7540;
extern i32 g_cut_ad756c;
extern i32 g_cut_ad7570;
extern i32 g_cut_ad7574;
extern i32 g_cut_ad757c;
// GLOBAL: LEGOBATMAN 0x00ad7580
extern i32 g_unk00ad7580;
// GLOBAL: LEGOBATMAN 0x00ad75c0
extern void (*g_unk00ad75c0)(CutUpdateInst_s *instance);
extern CutUpdateInst_s *g_cutSceneLoadingInstance_ad7578;
extern i32 g_unk0099f174;
extern i32 g_unk0099f178;
extern i32 g_unk0099f17c;
extern i32 g_unk0099f180;

struct SwInstance;
struct CUT_SCENE_LOAD;
struct GCutscene;
struct instnugcutscene_s;
struct TfAnim;
struct HoldInst {
  void Hold();
};
NUVEC *NuCameraGetAxes2(void);
void instNuGCutSceneStart(instnugcutscene_s *instance);
void Unk_006c8d50(char *filename);
void copyAnims(CUT_SCENE_LOAD *target, CUT_SCENE_LOAD *source);
void CutSceneSwapStreamAsset(SwInstance *instance);
i32 StateAnimEvaluate(TfAnim *a, u8 *idx, u8 *value, f32 t);
void FUN_006cf820(instnugcutscene_s *instance, f32 frame);
void GCutsceneFireItemCallback2(GCutscene *cs, float t, void *user);

struct SwBounds {
  f32 min[3];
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
f32 DistSqrToUnk716a80(f32 *a);
i32 FUN_006f2490(SwBounds *b, f32 *min, f32 *mtx, f32 r, i32 z);

// Stand-in for 0x006c9620 (lives in unk_006c8f30.cpp): gives FUN_006d14e0 its
// register convention (instance in esi).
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
    } else if (FUN_006f2490(scene->bounds, scene->bounds->min,
                            (f32 *)&numtx_identity, 0.0f, 0) == 0) {
      instance->flags &= ~0x400;
    }
  }
}

// Stand-in for 0x006cf6b0 (lives in gcutscn.cpp): gives FUN_006d14e0 its
// register convention (instance in esi).
static void Unk_006cf6b0(CutUpdateInst_s *instance, f32 elapsed) {
  if (instance->stream_index == instance->saved_scene->last_stream) {
    instance->current_frame = (f32)(instance->scene->duration - 1.0);
  }
  instance->current_frame -= instance->rate * elapsed;
  if (g_cutSceneLoadingInstance_ad7578 != 0) {
    return;
  }
  if (instance->stream_index == instance->saved_scene->last_stream - 1) {
    if ((instance->flags_8c & 0x80) != 0) {
      Unk_006c8d50(instance->scene->filename);
    } else if (instance->pending_stream != 0) {
      Unk_006c8d50(instance->scene->filename);
    } else {
      if (instance->active_stream_buffer != 0) {
        instance->pending_stream = instance->stream_buffers[1];
        instance->active_stream_buffer = 0;
      } else {
        instance->pending_stream = instance->stream_buffers[0];
        instance->active_stream_buffer = 1;
      }
      Unk_006c8d50(instance->scene->filename);
    }
    if (g_unk0099f174 < 2) {
      copyAnims((CUT_SCENE_LOAD *)instance->scene,
                (CUT_SCENE_LOAD *)instance
                    ->stream_buffers[instance->active_stream_buffer & 1]);
    } else {
      CutSceneSwapStreamAsset((SwInstance *)instance);
    }
    instance->stream_index = instance->scene->last_stream;
    instNuGCutSceneStart((instnugcutscene_s *)instance);
    instance->current_frame = (f32)(instance->scene->duration - 1.0);
  } else {
    instance->stream_index = (u8)(instance->scene->last_stream - 1);
    instance->pending_stream = (instance->flags_88 & 0x10000000) != 0
                                   ? instance->stream_buffers[0]
                                   : instance->stream_buffers[1];
    g_cutSceneLoadingInstance_ad7578 = instance;
  }
}

// Stand-in for 0x006cc880 (lives in gcutscn.cpp): gives FUN_006d14e0 its
// register convention (instance in eax).
static void CutSceneTriggerSysUpdate(CutUpdateInst_s *instance, f32 frame) {
  CutTrigInst_s *states = instance->trigger_instance;
  CutTrigSystem_s *system = instance->scene->trigger_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    CutTrigEvent_s *event = &system->events[i];
    u8 value;
    if (event->state_animation != NULL) {
      CutTrigState_s *state = &states->states[i];
      if (StateAnimEvaluate((TfAnim *)event->state_animation,
                            &state->state_index, &value, frame) != 0) {
        if (value != 0) {
          states->owner->trigger_states[event->index].flags |= 1;
        } else {
          states->owner->trigger_states[event->index].flags &= ~1;
        }
      }
    }
  }
}

// Per-frame update of one cutscene instance.
static inline i32 CutSceneSwapStreamBuffers(CutUpdateInst_s *instance,
                                            i32 force) {
  if (instance->stream_loading && force == 0) {
    Unk_006c8d50(instance->scene->filename);
    return 0;
  }
  if (instance->pending_stream != NULL) {
    Unk_006c8d50(instance->scene->filename);
    return 0;
  }
  if (instance->active_stream_buffer) {
    instance->active_stream_buffer = 0;
    instance->pending_stream = instance->stream_buffers[1];
  } else {
    instance->active_stream_buffer = 1;
    instance->pending_stream = instance->stream_buffers[0];
  }
  Unk_006c8d50(instance->scene->filename);
  return 1;
}

// STUB: LEGOBATMAN 0x006d14e0
void FUN_006d14e0(CutUpdateInst_s *instance, i32 paused, i32 skip,
                  f32 elapsed) {
  CutUpdateScene_s *scene = instance->scene;
  f32 overflow;
  f64 end_frame;
  instance->camera_changed = 0;
  instance->synchro = g_cutCounter_ad754c;
  if ((instance->flags_88 & 0x800) != 0 || (scene->flags & 8) != 0) {
    return;
  }
  instance->elapsed = elapsed;
  if (g_unk00ad75c0 != NULL && (scene->flags & 4) != 0 && instance->sfx_fixup) {
    numtx_s *camera = (numtx_s *)NuCameraGetAxes2();
    if (camera != NULL && camera->m30 < instance->bounds_max[0] &&
        camera->m30 > instance->bounds_min[0] &&
        camera->m31 < instance->bounds_max[1] &&
        camera->m31 > instance->bounds_min[1] &&
        camera->m32 < instance->bounds_max[2] &&
        camera->m32 > instance->bounds_min[2]) {
      g_unk00ad75c0(instance);
    }
  }
  instance->skipping = 0;
  if (instance->skip_countdown != 0 && !instance->advancing &&
      instance->skip_frames != 0) {
    instance->skip_frames--;
    instance->skipping = 1;
    paused = 1;
  }
  if (!instance->playing) {
    if (instance->advancing || !instance->auto_start) {
      return;
    }
    instNuGCutSceneStart((instnugcutscene_s *)instance);
  }
  if ((scene->flags & 8) != 0 && !instance->next_stream_ready) {
    return;
  }
  if (instance->scene->version >= 2) {
    if (instance->streamed && g_cutSceneLoadingInstance_ad7578 == NULL &&
        !instance->next_stream_ready &&
        instance->stream_index != instance->saved_scene->last_stream) {
      g_cutSceneLoadingInstance_ad7578 = instance;
    } else if (instance->queued_stream_instance != NULL &&
               g_cutSceneLoadingInstance_ad7578 == NULL &&
               instance->stream_index == instance->saved_scene->last_stream) {
      g_cutSceneLoadingInstance_ad7578 = instance->queued_stream_instance;
      instance->queued_stream_instance = NULL;
    }
  }
  instNuGCutSceneClipTest((SwClipInstance *)instance);
  if (!instance->visible) {
    return;
  }
  if (instance->paused_flag) {
    paused = 1;
  }
  if ((g_unk00ad7580 != 0 || instance->skippable) && scene->version >= 2 &&
      (scene->flags & 1) != 0) {
    if (skip != 0) {
      instance->stream_skip = 1;
    } else {
      g_cut_ad7570 = 1;
    }
  } else if (instance->skippable) {
    if (skip != 0) {
      instance->current_frame =
          scene->duration - 1.0 - instance->rate * elapsed;
      g_cut_ad7574 = 1;
    } else {
      g_cut_ad7570 = 1;
    }
  }
  if (instance->lock_player) {
    g_cut_ad757c = 1;
  }
  if (instance->advancing) {
    if (paused == 0) {
      instance->current_frame += instance->rate * elapsed;
      if (instance->stream_skip) {
        Unk_006cf6b0(instance, elapsed);
      }
      if (instance->current_frame < 1.0f) {
        if (instance->ping_pong) {
          if (instance->loop) {
            if (instance->rate < 0.0f) {
              instance->rate = -instance->rate;
            }
            instance->current_frame = 2.0 - instance->current_frame;
          } else {
            if (instance->repeat_count > 0) {
              overflow = 1.0f - instance->current_frame;
              instance->repeat_count--;
              instNuGCutSceneStart((instnugcutscene_s *)instance);
              instance->advancing = 1;
              instance->current_frame += overflow;
            } else if (instance->chained_instance != NULL) {
              overflow = 1.0f - instance->current_frame;
              FUN_006d1300((CutEndInst_s *)instance);
              instNuGCutSceneStart(
                  (instnugcutscene_s *)instance->chained_instance);
              instance->chained_instance->current_frame += overflow;
              instNuGCutSceneClipTest(
                  (SwClipInstance *)instance->chained_instance);
              FUN_006d14e0(instance->chained_instance, 0, skip, elapsed);
              instance->chained_instance = NULL;
              return;
            } else {
              FUN_006d1300((CutEndInst_s *)instance);
              return;
            }
          }
        } else if (instance->hold_first_frame) {
          instance->current_frame = 1.0f;
        } else {
          FUN_006d1300((CutEndInst_s *)instance);
        }
      } else {
        end_frame = scene->duration - 1.0;
        if (end_frame <= instance->current_frame) {
          CutUpdateScene_s *current = instance->scene;
          if (current->version >= 2 && (current->flags & 1) != 0) {
            if (instance->stream_index >= instance->saved_scene->last_stream) {
              if (instance->hold_last_frame) {
                instance->ended = 1;
                instance->current_frame = end_frame;
              } else {
                FUN_006d1200((CutEndInst_s *)instance);
                instance->accumulated_duration = 0.0f;
              }
            } else if (!instance->next_stream_ready) {
              ((HoldInst *)instance)->Hold();
            } else {
              overflow = instance->current_frame - (current->duration - 1.0);
              if (overflow > current->duration) {
                overflow = 0.0f;
              }
              ++instance->stream_index;
              instance->accumulated_duration += current->duration;
              if (CutSceneSwapStreamBuffers(instance, 0) == 0) {
                ((HoldInst *)instance)->Hold();
                --instance->stream_index;
              } else {
                if (g_unk0099f174 < 2) {
                  copyAnims(
                      (CUT_SCENE_LOAD *)instance->scene,
                      (CUT_SCENE_LOAD *)instance
                          ->stream_buffers[instance->active_stream_buffer & 1]);
                } else {
                  CutSceneSwapStreamAsset((SwInstance *)instance);
                }
                instance->next_stream_ready = 0;
                instNuGCutSceneStart((instnugcutscene_s *)instance);
                instance->current_frame += overflow;
                instance->advancing = 1;
              }
            }
          } else if (instance->ping_pong) {
            overflow = instance->current_frame - (scene->duration - 1.0);
            instance->current_frame = (scene->duration - 1.0) - overflow;
            if (instance->rate > 0.0f) {
              instance->rate = -instance->rate;
            }
          } else if (instance->hold_last_frame) {
            instance->ended = 1;
            instance->current_frame = end_frame;
          } else {
            if (instance->end_callback != NULL) {
              void (*callback)(CutUpdateInst_s *) = instance->end_callback;
              instance->end_callback = NULL;
              callback(instance);
            }
            if (instance->repeat_count > 0) {
              instance->repeat_count--;
              overflow = instance->current_frame - (scene->duration - 1.0);
              if (overflow > scene->duration) {
                overflow = 0.0f;
              }
              instNuGCutSceneStart((instnugcutscene_s *)instance);
              instance->advancing = 1;
              instance->current_frame += overflow;
            } else if (instance->chained_instance != NULL) {
              overflow = instance->current_frame - (scene->duration - 1.0);
              if (overflow > scene->duration) {
                overflow = 0.0f;
              }
              FUN_006d1200((CutEndInst_s *)instance);
              instNuGCutSceneStart(
                  (instnugcutscene_s *)instance->chained_instance);
              instance->chained_instance->current_frame += overflow;
              instNuGCutSceneClipTest(
                  (SwClipInstance *)instance->chained_instance);
              FUN_006d14e0(instance->chained_instance, 0, skip, elapsed);
              instance->chained_instance = NULL;
              return;
            } else if (instance->loop) {
              overflow = instance->current_frame - (scene->duration - 1.0);
              if (overflow > scene->duration) {
                overflow = 0.0f;
              }
              instNuGCutSceneStart((instnugcutscene_s *)instance);
              instance->advancing = 1;
              instance->current_frame += overflow;
            } else {
              FUN_006d1200((CutEndInst_s *)instance);
            }
          }
        }
      }
    }
  } else if (paused == 0) {
    instance->advancing = 1;
  }
  if (!instance->playing) {
    return;
  }
  instance->render_frame = instance->current_frame;
  if (instance->reverse) {
    if (g_unk0099f178 != 0 && instance->camera_instance != NULL) {
      FUN_006cf820((instnugcutscene_s *)instance,
                   scene->duration - instance->current_frame);
    }
    if (g_unk0099f180 != 0 && instance->character_instance != NULL) {
      GCutsceneFireItemCallback2((GCutscene *)instance,
                                 scene->duration - instance->render_frame,
                                 (void *)paused);
    }
    if (instance->trigger_instance != NULL) {
      CutSceneTriggerSysUpdate(instance,
                               scene->duration - instance->render_frame);
    }
    if (g_unk0099f17c != 0 && instance->rigid_instance != NULL) {
      FUN_006d0ce0(instance, scene->duration - instance->render_frame, paused);
    }
  } else {
    if (g_unk0099f178 != 0 && instance->camera_instance != NULL) {
      FUN_006cf820((instnugcutscene_s *)instance, instance->current_frame);
    }
    if (g_unk0099f180 != 0 && instance->character_instance != NULL) {
      GCutsceneFireItemCallback2((GCutscene *)instance, instance->render_frame,
                                 (void *)paused);
    }
    if (instance->trigger_instance != NULL) {
      CutSceneTriggerSysUpdate(instance, instance->render_frame);
    }
    if (g_unk0099f17c != 0 && instance->rigid_instance != NULL) {
      FUN_006d0ce0(instance, instance->render_frame, paused);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006d1dc0
void CutSceneLocatorSysUpdate(INSTNUGCUTSCENE_V *instance, f32 frame,
                              i32 paused) {
  CutLocSys_s *system = instance->scene->locator_system;
  CutLocStates_s *states = instance->locator_instance;
  u32 i;
  for (i = 0; i < system->count; ++i) {
    char *locator = system->locators + i * 0x64;
    if ((*(u8 *)(locator + 0x58) & 3) == 0) {
      if ((instance->flags_88 & 0x80) != 0) {
        FUN_006d0ba0(instance, system, states->locators + i * 8, locator, frame,
                     instance->matrix, paused);
      } else {
        FUN_006d0ba0(instance, system, states->locators + i * 8, locator, frame,
                     NULL, paused);
      }
    }
  }
}

i32 AnyNodeFlagged(void);

// FUNCTION: LEGOBATMAN 0x006d1e40
void FUN_006d1e40(i32 a, i32 b, f32 f) {
  CutUpdateInst_s *n = g_cutNodeList_ad7534;
  g_cutCounter_ad754c = g_cutCounter_ad754c + 1;
  if (g_cutCounter_ad754c > 0xff) {
    g_cutCounter_ad754c = 1;
  }
  g_cut_ad7570 = 0;
  g_cut_ad7574 = 0;
  g_cut_ad757c = 0;
  g_cut_ad756c = 0;
  if (a != 0) {
    b = 0;
  }
  for (; n != 0; n = n->next) {
    if (((n->flags_88 << 5) >> 24) != g_cutCounter_ad754c) {
      FUN_006d14e0(n, a, b, f);
    }
  }
  g_cutAnyFlagged_ad7540 = AnyNodeFlagged();
}

struct CutDtorNode_s {
  CutDtorNode_s *next; // 0x0
  CutDtorNode_s *prev; // 0x4
};
struct CutDtorSub_s {
  char pad0[0x10];
  i32 *p10;
  u16 *p14;
  u16 *p18;
  u8 *p1c;
  char pad20[4];
  i32 *p24;
};
struct CutDtorInst_s {
  CutDtorNode_s link;
  char pad8[0x58 - 8];
  CutDtorSub_s *sub58;
  CutDtorSub_s *sub5c;
  char pad60[0x88 - 0x60];
  u32 flags88;
  u32 flags8c;
  char pad90[0x9c - 0x90];
  i32 *p9c;
  i32 **pa0;
  i32 **pa4;
  i32 **pa8;
  i32 *pac;
};
struct CutDtorNodeB_s;
struct CutDtorOwner_s {
  void Release(CutDtorNodeB_s *node, i32 size, char keep);
};
extern CutDtorOwner_s *g_unk00ad7584;
struct CutDestroyChar_s {
  char pad0[0x5c];
  u32 flags;
};
struct CutDestroySys_s {
  char *characters;
  u16 count;
};
struct CutDestroyScene_s {
  char pad0[0x18];
  CutDestroySys_s *character_system;
};
struct CutDestroyInst_s {
  char pad0[0x58];
  CutDestroyScene_s *scene;
  char pad5c[0xa4 - 0x5c];
  char **character_instance;
};
extern void (*NuCutSceneCharacterDestroyData)(void *character, void *state);

// FUNCTION: LEGOBATMAN 0x006cbc60
static void CutSceneDestroyCharactersPC(CutDestroyInst_s *instance) {
  CutDestroySys_s *system = instance->scene->character_system;
  char **characters = instance->character_instance;
  i32 i;
  if (system != 0 && system->count != 0) {
    for (i = 0; i < system->count; ++i) {
      char *state = *characters + i * 0x18;
      CutDestroyChar_s *character =
          (CutDestroyChar_s *)(system->characters + i * 0x64);
      if ((character->flags & 2) != 0 && NuCutSceneCharacterDestroyData != 0) {
        NuCutSceneCharacterDestroyData(character, state);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006d1ee0
void FUN_006d1ee0(CutDtorInst_s *inst) {
  inst->sub58 = inst->sub5c;
  if (inst->flags88 & 2) {
    FUN_006d1200((CutEndInst_s *)inst);
  }
  if (inst->pa4 != 0) {
    CutSceneDestroyCharactersPC((CutDestroyInst_s *)inst);
  }
  if (inst->link.next != 0) {
    inst->link.next->prev = inst->link.prev;
  }
  if (inst->link.prev != 0) {
    inst->link.prev->next = inst->link.next;
  } else {
    g_unk00ad7534 = (INSTNUGCUTSCENE *)inst->link.next;
  }
  if (inst->flags8c & 0x4000) {
    if (inst->p9c != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->p9c[1],
                             *inst->sub58->p10 * 4, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->p9c, 0x10, 0);
    }
    if (inst->pa0 != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)*inst->pa0,
                             inst->sub58->p14[2] << 4, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pa0, 4, 0);
    }
    if (inst->pa4 != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)*inst->pa4,
                             inst->sub58->p18[2] * 24, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pa4, 4, 0);
    }
    if (inst->pa8 != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)*inst->pa8,
                             (u32)inst->sub58->p1c[8] * 8, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pa8, 4, 0);
    }
    if (inst->pac != 0) {
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pac[1],
                             *inst->sub58->p24 * 4, 0);
      g_unk00ad7584->Release((CutDtorNodeB_s *)inst->pac, 8, 0);
    }
    g_unk00ad7584->Release((CutDtorNodeB_s *)inst, 0xf8, 0);
  }
}

struct CutRenderScene_s {
  char pad0[8];
  f32 f8;
};
struct CutRenderInst_s {
  char pad0[0x58];
  CutRenderScene_s *scene;
  char pad5c[0x88 - 0x5c];
  u32 flags_88;
  u32 flags_8c;
  f32 f90;
  f32 f94;
  char pad98[8];
  i32 ia0;
  i32 ia4;
  i32 ia8;
};
extern i32 g_unk0099f17c;
extern i32 g_unk0099f180;
extern i32 g_unk0099f184;
void FUN_006d0eb0(void *inst, f32 frame, i32 paused);
void GCutsceneFireItemCallback(void *inst, f32 frame, i32 paused);

// Static so NuGCutSceneSysRender (its only caller) gets the register convention
// (inst in esi, paused in edi).
// FUNCTION: LEGOBATMAN 0x006d20a0
static void FUN_006d20a0(CutRenderInst_s *inst, i32 paused) {
  u32 f = inst->flags_88;
  if ((f & 0x800) == 0 && (f & 2) != 0 && (f & 0x400) != 0 &&
      (inst->flags_8c & 0x2000) == 0) {
    if ((f & 0x40000) != 0) {
      if (g_unk0099f17c != 0 && inst->ia0 != 0) {
        FUN_006d0eb0(inst, inst->scene->f8 - inst->f94, paused);
      }
      if (g_unk0099f180 != 0 && inst->ia4 != 0) {
        GCutsceneFireItemCallback(inst, inst->scene->f8 - inst->f94, paused);
      }
      if ((inst->flags_8c & 0x40) != 0 && inst->f90 == inst->scene->f8 - 1.0)
        return;
      if ((inst->flags_88 & 0x40000000) == 0 && g_unk0099f184 != 0 &&
          inst->ia8 != 0) {
        CutSceneLocatorSysUpdate((INSTNUGCUTSCENE_V *)inst,
                                 inst->scene->f8 - inst->f94, paused);
      }
    } else {
      if (g_unk0099f17c != 0 && inst->ia0 != 0) {
        FUN_006d0eb0(inst, inst->f94, paused);
      }
      if (g_unk0099f180 != 0 && inst->ia4 != 0) {
        GCutsceneFireItemCallback(inst, inst->f94, paused);
      }
      if ((inst->flags_8c & 0x40) != 0 && inst->f90 == inst->scene->f8 - 1.0)
        return;
      if ((inst->flags_88 & 0x40000000) == 0 && g_unk0099f184 != 0 &&
          inst->ia8 != 0) {
        CutSceneLocatorSysUpdate((INSTNUGCUTSCENE_V *)inst, inst->f94, paused);
      }
    }
  }
}

struct CutCleanupScene_s {
  u32 magic;        // 0x00
  i32 string_delta; // 0x04
  u8 pad8[0x18 - 8];
  i32 i18; // 0x18
  u8 pad1c[0x28 - 0x1c];
  i32 relocation_delta; // 0x28
  u8 pad2c[0x58 - 0x2c];
  u32 loaded_size; // 0x58
};
struct CUT_CLEANUP_ENTRY {
  i32 handle;               // 0x0
  CutCleanupScene_s *scene; // 0x4
  f32 accumulated_duration; // 0x8
  u8 flags;                 // 0xc
  u8 padd[3];
};
struct CutCleanupInst_s {
  u8 pad0[0xe0];
  f32 accumulated_duration; // 0xe0
};

// GLOBAL: LEGOBATMAN 0x00ad74d0
extern INSTNUGCUTSCENE *g_unk00ad74d0;
// GLOBAL: LEGOBATMAN 0x00ad74f8
extern CutCleanupInst_s *(*g_Defrag_ad74f8)(i32 handle,
                                            CutCleanupScene_s *scene,
                                            u32 *cursor);
extern CUT_CLEANUP_ENTRY *g_Defrag_ad7500;
extern void *g_Defrag_ad7528;
extern void *g_Defrag_ad752c;
extern INSTNUGCUTSCENE *(*g_Defrag_ad7530)(void *);
// GLOBAL: LEGOBATMAN 0x00ad753c
extern void (*g_Defrag_ad753c)(i32 handle);
extern void (*g_cutsceneCallback_ad75a0)(void *);
extern i32 g_Defrag_ad75d8;

struct CutSceneFixView {
  i32 version;
  i32 string_delta;
  char pad8[4];
  char *strings;
  void *camera_system;
  void *rigid_system;
  void *character_system;
  void *locator_system;
  char *bounds;
  void *trigger_system;
};
void CutCameraFixPtrs(CutSceneFixView *scene, i32 string_delta,
                      i32 relocation_delta, i32 mode);
void CutLocatorFixPtrs(CutSceneFixView *scene, i32 string_delta,
                       i32 relocation_delta, i32 mode);
void CutRigidFixPtrs(CutSceneFixView *scene, i32 string_delta,
                     i32 relocation_delta, i32 mode);
void CutCharacterFixPtrs(CutSceneFixView *scene, i32 string_delta,
                         i32 relocation_delta, i32 mode);
void CutTriggerFixPtrs(CutSceneFixView *scene, i32 string_delta);

// Stand-in for 0x006ce900 (lives in gcutscn.cpp): gives FUN_006d2270 its
// register convention (scene in esi, relocation delta in eax).
static void NuGCutSceneFixPtrs(CutSceneFixView *scene, i32 mode,
                               i32 relocation_delta) {
  scene->strings =
      scene->strings ? (char *)((u32)scene->strings + scene->string_delta) : 0;
  if (scene->camera_system != 0) {
    CutCameraFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->locator_system != 0) {
    CutLocatorFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->rigid_system != 0) {
    CutRigidFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->character_system != 0) {
    CutCharacterFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->trigger_system != 0) {
    CutTriggerFixPtrs(scene, scene->string_delta);
  }
  scene->bounds =
      scene->bounds ? (char *)((u32)scene->bounds + scene->string_delta) : 0;
}

// The other callers of 0x006ce900 are in gcutscn.cpp; this one keeps the
// stand-in out of line.
void Unk_HookUser_006ce900(CutSceneFixView *scene, i32 relocation_delta,
                           i32 mode) {
  NuGCutSceneFixPtrs(scene, mode, relocation_delta);
}

static __forceinline CutCleanupScene_s *
CutSceneRelocate(CutCleanupScene_s *source, u32 *cursor) {
  *cursor = (*cursor + 3) & ~3;
  CutCleanupScene_s *relocated = (CutCleanupScene_s *)*cursor;
  i32 delta = (i32)relocated - (i32)source;
  if (delta != 0) {
    source->string_delta = delta;
    source->relocation_delta = delta;
    NuMemCpy(relocated, source, source->loaded_size);
    NuGCutSceneFixPtrs((CutSceneFixView *)relocated, 1, delta);
  }
  *cursor += relocated->loaded_size;
  return relocated;
}

// STUB: LEGOBATMAN 0x006d2270
u32 FUN_006d2270(void) {
  u32 cursor;
  CUT_CLEANUP_ENTRY *entry;
  CUT_CLEANUP_ENTRY *other;
  CUT_CLEANUP_ENTRY *end = g_Defrag_ad7500 + g_Defrag_ad75d8;
  CUT_CLEANUP_ENTRY *first = NULL;

  for (entry = g_Defrag_ad7500; entry < end; ++entry) {
    if ((entry->flags & 1) != 0) {
      continue;
    }
    for (other = entry; other < end; ++other) {
      if ((other->flags & 1) != 0 && entry->scene == other->scene) {
        break;
      }
    }
    if (other < end) {
      for (other = entry; other < end; ++other) {
        if ((other->flags & 1) != 0 && entry->scene == other->scene) {
          other->flags |= 1;
        }
      }
      continue;
    }
    CutCleanupScene_s *scene = entry->scene;
    if (scene->magic != 0x44454144) {
      if (scene->i18 != 0 && g_cutsceneCallback_ad75a0 != NULL) {
        g_cutsceneCallback_ad75a0(scene);
      }
      entry->scene->magic = 0x44454144;
    }
  }

  for (entry = g_Defrag_ad7500; entry < end; ++entry) {
    FUN_006d1ee0((CutDtorInst_s *)g_Defrag_ad7530((void *)entry->handle));
  }

  cursor = (u32)g_Defrag_ad7528;
  for (;;) {
    u32 lowest = 0xffffffff;
    for (entry = g_Defrag_ad7500; entry < end; ++entry) {
      if ((entry->flags & 1) != 0 && (u32)entry->scene < lowest) {
        lowest = (u32)entry->scene;
        first = entry;
      }
    }
    if (lowest == 0xffffffff) {
      break;
    }
    CutCleanupScene_s *source = (CutCleanupScene_s *)lowest;
    CutCleanupScene_s *relocated = CutSceneRelocate(source, &cursor);
    for (entry = first; entry < end; ++entry) {
      if ((entry->flags & 1) != 0 && entry->scene == source) {
        entry->scene = relocated;
        entry->flags ^= 1;
      }
    }
  }
  if (g_Defrag_ad752c != NULL) {
    cursor = (u32)g_Defrag_ad752c;
  }
  for (entry = g_Defrag_ad7500; entry < end; ++entry) {
    if (entry->flags != 0) {
      g_Defrag_ad74f8(entry->handle, entry->scene, &cursor)
          ->accumulated_duration = entry->accumulated_duration;
    } else {
      g_Defrag_ad753c(entry->handle);
    }
  }
  if (g_unk00ad74d0 != NULL) {
    g_unk00ad7534 = g_unk00ad74d0;
    g_unk00ad74d0 = NULL;
  }
  return cursor;
}

// FUNCTION: LEGOBATMAN 0x006d2480
void NuGCutSceneSysRender(i32 paused) {
  INSTNUGCUTSCENE *owner;
  for (owner = g_unk00ad7534; owner != NULL; owner = owner->next) {
    FUN_006d20a0((CutRenderInst_s *)owner, paused);
  }
}
