#include <string.h>
// gameapi/gizflow_unk.cpp: gizmo flow box script parsers (saga
// legoapi/gizmo/base/gizflow.cpp); file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00653460
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

struct GIZMOSYS_s;
i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);

struct GIZFLOW_s {
  GIZMOSYS_s *gizmo_sys;
};

struct FLOWBOX_s {
  u8 pad0[3];
  u8 type;       // 0x3
  u8 runtime_id; // 0x4
  u8 pad5[0xa - 0x5];
  union {
    u16 state_flags; // 0xa

    struct {
      u16 enabled : 1;           // 0x0a:0
      u16 finished : 1;          // 0x0a:1
      u16 start_invisible : 1;   // 0x0a:2
      u16 end_invisible : 1;     // 0x0a:3
      u16 end_deactivated : 1;   // 0x0a:4
      u16 latched : 1;           // 0x0a:5
      u16 reverse : 1;           // 0x0a:6
      u16 reverse_invisible : 1; // 0x0a:7
      u16 triggered : 1;         // 0x0a:8
      u16 monitor_inputs : 1;    // 0x0a:9
      u16 output_state : 1;      // 0x0a:10
      u16 unk0b : 1;             // 0x0a:11
      u16 output_only : 1;       // 0x0a:12
      u16 story_mode : 1;        // 0x0a:13
      u16 freeplay : 1;          // 0x0a:14
    };
  };
  union {
    void *data;                      // 0xc
    u8 *condition_data;              // 0xc
    struct FLOWBOXACTION_s *actions; // 0xc
  };
};

struct FLOWCONDITIONTYPE {
  i32 type;
  char *name;
  void (*load)(NUFPAR *parser);
};

// GLOBAL: LEGOBATMAN 0x00ad1a79
static i8 load_t_randomTime;
// GLOBAL: LEGOBATMAN 0x00ad1a7c
static i32 load_r_noutputs;
// GLOBAL: LEGOBATMAN 0x00ad1a80
static char load_gizmoname[32];
// GLOBAL: LEGOBATMAN 0x00ad1ab4
static i16 load_g_flags;
// GLOBAL: LEGOBATMAN 0x00ad1ab8
static i32 load_r_outputChance[8];
// GLOBAL: LEGOBATMAN 0x00ad1ad8
static char load_name[32];
// GLOBAL: LEGOBATMAN 0x00ad1af8
static i32 load_numgizmos;
// GLOBAL: LEGOBATMAN 0x00ad1afc
static i32 load_conditiontype;
// GLOBAL: LEGOBATMAN 0x00ad1b00
static f32 load_t_time;
// GLOBAL: LEGOBATMAN 0x00ad1bc8
static i32 load_gizmotype;
// GLOBAL: LEGOBATMAN 0x00ad1bd8
static GIZFLOW_s *load_gizflow;
// GLOBAL: LEGOBATMAN 0x00ad1be0
static FLOWBOX_s *load_flowbox;
// GLOBAL: LEGOBATMAN 0x00966e48
extern FLOWCONDITIONTYPE ConditionTypes[];

struct FLOWREMAP {
  i16 parents[16];       // 0x00
  i16 children[32];      // 0x20
  u8 parent_outputs[16]; // 0x60
};

// GLOBAL: LEGOBATMAN 0x00ad1ab0
static FLOWREMAP *remap;
// GLOBAL: LEGOBATMAN 0x00ad1b04
static i32 numRemaps;
// GLOBAL: LEGOBATMAN 0x00ad1be4
static i32 load_nparents;
// GLOBAL: LEGOBATMAN 0x00ad1be8
static i32 load_nchildren;

#define LOG_INFO_IF(...)

// TCS layout, from saga-pc legoapi/gizmo/base/gizmo.h
typedef void (*GIZACTIONFN)(struct GIZFLOW *, struct FLOWBOX *, char **, i32);

// TCS layout, from saga-pc legoapi/gizmo/base/gizmo.h
typedef struct GIZACTIONDEF { // size 0x8
  const char *name;           // 0x0
  GIZACTIONFN action_fn;      // 0x4
} GIZACTIONDEF;

// TCS layout, from saga-pc legoapi/core/input/timer.h
typedef struct TIMER_s {        // size 0x10
  f32 time_elapsed;             // 0x0
  f32 last_time_elapsed;        // 0x4
  f32 time_elapsed_mod_seconds; // 0x8
  u32 update_count;             // 0xc
} TIMER;

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
typedef struct FLOWBOXACTION {     // size 0x10
  struct FLOWBOXACTION *next;      // 0x0
  char **parameters;               // 0x4
  i32 parameter_count;             // 0x8
  struct GIZACTIONDEF *definition; // 0xc
} FLOWBOXACTION;

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
struct FLOWBOX {        // size 0x20
  u8 parent_count;      // 0x00
  u8 loop_parent_count; // 0x01
  u8 child_count;       // 0x02
  u8 type;              // 0x03

  union { // size 0x4
    i32 runtime_id;

    struct {                          // size 0x4
      u8 ai_trigger_group;            // 0x04
      u8 unknown_05_trigger_group[3]; // 0x05
    };
  }; // 0x04

  u8 last_process_frame; // 0x08
  u8 loop_checksum;      // 0x09

  union { // size 0x2
    u16 state_flags;

    struct {                     // size 0x2
      u16 enabled : 1;           // 0x0a:0
      u16 finished : 1;          // 0x0a:1
      u16 start_invisible : 1;   // 0x0a:2
      u16 end_invisible : 1;     // 0x0a:3
      u16 end_deactivated : 1;   // 0x0a:4
      u16 latched : 1;           // 0x0a:5
      u16 reverse : 1;           // 0x0a:6
      u16 reverse_invisible : 1; // 0x0a:7
      u16 triggered : 1;         // 0x0a:8
      u16 monitor_inputs : 1;    // 0x0a:9
      u16 output_state : 1;      // 0x0a:10
    };
  }; // 0x0a

  void *data;         // 0x0c
  FLOWBOX **parents;  // 0x10
  FLOWBOX **children; // 0x14
  u8 *output_indices; // 0x18
  char *name;         // 0x1c
};

// TCS layout, from saga-pc legoapi/gizmo/base/gizactions.h
typedef struct GIZFLOW {     // size 0x10
  void *gizmo_sys;           // 0x0
  i32 flowbox_count;         // 0x4
  struct FLOWBOX *flowboxes; // 0x8
  u8 frame;                  // 0xc
  u8 pointers_need_reset;    // 0xd
} GIZFLOW;

struct FLOWBOXGIZMO {
  void *gizmo;
  char *name;
};
struct FLOWBOXGIZMODATA {
  i32 gizmo_count;
  i32 capacity;
  FLOWBOXGIZMO **gizmos;
};
void GizmoActivate(void *gizmo_sys, void *gizmo, i32 active, i32 b);

extern TIMER GameTimer;
extern i32 FreePlay;

typedef struct FLOWBOX_CALLBACKS {
  void (*reset)(struct GIZFLOW *, FLOWBOX *);
  i32 (*process)(struct GIZFLOW *, FLOWBOX *, u8);
  i32 (*check_output)(struct GIZFLOW *, FLOWBOX *, u8);
} FLOWBOX_CALLBACKS;

// GLOBAL: LEGOBATMAN 0x00966e24
extern const FLOWBOX_CALLBACKS flowbox_callbacks[3];

struct GIZMO_s {
  u8 pad0[6];
  u8 type_id; // 0x6
};

typedef struct GIZMOTYPE_s {
  char name[0x20]; // 0x00
  char prefix[8];  // 0x20
  u8 pad28[0x44 - 0x28];
  char *(*get_gizmo_name_fn)(struct GIZMO_s *gizmo); // 0x44
  u8 pad48[0xa0 - 0x48];
} GIZMOTYPE;

typedef struct GIZMOTYPES_s {
  i32 count;        // 0x00
  i32 unk4;         // 0x04
  GIZMOTYPE *types; // 0x08
} GIZMOTYPES;

// GLOBAL: LEGOBATMAN 0x00ab07f4
extern GIZMOTYPES *gizmotypes;

void GizmoSetVisibility(void *gizmo_sys, void *gizmo, i32 visible, i32 b);

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653480
extern "C" void DynamicAddGizmoToFlow(GIZFLOW *system, GIZMO_s *gizmo) {
  FLOWBOX *box;
  i32 i;
  if (system == NULL || gizmo == NULL || gizmotypes == NULL ||
      gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].get_gizmo_name_fn == NULL) {
    return;
  }
  box = system->flowboxes;
  for (i = 0; i < system->flowbox_count; ++i, ++box) {
    FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)box->data;
    i32 j;
    if (data == NULL) {
      continue;
    }
    for (j = 0; j < data->gizmo_count; ++j) {
      if (data->gizmos[j]->gizmo != NULL) {
        continue;
      }
      if (NuStrICmp(data->gizmos[j]->name,
                    gizmotypes->types[gizmo->type_id].get_gizmo_name_fn(
                        gizmo)) != 0) {
        continue;
      }
      data->gizmos[j]->gizmo = gizmo;
      if (!box->enabled) {
        if (flowbox_callbacks[box->type].reset != NULL) {
          flowbox_callbacks[box->type].reset(system, box);
        }
        if ((box->state_flags & 1) == 0 && (box->state_flags & 4) != 0 &&
            box->type == 0) {
          GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
        }
      }
    }
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x006535c0
void ResetGizmoFlowBox(GIZFLOW *system, FLOWBOX *box) {
  FLOWBOXGIZMODATA *data;
  i32 i;

  data = (FLOWBOXGIZMODATA *)box->data;
  if ((box->state_flags & 0x1000) != 0) {
    return;
  }
  for (i = 0; i < data->gizmo_count; ++i) {
    GizmoActivate(system->gizmo_sys, data->gizmos[i]->gizmo, 0, 1);
  }
}

i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, struct GIZMO_s *gizmo, i32 a, i32 b);

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653610
i32 CheckOutputGizmoFlowBox(GIZFLOW *system, FLOWBOX *box, u8 output) {
  FLOWBOXGIZMODATA *data;
  i32 result = 1;
  i32 i;

  data = (FLOWBOXGIZMODATA *)box->data;
  if (((box->state_flags & 0x4000) == 0 && FreePlay == 0) ||
      ((box->state_flags & 0x2000) == 0 && FreePlay != 0)) {
    return 1;
  }
  for (i = 0; i < data->gizmo_count; ++i) {
    if (!GizmoGetOutput((GIZMOSYS_s *)system->gizmo_sys,
                        (GIZMO_s *)data->gizmos[i]->gizmo, output,
                        (box->state_flags >> 12) & 1)) {
      result = 0;
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x006536c0
i32 LoopCountLoopingInputsEx(FLOWBOX *root, FLOWBOX *box, i32 count,
                             u8 checksum) {
  if (box == root) {
    box->loop_checksum--;
    return count + 1;
  }
  for (i32 i = 0; i < box->child_count; i++) {
    FLOWBOX *child = box->children[i];
    if (child->loop_checksum != checksum) {
      child->loop_checksum = checksum;
      count = LoopCountLoopingInputsEx(root, box->children[i], count, checksum);
    }
  }
  return count;
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653720
static i32 LoopCountLoopingInputs(FLOWBOX *loop, u8 checksum) {
  i32 count = 0;
  i32 i;
  for (i = 0; i < loop->child_count; ++i) {
    count = LoopCountLoopingInputsEx(loop, loop->children[i], count, checksum);
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00653750
void ResetForLoopEx(GIZFLOW *flow, FLOWBOX *root, FLOWBOX *box, i32 checksum) {
  FLOWBOXGIZMODATA *data;
  i32 i;

  if (box == root || box->loop_checksum == checksum) {
    return;
  }
  box->loop_checksum = checksum;
  if (box->type == 0 && (box->state_flags & 0x1000) == 0 && box->data != NULL) {
    data = (FLOWBOXGIZMODATA *)box->data;
    for (i = 0; i < data->gizmo_count; ++i) {
      GizmoActivate(flow->gizmo_sys, data->gizmos[i]->gizmo, 0, 1);
    }
  }
  for (i = 0; i < box->child_count; ++i) {
    ResetForLoopEx(flow, root, box->children[i], checksum);
  }
}

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
typedef struct FLOWBOXCONDITION { // size 0x2
  u8 operation;                   // 0x0
  u8 threshold;                   // 0x1
} FLOWBOXCONDITION;

// FUNCTION: LEGOBATMAN 0x006537f0
i32 ProcessConditionFlowBox(GIZFLOW *flow, FLOWBOX *box, u8 frame) {
  FLOWBOXCONDITION *condition = (FLOWBOXCONDITION *)box->data;
  i32 i;
  FLOWBOX **parents;
  u8 *outputs;
  i32 satisfied = 1;

  if (condition != NULL) {
    i32 count = 0;
    i32 required = 0;
    switch (condition->operation) {
    case 0:
      if (box->parent_count != 0) {
        parents = box->parents;
        outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
          if (!flowbox_callbacks[(*parents)->type].check_output(flow, *parents,
                                                                *outputs)) {
            satisfied = 0;
            break;
          }
        }
      }
      break;
    case 1:
      required = 1;
      // fall through
    case 3:
    case 5:
      if (required == 0) {
        required = condition->threshold;
      }
      if (box->parent_count != 0) {
        parents = box->parents;
        outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
          if (flowbox_callbacks[(*parents)->type].check_output(flow, *parents,
                                                               *outputs)) {
            ++count;
          }
        }
        if (condition->operation == 5) {
          if (count != required) {
            satisfied = 0;
          }
        } else if (count < required) {
          satisfied = 0;
        }
      } else if (required != 0) {
        satisfied = 0;
      }
      break;
    case 2:
      if (box->parent_count != 0) {
        parents = box->parents;
        outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
          if (flowbox_callbacks[(*parents)->type].check_output(flow, *parents,
                                                               *outputs)) {
            satisfied = 0;
            break;
          }
        }
      }
      break;
    case 4:
      if (box->output_state) {
        required = box->parent_count - box->loop_parent_count;
      } else {
        required = box->parent_count;
      }
      if (required == 0 && !box->output_state) {
        required = box->parent_count;
      }
      if (box->parent_count != 0) {
        parents = box->parents;
        outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
          if (flowbox_callbacks[(*parents)->type].check_output(flow, *parents,
                                                               *outputs)) {
            ++count;
          }
        }
        if (count < required) {
          satisfied = 0;
        }
      }
      break;
    }
  } else if (box->parent_count != 0) {
    parents = box->parents;
    outputs = box->output_indices;
    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
      if (!flowbox_callbacks[(*parents)->type].check_output(flow, *parents,
                                                            *outputs)) {
        satisfied = 0;
        break;
      }
    }
  }
  if (satisfied != 0) {
    return 1;
  }
  return 0;
}

#define FLOWBOX_REVERSE 0x40
#define FLOWBOX_REVERSE_INVISIBLE 0x80
#define FLOWBOX_ENABLED 1
#define FLOWBOX_END_INVISIBLE 8
#define FLOWBOX_END_DEACTIVATED 0x10
void GizmoSetVisibility(void *gizmo_sys, void *gizmo, i32 visible, i32 b);
// FUNCTION: LEGOBATMAN 0x00653af0
extern "C" void CheckIfParentsFinished(GIZFLOW *system, FLOWBOX *box) {
  i32 i;
  for (i = 0; i < box->parent_count; ++i) {
    FLOWBOX *parent = box->parents[i];
    u32 flags = parent->state_flags;
    i32 child_index;
    i32 finished;
    if ((flags & 0x20) == 0) {
      continue;
    }
    finished = 1;
    for (child_index = 0; child_index < parent->child_count; ++child_index) {
      u32 child_flags;
      if (!finished) {
        break;
      }
      child_flags = parent->children[child_index]->state_flags;
      if ((child_flags & (FLOWBOX_REVERSE | FLOWBOX_REVERSE_INVISIBLE)) == 0) {
        if ((child_flags & FLOWBOX_ENABLED) != 0 &&
            parent->children[child_index] != box) {
          finished = 0;
        }
      } else if ((child_flags & 2) == 0 || (child_flags & 0x100) != 0) {
        finished = 0;
      }
    }
    if (!finished) {
      continue;
    }
    if ((flags & FLOWBOX_END_INVISIBLE) != 0) {
      FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)parent->data;
      i32 j;
      for (j = 0; j < data->gizmo_count; ++j) {
        GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
      }
    } else if ((flags & FLOWBOX_END_DEACTIVATED) != 0) {
      FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)parent->data;
      i32 j;
      for (j = 0; j < data->gizmo_count; ++j) {
        GizmoActivate(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
      }
    }
    flags = parent->state_flags;
    if ((flags & FLOWBOX_REVERSE) != 0) {
      parent->state_flags = flags & 0xfeff;
      CheckIfParentsFinished(system, parent);
    }
    parent->state_flags &= 0xffdf;
  }
}

void GizmoActivateReverse(void *gizmo_sys, void *gizmo, i32 reverse,
                          i32 visibility, i32 c);

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653c20
static void FlowBoxActivationFeedback(GIZFLOW *system, FLOWBOX *box) {
  FLOWBOXGIZMODATA *data;
  i32 i;
  if (box->parent_count != 0) {
    for (i = 0; i < box->parent_count; ++i) {
      FLOWBOX *parent = box->parents[i];
      if (!flowbox_callbacks[parent->type].check_output(
              system, parent, box->output_indices[i])) {
        goto parent_failed;
      }
    }
  }
  data = (FLOWBOXGIZMODATA *)box->data;
  for (i = 0; i < data->gizmo_count; ++i) {
    GizmoActivateReverse(system->gizmo_sys, data->gizmos[i]->gizmo, 0,
                         box->reverse_invisible, 1);
  }
  return;

parent_failed:
  data = (FLOWBOXGIZMODATA *)box->data;
  for (i = 0; i < data->gizmo_count; ++i) {
    GizmoActivateReverse(system->gizmo_sys, data->gizmos[i]->gizmo, 1,
                         box->reverse_invisible, 1);
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653ce0
void PerformActionFlowBox(GIZFLOW *system, FLOWBOX *box) {
  FLOWBOXACTION *action;
  if (box == NULL || box->type != 2) {
    return;
  }
  for (action = (FLOWBOXACTION *)box->data; action != NULL;
       action = action->next) {
    if (action->definition != NULL && action->definition->action_fn != NULL) {
      LOG_INFO_IF(GameTimer.update_count < 2,
                  "Giz action before: definition=%p function=%p",
                  action->definition, (void *)action->definition->action_fn);
      action->definition->action_fn(system, box, action->parameters,
                                    action->parameter_count);
      LOG_INFO_IF(GameTimer.update_count < 2,
                  "Giz action after: system=%p box=%p", system, box);
    }
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653d30
i32 CheckOutputActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 output) {
  return box->finished;
}

// Checksum of the current loop-input walk; 0 is skipped on wrap.
// GLOBAL: LEGOBATMAN 0x00967060
extern u8 g_unk00967060;

static __forceinline void MarkParentsReversed(FLOWBOX *box) {
  i32 i;
  box->state_flags |= 0x120;
  for (i = 0; i < box->parent_count; ++i) {
    if (box->parents[i]->type == 1) {
      box->parents[i]->state_flags |= 0x200;
    }
    if (box->parents[i]->type == 0 && box->parents[i]->reverse) {
      box->parents[i]->state_flags |= 0x100;
      box->parents[i]->state_flags |= 0x20;
    }
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653d40
void ProcessFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
  FLOWBOXGIZMODATA *data;
  i32 i;

  if (box->triggered) {
    FlowBoxActivationFeedback(system, box);
  }
  if (!box->enabled ||
      !flowbox_callbacks[box->type].process(system, box, frame)) {
    return;
  }
  u16 state_flags = box->state_flags;
  if ((state_flags & 0x400) != 0 && (state_flags & 0x800) != 0) {
    box->state_flags = state_flags & (u16)~0x400;
  }
  box->state_flags = (u16)((box->state_flags & (u16)~1) | 0x802);

  if (box->type == 0) {
    if (box->end_invisible || box->end_deactivated) {
      if (box->child_count == 0) {
        data = (FLOWBOXGIZMODATA *)box->data;
        if (box->end_invisible) {
          for (i = 0; i < data->gizmo_count; ++i) {
            GizmoSetVisibility(system->gizmo_sys, data->gizmos[i]->gizmo, 0, 1);
          }
        } else if (box->end_deactivated) {
          for (i = 0; i < data->gizmo_count; ++i) {
            GizmoActivate(system->gizmo_sys, data->gizmos[i]->gizmo, 0, 1);
          }
        }
        box->state_flags &= (u16)~0x20;
      } else {
        box->state_flags |= 0x20;
      }
    }
    if ((box->state_flags & 0xc0) != 0) {
      MarkParentsReversed(box);
    }
  }
  if (box->type != 0) {
    CheckIfParentsFinished(system, box);
  }
  if (box->type == 1) {
    FLOWBOXCONDITION *condition = (FLOWBOXCONDITION *)box->data;
    if (condition != NULL && condition->operation == 4) {
      for (i = 0; i < box->child_count; ++i) {
        if (++g_unk00967060 == 0) {
          g_unk00967060 = 2;
        }
        ResetForLoopEx(system, box, box->children[i], g_unk00967060);
      }
    }
  }
  for (i = 0; i < box->child_count; ++i) {
    box->children[i]->state_flags |= 1;
  }
  for (i = 0; i < box->child_count; ++i) {
    if (box->children[i]->last_process_frame != frame || box->type == 1) {
      box->children[i]->last_process_frame = frame;
      ProcessFlowBox(system, box->children[i], frame);
    }
  }
}

i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
void NuFParPopCom(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00966f10
extern u8 cfgtab_collapse[];

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00653f70
void GizFlowConfigCollapse(NUFPAR *parser) {
  load_nparents = 0;
  load_nchildren = 0;
  NuFParPushCom(parser, cfgtab_collapse);
  while (NuFParGetLine(parser)) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0) {
      break;
    }
    NuFParInterpretWord(parser);
  }
  NuFParPopCom(parser);
  remap[numRemaps].parents[load_nparents] = -1 - numRemaps;
  remap[numRemaps].children[load_nchildren] = -1 - numRemaps;
  ++numRemaps;
}

// FUNCTION: LEGOBATMAN 0x00654020
void xParent_Col(NUFPAR *parser) {
  if (load_nparents < 16) {
    remap[numRemaps].parents[load_nparents] = NuFParGetInt(parser);
    remap[numRemaps].parent_outputs[load_nparents++] = NuFParGetInt(parser);
  }
}

// FUNCTION: LEGOBATMAN 0x00654090
void xChild_Col(NUFPAR *parser) {
  if (load_nchildren < 32)
    remap[numRemaps].children[load_nchildren++] = NuFParGetInt(parser);
}

// GLOBAL: LEGOBATMAN 0x00ad1b88
static i32 load_parents[16];
// GLOBAL: LEGOBATMAN 0x00ad1aa0
static u8 load_parent_output_ix[16];
// GLOBAL: LEGOBATMAN 0x00ad1b08
static i32 load_children[32];

// FUNCTION: LEGOBATMAN 0x006540e0
static void remapParent(i32 id) {
  i32 slot = -1 - id;
  for (i32 i = 0; load_nparents < 16; ++i) {
    i16 parent = remap[slot].parents[i];
    if (parent == id)
      break;
    if (parent < 0) {
      remapParent(parent);
    } else {
      load_parents[load_nparents] = parent;
      load_parent_output_ix[load_nparents] = remap[slot].parent_outputs[i];
      ++load_nparents;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00654160
static void remapChildren(i32 id) {
  i32 slot = -1 - id;
  for (i32 i = 0; load_nchildren < 32; ++i) {
    i16 child = remap[slot].children[i];
    if (child == id)
      break;
    if (child < 0)
      remapChildren(child);
    else
      load_children[load_nchildren++] = child;
  }
}

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *end, i32 size);

// GLOBAL: LEGOBATMAN 0x00ad1bd0
static VARIPTR *load_buff;
// GLOBAL: LEGOBATMAN 0x00ad1bd4
static VARIPTR *load_endbuff;
// GLOBAL: LEGOBATMAN 0x00ad1bdc
static i32 load_nflowboxes = 0;
// GLOBAL: LEGOBATMAN 0x00966ec8
extern u8 cfgtab_flowbox[];

// FUNCTION: LEGOBATMAN 0x006541d0
void xFlowBoxCount(nufpar_s *parser) { ++load_nflowboxes; }

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x006541e0
void GizFlowConfigFlowBox(NUFPAR *parser) {
  i32 i;

  load_nparents = 0;
  load_nchildren = 0;
  load_numgizmos = 1;
  NuFParPushCom(parser, cfgtab_flowbox);
  while (NuFParGetLine(parser)) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0) {
      break;
    }
    NuFParInterpretWord(parser);
  }
  NuFParPopCom(parser);
  if (load_gizflow != NULL && load_flowbox != NULL) {
    if (load_nparents != 0) {
      ((FLOWBOX *)load_flowbox)->parent_count = load_nparents;
      ((FLOWBOX *)load_flowbox)->parents = (FLOWBOX **)GizmoBufferAlloc(
          load_buff, load_endbuff, load_nparents * sizeof(FLOWBOX *));
      ((FLOWBOX *)load_flowbox)->output_indices =
          (u8 *)GizmoBufferAlloc(load_buff, load_endbuff, load_nparents);
      for (i = 0; i < ((FLOWBOX *)load_flowbox)->parent_count; ++i) {
        ((FLOWBOX *)load_flowbox)->parents[i] =
            &((GIZFLOW *)load_gizflow)->flowboxes[load_parents[i]];
        ((FLOWBOX *)load_flowbox)->output_indices[i] = load_parent_output_ix[i];
      }
    }
    if (load_nchildren != 0) {
      ((FLOWBOX *)load_flowbox)->child_count = load_nchildren;
      ((FLOWBOX *)load_flowbox)->children = (FLOWBOX **)GizmoBufferAlloc(
          load_buff, load_endbuff, load_nchildren * sizeof(FLOWBOX *));
      for (i = 0; i < ((FLOWBOX *)load_flowbox)->child_count; ++i) {
        ((FLOWBOX *)load_flowbox)->children[i] =
            &((GIZFLOW *)load_gizflow)->flowboxes[load_children[i]];
      }
    }
    ((FLOWBOX *)load_flowbox)->name = (char *)GizmoBufferAlloc(
        load_buff, load_endbuff, strlen(load_name) + 1);
    NuStrCpy(((FLOWBOX *)load_flowbox)->name, load_name);
  }
  --load_nflowboxes;
  load_flowbox = (FLOWBOX_s *)((FLOWBOX *)load_flowbox + 1);
}

// FUNCTION: LEGOBATMAN 0x006543d0
void xParent(NUFPAR *parser) {
  if (load_nparents < 16) {
    i32 parent = NuFParGetInt(parser);
    if (parent < 0) {
      NuFParGetInt(parser);
      remapParent(parent);
    } else {
      load_parents[load_nparents] = parent;
      load_parent_output_ix[load_nparents] = NuFParGetInt(parser);
      ++load_nparents;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00654430
void xChild(NUFPAR *parser) {
  if (load_nchildren < 32) {
    i32 child = NuFParGetInt(parser);
    if (child < 0)
      remapChildren(child);
    else
      load_children[load_nchildren++] = child;
  }
}

typedef struct GIZMO_s GIZMO;
GIZMO *createGizTimer(void *unused, f32 time, i32 random_time, char *name);
GIZMO *createGizRandom(void *unused, i32 output_count, i32 *output_weights,
                       char *name);
GIZMO_s *createGizSpecial(void *unused, char *name);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
void Unk_00653450(void);
int NuStrNCat(char *dst, const char *src, int n);

// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 gizspecial_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00968284
extern i32 gizrandom_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00968338
extern i32 giztimer_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00966f28
extern u8 cfgtab_Gizmo[];

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00654470
void xGizmo(NUFPAR *parser) {
  FLOWBOXGIZMODATA *data;
  i32 name_size;

  if (load_flowbox == NULL) {
    return;
  }
  data = (FLOWBOXGIZMODATA *)load_flowbox->data;
  load_flowbox->type = 0;
  load_gizmotype = -1;
  load_g_flags = 0;
  load_t_randomTime = 0;
  if (data == NULL) {
    load_flowbox->data =
        GizmoBufferAlloc(load_buff, load_endbuff, sizeof(FLOWBOXGIZMODATA));
    data = (FLOWBOXGIZMODATA *)load_flowbox->data;
    data->capacity = load_numgizmos;
    data->gizmos = (FLOWBOXGIZMO **)GizmoBufferAlloc(
        load_buff, load_endbuff, load_numgizmos * sizeof(FLOWBOXGIZMO *));
    data->gizmo_count = 0;
  }
  NuStrCpy(load_gizmoname, "");
  NuFParPushCom(parser, cfgtab_Gizmo);
  while (NuFParGetLine(parser)) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0) {
      break;
    }
    NuFParInterpretWord(parser);
  }
  NuFParPopCom(parser);
  if (load_gizmotype < 0 || NuStrLen(load_gizmoname) == 0) {
    return;
  }
  name_size = NuStrLen(load_gizmoname);
  name_size += NuStrLen(gizmotypes->types[load_gizmotype].prefix);
  data->gizmos[data->gizmo_count] = (FLOWBOXGIZMO *)GizmoBufferAlloc(
      load_buff, load_endbuff, sizeof(FLOWBOXGIZMO));
  data->gizmos[data->gizmo_count]->name =
      (char *)GizmoBufferAlloc(load_buff, load_endbuff, name_size + 1);
  NuStrCpy(data->gizmos[data->gizmo_count]->name, load_gizmoname);
  if (load_gizmotype == giztimer_gizmotype_id) {
    data->gizmos[data->gizmo_count]->gizmo =
        createGizTimer(NULL, load_t_time, load_t_randomTime, load_gizmoname);
  } else if (load_gizmotype == gizrandom_gizmotype_id) {
    data->gizmos[data->gizmo_count]->gizmo = createGizRandom(
        NULL, load_r_noutputs, load_r_outputChance, load_gizmoname);
  } else if (load_gizmotype == gizspecial_gizmotype_id) {
    data->gizmos[data->gizmo_count]->gizmo =
        createGizSpecial(NULL, load_gizmoname);
    if (data->gizmos[data->gizmo_count]->gizmo != NULL) {
      NuStrCpy(data->gizmos[data->gizmo_count]->name,
               gizmotypes->types[load_gizmotype].prefix);
      NuStrNCat(data->gizmos[data->gizmo_count]->name, load_gizmoname,
                32 - NuStrLen(gizmotypes->types[load_gizmotype].prefix));
    }
  } else {
    data->gizmos[data->gizmo_count]->gizmo = GizmoFindByName(
        load_gizflow->gizmo_sys, load_gizmotype, load_gizmoname);
    if (data->gizmos[data->gizmo_count]->gizmo == NULL) {
      // empty in the exe: a stripped "missing gizmo" report
      ((void (*)(char *, i32))Unk_00653450)(load_gizmoname, load_gizmotype);
    }
  }
  ++data->gizmo_count;
  load_flowbox->start_invisible = (load_g_flags & 1) != 0;
  load_flowbox->end_invisible = (load_g_flags & 2) != 0;
  load_flowbox->end_deactivated = (load_g_flags & 8) != 0;
  load_flowbox->reverse = (load_g_flags & 4) != 0;
  load_flowbox->reverse_invisible = (load_g_flags & 0x80) != 0;
  load_flowbox->output_only = (load_g_flags & 0x10) != 0;
  load_flowbox->story_mode = (load_g_flags & 0x40) == 0;
  load_flowbox->freeplay = (load_g_flags & 0x20) == 0;
}

// FUNCTION: LEGOBATMAN 0x006547d0
void xGizmoType(NUFPAR *parser) {
  NuFParGetWord(parser);
  if (parser->word_buf != 0)
    load_gizmotype =
        GizmoGetTypeIDByName(load_gizflow->gizmo_sys, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00654800
void xGizmoName(NUFPAR *parser) {
  NuFParGetWord(parser);
  if (parser->word_buf != 0)
    NuStrNCpy(load_gizmoname, parser->word_buf, 32);
}

// FUNCTION: LEGOBATMAN 0x00654830
void xStartInvis(NUFPAR *parser) { load_g_flags |= 1; }

// FUNCTION: LEGOBATMAN 0x00654840
void xEndDeact(NUFPAR *parser) { load_g_flags |= 8; }

// FUNCTION: LEGOBATMAN 0x00654850
void xEndInvis(NUFPAR *parser) { load_g_flags |= 2; }

// FUNCTION: LEGOBATMAN 0x00654860
void xReverse(NUFPAR *parser) { load_g_flags |= 4; }

// FUNCTION: LEGOBATMAN 0x00654870
void xReverseInvis(NUFPAR *parser) { load_g_flags |= 0x80; }

// FUNCTION: LEGOBATMAN 0x00654880
void xNotFreeplay(NUFPAR *parser) { load_g_flags |= 0x40; }

// FUNCTION: LEGOBATMAN 0x00654890
void xNotStoryMode(NUFPAR *parser) { load_g_flags |= 0x20; }

// FUNCTION: LEGOBATMAN 0x006548a0
void xOutputOnly(NUFPAR *parser) { load_g_flags = 0x10; }

// FUNCTION: LEGOBATMAN 0x006548b0
void xGizTimer(NUFPAR *parser) { load_t_time = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x006548d0
void xGizRandomTime(NUFPAR *parser) { load_t_randomTime = 1; }

// FUNCTION: LEGOBATMAN 0x006548e0
void xRand_NumOutputs(NUFPAR *parser) {
  load_r_noutputs = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00654900
void xRand_OutputChance(NUFPAR *parser) {
  i32 index = NuFParGetInt(parser);
  load_r_outputChance[index] = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00654930
void xName(NUFPAR *parser) {
  NuFParGetWord(parser);
  if (parser->word_buf != 0)
    NuStrNCpy(load_name, parser->word_buf, 32);
}

// FUNCTION: LEGOBATMAN 0x00654960
void xNumGizmos(NUFPAR *parser) { load_numgizmos = NuFParGetInt(parser); }

// FUNCTION: LEGOBATMAN 0x00654980
void xAIAssistID(NUFPAR *parser) {
  load_flowbox->runtime_id = NuFParGetInt(parser);
}

// GLOBAL: LEGOBATMAN 0x00ad1a78
static i8 load_conditionParam;
// GLOBAL: LEGOBATMAN 0x00966fa0
extern u8 cfgtab_Condition[];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x006549c0
extern "C" void GizFlow_LoadCondition(void) {
  FLOWBOXCONDITION *condition =
      (FLOWBOXCONDITION *)GizmoBufferAlloc(load_buff, load_endbuff, 4);
  if (condition != NULL) {
    condition->operation = load_conditiontype;
    condition->threshold = load_conditionParam;
  }
}

// FUNCTION: LEGOBATMAN 0x006549f0
void xCondition(NUFPAR *parser) {
  if (load_flowbox == 0)
    return;
  load_flowbox->type = 1;
  load_conditiontype = -1;
  load_conditionParam = -1;
  NuStrCpy(load_gizmoname, "");
  NuFParPushCom(parser, cfgtab_Condition);
  while (NuFParGetLine(parser)) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0)
      break;
    NuFParInterpretWord(parser);
  }
  NuFParPopCom(parser);
  if (load_conditiontype >= 0) {
    u8 *condition = (u8 *)GizmoBufferAlloc(load_buff, load_endbuff, 4);
    if (condition != 0) {
      condition[0] = load_conditiontype;
      condition[1] = load_conditionParam;
    }
    load_flowbox->condition_data = condition;
  }
}

// FUNCTION: LEGOBATMAN 0x00654ac0
void xConditionType(NUFPAR *parser) {
  i32 index = 0;
  NuFParGetWord(parser);
  for (FLOWCONDITIONTYPE *type = ConditionTypes; type->type != -1;
       type++, index++) {
    if (load_conditiontype != -1)
      break;
    if (NuStrICmp(type->name, parser->word_buf) == 0) {
      void (*load)(NUFPAR *) = type->load;
      load_conditiontype = index;
      if (load != 0)
        load(parser);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00654b30
void xMonitorInputs(NUFPAR *parser) { load_flowbox->state_flags |= 0x200; }

struct FLOWBOXACTION_s;

struct GIZACTIONDEFN_s {
  char *name; // 0x0
  u8 pad4[4];
  void (*load)(GIZFLOW_s *gizflow, FLOWBOX_s *flowbox, char **parameters,
               i32 parameter_count); // 0x8
};

struct FLOWBOXACTION_s {
  FLOWBOXACTION_s *next;       // 0x0
  char **parameters;           // 0x4
  i32 parameter_count;         // 0x8
  GIZACTIONDEFN_s *definition; // 0xc
};

// GLOBAL: LEGOBATMAN 0x00ad1bcc
static GIZACTIONDEFN_s *gizactiondefs;

// FUNCTION: LEGOBATMAN 0x00654b40
static GIZACTIONDEFN_s *GizFlowFindActionDef(char *name) {
  GIZACTIONDEFN_s *definition = gizactiondefs;
  if (definition == NULL) {
    return NULL;
  }
  char *action_name;
  while ((action_name = definition->name) != NULL) {
    if (NuStrICmp(name, action_name) == 0) {
      return definition;
    }
    ++definition;
  }
  return NULL;
}

// A copy of text in the level buffer, NULL for an empty string.
// FUNCTION: LEGOBATMAN 0x00654b80
static char *GizFlowCopyString(char *text, VARIPTR *buffer, VARIPTR *end) {
  char *copy = NULL;
  if (text != NULL) {
    i32 length = NuStrLen(text);
    if (length != 0) {
      copy = (char *)GizmoBufferAlloc(buffer, end, length + 1);
      NuStrCpy(copy, text);
    }
  }
  return copy;
}

// keyword "Action" in table 0x00966ec8
// STUB: LEGOBATMAN 0x00654bc0
void xAction(NUFPAR *parser) {
  i32 i;
  FLOWBOXACTION_s *previous = NULL;
  char parameters[16][64];
  GIZACTIONDEFN_s *definition;
  FLOWBOXACTION_s *action;
  i32 count;

  if (load_flowbox == NULL) {
    return;
  }
  load_flowbox->type = 2;

  while (NuFParGetLine(parser)) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0) {
      break;
    }
    definition = GizFlowFindActionDef(parser->word_buf);
    if (definition == NULL) {
      continue;
    }
    action = (FLOWBOXACTION_s *)GizmoBufferAlloc(load_buff, load_endbuff,
                                                 sizeof(FLOWBOXACTION_s));
    if (action == NULL) {
      continue;
    }
    memset(action, 0, sizeof(*action));
    if (previous != NULL) {
      previous->next = action;
    } else {
      load_flowbox->actions = action;
    }
    action->definition = definition;
    previous = action;
    count = 0;
    while (NuFParGetWord(parser)) {
      if (NuStrCmp(parser->word_buf, "\\") == 0) {
        NuFParGetLine(parser);
      } else {
        NuStrCpy(parameters[count++], parser->word_buf);
      }
    }
    if (count != 0) {
      action->parameters = (char **)GizmoBufferAlloc(load_buff, load_endbuff,
                                                     count * sizeof(char *));
      if (action->parameters != NULL) {
        action->parameter_count = count;
        for (i = 0; i < count; ++i) {
          action->parameters[i] =
              GizFlowCopyString(parameters[i], load_buff, load_endbuff);
        }
      }
      if (definition->load != NULL) {
        definition->load(load_gizflow, load_flowbox, action->parameters,
                         action->parameter_count);
      }
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gizflow_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

void ProcessFlowBox(struct GIZFLOW *system, FLOWBOX *box, u8 frame);

struct GIZVIEW {
  u8 pad0[6];
  u8 type_id;
};
void *GizmoFindByName(void *gizmo_sys, i32 type_id, char *name);
void GizmoSetVisibility(struct GIZMOSYS_s *gizmo_sys, struct GIZMO *gizmo,
                        i32 visible, i32 b);

// FUNCTION: LEGOBATMAN 0x00654e20
void SetGizActionDefs(GIZACTIONDEFN_s *defs) { gizactiondefs = defs; }

typedef void nufpcomfn(NUFPAR *parser);
nufpcomfn *NuFParSetInterpreterErrorHandler(nufpcomfn *fn);
i32 NuFileOpen(char *path, i32 mode);
void NuFileClose(i32 file);
NUFPAR *NuFParOpen(i32 file_handle);
void NuFParClose(NUFPAR *parser);
void Unk_00653440(char *path);

// GLOBAL: LEGOBATMAN 0x00966e9c
extern u8 cfgtab_gitcount[];
// GLOBAL: LEGOBATMAN 0x00966eac
extern u8 cfgtab_git[];

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00654e30
GIZFLOW *LoadGizFlow(void *world, void *gizmo_sys, char *path, VARIPTR *buffer,
                     VARIPTR *end) {
  FLOWREMAP remaps[96];
  GIZFLOW *flow = NULL;

  numRemaps = 0;
  remap = remaps;
  load_buff = buffer;
  load_endbuff = end;
  load_nflowboxes = 0;
  NuFParSetInterpreterErrorHandler(NULL);
  i32 file = NuFileOpen(path, 0);
  if (file != 0) {
    NUFPAR *parser = NuFParOpen(file);
    if (parser != NULL) {
      NuFParPushCom(parser, cfgtab_gitcount);
      while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        NuFParInterpretWord(parser);
      }
      NuFParClose(parser);
    }
    if (load_nflowboxes != 0) {
      NUFPAR *parser = NuFParOpen(file);
      if (parser != NULL) {
        flow = (GIZFLOW *)GizmoBufferAlloc(load_buff, load_endbuff,
                                           sizeof(GIZFLOW));
        if (flow != NULL) {
          flow->flowbox_count = load_nflowboxes;
          flow->gizmo_sys = gizmo_sys;
          flow->flowboxes = (FLOWBOX *)GizmoBufferAlloc(
              load_buff, load_endbuff, load_nflowboxes * sizeof(FLOWBOX));
          load_gizflow = (GIZFLOW_s *)flow;
          load_flowbox = (FLOWBOX_s *)flow->flowboxes;
          NuFParPushCom(parser, cfgtab_git);
          while (NuFParGetLine(parser)) {
            NuFParGetWord(parser);
            NuFParInterpretWord(parser);
          }
        }
        NuFParClose(parser);
        if (load_nflowboxes != 0) {
          Unk_00653440(path);
        }
      }
    }
    NuFileClose(file);
  }
  load_buff = NULL;
  load_endbuff = NULL;
  load_gizflow = NULL;
  load_flowbox = NULL;
  if (flow != NULL) {
    flow->pointers_need_reset = 1;
  }
  return flow;
}

// FUNCTION: LEGOBATMAN 0x00655000
void ResetGizFlowPointers(GIZFLOW *system) {
  FLOWBOX *box;
  i32 i;
  if (system == NULL || system->flowbox_count == 0) {
    return;
  }
  box = system->flowboxes;
  for (i = 0; i < system->flowbox_count; ++i, ++box) {
    FLOWBOXGIZMODATA *data;
    i32 j;
    if (box->type != 0) {
      continue;
    }
    data = (FLOWBOXGIZMODATA *)box->data;
    for (j = 0; j < data->gizmo_count; ++j) {
      if (data->gizmos[j]->gizmo != NULL) {
        data->gizmos[j]->gizmo = GizmoFindByName(
            system->gizmo_sys, ((GIZVIEW *)data->gizmos[j]->gizmo)->type_id,
            data->gizmos[j]->name);
      } else {
        void *found =
            GizmoFindByName(system->gizmo_sys, -1, data->gizmos[j]->name);
        data->gizmos[j]->gizmo = found;
        if (data->gizmos[j]->gizmo != NULL && !box->enabled) {
          if (flowbox_callbacks[box->type].reset != NULL) {
            flowbox_callbacks[box->type].reset(system, box);
          }
          if ((box->state_flags & 1) == 0 && (box->state_flags & 4) != 0 &&
              box->type == 0) {
            GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00655110
void FUN_00655110(char *src, unsigned int *dst) {
  if (src == 0)
    return;
  if (dst == 0)
    return;
  memset(dst, 0, 0x194);
  dst[0] = 1;
  struct E {
    char pad[10];
    char f[22];
  };
  E *base = *(E **)(src + 8);
  for (int i = 0; i < *(int *)(src + 4); i++) {
    char *p = base[i].f;
    int w = i / 32;
    unsigned int bit = 1 << (i & 31);
    if (p[0] & 1)
      dst[1 + w] |= bit;
    if (p[1] & 1)
      dst[0x15 + w] |= bit;
    if (p[0] & 2)
      dst[0x29 + w] |= bit;
    if (p[0] & 0x20)
      dst[0x3d + w] |= bit;
    if (*(unsigned short *)p & 0x400)
      dst[0x51 + w] |= bit;
  }
}

extern i32 FreePlay;

struct FLOWPROGRESS {
  i32 valid;            // 0x000
  u32 enabled[20];      // 0x004
  u32 triggered[20];    // 0x054
  u32 finished[20];     // 0x0a4
  u32 latched[20];      // 0x0f4
  u32 output_state[20]; // 0x144
};

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x006551c0
extern "C" void SetGizFlowVisible(GIZFLOW *system) {
  FLOWBOX *box;
  FLOWBOXGIZMODATA *data;
  FLOWBOXGIZMO *ref;
  i32 i;
  i32 j;

  if (system == NULL) {
    return;
  }
  box = system->flowboxes;
  for (i = 0; i < system->flowbox_count; ++i, ++box) {
    if (box->type == 0 && box->data != NULL) {
      data = (FLOWBOXGIZMODATA *)box->data;
      for (j = 0; j < data->gizmo_count; ++j) {
        ref = data->gizmos[j];
        if (ref != NULL && ref->gizmo != NULL) {
          GizmoSetVisibility(system->gizmo_sys, ref->gizmo, 1, 1);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00655240
void ResetGizFlow(GIZFLOW *system, FLOWPROGRESS *progress) {
  FLOWBOX *box;
  i32 i;
  if (system == NULL) {
    return;
  }
  box = system->flowboxes;
  system->frame = 0;
  ResetGizFlowPointers(system);
  for (i = 0; i < system->flowbox_count; ++i, ++box) {
    box->state_flags &= (u16)~0x20;
    box->last_process_frame = 0;

    if (progress != NULL && progress->valid != 0) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      box->enabled = (progress->enabled[word] & bit) != 0;
      box->triggered = (progress->triggered[word] & bit) != 0;
      box->finished = (progress->finished[word] & bit) != 0;
      box->latched = (progress->latched[word] & bit) != 0;
      box->output_state = (progress->output_state[word] & bit) != 0;
      if (box->type == 1 && ((FLOWBOXCONDITION *)box->data)->operation == 4) {
        if (++g_unk00967060 == 0) {
          g_unk00967060 = 2;
        }
        box->loop_parent_count = (u8)LoopCountLoopingInputs(box, g_unk00967060);
      }
      continue;
    }

    box->state_flags &= (u16) ~(2 | 0x20 | 0x100);
    if (box->type == 1 && ((FLOWBOXCONDITION *)box->data)->operation == 4) {
      if (++g_unk00967060 == 0) {
        g_unk00967060 = 2;
      }
      box->loop_parent_count = (u8)LoopCountLoopingInputs(box, g_unk00967060);
      box->state_flags |= 0x400;
      if (box->parent_count == box->loop_parent_count) {
        box->state_flags |= 0x801;
      } else {
        box->state_flags &= (u16)~1;
      }
    } else if (box->parent_count != 0) {
      box->state_flags &= (u16)~1;
    } else {
      box->state_flags |= 1;
    }

    if (flowbox_callbacks[box->type].reset != NULL &&
        (box->state_flags & 0x1000) == 0) {
      flowbox_callbacks[box->type].reset(system, box);
    }
    if (box->type == 0 &&
        (((box->state_flags & 0x4000) == 0 && FreePlay == 0) ||
         ((box->state_flags & 0x2000) == 0 && FreePlay != 0))) {
      FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)box->data;
      i32 j;
      for (j = 0; j < data->gizmo_count; ++j) {
        GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
      }
    } else if ((box->state_flags & 1) == 0 && (box->state_flags & 4) != 0 &&
               box->type == 0) {
      FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)box->data;
      i32 j;
      for (j = 0; j < data->gizmo_count; ++j) {
        GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
      }
    }
  }
  box = system->flowboxes;
  for (i = 0; i < system->flowbox_count; ++i, ++box) {
    if ((box->state_flags & 0xc0) != 0 && (box->state_flags & 0x100) != 0) {
      MarkParentsReversed(box);
    }
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x00655550
void ProcessGizFlow(GIZFLOW *system, f32 delta_time) {
  FLOWBOX *box;
  i32 i;
  if (system == NULL) {
    return;
  }
  ++system->frame;
  box = system->flowboxes;
  for (i = 0; i < system->flowbox_count; ++i, ++box) {
    if (box->last_process_frame != system->frame &&
        ((box->state_flags & FLOWBOX_ENABLED) != 0 ||
         (box->state_flags & 0x100) != 0)) {
      ProcessFlowBox(system, box, system->frame);
    }
    box->last_process_frame = system->frame;
  }
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x006555b0
FLOWBOX *FlowBoxFindByName(GIZFLOW *system, char *name) {
  i32 i;
  if (system == NULL || name == NULL) {
    return NULL;
  }
  for (i = 0; i < system->flowbox_count; ++i) {
    if (NuStrICmp(system->flowboxes[i].name, name) == 0) {
      return &system->flowboxes[i];
    }
  }
  return NULL;
}

extern i32 FreePlay;
#define FLOWBOX_OUTPUT_ONLY 0x1000
#define FLOWBOX_STORY 0x4000
#define FLOWBOX_FREEPLAY 0x2000
// FUNCTION: LEGOBATMAN 0x00655610
i32 ProcessGizmoFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
  FLOWBOXGIZMODATA *data;
  u32 flags;
  i32 i;
  if (box->parent_count != 0) {
    FLOWBOX **parents = box->parents;
    u8 *outputs = box->output_indices;
    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
      FLOWBOX *parent = *parents;
      if (!flowbox_callbacks[parent->type].check_output(system, parent,
                                                        *outputs)) {
        return 0;
      }
    }
  }
  CheckIfParentsFinished(system, box);
  flags = box->state_flags;
  if ((flags & FLOWBOX_OUTPUT_ONLY) != 0 ||
      ((flags & FLOWBOX_STORY) == 0 && FreePlay == 0) ||
      ((flags & FLOWBOX_FREEPLAY) == 0 && FreePlay != 0)) {
    return 1;
  }
  data = (FLOWBOXGIZMODATA *)box->data;
  for (i = 0; i < data->gizmo_count; ++i) {
    GizmoActivate(system->gizmo_sys, data->gizmos[i]->gizmo, 1, 1);
  }
  return 1;
}

// from saga-pc legoapi/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x006556e0
i32 ProcessActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
  i32 i;
  if (box->parent_count != 0) {
    FLOWBOX **parents = box->parents;
    u8 *outputs = box->output_indices;
    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
      FLOWBOX *parent = *parents;
      if (!flowbox_callbacks[parent->type].check_output(system, parent,
                                                        *outputs)) {
        return 0;
      }
    }
  }
  PerformActionFlowBox(system, box);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00655760
void Unk_00655760(void) {}
