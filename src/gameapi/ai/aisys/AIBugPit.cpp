// gameapi/ai/aisys/AIBugPit.cpp: one translation unit, 0x006a10d0..0x006bec20.
// The AI state machine, script loader/VM and bug-AI pathing: their code,
// .data, .bss and file statics interleave.

#include "AIBugPit.h"
#include "../../../nu2api/nu3d/nu3d_types.h"
#include "../../../nu2api/nu3d/nuspecial.h"
#include "../../../nu2api/nucore/common.h"
#include "../../../nu2api/nucore/nufile.h"
#include "../../../nu2api/nucore/nulist.h"
#include "../../../nu2api/nucore/numem.h"
#include "../../../nu2api/nucore/nustring.h"
#include "../../../nu2api/nucore/nuthread.h"
#include "../../../nu2api/nufile/nufpar.h"
#include "../../../nu2api/numath/nufloat.h"
#include "../../../nu2api/numath/nuinline_unk.h"
#include "../../../nu2api/numath/numtx_inline_unk.h"
#include "../../../nu2api/numath/nuplane.h"
#include "../../../nu2api/numath/nurand.h"
#include "../../../nu2api/numath/nutrig.h"
#include "../../../nu2api/numath/nutrig_unk.h"
#include "../../gameapi_types.h"
#include "../ai_types.h"
#include "../aisys_alloc.h"
#include "../aisys_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// FUNCTION: LEGOBATMAN 0x006a1370
static void NuVecZeroInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006a14a0
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x006a14d0
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a14e0
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x006a14f0
static i32 NuVecInBoxInline(f32 *p, f32 *min, f32 *max) {
  if (p[0] > min[0] && p[0] < max[0] && p[1] > min[1] && p[1] < max[1] &&
      p[2] > min[2] && p[2] < max[2])
    return 1;
  return 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006a1550
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006a15b0
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006a10d0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006a10f0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x006a1130
static i32 NuAngSubInline(i32 a, i32 b);
// FUNCTION: LEGOBATMAN 0x006a1150
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x006a1180
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x006a12c0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006a1360
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006a1380
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006a13a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006a13c0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a13e0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a1400
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x006a1420
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x006a1440
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a1450
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a1470
static f32 NuVecMagSqrInline(f32 *v);

typedef struct AIACTIONENTRY_s {
  void *func;    // 0x0
  u8 pad[5];     // 0x4
  u8 registered; // 0x9
  u16 id;        // 0xa
} AIACTIONENTRY;

// GLOBAL: LEGOBATMAN 0x00ad4504
extern AIACTIONENTRY *g_unk00ad4504;
extern AIACTIONENTRY ai_builtin_actions[];

typedef struct AICONDITIONENTRY_s {
  char *name; // 0x0
  u8 pad[8];  // 0x4
} AICONDITIONENTRY;

// GLOBAL: LEGOBATMAN 0x00ad4500
extern AICONDITIONENTRY *ai_script_conditions;
// GLOBAL: LEGOBATMAN 0x0099dd28
extern AICONDITIONENTRY ai_builtin_conditions[];
struct __declspec(align(16)) AiVecXZ {
  f32 x, y, z;
};

// FUNCTION: LEGOBATMAN 0x006a15c0
f32 Unk_VecDist_006a15c0(f32 *a, f32 *b) {
  AiVecXZ d;
  NuVecSubInline(&d.x, a, b);
  f32 squared = NuVecMagSqrInline(&d.x);
  return NuFsqrt(squared);
}

// FUNCTION: LEGOBATMAN 0x006a1620
f32 AiDistSqXZ(f32 *a, f32 *b) {
  AiVecXZ d;
  d.x = a[0] - b[0];
  d.y = 0.0f;
  d.z = a[2] - b[2];
  return d.x * d.x + d.y * d.y + d.z * d.z;
}

// FUNCTION: LEGOBATMAN 0x006a1670
f32 Unk_Floorf_006a1670(f32 value) {
  f32 result = (i32)value;
  if (result > value) {
    result -= 1.0f;
  }
  return result;
}

struct ChainNode {
  ChainNode *next;
};
struct ChainOwner {
  i32 count;              // 0x00
  i32 peak;               // 0x04
  i32 flag8;              // 0x08
  i32 bucket_count[0x8b]; // 0x0c
  u8 pad_0x238[0x20];
  ChainNode *bucket[0x8b]; // 0x258
  void Unlink(char *arg, i32 unused);

  // Release with a constant size, as inlined into the pool deletes.
  __forceinline void Free(void *p, i32 size) {
    if (p != NULL) {
      Unlink((char *)p, size);
      i32 index = (size - 1) / 32;
      ((ChainNode *)p)->next = bucket[index];
      bucket[index] = (ChainNode *)p;
      count++;
      bucket_count[index]++;
    }
  }
};
struct GMemPool;
extern GMemPool *g_memPool;

// FUNCTION: LEGOBATMAN 0x006a16b0
char *Unk_006a16b0(i32 size) {
  return ((ChainOwnerB *)g_memPool)->Alloc(size, 1, (i32) "CreepyCrawly", 0);
}

// Pool delete of a 0x20-byte block.
// FUNCTION: LEGOBATMAN 0x006a16d0
void Unk_006a16d0(void *p) { ((ChainOwner *)g_memPool)->Free(p, 0x20); }

// FUNCTION: LEGOBATMAN 0x006a1710
void Unk_006a1710(void) {}

// FUNCTION: LEGOBATMAN 0x006a1720
char *Unk_006a1720(i32 size) {
  return ((ChainOwnerB *)g_memPool)
      ->Alloc(size, 1, (i32) "BugPitSplatterGrid", 0);
}

// Pool delete of a 0x60-byte block.
// FUNCTION: LEGOBATMAN 0x006a1740
void Unk_006a1740(void *p) { ((ChainOwner *)g_memPool)->Free(p, 0x60); }

// FUNCTION: LEGOBATMAN 0x006a1780
char *Unk_006a1780(i32 size) {
  return ((ChainOwnerB *)g_memPool)
      ->Alloc(size, 1, (i32) "BugPitDensityGrid", 0);
}

// FUNCTION: LEGOBATMAN 0x006a17a0
void Unk_006a17a0(void *p) { ((ChainOwner *)g_memPool)->Free(p, 0x60); }

// Lone `ret`s in the shipped build (debug reports compiled out; bodies in
// unk_0069e110.cpp). Static and empty: calls vanish until one passes a pointer
// (xConst), then stay.
static void AIDebugUnk006a10a0(...) {}
static void AIDebugUnk006a10b0(...) {}
static void AIDebugUnk006a10c0(...) {}

// FUNCTION: LEGOBATMAN 0x006a17f0
static void *FUN_006a17f0(VARIPTR *buf, VARIPTR *buf_end, u32 size) {
  void *ret = NULL;
  if (buf != NULL && buf_end != NULL) {
    if (buf->addr + size < buf_end->addr) {
      ret = (void *)((buf->addr + 15) & ~15u);
      buf->addr = ((buf->addr + 15) & ~15u) + size;
      memset(ret, 0, size);
    }
  }
  return ret;
}

// FUNCTION: LEGOBATMAN 0x006a1830
static AICONDITIONENTRY *AIConditionFind(char *name) {
  AICONDITIONENTRY *c;

  c = ai_script_conditions;
  if (c != NULL && c->name != NULL) {
    do {
      if (NuStrICmp(name, c->name) == 0)
        return c;
      c++;
    } while (c->name != NULL);
  }
  for (c = ai_builtin_conditions; c->name != NULL; c++) {
    if (NuStrICmp(name, c->name) == 0)
      return c;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a1890
static AIACTIONENTRY *AIActionFind(char *name) {
  AIACTIONENTRY *a;

  a = g_unk00ad4504;
  if (a != NULL) {
    char *n;
    while ((n = (char *)a->func) != NULL) {
      if (NuStrICmp(name, n) == 0)
        return a;
      a++;
    }
  }
  for (a = ai_builtin_actions; a->func != NULL; a++) {
    if (NuStrICmp(name, (char *)a->func) == 0)
      return a;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a18f0
void RegisterAIScriptActions(AIACTIONENTRY *actions) {
  i32 i;
  AIACTIONENTRY *a;

  i = 0;
  g_unk00ad4504 = actions;
  for (a = actions; a->func != NULL; a++, i++) {
    a->registered = 1;
    a->id = (u16)i;
  }
  i = 0;
  for (a = ai_builtin_actions; a->func != NULL; a++, i++) {
    a->registered = 0;
    a->id = (u16)i;
  }
}

// FUNCTION: LEGOBATMAN 0x006a1940
void FUN_006a1940(AICONDITIONENTRY *conditions) {
  ai_script_conditions = conditions;
}

// FUNCTION: LEGOBATMAN 0x006a1950
AISTATE *AIStateFind(char *name, AISCRIPT *script) {
  AISTATE *state;

  state = (AISTATE *)NuListGetHead(&script->states);

  if (name != NULL) {
    while (state != NULL) {
      if (NuStrICmp(name, state->name) == 0) {
        return state;
      }

      state = (AISTATE *)NuListGetNext(&script->states, &state->list_node);
    }
  }

  return NULL;
}

struct AIPATHCNXIDX_s {
  u8 pad0[0x10];
  u8 idx0; // 0x10
  u8 idx1; // 0x11
};

struct AIPATHNODE_s {
  char *name; // 0x00
  u8 pad04[0x28 - 0x04];
  u8 connection_count; // 0x28
  u8 pad29[0x34 - 0x29];
  AIPATHCNXIDX_s **connections; // 0x34
  u8 pad38[0x5c - 0x38];
};

struct AIPATH_s {
  char name[0x10]; // 0x00
  u8 node_count;   // 0x10
  u8 pad11[0x7c - 0x11];
  AIPATHNODE_s *nodes; // 0x7c
};

struct AIPATHSYS_s {
  u8 path_count; // 0x00
  u8 pad01[3];
  AIPATH_s **paths;      // 0x04
  AIPATH_s *active_path; // 0x08
};

struct AILOCATOR_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  u8 pad1c[0x44 - 0x1c];
};

struct AICREATURE_s;

struct AISYS_s {
  u8 pad000[0x21c];
  AIPATHSYS_s *path_sys; // 0x21c
  u8 pad220[0x224 - 0x220];
  AICREATURE_s *creatures;      // 0x224
  NULISTHDR scripts;            // 0x228
  i32 locator_count;            // 0x230
  AILOCATOR_s *locators;        // 0x234
  i32 locator_set_count;        // 0x238
  AILOCATORSET_s *locator_sets; // 0x23c
  i32 area_count;               // 0x240
  AIAREA_s *areas;              // 0x244
};

struct AICHARMODEL_s {
  i16 model_id;
};

// Per-creature defaults (0xa8 bytes), indexed by AIPACKET_s::origin_index.

// GLOBAL: LEGOBATMAN 0x00ad435c
extern NULISTHDR global_aiscripts;

// FUNCTION: LEGOBATMAN 0x006a19a0
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default,
                       i32 check_level_scripts, i32 check_global_scripts) {
  AISCRIPT *script;

  if (name != NULL) {
    if (check_level_scripts && sys != NULL) {
      script = (AISCRIPT *)NuListGetHead(&sys->scripts);

      while (script != NULL) {
        if (NuStrICmp(name, script->name) == 0) {
          return script;
        }

        script = (AISCRIPT *)NuListGetNext(&sys->scripts, &script->list_node);
      }
    }

    if (check_global_scripts) {
      script = (AISCRIPT *)NuListGetHead(&global_aiscripts);

      while (script != NULL) {
        if (NuStrICmp(name, script->name) == 0) {
          return script;
        }

        script =
            (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
      }
    }
  }

  if (can_use_default) {
    script = (AISCRIPT *)NuListGetHead(&global_aiscripts);

    while (script != NULL) {
      if (NuStrICmp("default", script->name) == 0) {
        return script;
      }

      script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
    }
  }

  return NULL;
}

typedef struct AICONDITION_s {
  NULISTLNK list_node;      // 0x00
  f32 param_value;          // 0x08
  i8 comparison;            // 0x0c
  i8 param_index;           // 0x0d
  u16 flags;                // 0x0e
  char *complex_expression; // 0x10
  union {
    char *arg; // 0x14
    i32 argument;
  };
  i32 initialized_argument;                  // 0x18
  void *definition;                          // 0x1c
  char *next_state_name;                     // 0x20
  struct AISTATE_s *next_state;              // 0x24
  struct AICONDITION_s *parameter_condition; // 0x28
} AICONDITION;

extern "C" void NuListAppendUnk006d40f0(NULISTHDR *list, NULISTLNK *node);

static void *AIScriptBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, u32 size) {
  void *ret = 0;
  if (buf != 0 && buf_end != 0) {
    if (buf->addr + size < buf_end->addr) {
      ret = (void *)((buf->addr + 15) & ~15);
      buf->addr = ((buf->addr + 15) & ~15) + size;
      memset(ret, 0, size);
    } else {
      AIDebugUnk006a10a0();
    }
  } else {
    AIDebugUnk006a10a0();
  }
  return ret;
}

// FUNCTION: LEGOBATMAN 0x006a1a90
static char *AIScriptCopyString(char *str, VARIPTR *buf, VARIPTR *buf_end) {
  char *dst = 0;
  if (str != 0) {
    u32 len = NuStrLen(str);
    if (len != 0) {
      dst = (char *)AIScriptBufferAlloc(buf, buf_end, len + 1);
      NuStrCpy(dst, str);
    }
  }
  return dst;
}

i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

struct AISCRIPTCONST_s {
  char name[0x20]; // 0x00
  f32 default_val; // 0x20
};

// GLOBAL: LEGOBATMAN 0x00ad43c0
extern AISCRIPTCONST_s aiscript_const[];
// GLOBAL: LEGOBATMAN 0x00ad4520
extern i32 aiscript_const_curr;

i32 NuFParGetInt(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00ad44f0
static VARIPTR *load_buff = 0;
// GLOBAL: LEGOBATMAN 0x00ad44f4
static VARIPTR *load_endbuff = 0;
// GLOBAL: LEGOBATMAN 0x00ad44f8
extern AISCRIPT *load_aiscript;
// GLOBAL: LEGOBATMAN 0x00ad450c
extern NULISTHDR *load_conditionshdr;

typedef i32 nurdpgetvarfn(char *expr, f32 *float_out, i32 *int_out);
f32 NuRDPFVar(char *input, nurdpgetvarfn *get_var_fn);

// GLOBAL: LEGOBATMAN 0x00ad4528
extern i32 g_unk00ad4528;
// GLOBAL: LEGOBATMAN 0x00ad452c
extern i32 g_unk00ad452c;
// GLOBAL: LEGOBATMAN 0x00ad4530
extern i32 g_unk00ad4530;
// GLOBAL: LEGOBATMAN 0x00ad6928
extern i32 g_unk00ad6928; // game param lookup callback (set by Unk_006a6210)
typedef i32 AiGameParamToFloatFn(void *, void *, char *name, f32 *value);

// FUNCTION: LEGOBATMAN 0x006a1af0
char *AIScriptNameFromIx(AISYS_s *sys, i32 index) {
  i32 current = 0;
  AISCRIPT *script;
  if (sys != NULL) {
    script = (AISCRIPT *)NuListGetHead(&sys->scripts);
    while (script != NULL) {
      if (current == index) {
        return script->name;
      }
      ++current;
      script = (AISCRIPT *)NuListGetNext(&sys->scripts, &script->list_node);
    }
  }
  script = (AISCRIPT *)NuListGetHead(&global_aiscripts);
  while (script != NULL) {
    AISCRIPT *local = NULL;
    if (sys != NULL) {
      local = (AISCRIPT *)NuListGetHead(&sys->scripts);
      while (local != NULL) {
        if (NuStrICmp(script->name, local->name) == 0) {
          break;
        }
        local = (AISCRIPT *)NuListGetNext(&sys->scripts, &local->list_node);
      }
    }
    if (local == NULL) {
      if (current == index) {
        return script->name;
      }
      ++current;
    }
    script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a1bd0
static i32 AiParseExpressionNameLoopup(char *name, f32 *float_out,
                                       i32 *int_out) {
  f32 value;

  g_unk00ad4528 = 1;
  value = 0.0f;
  g_unk00ad452c = 1;
  if (g_unk00ad6928 != 0) {
    if (((AiGameParamToFloatFn *)g_unk00ad6928)(NULL, NULL, name, &value) != 0)
      g_unk00ad452c = 0;
  }
  if (float_out != NULL)
    *float_out = value;
  if (int_out != NULL)
    *int_out = (i32)value;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006a1c40
f32 AiParseExpression(char *expr) {
  f32 result;
  g_unk00ad4528 = 0;
  g_unk00ad452c = 0;
  g_unk00ad4530 = 0;
  result = NuRDPFVar(expr, AiParseExpressionNameLoopup);
  if (g_unk00ad452c != 0) {
    g_unk00ad4530 = 1;
  }
  return result;
}

struct Unk6a1c90Parser {
  u8 pad0[0x90c];
  i32 f90c;
  char *word_buf;
};
struct Unk6a1c90Cond {
  char pad0[0xe];
  u16 flags;
  char pad10[0x10];
  char *arg;
};
struct Unk6a1c90Script {
  char pad0[8];
  i32 f8;
};
// GLOBAL: LEGOBATMAN 0x00ad44fc
extern AISTATE *g_unk00ad44fc;
// GLOBAL: LEGOBATMAN 0x00ad4524
extern i32 g_unk00ad4524;
void FUN_006a10a0(i32 a, char *b, i32 c);
void FUN_006a10b0(i32 a, char *b, i32 c);

// FUNCTION: LEGOBATMAN 0x006a1c90
static void FUN_006a1c90(Unk6a1c90Cond *cond, Unk6a1c90Parser *parser) {
  NuFParGetWord((NUFPAR *)parser);
  if (NuStrICmp(parser->word_buf, "goto") == 0) {
    cond->flags &= ~2;
    NuFParGetWord((NUFPAR *)parser);
    cond->arg = AIScriptCopyString(parser->word_buf, load_buff, load_endbuff);
    NuFParGetWord((NUFPAR *)parser);
    if (NuStrICmp(parser->word_buf, "KeepBlockedMessages") == 0) {
      cond->flags |= 2;
    }
  } else if (NuStrICmp(parser->word_buf, "and") == 0) {
    cond->flags |= 1;
  } else if (condition_has_no_goto == 0) {
    if (g_unk00ad4524 == 1) {
      FUN_006a10b0(((Unk6a1c90Script *)load_aiscript)->f8,
                   g_unk00ad44fc ? g_unk00ad44fc->name : (char *)"?",
                   parser->f90c);
    } else {
      FUN_006a10a0(((Unk6a1c90Script *)load_aiscript)->f8,
                   g_unk00ad44fc ? g_unk00ad44fc->name : (char *)"?",
                   parser->f90c);
    }
  }
}

struct AIParseCondition {
  NULISTLNK list_node;
  f32 value;                    // 0x08
  u8 comparison;                // 0x0c
  i8 param_index;               // 0x0d
  u16 flags;                    // 0x0e
  char *expression;             // 0x10
  char *argument;               // 0x14
  i32 initialized_argument;     // 0x18
  AICONDITIONENTRY *definition; // 0x1c
  u8 pad20[8];
  void *parameter_condition; // 0x28
};

// FUNCTION: LEGOBATMAN 0x006a1d90
static void FUN_006a1d90(NUFPAR *parser_, i32 *complex_idx) {
  Unk6a1c90Parser *parser = (Unk6a1c90Parser *)parser_;
  AICONDITIONENTRY *definition;
  AIParseCondition *cond;
  char *param;
  i32 i;

  NuFParGetWord(parser_);

  definition = AIConditionFind(parser->word_buf);
  if (definition != NULL) {
    cond = (AIParseCondition *)AIScriptBufferAlloc(load_buff, load_endbuff,
                                                   sizeof(AIParseCondition));
    if (cond == NULL) {
      return;
    }

    memset(cond, 0, sizeof(AIParseCondition));

    NuListAppendUnk006d40f0(load_conditionshdr, &cond->list_node);

    cond->definition = definition;

    NuFParGetWord(parser_);

    if (NuStrICmp(parser->word_buf, "=") == 0 ||
        NuStrICmp(parser->word_buf, "==") == 0) {
      cond->comparison = 0;
    } else if (NuStrICmp(parser->word_buf, "<") == 0) {
      cond->comparison = 1;
    } else if (NuStrICmp(parser->word_buf, ">") == 0) {
      cond->comparison = 2;
    } else if (NuStrICmp(parser->word_buf, "<=") == 0) {
      cond->comparison = 3;
    } else if (NuStrICmp(parser->word_buf, ">=") == 0) {
      cond->comparison = 4;
    } else if (NuStrICmp(parser->word_buf, "!=") == 0) {
      cond->comparison = 5;
    } else {
      cond->argument =
          AIScriptCopyString(parser->word_buf, load_buff, load_endbuff);

      NuFParGetWord(parser_);

      if (NuStrICmp(parser->word_buf, "=") == 0 ||
          NuStrICmp(parser->word_buf, "==") == 0) {
        cond->comparison = 0;
      } else if (NuStrICmp(parser->word_buf, "<") == 0) {
        cond->comparison = 1;
      } else if (NuStrICmp(parser->word_buf, ">") == 0) {
        cond->comparison = 2;
      } else if (NuStrICmp(parser->word_buf, "<=") == 0) {
        cond->comparison = 3;
      } else if (NuStrICmp(parser->word_buf, ">=") == 0) {
        cond->comparison = 4;
      } else if (NuStrICmp(parser->word_buf, "!=") == 0) {
        cond->comparison = 5;
      }
    }

    NuFParGetWord(parser_);

    if (cond->parameter_condition == NULL) {
      param = NuStrIStr(parser->word_buf, "param");
      if (param != NULL) {
        cond->param_index = NuAToI(param);

        if (cond->param_index >= 0 && cond->param_index < 4) {
          cond->flags |= 4;
        }
      } else {
        for (i = 0; i < 4; i++) {
          char *param_name = load_aiscript->params[i].name;

          if (param_name != NULL &&
              NuStrICmp(param_name, parser->word_buf) == 0) {
            cond->param_index = i;
            cond->flags |= 4;
            break;
          }
        }
      }

      if (!(cond->flags & 4)) {
        for (i = 0; i < aiscript_const_curr; i++) {
          char *const_name = aiscript_const[i].name;

          if (const_name != NULL &&
              NuStrICmp(const_name, parser->word_buf) == 0) {
            cond->value = aiscript_const[i].default_val;
            break;
          }
        }

        if (i == aiscript_const_curr) {
          cond->value = AiParseExpression(parser->word_buf);

          if (g_unk00ad4530 != 0) {
            cond->flags |= 8;
            VARIPTR *buf = load_buff;
            cond->param_index = (*complex_idx)++;
            cond->expression =
                AIScriptCopyString(parser->word_buf, buf, load_endbuff);
          }
        }
      }
    }

    FUN_006a1c90((Unk6a1c90Cond *)cond, parser);
  } else if (g_unk00ad4524 == 1) {
    AIDebugUnk006a10c0(parser->word_buf, load_aiscript->name,
                       g_unk00ad44fc ? g_unk00ad44fc->name : (char *)"?");
  } else {
    AIDebugUnk006a10a0(parser->word_buf, load_aiscript->name,
                       g_unk00ad44fc ? g_unk00ad44fc->name : (char *)"?");
  }
}

i32 NuFilePakGetItem(void *pak, char *name);
i32 NuFilePakGetItemInfo(void *pak, i32 item, void **addr, i32 *size);
i32 NuMemFileOpen(void *buf, i32 size, i32 mode);
NUFPAR *NuFParOpen(i32 file);
NUFPAR *NuFParCreate(char *filename);

// GLOBAL: LEGOBATMAN 0x00ad68dc
extern i32 g_unk00ad68dc;

// FUNCTION: LEGOBATMAN 0x006a21a0
static NUFPAR *AIScriptOpenParser(void *pak, char *filename, char *path,
                                  VARIPTR *buffer, VARIPTR *end) {
  char script_name[64];
  char filepath[128];
  char *extension;
  i32 item;
  i32 size;
  void *data;
  i32 file = 0;
  NUFPAR *parser = NULL;
  NuStrCpy(script_name, filename);
  extension = NuStrIStr(script_name, ".scp");
  if (extension != NULL) {
    *extension = '\0';
    sprintf(filepath, "%s\\%s", path, filename);
    if (pak != NULL) {
      item = NuFilePakGetItem(pak, filename);
      if (item != 0) {
        NuFilePakGetItemInfo(pak, item, &data, &size);
        file = NuMemFileOpen(data, size, 0);
        if (file == 0) {
          AIDebugUnk006a10c0(filename);
        }
      } else if (g_unk00ad4524 == 1) {
        AIDebugUnk006a10c0(filename);
      } else {
        AIDebugUnk006a10a0(filename);
      }
      if (file == 0 && g_unk00ad68dc != 0) {
        if (g_unk00ad4524 == 1) {
          AIDebugUnk006a10b0(filename);
        } else {
          AIDebugUnk006a10a0(filename);
        }
      }
    }
    if (file != 0) {
      parser = NuFParOpen(file);
    } else {
      parser = NuFParCreate(filepath);
    }
  }
  return parser;
}

i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParInterpretWord(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);
extern "C" void NuListInsert(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
// GLOBAL: LEGOBATMAN 0x0099dcb8
extern char g_unk0099dcb8[];
// GLOBAL: LEGOBATMAN 0x00ad4508
extern NULISTHDR *g_unk00ad4508;
// GLOBAL: LEGOBATMAN 0x00ad4510
extern NULISTHDR *g_unk00ad4510;

// keyword "STATE" in table 0x0099dce0
// FUNCTION: LEGOBATMAN 0x006a22e0
void xState(NUFPAR *parser) {
  VARIPTR *buf;
  VARIPTR *buf_end;
  AISTATE *state;
  char *name;

  if (load_aiscript == NULL || NuFParGetWord(parser) == 0) {
    return;
  }

  buf_end = load_endbuff;
  buf = load_buff;
  state = (AISTATE *)AIScriptBufferAlloc(buf, buf_end, sizeof(AISTATE));
  g_unk00ad44fc = state;
  g_unk00ad4508 = (NULISTHDR *)&state->ref_scripts;
  if (state == NULL) {
    return;
  }
  memset(state, 0, sizeof(AISTATE));
  name = AIScriptCopyString(parser->word_buf, buf, buf_end);
  g_unk00ad44fc->name = name;
  if (NuStrICmp(name, "Base") == 0) {
    NuListInsert(&load_aiscript->states, &g_unk00ad44fc->list_node);
  } else {
    NuListAppend(&load_aiscript->states, &g_unk00ad44fc->list_node);
  }

  NuFParPushCom(parser, g_unk0099dcb8);
  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    load_conditionshdr = &g_unk00ad44fc->conditions;
    g_unk00ad4510 = &g_unk00ad44fc->actions;
    NuFParInterpretWord(parser);
  }
  NuFParPopCom(parser);
  g_unk00ad4508 = NULL;
  g_unk00ad44fc = NULL;
  load_conditionshdr = NULL;
  g_unk00ad4510 = NULL;
}

// keyword "PARAM" in table 0x0099dce0
// FUNCTION: LEGOBATMAN 0x006a2460
void xParam(NUFPAR *parser) {
  if (load_aiscript == NULL)
    return;
  u32 param_idx = NuFParGetInt(parser);
  if (param_idx > 3)
    return;
  if (NuFParGetWord(parser) == 0)
    return;
  load_aiscript->params[param_idx].name =
      AIScriptCopyString(parser->word_buf, load_buff, load_endbuff);
  load_aiscript->params[param_idx].default_val = NuFParGetFloat(parser);
}

// keyword "CONST" in table 0x0099dce0
// FUNCTION: LEGOBATMAN 0x006a24d0
void xConst(NUFPAR *parser) {
  if (NuStrLen(parser->word_buf) >= 31)
    AIDebugUnk006a10a0(parser->word_buf);
  NuFParGetWord(parser);
  NuStrNCpy(aiscript_const[aiscript_const_curr].name, parser->word_buf, 0x20);
  aiscript_const[aiscript_const_curr].default_val = NuFParGetFloat(parser);
  aiscript_const_curr++;
}

i32 NuFParGetLine(NUFPAR *parser);

extern char g_unk0099dce0[];

// FUNCTION: LEGOBATMAN 0x006a2540
static void AIScriptLoadBody(VARIPTR *buff, NUFPAR *parser, VARIPTR *endbuff,
                             AISCRIPT *script) {
  char *cur;
  if (script == NULL) {
    return;
  }
  load_buff = buff;
  load_endbuff = endbuff;
  load_aiscript = script;
  aiscript_const_curr = 0;
  NuFParPushCom(parser, g_unk0099dce0);
  if (NuFParGetLine(parser) != 0) {
    cur = (char *)script + 0x44;
    do {
      NuFParGetWord(parser);
      g_unk00ad4508 = (NULISTHDR *)cur;
      NuFParInterpretWord(parser);
    } while (NuFParGetLine(parser) != 0);
  }
  load_buff = NULL;
  load_endbuff = NULL;
  load_aiscript = NULL;
  g_unk00ad4508 = NULL;
}

// keyword "DERIVEFROMSCRIPT" in table 0x0099dce0
// FUNCTION: LEGOBATMAN 0x006a25c0
void xDeriveFromScript(NUFPAR *parser) {
  i32 is_done;
  if (load_aiscript == NULL || *(char **)((u8 *)load_aiscript + 0x10) != NULL)
    return;
  load_aiscript->is_derived_from_level_script = 0;
  is_done = 0;
  while (!is_done && NuFParGetLine(parser) != 0) {
    while (!is_done && NuFParGetWord(parser) != 0) {
      char *cursor;
      if (NuStrICmp(parser->word_buf, "}") != 0) {
        if ((cursor = NuStrIStr(parser->word_buf, "Script")) != NULL) {
          cursor += 7;
          *(char **)((u8 *)load_aiscript + 0x10) =
              AIScriptCopyString(cursor, load_buff, load_endbuff);
        } else if (NuStrIStr(parser->word_buf, "Source") != NULL) {
          if (NuStrIStr(parser->word_buf, "Global") != NULL)
            load_aiscript->is_derived_from_level_script = 0;
          else if (NuStrIStr(parser->word_buf, "Level") != NULL)
            load_aiscript->is_derived_from_level_script = 1;
        }
      } else {
        is_done = 1;
      }
    }
  }
  if (*(char **)((u8 *)load_aiscript + 0x10) != NULL)
    load_aiscript->is_derived = 1;
}

// FUNCTION: LEGOBATMAN 0x006a2730
static void AIScriptCopyConditions(NULISTHDR *src, NULISTHDR *dst, VARIPTR *buf,
                                   VARIPTR *buf_end) {
  AICONDITION *src_cond;
  src_cond = (AICONDITION *)NuListGetHead(src);
  while (src_cond != 0) {
    AICONDITION *dst_cond =
        (AICONDITION *)AIScriptBufferAlloc(buf, buf_end, sizeof(AICONDITION));
    if (dst_cond != 0) {
      memset(dst_cond, 0, sizeof(AICONDITION));
      NuMemCpy((unsigned char *)dst_cond, (unsigned char *)src_cond,
               sizeof(AICONDITION));
      memset(&dst_cond->list_node, 0, sizeof(NULISTLNK));
      dst_cond->arg = AIScriptCopyString(src_cond->arg, buf, buf_end);
      dst_cond->next_state_name =
          AIScriptCopyString(src_cond->next_state_name, buf, buf_end);
      NuListAppendUnk006d40f0(dst, &dst_cond->list_node);
    }
    src_cond = (AICONDITION *)NuListGetNext(src, &src_cond->list_node);
  }
}

struct AIScriptBDView {
  NULISTLNK list_node;
  char *name; // 0x08
  u8 pad0c[4];
  char *derived_from; // 0x10
  NULISTHDR states;   // 0x14
  struct {
    char *name;
    f32 default_value;
  } params[4]; // 0x1c
  u8 pad3c[4];
  u32 flags; // 0x40
};
struct AIStateBDView {
  NULISTLNK list_node;
  NULISTHDR conditions; // 0x08
  u8 pad10[8];
  char *name; // 0x18
};
struct AICondBDView {
  NULISTLNK list_node;
  u8 pad8[0x18];
  char *next_state_name; // 0x20
  void *next_state;      // 0x24
};
AISTATE *AIStateFind(char *name, AISCRIPT *script);
struct AIActionCopyView {
  NULISTLNK list_node;
  char **params;    // 0x08
  i32 param_count;  // 0x0c
  void *definition; // 0x10
};

// FUNCTION: LEGOBATMAN 0x006a28d0
static void FUN_006a28d0(NULISTHDR *src, NULISTHDR *dst, VARIPTR *buf,
                         VARIPTR *buf_end) {
  AIActionCopyView *src_action;
  i32 i;

  src_action = (AIActionCopyView *)NuListGetHead(src);
  while (src_action != NULL) {
    AIActionCopyView *dst_action;

    dst_action = (AIActionCopyView *)AIScriptBufferAlloc(
        buf, buf_end, sizeof(AIActionCopyView));
    if (dst_action != NULL) {
      dst_action->params = (char **)AIScriptBufferAlloc(
          buf, buf_end, src_action->param_count * sizeof(char *));
      dst_action->param_count = src_action->param_count;

      for (i = 0; i < dst_action->param_count; i++) {
        dst_action->params[i] =
            AIScriptCopyString(src_action->params[i], buf, buf_end);
      }

      dst_action->definition = src_action->definition;

      NuListAppendUnk006d40f0(dst, &dst_action->list_node);
    }

    src_action = (AIActionCopyView *)NuListGetNext(src, &src_action->list_node);
  }
}

// FUNCTION: LEGOBATMAN 0x006a2a60
static AISTATE *FUN_006a2a60(VARIPTR *buffer_in, AISTATE *source_state,
                             VARIPTR *end_buffer) {
  VARIPTR *buffer = buffer_in;
  AISTATE *copy;
  AIREFSCRIPT *source_reference;

  copy = (AISTATE *)AIScriptBufferAlloc(buffer, end_buffer, sizeof(AISTATE));
  if (copy != NULL) {
    copy->name = AIScriptCopyString(source_state->name, buffer, end_buffer);
    AIScriptCopyConditions(&source_state->conditions, &copy->conditions, buffer,
                           end_buffer);
    FUN_006a28d0(&source_state->actions, &copy->actions, buffer, end_buffer);
    source_reference = (AIREFSCRIPT *)NuListGetHead(&source_state->ref_scripts);
    while (source_reference != NULL) {
      AIREFSCRIPT *reference_copy;
      reference_copy = (AIREFSCRIPT *)AIScriptBufferAlloc(buffer, end_buffer,
                                                          sizeof(AIREFSCRIPT));
      if (reference_copy != NULL) {
        reference_copy->name =
            AIScriptCopyString(source_reference->name, buffer, end_buffer);
        reference_copy->return_state_name = AIScriptCopyString(
            source_reference->return_state_name, buffer, end_buffer);
        reference_copy->check_global_scripts =
            source_reference->check_global_scripts;
        reference_copy->check_level_scripts =
            source_reference->check_level_scripts;
        AIScriptCopyConditions(&source_reference->conditions,
                               &reference_copy->conditions, buffer, end_buffer);
        NuListAppendUnk006d40f0(&copy->ref_scripts, &reference_copy->list_node);
      }
      source_reference = (AIREFSCRIPT *)NuListGetNext(
          &source_state->ref_scripts, &source_reference->list_node);
    }
  }
  return copy;
}
void FUN_006a10a0(char *a, char *b);
void FUN_006a10b0(char *a, char *b);

// FUNCTION: LEGOBATMAN 0x006a2cc0
i32 AIScriptBuildDerivedScript(AISCRIPT *script_, VARIPTR *buffer,
                               VARIPTR *end_buffer, AISYS_s *sys) {
  AIScriptBDView *script = (AIScriptBDView *)script_;
  AIScriptBDView *source_script;
  AIStateBDView *state;
  AIStateBDView *source_state;
  AICondBDView *condition;
  u32 level_bits;
  i32 i;

  if (script != NULL && script->derived_from != NULL &&
      (script->flags & 2) != 0) {
    level_bits = script->flags >> 2;
    source_script = (AIScriptBDView *)AIScriptFind(
        sys, script->derived_from, 0, level_bits & 1, ~level_bits & 1);
    if (source_script != NULL) {
      if (source_script != script) {
        if ((source_script->flags & 2) != 0) {
          return 0;
        }
        source_state = (AIStateBDView *)NuListGetHead(&source_script->states);
        while (source_state != NULL) {
          state = (AIStateBDView *)NuListGetHead(&script->states);
          while (state != NULL) {
            if (NuStrICmp(source_state->name, state->name) == 0) {
              break;
            }
            state = (AIStateBDView *)NuListGetNext(&script->states,
                                                   &state->list_node);
          }
          if (state == NULL) {
            AISTATE *copy;
            copy = FUN_006a2a60(buffer, (AISTATE *)source_state, end_buffer);
            if (copy != NULL) {
              NuListAppendUnk006d40f0(&script->states, &copy->list_node);
            }
          }
          source_state = (AIStateBDView *)NuListGetNext(
              &source_script->states, &source_state->list_node);
        }

        for (i = 0; i < 4; i++) {
          if (source_script->params[i].name != NULL &&
              script->params[i].name == NULL) {
            script->params[i].name = AIScriptCopyString(
                source_script->params[i].name, buffer, end_buffer);
            script->params[i].default_value =
                source_script->params[i].default_value;
          }
        }

        state = (AIStateBDView *)NuListGetHead(&script->states);
        while (state != NULL) {
          condition = (AICondBDView *)NuListGetHead(&state->conditions);
          while (condition != NULL) {
            condition->next_state =
                AIStateFind(condition->next_state_name, (AISCRIPT *)script);
            if (condition->next_state_name != NULL &&
                condition->next_state == NULL) {
              if (g_unk00ad4524 == 1) {
                FUN_006a10b0((i32)condition->next_state_name, script->name,
                             (i32)state->name);
              } else {
                FUN_006a10a0((i32)condition->next_state_name, script->name,
                             (i32)state->name);
              }
            }
            condition = (AICondBDView *)NuListGetNext(&state->conditions,
                                                      &condition->list_node);
          }
          state = (AIStateBDView *)NuListGetNext(&script->states,
                                                 &state->list_node);
        }
      }
    } else if (g_unk00ad4524 == 1) {
      FUN_006a10b0(script->name, script->derived_from);
    } else {
      FUN_006a10a0(script->name, script->derived_from);
    }
    script->flags &= ~2u;
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);

struct AIInitCondition;
struct AIInitConditionDef {
  u8 pad0[8];
  void *(*init_fn)(AISYS_s *sys, void *argument, AISCRIPT *script);
};
struct AIInitCondition {
  NULISTLNK list_node;
  u8 pad8[0xc];
  void *argument;                 // 0x14
  void *initialized_argument;     // 0x18
  AIInitConditionDef *definition; // 0x1c
  u8 pad20[8];
  AIInitCondition *parameter_condition; // 0x28
};

// FUNCTION: LEGOBATMAN 0x006a2ee0
static void AIScriptFindRefScripts(AISYS_s *sys, AISCRIPT *script) {
  AIREFSCRIPT *ref;
  AIREFSCRIPT *next;
  AIInitCondition *condition;
  AISTATE *state;

  if (sys == NULL || !script) {
    return;
  }

  for (ref = (AIREFSCRIPT *)NuListGetHead(&script->ref_scripts); ref != NULL;
       ref = next) {
    next = (AIREFSCRIPT *)NuListGetNext(&script->ref_scripts, &ref->list_node);

    if (!(*((u8 *)sys + 0x1692) & 4) || ref->script == NULL) {
      ref->script = AIScriptFind(sys, ref->name, 1, ref->check_level_scripts,
                                 ref->check_global_scripts);
    }

    if (ref->script != NULL && ref->script != script) {
      ref->return_state = AIStateFind(ref->return_state_name, script);
      if (ref->return_state == NULL && ref->return_state_name != NULL) {
        if (g_unk00ad4524 == 1) {
          AIDebugUnk006a10b0(ref->return_state_name, script->name);
        } else {
          AIDebugUnk006a10a0(ref->return_state_name, script->name);
        }
      }

      condition = (AIInitCondition *)NuListGetHead(&ref->conditions);
      while (condition != NULL) {
        if (condition->definition->init_fn != NULL) {
          condition->initialized_argument = (*condition->definition->init_fn)(
              sys, condition->argument, script);
        }
        condition = (AIInitCondition *)NuListGetNext(&ref->conditions,
                                                     &condition->list_node);
      }
    } else {
      NuListRemove(&script->ref_scripts, &ref->list_node);
    }
  }

  state = (AISTATE *)NuListGetHead(&script->states);
  while (state != NULL) {
    ref = (AIREFSCRIPT *)NuListGetHead(&state->ref_scripts);
    while (ref != NULL) {
      next = (AIREFSCRIPT *)NuListGetNext(&state->ref_scripts, &ref->list_node);

      if (!(*((u8 *)sys + 0x1692) & 4) || ref->script == NULL) {
        ref->script = AIScriptFind(sys, ref->name, 1, ref->check_level_scripts,
                                   ref->check_global_scripts);
      }

      if (ref->script == NULL || ref->script == script) {
        NuListRemove(&script->ref_scripts, &ref->list_node);
      }

      ref->return_state = AIStateFind(ref->return_state_name, script);
      if (ref->return_state == NULL && ref->return_state_name != NULL) {
        if (g_unk00ad4524 == 1) {
          AIDebugUnk006a10b0(ref->return_state_name, script->name, state->name);
        } else {
          AIDebugUnk006a10a0(ref->return_state_name, script->name, state->name);
        }
      }

      condition = (AIInitCondition *)NuListGetHead(&ref->conditions);
      while (condition != NULL) {
        if (condition->definition->init_fn != NULL) {
          condition->initialized_argument = (*condition->definition->init_fn)(
              sys, condition->argument, script);
        }
        condition = (AIInitCondition *)NuListGetNext(&ref->conditions,
                                                     &condition->list_node);
      }

      ref = next;
    }

    state = (AISTATE *)NuListGetNext(&script->states, &state->list_node);
  }
}

// FUNCTION: LEGOBATMAN 0x006a3140
void AIScriptInitConditions(AISYS_s *sys) {
  AISCRIPT *script;
  AISTATE *state;
  AIInitCondition *condition;
  AIInitCondition *parameter_condition;

  NuListGetHead(&global_aiscripts);

  if (sys != NULL) {
    script = (AISCRIPT *)NuListGetHead(&sys->scripts);

    while (script != NULL) {
      state = (AISTATE *)NuListGetHead(&script->states);

      while (state != NULL) {
        condition = (AIInitCondition *)NuListGetHead(&state->conditions);

        while (condition != NULL) {
          if (condition->definition->init_fn != NULL) {
            condition->initialized_argument = (*condition->definition->init_fn)(
                sys, condition->argument, script);
          }

          parameter_condition = condition->parameter_condition;
          if (parameter_condition != NULL &&
              parameter_condition->definition != NULL &&
              parameter_condition->definition->init_fn != NULL) {
            condition->parameter_condition->initialized_argument =
                (*parameter_condition->definition->init_fn)(
                    sys, parameter_condition->argument, script);
          }

          condition = (AIInitCondition *)NuListGetNext(&state->conditions,
                                                       &condition->list_node);
        }

        state = (AISTATE *)NuListGetNext(&script->states, &state->list_node);
      }

      script->base_state = AIStateFind("Base", script);

      AIScriptFindRefScripts(sys, script);

      script = (AISCRIPT *)NuListGetNext(&sys->scripts, &script->list_node);
    }
  }

  script = (AISCRIPT *)NuListGetHead(&global_aiscripts);

  while (script != NULL) {
    state = (AISTATE *)NuListGetHead(&script->states);

    while (state != NULL) {
      condition = (AIInitCondition *)NuListGetHead(&state->conditions);

      while (condition != NULL) {
        if (condition->definition->init_fn != NULL) {
          if (sys == NULL || !(*((u8 *)sys + 0x1692) & 4) ||
              condition->initialized_argument == NULL) {
            condition->initialized_argument = (*condition->definition->init_fn)(
                sys, condition->argument, script);
          }
        }

        condition = (AIInitCondition *)NuListGetNext(&state->conditions,
                                                     &condition->list_node);
      }

      state = (AISTATE *)NuListGetNext(&script->states, &state->list_node);
    }

    script->base_state = AIStateFind("Base", script);

    AIScriptFindRefScripts(sys, script);

    script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
  }
}

// FUNCTION: LEGOBATMAN 0x006a3300
void AIScriptForceParamReEval(AISCRIPTPROCESS *processor) {
  i32 index;
  if (processor != NULL) {
    for (index = 0; index < 2; ++index) {
      processor->param_stack[index].is_first_time_state = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006a3320
void AIScriptRelinkGlobal(AISCRIPT **ref) {
  AISCRIPT *script = (AISCRIPT *)NuListGetHead(&global_aiscripts);
  while (script != NULL) {
    if (NuStrICmp((*ref)->name, script->name) == 0) {
      *ref = script;
      return;
    }
    script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
  }
}
// FUNCTION: LEGOBATMAN 0x006a3380
f32 AIParamToFloat(AISCRIPTPROCESS *processor, char *param) {
  char *cursor;
  u32 i;

  if (param != NULL) {

    if (processor != NULL) {
      cursor = NuStrIStr(param, "param");

      if (cursor != NULL) {
        i = NuAToI(cursor);

        if (i <= 3) {
          return processor->params[i];
        }
      } else if (processor->script != NULL) {
        for (int i = 0; i < 4; i++) {
          if (processor->script->params[i].name != NULL &&
              NuStrICmp(processor->script->params[i].name, param) == 0) {
            return processor->params[i];
          }
        }
      }
    }

    return NuAToF(param);
  }

  return 0.0f;
}

typedef i32 nurdpgetvarfn(char *expr, f32 *float_out, i32 *int_out);

// GLOBAL: LEGOBATMAN 0x00ad4540
extern AISCRIPTPROCESS *AiEvalExpressionProcessor;
// GLOBAL: LEGOBATMAN 0x00ad453c
extern AIPACKET_s *AiEvalExpressionPacket;

i32 AiEvalExpressionNameLoopup(char *expr, f32 *float_out, i32 *int_out);
f32 NuRDPFVar(char *input, nurdpgetvarfn *get_var_fn);

// FUNCTION: LEGOBATMAN 0x006a3400
i32 AiEvalExpressionNameLoopup(char *expr, f32 *float_out, i32 *int_out) {
  f32 value;
  i32 got_value;

  got_value = 0;
  value = 0.0f;
  if (NuStrICmp(expr, "Rand") == 0) {
    got_value = 1;
    value = NuRandFloat();
  } else if (NuStrICmp(expr, "false") == 0) {
    got_value = 1;
    value = 0.0f;
  } else if (NuStrICmp(expr, "true") == 0) {
    got_value = 1;
    value = 1.0f;
  } else if (NuStrICmp(expr, "max") == 0) {
    got_value = 1;
    value = FLT_MAX;
  }
  if (got_value == 0) {
    if (g_unk00ad6928 != 0) {
      got_value = ((AiGameParamToFloatFn *)g_unk00ad6928)(
          AiEvalExpressionPacket, AiEvalExpressionProcessor, expr, &value);
    }
    if (got_value == 0) {
      value = AIParamToFloat(AiEvalExpressionProcessor, expr);
    }
  }
  if (float_out != NULL) {
    *float_out = value;
  }
  if (int_out != NULL) {
    *int_out = (i32)value;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006a34d0
f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS *processor,
                     char *param) {
  char *cursor;
  f32 result;
  i32 is_number;

  is_number = 1;
  cursor = param;

  do {
    if (*cursor == '\0') {
      break;
    }

    // The original accepts signed character values from -45 through '9',
    // except '/'; this is its numeric fast path, not a digit-only test.
    if (*cursor < -45 || *cursor > '9' || *cursor == '/') {
      is_number = 0;
      break;
    }

    cursor++;
  } while (true);

  if (is_number) {
    return NuAToF(param);
  }

  AiEvalExpressionProcessor = processor;
  AiEvalExpressionPacket = packet;

  result = NuRDPFVar(param, AiEvalExpressionNameLoopup);

  AiEvalExpressionProcessor = 0;

  return result;
}

struct APICHARSYS_s {
  u8 pad0[8];
  u16 model_id_capacity; // 0x08
};

// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;

struct OverrideAnimPacket_s {
  u8 pad0[0x126];
  i16 animation_override_from; // 0x126
  i16 animation_override_to;   // 0x128
};

struct OverrideAnimOwner_s {
  u8 pad0[0x54];
  void *character_data; // 0x54
};

i32 FindAnimIX(void *character_data, char *name);

// from saga gameapi/ai/aisys/aisys.cpp
AISTATE *AIStateFind(char *name, AISCRIPT *script);

struct AIUnk6a3a20Inner {
  char pad0[0x7c];
  i32 base;
};
struct AIUnk6a3a20Mid {
  char pad0[8];
  AIUnk6a3a20Inner *inner;
};
struct AIUnk6a3a20Sys {
  char pad0[0x21c];
  AIUnk6a3a20Mid *mid;
};
struct AIUnk6a3a20Obj {
  char pad0[0x124];
  i16 index;
};

struct Unk6a3880Pos {
  char pad0[0x5c];
  nuvec_s pos;
};
struct Unk6a3880Sys {
  char pad0[0x1698];
  Unk6a3880Pos *p1698;
  Unk6a3880Pos *p169c;
};
struct Unk6a3880Obj {
  char pad0[0xd0];
  Unk6a3880Pos *pd0;
};
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x006a3880
f32 AIUnk_DistToObjPos(Unk6a3880Sys *sys, void *unused, Unk6a3880Obj *obj) {
  f32 best = FLT_MAX;
  nuvec_s diff;
  if (obj != NULL && obj->pd0 != NULL) {
    if (sys != NULL) {
      if (sys->p1698)
        best = NuVecDistSqr(&sys->p1698->pos, &obj->pd0->pos, &diff);
      if (sys->p169c) {
        f32 d = NuVecDistSqr(&sys->p169c->pos, &obj->pd0->pos, &diff);
        if (d < best)
          best = d;
      }
      if (best != FLT_MAX)
        best = NuFsqrt(best);
    }
  }
  return best;
}

// FUNCTION: LEGOBATMAN 0x006a3950
f32 AIUnk_DistXZToObjPos(Unk6a3880Sys *sys, void *unused, Unk6a3880Obj *obj) {
  f32 best = FLT_MAX;
  nuvec_s diff;
  if (obj != NULL && obj->pd0 != NULL && sys != NULL) {
    if (sys->p1698 != NULL) {
      best = NuVecXZDistSqr(&sys->p1698->pos, &obj->pd0->pos, &diff);
    }
    if (sys->p169c != NULL) {
      f32 second = NuVecXZDistSqr(&sys->p169c->pos, &obj->pd0->pos, &diff);
      best = second < best ? second : best;
    }
    if (best != FLT_MAX) {
      best = NuFsqrt(best);
    }
  }
  return best;
}

// FUNCTION: LEGOBATMAN 0x006a3a20
f32 AIUnk_IsIndexCurrent(AIUnk6a3a20Sys *sys, void *unused, AIUnk6a3a20Obj *obj,
                         void *unused2, i32 value) {
  if (obj && value && sys) {
    if (obj->index == (value - sys->mid->inner->base) / 92)
      return 1.0f;
  }
  return 0.0f;
}

struct AIUnk6a4260Obj {
  char pad0[0x10];
  nuvec_s pos;
};
struct AIUnk6a4260Creature {
  char pad0[0x5c];
  nuvec_s pos;
};
struct AIUnk6a4260Sys {
  char pad0[0x1698];
  AIUnk6a4260Creature *creature;
};
struct AIUnk6a4260Packet {
  char pad0[0xa8];
  AIUnk6a4260Obj *target;
};
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

struct AIUnk6a3ad0Player {
  char pad0[4];
  AIUnk6a3a20Obj *obj;
};
struct AIUnk6a3ad0Sys {
  char pad0[0x21c];
  AIUnk6a3a20Mid *mid;
  char pad220[0x1698 - 0x220];
  AIUnk6a3ad0Player *player0;
  AIUnk6a3ad0Player *player1;
};

// FUNCTION: LEGOBATMAN 0x006a3a70
f32 AIUnk_IsIndexCurrentPlayer(AIUnk6a3ad0Sys *sys, void *unused, void *unused1,
                               void *unused2, i32 value) {
  if (sys && sys->player0 && value) {
    if (sys->player0->obj->index == (value - sys->mid->inner->base) / 92)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3ad0
f32 AIUnk_IsIndexCurrentEither(AIUnk6a3ad0Sys *sys, void *unused, void *unused1,
                               void *unused2, i32 value) {
  if (sys && value) {
    if (sys->player0) {
      if (sys->player0->obj->index == (value - sys->mid->inner->base) / 92) {
        return 1.0f;
      }
    }
    if (sys->player1) {
      if (sys->player1->obj->index == (value - sys->mid->inner->base) / 92) {
        return 1.0f;
      }
    }
  }
  return 0.0f;
}

struct AiSlotOwner {
  char pad0[0x244];
  char *base;
};
struct AiSlot {
  char pad0[0x38];
  AiSlotOwner *owner;
};
struct AiMaskHolder {
  char pad0[0x278];
  __int64 mask;
};
struct AiMaskCtx {
  char pad0[0x1698];
  AiMaskHolder *h1;
  AiMaskHolder *h2;
};
struct AiSlotSrc {
  char pad0[0xa4];
  AiSlot *slot;
};

// FUNCTION: LEGOBATMAN 0x006a3c90
f32 Condition_EitherPlayerInTriggerArea(AiMaskCtx *ctx, AiSlotSrc *src, int a2,
                                        int a3, AiSlot *slot) {
  if (ctx != 0) {
    if (slot == 0) {
      slot = src->slot;
      if (slot == 0) {
        return 0.0f;
      }
    }
    if (ctx->h1 != 0 && slot->owner != 0 &&
        ((__int64)(1 << (((char *)slot - slot->owner->base) >> 6)) &
         ctx->h1->mask) != 0) {
      return 1.0f;
    }
    if (ctx->h2 != 0 && slot->owner != 0 &&
        ((__int64)(1 << (((char *)slot - slot->owner->base) >> 6)) &
         ctx->h2->mask) != 0) {
      return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a4260
f32 AIUnk_DistToTarget(AIUnk6a4260Sys *sys, AIUnk6a4260Packet *packet,
                       i32 enabled, void *unused, AIUnk6a4260Obj *target) {
  if (enabled && sys && sys->creature) {
    if (target == NULL) {
      target = packet->target;
      if (target == NULL)
        return FLT_MAX;
    }
    nuvec_s d;
    return NuVecDist(&sys->creature->pos, &target->pos, &d);
  }
  return FLT_MAX;
}

struct Unk6a42c0Pos {
  char pad0[0x5c];
  nuvec_s pos;
};
struct Unk6a42c0Target {
  char pad0[0x10];
  nuvec_s pos;
};
struct Unk6a42c0Sys {
  char pad0[0x1698];
  Unk6a42c0Pos *p1698;
  Unk6a42c0Pos *p169c;
};
struct Unk6a42c0Packet {
  char pad0[0xa8];
  Unk6a42c0Target *target;
};
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x006a42c0
f32 AIUnk_DistToTargets(Unk6a42c0Sys *sys, Unk6a42c0Packet *packet, i32 enabled,
                        void *unused, Unk6a42c0Target *target) {
  f32 best = FLT_MAX;
  nuvec_s diff;
  if (enabled) {
    if (sys) {
      if (target == NULL) {
        target = packet->target;
        if (target == NULL)
          goto done;
      }
      if (sys->p1698)
        best = NuVecDistSqr(&sys->p1698->pos, &target->pos, &diff);
      if (sys->p169c) {
        f32 d = NuVecDistSqr(&sys->p169c->pos, &target->pos, &diff);
        if (d < best)
          best = d;
      }
    done:
      if (best != FLT_MAX)
        best = NuFsqrt(best);
    }
  }
  return best;
}

// FUNCTION: LEGOBATMAN 0x006a4470
i32 Action_SetState(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  if (flags != 0 && argc != 0) {
    process->next_state = AIStateFind(args[0], process->script);
    process->unknown_flag_4 = 0;
    for (i32 i = 1; i < argc; i++) {
      if (NuStrICmp(args[i], "KeepBlockedMessages") == 0)
        process->unknown_flag_4 = 1;
    }
    if (process->next_state == NULL) {
      if (g_unk00ad4524 == 1)
        AIDebugUnk006a10b0(args[0], process->script->name,
                           process->state->name);
      else
        AIDebugUnk006a10a0(args[0], process->script->name,
                           process->state->name);
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ad6930
extern f32 (*GetViewRangeFn)(i32 model_id);
// GLOBAL: LEGOBATMAN 0x00ad6934
extern f32 (*GetHearDistanceFn)(i32 model_id);
// GLOBAL: LEGOBATMAN 0x00ad6938
extern f32 (*GetMaxViewHeightFn)(i32 model_id);
// GLOBAL: LEGOBATMAN 0x00ad693c
extern f32 (*GetMinViewHeightFn)(i32 model_id);

static i32 AiAngDiff(i32 a, i32 b) {
  i32 difference = (a - b) & 0xffff;
  if (difference >= 0x8000) {
    difference -= 0x10000;
  }
  return difference;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a4a90
i32 IsFacingTarget(NUVEC *target, NUVEC *origin, i32 facing, i32 degrees) {
  NUVEC direction;
  i32 half_angle = (degrees << 15) / 360;
  i32 difference;
  NuVecSub(&direction, target, origin);
  difference = AiAngDiff(NuAtan2D(direction.x, direction.z), facing);
  return abs(difference) < half_angle;
}

// FUNCTION: LEGOBATMAN 0x006a52b0
i32 Action_SetViewDistance(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  Unk_AIPacketObj *object = packet->pd0;
  if (packet->origin_index != 0xff)
    object->viewdistance = sys->creatures[packet->origin_index].view_distance;
  else if (GetViewRangeFn != NULL)
    packet->pd0->viewdistance =
        GetViewRangeFn(object->character_model->model_id);
  else
    object->viewdistance = 1.0f;
  if (argc != 0 && NuStrICmp(args[0], "default") != 0)
    packet->pd0->viewdistance = AIParamToFloatEx(packet, process, args[0]);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5380
i32 Action_SetMinViewHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  Unk_AIPacketObj *object = packet->pd0;
  if (packet->origin_index != 0xff)
    object->minviewheight =
        sys->creatures[packet->origin_index].min_view_height;
  else if (GetMinViewHeightFn != NULL)
    packet->pd0->minviewheight =
        GetMinViewHeightFn(object->character_model->model_id);
  else
    object->minviewheight = 1.0f;
  if (argc != 0 && NuStrICmp(args[0], "default") != 0)
    packet->pd0->minviewheight = AIParamToFloatEx(packet, process, args[0]);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5450
i32 Action_SetMaxViewHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  Unk_AIPacketObj *object = packet->pd0;
  if (packet->origin_index != 0xff)
    object->maxviewheight =
        sys->creatures[packet->origin_index].max_view_height;
  else if (GetMaxViewHeightFn != NULL)
    packet->pd0->maxviewheight =
        GetMaxViewHeightFn(object->character_model->model_id);
  else
    object->maxviewheight = 1.0f;
  if (argc != 0 && NuStrICmp(args[0], "default") != 0)
    packet->pd0->maxviewheight = AIParamToFloatEx(packet, process, args[0]);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5520
i32 Action_SetHearDistance(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  Unk_AIPacketObj *object = packet->pd0;
  if (packet->origin_index != 0xff)
    object->heardistance = sys->creatures[packet->origin_index].hear_distance;
  else if (GetHearDistanceFn != NULL)
    packet->pd0->heardistance =
        GetHearDistanceFn(object->character_model->model_id);
  else
    object->heardistance = 1.0f;
  if (argc != 0 && NuStrICmp(args[0], "default") != 0)
    packet->pd0->heardistance = AIParamToFloatEx(packet, process, args[0]);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ad6960
extern nuvec_s *(*GetAICreatureOriginFn)(AISYS_s *sys, AIPACKET_s *packet);

// FUNCTION: LEGOBATMAN 0x006a57a0
i32 Action_ResetToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet == NULL || sys == NULL)
    return 1;
  nuvec_s *(*fn)(AISYS_s *, AIPACKET_s *) = GetAICreatureOriginFn;
  nuvec_s *origin = fn != NULL ? fn(sys, packet) : NULL;
  if (origin != NULL) {
    packet->pd0->pos5c = *origin;
  } else if (packet->pd0 != NULL && (packet->pd0->flags1f8 & 0x400) &&
             packet->origin_index != 0xff) {
    packet->pd0->pos5c = sys->creatures[packet->origin_index].pos;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5b00
i32 Action_SetReturnToState(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  AISTATE *state = NULL;
  if (flags == 0 || process == NULL)
    return 1;
  if (process->state != NULL)
    state = process->state;
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "state");
    if (value != NULL) {
      state = AIStateFind(value + 6, process->script);
      if (state == NULL) {
        if (g_unk00ad4524 == 0)
          AIDebugUnk006a10a0(args[0], process->script->name,
                             process->state->name);
        else
          AIDebugUnk006a10b0(args[0], process->script->name,
                             process->state->name);
      }
    }
  }
  process->return_to_state = state;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5660
i32 Action_OverrideAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  i16 from = -1;
  i16 to = -1;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL ||
      flags == 0)
    return 1;

  for (i32 index = 0; index < argc; ++index) {
    if (NuStrICmp(args[index], "from=All") == 0) {
      from = (i16)apicharsys->model_id_capacity;
      continue;
    }
    char *value = NuStrIStr(args[index], "from=");
    if (value != NULL) {
      from = (i16)FindAnimIX(
          ((OverrideAnimOwner_s *)packet->pd0)->character_data, value + 5);
      continue;
    }
    value = NuStrIStr(args[index], "to=");
    if (value != NULL) {
      to = (i16)FindAnimIX(((OverrideAnimOwner_s *)packet->pd0)->character_data,
                           value + 3);
      continue;
    }
    if (process != NULL)
      process->action_timer = AIParamToFloatEx(packet, process, args[0]);
  }

  if (to == -1)
    from = -1;
  ((OverrideAnimPacket_s *)packet)->animation_override_from = from;
  ((OverrideAnimPacket_s *)packet)->animation_override_to = to;
  return 1;
}

// Generic AI script conditions (saga aisys.cpp), reached through the
// condition keyword table.

// FUNCTION: LEGOBATMAN 0x006a3540
f32 Condition_Timer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char *str, void *argument) {
  return process->script_timer;
}

// FUNCTION: LEGOBATMAN 0x006a3550
f32 Condition_Random(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char *str, void *argument) {
  return NuRandFloat();
}

// FUNCTION: LEGOBATMAN 0x006a3560
void *Condition_AlwaysTrueInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  f32 value = 1.0f;
  if (arg != NULL && NuStrLen(arg) != 0)
    value = NuAToF(arg);
  return *(void **)&value;
}

// FUNCTION: LEGOBATMAN 0x006a35a0
f32 Condition_AlwaysTrue(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  f32 value;
  *(void **)&value = argument;
  return value;
}

// FUNCTION: LEGOBATMAN 0x006a35b0
f32 Condition_LocatorRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    u8 *locator = (u8 *)argument;
    if (locator == NULL)
      locator = (u8 *)process->locator;
    // 0x10: the locator position.
    if (locator != NULL) {
      nuvec_s d;
      return NuVecDist(&packet->pos14c, (nuvec_s *)(locator + 0x10), &d);
    }
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a3600
f32 Condition_LocatorRangeXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    u8 *locator = (u8 *)argument;
    if (locator == NULL)
      locator = (u8 *)process->locator;
    if (locator != NULL) {
      nuvec_s d;
      return NuVecXZDist(&packet->pos14c, (nuvec_s *)(locator + 0x10), &d);
    }
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a3650
f32 Condition_LocatorRangeY(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    u8 *locator = (u8 *)argument;
    if (locator == NULL)
      locator = (u8 *)process->locator;
    // 0x14: the locator position's y.
    if (locator != NULL)
      return packet->pd0->pos5c.y - *(f32 *)(locator + 0x14);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3690
f32 Condition_GotLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  // 0xa8: the process's current locator.
  if (process->locator != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a36b0
f32 Condition_GotLocatorSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  // 0xac: the process's current locator set.
  if (process->locator_set != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a36d0
f32 Condition_OnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char *str, void *argument) {
  // 0x166 bit 0: on path.
  if (packet != NULL && (((u8 *)packet)[0x166] & 1))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a36f0
f32 Condition_PlayerOnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  // 0x1698: player 1; its +4 is its AI packet.
  u8 *player_1 = *(u8 **)((u8 *)sys + 0x1698);
  if (player_1 != NULL && ((*(u8 **)(player_1 + 4))[0x166] & 1))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3710
f32 Condition_OpponentOnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL) {
    u8 *ai = (u8 *)packet->pe4->ai;
    if (ai != NULL && (ai[0x166] & 1))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3740
f32 Condition_TimeOffPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL)
    return *(f32 *)((u8 *)packet + 0x210);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3760
f32 Condition_CurrentLocatorIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && process->locator == argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3780
f32 Condition_InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL) {
    AiMaskHolder *object = (AiMaskHolder *)packet->pd0;
    if (object != NULL) {
      AIAREA_s *area = (AIAREA_s *)argument;
      if (area == NULL)
        area = process->unknown_a0;
      if (area != NULL && area->owner != NULL) {
        i32 index = area - (AIAREA_s *)((AiSlotOwner *)area->owner)->base;
        __int64 mask = (i32)(1u << index);
        if (object->mask & mask)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a37e0
f32 Condition_PlayerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
    // 0x1698: player 1.
    Unk_AIPacketObj *player = *(Unk_AIPacketObj **)((u8 *)sys + 0x1698);
    if (player != NULL) {
      nuvec_s d;
      return NuVecDist(&player->pos5c, &packet->pd0->pos5c, &d);
    }
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a3830
f32 Condition_Player2Range(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
    // 0x169c: player 2.
    Unk_AIPacketObj *player = *(Unk_AIPacketObj **)((u8 *)sys + 0x169c);
    if (player != NULL) {
      nuvec_s d;
      return NuVecDist(&player->pos5c, &packet->pd0->pos5c, &d);
    }
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a3b60
f32 Condition_NodeRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL && argument != NULL) {
    nuvec_s d;
    // 0x4: the node's position.
    return NuVecDist((nuvec_s *)((u8 *)argument + 4), &packet->pd0->pos5c, &d);
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a3ba0
f32 Condition_GotTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  // 0xa4: the process's current trigger area.
  if (process->unknown_a0 != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3bc0
f32 Condition_Player1InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  // 0x1698: player 1; 0x244: the trigger areas.
  if (sys != NULL && ((AiMaskCtx *)sys)->h1 != NULL &&
      *(void **)((u8 *)sys + 0x244) != NULL) {
    AiMaskHolder *object = ((AiMaskCtx *)sys)->h1;
    AIAREA_s *area = (AIAREA_s *)argument;
    if (area == NULL)
      area = process->unknown_a0;
    if (area != NULL && area->owner != NULL) {
      i32 index = area - (AIAREA_s *)((AiSlotOwner *)area->owner)->base;
      __int64 mask = (i32)(1u << index);
      if (object->mask & mask)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3c30
f32 Condition_Player2InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (sys != NULL) {
    // 0x169c: player 2.
    AiMaskHolder *object = ((AiMaskCtx *)sys)->h2;
    if (object != NULL) {
      AIAREA_s *area = (AIAREA_s *)argument;
      if (area == NULL)
        area = process->unknown_a0;
      if (area != NULL && area->owner != NULL) {
        i32 index = area - (AIAREA_s *)((AiSlotOwner *)area->owner)->base;
        __int64 mask = (i32)(1u << index);
        if (object->mask & mask)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3d30
f32 Condition_BaddyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  u8 *area = (u8 *)argument;
  if (area == NULL)
    area = (u8 *)process->unknown_a0;
  // 0x2a: area runtime flags.
  if (area != NULL && (area[0x2a] & 4))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3d60
f32 Condition_GoodyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  u8 *area = (u8 *)argument;
  if (area == NULL)
    area = (u8 *)process->unknown_a0;
  if (area != NULL && (area[0x2a] & 2))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3d90
f32 Condition_OpponentInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  if (packet != NULL && packet->pe4 != NULL && packet->pd0 != NULL) {
    AiMaskHolder *object = (AiMaskHolder *)packet->pe4;
    AIAREA_s *area = (AIAREA_s *)argument;
    if (area == NULL)
      area = process->unknown_a0;
    if (area != NULL && area->owner != NULL) {
      i32 index = area - (AIAREA_s *)((AiSlotOwner *)area->owner)->base;
      __int64 mask = (i32)(1u << index);
      if (object->mask & mask)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3e00
f32 Condition_GotOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3e20
f32 FUN_006a3e20(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL && packet->got_opponent)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3e50
f32 Condition_OpponentOnSamePath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (packet == NULL || packet->pe4 == NULL || packet->path_set == NULL)
    return 0.0f;
  Unk_AIPacketObj *opponent = packet->pe4;
  if (opponent->ai != NULL &&
      packet->path_set == ((AIPACKET_s *)opponent->ai)->path_set)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3e90
f32 Condition_OpponentRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL)
    return *(f32 *)((char *)packet + 0xe8);
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a3eb0
f32 Condition_NearestOpponentRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (packet != NULL && packet->pd4 != NULL)
    return *(f32 *)((char *)packet + 0xd8);
  return FLT_MAX;
}

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x006a3ed0
f32 Condition_YawToOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL) {
    nuvec_s difference;
    difference.x = packet->pe4->pos5c.x - packet->pd0->pos5c.x;
    difference.z = packet->pe4->pos5c.z - packet->pd0->pos5c.z;
    // difference.y is left unwritten before this in-place rotation.
    NuVecRotateY(&difference, &difference,
                 -*(u16 *)((char *)packet->pd0 + 0x246));
    return (f64)NuAtan2D(difference.x, difference.z) * (360.0 / 65536.0);
  }
  return -180.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3f60
f32 Condition_OpponentBelow(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL &&
      (f64)packet->pe4->pos5c.y < (f64)packet->pd0->pos5c.y - (f64)0.1f)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a3fa0
f32 Condition_OriginRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL) {
    nuvec_s *origin = GetAICreatureOriginFn != NULL
                          ? GetAICreatureOriginFn(sys, packet)
                          : NULL;
    if (origin != NULL)
      return NuVecDist(&packet->pos14c, origin, NULL);
    if (sys != NULL && packet->origin_index != 0xff) {
      AICREATURE_s *creature = &sys->creatures[packet->origin_index];
      return NuVecDist(&packet->pos14c, &creature->pos, NULL);
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a4000
f32 Condition_OriginRangeXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL) {
    nuvec_s *origin = GetAICreatureOriginFn != NULL
                          ? GetAICreatureOriginFn(sys, packet)
                          : NULL;
    if (origin != NULL)
      return NuVecXZDist(&packet->pos14c, origin, NULL);
    if (sys != NULL && packet->origin_index != 0xff) {
      AICREATURE_s *creature = &sys->creatures[packet->origin_index];
      return NuVecXZDist(&packet->pos14c, &creature->pos, NULL);
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a4060
f32 Condition_OpponentToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL) {
    if (GetAICreatureOriginFn != NULL) {
      nuvec_s *origin = GetAICreatureOriginFn(sys, packet);
      if (origin != NULL)
        return NuVecDist(&packet->pe4->pos5c, origin, NULL);
    }
    if (sys != NULL && packet->origin_index != 0xff) {
      AICREATURE_s *creature = &sys->creatures[packet->origin_index];
      return NuVecDist(&packet->pe4->pos5c, &creature->pos, NULL);
    }
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a40f0
f32 Condition_PlayerToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && sys != NULL && ((Unk6a42c0Sys *)sys)->p1698 != NULL) {
    nuvec_s *origin;
    if (GetAICreatureOriginFn != NULL &&
        (origin = GetAICreatureOriginFn(sys, packet)) != NULL)
      return NuVecDist(&((Unk6a42c0Sys *)sys)->p1698->pos, origin, NULL);
    if (packet->origin_index != 0xff) {
      AICREATURE_s *creature = &sys->creatures[packet->origin_index];
      return NuVecDist(&((Unk6a42c0Sys *)sys)->p1698->pos, &creature->pos,
                       NULL);
    }
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a4180
f32 Condition_OpponentToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL) {
    u8 *locator = (u8 *)argument;
    if (locator == NULL)
      locator = (u8 *)process->locator;
    // 0x10: the locator position.
    if (locator != NULL) {
      nuvec_s d;
      return NuVecDist(&packet->pe4->pos5c, (nuvec_s *)(locator + 0x10), &d);
    }
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a41d0
f32 Condition_OpponentToLocatorXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (packet != NULL && packet->pe4 != NULL) {
    u8 *locator = (u8 *)argument;
    if (locator == NULL)
      locator = (u8 *)process->locator;
    if (locator != NULL) {
      nuvec_s d;
      return NuVecXZDist(&packet->pe4->pos5c, (nuvec_s *)(locator + 0x10), &d);
    }
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a4220
f32 Condition_OpponentToLocatorY(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (packet != NULL && packet->pe4 != NULL) {
    u8 *locator = (u8 *)argument;
    if (locator == NULL)
      locator = (u8 *)process->locator;
    if (locator != NULL)
      return packet->pe4->pos5c.y - *(f32 *)(locator + 0x14);
  }
  return FLT_MAX;
}

// FUNCTION: LEGOBATMAN 0x006a4390
f32 Condition_PathBlocked(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  // 0x1f0 bit 22: path blocked.
  if (packet != NULL && (*(u32 *)((u8 *)packet + 0x1f0) & 0x400000))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a43b0
f32 Condition_InterruptID(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  // 0xb9: interrupt id.
  if (process != NULL)
    return ((u8 *)process)[0xb9];
  return -1.0f;
}

// FUNCTION: LEGOBATMAN 0x006a43d0
void *Condition_IAmInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x006a43f0
f32 Condition_IAm(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    if (packet->pd0 == argument)
      return 1.0f;
    Unk_GameObject54 *character = packet->pd0->character;
    if (character != NULL && character->file != NULL &&
        NuStrICmp(character->file, str) == 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a4430
f32 Condition_StuckTime(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL)
    return *(f32 *)((u8 *)packet->pd0 + 0x1d8);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006a4450
f32 Condition_Param(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char *str, void *argument) {
  return AIParamToFloatEx(packet, process, str);
}

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a4530
i32 Action_ResetTimer(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 is_first_time, f32 time) {
  f32 minimum = 0.0f;
  f32 maximum = 0.0f;
  f32 exact = 0.0f;
  f64 first_term;
  f32 random;
  char *value;
  i32 i;
  if (is_first_time == 0) {
    return 1;
  }
  for (i = 0; i < param_count; i++) {
    value = NuStrIStr(params[i], "mintime");
    if (value != NULL) {
      minimum = AIParamToFloatEx(packet, processor, value + 8);
    } else if ((value = NuStrIStr(params[i], "maxtime")) != NULL) {
      maximum = AIParamToFloatEx(packet, processor, value + 8);
    } else if ((value = NuStrIStr(params[i], "time")) != NULL) {
      exact = AIParamToFloatEx(packet, processor, value + 5);
    }
  }
  if (minimum != 0.0f || maximum != 0.0f) {
    first_term = (1.0 - NuRandFloat()) * minimum;
    random = NuRandFloat();
    processor->script_timer = (f32)(random * maximum + first_term);
    return 1;
  }
  processor->script_timer = exact;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a4640
i32 Action_Idle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet,
                char **params, i32 param_count, i32 is_first_time,
                f32 elapsed) {
  f32 minimum;
  f32 maximum;
  i32 frames;
  i32 i;
  char *value;
  maximum = minimum = 0.0f;
  frames = 0;
  if (is_first_time != 0) {
    for (i = 0; i < param_count; i++) {
      value = NuStrIStr(params[i], "mintime");
      if (value != NULL) {
        value += NuStrLen("mintime") + 1;
        minimum = AIParamToFloatEx(packet, processor, value);
      } else if ((value = NuStrIStr(params[i], "maxtime")) != NULL) {
        value += NuStrLen("maxtime") + 1;
        maximum = AIParamToFloatEx(packet, processor, value);
      } else if ((value = NuStrIStr(params[i], "frames")) != NULL) {
        value += NuStrLen("frames") + 1;
        frames = (i32)AIParamToFloatEx(packet, processor, value);
      } else {
        processor->action_timer =
            AIParamToFloatEx(packet, processor, params[i]);
      }
    }
    if (frames != 0) {
      processor->action_data_1 =
          (u8)(frames < 0 ? 0 : (frames > 255 ? 255 : frames));
    } else if (processor->action_timer == 0.0f && maximum > minimum) {
      processor->action_timer = NuRandFloat() * (maximum - minimum) + minimum;
    }
  } else if (processor->action_data_1 != 0) {
    processor->action_data_1--;
    if (processor->action_data_1 == 0) {
      return 1;
    }
  } else if (processor->action_timer > 0.0f) {
    processor->action_timer -= elapsed;
    if (processor->action_timer <= 0.0f) {
      processor->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006a4840
i32 Action_SetCircleDirection(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **params,
                              i32 param_count, i32 first_time, f32 time) {
  if (packet == NULL || packet->pd0 == NULL)
    return 1;
  if (first_time != 0 && param_count != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if (NuStrICmp(params[i], "Clockwise") == 0) {
        packet->circle_clockwise = 1;
      } else if (NuStrICmp(params[i], "AntiClockwise") == 0) {
        packet->circle_clockwise = 0;
      } else if (NuStrICmp(params[i], "Reverse") == 0) {
        packet->circle_clockwise = !packet->circle_clockwise;
      } else if (NuStrICmp(params[i], "Random") == 0) {
        if (NuRandFloat() > 0.5f)
          packet->circle_clockwise = 1;
        else
          packet->circle_clockwise = 0;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a4940
i32 Action_FacePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 elapsed) {
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 index = 0; index < param_count; ++index) {
      char *value = NuStrIStr(params[index], "mintime");
      if (value != NULL)
        min_time = AIParamToFloatEx(packet, processor, value + 8);
      else if ((value = NuStrIStr(params[index], "maxtime")) != NULL)
        max_time = AIParamToFloatEx(packet, processor, value + 8);
      else
        processor->action_timer =
            AIParamToFloatEx(packet, processor, params[index]);
    }
    if (processor->action_timer == 0.0f && max_time > min_time)
      processor->action_timer =
          NuRandFloat() * (max_time - min_time) + min_time;
  }
  Unk_AIPacketObj *player = *(Unk_AIPacketObj **)((u8 *)sys + 0x1698);
  if (player != NULL)
    packet->look_target = &player->pos5c;
  if (processor->action_timer > 0.0f) {
    f32 remaining_time = processor->action_timer - elapsed;
    processor->action_timer = remaining_time;
    if (remaining_time <= 0.0f) {
      processor->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

f32 NuVecNorm(nuvec_s *dst, nuvec_s *src);
// annotated in batman/aiactions_unk.cpp (0x00ad6918)
extern i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

// FUNCTION: LEGOBATMAN 0x006a4b10
i32 Action_FaceOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                        AIPACKET_s *packet, char **params, i32 param_count,
                        i32 first_time, f32 elapsed) {
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 index = 0; index < param_count; ++index) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0)
        continue;
      char *value = NuStrIStr(params[index], "mintime");
      if (value != NULL)
        min_time = AIParamToFloatEx(packet, processor, value + 8);
      else if ((value = NuStrIStr(params[index], "maxtime")) != NULL)
        max_time = AIParamToFloatEx(packet, processor, value + 8);
      else if ((value = NuStrIStr(params[index], "faceoffset")) != NULL)
        processor->action_data_4 =
            AIParamToFloatEx(packet, processor, value + 11);
      else if (NuStrICmp(params[index], "nearest_opponent") == 0)
        processor->action_data_1 = 1;
      else
        processor->action_timer =
            AIParamToFloatEx(packet, processor, params[index]);
    }
    if (processor->action_timer == 0.0f && max_time > min_time)
      processor->action_timer =
          NuRandFloat() * (max_time - min_time) + min_time;
  }
  Unk_AIPacketObj *opponent =
      processor->action_data_1 != 0 ? packet->pd4 : packet->pe4;
  if (opponent != NULL && opponent->ai != NULL) {
    if (processor->action_data_4 == 0.0f) {
      packet->look_target = &opponent->pos5c;
    } else {
      nuvec_s direction;
      direction.x = opponent->pos5c.z - packet->pd0->pos5c.z;
      direction.z = packet->pd0->pos5c.x - opponent->pos5c.x;
      direction.y = 0.0f;
      NuVecNorm(&direction, &direction);
      processor->action_pos.x =
          opponent->pos5c.x + direction.x * processor->action_data_4;
      processor->action_pos.y = opponent->pos5c.y;
      processor->action_pos.z =
          opponent->pos5c.z + direction.z * processor->action_data_4;
      packet->look_target = (nuvec_s *)&processor->action_pos;
    }
  }
  if (processor->action_timer > 0.0f) {
    f32 remaining_time = processor->action_timer - elapsed;
    processor->action_timer = remaining_time;
    if (remaining_time <= 0.0f) {
      processor->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006a4d50
i32 Action_IgnoreWallSplines(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  if (packet == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet + 0x1f0) |= 0x80;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet + 0x1f0) &= ~0x80;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a4e40
i32 Action_NoTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet->pd0 + 0x1fc) |= 0x20;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet->pd0 + 0x1fc) &= ~0x20;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a4ec0
i32 Action_NoLosCheck(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet->pd0 + 0x1fc) |= 0x400;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet->pd0 + 0x1fc) &= ~0x400;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a4f40
i32 Action_FlatTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet->pd0 + 0x1fc) |= 0x10;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet->pd0 + 0x1fc) &= ~0x10;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a4fc0
i32 Action_ShadowTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet->pd0 + 0x1fc) |= 0x8;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet->pd0 + 0x1fc) &= ~0x8;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5040
i32 Action_DontUseShadowTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet->pd0 + 0x1fc) |= 0x40;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet->pd0 + 0x1fc) &= ~0x40;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a50c0
i32 Action_DontPush(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet->pd0 + 0x1fc) |= 0x2;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet->pd0 + 0x1fc) &= ~0x2;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5140
i32 Action_CanSeeBehind(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet->pd0 + 0x1fc) |= 0x800;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet->pd0 + 0x1fc) &= ~0x800;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a51c0
i32 Action_RequiresLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  if (packet == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet + 0x1f0) |= 0x20000;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet + 0x1f0) &= ~0x20000;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a4dc0
i32 Action_CheckWallSplines(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet + 0x1f0) |= 0x100;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet + 0x1f0) &= ~0x100;
  }
  if (*(u32 *)((u8 *)packet + 0x1f0) & 0x100)
    *(u32 *)((u8 *)packet + 0x1f0) |= 0x80;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5230
i32 Action_SetFullPathSearch(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  *(u32 *)((u8 *)packet->pd0 + 0x1fc) &= ~0x80000;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet->pd0 + 0x1fc) |= 0x80000;
  }
  return 1;
}

// 0x1fc bit 17 of the packet object.
struct AIObjFlags1fc_s {
  u32 pad : 17;
  u32 ignore_antinodes : 1;
};

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a5820
i32 Action_SetIgnoreAntinodes(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  Unk_AIPacketObj *object = NULL;
  i32 i;
  i32 ignore = 1;
  char *value;

  if (flags != 0) {
    if (packet != NULL && packet->pd0 != NULL) {
      object = packet->pd0;
    }
    for (i = 0; i < argc; i++) {
      value = NuStrIStr(args[i], "character");
      if (value != NULL) {
        if (GetNamedAPIObjectFn != NULL) {
          object = GetNamedAPIObjectFn(sys, value + 10);
        }
      } else if (NuStrICmp("FALSE", args[0]) == 0) {
        // The original tests the first parameter, even on later iterations.
        ignore = 0;
      }
    }
    if (object != NULL) {
      ((AIObjFlags1fc_s *)((u8 *)object + 0x1fc))->ignore_antinodes = ignore;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a58d0
i32 Action_NoShadows(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  if (packet == NULL || flags == 0 || packet->pd0 == NULL)
    return 1;
  *(u32 *)((u8 *)packet->pd0 + 0x1f8) |= 0x2000;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      *(u32 *)((u8 *)packet->pd0 + 0x1f8) &= ~0x2000;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5950
i32 Action_SetParam(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                    AIPACKET_s *packet, char **params, i32 param_count,
                    i32 first_time, f32 elapsed) {
  i32 index;
  i32 i;
  char *value;
  u8 *creature;

  if (packet == NULL || processor == NULL || processor->script == NULL)
    return 1;
  if (packet->origin_index == 0xff)
    creature = NULL;
  else
    creature = (u8 *)&sys->creatures[packet->origin_index];
  for (i = 0; i < param_count - 1; i++) {
    for (index = 0; index < 4; index++) {
      if (NuStrICmp(params[i], processor->script->params[index].name) == 0) {
        if (NuStrICmp(params[i + 1], "default") == 0) {
          if (creature != NULL &&
              (*(i32 *)(creature + 0x4c) & (2LL << index)) != 0)
            processor->params[index] = ((f32 *)(creature + 0x64))[index];
          else
            processor->params[index] =
                processor->script->params[index].default_val;
        } else if ((value = NuStrIStr(params[i + 1], "inc=")) != NULL) {
          value += NuStrLen("inc=");
          processor->params[index] +=
              AIParamToFloatEx(packet, (AISCRIPTPROCESS *)packet, value);
        } else if ((value = NuStrIStr(params[i + 1], "dec=")) != NULL) {
          value += NuStrLen("dec=");
          processor->params[index] -=
              AIParamToFloatEx(packet, (AISCRIPTPROCESS *)packet, value);
        } else {
          processor->params[index] = AIParamToFloatEx(
              packet, (AISCRIPTPROCESS *)packet, params[i + 1]);
        }
        i++;
        break;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5bb0
i32 Action_ReturnToState(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  // 0xc4: the state to return to.
  AISTATE **return_to_state = &process->return_to_state;
  if (process != NULL && *return_to_state != NULL) {
    process->next_state = *return_to_state;
    *return_to_state = NULL;
    return 0;
  }
  return 1;
}

// 0xb5 bits 0-1: if/else state of the process.
struct AIIfState_s {
  u8 state : 2;
};

// FUNCTION: LEGOBATMAN 0x006a5be0
i32 Action_Else(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time) {
  AIIfState_s *if_state = (AIIfState_s *)((u8 *)process + 0xb5);
  if (if_state->state != 0 && if_state->state != 2) {
    if_state->state = 0;
    return 1;
  }
  if_state->state = 2;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5c20
i32 Action_EndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time) {
  ((AIIfState_s *)((u8 *)process + 0xb5))->state = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a55f0
i32 Action_SetMoveRadius(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  // 0x120: mover height; owner +0xac: collision radius.
  if (packet == NULL || packet->pd0 == NULL || flags == 0)
    return 1;
  *(f32 *)((u8 *)packet + 0x120) = *(f32 *)((u8 *)packet->pd0 + 0xac) * 2.0f;
  if (argc != 0 && NuStrICmp(args[0], "default") != 0)
    *(f32 *)((u8 *)packet + 0x120) = AIParamToFloatEx(packet, process, args[0]);
  return 1;
}

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
// GLOBAL: LEGOBATMAN 0x00ad436c
extern NULISTHDR global_aiscripts2;

// FUNCTION: LEGOBATMAN 0x006a5c40
i32 FUN_006a5c40(AISYS_s *sys, char *name) {
  char buf[0x40];
  AISCRIPT *script;
  AISCRIPT *other;
  char *p;

  if (name != NULL) {
    NuStrCpy(buf, name);
    p = NuStrIStr(buf, ".scp");
    if (p != NULL) {
      *p = 0;
    }
    if (sys != NULL) {
      script = (AISCRIPT *)NuListGetHead(&sys->scripts);
      while (script != NULL) {
        if (NuStrICmp(buf, script->name) == 0) {
          NuListRemove(&sys->scripts, &script->list_node);
          return 1;
        }
        script = (AISCRIPT *)NuListGetNext(&sys->scripts, &script->list_node);
      }
    }
    script = (AISCRIPT *)NuListGetHead(&global_aiscripts);
    while (script != NULL) {
      if (NuStrICmp(buf, script->name) == 0) {
        *(u16 *)((u8 *)script + 0xc) = 1;
        NuListRemove(&global_aiscripts, &script->list_node);
        other = (AISCRIPT *)NuListGetHead(&global_aiscripts2);
        while (other != NULL) {
          if (NuStrICmp(other->name, buf) == 0) {
            return 0;
          }
          other =
              (AISCRIPT *)NuListGetNext(&global_aiscripts2, &other->list_node);
        }
        NuListAppendUnk006d40f0(&global_aiscripts2, &script->list_node);
        return 0;
      }
      script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006a5d90
void FUN_006a5d90(void) {
  AISCRIPT *other = (AISCRIPT *)NuListGetHead(&global_aiscripts2);
  while (other != NULL) {
    AISCRIPT *script = (AISCRIPT *)NuListGetHead(&global_aiscripts);
    while (script != NULL) {
      if (NuStrICmp(script->name, other->name) == 0) {
        *(u16 *)((u8 *)other + 0xc) = 0;
        NuListRemove(&global_aiscripts2, &other->list_node);
        NuListAppendUnk006d40f0(&global_aiscripts, &other->list_node);
        NuListRemove(&global_aiscripts, &script->list_node);
        break;
      }
      script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
    }
    other = (AISCRIPT *)NuListGetHead(&global_aiscripts2);
  }
}

int NuFileOpen(char *path, int mode);
void NuFParClose(NUFPAR *parser);
void NuFileClose(int file);
void Unk_006a10a0(void); // empty; called here with the message buffer

struct Unk006a5e30Sys {
  char pad0[0x1c];
  char *names[1]; // 0x1c, NULL-terminated
};

// FUNCTION: LEGOBATMAN 0x006a5e30
i32 FUN_006a5e30(Unk006a5e30Sys *sys, char *dir, char **names, i32 *count) {
  char buffers[128][24];
  char path[0x80];
  i32 total = 0;
  *count = 0;
  for (i32 i = 0; sys->names[i] != NULL; i++) {
    NuStrCpy(buffers[total], sys->names[i]);
    names[total] = buffers[total];
    total++;
  }
  sprintf(path, "%s\\new_scripts.txt", dir);
  i32 file = NuFileOpen(path, 0);
  if (file != 0) {
    *count = total;
    NUFPAR *parser = NuFParOpen(file);
    if (parser != NULL) {
      while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if ((u32)NuStrLen(parser->word_buf) > 15) {
          i32 message[0x2a];
          ((void (*)(i32 *))Unk_006a10a0)(message + 4); // past a 16-byte header
        }
        i32 j;
        for (j = 0; j < *count; j++) {
          if (NuStrCmp(parser->word_buf, buffers[j]) == 0) {
            goto next_line;
          }
        }
        NuStrCpy(buffers[total], parser->word_buf);
        names[total] = buffers[total];
        total++;
      next_line:;
      }
      NuFParClose(parser);
    }
    NuFileClose(file);
  }
  return total;
}

static void *g_ad68f0;

// GLOBAL: LEGOBATMAN 0x00ad4380
extern i32 g_unk00ad4380;
// GLOBAL: LEGOBATMAN 0x00ad4394
extern i32 g_unk00ad4394;
// GLOBAL: LEGOBATMAN 0x00ad4398
extern i32 g_unk00ad4398;
// GLOBAL: LEGOBATMAN 0x00ad439c
extern i32 g_unk00ad439c;
// GLOBAL: LEGOBATMAN 0x00ad43a0
extern i32 g_unk00ad43a0;
// GLOBAL: LEGOBATMAN 0x00ad43a4
extern i32 g_unk00ad43a4;
// GLOBAL: LEGOBATMAN 0x00ad43a8
extern i32 g_unk00ad43a8;
// GLOBAL: LEGOBATMAN 0x00ad43ac
extern i32 g_unk00ad43ac;
// GLOBAL: LEGOBATMAN 0x00ad43b0
extern i32 g_unk00ad43b0;

// GLOBAL: LEGOBATMAN 0x0099e278
extern i32 Unk_99e278;

// FUNCTION: LEGOBATMAN 0x006a60b0
void Unk_006a60b0(i32 value) { Unk_99e278 = value; }

// FUNCTION: LEGOBATMAN 0x006a60c0
i32 Unk_006a60c0(void) { return Unk_99e278; }

// FUNCTION: LEGOBATMAN 0x006a60d0
void Unk_006a60d0(void) {
  g_unk00ad4380 = 0;
  g_unk00ad4394 = 0;
  g_unk00ad4398 = 0;
  g_unk00ad439c = 0;
  g_unk00ad43a0 = 0;
  g_unk00ad43a4 = 0;
  g_unk00ad43a8 = 0;
  g_unk00ad43ac = 0;
  g_unk00ad43b0 = 0;
}

// GLOBAL: LEGOBATMAN 0x0099e290
extern i32 g_unk0099e290;

// FUNCTION: LEGOBATMAN 0x006a6100
void Unk_006a6100(i32 value) { g_unk0099e290 = value; }

// GLOBAL: LEGOBATMAN 0x00ad68dc
extern i32 g_unk00ad68dc;

// FUNCTION: LEGOBATMAN 0x006a6110
void Unk_006a6110(i32 value) { g_unk00ad68dc = value; }

// GLOBAL: LEGOBATMAN 0x00ad68e0
extern struct AISCRIPTPROCESS_s *g_unk00ad68e0;

// FUNCTION: LEGOBATMAN 0x006a6120
void Unk_006a6120(i32 value) {
  g_unk00ad68e0 = (struct AISCRIPTPROCESS_s *)value;
}

// FUNCTION: LEGOBATMAN 0x006a6130
void FUN_006a6130(u8 (*v)(char *name)) {
  g_unk00ad68ec = v;
  g_ad68f0 = (void *)v;
}

// FUNCTION: LEGOBATMAN 0x006a6140
void FUN_006a6140(void *v) { g_ad68f0 = v; }

// FUNCTION: LEGOBATMAN 0x006a6150
static void *g_ad68f4;
static void *g_ad68f8;
void FUN_006a6150(void *v) {
  g_ad68f4 = v;
  g_ad68f8 = v;
}

// FUNCTION: LEGOBATMAN 0x006a6160

void FUN_006a6160(void *v) { g_ad68f8 = v; }

// FUNCTION: LEGOBATMAN 0x006a6170
static void *g_ad68fc;
void FUN_006a6170(void *v) { g_ad68fc = v; }

// FUNCTION: LEGOBATMAN 0x006a6180
static void *g_ad6900;
void FUN_006a6180(void *v) { g_ad6900 = v; }

// FUNCTION: LEGOBATMAN 0x006a6190
static void *g_ad6904;
void FUN_006a6190(void *v) { g_ad6904 = v; }

// GLOBAL: LEGOBATMAN 0x00ad6908
extern i32 g_unk00ad6908;

// FUNCTION: LEGOBATMAN 0x006a61a0
void Unk_006a61a0(i32 value) { g_unk00ad6908 = value; }

// FUNCTION: LEGOBATMAN 0x006a61b0
static void *g_ad690c;
void FUN_006a61b0(void *v) { g_ad690c = v; }

// FUNCTION: LEGOBATMAN 0x006a61c0
static void *g_ad6910;
void FUN_006a61c0(void *v) { g_ad6910 = v; }

f32 (*g_ad692c)(struct APIOBJECT *);

// FUNCTION: LEGOBATMAN 0x006a61d0
void FUN_006a61d0(void *v) { g_ad692c = (f32 (*)(struct APIOBJECT *))v; }

static i32 (*g_ad6940)(struct AISYS_s *, nuhspecial_s *);

// FUNCTION: LEGOBATMAN 0x006a61e0
void FUN_006a61e0(void *v) {
  g_ad6940 = (i32 (*)(struct AISYS_s *, nuhspecial_s *))v;
}

// FUNCTION: LEGOBATMAN 0x006a61f0
static void *g_ad6944;
void FUN_006a61f0(void *v) { g_ad6944 = v; }

// FUNCTION: LEGOBATMAN 0x006a6200
static void *g_ad6924;
void FUN_006a6200(void *v) { g_ad6924 = v; }

// GLOBAL: LEGOBATMAN 0x00ad6928
extern i32 g_unk00ad6928;

// FUNCTION: LEGOBATMAN 0x006a6210
void Unk_006a6210(i32 value) { g_unk00ad6928 = value; }

// GLOBAL: LEGOBATMAN 0x00ad6914
static void *g_ad6914;
// FUNCTION: LEGOBATMAN 0x006a6220
void FUN_006a6220(void *v) { g_ad6914 = v; }

// FUNCTION: LEGOBATMAN 0x006a6230
static void *g_ad6918;
void FUN_006a6230(void *v) { g_ad6918 = v; }

// FUNCTION: LEGOBATMAN 0x006a6240
static void *g_ad691c;
void FUN_006a6240(void *v) { g_ad691c = v; }

// FUNCTION: LEGOBATMAN 0x006a6250
static void *g_ad6920;
void FUN_006a6250(void *v) { g_ad6920 = v; }

// FUNCTION: LEGOBATMAN 0x006a6260
static void *g_ad6930;
void FUN_006a6260(void *v) { g_ad6930 = v; }

// FUNCTION: LEGOBATMAN 0x006a6270
static void *g_ad6934;
void FUN_006a6270(void *v) { g_ad6934 = v; }

// FUNCTION: LEGOBATMAN 0x006a6280
static void *g_ad6938;
void FUN_006a6280(void *v) { g_ad6938 = v; }

// FUNCTION: LEGOBATMAN 0x006a6290
static void *g_ad693c;
void FUN_006a6290(void *v) { g_ad693c = v; }

// GLOBAL: LEGOBATMAN 0x0099e280
extern f32 Unk_99e280;

// FUNCTION: LEGOBATMAN 0x006a62a0
void Unk_006a62a0(f32 value) { Unk_99e280 = value; }

// FUNCTION: LEGOBATMAN 0x006a62b0
i32 AIScriptSetInterrupt(AISCRIPTPROCESS *processor, u8 priority, u8 id,
                         char *state_name, f32 time) {
  AISTATE *state;

  if (priority >= processor->interrupt_priority) {
    state = AIStateFind(state_name, processor->script);

    if (state != NULL) {
      processor->interrupt_priority = priority;
      processor->interrupt_id = id;
      processor->interrupt_state = state;
      processor->interrupt_timer = time;

      return 1;
    }
  }

  return 0;
}

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
typedef struct AIPATHNODELINK { // size 0x4
  u8 node_index;                // 0x0
  u8 unknown_1;                 // 0x1
  i16 special_route_index;      // 0x2
} AIPATHNODELINK;

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
struct AIPATHROUTE {     // size 0x28
  char *name;            // 0x00
  u8 *node_routes;       // 0x04
  u8 *node_directions;   // 0x08
  u8 *exit_nodes;        // 0x0c
  u8 route_count;        // 0x10
  u8 exit_node_count;    // 0x11
  u8 pad_12[2];          // 0x12
  u8 **route_nodes;      // 0x14
  u32 character_mask[4]; // 0x18
};

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h, grown to LB1's size
typedef struct AIPATHCNX {         // size 0x28
  u32 traversal_flags[2];          // 0x00
  u32 original_traversal_flags[2]; // 0x08
  u8 node_indices[2];              // 0x10
  i16 rotation;                    // 0x12
  u16 route_mask;                  // 0x14
  u8 open;                         // 0x16
  u8 last_search_checksum;         // 0x17
  f32 distance;                    // 0x18
  f32 horizontal_distance;         // 0x1c
  f32 max_horizontal_distance;     // 0x20
  u32 unknown_24;                  // 0x24
} AIPATHCNX;

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
struct AIPATHNODE {            // size 0x5c
  char *name;                  // 0x00
  NUVEC position;              // 0x04
  f32 radius;                  // 0x10
  f32 radius_squared;          // 0x14
  f32 min_height;              // 0x18
  f32 min_height_offset;       // 0x1c
  f32 max_height;              // 0x20
  f32 max_height_offset;       // 0x24
  u8 connection_count;         // 0x28
  u8 flags;                    // 0x29
  u8 has_special;              // 0x2a
  u8 runtime_flags;            // 0x2b
  i16 path_flags;              // 0x2c
  u8 distance_cache_nodes[2];  // 0x2e
  u8 special_route_index;      // 0x30
  u8 pad_31[3];                // 0x31
  AIPATHCNX **connections;     // 0x34
  f32 distance_cache[2];       // 0x38
  nuhspecial_s special_handle; // 0x40
  NUVEC special_position;      // 0x4c
  u16 route_membership_mask;   // 0x58
  u16 route_boundary_mask;     // 0x5a
};

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
typedef struct AIPATH {             // size 0xa8
  char name[0x10];                  // 0x00
  u8 node_count;                    // 0x10
  u8 flags;                         // 0x11
  u16 connection_count;             // 0x12
  u8 route_count;                   // 0x14
  u8 index;                         // 0x15
  u8 unknown_16[2];                 // 0x16
  u8 updated_node_bits[0x20];       // 0x18
  u8 previous_inside_node_bits[32]; // 0x38
  u8 inside_node_bits[0x20];        // 0x58
  u8 search_checksum;               // 0x78
  u8 search_reset_node;             // 0x79
  u8 special_route_count;           // 0x7a
  u8 unknown_7b;                    // 0x7b
  AIPATHNODE *nodes;                // 0x7c
  AIPATHCNX *connections;           // 0x80
  u8 **route_matrix;                // 0x84
  AIPATHROUTE *routes;              // 0x88
  AIPATHNODELINK *special_routes;   // 0x8c
  NUVEC bounds_min;                 // 0x90
  NUVEC bounds_max;                 // 0x9c
} AIPATH;

// LB1 packet: saga-pc's AIPACKET with every AIPATHINFO 4 bytes larger, so the
// fields after 0x158 sit +4 and after 0x1cc +8.
#define AIPACKET_NO_ROUTE 0xff
#define AIPACKET_RIGHT_DIVERSION 0x20
#define AIPACKET_LEFT_DIVERSION 0x40
struct AIPathInfoW {
  struct AIPATH *path;          // 0x00
  struct AIPATHCNX *connection; // 0x04
  u8 direction;                 // 0x08
  u8 path_index;                // 0x09
  u16 game_flags;               // 0x0a
  u16 next_check;               // 0x0c
  union {
    u16 flags_word; // 0x0e
    struct {
      u16 on_path : 1;
      u16 was_on_path : 1;
      u16 route_checked : 1;
      u16 narrow_path : 1;
    };
    struct {
      u8 flags; // 0x0e
      u8 pad0f;
    };
  };
  f32 distance; // 0x10
  f32 width;    // 0x14
  u32 unk18;
};
struct AILOCATOR;
struct AIPACKET {
  u8 pad0[4];
  void *script; // 0x04
  void *state;  // 0x08
  u8 pad0c[0x84 - 0x0c];
  AIPathInfoW script_destination_path_info; // 0x84
  u8 pada0[0xa8 - 0xa0];
  AILOCATOR *locator; // 0xa8
  u8 padac[0xcc - 0xac];
  AIPACKET *alternate_processor; // 0xcc
  struct APIOBJECT *owner;       // 0xd0
  u8 padd4[0xf4 - 0xd4];
  struct APIOBJECT *dont_avoid_character; // 0xf4
  u8 padf8[0x104 - 0xf8];
  NUVEC movement_destination;     // 0x104
  f32 movement_stopping_distance; // 0x110
  NUVEC movement_position;        // 0x114
  f32 mover_height;               // 0x120
  i16 inside_path_node;           // 0x124
  u8 pad126[0x130 - 0x126];
  u32 route_mask_low;   // 0x130
  u32 route_mask_high;  // 0x134
  u8 creature_index;    // 0x138
  u8 path_update_flag;  // 0x139
  u16 available_routes; // 0x13a
  u8 current_route;     // 0x13c
  u8 next_route;        // 0x13d
  u8 pad13e[0x144 - 0x13e];
  struct AIGROUP *group;                     // 0x144
  u8 group_member_index;                     // 0x148
  u8 group_column;                           // 0x149
  u8 group_row;                              // 0x14a
  u8 movement_target_direction;              // 0x14b
  NUVEC terrain_origin;                      // 0x14c
  AIPathInfoW path_info;                     // 0x158
  NUVEC last_path_position;                  // 0x174
  AIPATHNODE *goal_path_node;                // 0x180
  f32 movement_instruction_parameter;        // 0x184
  void *path_target;                         // 0x188
  AIPATHCNX *movement_target;                // 0x18c
  f32 antinode_timer;                        // 0x190
  AIPATHCNX *intersection_connection;        // 0x194
  AIPATHCNX *intersection_target_connection; // 0x198
  NUVEC right_diversion;                     // 0x19c
  NUVEC left_diversion;                      // 0x1a8
  u8 pad1b4[0x1b8 - 0x1b4];
  NUVEC fallback_destination;     // 0x1b8
  f32 fallback_stopping_distance; // 0x1c4
  f32 movement_parameter;         // 0x1c8
  u8 pad1cc[0x1d0 - 0x1cc];
  AIPathInfoW fallback_path_info; // 0x1d0
  NUVEC *movement_look_target;    // 0x1ec
  union {
    u32 flags; // 0x1f0
    struct {
      u32 : 15;
      u32 antinode_clockwise : 1; // 0x8000
    };
  };
  u32 navigation_flags;       // 0x1f4
  f32 movement_target_radius; // 0x1f8
  u32 capabilities;           // 0x1fc
  i32 frame_state;            // 0x200
  u8 pad204[0x210 - 0x204];
  f32 time_off_path; // 0x210
  f32 turn_x;        // 0x214
  f32 turn_z;        // 0x218
  i32 route_count;   // 0x21c
  union {
    struct {
      i32 route_first;  // 0x220
      i32 route_second; // 0x224
    };
    i32 route_nodes[15]; // 0x220
  };
  i32 route_links[15]; // 0x25c
  i32 reset_route;     // 0x298
};

struct APIOBJECT {
  void *owner;  // 0x00
  AIPACKET *ai; // 0x04
  u8 pad8[0x5c - 8];
  NUVEC position; // 0x5c
  u8 pad68[0xac - 0x68];
  f32 collision_radius; // 0xac
  u8 padb0[0x17c - 0xb0];
  f32 collision_min_y; // 0x17c
  u8 pad180[0x188 - 0x180];
  f32 collision_max_y; // 0x188
  u8 pad18c[0x1d8 - 0x18c];
  f32 respawn_timer; // 0x1d8
  u8 pad1dc[0x1f8 - 0x1dc];
  u32 motion_flags; // 0x1f8
  union {
    u32 flags_low; // 0x1fc
    struct {
      u32 : 7;
      u32 player_controlled : 1; // 0x80
    };
  };
  u8 pad200[0x20c - 0x200];
  nuhspecial_s collision_special; // 0x20c
  u8 pad218[0x24a - 0x218];
  i16 supporting_platform_id; // 0x24a
  u8 pad24c[0x257 - 0x24c];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259
  u8 pad25a[0x25e - 0x25a];
  u16 collision_priority;          // 0x25e
  u16 resolved_collision_priority; // 0x260
  u8 pad262[2];
  struct APIOBJECT *collision_link; // 0x264
};

struct AIROW {
  AIPathInfoW path_info;             // 0x00
  NUVEC position;                    // 0x1c
  i32 rotation;                      // 0x28
  struct AIPATHCNX *next_connection; // 0x2c
  u8 next_direction;                 // 0x30
  u8 is_alive;                       // 0x31
  u8 pad32[2];
  union {
    u32 flags; // 0x34
    struct {
      u32 is_clockwise : 1;
      u32 is_turning : 1;
    };
  };
};

typedef struct AIGROUP {
  struct APIOBJECT *leader; // 0x000
  i16 rotation_speed;       // 0x004
  u8 row_count;             // 0x006
  u8 member_count;          // 0x007
  u8 count_across;          // 0x008
  u8 pad09[3];
  struct APIOBJECT *members[16]; // 0x00c
  i32 member_is_alive;           // 0x04c
  union {
    u32 flags; // 0x050
    struct {
      u32 flags_bits_0_1 : 2;
      u32 is_reversed : 1;
      u32 flags_bit_3 : 1;
      u32 is_row_turning : 1;
    };
  };
  AIROW rows[4]; // 0x054
  f32 radius;    // 0x134
  f32 x_spacing; // 0x138
  f32 z_spacing; // 0x13c
  f32 max_speed; // 0x140
} AIGROUP;

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecScale(nuvec_s *out, nuvec_s *v, float s);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

struct Unk6a63a0List {
  u8 count;
  char **names;
  char *current;
};

struct Unk6a63a0Obj {
  char pad0[0x21c];
  Unk6a63a0List *list;
};

// FUNCTION: LEGOBATMAN 0x006a6310
void AIScriptClearInterrupt(AISCRIPTPROCESS *processor, char *state_name) {
  if (processor->interrupt_state != NULL) {
    if (NuStrCmp(state_name, processor->interrupt_state->name) == 0) {
      processor->interrupt_timer = 0.0f;
      processor->interrupt_priority = 0;
      processor->interrupt_id = 0;
      processor->interrupt_state = NULL;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006a6350
void *AISysBufferAlloc(VARIPTR *cursor, VARIPTR *end, i32 size) {
  void *result = NULL;

  if (cursor != NULL && end != NULL) {
    if (cursor->char_ptr + size < end->char_ptr) {
      result = (void *)((cursor->addr + 15) & ~15u);
      cursor->addr = ((cursor->addr + 15) & ~15u) + size;
      memset(result, 0, size);
    } else {
      AIDebugUnk006a10a0();
    }
  } else {
    AIDebugUnk006a10a0();
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x006a63a0
i32 AISysSetLevelPath(Unk6a63a0Obj *obj, const char *name) {
  char *found;
  i32 i;
  if (obj != NULL && obj->list != NULL) {
    if (name != NULL) {
      for (i = 0; i < obj->list->count; i++) {
        if (NuStrICmp(obj->list->names[i], name) == 0) {
          found = obj->list->names[i];
          goto check;
        }
      }
      return 0;
    }
    found = obj->list->names[0];
  check:
    if (found != NULL && found != obj->list->current) {
      obj->list->current = found;
      return 1;
    }
  }
  return 0;
}

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a6410
void AIPathCalcExtents(AIPATH *path) {
  NUVEC delta;
  NUVEC corner;
  i32 index;
  path->bounds_min.x = FLT_MAX;
  path->bounds_min.y = FLT_MAX;
  path->bounds_min.z = FLT_MAX;
  path->bounds_max.x = -FLT_MAX;
  path->bounds_max.y = -FLT_MAX;
  path->bounds_max.z = -FLT_MAX;
  for (index = 0; index < path->node_count; ++index) {
    AIPATHNODE *node = &path->nodes[index];
    corner.x = node->position.x - node->radius;
    corner.y = node->min_height;
    corner.z = node->position.z - node->radius;
    if (corner.x < path->bounds_min.x) {
      path->bounds_min.x = corner.x;
    }
    if (corner.y < path->bounds_min.y) {
      path->bounds_min.y = corner.y;
    }
    if (corner.z < path->bounds_min.z) {
      path->bounds_min.z = corner.z;
    }
    corner.x = node->radius + node->position.x;
    corner.y = node->max_height;
    corner.z = node->radius + node->position.z;
    if (corner.x > path->bounds_max.x) {
      path->bounds_max.x = corner.x;
    }
    if (corner.y > path->bounds_max.y) {
      path->bounds_max.y = corner.y;
    }
    if (corner.z > path->bounds_max.z) {
      path->bounds_max.z = corner.z;
    }
  }
  NuVecSub(&delta, &path->bounds_max, &path->bounds_min);
  NuVecScale(&delta, &delta, 0.1f);
  NuVecSub(&path->bounds_min, &path->bounds_min, &delta);
  NuVecAdd(&path->bounds_max, &path->bounds_max, &delta);
}

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a65a0
i32 AIPathCheckExtents(AIPATH *path, NUVEC *position) {
  if (position->x < path->bounds_min.x || position->y < path->bounds_min.y ||
      position->z < path->bounds_min.z || position->x > path->bounds_max.x ||
      position->y > path->bounds_max.y || position->z > path->bounds_max.z) {
    return 0;
  }
  return 1;
}

struct AIPATHSPECIALROUTE { // size 0x8
  u8 path_count;            // 0x0
  u8 pad01[3];
  AIPATH **paths; // 0x4
};

struct AIPATHSYSW {                   // size 0x10
  u8 path_count;                      // 0x0
  u8 pad01;                           // 0x1
  u16 special_route_count;            // 0x2
  AIPATH **paths;                     // 0x4
  AIPATH *active_path;                // 0x8
  AIPATHSPECIALROUTE *special_routes; // 0xc
};

extern "C" {
i32 EdFileReadInt(void);
char EdFileReadChar(void);
u8 EdFileReadUnsignedChar(void);
i16 EdFileReadShort(void);
f32 EdFileReadFloat(void);
void EdFileRead(void *buffer, i32 length);
void EdFileMovePointer(i32 length);
}

struct nugscn_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

// GLOBAL: LEGOBATMAN 0x00ad68f0
extern u8 (*Unk_ad68f0)(char *name);

// FUNCTION: LEGOBATMAN 0x006a6620
static AIPATHSYSW *AISysLoadPaths(VARIPTR *cursor, i32 version, nugscn_s *scene,
                                  VARIPTR *end) {
  AIPATHSYSW *system = NULL;
  i32 count = EdFileReadInt();
  i32 path_index;
  i32 index;
  i32 route_index;
  i32 row;
  i32 length;
  i32 character_count;
  char special_name[256];
  if (count != 0) {
    system = (AIPATHSYSW *)AISysBufferAlloc(cursor, end, sizeof(*system));
    if (system != NULL) {
      system->path_count = (u8)count;
      system->paths = (AIPATH **)AISysBufferAlloc(
          cursor, end, system->path_count * sizeof(AIPATH *));
      for (path_index = 0; path_index < system->path_count; ++path_index) {
        AIPATH *path;
        system->paths[path_index] =
            (AIPATH *)AISysBufferAlloc(cursor, end, sizeof(AIPATH));
        path = system->paths[path_index];
        EdFileRead(path->name, 16);
        path->node_count = (u8)EdFileReadChar();
        path->flags = (u8)EdFileReadChar();
        path->index = (u8)path_index;
        if (version == 1) {
          path->connection_count = EdFileReadChar();
        } else {
          path->connection_count = EdFileReadShort();
        }
        if (path->connection_count != 0) {
          path->connections = (AIPATHCNX *)AISysBufferAlloc(
              cursor, end, path->connection_count * sizeof(AIPATHCNX));
          for (index = 0; index < path->connection_count; ++index) {
            AIPATHCNX *connection = &path->connections[index];
            connection->node_indices[0] = (u8)EdFileReadChar();
            connection->node_indices[1] = (u8)EdFileReadChar();
            if (version > 11) {
              connection->traversal_flags[0] = EdFileReadInt();
              connection->traversal_flags[1] = EdFileReadInt();
            } else if (version > 8) {
              connection->traversal_flags[0] = EdFileReadShort();
              connection->traversal_flags[1] = EdFileReadShort();
            } else {
              connection->traversal_flags[0] = EdFileReadChar();
              connection->traversal_flags[1] = EdFileReadChar();
            }
            connection->original_traversal_flags[0] =
                connection->traversal_flags[0];
            connection->original_traversal_flags[1] =
                connection->traversal_flags[1];
            connection->rotation = EdFileReadShort();
            connection->route_mask = (u16)EdFileReadShort();
            connection->distance = EdFileReadFloat();
            f32 distance = EdFileReadFloat();
            connection->horizontal_distance = distance;
            if (distance == 0.0f) {
              connection->horizontal_distance = 0.00001f;
            }
          }
        }
        if (version == 1) {
          EdFileReadChar();
        }
        if (path->node_count != 0) {
          path->nodes = (AIPATHNODE *)AISysBufferAlloc(
              cursor, end, path->node_count * sizeof(AIPATHNODE));
          for (index = 0; index < path->node_count; ++index) {
            AIPATHNODE *node = &path->nodes[index];
            length = EdFileReadInt();
            if (length != 0) {
              node->name = (char *)AISysBufferAlloc(cursor, end, length + 1);
              EdFileRead(node->name, length);
            }
            node->position.x = EdFileReadFloat();
            node->position.y = EdFileReadFloat();
            node->position.z = EdFileReadFloat();
            node->radius = EdFileReadFloat();
            node->radius_squared = node->radius * node->radius;
            if (version > 7) {
              node->min_height = EdFileReadFloat();
              node->max_height = EdFileReadFloat();
            } else {
              node->min_height = node->position.y - Unk_99e280;
              node->max_height = node->position.y + Unk_99e280;
            }
            node->min_height_offset = node->min_height - node->position.y;
            node->max_height_offset = node->max_height - node->position.y;
            node->connection_count = (u8)EdFileReadChar();
            node->flags = (u8)EdFileReadChar();
            EdFileReadChar();
            node->runtime_flags = (u8)EdFileReadChar() & 0xf9;
            node->path_flags = EdFileReadShort();
            if (version >= 19) {
              node->special_route_index = (u8)EdFileReadChar();
            } else {
              EdFileReadChar();
              node->special_route_index = 0xff;
            }
            length = EdFileReadChar();
            if (length != 0) {
              EdFileRead(special_name, length);
              node->has_special =
                  (u8)(NuSpecialFind(scene, &node->special_handle, special_name,
                                     1) != 0);
              node->special_position.x = EdFileReadFloat();
              node->special_position.y = EdFileReadFloat();
              node->special_position.z = EdFileReadFloat();
            }
            if (path->connections != NULL && node->connection_count != 0) {
              node->connections = (AIPATHCNX **)AISysBufferAlloc(
                  cursor, end, node->connection_count * sizeof(AIPATHCNX *));
              for (row = 0; row < node->connection_count; ++row) {
                node->connections[row] = &path->connections[EdFileReadShort()];
              }
              if ((node->connection_count & 1) != 0) {
                EdFileReadShort();
              }
            }
            if (version >= 5) {
              node->route_membership_mask = (u16)EdFileReadShort();
              node->route_boundary_mask = (u16)EdFileReadShort();
            }
            node->distance_cache_nodes[0] = 0xff;
            node->distance_cache_nodes[1] = 0xff;
          }
          AIPathCalcExtents(path);
        }
        if (Unk_99e278 < 2) {
          path->route_matrix = (u8 **)AISysBufferAlloc(
              cursor, end, path->node_count * sizeof(u8 *));
        }
        for (index = 0; index < path->node_count; ++index) {
          if (Unk_99e278 > 1) {
            EdFileMovePointer(path->node_count);
          } else {
            path->route_matrix[index] =
                (u8 *)AISysBufferAlloc(cursor, end, path->node_count);
            EdFileRead(path->route_matrix[index], path->node_count);
          }
        }
        if (version >= 5) {
          path->route_count = (u8)EdFileReadChar();
          if (path->route_count != 0) {
            path->routes = (AIPATHROUTE *)AISysBufferAlloc(
                cursor, end, path->route_count * sizeof(AIPATHROUTE));
            for (index = 0; index < path->route_count; ++index) {
              AIPATHROUTE *route = &path->routes[index];
              length = EdFileReadChar();
              if (length != 0) {
                route->name = (char *)AISysBufferAlloc(cursor, end, length);
                EdFileRead(route->name, length);
                route->route_count = (u8)EdFileReadChar();
                route->exit_node_count = (u8)EdFileReadChar();
                EdFileReadChar();
                EdFileReadChar();
                if (path->node_count != 0 && route->route_count != 0) {
                  route->node_routes =
                      (u8 *)AISysBufferAlloc(cursor, end, path->node_count);
                  EdFileRead(route->node_routes, path->node_count);
                  route->node_directions =
                      (u8 *)AISysBufferAlloc(cursor, end, route->route_count);
                  EdFileRead(route->node_directions, route->route_count);
                  route->route_nodes = (u8 **)AISysBufferAlloc(
                      cursor, end, route->route_count * sizeof(u8 *));
                  for (row = 0; row < route->route_count; ++row) {
                    route->route_nodes[row] =
                        (u8 *)AISysBufferAlloc(cursor, end, route->route_count);
                    EdFileRead(route->route_nodes[row], route->route_count);
                  }
                  if (route->exit_node_count != 0) {
                    route->exit_nodes = (u8 *)AISysBufferAlloc(
                        cursor, end, route->exit_node_count);
                    EdFileRead(route->exit_nodes, route->exit_node_count);
                  }
                }
              }
              character_count = EdFileReadChar();
              for (row = 0; row < character_count; ++row) {
                length = EdFileReadChar();
                EdFileRead(special_name, length);
                if (Unk_ad68f0 != NULL) {
                  i32 type = Unk_ad68f0(special_name);
                  if (type >= 0) {
                    if (type < 64) {
                      *(u64 *)&route->character_mask[0] |= (u64)1 << type;
                      *(u64 *)&route->character_mask[2] |= (u64)1 << type;
                    } else {
                      *(u64 *)&route->character_mask[0] = 0xffffffffffffffff;
                      *(u64 *)&route->character_mask[2] |= 0x8000000000000000;
                    }
                  }
                }
              }
            }
          }
        }
        if (version >= 19) {
          path->special_route_count = (u8)EdFileReadChar();
          if (path->special_route_count != 0) {
            AIPATHNODELINK *link;
            path->special_routes = (AIPATHNODELINK *)AISysBufferAlloc(
                cursor, end,
                path->special_route_count * sizeof(AIPATHNODELINK));
            link = path->special_routes;
            for (index = 0; index < path->special_route_count;
                 ++index, ++link) {
              link->node_index = EdFileReadUnsignedChar();
              link->special_route_index = EdFileReadShort();
            }
          }
        }
      }
      if (version >= 19) {
        system->special_route_count = (u16)EdFileReadShort();
        if (system->special_route_count != 0) {
          AIPATHSPECIALROUTE *route;
          system->special_routes = (AIPATHSPECIALROUTE *)AISysBufferAlloc(
              cursor, end,
              system->special_route_count * sizeof(AIPATHSPECIALROUTE));
          route = system->special_routes;
          for (path_index = 0; path_index < system->special_route_count;
               ++path_index, ++route) {
            route->path_count = (u8)EdFileReadChar();
            if (route->path_count != 0) {
              route->paths = (AIPATH **)AISysBufferAlloc(
                  cursor, end, route->path_count * sizeof(AIPATH *));
              for (row = 0; row < route->path_count; ++row) {
                i32 path_index = EdFileReadChar();
                route->paths[row] = system->paths[path_index];
              }
            }
          }
        }
      }
    }
  }
  return system;
}

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
typedef struct AIANTINODE {    // size 0x58
  NUVEC position;              // 0x00
  f32 radius;                  // 0x0c
  f32 min_y;                   // 0x10
  f32 min_y_offset;            // 0x14
  f32 max_y;                   // 0x18
  f32 max_y_offset;            // 0x1c
  nuhspecial_s special_handle; // 0x20
  NUVEC special_position;      // 0x2c
  i32 rotation;                // 0x38
  i32 rotation_offset;         // 0x3c
  f32 base_radius;             // 0x40
  f32 base_height;             // 0x44
  u8 enabled;                  // 0x48
  u8 game_flags;               // 0x49
  u8 type;                     // 0x4a
  u8 has_special;              // 0x4b
  u8 unknown_4c_b[0x4];        // 0x4c

  union { // size 0x8

    struct {              // size 0x8
      u8 special_type;    // 0x50
      u8 unknown_51[0x7]; // 0x51
    };

    i64 object_mask; /* the grabber's single-frame node: the objects it keeps
                        away */

    u32 excluded_character_types[2]; /* one bit per object id */
  }; // 0x50
} AIANTINODE;

extern AIANTINODE dynamic_antinodes[64];

struct Slot006a7200 {
  char pad0[8];
  u8 type;
  char pad1[0x50 - 9];
  u32 flags;
  char pad2[0x138 - 0x54];
  f32 a;
  f32 b;
  f32 c;
};

// FUNCTION: LEGOBATMAN 0x006a7200
Slot006a7200 *FUN_006a7200(char *obj, i32 type, f32 a, f32 b, f32 c) {
  if (obj != 0 && type != 0) {
    Slot006a7200 *s = (Slot006a7200 *)(obj + 0x248);
    for (i32 i = 0; i < 16; i++) {
      if ((s->flags & 1) == 0) {
        *(u32 *)(obj + 0x298 + i * 0x144) |= 1;
        s->flags &= ~8;
        s->a = a;
        s->type = (u8)type;
        s->b = b;
        s->c = c;
        return s;
      }
      s = (Slot006a7200 *)((char *)s + 0x144);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006a7270
void AddToAIGroup(AIGROUP *group, APIOBJECT *object) {
  i32 row_count;
  if (group == NULL || object == NULL || group->member_count >= 16) {
    return;
  }
  row_count =
      (i32)(NuFdiv((f32)(group->member_count + 1), (f32)group->count_across));
  if ((group->member_count + 1) % group->count_across != 0) {
    ++row_count;
  }
  if (row_count > 4) {
    return;
  }
  if (group->member_count == 0) {
    group->leader = object;
    if (group->x_spacing > 0.0f) {
      group->radius = ((f32)group->count_across - 1.0) * group->x_spacing * 0.5;
      group->rotation_speed =
          (i32)(10430.378350470453f *
                NuFdiv(group->max_speed, (f32)(group->radius * 60.0)));
    } else {
      group->radius = 0.0f;
      group->rotation_speed = 100;
    }
  }
  group->row_count = (u8)(row_count);
  object->ai->group = group;
  object->ai->group_member_index = group->member_count;
  object->ai->group_row = (i32)(NuFdiv((f32)((i32)(group->member_count)),
                                       (f32)((i32)(group->count_across))));
  object->ai->group_column = group->member_count % group->count_across;
  group->members[group->member_count] = object;
  ++group->member_count;
}

// FUNCTION: LEGOBATMAN 0x006a7410
void AiClear144(void *p) {
  if (p) {
    memset(p, 0, 0x144);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
#define AIGROUP_IN_USE 0x1
#define AIGROUP_ALL_DEAD 0x2

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
f32 NuAtan2(f32 x, f32 y);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
i32 NuAngAdd(i32 a, i32 b);

struct AILOCATORV {
  char name[0x10];       // 0x00
  NUVEC position;        // 0x10
  i32 rotation;          // 0x1c
  AIPathInfoW path_info; // 0x20
  i32 rotation_offset;   // 0x3c
  u8 pad40[4];
};

struct AISYSV {
  u8 pad000[0x230];
  i32 locator_count;    // 0x230
  AILOCATORV *locators; // 0x234
  u8 pad238[0x248 - 0x238];
  AIGROUP groups[16];    // 0x248
  i32 antinode_count;    // 0x1688
  AIANTINODE *antinodes; // 0x168c
  u8 pad1690[0x1698 - 0x1690];
  APIOBJECT *player_1; // 0x1698
  APIOBJECT *player_2; // 0x169c
};

// GLOBAL: LEGOBATMAN 0x0099e298
extern i32 g_unk0099e298;

// FUNCTION: LEGOBATMAN 0x006a7430
void Unk_006a7430(i32 value) { g_unk0099e298 = value; }

// FUNCTION: LEGOBATMAN 0x006a7440
void FUN_006a7440(AISYSV *system, APIOBJECT *player_1, APIOBJECT *player_2) {
  AIGROUP *group;
  AIANTINODE *antinode;
  AILOCATORV *locator;
  AIPATHNODE *start;
  AIPATHNODE *end;
  i32 index;
  numtx_s *draw_matrix;
  NUVEC rotated;
  NUVEC forward = {0.0f, 0.0f, 1.0f};
  NUVEC delta;
  NUVEC direction;
  NUVEC offset;
  f32 radius;
  f32 direction_x;
  i32 path_angle;
  if (system == NULL) {
    return;
  }
  system->player_1 = player_1;
  system->player_2 = player_2;
  for (index = 0; index < system->antinode_count + 64; ++index) {
    i32 antinode_count = system->antinode_count;
    antinode = index < antinode_count
                   ? &system->antinodes[index]
                   : &dynamic_antinodes[index - antinode_count];
    if (antinode->has_special == 0) {
      continue;
    }
    if (g_ad6940 != NULL &&
        NuSpecialGetVisibilityFn(&antinode->special_handle) == 0) {
      g_ad6940((AISYS_s *)system, &antinode->special_handle);
    }
    if (NuSpecialGetVisibilityFn(&antinode->special_handle) == 0) {
      continue;
    }
    draw_matrix = NuSpecialGetDrawMtx(&antinode->special_handle);
    NuVecMtxTransform(&antinode->position, &antinode->special_position,
                      draw_matrix);
    antinode->min_y = antinode->min_y_offset + antinode->position.y;
    antinode->max_y = antinode->max_y_offset + antinode->position.y;
    if (antinode->type != 0) {
      NuVecMtxRotate(&rotated, &forward, draw_matrix);
      antinode->rotation = NuAtan2D(rotated.x, rotated.z);
      antinode->rotation =
          NuAngAdd(antinode->rotation, antinode->rotation_offset);
    }
  }
  locator = system->locators;
  for (index = 0; index < system->locator_count; ++index, ++locator) {
    if (locator->path_info.path != NULL &&
        ((locator->path_info.path
              ->nodes[locator->path_info.connection->node_indices[0]]
              .runtime_flags &
          0x02) != 0 ||
         (locator->path_info.path
              ->nodes[locator->path_info.connection->node_indices[1]]
              .runtime_flags &
          0x02) != 0)) {
      start = &locator->path_info.path
                   ->nodes[locator->path_info.connection->node_indices[0]];
      end = &locator->path_info.path
                 ->nodes[locator->path_info.connection->node_indices[1]];
      NuVecSub(&delta, &end->position, &start->position);
      NuVecNorm(&direction, &delta);
      if (locator->path_info.distance > 1.0f) {
        radius = end->radius;
      } else if (locator->path_info.distance < 0.0f) {
        radius = start->radius;
      } else {
        radius = (1.0f - locator->path_info.distance) * start->radius +
                 end->radius * locator->path_info.distance;
      }
      direction_x = direction.x;
      direction.x = direction.z * radius;
      direction.z = -direction_x * radius;
      locator->position = start->position;
      NuVecScale(&offset, &delta, locator->path_info.distance);
      NuVecAdd(&locator->position, &locator->position, &offset);
      NuVecScale(&offset, &direction, locator->path_info.width);
      NuVecAdd(&locator->position, &locator->position, &offset);
      path_angle = (i32)(NuAtan2(delta.x, delta.z) * (f64)10430.378f);
      locator->rotation = NuAngAdd(path_angle, locator->rotation_offset);
    }
  }
  for (index = 0; index < 16; ++index) {
    group = &system->groups[index];
    if ((group->flags & AIGROUP_IN_USE) != 0) {
      if (group->member_is_alive != 0) {
        group->flags &= ~AIGROUP_ALL_DEAD;
      } else {
        group->flags |= AIGROUP_ALL_DEAD;
      }
    }
  }
}

struct Unk_006a77b0Item {
  u8 pad00[0x24];
  f32 value; // 0x24
};
struct Unk_006a77b0Set {
  u8 pad00[0x12];
  u16 count; // 0x12
  u8 pad14[0x80 - 0x14];
  Unk_006a77b0Item *items; // 0x80
};
struct Unk_006a77e0List {
  u8 count;               // 0x00
  Unk_006a77b0Set **sets; // 0x04
};
struct Unk_006a77e0Obj {
  u8 pad00[0x21c];
  Unk_006a77e0List *list; // 0x21c
};

// FUNCTION: LEGOBATMAN 0x006a77b0
void Unk_006a77b0(Unk_006a77b0Set *set) {
  for (i32 i = 0; i < set->count; ++i) {
    set->items[i].value = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006a77e0
void Unk_006a77e0(Unk_006a77e0Obj *obj) {
  for (i32 i = 0; i < obj->list->count; ++i) {
    for (i32 k = 0; k < obj->list->sets[i]->count; ++k) {
      obj->list->sets[i]->items[k].value = 0.0f;
    }
  }
}

struct Unk006a7850Obj {
  u8 pad000[0x15c];
  Unk_006a77b0Item *cur; // 0x15c
  u8 pad160[0x170 - 0x160];
  Unk_006a77b0Item *last; // 0x170
  u8 pad174[0x29c - 0x174];
  i32 weight; // 0x29c
};

// FUNCTION: LEGOBATMAN 0x006a7850
void Unk_006a7850(Unk006a7850Obj *obj) {
  if (obj->last != obj->cur) {
    obj->cur->value += obj->weight;
    if (obj->last) {
      obj->last->value -= obj->weight;
    }
    obj->last = obj->cur;
  }
}

// FUNCTION: LEGOBATMAN 0x006a78a0
AIANTINODE *AIAntinodeCreate(NUVEC *position, f32 radius) {
  i32 index;
  for (index = 0; index < 64; ++index) {
    AIANTINODE *antinode = &dynamic_antinodes[index];
    if (antinode->enabled == 0) {
      memset(antinode, 0, sizeof(*antinode));
      antinode->enabled = 1;
      antinode->game_flags |= 1;
      antinode->position = *position;
      antinode->radius = radius;
      antinode->min_y = antinode->position.y - default_path_heighttol;
      antinode->max_y = antinode->position.y + default_path_heighttol;
      return antinode;
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a7910
AIANTINODE *AIAntinodeCreateSingleFrame(NUVEC *position, f32 radius) {
  i32 index;
  for (index = 0; index < 64; ++index) {
    AIANTINODE *antinode = &dynamic_antinodes[index];
    if (antinode->enabled == 0) {
      memset(antinode, 0, sizeof(*antinode));
      antinode->enabled = 1;
      antinode->game_flags |= 5;
      antinode->position = *position;
      antinode->radius = radius;
      antinode->min_y = antinode->position.y - default_path_heighttol;
      antinode->max_y = antinode->position.y + default_path_heighttol;
      return antinode;
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a7980
void AIAntinodeDestroy(AIANTINODE *antinode) {
  if ((antinode->game_flags & 1) != 0) {
    memset(antinode, 0, sizeof(*antinode));
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a79a0
void AIAntinodeCullSingleFrame(void) {
  i32 index;
  for (index = 0; index < 64; ++index) {
    AIANTINODE *antinode = &dynamic_antinodes[index];
    if (antinode->enabled != 0 && (antinode->game_flags & 4) != 0) {
      memset(antinode, 0, sizeof(*antinode));
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a79d0
void AIAntinodeMove(AIANTINODE *antinode, NUVEC *position, f32 radius,
                    f32 below, f32 above) {
  if (antinode != NULL) {
    antinode->position = *position;
    antinode->radius = radius;
    antinode->min_y = antinode->position.y - below;
    antinode->max_y = antinode->position.y + above;
  }
}

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAngSub(i32 a, i32 b);

// GLOBAL: LEGOBATMAN 0x0099e29c
extern f32 Unk_99e29c;
// GLOBAL: LEGOBATMAN 0x0099e2a0
extern f32 Unk_99e2a0;
extern f32 ai_moveradius;

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a7a10
void AISysCheckAntinode_Circle(APIOBJECT *object, AIANTINODE *antinode,
                               NUVEC *difference, f32 radius) {
  i32 angle;
  i32 turn;
  f32 turn_fraction;
  i32 max_turn;
  f32 squared_distance;
  squared_distance =
      difference->x * difference->x + difference->z * difference->z;
  if (squared_distance < radius * radius) {
    object->flags_low |= 0x40000;
    if ((antinode->game_flags & 8) == 0) {
      difference->x = object->position.x - antinode->position.x;
      difference->z = object->position.z - antinode->position.z;
      angle = NuAtan2D(difference->x, difference->z);
      difference->x = object->ai->movement_destination.x - antinode->position.x;
      difference->z = object->ai->movement_destination.z - antinode->position.z;
      turn = NuAtan2D(difference->x, difference->z);
      turn = NuAngSub(turn, angle);
      if (object->ai->antinode_timer > 0.0f) {
        if (((!object->ai->path_info.on_path &&
              object->ai->path_info.was_on_path) ||
             object->respawn_timer > 1.0f) &&
            object->ai->antinode_timer < Unk_99e29c) {
          object->ai->antinode_clockwise = !object->ai->antinode_clockwise;
          object->ai->antinode_timer = Unk_99e29c + Unk_99e2a0;
        }
        if (object->ai->antinode_clockwise) {
          if (turn < 0) {
            turn += 0x10000;
          }
        } else if (turn > 0) {
          turn -= 0x10000;
        }
      } else {
        if (turn > 0) {
          object->ai->antinode_clockwise = 1;
        } else {
          object->ai->antinode_clockwise = 0;
        }
      }
      if ((antinode->game_flags & 2) == 0 &&
          object->ai->antinode_timer < Unk_99e29c) {
        object->ai->antinode_timer = Unk_99e29c;
      }
      turn_fraction = ai_moveradius / radius;
      max_turn = (i32)(turn_fraction * (f64)10430.378f);
      if (turn > max_turn) {
        turn = max_turn;
      } else if (turn < -max_turn) {
        turn = -max_turn;
      }
      angle = NuAngAdd(angle, turn);
      difference->x = 0.0f;
      difference->y = 0.0f;
      difference->z = radius;
      NuVecRotateY(difference, difference, angle);
      object->ai->movement_position.x = difference->x + antinode->position.x;
      object->ai->movement_position.y = object->ai->movement_destination.y;
      object->ai->movement_position.z = difference->z + antinode->position.z;
    }
  }
}
extern "C" int __cdecl abs(int n);
#pragma intrinsic(abs)

static f32 SafeDivide6a7c50(f32 numerator, f32 denominator) {
  if (numerator == 0.0f || denominator == 0.0f) {
    return 0.0f;
  }
  return numerator / denominator;
}

// FUNCTION: LEGOBATMAN 0x006a7c50
void FUN_006a7c50(APIOBJECT *object, AIANTINODE *antinode, NUVEC *difference,
                  f32 radius) {
  f32 distance_squared;
  f32 aspect;
  NUVEC local_position;
  NUVEC boundary;
  i32 angle;
  NUVEC local_object;
  NUVEC object_boundary;
  NUVEC local_destination;
  i32 object_angle;
  i32 turn;
  NUVEC gradient;
  i32 absolute_turn;
  f32 scale;
  f32 outer_distance;
  distance_squared =
      (difference->x * difference->x) + (difference->z * difference->z);
  if (distance_squared < radius * radius) {
    aspect = SafeDivide6a7c50(antinode->base_height, antinode->base_radius);
    difference->y = 0.0f;
    NuVecRotateY(&local_position, difference, -antinode->rotation);
    angle = NuAtan2D(aspect * local_position.x, local_position.z);
    boundary.x = NuSinApprox(angle) * antinode->base_radius;
    boundary.y = 0.0f;
    boundary.z = NuCosApprox(angle) * antinode->base_height;
    NuVecNorm(difference, &boundary);
    NuVecScale(difference, difference, object->ai->mover_height);
    NuVecAdd(&boundary, &boundary, difference);
    outer_distance = boundary.x * boundary.x + boundary.z * boundary.z;
    if (distance_squared < outer_distance) {
      object->flags_low |= 0x40000;
      if ((antinode->game_flags & 8) == 0) {
        difference->x = object->position.x - antinode->position.x;
        difference->y = 0.0f;
        difference->z = object->position.z - antinode->position.z;
        NuVecRotateY(&local_object, difference, -antinode->rotation);
        object_angle = NuAtan2D(aspect * local_object.x, local_object.z);
        object_boundary.x = NuSinApprox(object_angle) * antinode->base_radius;
        object_boundary.y = 0.0f;
        object_boundary.z = NuCosApprox(object_angle) * antinode->base_height;
        NuVecNorm(difference, &object_boundary);
        NuVecScale(difference, difference, object->ai->mover_height);
        NuVecAdd(&object_boundary, &object_boundary, difference);
        difference->x =
            object->ai->movement_destination.x - antinode->position.x;
        difference->y = 0.0f;
        difference->z =
            object->ai->movement_destination.z - antinode->position.z;
        NuVecRotateY(&local_destination, difference, -antinode->rotation);
        turn = NuAtan2D(aspect * local_destination.x, local_destination.z);
        turn = NuAngSub(turn, object_angle);
        if (object->ai->antinode_timer > 0.0f) {
          if (((!object->ai->path_info.on_path &&
                object->ai->path_info.was_on_path) ||
               object->respawn_timer > 1.0f) &&
              object->ai->antinode_timer < Unk_99e29c) {
            object->ai->antinode_clockwise = !object->ai->antinode_clockwise;
            object->ai->antinode_timer = Unk_99e29c + Unk_99e2a0;
          }
          if (object->ai->antinode_clockwise) {
            if (turn < 0) {
              turn += 0x10000;
            }
          } else if (turn > 0) {
            turn -= 0x10000;
          }
        } else if (turn > 0) {
          object->ai->antinode_clockwise = 1;
        } else {
          object->ai->antinode_clockwise = 0;
        }
        if ((antinode->game_flags & 2) == 0 &&
            object->ai->antinode_timer < Unk_99e29c) {
          object->ai->antinode_timer = Unk_99e29c;
        }
        gradient.x = NuCosApprox(object_angle) * antinode->base_radius;
        gradient.z = -NuSinApprox(object_angle) * antinode->base_height;
        if (turn < 0) {
          gradient.x = -gradient.x;
          gradient.z = -gradient.z;
        }
        absolute_turn = abs(turn);
        if (absolute_turn < 1820) {
          scale = absolute_turn / 1820.0;
          gradient.x *= scale;
          gradient.z *= scale;
        }
        object->ai->movement_position.x = object_boundary.x + gradient.x;
        object->ai->movement_position.y = 0.0f;
        object->ai->movement_position.z = object_boundary.z + gradient.z;
        NuVecRotateY(&object->ai->movement_position,
                     &object->ai->movement_position, antinode->rotation);
        NuVecAdd(&object->ai->movement_position, &object->ai->movement_position,
                 &antinode->position);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006a8080
void FUN_006a8080(APIOBJECT *object, AIANTINODE *antinode, NUVEC *difference,
                  f32 radius) {
  i32 corner_angle;
  NUVEC local_object;
  f32 scale;
  i32 object_angle;
  i32 angle;
  i32 turn;
  i32 turn_offset = 0;
  NUVEC gradient;
  i32 absolute_turn;
  f32 distance_x;
  f32 base_radius;
  difference->x = object->ai->movement_position.x - antinode->position.x;
  if (difference->x > radius || difference->x < -radius) {
    return;
  }
  difference->z = object->ai->movement_position.z - antinode->position.z;
  if (difference->z > radius || difference->z < -radius ||
      object->collision_min_y > antinode->max_y ||
      antinode->min_y > object->collision_max_y) {
    return;
  }
  NuVecRotateY(difference, difference, -antinode->rotation);
  distance_x = NuFabs(difference->x);
  base_radius = antinode->base_radius;
  if (distance_x < base_radius + object->ai->mover_height &&
      NuFabs(difference->z) <
          antinode->base_height + object->ai->mover_height) {
    NUVEC local_destination;
    f32 antinode_z;
    u8 game_flags;
    object->flags_low |= 0x40000;
    if ((antinode->game_flags & 8) == 0) {
      difference->x = object->position.x - antinode->position.x;
      difference->y = 0.0f;
      difference->z = object->position.z - antinode->position.z;
      NuVecRotateY(&local_object, difference, -antinode->rotation);
      object_angle = NuAtan2D(local_object.x, local_object.z);
      difference->x = object->ai->movement_destination.x - antinode->position.x;
      difference->y = 0.0f;
      antinode_z = antinode->position.z;
      difference->z = object->ai->movement_destination.z - antinode_z;
      NuVecRotateY(&local_destination, difference, -antinode->rotation);
      turn = NuAtan2D(local_destination.x, local_destination.z);
      turn = NuAngSub(turn, object_angle);
      if (object->ai->antinode_timer > 0.0f) {
        if (((!object->ai->path_info.on_path &&
              object->ai->path_info.was_on_path) ||
             object->respawn_timer > 1.0f) &&
            object->ai->antinode_timer < Unk_99e29c) {
          object->ai->antinode_clockwise = !object->ai->antinode_clockwise;
          object->ai->antinode_timer = Unk_99e29c + Unk_99e2a0;
        }
        if (object->ai->antinode_clockwise) {
          if (turn < 0) {
            turn_offset = 0x10000;
          }
        } else if (turn > 0) {
          turn_offset = -0x10000;
        }
      } else if (turn > 0) {
        object->ai->antinode_clockwise = 1;
      } else {
        object->ai->antinode_clockwise = 0;
      }
      game_flags = antinode->game_flags;
      if ((game_flags & 2) == 0 && object->ai->antinode_timer < Unk_99e29c) {
        object->ai->antinode_timer = Unk_99e29c;
      }
      corner_angle = NuAtan2D(antinode->base_radius, antinode->base_height);
      angle = NuAngAdd(object_angle, 0);

      if (angle > 0x8000 - corner_angle) {
        gradient.x = -1.0f;
        gradient.z = 0.0f;
        object->ai->movement_position.x =
            (object->ai->mover_height + antinode->base_radius) *
            NuSinApprox(angle);
        object->ai->movement_position.z =
            -(object->ai->mover_height + antinode->base_height);
      } else if (angle > corner_angle) {
        gradient.x = 0.0f;
        gradient.z = -1.0f;
        object->ai->movement_position.x =
            object->ai->mover_height + antinode->base_radius;
        object->ai->movement_position.z =
            NuCosApprox(angle) *
            (object->ai->mover_height + antinode->base_height);
      } else if (angle > -corner_angle) {
        gradient.x = 1.0f;
        gradient.z = 0.0f;
        object->ai->movement_position.x =
            (object->ai->mover_height + antinode->base_radius) *
            NuSinApprox(angle);
        object->ai->movement_position.z =
            object->ai->mover_height + antinode->base_height;
      } else if (angle > corner_angle - 0x8000) {
        gradient.x = 0.0f;
        gradient.z = 1.0f;
        object->ai->movement_position.x =
            -(object->ai->mover_height + antinode->base_radius);
        object->ai->movement_position.z =
            NuCosApprox(angle) *
            (object->ai->mover_height + antinode->base_height);
      } else {
        gradient.x = -1.0f;
        gradient.z = 0.0f;
        object->ai->movement_position.x =
            (object->ai->mover_height + antinode->base_radius) *
            NuSinApprox(angle);
        object->ai->movement_position.z =
            -(object->ai->mover_height + antinode->base_height);
      }
      if (turn + turn_offset < 0) {
        gradient.x = -gradient.x;
        gradient.z = -gradient.z;
      }
      absolute_turn = abs(turn);
      if (absolute_turn < 1820) {
        scale = absolute_turn / 1820.0;
        gradient.x *= scale;
        gradient.z *= scale;
      }
      object->ai->movement_position.x += gradient.x;
      object->ai->movement_position.y = 0.0f;
      object->ai->movement_position.z += gradient.z;
      NuVecRotateY(&object->ai->movement_position,
                   &object->ai->movement_position, antinode->rotation);
      NuVecAdd(&object->ai->movement_position, &object->ai->movement_position,
               &antinode->position);
    }
  }
}

struct UnkMtx6a8570 {
  f32 m[16];
};
struct UnkPosRot6a8570 {
  f32 x, y, z;
  char pad[0x38 - 0xc];
  i32 rot;
};
void NuMtxSetTranslation(UnkMtx6a8570 *m, UnkPosRot6a8570 *v);
void NuMtxPreRotateY(UnkMtx6a8570 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x006a8560
void Unk_006a8560(void) {}

// FUNCTION: LEGOBATMAN 0x006a8570
void UnkBuildPosRotMtx(UnkPosRot6a8570 *o) {
  UnkMtx6a8570 mtx;
  NuMtxSetTranslation(&mtx, o);
  NuMtxPreRotateY(&mtx, o->rot);
}

typedef void (*CHECK_ANTINODE_FN)(APIOBJECT *, AIANTINODE *, NUVEC *, f32);
// GLOBAL: LEGOBATMAN 0x0099e2a4
extern CHECK_ANTINODE_FN checkantinodefns[3];

int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// FUNCTION: LEGOBATMAN 0x006a85a0
void FUN_006a85a0(AISYSV *system, i32 object_count, APIOBJECT **objects,
                  i32 *unused) {
  AIANTINODE *active[192];
  i32 count;
  i32 index;
  i32 obstacle;
  AIANTINODE *antinode;
  APIOBJECT *object;
  NUVEC difference;
  f32 radius;
  if (system != NULL) {
    count = 0;
    antinode = system->antinodes;
    for (index = 0; index < system->antinode_count && count < 192;
         ++index, ++antinode) {
      if (antinode->enabled &&
          (!antinode->has_special ||
           NuSpecialGetVisibilityFn(&antinode->special_handle))) {
        active[count++] = antinode;
      }
    }
    antinode = dynamic_antinodes;
    for (index = 0; index < 64 && count < 192; ++index, ++antinode) {
      if (antinode->enabled &&
          (!antinode->has_special ||
           NuSpecialGetVisibilityFn(&antinode->special_handle))) {
        active[count++] = antinode;
      }
    }
    if (count != 0) {
      for (index = 0; index < object_count; ++index) {
        object = objects[index];
        {
          u32 flags = object->flags_low;
          if (flags & 0x20000) {
            continue;
          }
          if (flags & 0x80) {
            continue;
          }
        }
        for (obstacle = 0; obstacle < count; ++obstacle) {
          antinode = active[obstacle];
          if (NuSpecialExistsFn(&object->collision_special) &&
              NuSpecialCompare(&object->collision_special,
                               &antinode->special_handle)) {
            continue;
          }
          if (((u64)1 << object->object_id) & antinode->object_mask) {
            continue;
          }
          radius = object->ai->mover_height + antinode->radius;
          difference.x = object->ai->movement_position.x - antinode->position.x;
          if (difference.x > radius || difference.x < -radius) {
            continue;
          }
          difference.z = object->ai->movement_position.z - antinode->position.z;
          if (difference.z > radius || difference.z < -radius ||
              object->collision_min_y > antinode->max_y) {
            continue;
          }
          if (!(antinode->min_y > object->collision_max_y)) {
            checkantinodefns[antinode->type](object, antinode, &difference,
                                             radius);
          }
        }
      }
    }
  }
  AIAntinodeCullSingleFrame();
}

// FUNCTION: LEGOBATMAN 0x006a8800
void FUN_006a8800(AISYSV *system, i32 object_count, APIOBJECT **objects,
                  i32 *immovable, f32 delta_time) {
  i32 index;
  i32 first_index;
  i32 second_index;
  i32 first_fixed;
  i32 second_fixed;
  APIOBJECT *first;
  APIOBJECT *second;
  NUVEC difference;
  f32 radius;
  f32 distance;
  f32 overlap;

  for (index = 0; index < object_count; ++index) {
    first = objects[index];
    first->ai->antinode_timer -= delta_time;
    if (first->ai->antinode_timer < 0.0f) {
      first->ai->antinode_timer = 0.0f;
    }
  }
  for (first_index = 0; first_index < object_count - 1; ++first_index) {
    first = objects[first_index];
    for (second_index = first_index + 1; second_index < object_count;
         ++second_index) {
      second = objects[second_index];
      radius = first->ai->mover_height + second->ai->mover_height;
      if (first->collision_link == second || second->collision_link == first) {
        second_fixed = first_fixed = 1;
      } else {
        first_fixed = immovable[first_index];
        second_fixed = immovable[second_index];
      }
      if (first->flags_low & 0x80) {
        first_fixed = 1;
      }
      if (second->flags_low & 0x80) {
        second_fixed = 1;
      }
      if (first_fixed && second_fixed) {
        continue;
      }
      difference.x =
          first->ai->movement_position.x - second->ai->movement_position.x;
      if (difference.x > radius || difference.x < -radius) {
        continue;
      }
      difference.z =
          first->ai->movement_position.z - second->ai->movement_position.z;
      if (difference.z > radius || difference.z < -radius) {
        continue;
      }
      if (first->collision_min_y > second->collision_max_y ||
          second->collision_min_y > first->collision_max_y) {
        continue;
      }
      distance =
          NuFsqrt(difference.x * difference.x + difference.z * difference.z);
      if (!(distance < radius)) {
        continue;
      }
      difference.y = 0.0f;
      overlap = radius - distance;
      if (first_fixed) {
        NuVecScale(&difference, &difference, overlap / distance);
        NuVecSub(&second->ai->movement_position, &second->ai->movement_position,
                 &difference);
      } else if (second_fixed) {
        NuVecScale(&difference, &difference, overlap / distance);
        NuVecAdd(&first->ai->movement_position, &first->ai->movement_position,
                 &difference);
      } else {
        NuVecScale(&difference, &difference, overlap / distance);
        NuVecSub(&second->ai->movement_position, &second->ai->movement_position,
                 &difference);
      }
      if (first->ai->antinode_timer > Unk_99e29c &&
          second->ai->antinode_timer > Unk_99e29c) {
        if (first->ai->antinode_timer > second->ai->antinode_timer) {
          second->ai->antinode_timer = first->ai->antinode_timer;
          second->ai->antinode_clockwise = first->ai->antinode_clockwise;
        } else {
          first->ai->antinode_timer = second->ai->antinode_timer;
          first->ai->antinode_clockwise = second->ai->antinode_clockwise;
        }
      } else if (second->ai->antinode_timer > Unk_99e29c) {
        first->ai->antinode_timer = second->ai->antinode_timer;
        first->ai->antinode_clockwise = second->ai->antinode_clockwise;
      } else if (first->ai->antinode_timer > 0.0f) {
        second->ai->antinode_timer = first->ai->antinode_timer;
        second->ai->antinode_clockwise = first->ai->antinode_clockwise;
      }
      if ((first->motion_flags ^ second->motion_flags) & 1) {
        first->ai->flags |= 0x4000;
        second->ai->flags |= 0x4000;
      }
    }
  }
  FUN_006a85a0(system, object_count, objects, immovable);
}

// FUNCTION: LEGOBATMAN 0x006a8cb0
void FUN_006a8cb0(AISYSV *system, i32 object_count, APIOBJECT **objects,
                  i32 *immovable, f32 delta_time) {
  i32 index;
  i32 first_index;
  i32 second_index;
  i32 first_fixed;
  i32 second_fixed;
  APIOBJECT *first;
  APIOBJECT *second;
  NUVEC difference;
  f32 radius;
  f32 distance;
  f32 overlap;

  for (index = 0; index < object_count; ++index) {
    first = objects[index];
    first->ai->antinode_timer -= delta_time;
    if (first->ai->antinode_timer < 0.0f) {
      first->ai->antinode_timer = 0.0f;
    }
  }
  for (first_index = 0; first_index < object_count - 1; ++first_index) {
    first = objects[first_index];
    for (second_index = first_index + 1; second_index < object_count;
         ++second_index) {
      second = objects[second_index];
      radius = first->ai->mover_height + second->ai->mover_height;
      difference.x =
          first->ai->movement_position.x - second->ai->movement_position.x;
      if (difference.x > radius || difference.x < -radius) {
        continue;
      }
      difference.z =
          first->ai->movement_position.z - second->ai->movement_position.z;
      if (difference.z > radius || difference.z < -radius) {
        continue;
      }
      if (first->collision_min_y > second->collision_max_y ||
          second->collision_min_y > first->collision_max_y) {
        continue;
      }
      if (first->collision_link == second || second->collision_link == first) {
        continue;
      }
      if (immovable != NULL) {
        first_fixed = immovable[first_index];
        second_fixed = immovable[second_index];
      } else {
        first_fixed = 0;
        second_fixed = 0;
      }
      if (first->ai->dont_avoid_character == second) {
        first_fixed = 1;
      }
      if (second->ai->dont_avoid_character == first) {
        second_fixed = 1;
      }
      if (first->flags_low & 0x80) {
        first_fixed = 1;
      }
      if (second->flags_low & 0x80) {
        second_fixed = 1;
      }
      if (second->collision_priority < first->collision_priority) {
        first_fixed = 1;
      } else if (second->collision_priority > first->collision_priority) {
        second_fixed = 1;
      } else {
        continue;
      }
      if (first_fixed && second_fixed) {
        continue;
      }
      distance =
          NuFsqrt(difference.x * difference.x + difference.z * difference.z);
      if (!(distance < radius)) {
        continue;
      }
      difference.y = 0.0f;
      overlap = radius - distance;
      if (first_fixed) {
        if (first->collision_priority > second->resolved_collision_priority) {
          NuVecScale(&difference, &difference, NuFdiv(overlap, distance));
          NuVecSub(&second->ai->movement_position,
                   &second->ai->movement_position, &difference);
          second->resolved_collision_priority = first->collision_priority;
        }
      } else if (second_fixed) {
        if (second->collision_priority > first->resolved_collision_priority) {
          NuVecScale(&difference, &difference, NuFdiv(overlap, distance));
          NuVecAdd(&first->ai->movement_position, &first->ai->movement_position,
                   &difference);
          first->resolved_collision_priority = second->collision_priority;
        }
      } else {
        AIDebugUnk006a10a0();
        NuVecScale(&difference, &difference, NuFdiv(overlap, distance));
        NuVecSub(&second->ai->movement_position, &second->ai->movement_position,
                 &difference);
      }
      if (first->ai->antinode_timer > Unk_99e29c &&
          second->ai->antinode_timer > Unk_99e29c) {
        if (first->ai->antinode_timer > second->ai->antinode_timer) {
          second->ai->antinode_timer = first->ai->antinode_timer;
          second->ai->antinode_clockwise = first->ai->antinode_clockwise;
        } else {
          first->ai->antinode_timer = second->ai->antinode_timer;
          first->ai->antinode_clockwise = second->ai->antinode_clockwise;
        }
      } else if (second->ai->antinode_timer > Unk_99e29c) {
        first->ai->antinode_timer = second->ai->antinode_timer;
        first->ai->antinode_clockwise = second->ai->antinode_clockwise;
      } else if (first->ai->antinode_timer > 0.0f) {
        second->ai->antinode_timer = first->ai->antinode_timer;
        second->ai->antinode_clockwise = first->ai->antinode_clockwise;
      }
      if ((first->motion_flags ^ second->motion_flags) & 1) {
        first->ai->flags |= 0x4000;
        second->ai->flags |= 0x4000;
      }
    }
  }
  FUN_006a85a0(system, object_count, objects, immovable);
}

// FUNCTION: LEGOBATMAN 0x006a9230
void FUN_006a9230(AISYSV *system, i32 object_count, APIOBJECT **objects,
                  i32 *immovable, f32 delta_time) {
  i32 index;
  i32 first_index;
  i32 second_index;
  i32 first_fixed;
  i32 second_fixed;
  APIOBJECT *first;
  APIOBJECT *second;
  NUVEC difference;
  f32 radius;
  f32 distance;
  f32 overlap;

  for (index = 0; index < object_count; ++index) {
    first = objects[index];
    first->ai->antinode_timer -= delta_time;
    if (first->ai->antinode_timer < 0.0f) {
      first->ai->antinode_timer = 0.0f;
    }
  }
  for (first_index = 0; first_index < object_count - 1; ++first_index) {
    first = objects[first_index];
    for (second_index = first_index + 1; second_index < object_count;
         ++second_index) {
      second = objects[second_index];
      radius = first->ai->mover_height + second->ai->mover_height;
      if (first->collision_link == second || second->collision_link == first) {
        second_fixed = first_fixed = 1;
      } else {
        first_fixed = immovable[first_index];
        second_fixed = immovable[second_index];
      }
      if (first->flags_low & 0x80) {
        first_fixed = 1;
      }
      if (second->flags_low & 0x80) {
        second_fixed = 1;
      }
      if (first_fixed && second_fixed) {
        continue;
      }
      difference.x =
          first->ai->movement_position.x - second->ai->movement_position.x;
      if (difference.x > radius || difference.x < -radius) {
        continue;
      }
      difference.z =
          first->ai->movement_position.z - second->ai->movement_position.z;
      if (difference.z > radius || difference.z < -radius) {
        continue;
      }
      difference.y =
          first->ai->movement_position.y - second->ai->movement_position.y;
      if (difference.y > radius || difference.y < -radius) {
        continue;
      }
      distance =
          NuFsqrt(difference.x * difference.x + difference.y * difference.y +
                  difference.z * difference.z);
      if (!(distance < radius)) {
        continue;
      }
      overlap = radius - distance;
      if (first_fixed) {
        NuVecScale(&difference, &difference, overlap / distance);
        NuVecSub(&second->ai->movement_position, &second->ai->movement_position,
                 &difference);
      } else if (second_fixed) {
        NuVecScale(&difference, &difference, overlap / distance);
        NuVecAdd(&first->ai->movement_position, &first->ai->movement_position,
                 &difference);
      } else {
        NuVecScale(&difference, &difference, overlap / distance);
        NuVecSub(&second->ai->movement_position, &second->ai->movement_position,
                 &difference);
      }
      if ((first->motion_flags ^ second->motion_flags) & 1) {
        first->ai->flags |= 0x4000;
        second->ai->flags |= 0x4000;
      }
    }
  }
  FUN_006a85a0(system, object_count, objects, immovable);
}

// FUNCTION: LEGOBATMAN 0x006a9610
static void AISysResetPathSearchConnectionChecks(AIPATH *path) {
  if (path == NULL || path->nodes == NULL || path->node_count == 0)
    return;
  path->search_checksum++;
  if (path->search_checksum == 0)
    path->search_checksum = 1;
  path->search_reset_node++;
  if (path->search_reset_node >= path->node_count)
    path->search_reset_node = 0;
  AIPATHNODE *node = &path->nodes[path->search_reset_node];
  for (i32 i = 0; i < node->connection_count; i++)
    node->connections[i]->last_search_checksum = 0;
}

// FUNCTION: LEGOBATMAN 0x006a9670
void AISysCharacterSetPath(AIPACKET *packet, AIPATH *path) {
  i32 route;

  if (packet->path_info.path == path) {
    return;
  }
  memset(&packet->path_info, 0, sizeof(packet->path_info));
  packet->path_info.path = path;
  packet->path_info.path_index = 0xff;
  packet->available_routes = 0;
  packet->inside_path_node = -1;
  packet->current_route = AIPACKET_NO_ROUTE;
  packet->next_route = 0;
  packet->goal_path_node = NULL;
  if (path != NULL) {
    for (route = 0; route < path->route_count; route++) {
      if ((*(u64 *)&path->routes[route].character_mask[0] &
           *(u64 *)&packet->route_mask_low) != 0) {
        packet->available_routes |= (u16)((u64)1 << route);
      }
    }
  }
}

void FUN_006a10b0(char *name, i32 from, i32 to);

// FUNCTION: LEGOBATMAN 0x006a9740
f32 AIPathNodeDistanceToPathNode(AIPATH *path, i32 start_node,
                                 i32 destination_node, i32 route_index,
                                 u32 excluded_route_mask) {
  AIPATHNODE *nodes;
  AIPATHNODE *node;
  AIPATHNODE *start;
  AIPATHNODE *destination;
  AIPATHCNX *connection;
  AIPATHCNX *previous_connection = NULL;
  AIPATHROUTE *route = NULL;
  f32 *cached_distance = NULL;
  f32 distance = 0.0f;
  i32 node_index;

  if (path->route_matrix == NULL) {
    return FLT_MAX;
  }
  if (start_node == destination_node) {
    return distance;
  }
  start = &path->nodes[start_node];
  destination = &path->nodes[destination_node];
  if (excluded_route_mask == 0 && route_index == AIPACKET_NO_ROUTE) {
    if (start->distance_cache_nodes[0] == destination_node) {
      return start->distance_cache[0];
    }
    if (start->distance_cache_nodes[1] == destination_node) {
      return start->distance_cache[1];
    }
    start->distance_cache_nodes[1] = start->distance_cache_nodes[0];
    start->distance_cache[1] = start->distance_cache[0];
    start->distance_cache_nodes[0] = (u8)destination_node;
    cached_distance = &start->distance_cache[0];
    *cached_distance = distance;
  }
  nodes = path->nodes;
  node_index = start - nodes;
  node = start;
  if (route_index != AIPACKET_NO_ROUTE) {
    route = &path->routes[route_index];
    if (((u64)start->route_membership_mask & ((u64)1 << route_index)) == 0) {
      return FLT_MAX;
    }
  }

  while (node != destination) {
    i32 connection_index = 0xff;
    if (route != NULL) {
      if (((u64)destination->route_membership_mask & ((u64)1 << route_index)) !=
          0) {
        if (route->node_routes[node_index] < route->route_count &&
            route->node_routes[destination_node] < route->route_count) {
          connection_index =
              route->route_nodes[route->node_routes[node_index]]
                                [route->node_routes[destination_node]];
        } else {
          FUN_006a10b0(route->name, node_index, destination_node);
        }
      } else {
        f32 nearest = FLT_MAX;
        i32 index;
        for (index = 0; index < route->exit_node_count; ++index) {
          f32 first = route->exit_nodes[index] == start_node
                          ? 0.0f
                          : AIPathNodeDistanceToPathNode(
                                path, start_node, route->exit_nodes[index],
                                route_index, 0);
          f32 second =
              route->exit_nodes[index] == destination_node
                  ? 0.0f
                  : AIPathNodeDistanceToPathNode(
                        path, route->exit_nodes[index], destination_node,
                        AIPACKET_NO_ROUTE, (u32)((u64)1 << route_index));
          f32 candidate;
          if (first != FLT_MAX && second != FLT_MAX) {
            candidate = second + first;
          } else {
            candidate = FLT_MAX;
          }
          if (candidate < nearest) {
            nearest = candidate;
          }
        }
        if (nearest != FLT_MAX) {
          distance += nearest;
          break;
        }
        if (cached_distance != NULL) {
          *cached_distance = FLT_MAX;
        }
        return FLT_MAX;
      }
    } else {
      connection_index = path->route_matrix[node_index][destination_node];
    }
    if (connection_index == 0xff) {
      if (cached_distance != NULL) {
        *cached_distance = FLT_MAX;
      }
      return FLT_MAX;
    }
    connection = node->connections[connection_index];
    if (connection == NULL) {
      return FLT_MAX;
    }
    if ((connection->route_mask & excluded_route_mask) != 0) {
      if (cached_distance != NULL) {
        *cached_distance = FLT_MAX;
      }
      return FLT_MAX;
    }
    if (previous_connection == connection) {
      break;
    }
    previous_connection = connection;
    // The casts keep the C++ conditional from being a u8 lvalue (C has none).
    node_index = node_index == connection->node_indices[0]
                     ? (i32)connection->node_indices[1]
                     : (i32)connection->node_indices[0];
    distance += connection->distance;
    node = &nodes[node_index];
  }
  if (cached_distance != NULL) {
    *cached_distance = distance;
  }
  return distance;
}

// FUNCTION: LEGOBATMAN 0x006a9ac0
AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name) {
  if (sys != NULL) {
    for (i32 i = 0; i < sys->locator_count; ++i) {
      if (NuStrICmp(sys->locators[i].name, name) == 0)
        return &sys->locators[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a9b20
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name) {
  if (system != NULL) {
    for (i32 index = 0; index < system->locator_set_count; ++index) {
      if (NuStrICmp(system->locator_sets[index].name, name) == 0)
        return &system->locator_sets[index];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a9b90
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name) {
  if (sys != NULL) {
    for (i32 i = 0; i < sys->area_count; ++i) {
      AIAREA_s *area = &sys->areas[i];
      if (NuStrICmp(name, area->name) == 0)
        return area;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a9bf0
AIPATH_s *AISysFindPath(AISYS_s *sys, char *name) {
  if (sys != NULL && sys->path_sys != NULL) {
    for (i32 i = 0; i < sys->path_sys->path_count; ++i) {
      if (NuStrICmp(sys->path_sys->paths[i]->name, name) == 0)
        return sys->path_sys->paths[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a9c50
AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name) {
  if (path != NULL || (system != NULL && system->path_sys != NULL &&
                       system->path_sys->path_count != 0 &&
                       (path = system->path_sys->active_path) != NULL)) {
    for (i32 index = 0; index < path->node_count; ++index) {
      if (path->nodes[index].name != NULL &&
          NuStrICmp(path->nodes[index].name, name) == 0)
        return &path->nodes[index];
    }
  }
  return NULL;
}

struct AIPATHCNXTYPE_s {
  u32 connection_flag;   // 0x00
  void *context;         // 0x04
  char name[0x40];       // 0x08
  char short_name[0x20]; // 0x48
  u32 flags;             // 0x68
};

// GLOBAL: LEGOBATMAN 0x00ad4548
static AIPATHCNXTYPE_s aipathcnxtypes[32];

// GLOBAL: LEGOBATMAN 0x00ad52c8
static i32 naipathcnxtypes;

// FUNCTION: LEGOBATMAN 0x006a5fe0
void AISysClearAllPathCnxTypes(void) {
  naipathcnxtypes = 0;
  memset(aipathcnxtypes, 0, sizeof(aipathcnxtypes));
}

// FUNCTION: LEGOBATMAN 0x006a6000
// VC8 drops calls to an empty static unless some call in the TU passes it a
// pointer argument (see NuMtlSetCurrentRenderPlane); needs that caller first.
void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag,
                              void *context, u32 flags) {
  if (name == NULL || strlen(name) >= 0x40 || connection_flag == 0 ||
      naipathcnxtypes >= 32) {
    AIDebugUnk006a10a0();
    return;
  }
  for (i32 i = 0; i < naipathcnxtypes; i++) {
    if (aipathcnxtypes[i].connection_flag & connection_flag)
      AIDebugUnk006a10a0();
  }
  AIPATHCNXTYPE_s *type = &aipathcnxtypes[naipathcnxtypes++];
  strcpy(type->name, name);
  strcpy(type->short_name, short_name);
  type->connection_flag = connection_flag;
  type->context = context;
  type->flags = flags;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_aistate_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_aistate_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_aistate_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_4_aistate_unk(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_006a1180(f32 a) { return NuASin(a); }

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_006a13c0(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_006a1450(f32 *v) {
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_006a1420(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMinInline(v, v + 4, v + 8);
  NuVecMaxInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006a1130(f32 *v, i32 i) {
  v[1] = (f32)NuAngSubInline(i, (i32)v[0]);
}

// GLOBAL: LEGOBATMAN 0x00ad4524
extern i32 g_scriptErrorLevel;

// FUNCTION: LEGOBATMAN 0x006a17e0
extern "C" void SetScriptErrorLevel(u32 level) {
  if (level <= 2u) {
    *(u32 *)0xad4524 = level;
  }
}

extern f32 AIPathConnectionMargin;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuLineLineIntersect(NUVEC *pnt0, NUVEC *v0, NUVEC *pnt1, NUVEC *v1, f32 *s,
                        f32 *t);
i32 NuAngAdd(i32 a, i32 b);
i32 NuAngSub(i32 a, i32 b);
#define PCPathArcSine(x) ((i16)NuASin(x))

// FUNCTION: LEGOBATMAN 0x006a9cd0
void *AIPAthFindPathCnx(AISYS_s *system, AIPATH_s *path, char *from_name,
                        char *to_name, i32 *direction) {
  AIPATHNODE_s *from;
  AIPATHNODE_s *to;
  i32 to_index;
  i32 index;
  if (path == NULL) {
    if (system == NULL || system->path_sys == NULL ||
        system->path_sys->path_count == 0)
      return NULL;
    path = system->path_sys->active_path;
  }
  if (path != NULL) {
    from = AIPathFindNode(system, path, from_name);
    to = AIPathFindNode(system, path, to_name);
    if (from == NULL || to == NULL || from == to)
      return NULL;
    to_index = to - path->nodes;
    for (index = 0; index < from->connection_count; ++index) {
      if (from->connections[index]->idx0 == to_index) {
        *direction = 1;
        return from->connections[index];
      }
      if (from->connections[index]->idx1 == to_index) {
        *direction = 0;
        return from->connections[index];
      }
    }
  }
  return NULL;
}

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a9da0
AIPATHCNXIDX_s *AIPathFindPathCnxFromIX(AISYS_s *system, AIPATH_s *path,
                                        u8 from_index, u8 to_index) {
  AIPATHNODE_s *node;
  i32 index;
  if (path == NULL) {
    if (system == NULL || system->path_sys == NULL ||
        system->path_sys->path_count == 0) {
      return NULL;
    }
    path = system->path_sys->active_path;
  }
  if (path != NULL && from_index < path->node_count) {
    node = &path->nodes[from_index];
    if (from_index != to_index) {
      for (index = 0; index < node->connection_count; ++index) {
        if (node->connections[index]->idx0 == to_index ||
            node->connections[index]->idx1 == to_index) {
          return node->connections[index];
        }
      }
    }
  }
  return NULL;
}

struct AIRoutePathView {
  char pad0[0x14];
  u8 route_count;
};
struct AIRoutePacketView {
  char pad0[0x13a];
  u16 available_routes;
  u8 current_route;
  u8 next_route;
  char pad13e[0x158 - 0x13e];
  struct {
    AIRoutePathView *path;
    AIPATHCNX *connection;
  } path_info;
};

struct AINodeAnimView {
  char pad0[0x40];
  f32 tfactor; // 0x40
  char pad44[0xc];
  u8 flags; // 0x50
};
f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

// FUNCTION: LEGOBATMAN 0x006a9e20
void AIPathNodeBeenMoved(void *context, AIPATH *path, AIPATHNODE *node) {
  i32 node_index;
  i32 index;
  AIPATHCNX *connection;
  AIPATHNODE *other;
  NUVEC delta;

  node_index = node - path->nodes;
  node->min_height = node->min_height_offset + node->position.y;
  node->max_height = node->max_height_offset + node->position.y;
  for (index = 0; index < node->connection_count; ++index) {
    connection = node->connections[index];
    if (connection->node_indices[0] == node_index) {
      other = &path->nodes[connection->node_indices[1]];
      connection->horizontal_distance =
          NuVecXZDist(&other->position, &node->position, &delta);
      connection->rotation = (i16)(i32)(NuAtan2(delta.x, delta.z) * 10430.378f);
    } else {
      other = &path->nodes[connection->node_indices[0]];
      connection->horizontal_distance =
          NuVecXZDist(&node->position, &other->position, &delta);
      connection->rotation = (i16)(i32)(NuAtan2(delta.x, delta.z) * 10430.378f);
    }
    if (connection->max_horizontal_distance != 0.0f) {
      if (connection->horizontal_distance >
          node->radius + connection->max_horizontal_distance + other->radius) {
        connection->traversal_flags[0] |= 0x8000000;
        connection->traversal_flags[1] |= 0x8000000;
      } else {
        connection->traversal_flags[0] &= ~0x8000000;
        connection->traversal_flags[1] &= ~0x8000000;
      }
    }
  }
  node->runtime_flags &= ~0x02;
}

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x006a9f40
void FUN_006a9f40(void *context, AIPATH *path, AIPATHNODE *node) {
  i32 node_index;
  i32 connection_index;
  AIPATHCNX *connection;
  AIPATHNODE *other;
  NUVEC previous_position;
  AINodeAnimView *animation;

  if (node->has_special == 0) {
    return;
  }
  node_index = node - path->nodes;
  if ((path->updated_node_bits[node_index / 8] & (1 << (node_index % 8))) !=
      0) {
    return;
  }
  path->updated_node_bits[node_index / 8] |= 1 << (node_index % 8);

  if ((node->runtime_flags & 0x04) != 0) {
    if (NuSpecialGetVisibilityFn(&node->special_handle) == 0) {
      return;
    }
    node->runtime_flags &= (u8)~0x04;
    for (connection_index = 0; connection_index < node->connection_count;
         ++connection_index) {
      connection = node->connections[connection_index];
      if (connection->node_indices[0] == node_index) {
        other = &path->nodes[connection->node_indices[1]];
      } else {
        other = &path->nodes[connection->node_indices[0]];
      }
      if ((other->runtime_flags & 0x04) == 0) {
        connection->traversal_flags[0] &= ~0x10000000;
        connection->traversal_flags[1] &= ~0x10000000;
      }
    }
  } else if (NuSpecialGetVisibilityFn(&node->special_handle) == 0) {
    if (g_ad6940 == NULL ||
        g_ad6940((AISYS_s *)context, &node->special_handle) == 0) {
      node->runtime_flags |= 0x04;
      for (connection_index = 0; connection_index < node->connection_count;
           ++connection_index) {
        connection = node->connections[connection_index];
        connection->traversal_flags[0] |= 0x10000000;
        connection->traversal_flags[1] |= 0x10000000;
      }
      return;
    }
  }

  previous_position = node->position;
  NuVecMtxTransform((nuvec_s *)&node->position,
                    (nuvec_s *)&node->special_position,
                    NuSpecialGetDrawMtx(&node->special_handle));
  AIPathNodeBeenMoved(context, path, node);

  if (node->position.x != previous_position.x ||
      node->position.y != previous_position.y ||
      node->position.z != previous_position.z ||
      ((animation = (AINodeAnimView *)NuSpecialGetInstAnim(
            &node->special_handle)) != NULL &&
       (animation->flags & 1) != 0 && animation->tfactor != 0.0f)) {
    node->runtime_flags |= 0x02;
  } else {
    node->runtime_flags &= (u8)~0x02;
  }
}
f32 NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta);

// FUNCTION: LEGOBATMAN 0x006aa110
__declspec(noinline) i32 WithinConnection(
    void *context, NUVEC *position, AIPATH *path, AIPATHCNX *connection,
    i32 reserved_check, AIPATHCNX *previous_connection, i32 route_index,
    i32 reserved_ground, AIPathInfoW *path_info, f32 radius, i32 update_once) {
  AIPATHNODE *first;
  AIPATHNODE *second;
  f32 first_radius;
  f32 second_radius;
  i32 narrow;
  NUVEC delta;
  NUVEC local;
  f32 distance_squared;

  if (update_once != 0) {
    if (connection->last_search_checksum == path->search_checksum) {
      return 0;
    }
    connection->last_search_checksum = path->search_checksum;
  }

  if (route_index != AIPACKET_NO_ROUTE && previous_connection != NULL &&
      (((i64)1 << route_index) & connection->route_mask) == 0) {
    AIPATHNODE *shared;

    shared = NULL;
    if (previous_connection->node_indices[0] == connection->node_indices[0]) {
      shared = &path->nodes[previous_connection->node_indices[0]];
    } else if (previous_connection->node_indices[0] ==
               connection->node_indices[1]) {
      shared = &path->nodes[previous_connection->node_indices[0]];
    } else if (previous_connection->node_indices[1] ==
               connection->node_indices[0]) {
      shared = &path->nodes[previous_connection->node_indices[1]];
    } else if (previous_connection->node_indices[1] ==
               connection->node_indices[1]) {
      shared = &path->nodes[previous_connection->node_indices[1]];
    }
    if (shared == NULL ||
        (((i64)1 << route_index) & shared->route_boundary_mask) == 0) {
      return 0;
    }
  }

  first = &path->nodes[connection->node_indices[0]];
  second = &path->nodes[connection->node_indices[1]];
  narrow = 0;
  if (first->radius > radius + AIPathConnectionMargin) {
    first_radius = first->radius - radius;
  } else {
    narrow = 1;
    first_radius = first->radius;
  }
  if (second->radius > radius + AIPathConnectionMargin) {
    second_radius = second->radius - radius;
  } else {
    narrow = 1;
    second_radius = second->radius;
  }

  if (first->has_special != 0 &&
      (path->updated_node_bits[connection->node_indices[0] / 8] &
       (1 << (connection->node_indices[0] % 8))) == 0) {
    FUN_006a9f40(context, path, first);
  }
  if (second->has_special != 0 &&
      (path->updated_node_bits[connection->node_indices[1] / 8] &
       (1 << (connection->node_indices[1] % 8))) == 0) {
    FUN_006a9f40(context, path, second);
  }

  delta.x = position->x - first->position.x;
  delta.z = position->z - first->position.z;
  NuVecRotateY(&local, &delta, -connection->rotation);

  if (connection->horizontal_distance < NuFabs(second_radius - first_radius)) {
    if (second_radius > first_radius) {
      first = second;
      first_radius = second_radius;
    }
    if (position->y < first->min_height || position->y > first->max_height) {
      return 0;
    }
    delta.x = position->x - first->position.x;
    delta.z = position->z - first->position.z;
    distance_squared = delta.x * delta.x + delta.z * delta.z;
    if (distance_squared <= first_radius * first_radius) {
      if (path_info != NULL) {
        path_info->narrow_path = narrow;
        path_info->on_path = 1;
        path_info->direction = 0;
        path_info->connection = connection;
        path_info->distance = local.z / connection->horizontal_distance;
        path_info->width = local.x;
      }
      return 1;
    }
    return 0;
  } else {
    i32 intersection_angle;
    NUVEC wall;
    NUVEC offset;

    if (local.x < 0.0f) {
      if (-local.x > first_radius && -local.x > second_radius) {
        return 0;
      }
    } else {
      if (local.x > first_radius && local.x > second_radius) {
        return 0;
      }
    }
    if (local.z < -first_radius) {
      return 0;
    }
    if (local.z > connection->horizontal_distance + second_radius) {
      return 0;
    }

    intersection_angle = PCPathArcSine((second_radius - first_radius) /
                                       connection->horizontal_distance);
    wall = local;
    if (wall.x < 0.0f) {
      wall.x = -wall.x;
    }
    NuVecRotateY(&wall, &wall, -intersection_angle);

    if (wall.z < 0.0f) {
      if (position->y < first->min_height || position->y > first->max_height) {
        return 0;
      }
      if (NuVecXZDistSqr(position, &first->position, &offset) <=
          first_radius * first_radius) {
        if (path_info != NULL) {
          path_info->narrow_path = narrow;
          path_info->on_path = 1;
          path_info->direction = 0;
          path_info->connection = connection;
          path_info->distance = local.z / connection->horizontal_distance;
          path_info->width = local.x;
        }
        return 1;
      }
      return 0;
    } else {
      f32 end_circle =
          NuCosApprox(intersection_angle) * connection->horizontal_distance;

      if (wall.z > end_circle) {
        if (position->y < second->min_height ||
            position->y > second->max_height) {
          return 0;
        }
        if (NuVecXZDistSqr(position, &second->position, &offset) <=
            second_radius * second_radius) {
          if (path_info != NULL) {
            path_info->narrow_path = narrow;
            path_info->on_path = 1;
            path_info->direction = 0;
            path_info->connection = connection;
            path_info->distance = local.z / connection->horizontal_distance;
            path_info->width = local.x;
          }
          return 1;
        }
        return 0;
      } else {
        f32 minimum;
        f32 maximum;

        if (local.z < first_radius) {
          minimum = first->min_height;
          maximum = first->max_height;
          if (local.z > connection->horizontal_distance - second_radius) {
            if (second->min_height < minimum) {
              minimum = second->min_height;
            }
            if (second->max_height > maximum) {
              maximum = second->max_height;
            }
          }
        } else if (local.z > connection->horizontal_distance - second_radius) {
          minimum = second->min_height;
          maximum = second->max_height;
        } else {
          f32 fraction =
              (local.z - first_radius) / (connection->horizontal_distance -
                                          (first_radius + second_radius));
          minimum = second->min_height * fraction +
                    first->min_height * (1.0f - fraction);
          maximum = second->max_height * fraction +
                    first->max_height * (1.0f - fraction);
        }
        if (position->y < minimum || position->y > maximum) {
          return 0;
        }
        if (!(first_radius > wall.x)) {
          return 0;
        }
      }
    }
  }

  if (path_info != NULL) {
    path_info->narrow_path = narrow;
    path_info->on_path = 1;
    path_info->direction = 0;
    path_info->connection = connection;
    path_info->distance = local.z / connection->horizontal_distance;
    path_info->width = local.x;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006aa760
void AISysFindRoute(AIRoutePacketView *packet) {
  u8 route_count = packet->path_info.path->route_count;
  i32 start_route;
  i32 route;

  if (route_count == 0 || packet->path_info.connection == NULL) {
    return;
  }
  if ((u16)(packet->path_info.connection->route_mask &
            packet->available_routes) == 0) {
    return;
  }

  start_route = packet->next_route;
  if (start_route < 0 || start_route >= route_count) {
    start_route = 0;
  }
  route = start_route;
  do {
    if ((((u64)1 << route) & (u16)(packet->path_info.connection->route_mask &
                                   packet->available_routes)) != 0) {
      packet->current_route = (u8)route;
      packet->next_route = (u8)(route + 1);
      return;
    }
    ++route;
    if (route >= route_count) {
      route = 0;
    }
  } while (route != start_route);
}

// FUNCTION: LEGOBATMAN 0x006aa800
void AISysCharacterSetPathCnx(AIPACKET *packet, NUVEC *position,
                              AIPATHCNX *connection, i32 direction) {
  AIPACKET *path_packet = packet;
  AIPATH *path;
  u32 connection_flags;

  if (connection == NULL || path_packet->owner == NULL) {
    path_packet->path_info.connection = connection;
    path_packet->current_route = AIPACKET_NO_ROUTE;
    path_packet->next_route = 0;
    return;
  }

  if (path_packet->path_info.connection == connection &&
      path_packet->path_info.direction == direction &&
      (!path_packet->path_info.on_path ||
       path_packet->path_info.route_checked)) {
    return;
  }

  connection_flags = connection->traversal_flags[direction];
  if (connection_flags != 0) {
    if ((connection_flags & 0x98000000) != 0) {
      AISysFindRoute((AIRoutePacketView *)packet);
      return;
    }
    if ((path_packet->capabilities & connection_flags) == 0) {
      return;
    }
  }

  if (path_packet->path_info.connection != connection ||
      path_packet->path_info.direction != direction) {
    AIPATHNODE *node;
    NUVEC delta;
    NUVEC rotated;

    path_packet->path_info.direction = (u8)direction;
    path_packet->path_info.connection = connection;
    path_packet->path_update_flag = 0;
    path = path_packet->path_info.path;
    node = &path->nodes[connection->node_indices[0]];
    delta.x = position->x - node->position.x;
    delta.z = position->z - node->position.z;
    NuVecRotateY(&rotated, &delta, -connection->rotation);
    path_packet->path_info.distance =
        rotated.z / connection->horizontal_distance;
    path_packet->path_info.width = rotated.x;
    path_packet->path_info.route_checked = 0;
  }

  if (path_packet->path_info.on_path && !path_packet->path_info.route_checked) {
    if (path_packet->current_route != AIPACKET_NO_ROUTE) {
      if ((path_packet->path_info.connection->route_mask &
           ((u64)1 << path_packet->current_route)) == 0) {
        path_packet->current_route = AIPACKET_NO_ROUTE;
      }
    }
    if (path_packet->current_route == AIPACKET_NO_ROUTE) {
      AISysFindRoute((AIRoutePacketView *)packet);
    }
    path_packet->path_info.route_checked = 1;
  }
}

f32 AIPathNodeDistanceToPathNode(AIPATH *path, i32 start_node,
                                 i32 destination_node, i32 route_index,
                                 u32 excluded_route_mask);

i32 WithinConnection(void *context, NUVEC *position, AIPATH *path,
                     AIPATHCNX *connection, i32 reserved_check,
                     AIPATHCNX *previous_connection, i32 route_index,
                     i32 reserved_ground, AIPathInfoW *path_info, f32 radius,
                     i32 update_once);

f32 NuLineSegToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point,
                              NUVEC *closest);

// FUNCTION: LEGOBATMAN 0x006aa980
void AISysGetPathPosEx(AISYS_s *system, NUVEC *position, AIPathInfoW *info,
                       AIPATH *path, i32 checks, i32 search_all_paths,
                       f32 *nearest_distance_squared) {
  AIPATHCNX *current;
  AIPATHNODE *node;
  i32 index;
  i32 remaining;
  info->flags_word &= 0xfffe;
  if (system == NULL || system->path_sys == NULL ||
      system->path_sys->path_count == 0) {
    return;
  }
  if (search_all_paths != 0) {
    if (info->path == NULL) {
      info->path = (AIPATH *)system->path_sys->paths[0];
      info->connection = NULL;
      info->next_check = 0;
    }
    path = info->path;
  } else {
    if (path == NULL) {
      path = (AIPATH *)system->path_sys->active_path;
    }
    if (info->path != path) {
      info->path = path;
      info->connection = NULL;
      info->next_check = 0;
    }
  }
  AISysResetPathSearchConnectionChecks(info->path);
  current = info->connection;
  if (current != NULL) {
    if (WithinConnection(system, position, path, current, 1, NULL,
                         AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
      return;
    }
    node = &info->path->nodes[current->node_indices[info->direction]];
    for (index = 0; index < node->connection_count; ++index) {
      AIPATHCNX *candidate = node->connections[index];
      if (candidate != current &&
          WithinConnection(system, position, path, candidate, 1, NULL,
                           AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
        return;
      }
    }
    node = &info->path->nodes[current->node_indices[info->direction == 0]];
    for (index = 0; index < node->connection_count; ++index) {
      AIPATHCNX *candidate = node->connections[index];
      if (candidate != current &&
          WithinConnection(system, position, path, candidate, 1, NULL,
                           AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
        return;
      }
    }
  }
  if (search_all_paths == 0) {
    remaining = checks;
    if (remaining > info->path->node_count) {
      remaining = info->path->node_count;
    }
    while (remaining != 0) {
      node = &info->path->nodes[info->next_check];
      for (index = 0; index < node->connection_count; ++index) {
        AIPATHCNX *candidate = node->connections[index];
        if (candidate != NULL &&
            WithinConnection(system, position, path, candidate, 1, NULL,
                             AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
          return;
        }
      }
      info->next_check = (info->next_check + 1) % info->path->node_count;
      --remaining;
    }
  } else {
    AIPATH *saved_path = info->path;
    AIPATHCNX *saved_connection = info->connection;
    i32 saved_direction = info->direction;
    u8 start_path;
    u16 start_node;
    i32 inside_extents;
    if (info->path_index == -1 || info->path_index == 0xff) {
      info->path_index = saved_path->index;
    }
    if (info->path_index >= system->path_sys->path_count) {
      info->path_index = 0;
    }
    info->path = (AIPATH *)system->path_sys->paths[info->path_index];
    if (info->next_check >= info->path->node_count) {
      info->next_check = 0;
    }
    AISysResetPathSearchConnectionChecks(info->path);
    start_path = info->path_index;
    start_node = info->next_check;
    inside_extents = 0;
    remaining = checks;
    while (remaining != 0) {
      if (inside_extents == 0) {
        inside_extents = AIPathCheckExtents(info->path, position);
      }
      if (inside_extents != 0) {
        node = &info->path->nodes[info->next_check];
        for (index = 0; index < node->connection_count; ++index) {
          AIPATHCNX *candidate = node->connections[index];
          if (WithinConnection(system, position, info->path, candidate, 1, NULL,
                               AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
            return;
          }
          if (nearest_distance_squared != NULL) {
            AIPATHCNX *connection = node->connections[index];
            f32 distance = NuLineSegToPointDistSqrEx(
                &info->path->nodes[connection->node_indices[0]].position,
                &info->path->nodes[connection->node_indices[1]].position,
                position, NULL);
            if (distance < *nearest_distance_squared) {
              *nearest_distance_squared = distance;
              saved_path = info->path;
              saved_connection = candidate;
            }
          }
        }
      }
      ++info->next_check;
      if (info->next_check >= info->path->node_count || inside_extents == 0) {
        info->next_check = 0;
        ++info->path_index;
        if (info->path_index >= system->path_sys->path_count) {
          info->path_index = 0;
        }
        info->path = (AIPATH *)system->path_sys->paths[info->path_index];
        info->connection = NULL;
        AISysResetPathSearchConnectionChecks(info->path);
        inside_extents = 0;
      }
      --remaining;
      if (info->path_index == start_path && info->next_check == start_node) {
        break;
      }
    }
    info->path = saved_path;
    info->connection = saved_connection;
    info->direction = saved_direction;
    if (info->next_check >= info->path->node_count) {
      info->next_check = info->path->node_count - 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006aae30
static AIPATHCNX *GetNextConnection(const AIPACKET *packet, i32 *direction) {
  i32 node_index;
  AIPATHNODE *node;
  u32 destination;
  AIPATHCNX *connection = NULL;
  i32 connection_index;
  u8 route_index;
  AIPATHROUTE *route;
  i32 next_node = 0;
  f32 nearest;
  i32 index;
  f32 first;
  f32 second;
  f32 distance;

  if (packet->goal_path_node == NULL) {
    return NULL;
  }
  if (packet->path_info.connection == NULL) {
    return NULL;
  }
  node_index = packet->path_info.connection
                   ->node_indices[packet->path_info.direction == 0];
  node = &packet->path_info.path->nodes[node_index];
  destination = packet->goal_path_node - packet->path_info.path->nodes;
  if (destination > 0xff) {
    return NULL;
  }
  connection_index =
      packet->path_info.path->route_matrix[node_index][destination];
  if (connection_index < node->connection_count) {
    connection = node->connections[connection_index];
    *direction = connection->node_indices[0] != node_index;
  }
  route_index = packet->current_route;
  if (route_index != AIPACKET_NO_ROUTE) {
    if ((((u64)1 << route_index) & node->route_membership_mask) == 0) {
      return NULL;
    }
    if ((((u64)1 << route_index) & node->route_boundary_mask) == 0 ||
        (connection != NULL &&
         (((u64)1 << route_index) & connection->route_mask) != 0)) {
      route = &packet->path_info.path->routes[packet->current_route];
      connection = NULL;
      if ((((u64)1 << packet->current_route) &
           packet->path_info.path->nodes[destination].route_membership_mask) !=
          0) {
        connection_index = route->route_nodes[route->node_routes[node_index]]
                                             [route->node_routes[destination]];
      } else {
        nearest = FLT_MAX;
        for (index = 0; index < route->exit_node_count; ++index) {
          first = AIPathNodeDistanceToPathNode(
              packet->path_info.path, node_index, route->exit_nodes[index],
              packet->current_route, 0);
          second = AIPathNodeDistanceToPathNode(
              packet->path_info.path, route->exit_nodes[index], destination,
              AIPACKET_NO_ROUTE, (u32)((u64)(1) << packet->current_route));
          if (first != FLT_MAX && second != FLT_MAX) {
            distance = first + second;
          } else {
            distance = FLT_MAX;
          }
          if (distance < nearest) {
            nearest = distance;
            next_node = route->exit_nodes[index];
          }
        }
        if (nearest != FLT_MAX) {
          connection_index = route->route_nodes[route->node_routes[node_index]]
                                               [route->node_routes[next_node]];
        } else {
          return NULL;
        }
      }
      if (connection_index < node->connection_count) {
        connection = node->connections[connection_index];
        *direction = connection->node_indices[0] != node_index;
      }
    }
  }
  return connection;
}

// FUNCTION: LEGOBATMAN 0x006ab0f0
static u32 CalculateRightIntersection(APIOBJECT *object,
                                      AIPATHCNX *first_connection,
                                      AIPATHCNX *second_connection,
                                      i32 first_angle, i32 second_angle,
                                      AIPATHNODE *before, AIPATHNODE *shared,
                                      AIPATHNODE *after, NUVEC *result) {
  f32 before_radius;
  f32 shared_radius;
  f32 after_radius;
  NUVEC first_start;
  NUVEC first_end;
  i32 angle;
  NUVEC second_start;
  NUVEC second_end;
  NUVEC first_origin;
  NUVEC first_direction;
  NUVEC second_origin;
  NUVEC second_direction;
  f32 first_parameter;
  f32 second_parameter;

  before_radius =
      before->radius - (object->collision_radius + AIPathConnectionMargin);
  if (before_radius < 0.0f) {
    before_radius = 0.0f;
  }
  shared_radius =
      shared->radius - (object->collision_radius + AIPathConnectionMargin);
  if (shared_radius < 0.0f) {
    shared_radius = 0.0f;
  }
  after_radius =
      after->radius - (object->collision_radius + AIPathConnectionMargin);
  if (after_radius < 0.0f) {
    after_radius = 0.0f;
  }
  first_start.x = before_radius;
  first_start.y = 0.0f;
  first_start.z = 0.0f;
  first_end.x = before_radius;
  first_end.y = 0.0f;
  first_end.z = first_connection->horizontal_distance;
  angle = PCPathArcSine((shared_radius - before_radius) /
                        first_connection->horizontal_distance);
  angle = NuAngAdd(first_angle, angle);
  NuVecRotateY(&first_start, &first_start, angle);
  NuVecRotateY(&first_end, &first_end, angle);
  NuVecAdd(&first_start, &first_start, &before->position);
  NuVecAdd(&first_end, &first_end, &before->position);

  second_start.x = -after_radius;
  second_start.y = 0.0f;
  second_start.z = 0.0f;
  second_end.x = -after_radius;
  second_end.y = 0.0f;
  second_end.z = second_connection->horizontal_distance;
  angle = PCPathArcSine((shared_radius - after_radius) /
                        second_connection->horizontal_distance);
  angle = NuAngSub(second_angle, angle);
  NuVecRotateY(&second_start, &second_start, angle);
  NuVecRotateY(&second_end, &second_end, angle);
  NuVecAdd(&second_start, &second_start, &after->position);
  NuVecAdd(&second_end, &second_end, &after->position);

  first_origin = first_start;

  NuVecSub(&first_direction, &first_end, &first_origin);
  second_origin = second_start;

  NuVecSub(&second_direction, &second_end, &second_origin);

  if (NuLineLineIntersect(&first_origin, &first_direction, &second_origin,
                          &second_direction, &first_parameter,
                          &second_parameter) != 0 &&
      first_parameter >= 0.0f && second_parameter >= 0.0f &&
      first_parameter <= 1.0f && second_parameter <= 1.0f) {
    first_origin.y = shared->position.y * first_parameter +
                     before->position.y * (1.0f - first_parameter);
    NuVecScale(&first_direction, &first_direction, first_parameter);
    NuVecAdd(result, &first_origin, &first_direction);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ab3d0
u32 CalculateIntersection(void *system, AIPACKET *packet, APIOBJECT *object,
                          AIPATHCNX *current_connection,
                          AIPATHCNX *target_connection) {
  AIPATH *path;
  AIPATHNODE *before;
  AIPATHNODE *shared;
  AIPATHNODE *after;
  i32 first_angle;
  i32 second_angle;
  u32 right;
  u32 left;

  if (current_connection == packet->intersection_connection &&
      target_connection == packet->intersection_target_connection) {
    return ((packet->flags & AIPACKET_RIGHT_DIVERSION) != 0) |
           ((packet->flags & AIPACKET_LEFT_DIVERSION) != 0);
  }
  packet->flags &= ~(AIPACKET_RIGHT_DIVERSION | AIPACKET_LEFT_DIVERSION);
  packet->intersection_connection = current_connection;
  packet->intersection_target_connection = target_connection;

  path = packet->path_info.path;

  if (current_connection->node_indices[0] ==
      target_connection->node_indices[0]) {
    before = &path->nodes[current_connection->node_indices[1]];
    shared = &path->nodes[current_connection->node_indices[0]];
    after = &path->nodes[target_connection->node_indices[1]];
    first_angle = NuAngAdd(current_connection->rotation, 0x8000);
    second_angle = NuAngAdd(target_connection->rotation, 0x8000);
  } else if (current_connection->node_indices[0] ==
             target_connection->node_indices[1]) {
    before = &path->nodes[current_connection->node_indices[1]];
    shared = &path->nodes[current_connection->node_indices[0]];
    after = &path->nodes[target_connection->node_indices[0]];
    first_angle = NuAngAdd(current_connection->rotation, 0x8000);
    second_angle = target_connection->rotation;
  } else if (current_connection->node_indices[1] ==
             target_connection->node_indices[0]) {
    before = &path->nodes[current_connection->node_indices[0]];
    shared = &path->nodes[current_connection->node_indices[1]];
    after = &path->nodes[target_connection->node_indices[1]];
    first_angle = current_connection->rotation;
    second_angle = NuAngAdd(target_connection->rotation, 0x8000);
  } else if (current_connection->node_indices[1] ==
             target_connection->node_indices[1]) {
    before = &path->nodes[current_connection->node_indices[0]];
    shared = &path->nodes[current_connection->node_indices[1]];
    after = &path->nodes[target_connection->node_indices[0]];
    first_angle = current_connection->rotation;
    second_angle = target_connection->rotation;
  } else {
    return 0;
  }
  if (WithinConnection(system, &after->position, path, current_connection, 1,
                       current_connection, packet->current_route,
                       object->object_id, NULL, 0.0f, 1) != 0) {
    return 0;
  }
  right = CalculateRightIntersection(
      object, current_connection, target_connection, first_angle, second_angle,
      before, shared, after, &packet->right_diversion);
  packet->flags =
      (packet->flags & ~AIPACKET_RIGHT_DIVERSION) | ((right & 1) << 5);
  left = CalculateRightIntersection(
      object, target_connection, current_connection, second_angle, first_angle,
      after, shared, before, &packet->left_diversion);
  packet->flags =
      (packet->flags & ~AIPACKET_LEFT_DIVERSION) | ((left & 1) << 6);
  return ((packet->flags & AIPACKET_RIGHT_DIVERSION) != 0) |
         ((packet->flags & AIPACKET_LEFT_DIVERSION) != 0);
}

f32 FUN_00691540(NUVEC *start, NUVEC *end, NUVEC *point);
u32 NuRandInt(void);

static void AisysallVecZero(NUVEC *v) { v->z = v->y = v->x = 0.0f; }

// FUNCTION: LEGOBATMAN 0x006ab640
i32 FUN_006ab640(AIGROUP *group, AIROW *row, AIROW *previous,
                 APIOBJECT *leader) {
  i32 i;
  NUVEC offset;
  NUVEC rotated;
  NUVEC centre;
  i32 node_index;
  i32 first;
  u8 route;
  i32 direction;
  i32 current_angle;
  i32 next_angle;
  f32 distance;
  i32 angle;
  i32 difference;
  i32 step;
  AIPATHNODE *node;
  AIPATHCNX *next;
  AIPATHNODE *other;
  AIPATHNODE *nodes;
  APIOBJECT *object;
  AIPATH *path;
  if (row->path_info.connection == NULL) {
    return 0;
  }
  node_index =
      row->path_info.connection->node_indices[row->path_info.direction == 0];
  node = &row->path_info.path->nodes[node_index];
  if (row->next_connection == NULL) {
    if (previous != NULL) {
      if (row->path_info.connection == previous->path_info.connection) {
        row->next_connection = previous->next_connection;
      } else {
        row->next_connection = previous->path_info.connection;
      }
    } else {
      first = NuRandInt() % node->connection_count;
      for (i = 0; i < node->connection_count; ++i) {
        row->next_connection =
            node->connections[(first + i) % node->connection_count];
        next = row->next_connection;
        if (next != row->path_info.connection) {
          route = leader->ai->current_route;
          if (route == AIPACKET_NO_ROUTE ||
              (((u64)1 << route) & next->route_mask) != 0 ||
              (((u64)1 << route) & node->route_boundary_mask) != 0) {
            direction = next->node_indices[0] != node_index;
            other =
                &row->path_info.path->nodes[next->node_indices[direction == 0]];
            if (other->radius > group->radius &&
                next->traversal_flags[direction] == 0) {
              break;
            }
          }
        }
        row->next_connection = NULL;
      }
      if (row->next_connection == NULL) {
        row->next_connection = row->path_info.connection;
      }
    }
    next = row->next_connection;
    if (next != NULL) {
      direction = next->node_indices[0] != node_index;
    }
    if (next != NULL && next->traversal_flags[direction] == 0) {
      if (row->path_info.direction != 0) {
        current_angle = NuAngAdd(0x8000, row->path_info.connection->rotation);
      } else {
        current_angle = row->path_info.connection->rotation;
      }
      if (row->path_info.connection
              ->node_indices[row->path_info.direction == 0] ==
          row->next_connection->node_indices[0]) {
        row->next_direction = 0;
        next_angle = row->next_connection->rotation;
      } else {
        row->next_direction = 1;
        next_angle = NuAngAdd(0x8000, row->next_connection->rotation);
      }
      if (NuAngSub(next_angle, current_angle) < 0) {
        row->is_clockwise = 1;
      } else {
        row->is_clockwise = 0;
      }
    }
    if (row->next_connection == NULL) {
      return 0;
    }
  }
  offset.y = 0.0f;
  offset.z = 0.0f;
  offset.x = row->is_clockwise ? -group->radius : group->radius;
  NuVecRotateY(&rotated, &offset, row->rotation);
  NuVecAdd(&centre, &rotated, &row->position);
  if (!row->is_turning) {
    if (row->path_info.connection == row->next_connection) {
      path = row->path_info.path;
      node = &path->nodes[row->path_info.connection
                              ->node_indices[row->path_info.direction == 0]];
      distance = NuVecXZDistSqr(&row->position, &node->position, &rotated);
      if (distance < node->radius_squared) {
        for (i = 0; i < group->row_count; ++i) {
          group->rows[i].next_connection = NULL;
          group->rows[i].rotation = NuAngAdd(group->rows[i].rotation, 0x8000);
          group->rows[i].path_info.direction =
              group->rows[i].path_info.direction == 0;
        }
        group->is_reversed = !group->is_reversed;
        group->leader = NULL;
        if (group->is_reversed) {
          for (i = group->member_count - 1; i >= 0; --i) {
            object = group->members[i];
            if (object != NULL && (object->flags_low & 1) &&
                (object->flags_low & 0x1000) && object->dead == 0) {
              group->leader = group->members[i];
              return 1;
            }
          }
        } else {
          for (i = 0; i < group->member_count; ++i) {
            object = group->members[i];
            if (object->owner != NULL && (object->flags_low & 1) &&
                (object->flags_low & 0x1000) && object->dead == 0) {
              group->leader = group->members[i];
              return 1;
            }
          }
        }
        return 1;
      }
    } else {
      next = row->next_connection;
      node = &row->path_info.path->nodes[next->node_indices[0]];
      other = &row->path_info.path->nodes[next->node_indices[1]];
      distance = FUN_00691540(&node->position, &other->position, &centre);
      if (distance <= group->radius * group->radius) {
        row->is_turning = 1;
      }
    }
  }
  if (row->is_turning) {
    angle = row->next_connection->rotation;
    if (row->next_direction != 0) {
      angle = NuAngAdd(angle, 0x8000);
    }
    difference = NuAngSub(angle, row->rotation);
    step = group->rotation_speed;
    if (difference > step) {
      difference = step;
    } else if (difference < -step) {
      difference = -step;
    } else {
      row->is_turning = 0;
      row->path_info.connection = row->next_connection;
      row->path_info.direction = row->next_direction;
      row->next_connection = NULL;
    }
    row->rotation = NuAngAdd(difference, row->rotation);
    NuVecRotateY(&rotated, &offset, row->rotation);
    NuVecSub(&row->position, &centre, &rotated);
    return 0;
  }
  if (!group->is_row_turning) {
    angle = row->path_info.connection->rotation;
    if (row->path_info.direction != 0) {
      angle = NuAngAdd(angle, 0x8000);
    }
    difference = NuAngSub(angle, row->rotation);
    step = group->rotation_speed;
    if (difference > step) {
      difference = step;
    } else if (difference < -step) {
      difference = -step;
    }
    row->rotation = NuAngAdd(difference, row->rotation);
    AisysallVecZero(&rotated);
    if (g_ad692c != NULL) {
      rotated.z = g_ad692c(leader);
    }
    NuVecRotateY(&rotated, &rotated, row->rotation);
    NuVecAdd(&row->position, &row->position, &rotated);
    row->position.y = leader->position.y;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006abb60
i32 FUN_006abb60(AIGROUP *group, AIROW *row, AIROW *previous,
                 APIOBJECT *leader) {
  i32 i;
  i32 reverse;
  AIPATHCNX *next;
  i32 node_index;
  i32 direction_node;
  i32 connection_index;
  i32 angle;
  i32 difference;
  i32 speed;
  f32 distance;
  NUVEC offset;
  NUVEC rotated;
  NUVEC centre;
  AIPACKET *ai;
  AIPATHCNX *connection = row->path_info.connection;
  AIPATHNODE *nodes;
  AIPATHNODE *node;
  AIPATHNODE *node1;
  APIOBJECT *object;
  NUVEC *position;
  if (connection == NULL) {
    return 0;
  }
  node_index = connection->node_indices[row->path_info.direction == 0];
  direction_node = node_index;
  if (row->next_connection == NULL) {
    if (previous != NULL) {
      row->next_connection =
          row->path_info.connection == previous->path_info.connection
              ? previous->next_connection
              : previous->path_info.connection;
    } else if (group->leader != NULL) {
      ai = group->leader->ai;
      if (ai->script_destination_path_info.path == row->path_info.path) {
        if (ai->script_destination_path_info.distance > 0.5f) {
          direction_node =
              ai->script_destination_path_info.connection->node_indices[1];
        } else {
          direction_node =
              ai->script_destination_path_info.connection->node_indices[0];
        }
        connection_index =
            row->path_info.path->route_matrix[node_index][direction_node];
        if (connection_index != 0xff) {
          row->next_connection = row->path_info.path->nodes[node_index]
                                     .connections[connection_index];
          next = row->next_connection;
          reverse = next->node_indices[0] != node_index;
          if (next->traversal_flags[reverse] != 0) {
            row->next_connection = NULL;
          }
        }
      }
    }
    next = row->next_connection;
    if (next != NULL) {
      reverse = next->node_indices[0] != direction_node;
    }
    if (next != NULL) {
      if (next->traversal_flags[reverse] == 0) {
        if (row->path_info.direction != 0) {
          angle = NuAngAdd(0x8000, row->path_info.connection->rotation);
        } else {
          angle = row->path_info.connection->rotation;
        }
        if (row->path_info.connection
                ->node_indices[row->path_info.direction == 0] ==
            row->next_connection->node_indices[0]) {
          row->next_direction = 0;
          difference = row->next_connection->rotation;
        } else {
          row->next_direction = 1;
          difference = NuAngAdd(0x8000, row->next_connection->rotation);
        }
        if (NuAngSub(difference, angle) < 0) {
          row->flags |= 1;
        } else {
          row->flags &= ~1;
        }
      }
    }
  }
  if (row->next_connection != NULL) {
    offset.z = offset.y = 0.0f;
    offset.x = (row->flags & 1) != 0 ? -group->radius : group->radius;
    NuVecRotateY(&rotated, &offset, row->rotation);
    position = &row->position;
    NuVecAdd(&centre, &rotated, position);
    if (!row->is_turning) {
      if (row->path_info.connection == row->next_connection) {
        node = &row->path_info.path
                    ->nodes[row->path_info.connection
                                ->node_indices[row->path_info.direction == 0]];
        distance = NuVecXZDistSqr(position, &node->position, &rotated);
        if (distance < node->radius_squared) {
          for (i = 0; i < group->row_count; ++i) {
            group->rows[i].next_connection = NULL;
            group->rows[i].rotation = NuAngAdd(group->rows[i].rotation, 0x8000);
            group->rows[i].path_info.direction =
                group->rows[i].path_info.direction == 0;
          }
          group->is_reversed = !group->is_reversed;
          group->leader = NULL;
          if (group->is_reversed) {
            for (i = group->member_count - 1; i >= 0; --i) {
              object = group->members[i];
              if (object != NULL && (object->flags_low & 1) != 0 &&
                  (object->flags_low & 0x1000) != 0 && object->dead == 0) {
                group->leader = group->members[i];
                break;
              }
            }
          } else {
            for (i = 0; i < group->member_count; ++i) {
              object = group->members[i];
              if (object->owner != NULL && (object->flags_low & 1) != 0 &&
                  (object->flags_low & 0x1000) != 0 && object->dead == 0) {
                group->leader = group->members[i];
                break;
              }
            }
          }
          return 1;
        }
      } else {
        nodes = row->path_info.path->nodes;
        node = &nodes[row->next_connection->node_indices[0]];
        node1 = &nodes[row->next_connection->node_indices[1]];
        distance = FUN_00691540(&node->position, &node1->position, &centre);
        if (distance <= group->radius * group->radius) {
          row->is_turning = 1;
        }
      }
    }
    if (row->is_turning) {
      angle = row->next_connection->rotation;
      if (row->next_direction != 0) {
        angle = NuAngAdd(angle, 0x8000);
      }
      difference = NuAngSub(angle, row->rotation);
      speed = group->rotation_speed;
      if (difference > speed) {
        difference = speed;
      } else if (difference < -speed) {
        difference = -speed;
      } else {
        row->is_turning = 0;
        row->path_info.connection = row->next_connection;
        row->path_info.direction = row->next_direction;
        row->next_connection = NULL;
      }
      row->rotation = NuAngAdd(difference, row->rotation);
      NuVecRotateY(&rotated, &offset, row->rotation);
      NuVecSub(position, &centre, &rotated);
      return 0;
    }
    if (!group->is_row_turning) {
      angle = row->path_info.connection->rotation;
      if (row->path_info.direction != 0) {
        angle = NuAngAdd(angle, 0x8000);
      }
      difference = NuAngSub(angle, row->rotation);
      speed = group->rotation_speed;
      if (difference > speed) {
        difference = speed;
      } else if (difference < -speed) {
        difference = -speed;
      }
      row->rotation = NuAngAdd(difference, row->rotation);
      rotated.x = 0.0f;
      rotated.y = 0.0f;
      rotated.z = 0.0f;
      if (g_ad692c != NULL) {
        rotated.z = g_ad692c(leader);
      }
      NuVecRotateY(&rotated, &rotated, row->rotation);
      NuVecAdd(position, position, &rotated);
      row->position.y = leader->position.y;
    }
  } else {
    if (row->path_info.direction != 0) {
      if (row->path_info.distance < 0.0f) {
        return 1;
      }
    } else if (row->path_info.distance > 1.0f) {
      return 1;
    }
    angle = row->path_info.connection->rotation;
    if (row->path_info.direction != 0) {
      angle = NuAngAdd(angle, 0x8000);
    }
    difference = NuAngSub(angle, row->rotation);
    speed = group->rotation_speed;
    if (difference > speed) {
      difference = speed;
    } else if (difference < -speed) {
      difference = -speed;
    }
    row->rotation = NuAngAdd(difference, row->rotation);
    rotated.x = 0.0f;
    rotated.y = 0.0f;
    rotated.z = 0.0f;
    if (g_ad692c != NULL) {
      rotated.z = g_ad692c(leader);
    }
    NuVecRotateY(&rotated, &rotated, row->rotation);
    NuVecAdd(&row->position, &row->position, &rotated);
    row->position.y = leader->position.y;
  }
  return 0;
}

struct AIPATHSYS {                    // size 0x10
  u8 path_count;                      // 0x00
  u8 pad01;                           // 0x01
  u16 special_route_count;            // 0x02
  AIPATH **paths;                     // 0x04
  AIPATH *active_path;                // 0x08
  AIPATHSPECIALROUTE *special_routes; // 0x0c
};
struct AIAREA {          // size 0x40
  char name[0x10];       // 0x00
  nuvec_s position;      // 0x10
  f32 half_width;        // 0x1c
  f32 height;            // 0x20
  f32 half_depth;        // 0x24
  i16 rotation;          // 0x28
  u8 unknown_2a;         // 0x2a
  u8 game_flags;         // 0x2b
  u8 pad2c[0x38 - 0x2c]; // 0x2c
  struct AISYS *system;  // 0x38
  u8 pad3c[4];           // 0x3c
};
struct AILOCATOR {       // size 0x44
  char name[0x10];       // 0x00
  nuvec_s position;      // 0x10
  i32 rotation;          // 0x1c
  AIPathInfoW path_info; // 0x20
  i32 rotation_offset;   // 0x3c
  u8 pad40[4];           // 0x40
};
struct AILOCATORSET {  // size 0x1c
  char name[0x10];     // 0x00
  i8 locator_count;    // 0x10
  u8 pad11[3];         // 0x11
  u8 *locator_entries; // 0x14
  u8 *assigned;        // 0x18
};
struct AICREATURE {           // size 0xa8
  char name[0x10];            // 0x00
  char script_name[0x10];     // 0x10
  nuvec_s position;           // 0x20
  i32 y_rotation;             // 0x2c
  AIPathInfoW path_info;      // 0x30
  i32 flags;                  // 0x4c
  i16 type;                   // 0x50
  i16 variant;                // 0x52
  u8 count;                   // 0x54
  u8 count_across;            // 0x55
  u8 set;                     // 0x56
  u8 pad57;                   // 0x57
  i32 active_mask;            // 0x58
  f32 x_spacing;              // 0x5c
  f32 z_spacing;              // 0x60
  f32 script_params[4];       // 0x64
  AIAREA *activate_area;      // 0x74
  AIAREA *area;               // 0x78
  AILOCATOR *locator;         // 0x7c
  AILOCATOR *respawn_locator; // 0x80
  u8 activation_difficulty;   // 0x84
  i8 min_respawn_count;       // 0x85
  i8 max_respawn_count;       // 0x86
  u8 activation_type;         // 0x87
  f32 min_respawn_time;       // 0x88
  f32 max_respawn_time;       // 0x8c
  f32 start_stagger;          // 0x90
  f32 view_distance;          // 0x94
  f32 hear_distance;          // 0x98
  f32 max_view_height;        // 0x9c
  f32 min_view_height;        // 0xa0
  u8 pada4[4];                // 0xa4
};
struct AISYS {                // size 0x16a4
  void *storage;              // 0x00
  VARIPTR storage_end;        // 0x04
  VARIPTR storage_cursor;     // 0x08
  i32 storage_size;           // 0x0c
  u8 pad10[0x21c - 0x10];     // 0x10
  AIPATHSYS *path_sys;        // 0x21c
  i32 creature_count;         // 0x220
  AICREATURE *creatures;      // 0x224
  u8 pad228[0x230 - 0x228];   // 0x228
  i32 locator_count;          // 0x230
  AILOCATOR *locators;        // 0x234
  i32 locator_set_count;      // 0x238
  AILOCATORSET *locator_sets; // 0x23c
  i32 area_count;             // 0x240
  AIAREA *areas;              // 0x244
  u8 pad248[0x1688 - 0x248];  // 0x248
  i32 antinode_count;         // 0x1688
  AIANTINODE *antinodes;      // 0x168c
  u8 pad1690[0x16a0 - 0x1690];
  nugscn_s *scene; // 0x16a0
};

// GLOBAL: LEGOBATMAN 0x00ad691c
extern i32 (*AIRespawnOnPathFn)(APIOBJECT *);
// GLOBAL: LEGOBATMAN 0x0099e2bc
extern i32 new_retreat;
// GLOBAL: LEGOBATMAN 0x0099e374
extern i32 AIPathDefaultChecks;

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
// GLOBAL: LEGOBATMAN 0x0099e294
extern f32 ai_moveradius;
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuSpecialClear(nuhspecial_s *special);
void AISysGetCharacterPathPos(AISYS *system, APIOBJECT *object,
                              AIPACKET *packet, i32 checks, i32 ground);
void FUN_006a9f40(AISYS *system, AIPATH *path, AIPATHNODE *node);
void FUN_006b9ae0(AISYS *system, APIOBJECT *object, AIPACKET *packet,
                  AISCRIPTPROCESS_s *processor, f32 elapsed);
void AISysCharacterMovement(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                            i32 ground);

void FUN_006b8970(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                  i32 checks);
static void AIRetreatFromDestinationPath(AISYS *system, AIPACKET *packet,
                                         APIOBJECT *object, i32 checks);
void AISysCharacterSetPathCnx(AIPACKET *packet, nuvec_s *position,
                              AIPATHCNX *connection, i32 direction);
f32 AIPathNodeDistanceToPathNode(AIPATH *path, i32 from, i32 to, i32 route,
                                 u32 route_mask);
i32 WithinConnection(void *system, nuvec_s *position, AIPATH *path,
                     AIPATHCNX *connection, i32 direction, AIPATHCNX *exclude,
                     i32 route, i32 object_id, AIPathInfoW *info, f32 margin,
                     i32 flag);
u32 CalculateIntersection(void *system, AIPACKET *packet, APIOBJECT *object,
                          AIPATHCNX *current_connection,
                          AIPATHCNX *target_connection);
u32 NuRandInt(void);
static f32 AIPathFabs(f32 f) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

static f32 AIPathSafeDivide(f32 numerator, f32 denominator) {
  if (numerator == 0.0f || denominator == 0.0f) {
    return 0.0f;
  }
  return numerator / denominator;
}

// GLOBAL: LEGOBATMAN 0x0099e2c0
extern i32 g_aiSysNextGen;

struct nuvec_s;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct AIRouteLink_c1a0 {
  u8 node_index;
  u8 pad1[3];
};
struct AIRouteNode_c1a0 {
  u8 pad0[4];
  u8 position[0x5c - 4];
};
struct AIRoutePath_c1a0 {
  u8 pad0[0x7a];
  u8 special_route_count;
  u8 pad7b;
  AIRouteNode_c1a0 *nodes;
  u8 pad80[0x8c - 0x80];
  AIRouteLink_c1a0 *special_routes;
};

// FUNCTION: LEGOBATMAN 0x006ac1a0
static i32 AIMoveFindNearestSpecialRouteNode(AIRoutePath_c1a0 *path,
                                             nuvec_s *destination,
                                             i32 *nearest_node, f32 *distance) {
  AIRouteLink_c1a0 *routes = path->special_routes;
  f32 nearest = FLT_MAX;
  i32 node = -1;
  i32 index;
  f32 candidate;

  for (index = 0; index < path->special_route_count; ++index) {
    candidate =
        NuVecDistSqr((nuvec_s *)&path->nodes[routes[index].node_index].position,
                     destination, 0);
    if (candidate < nearest) {
      nearest = candidate;
      node = routes[index].node_index;
    }
  }
  if (node >= 0) {
    *nearest_node = node;
    *distance = nearest;
    return 1;
  }
  return 0;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
struct Unk6ac930 {
  char pad0[0x24];
  f32 offset;
};

// FUNCTION: LEGOBATMAN 0x006ac240
i32 AIBugSearchLinks(AISYS *system, AIPATH *path, AIPATH *target) {
  AIPATHNODELINK *links = path->special_routes;
  i32 index;
  i32 route_index;
  AIPATHSPECIALROUTE *route;
  for (index = 0; index < path->special_route_count; ++index) {
    route = &system->path_sys->special_routes[links[index].special_route_index];
    // The inner loop advances the outer index and recurses with unchanged
    // arguments, as in the original.
    for (route_index = 0; route_index < route->path_count; ++index) {
      if (route->paths[route_index] == target) {
        return 1;
      }
      if (AIBugSearchLinks(system, path, target)) {
        return 1;
      }
    }
  }
  return 0;
}

struct Unk6ac4a0Ptr {
  char pad0[0x10];
  u8 b10;
};
struct Unk6ac4a0Entry {
  char pad0[4];
  i32 i4, i8, ic;
  f32 f10;
  char pad14[0x28 - 0x14];
  u8 count;
  char pad29[0x34 - 0x29];
  Unk6ac4a0Ptr **ptrs;
  char pad38[0x5c - 0x38];
};
struct Unk6ac4a0Ctx {
  char pad0[0x7c];
  Unk6ac4a0Entry *entries;
};
struct Unk6ac4a0 {
  char pad0[0x143];
  u8 b143;
  char pad144[0x158 - 0x144];
  Unk6ac4a0Ctx *ctx;
  char pad15c[0x1b8 - 0x15c];
  i32 i1b8, i1bc, i1c0;
  f32 f1c4, f1c8;
  char pad1cc[4];
  i32 i1d0;
  Unk6ac4a0Ptr *p1d4;
  u8 b1d8;
  char pad1d9[3];
  i32 i1dc;
  f32 f1e0;
  i32 i1e4, i1e8;
  i32 Init();
};

struct nuvec_s;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
struct Unk6ac2b0Node {
  char pad0[0x10];
  u8 b10;
  char pad11[0x7a - 0x11];
  u8 b7a;
  char pad7b;
  u8 *p7c;
  char pad80[0x8c - 0x80];
  u8 (*p8c)[4];
};
struct Unk6ac2b0Obj {
  char pad0[0x142];
  u8 b142;
  u8 b143;
  char pad144[0x1f4 - 0x144];
  u32 f1f4;
};

// FUNCTION: LEGOBATMAN 0x006ac2b0
static void AIBugNearestNode(Unk6ac2b0Obj *o, Unk6ac2b0Node *n, nuvec_s *pos) {
  f32 best = 3.402823466e+38f;
  f32 d;
  i32 count = 4;
  if (n->b7a > 0 && (o->f1f4 & 4)) {
    u8(*links)[4] = n->p8c;
    if (o->b143 >= n->b10)
      o->b143 = 0xff;
    if (o->b142 >= n->b7a)
      o->b142 = 0;
    if (o->b143 < n->b10)
      best = NuVecDistSqr((nuvec_s *)(n->p7c + o->b143 * 0x5c + 4), pos, 0);
    i32 start = o->b142;
    do {
      if (o->b143 != o->b142) {
        d = NuVecDistSqr((nuvec_s *)(n->p7c + links[o->b142][0] * 0x5c + 4),
                         pos, 0);
        if (d < best) {
          best = d;
          o->b143 = links[o->b142][0];
        }
      }
      o->b142++;
      if (o->b142 > n->b7a)
        o->b142 = 0;
      if (--count <= 0)
        break;
    } while (o->b142 != start);
  } else {
    if (o->b143 >= n->b10)
      o->b143 = 0xff;
    if (o->b142 >= n->b10)
      o->b142 = 0;
    if (o->b143 < n->b10)
      best = NuVecDistSqr((nuvec_s *)(n->p7c + o->b143 * 0x5c + 4), pos, 0);
    do {
      d = NuVecDistSqr((nuvec_s *)(n->p7c + o->b142 * 0x5c + 4), pos, 0);
      if (d < best) {
        best = d;
        o->b143 = o->b142;
      }
      o->b142++;
      if (o->b142 > n->b10)
        o->b142 = 0;
      count--;
    } while (count > 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006ac4a0
i32 Unk6ac4a0::Init() {
  Unk6ac4a0Entry *e = &ctx->entries[b143];
  if (e->count != 0) {
    i1b8 = e->i4;
    i1bc = e->i8;
    i1c0 = e->ic;
    f1c4 = 0.0f;
    f1c8 = e->f10 - 1.0f > 1.0f ? e->f10 - 1.0f : 1.0f;
    memset(&i1d0, 0, 0x1c);
    i1d0 = (i32)ctx;
    p1d4 = e->ptrs[0];
    b1d8 = e->ptrs[0]->b10 == b143;
    f1e0 = e->ptrs[0]->b10 == b143 ? 0.0f : 1.0f;
    return 1;
  }
  return 0;
}

struct Unk6ac700Ctx {
  char pad0[0x10];
  u8 b10;
};
struct Unk6ac700 {
  char pad0[0x143];
  u8 b143;
  char pad144[0x158 - 0x144];
  Unk6ac700Ctx *ctx;
  char pad15c[0x1b8 - 0x15c];
  i32 i1b8;
  char pad1bc[0x1d0 - 0x1bc];
  Unk6ac700Ctx *i1d0;
  i32 i1d4;
  char pad1d8[0x1e8 - 0x1d8];
};

struct BugRouteNode6ac580 {
  char pad0[4];
  nuvec_s position;
  char pad10[4];
  f32 radius_squared;
  char pad18[0x30 - 0x18];
  u8 special_route_index;
  char pad31[0x5c - 0x31];
};
struct BugRouteLink6ac580 {
  u8 path_count;
  char pad1[3];
  i32 **paths;
};
struct BugRouteMap6ac580 {
  char pad0[0xc];
  BugRouteLink6ac580 *links;
};
struct BugRouteCtx6ac580 {
  char pad0[0x21c];
  BugRouteMap6ac580 *map;
};
struct BugRouteGraph6ac580 {
  char pad0[0x7a];
  u8 special_route_count;
  char pad7b[0x7c - 0x7b];
  BugRouteNode6ac580 *nodes;
  char pad80[0x8c - 0x80];
  struct {
    u8 node_index;
    u8 pad1;
    i16 special_route_index;
  } *special_routes;
};
struct BugRoutePair6ac580 {
  char pad0[0x10];
  u8 node_indices[2];
};
struct BugRouteObj6ac580 {
  char pad0[0xd0];
  struct {
    char pad0[0x5c];
    nuvec_s pos;
  } *inner;
  char padd4[0x158 - 0xd4];
  BugRouteGraph6ac580 *graph;
  BugRoutePair6ac580 *pair;
  char pad160[0x1b8 - 0x160];
  char b1b8[0x18];
  i32 *i1d0;
};
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void AISysCharacterSetPath(void *o, i32 *p);

// FUNCTION: LEGOBATMAN 0x006ac580
static i32 AIMoveChooseExitNodePath(BugRouteCtx6ac580 *system,
                                    BugRouteObj6ac580 *packet) {
  BugRouteNode6ac580 *first;
  BugRouteNode6ac580 *second;
  f32 first_distance;
  f32 second_distance;
  BugRouteNode6ac580 *node;
  BugRouteLink6ac580 *route;
  i32 index;
  f32 nearest;
  i32 *selected = 0;
  i32 nearest_node;

  first = &packet->graph->nodes[packet->pair->node_indices[0]];
  second = &packet->graph->nodes[packet->pair->node_indices[1]];
  first_distance = NuVecDistSqr(&packet->inner->pos, &first->position, 0) -
                   first->radius_squared;
  second_distance = NuVecDistSqr(&packet->inner->pos, &second->position, 0) -
                    second->radius_squared;
  node = first_distance < second_distance ? first : second;

  if (node->special_route_index >= packet->graph->special_route_count) {
    return 0;
  }
  route = &system->map
               ->links[packet->graph->special_routes[node->special_route_index]
                           .special_route_index];
  for (index = 0; index < route->path_count; ++index) {
    if (route->paths[index] == packet->i1d0) {
      AISysCharacterSetPath(packet, packet->i1d0);
      return 1;
    }
  }
  nearest = FLT_MAX;
  for (index = 0; index < route->path_count; ++index) {
    AIMoveFindNearestSpecialRouteNode((AIRoutePath_c1a0 *)route->paths[index],
                                      (nuvec_s *)packet->b1b8, &nearest_node,
                                      &first_distance);
    if (first_distance < nearest) {
      nearest = first_distance;
      selected = route->paths[index];
    }
  }
  if (selected != 0) {
    AISysCharacterSetPath(packet, selected);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ac700
static i32 FUN_006ac700(Unk6ac700 *o) {
  if (o->ctx == o->i1d0 && o->i1d4 != 0) {
    return 0;
  }
  AIBugNearestNode((Unk6ac2b0Obj *)o, (Unk6ac2b0Node *)o->ctx,
                   (nuvec_s *)&o->i1b8);
  if (o->b143 < o->ctx->b10 && ((Unk6ac4a0 *)o)->Init()) {
    return 1;
  }
  return -1;
}

struct Unk6ac760Node {
  char pad0[8];
  int f8 : 5;
  char pad1[0x0c];
  Unk6ac760Node *next;
  int f1c : 9;
};
struct Unk6ac760Item {
  char pad0[4];
  nuvec_s pos;
  f32 radius;
  char pad1[0x20];
  int *tab;
  char pad2[0x24];
};
struct Unk6ac760Mgr {
  char pad0[0x7c];
  Unk6ac760Item *items;
};
struct Unk6ac760Ent {
  char pad0[0x14c];
  nuvec_s pos;
  Unk6ac760Mgr *mgr;
  int a15c;
  char pad2[0xbc];
  int count;
  int a220[15];
  int a25c[15];
};
extern "C++" Unk6ac760Node *NuListGetHead(void *list);
extern "C++" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x006ac760
int FUN_006ac760(void *list, Unk6ac760Ent *ent) {
  Unk6ac760Node *node = NuListGetHead(list);
  Unk6ac760Mgr *mgr = ent->mgr;
  Unk6ac760Node *prev;
  nuvec_s tmp;
  int idx = ent->count - 1;
  if (idx < 15) {
    ent->a220[idx] = node->f1c;
    ent->a25c[idx] = node->f8;
  }
  idx--;
  if (node->next) {
    prev = node;
    node = node->next;
    while (node) {
      if (idx < 15) {
        ent->a220[idx] = node->f1c;
        ent->a25c[idx] = node->f8;
      }
      idx--;
      if (ent->mgr && !node->next) {
        double lim = mgr->items[node->f1c].radius + 2.0;
        if (NuVecDist(&mgr->items[node->f1c].pos, &ent->pos, &tmp) < lim) {
          ent->a15c = mgr->items[node->f1c].tab[node->f8];
          return prev->f1c;
        }
        return node->f1c;
      }
      prev = node;
      node = node->next;
    }
  }
  {
    double lim = mgr->items[node->f1c].radius + 2.0;
    if (NuVecDist(&mgr->items[node->f1c].pos, &ent->pos, &tmp) < lim) {
      ent->a15c = mgr->items[node->f1c].tab[node->f8];
      return -1;
    }
    return NuListGetHead(list)->f1c;
  }
}

// FUNCTION: LEGOBATMAN 0x006ac930
f32 FUN_006ac930(Unk6ac930 *obj, nuvec_s *a, nuvec_s *b) {
  struct {
    f32 x, y, z;
  } d;
  return NuVecDist(a, b, (nuvec_s *)&d) + obj->offset;
}

struct Unk6ad660Vec {
  i32 x, y, z;
};
struct Unk6ad660Inner {
  char pad0[0x5c];
  Unk6ad660Vec pos;
};
struct Unk6ad660Src {
  char pad0[0xd0];
  Unk6ad660Inner *inner;
  char padd4[0x13a - 0xd4];
  u16 w13a;
  char pad13c[0x158 - 0x13c];
  char b158[0x1b8 - 0x158];
  Unk6ad660Vec v1b8;
  char pad1c4[0x1d4 - 0x1c4];
  i32 i1d4;
  char pad1d8[0x1fc - 0x1d8];
  i32 i1fc;
};
struct Unk6ad660Dst {
  void *p0;
  i32 i4;
  Unk6ad660Vec v8;
  Unk6ad660Vec v14;
  u16 w20;
  i32 i24;
};

struct Unk6acb00Link {
  char pad0[8];
  int f : 5;
  char pad0c[0x18 - 0xc];
  Unk6acb00Link *next;
  int idx : 9;
};
struct Unk6acb00Entry {
  char pad0[0x28];
  unsigned char count;
  char pad29[0x34 - 0x29];
  int **ptrs;
  char pad38[0x5c - 0x38];
};
struct Unk6acb00Ctx {
  char pad0[0x7c];
  Unk6acb00Entry *entries;
};
struct Unk6acb00Hdr;
Unk6acb00Link *NuListGetHead(Unk6acb00Hdr *list);

struct BPNode;
struct BPLink {
  char pad0[0x1c];
  int idx : 9;
};
struct BPNode {
  char pad0[0x18];
  BPLink *link;
  int idx : 9;
};
struct BPEnt {
  char pad0[4];
  nuvec_s pos;
  f32 f10;
  char pad14[0x5c - 0x14];
};
struct BPCtx {
  char pad0[0x7c];
  BPEnt *ents;
};
struct BPSrc {
  char pad0[0x18];
  BPNode *node;
  int idx : 9;
};
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecMag(nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x006ac960
f32 FUN_006ac960(BPSrc *p, BPCtx *ctx) {
  if (p->node && p->node->link) {
    BPNode *a = p->node;
    BPLink *l = p->node->link;
    nuvec_s v1, v2;
    v1.x = ctx->ents[l->idx].pos.x - ctx->ents[a->idx].pos.x;
    v1.y = ctx->ents[l->idx].pos.y - ctx->ents[a->idx].pos.y;
    v1.z = ctx->ents[l->idx].pos.z - ctx->ents[a->idx].pos.z;
    v2.x = ctx->ents[p->idx].pos.x - ctx->ents[a->idx].pos.x;
    v2.y = ctx->ents[p->idx].pos.y - ctx->ents[a->idx].pos.y;
    v2.z = ctx->ents[p->idx].pos.z - ctx->ents[a->idx].pos.z;
    NuVecNorm(&v1, &v1);
    NuVecNorm(&v2, &v2);
    NuVecScale(&v1, &v1, ctx->ents[a->idx].f10);
    NuVecScale(&v2, &v2, ctx->ents[a->idx].f10);
    NuVecSub(&v1, &v1, &v2);
    return NuVecMag(&v1) - ctx->ents[a->idx].f10 * 2.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006acb00
i32 FUN_006acb00(Unk6acb00Hdr *list, int *target, Unk6acb00Ctx *ctx) {
  Unk6acb00Link *head = NuListGetHead(list);
  i32 count = 1;
  i32 v = head->f;
  Unk6acb00Link *n;
  if (head->next) {
    i32 carry = head->next->f;
    head->next->f = v;
    for (n = head->next; n; n = n->next) {
      count++;
      if (n->next) {
        i32 old = n->next->f;
        n->next->f = carry;
        carry = old;
      }
    }
  }
  head = NuListGetHead(list);
  for (i32 i = 0; i < ctx->entries[head->idx].count; i++) {
    if (ctx->entries[head->idx].ptrs[i] == target) {
      head->f = i;
      break;
    }
  }
  return count;
}

struct Unk6acb00Hdr {
  i32 a;
  i32 b;
};
struct Unk6ad900Buf {
  u32 data[0x1fe0 / 4];
};

struct BE0Node {
  u32 link0;
  u32 link1;
  int par : 5;
  f32 g;
  f32 h;
  union {
    u32 f14;
    struct {
      u32 open : 1;
      u32 closed : 1;
    };
  };
  BE0Node *prev;
  int idx : 9;
};
struct BE0Link {
  u32 m[2];
  u32 pad8[2];
  u8 b[2];
  u8 pad12[2];
  u16 w14;
};
struct BE0Req {
  u32 m[2];
  u32 pad8[2];
  u8 b[2];
  u8 pad12[0x24 - 0x12];
  f32 f24;
};
struct BE0Ent {
  u32 pad0;
  nuvec_s pos;
  u8 pad10[0x28 - 0x10];
  u8 count;
  u8 pad29[0x34 - 0x29];
  BE0Link **ptrs;
  u8 pad38[0x5c - 0x38];
};
struct BE0Graph {
  u8 pad0[0x7c];
  BE0Ent *ents;
};
struct BE0Pair {
  BE0Graph *graph;
  BE0Req *q;
};
struct BE0List {
  void *h;
  void *t;
};
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListInsert(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListInsertBefore(NULISTHDR *list, NULISTLNK *position,
                                   NULISTLNK *node);
extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
#define BE0L(x) ((NULISTHDR *)&(x))
#define BE0N(p) ((NULISTLNK *)(p))
#define BE0HEAD(x) ((BE0Node *)NuListGetHead((Unk6acb00Hdr *)&(x)))
#define BEND (nodes[g->ents[cur->idx].ptrs[k]->b[sel]])
#define BEEO (g->ents[g->ents[cur->idx].ptrs[k]->b[sel]])

// FUNCTION: LEGOBATMAN 0x006acbe0
__int64 FUN_006acbe0(Unk6ad660Dst *dst, Unk6ad900Buf *buf) {
  BE0Pair *p0 = (BE0Pair *)dst->p0;
  BE0Req *x = (BE0Req *)dst->i4;
  BE0Graph *g = p0->graph;
  BE0Req *q = p0->q;
  BE0Node *nodes = (BE0Node *)buf;
  BE0List l1;
  BE0List l2;
  BE0Node *cur;
  BE0Node *h;
  BE0Node *n;
  nuvec_s t1;
  f32 d;
  u32 e;
  u32 w;
  u32 m;
  i32 i;
  i32 k;
  i32 sel;
  l2.h = 0;
  l2.t = 0;
  l1.h = 0;
  l1.t = 0;
  for (i = 0; i < 2; i++) {
    nodes[q->b[i]].g =
        NuVecDist((nuvec_s *)&dst->v8, &g->ents[q->b[i]].pos, &t1);
    nodes[q->b[i]].h = FUN_006ac930((Unk6ac930 *)q, (nuvec_s *)&dst->v14,
                                    &g->ents[q->b[i]].pos);
    nodes[q->b[i]].prev = 0;
    nodes[q->b[i]].f14 = (nodes[q->b[i]].f14 & 0xfffffffd) | 1;
    nodes[q->b[i]].idx = q->b[i];
    nodes[q->b[i]].par = 31;
    e = (q->m[1] | q->m[0]) & 0xdfffffff;
    if (e != 0 && (e & dst->i24) == 0) {
      w = q->m[i];
      if (w != 0 && (w & dst->i24) == 0) {
        continue;
      }
      NuListAppend(BE0L(l2), BE0N(&nodes[q->b[i]]));
    } else {
      if (i == 1) {
        h = BE0HEAD(l1);
        if (nodes[q->b[1]].h + nodes[q->b[1]].g < h->h + h->g) {
          NuListAppend(BE0L(l2), BE0N(&nodes[q->b[1]]));
        } else {
          NuListRemove(BE0L(l1), BE0N(h));
          NuListAppend(BE0L(l2), BE0N(h));
          NuListAppend(BE0L(l1), BE0N(&nodes[q->b[1]]));
        }
        break;
      }
      NuListAppend(BE0L(l1), BE0N(&nodes[q->b[i]]));
    }
  }
  cur = BE0HEAD(l2);
  if (cur == 0) {
    return *(__int64 *)&l1;
  }
  {
    while (&g->ents[cur->idx] != &g->ents[x->b[0]] &&
           &g->ents[cur->idx] != &g->ents[x->b[1]]) {
      for (k = 0; k < g->ents[cur->idx].count; k++) {
        sel = &g->ents[g->ents[cur->idx].ptrs[k]->b[0]] == &g->ents[cur->idx];
        m = (g->ents[cur->idx].ptrs[k]->m[1] |
             g->ents[cur->idx].ptrs[k]->m[0]) &
            0xdfffffff;
        if (m != 0 && (dst->i24 & m) == 0 &&
            (dst->w20 & g->ents[cur->idx].ptrs[k]->w14) == 0) {
          continue;
        }
        if ((BEND.f14 & 3) == 0) {
          BEND.h = FUN_006ac930((Unk6ac930 *)g->ents[cur->idx].ptrs[k],
                                (nuvec_s *)&dst->v14, &BEEO.pos);
          BEND.prev = cur;
          BEND.g = NuVecDist(&BEEO.pos, &g->ents[cur->idx].pos, &t1) + cur->g;
          f32 corner = FUN_006ac960((BPSrc *)&BEND, (BPCtx *)g);
          if (corner < BEND.g) {
            BEND.g += corner;
          } else {
            AIDebugUnk006a10b0();
          }
          if (BEND.h > 100000000.0f) {
            AIDebugUnk006a10b0();
            return *(__int64 *)&l1;
          }
          BEND.f14 = (BEND.f14 & 0xfffffffd) | 1;
          BEND.par = k;
          BEND.idx = g->ents[cur->idx].ptrs[k]->b[sel];
          h = BE0HEAD(l1);
          if (h == 0) {
            NuListInsert(BE0L(l1), BE0N(&BEND));
          } else {
            while (h != 0) {
              if (h->h + h->g > BEND.h + BEND.g) {
                NuListInsertBefore(BE0L(l1), BE0N(h), BE0N(&BEND));
                break;
              }
              h = (BE0Node *)NuListGetNext(BE0L(l1), BE0N(h));
            }
            if (h == 0)
              NuListAppend(BE0L(l1), BE0N(&BEND));
          }
        } else {
          if (BEND.g > 100000000.0f) {
            AIDebugUnk006a10b0();
            return *(__int64 *)&l1;
          }
          if (cur->g < 0.0f) {
            AIDebugUnk006a10b0();
            return *(__int64 *)&l1;
          }
          d = NuVecDist(&BEEO.pos, &g->ents[cur->idx].pos, &t1) + cur->g;
          f32 corner = FUN_006ac960((BPSrc *)&BEND, (BPCtx *)g);
          if (corner < d) {
            BEND.g += corner;
          } else {
            AIDebugUnk006a10b0();
          }
          d += FUN_006ac930((Unk6ac930 *)g->ents[cur->idx].ptrs[k], &BEEO.pos,
                            (nuvec_s *)&dst->v14);
          if (d < BEND.h + BEND.g) {
            BEND.g = NuVecDist(&BEEO.pos, &g->ents[cur->idx].pos, &t1) + cur->g;
            f32 new_corner = FUN_006ac960((BPSrc *)&BEND, (BPCtx *)g);
            if (new_corner < BEND.g) {
              BEND.g += new_corner;
            } else {
              AIDebugUnk006a10b0();
            }
            BEND.par = k;
            NuListRemove(BE0L(l1), BE0N(&BEND));
            h = BE0HEAD(l1);
            if (h == 0) {
              NuListInsert(BE0L(l1), BE0N(&BEND));
            } else {
              while (h != 0) {
                if (h->h + h->g > BEND.h + BEND.g) {
                  NuListInsertBefore(BE0L(l1), BE0N(h), BE0N(&BEND));
                  break;
                }
                h = (BE0Node *)NuListGetNext(BE0L(l1), BE0N(h));
              }
              if (h == 0)
                NuListAppend(BE0L(l1), BE0N(&BEND));
            }
          }
        }
      }
      cur = BE0HEAD(l1);
      if (cur == 0) {
        return *(__int64 *)&l1;
      }
      NuListRemove(BE0L(l1), BE0N(cur));
      NuListInsert(BE0L(l2), BE0N(cur));
    }
  }
  return *(__int64 *)&l2;
}

#undef BE0L
#undef BE0N
#undef BE0HEAD
#undef BEND
#undef BEEO

// FUNCTION: LEGOBATMAN 0x006ad660
void FUN_006ad660(Unk6ad660Src *src, Unk6ad660Dst *dst) {
  dst->v8 = src->inner->pos;
  dst->i4 = src->i1d4;
  dst->v14 = src->v1b8;
  dst->p0 = src->b158;
  dst->w20 = src->w13a;
  dst->i24 = src->i1fc;
}

// FUNCTION: LEGOBATMAN 0x006ad6d0
void FUN_006ad6d0(AIPACKET *packet, i32 count) {
  packet->turn_z = packet->turn_x = FLT_MAX;
  packet->route_count = count;
}

// FUNCTION: LEGOBATMAN 0x006ad700
void FUN_006ad700(AIPACKET *packet, APIOBJECT *object, i32 node_index,
                  char force) {
  AIPATH *path = packet->path_info.path;
  AIPATHNODE *node;
  i32 count;
  nuvec_s a;
  nuvec_s b;
  nuvec_s c;
  if (node_index > 0) {
    node = &path->nodes[node_index];
  } else {
    node = &path->nodes[packet->route_first];
  }
  packet->movement_destination = node->position;
  if (!(node->radius < object->collision_radius + 0.0) &&
      (count = packet->route_count) >= 2) {
    if (force != 0 || packet->turn_x == 3.4028234663852886e+38 ||
        packet->turn_z == 3.4028234663852886e+38) {
      i32 *position = (i32 *)&packet->owner->position;
      ((i32 *)&b)[0] = position[0];
      ((i32 *)&b)[1] = position[1];
      i32 z = position[2];
      AIPATHNODE *nodes = path->nodes;
      ((i32 *)&b)[2] = z;
      c = nodes[packet->route_first].position;
      if (count > 1) {
        i32 *n = (i32 *)&nodes[packet->route_second];
        ((i32 *)&a)[0] = n[1];
        ((i32 *)&a)[1] = n[2];
        ((i32 *)&a)[2] = n[3];
      } else {
        a = packet->fallback_destination;
      }
      NuVecSub(&a, &a, &c);
      NuVecSub(&b, &b, &c);
      NuVecAdd(&a, &a, &b);
      NuVecNorm(&a, &a);
      NuVecScale(
          &a, &a,
          (packet->route_first[path->nodes].radius - object->collision_radius) -
              0.0);
      packet->turn_x = packet->route_first[path->nodes].position.x + a.x;
      packet->turn_z = packet->route_first[path->nodes].position.z + a.z;
    }
    packet->movement_destination.x = packet->turn_x;
    packet->movement_destination.z = packet->turn_z;
  }
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk6aecb0Self {
  u8 pad0[0x104];
  nuvec_s dest;
  f32 destw;
  u8 pad114[0x1b8 - 0x114];
  nuvec_s pos;
  f32 padc4;
  f32 range;
};
struct Unk6aecb0Tgt {
  u8 pad0[0x5c];
  nuvec_s pos;
};

struct Unk6ae750Self {
  u8 pad0[0x104];
  nuvec_s dest;
  f32 destw;
  u8 pad114[0x1b8 - 0x114];
  nuvec_s pos;
  f32 f1c4;
  f32 f1c8;
  u8 pad1cc[0x1f0 - 0x1cc];
  u32 flags;
};
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAngAdd(i32 a, i32 b);
i32 NuAngSub(i32 a, i32 b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x006ad900
bool FUN_006ad900(Unk6ad660Src *src) {
  __int64 hdr;
  Unk6ad660Dst dst;
  Unk6ad900Buf buf;
  FUN_006ad660(src, &dst);
  memset(&buf, 0, sizeof(buf));
  hdr = FUN_006acbe0(&dst, &buf);
  return NuListGetHead((Unk6acb00Hdr *)&hdr) != 0;
}

struct Unk6addf0Ent {
  char pad0[4];
  nuvec_s pos;
  char pad1[0x14 - 0x10];
  f32 radius;
  char pad2[0x5c - 0x18];
};
struct Unk6addf0Sel {
  char pad0[0x10];
  u8 a;
  u8 b;
};
struct Unk6addf0Set {
  char pad0[0x7c];
  Unk6addf0Ent *ents;
};
struct Unk6addf0Obj {
  char pad0[0x104];
  nuvec_s v104;
  f32 f110;
  char pad1[0x158 - 0x114];
  Unk6addf0Set *set;
  Unk6addf0Sel *cur;
  char pad2[0x1b8 - 0x160];
  nuvec_s v1b8;
  f32 f1c4;
  char pad3[0x1d4 - 0x1c8];
  Unk6addf0Sel *sel;
};
extern i32 g_ad437c;
extern i32 g_ad4380;
extern Unk6addf0Obj *g_ad4394[8];

struct Unk6adc10Obj {
  char pad0[0xd0];
  Unk6ad660Inner *inner;
  char padd4[0x104 - 0xd4];
  Unk6ad660Vec v104;
  f32 f110;
  char pad114[0x21c - 0x114];
  i32 f21c;
};
// GLOBAL: LEGOBATMAN 0x00ad4364
extern i32 g_ad4364;

// FUNCTION: LEGOBATMAN 0x006ad960
void FUN_006ad960(void *unused, AIPACKET *packet, APIOBJECT *object,
                  i32 checks) {
  AIPATH *path = packet->path_info.path;
  AIPATHCNX *connection = packet->fallback_path_info.connection;
  nuvec_s tmp;
  Unk6ad660Dst dst;
  Unk6ad900Buf buf;
  if (NuVecDist(&object->position,
                &path->nodes[connection->node_indices[0]].position,
                &tmp) > path->nodes[connection->node_indices[0]].radius) {
    if (NuVecDist(&object->position,
                  &path->nodes[connection->node_indices[1]].position,
                  &tmp) > path->nodes[connection->node_indices[0]].radius) {
      goto rebuild;
    }
  }
  if (!(NuVecDist(&object->position,
                  &path->nodes[connection->node_indices[0]].position,
                  &tmp) > path->nodes[connection->node_indices[1]].radius) ||
      !(NuVecDist(&object->position,
                  &path->nodes[connection->node_indices[1]].position,
                  &tmp) > path->nodes[connection->node_indices[1]].radius)) {
    goto arrived;
  }
rebuild:
  if (packet->path_info.connection != packet->fallback_path_info.connection) {
    __int64 hdr;
    packet->movement_stopping_distance = packet->fallback_stopping_distance;
    FUN_006ad660((Unk6ad660Src *)packet, &dst);
    memset(&buf, 0, sizeof(buf));
    hdr = FUN_006acbe0(&dst, &buf);
    if (NuListGetHead((Unk6acb00Hdr *)&hdr) == 0) {
      packet->movement_destination = packet->owner->position;
      packet->movement_stopping_distance = 0.0f;
      packet->route_count = 0;
      return;
    }
    packet->route_count = FUN_006acb00(
        (Unk6acb00Hdr *)&hdr, (int *)packet->fallback_path_info.connection,
        (Unk6acb00Ctx *)packet->path_info.path);
    packet->turn_x = FLT_MAX;
    packet->turn_z = FLT_MAX;
    i32 steps = FUN_006ac760(&hdr, (Unk6ac760Ent *)packet);
    if (packet->route_count > 15) {
      packet->route_count = 15;
    }
    if (steps == -1) {
      packet->movement_destination = packet->fallback_destination;
      return;
    }
    FUN_006ad700(packet, object, steps, 1);
    return;
  }
arrived:
  packet->route_count = 0;
  if (packet->fallback_path_info.connection != 0) {
    packet->path_info.connection = packet->fallback_path_info.connection;
  }
  packet->movement_destination = packet->fallback_destination;
  packet->movement_stopping_distance = packet->fallback_stopping_distance;
}

// FUNCTION: LEGOBATMAN 0x006adc10
void FUN_006adc10(i32 index) {
  __int64 hdr;
  Unk6ad660Dst dst;
  Unk6ad900Buf buf;
  i32 steps;
  NuThreadCriticalSectionBegin(g_ad4364);
  FUN_006ad660((Unk6ad660Src *)g_ad4394[index], &dst);
  NuThreadCriticalSectionEnd(g_ad4364);
  hdr = FUN_006acbe0(&dst, &buf);
  NuThreadCriticalSectionBegin(g_ad4364);
  if (NuListGetHead((Unk6acb00Hdr *)&hdr) == 0) {
    Unk6adc10Obj *o = (Unk6adc10Obj *)g_ad4394[index];
    o->v104 = o->inner->pos;
    ((Unk6adc10Obj *)g_ad4394[index])->f110 = 0.0f;
    ((Unk6adc10Obj *)g_ad4394[index])->f21c = 0;
    return;
  }
  ((Unk6adc10Obj *)g_ad4394[index])->f21c = FUN_006acb00(
      (Unk6acb00Hdr *)&hdr, (int *)dst.i4, *(Unk6acb00Ctx **)dst.p0);
  steps = FUN_006ac760(&hdr, (Unk6ac760Ent *)g_ad4394[index]);
  if (((Unk6adc10Obj *)g_ad4394[index])->f21c > 15) {
    ((Unk6adc10Obj *)g_ad4394[index])->f21c = 15;
  }
  if (steps == -1) {
    ((Unk6adc10Obj *)g_ad4394[index])->v104 = dst.v14;
  } else {
    ((Unk6adc10Obj *)g_ad4394[index])->v104 =
        *(Unk6ad660Vec *)&((AIPathInfoW *)dst.p0)->path->nodes[steps].position;
  }
  g_ad4394[index] = 0;
  NuThreadCriticalSectionEnd(g_ad4364);
}

void NuThreadSignalRecieve(i32 thread);

// FUNCTION: LEGOBATMAN 0x006adda0
unsigned long __stdcall FUN_006adda0(void *param) {
  while (1) {
    i32 count = g_ad4380;
    if (count > 0) {
      for (i32 i = 0; i < count; i++) {
        if (g_ad4394[i] != 0) {
          FUN_006adc10(i);
        }
      }
      g_ad4380 -= count;
    } else {
      NuThreadSignalRecieve(g_ad437c);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006addf0
void FUN_006addf0(Unk6addf0Obj *unused, Unk6addf0Obj *self, nuvec_s *p,
                  i32 checks) {
  nuvec_s *pos = (nuvec_s *)((char *)p + 0x5c);
  Unk6addf0Sel *sel = self->sel;
  Unk6addf0Set *set = self->set;
  nuvec_s tmp;
  if ((NuVecDistSqr(pos, &set->ents[sel->a].pos, &tmp) >
           set->ents[sel->a].radius &&
       NuVecDistSqr(pos, &set->ents[sel->b].pos, &tmp) >
           set->ents[sel->a].radius) ||
      (NuVecDistSqr(pos, &set->ents[sel->a].pos, &tmp) >
           set->ents[sel->b].radius &&
       NuVecDistSqr(pos, &set->ents[sel->b].pos, &tmp) >
           set->ents[sel->b].radius)) {
    if (self->cur != self->sel) {
      i32 i;
      i32 free = -1;
      for (i = 0; i < 8; i++) {
        Unk6addf0Obj *o = g_ad4394[i];
        if (o == 0 && free == -1)
          free = i;
        if (o == self)
          goto done;
      }
      if (free != -1) {
        g_ad4394[free] = self;
        g_ad4380++;
      } else {
        for (i = 0; i < 8; i++) {
          if (g_ad4394[i] == 0) {
            g_ad4394[i] = self;
            g_ad4380++;
            break;
          }
        }
      }
    done:
      if (g_ad4380 > 0)
        NuThreadSignalSend(g_ad437c);
      return;
    }
  }
  if (self->sel)
    self->cur = self->sel;
  self->v104 = self->v1b8;
  self->f110 = self->f1c4;
}

// FUNCTION: LEGOBATMAN 0x006adfc0
static void AIRetreatFromDestinationPath(AISYS *system, AIPACKET *packet,
                                         APIOBJECT *object, i32 checks) {
  nuvec_s difference;
  AIPATHCNX *connection;
  AIPATH *path;
  AIPATHCNX *destination_connection;
  f32 distance;
  f32 destination_a;
  f32 destination_b;
  AIPATHNODE *node;
  f32 best_distance;
  i32 direction;
  f32 partial_distance;
  f32 partial_distance_2;
  i32 end_node;
  AIPATHNODE *node_2;
  i32 start;
  i32 index;
  AIPATHCNX *target;
  u8 old_direction;
  i32 angle;
  i32 node_index;
  i32 angle_2;

  connection = packet->path_info.connection;
  if (connection == 0 || packet->fallback_path_info.connection == 0 ||
      packet->path_info.path != packet->fallback_path_info.path) {
    return;
  }
  path = packet->path_info.path;
  destination_connection = packet->fallback_path_info.connection;
  if (connection == destination_connection) {
    AISysCharacterSetPathCnx(packet, &object->position, connection,
                             packet->path_info.distance <
                                 packet->fallback_path_info.distance);
  } else {
    best_distance = 0.0f;
    direction = 0;
    distance = packet->path_info.distance;
    if (distance > 1.0f) {
      distance = 1.0f;
    } else if (distance < 0.0f) {
      distance = 0.0f;
    }
    partial_distance = AIPathFabs(distance * connection->distance);
    partial_distance_2 = AIPathFabs((1.0f - distance) * connection->distance);
    destination_a = AIPathFabs(destination_connection->distance *
                               packet->fallback_path_info.distance);
    destination_b = AIPathFabs((1.0f - packet->fallback_path_info.distance) *
                               destination_connection->distance);
    if (packet->current_route != 0xff &&
        (((u64)1 << packet->current_route) &
         (destination_connection->route_mask)) == 0) {
      node = &path->nodes[destination_connection->node_indices[0]];
      if (((u64)1 << packet->current_route) &
          (node->route_membership_mask & ~node->route_boundary_mask)) {
        destination_a = FLT_MAX;
      }
      node = &path->nodes[destination_connection->node_indices[1]];
      if (((u64)1 << packet->current_route) &
          (node->route_membership_mask & ~node->route_boundary_mask)) {
        destination_b = FLT_MAX;
      }
    }

    if ((packet->path_info.connection->traversal_flags[1] & 0x40000000) == 0) {
      distance = AIPathNodeDistanceToPathNode(
                     path, packet->path_info.connection->node_indices[0],
                     destination_connection->node_indices[0],
                     packet->current_route, 0) +
                 partial_distance + destination_a;
      if (distance > best_distance) {
        best_distance = distance;
        direction = 1;
      }
      distance = AIPathNodeDistanceToPathNode(
                     packet->path_info.path,
                     packet->path_info.connection->node_indices[0],
                     packet->fallback_path_info.connection->node_indices[1],
                     packet->current_route, 0) +
                 partial_distance + destination_b;
      if (distance > best_distance) {
        best_distance = distance;
        direction = 1;
      }
    }
    if ((packet->path_info.connection->traversal_flags[0] & 0x40000000) == 0) {
      distance = AIPathNodeDistanceToPathNode(
                     packet->path_info.path,
                     packet->path_info.connection->node_indices[1],
                     packet->fallback_path_info.connection->node_indices[0],
                     packet->current_route, 0) +
                 partial_distance_2 + destination_a;
      if (distance > best_distance) {
        best_distance = distance;
        direction = 0;
      }
      distance = AIPathNodeDistanceToPathNode(
                     packet->path_info.path,
                     packet->path_info.connection->node_indices[1],
                     packet->fallback_path_info.connection->node_indices[1],
                     packet->current_route, 0) +
                 partial_distance_2 + destination_b;
      if (distance > best_distance) {
        direction = 0;
      }
    }
    AISysCharacterSetPathCnx(packet, &object->position,
                             packet->path_info.connection, direction);
  }

  end_node = packet->path_info.connection
                 ->node_indices[packet->path_info.direction == 0];
  packet->goal_path_node = &path->nodes[end_node];
  if (packet->movement_target != 0) {
    node_index = packet->path_info.connection
                     ->node_indices[packet->path_info.direction == 0];
    if (packet->movement_target->node_indices[0] != node_index &&
        packet->movement_target->node_indices[1] != node_index) {
      packet->movement_target = 0;
    }
  }
  if (packet->movement_target == 0) {
    node_index = packet->path_info.connection
                     ->node_indices[packet->path_info.direction == 0];
    node_2 = &packet->path_info.path->nodes[node_index];
    start = NuRandInt() % node_2->connection_count;
    for (index = 0; index < node_2->connection_count; ++index) {
      packet->movement_target =
          node_2->connections[(index + start) % node_2->connection_count];
      target = packet->movement_target;
      if (target != packet->path_info.connection &&
          (packet->current_route == 0xff ||
           (((u64)1 << packet->current_route) & (target->route_mask)) != 0 ||
           (((u64)1 << packet->current_route) &
            (node_2->route_boundary_mask)) != 0)) {
        if (target->node_indices[0] == node_index) {
          direction = 0;
        } else {
          direction = 1;
        }
        if (target->traversal_flags[direction] == 0) {
          break;
        }
      }
      packet->movement_target = 0;
    }
    if (packet->movement_target == 0) {
      old_direction = packet->path_info.direction;
      connection = packet->path_info.connection;
      start = connection->node_indices[old_direction];
      node_2 = &path->nodes[start];
      for (index = 0; index < node_2->connection_count; ++index) {
        packet->movement_target = node_2->connections[index];
        target = packet->movement_target;
        if (target != connection) {
          if (target->node_indices[0] == start) {
            direction = 0;
          } else {
            direction = 1;
          }
          if (target->traversal_flags[direction] == 0) {
            AISysCharacterSetPathCnx(packet, &object->position, connection,
                                     old_direction == 0);
            connection = packet->path_info.connection;
            end_node =
                connection->node_indices[packet->path_info.direction == 0];
            packet->goal_path_node = &path->nodes[end_node];
            break;
          }
        }
        packet->movement_target = 0;
      }
    }
  }
  if (packet->movement_target != 0) {
    if (WithinConnection(system, &packet->terrain_origin,
                         packet->path_info.path, packet->movement_target,
                         checks, packet->path_info.connection,
                         packet->current_route, object->object_id, 0,
                         object->collision_radius, 0) != 0) {
      if (packet->movement_target->node_indices[0] == end_node) {
        AISysCharacterSetPathCnx(packet, &object->position,
                                 packet->movement_target, 0);
      } else {
        AISysCharacterSetPathCnx(packet, &object->position,
                                 packet->movement_target, 1);
      }
      packet->goal_path_node =
          &path->nodes[packet->path_info.connection
                           ->node_indices[packet->path_info.direction == 0]];
      packet->movement_destination = packet->goal_path_node->position;
      packet->movement_target = 0;
      packet->movement_stopping_distance = 0.0f;
      return;
    }

    packet->movement_destination =
        packet->path_info.path
            ->nodes[packet->movement_target
                        ->node_indices[packet->movement_target_direction == 0]]
            .position;
    packet->movement_stopping_distance = 0.0f;
    if (CalculateIntersection(system, packet, object,
                              packet->path_info.connection,
                              packet->movement_target) == 0) {
      return;
    }
    if ((packet->flags & 0x40) != 0) {
      NuVecSub(&difference, &packet->left_diversion, &object->position);
      angle = NuAtan2D(difference.x, difference.z);
      NuVecSub(&difference, &packet->movement_destination, &object->position);
      angle_2 = NuAtan2D(difference.x, difference.z);
      if (NuAngSub(angle_2, angle) < 0) {
        packet->movement_destination = packet->left_diversion;
        return;
      }
    }
    if ((packet->flags & 0x20) != 0) {
      NuVecSub(&difference, &packet->right_diversion, &object->position);
      angle = NuAtan2D(difference.x, difference.z);
      NuVecSub(&difference, &packet->movement_destination, &object->position);
      angle_2 = NuAtan2D(difference.x, difference.z);
      if (NuAngSub(angle_2, angle) > 0) {
        packet->movement_destination = packet->right_diversion;
      }
    }
  } else {
    packet->movement_destination = packet->goal_path_node->position;
    packet->movement_stopping_distance = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006ae750
void FUN_006ae750(void *unused, Unk6ae750Self *self, Unk6aecb0Tgt *target,
                  f32 dist) {
  nuvec_s diff;
  nuvec_s tmp;
  f32 m;
  if (self->f1c8 < self->f1c4) {
    m = self->f1c4;
  } else {
    m = self->f1c8;
  }
  dist = m;
  NuVecSub(&diff, &target->pos, &self->pos);
  i32 ang = NuAtan2D(diff.x, diff.z);
  diff.x = 0.0f;
  diff.z = dist;
  NuVecRotateY(&diff, &diff, ang);
  NuVecAdd(&tmp, &self->pos, &diff);
  i32 ang2;
  if (self->flags & 0x200) {
    ang2 = NuAngSub(ang, 0x4000);
  } else {
    ang2 = NuAngAdd(ang, 0x4000);
  }
  diff.x = 0.0f;
  diff.y = 0.0f;
  diff.z = 0.5f;
  NuVecRotateY(&diff, &diff, ang2);
  NuVecAdd(&self->dest, &tmp, &diff);
  self->destw = 0.0f;
  self->flags |= 0x400;
}

// FUNCTION: LEGOBATMAN 0x006ae860
void FUN_006ae860(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                  i32 checks) {
  NUVEC difference;
  i32 node_index;
  i32 node_index_2;
  AIPATHNODE *node;
  i32 start;
  i32 index;
  AIPATHCNX *target;
  AIPATHNODE *node_2;
  f32 distance;
  i32 angle;
  i32 angle_2;
  i32 destination_angle;
  u8 route;

  if (packet->movement_target != 0) {
    node_index = packet->path_info.connection
                     ->node_indices[packet->path_info.direction == 0];
    if (packet->movement_target->node_indices[0] != node_index &&
        packet->movement_target->node_indices[1] != node_index) {
      packet->movement_target = 0;
    }
  }
  if (packet->movement_target == 0) {
    node_index_2 = packet->path_info.connection
                       ->node_indices[packet->path_info.direction == 0];
    node = &packet->path_info.path->nodes[node_index_2];
    start = NuRandInt() % node->connection_count;
    route = packet->current_route;
    for (index = 0; index < node->connection_count; ++index) {
      packet->movement_target =
          node->connections[(index + start) % node->connection_count];
      target = packet->movement_target;
      if (target != packet->path_info.connection) {
        if (route == 0xff || (((u64)1 << route) & (target->route_mask)) != 0 ||
            (((u64)1 << route) & (node->route_boundary_mask)) != 0) {
          if (target->node_indices[0] == node_index_2) {
            packet->movement_target_direction = 0;
          } else {
            packet->movement_target_direction = 1;
          }
          if (packet->movement_target
                  ->traversal_flags[packet->movement_target_direction] == 0) {
            break;
          }
        }
      }
      packet->movement_target = 0;
    }
  }
  if (packet->movement_target != 0) {
    packet->flags |= 0x80000;
    if (WithinConnection(system, &packet->terrain_origin,
                         packet->path_info.path, packet->movement_target,
                         checks, packet->path_info.connection,
                         packet->current_route, object->object_id, 0,
                         object->collision_radius, 0) != 0) {
      AISysCharacterSetPathCnx(packet, &object->position,
                               packet->movement_target,
                               packet->movement_target_direction);
      packet->goal_path_node =
          &packet->path_info.path
               ->nodes[packet->path_info.connection
                           ->node_indices[packet->path_info.direction == 0]];
      packet->movement_destination = packet->goal_path_node->position;
      packet->movement_target = 0;
      packet->movement_stopping_distance = 0.0f;
    } else {
      packet->movement_destination =
          packet->path_info.path
              ->nodes[packet->movement_target->node_indices
                          [packet->movement_target_direction == 0]]
              .position;
      packet->movement_stopping_distance = 0.0f;
      if (CalculateIntersection(system, packet, object,
                                packet->path_info.connection,
                                packet->movement_target) != 0) {
        if ((packet->flags & 0x40) != 0) {
          NuVecSub(&difference, &packet->left_diversion, &object->position);
          angle = NuAtan2D(difference.x, difference.z);
          NuVecSub(&difference, &packet->movement_destination,
                   &object->position);
          destination_angle = NuAtan2D(difference.x, difference.z);
          if (NuAngSub(destination_angle, angle) < 0) {
            packet->movement_destination = packet->left_diversion;
            return;
          }
        }
        if ((packet->flags & 0x20) != 0) {
          NuVecSub(&difference, &packet->right_diversion, &object->position);
          angle_2 = NuAtan2D(difference.x, difference.z);
          NuVecSub(&difference, &packet->movement_destination,
                   &object->position);
          destination_angle = NuAtan2D(difference.x, difference.z);
          if (NuAngSub(destination_angle, angle_2) > 0) {
            packet->movement_destination = packet->right_diversion;
          }
        }
      }
    }
  } else {
    node_2 = &packet->path_info.path
                  ->nodes[packet->path_info.connection
                              ->node_indices[packet->path_info.direction == 0]];
    distance =
        NuVecXZDistSqr(&object->position, &node_2->position, &difference);
    if (distance < node_2->radius_squared) {
      AISysCharacterSetPathCnx(packet, &object->position,
                               packet->path_info.connection,
                               packet->path_info.direction == 0);
      node_2 =
          &packet->path_info.path
               ->nodes[packet->path_info.connection
                           ->node_indices[packet->path_info.direction == 0]];
      packet->goal_path_node = node_2;
    }
    packet->movement_destination = node_2->position;
    packet->movement_stopping_distance = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006aecb0
void FUN_006aecb0(void *unused, Unk6aecb0Self *self, Unk6aecb0Tgt *target) {
  nuvec_s diff;
  f32 d;
  if (self->range > 0.0f && (d = NuVecDistSqr(&self->pos, &target->pos, &diff),
                             d < self->range * self->range)) {
    self->dest = target->pos;
    self->destw = 0.0f;
  } else {
    self->dest = self->pos;
    self->destw = 0.0f;
  }
}

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x006aed60
static void Unk6aed60(Unk6aecb0Self *self, Unk6aecb0Tgt *target) {
  nuvec_s tmp;
  self->dest = target->pos;
  self->destw = 0.0f;
  switch (*(u32 *)((u8 *)self + 0x1f0) & 7) {
  case 1:
  case 6:
  case 7:
    self->dest = self->pos;
    self->destw = self->padc4;
    break;
  case 2:
    NuVecSub(&tmp, &target->pos, &self->pos);
    NuVecNorm(&tmp, &tmp);
    NuVecScale(&tmp, &tmp, self->range);
    NuVecAdd(&self->dest, &target->pos, &tmp);
    self->destw = self->padc4;
    break;
  }
  *(u32 *)((u8 *)self + 0x1f0) &= 0xfffffff8;
}

struct AIReturnRoute {
  char pad0[0x21c];
  i32 count;
  i32 ids[1];
};

// FUNCTION: LEGOBATMAN 0x006aee40
void AISysReturnRoute(AIReturnRoute *route, char *name) {
  char buffer[0x80];
  i32 i;

  if (name == 0) {
    name = "Creature";
  }
  if (route->count != 0) {
    sprintf(buffer, "Route (%s) - %i", name, route->ids[0]);
  } else {
    sprintf(buffer, "No Path (%s)", name);
  }
  for (i = 1; i < route->count; i++) {
    sprintf(buffer, "%s, %i", buffer, route->ids[i]);
  }
}

struct Unk006aefa0 {
  int count;
  char *items;
  int list[4];
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

static AIPATHCNX *GetNextConnection(const AIPACKET *packet, i32 *direction);

// FUNCTION: LEGOBATMAN 0x006aef00
i32 FUN_006aef00(AIPACKET *packet, nuvec_s *position) {
  i32 direction;
  AIPATHCNX *connection;
  if (packet->path_info.connection != packet->fallback_path_info.connection) {
    connection = GetNextConnection(packet, &direction);
    if (connection != NULL) {
      if (position != NULL) {
        *position = packet->path_info.path
                        ->nodes[connection->node_indices[direction == 0]]
                        .position;
      }
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006aef70
void Unk_006aef70(void) {}

// FUNCTION: LEGOBATMAN 0x006aef80
void Unk_006aef80(void) {}

// FUNCTION: LEGOBATMAN 0x006aef90
void Unk_006aef90(void) {}

// FUNCTION: LEGOBATMAN 0x006aefa0
void FUN_006aefa0(Unk006aefa0 *p) {
  if (p) {
    memset(&p->list[0], 0, 8);
    memset(&p->list[2], 0, 8);
    memset(p->items, 0, p->count * 0x30);
    for (int i = 0; i < p->count; i++) {
      NuListAppend((NULISTHDR *)p->list, (NULISTLNK *)(p->items + i * 0x30));
    }
  }
}

struct AIMessage_006af000 {
  NULISTLNK link;
  u8 pad8[0x2c - sizeof(NULISTLNK)];
  f32 value; // 0x2c
};
struct AIMessageSys_006af000 {
  u8 pad0[0x10];
  NULISTHDR list; // 0x10
};

// FUNCTION: LEGOBATMAN 0x006af000
void FUN_006af000(AIMessageSys_006af000 *sys) {
  NULISTLNK *node;
  if (sys == NULL) {
    return;
  }
  for (node = (NULISTLNK *)NuListGetHead(&sys->list); node != NULL;
       node = NuListGetNext(&sys->list, node)) {
    ((AIMessage_006af000 *)node)->value = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006af040
NULISTLNK *FUN_006af040(AIMessageSys_006af000 *sys, NULISTLNK *message) {
  if (message == NULL) {
    return (NULISTLNK *)NuListGetHead(&sys->list);
  }
  return NuListGetNext(&sys->list, message);
}

int NuStrNICmp(const char *a, const char *b, int n);

// FUNCTION: LEGOBATMAN 0x006af070
void FUN_006af070(AIMessageSys_006af000 *sys, char *name, NULISTLNK *message) {
  if (sys != NULL) {
    if (message == NULL) {
      if (name == NULL) {
        return;
      }
      for (message = (NULISTLNK *)NuListGetHead(&sys->list); message != NULL;
           message = NuListGetNext(&sys->list, message)) {
        if (NuStrNICmp(name, (char *)message + 8, 32) == 0) {
          break;
        }
      }
    }
    if (message != NULL) {
      NuListRemove(&sys->list, message);
      memset(message, 0, sizeof(AIMessage_006af000));
      NuListAppend((NULISTHDR *)((char *)sys + 8), message);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006af100
void Unk_006af100(i32 value) { g_aiSysNextGen = value; }

// FUNCTION: LEGOBATMAN 0x006af110
extern "C" i32 AiSysIsCurrentPlatform(char *name) {
  if (!g_aiSysNextGen &&
      (NuStrICmp(name, "CURRGEN") == 0 || NuStrICmp(name, "CURRENTGEN") == 0))
    return 1;
  if (g_aiSysNextGen && NuStrICmp(name, "NEXTGEN") == 0)
    return 1;
  if (!g_aiSysNextGen && NuStrICmp(name, "PC") == 0)
    return 1;
  if (g_aiSysNextGen && NuStrICmp(name, "PC_HIRES") == 0)
    return 1;
  return 0;
}

extern "C" i32 NewShadowOnPlatform(void);

extern i32 geom;

extern i32 g_unk00ad6954;
extern i32 g_unk00ad6958;
extern i32 g_unk00ad695c;
extern i32 g_unk00ad6960;

struct Unk6af250Inner {
  char pad0[0xa8];
  int time;
};
struct Unk6af250Ret {
  int pad0;
  Unk6af250Inner *inner;
};
struct Unk6af250Obj {
  char pad0[0x234];
  int time;
};
struct Unk6af250Arg {
  char pad0[0x10];
  signed char count;
  char pad11[3];
  unsigned char *a14;
  unsigned char *a18;
};
extern Unk6af250Ret *(*g_unk00ad6944)(int);

// FUNCTION: LEGOBATMAN 0x006af1a0
unsigned int FUN_006af1a0(const char *s) {
  int len = NuStrLen(s);
  int padded;
  if (len > 0x20) {
    len = 0x20;
  }
  if (len <= 4) {
    padded = 4;
  } else if (len <= 8) {
    padded = 8;
  } else if (len <= 0xc) {
    padded = 0xc;
  } else if (len <= 0x10) {
    padded = 0x10;
  } else if (len <= 0x18) {
    padded = 0x18;
  } else {
    padded = 0x20;
  }
  unsigned int h = 0x1505;
  int i;
  for (i = 0; i < len; i++) {
    h = h * 0x4f + ((s[i] >= 'a' && s[i] <= 'z') ? s[i] - 0x20 : s[i]);
  }
  for (i = len; i < padded; i++) {
    h = h * 0x4f + 0x20;
  }
  return h;
}

// FUNCTION: LEGOBATMAN 0x006af250
void AILocatorSet_CheckLocatorsStillAssigned(Unk6af250Obj *obj,
                                             Unk6af250Arg *arg) {
  int i;
  Unk6af250Arg *arg_local = arg;

  if (arg_local && g_unk00ad6944) {
    i = 0;
    if (arg_local->count > i) {
      do {
        int id = (unsigned char)i[arg_local->a18];
        if ((unsigned char)id != 0xff && (unsigned char)id != 0x80) {
          unsigned char v = -1;
          unsigned char *temp10;
          Unk6af250Ret *r = g_unk00ad6944(id);
          if (r && r->inner && r->inner->time) {
            v = (r->inner->time - obj->time) / 68;
          }
          temp10 = arg_local->a14;
          if (v != temp10[i]) {
            unsigned char *temp15;
            temp15 = arg_local->a18;
            temp15[i] = 0xff;
          }
        }
        ++i;
      } while (i < arg_local->count);
    }
  }
}

struct Unk6af2e0Inner {
  char pad0[0xa8];
  void *a8;
};
struct Unk6af2e0Ent {
  char pad0[4];
  Unk6af2e0Inner *inner;
  char pad8[0x251];
  unsigned char b259;
};
struct Unk6af2e0Obj {
  char pad0[0x234];
  char *arr;
};
extern "C++" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C++" int NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
extern numtx_s numtx_identity;

// FUNCTION: LEGOBATMAN 0x006af2e0
void FUN_006af2e0(Unk6af2e0Obj *obj, Unk6af250Arg *arg, Unk6af2e0Ent *ent,
                  f32 r, nuvec_s *pos, nuvec_s *pos2, f32 radius, int flag) {
  f32 best = (f32)3.4028234663852886e+38;
  int bi = -1;
  f32 rsq;
  nuvec_s tmp;
  int i;
  if (arg && ent && ent->inner && pos) {
    if (r > 0.0f) {
      best = r * r;
    }
    if (flag) {
      AILocatorSet_CheckLocatorsStillAssigned((Unk6af250Obj *)obj, arg);
    }
    for (i = 0; i < arg->count; i++) {
      if (flag && arg->a18[i] != 0xff) {
        continue;
      }
      char *item = obj->arr + arg->a14[i] * 0x44;
      f32 d;
      if (radius != 0.0f && !NuCameraClipTestSphere((nuvec_s *)(item + 0x10),
                                                    radius, &numtx_identity)) {
        continue;
      }
      d = NuVecDistSqr(pos, (nuvec_s *)(item + 0x10), &tmp);
      if (d < best) {
        best = d;
        bi = i;
      }
      if (pos2) {
        d = NuVecDistSqr(pos2, (nuvec_s *)(item + 0x10), &tmp);
        if (d < best) {
          best = d;
          bi = i;
        }
      }
    }
    if (bi != -1) {
      ent->inner->a8 = obj->arr + arg->a14[bi] * 0x44;
      arg->a18[bi] = ent->b259;
    }
  }
}
// FUNCTION: LEGOBATMAN 0x006af480
void FUN_006af480(Unk6af2e0Obj *obj, Unk6af250Arg *arg, Unk6af2e0Ent *ent,
                  f32 r, nuvec_s *pos, nuvec_s *pos2, f32 radius, int flag) {
  f32 best = 0.0f;
  int bi = -1;
  nuvec_s tmp;
  int i;
  if (arg && ent && ent->inner) {
    if (flag) {
      AILocatorSet_CheckLocatorsStillAssigned((Unk6af250Obj *)obj, arg);
    }
    for (i = 0; i < arg->count; i++) {
      if (flag && arg->a18[i] != 0xff) {
        continue;
      }
      char *item = obj->arr + arg->a14[i] * 0x44;
      f32 d;
      if (radius != 0.0f && !NuCameraClipTestSphere((nuvec_s *)(item + 0x10),
                                                    radius, &numtx_identity)) {
        continue;
      }
      d = NuVecDistSqr(pos, (nuvec_s *)(item + 0x10), &tmp);
      if (d > best) {
        if (pos2) {
          f32 d2 = NuVecDistSqr(pos2, (nuvec_s *)(item + 0x10), &tmp);
          if (d2 > best) {
            if (d > d2) {
              d = d2;
            }
            if (r == 0.0f || r * r > d) {
              best = d;
              bi = i;
            }
          }
        } else if (r == 0.0f || r * r > d) {
          best = d;
          bi = i;
        }
      }
    }
    if (bi != -1) {
      ent->inner->a8 = obj->arr + arg->a14[bi] * 0x44;
      arg->a18[bi] = ent->b259;
    }
  }
}

extern "C++" unsigned int NuRandInt(void);

// FUNCTION: LEGOBATMAN 0x006af620
void FUN_006af620(Unk6af2e0Obj *obj, Unk6af250Arg *arg, Unk6af2e0Ent *ent,
                  f32 r, nuvec_s *pos, f32 radius, int flag) {
  f32 best = (f32)3.4028234663852886e+38;
  nuvec_s tmp;
  int n;
  int i;
  int pick;
  if (arg && ent && ent->inner) {
    if (!pos) {
      pos = (nuvec_s *)((char *)ent + 0x5c);
    }
    if (r > 0.0f) {
      best = r * r;
    }
    if (flag) {
      AILocatorSet_CheckLocatorsStillAssigned((Unk6af250Obj *)obj, arg);
    }
    n = 0;
    for (i = 0; i < arg->count; i++) {
      if (flag && arg->a18[i] != 0xff) {
        continue;
      }
      char *item = obj->arr + arg->a14[i] * 0x44;
      if (radius != 0.0f && !NuCameraClipTestSphere((nuvec_s *)(item + 0x10),
                                                    radius, &numtx_identity)) {
        continue;
      }
      if (NuVecDistSqr(pos, (nuvec_s *)(item + 0x10), &tmp) <= best) {
        n++;
      }
    }
    if (n) {
      pick = NuRandInt() % n;
      n = 0;
      for (i = 0; i < arg->count; i++) {
        if (flag && arg->a18[i] != 0xff) {
          continue;
        }
        char *item = obj->arr + arg->a14[i] * 0x44;
        if (NuVecDistSqr(pos, (nuvec_s *)(item + 0x10), &tmp) <= best) {
          if (pick == n) {
            ent->inner->a8 = item;
            arg->a18[i] = ent->b259;
            return;
          }
          n++;
        }
      }
    }
  }
}

extern i32 g_unk00871b64[];

// FUNCTION: LEGOBATMAN 0x006af7e0
i32 FUN_006af7e0(i32 index) { return g_unk00871b64[index]; }

// FUNCTION: LEGOBATMAN 0x006af7f0
i32 Unk_006af7f0(void) { return 5; }

// FUNCTION: LEGOBATMAN 0x006af800
void SetUnk00ad6954(i32 v) { g_unk00ad6954 = v; }

// FUNCTION: LEGOBATMAN 0x006af810
void SetUnk00ad6958(i32 v) { g_unk00ad6958 = v; }

// FUNCTION: LEGOBATMAN 0x006af820
void SetUnk00ad695c(i32 v) { g_unk00ad695c = v; }

// FUNCTION: LEGOBATMAN 0x006af830
void SetUnk00ad6960(i32 v) { g_unk00ad6960 = v; }

struct BugPitPos {
  f32 x, y, z;
};
struct BugPitCyl {
  char pad0[4];
  f32 cx;
  char pad1[4];
  f32 cz;
  char pad2[4];
  f32 radius;
  f32 ymin;
  char pad3[4];
  f32 ymax;
};

// FUNCTION: LEGOBATMAN 0x006af840
i32 BugPitPosInCylinder(BugPitPos *pos, BugPitCyl *cyl) {
  if (!(pos->y > cyl->ymax) && !(pos->y < cyl->ymin)) {
    f32 dx = pos->x - cyl->cx;
    f32 dz = pos->z - cyl->cz;
    dz = dz * dz + dx * dx;
    if (dz < cyl->radius) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006af8b0
void Unk_006af8b0(void) {}

f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask);
// GLOBAL: LEGOBATMAN 0x00ad6964
extern i32 g_unk00ad6964;

// FUNCTION: LEGOBATMAN 0x006af8c0
f32 FUN_006af8c0(NUVEC *position, f32 height_above, f32 height_below,
                 i32 terrain_mask) {
  f32 height;
  if (g_unk00ad6964 == 0) {
    height = NewShadow(position, height_above, height_below, terrain_mask);
  }
  return height;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006af900
i32 AITerrShadowOnPlatform(void) {
  i32 platform = -1;
  if (geom == 0) {
    platform = NewShadowOnPlatform();
  }
  return platform;
}

struct BugPitVec3 {
  f32 x, y, z;
};
struct BugPitPointList {
  char pad0[8];
  BugPitVec3 *points;
};
struct __declspec(align(16)) BugPitVec4 {
  BugPitVec3 v;
  f32 w;
};

struct BugPitUnused {
  BugPitVec4 tmp;
};

extern const double g_unk_008510a8;

// FUNCTION: LEGOBATMAN 0x006af920
f32 FUN_006af920(f32 lo, f32 hi) {
  f32 v = NuRandFloat() * (f32)(hi - lo + g_unk_008510a8) + lo;
  v = v < lo ? lo : v;
  v = v > hi ? hi : v;
  return v;
}

struct BugPitLerpVec {
  f32 x, y, z;
};

struct BioVec4 {
  f32 x, y, z, w;
};

// Runtime form of a spline: bounds, centre, then the point, segment, normal and
// length arrays that follow it in the same block.
struct BioSpline {
  BioVec4 min;    // 0x00
  BioVec4 max;    // 0x10
  BioVec4 centre; // 0x20
  i32 size;       // 0x30
  i32 count;      // 0x34
  u32 loop : 1;   // 0x38
  char *source_name;
  char name[0x40];  // 0x40
  BioVec4 *points;  // 0x80
  BioVec4 *dirs;    // 0x84
  BioVec4 *normals; // 0x88
  f32 *length;      // 0x8c
  f32 *length_sq;   // 0x90
  i32 flags;        // 0x94
  char pad98[8];
};

static inline void BioVec3Sub(BioVec4 &d, const BioVec4 &a, const BioVec4 &b) {
  d.x = a.x - b.x;
  d.y = a.y - b.y;
  d.z = a.z - b.z;
}

static inline f32 BioVec3Dot(const BioVec4 &a, const BioVec4 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline f32 BioVec3LenSq(const BioVec4 &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

// FUNCTION: LEGOBATMAN 0x006af990
i32 FUN_006af990(i32 lo, i32 hi) {
  f32 r = NuRandFloat() * (hi - lo + 1);
  i32 v = (i32)r + lo;
  v = v < lo ? lo : v;
  v = v > hi ? hi : v;
  return v;
}

// FUNCTION: LEGOBATMAN 0x006af9d0
void Unk_006af9d0(f32 *m) {
  m[11] = m[7] = m[3] = 0.0f;
  m[15] = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x006af9f0
void Unk_006af9f0(f32 *v, f32 target, f32 rate) {
  target -= *v;
  *v = target * rate + *v;
}

// GLOBAL: LEGOBATMAN 0x00851070
extern const f32 g_unk00851070;
// GLOBAL: LEGOBATMAN 0x008673a8
extern const f32 g_unk008673a8;

// Closest-segment search on a spline: returns segment index + parameter along
// the segment, or -10000 when no segment qualifies.
// STUB: LEGOBATMAN 0x006afa10
f32 FUN_006afa10(BioSpline *s, AIVec *p, i32 a) {
  f32 t[100];
  f32 u[100];
  __declspec(align(16)) BioVec4 d;
  f32 best_t = 0.0f;
  i32 n = s->count - 1;
  if (n > 100) {
    AIDebugUnk006a10a0(s->name);
  }
  for (i32 i = 0; i < n; i++) {
    BioVec3Sub(d, *(BioVec4 *)p, s->points[i]);
    t[i] = BioVec3Dot(s->dirs[i], d) / s->length_sq[i];
    f32 c = d.x * s->dirs[i].z - d.z * s->dirs[i].x;
    c = NuFabs(c);
    u[i] = c / s->length[i];
  }
  f32 best = 100.0f;
  i32 idx = -1;
  for (i32 i = 0; i < n; i++) {
    if (u[i] < best && t[i] >= 0.0f && t[i] <= 1.0f) {
      best = u[i];
      idx = i;
      best_t = t[i];
    }
  }
  // Past the end of one segment and before the start of the next: the corner
  // between them is the closest point.
  i32 prev = n - 1;
  for (i32 i = 0; i < n; prev = i++) {
    if (t[prev] > 1.0f && t[i] < 0.0f) {
      BioVec3Sub(d, *(BioVec4 *)p, s->points[i]);
      f32 len = NuFsqrt(BioVec3LenSq(d));
      if (len < best) {
        best = len;
        idx = i;
        best_t = 0.0f;
      }
    }
  }
  if (idx != -1) {
    f32 r = idx + best_t;
    return r;
  }
  return -10000.0f;
}

struct BugPitPoly4 {
  f32 x, y, z, w;
};

// FUNCTION: LEGOBATMAN 0x006b00e0
i32 FUN_006b00e0(BugPitPoly4 *v, i32 n, BugPitLerpVec *p) {
  f32 px = p->x;
  f32 pz = p->z;
  i32 c = 0;
  i32 cnt = n - 1;
  if (cnt > 0) {
    i32 i = cnt;
    do {
      if ((v[0].x < px && v[1].x >= px) || (v[0].x > px && v[1].x <= px)) {
        if (v[0].z >= pz && v[1].z >= pz) {
          c++;
        } else if (v[0].z >= pz || v[1].z >= pz) {
          f32 a = px - v[0].x;
          f32 b = v[1].x - v[0].x;
          f32 t;
          if (a != 0.0f && b != 0.0f) {
            t = a / b;
          } else {
            t = 0.0f;
          }
          f32 z = (v[1].z - v[0].z) * t + v[0].z;
          if (z >= pz) {
            c++;
          }
        }
      }
      v++;
    } while (--i != 0);
  }
  return c & 1;
}

struct BugPitProcBox {
  BugPitPoly4 lo;
  BugPitPoly4 hi;
  char pad20[0x14];
  i32 count;
  char pad38[0x48];
  BugPitPoly4 *points;
};

// FUNCTION: LEGOBATMAN 0x006b0200
i32 FUN_006b0200(BugPitProcBox *box, BugPitLerpVec *p) {
  if (!NuVecInBoxInline(&p->x, &box->lo.x, &box->hi.x)) {
    return 0;
  }
  return FUN_006b00e0(box->points, box->count, p);
}

// FUNCTION: LEGOBATMAN 0x006b0230
void BugPitVecLerp(BugPitLerpVec *out, BugPitLerpVec *a, BugPitLerpVec *b,
                   f32 t) {
  __declspec(align(16)) BugPitLerpVec d;
  d.x = b->x - a->x;
  d.y = b->y - a->y;
  d.z = b->z - a->z;
  d.x *= t;
  d.y *= t;
  d.z *= t;
  out->x = a->x + d.x;
  out->y = d.y + a->y;
  out->z = a->z + d.z;
}

struct BugPitSeq {
  char pad[0x34];
  int count;
  char pad2[0x80 - 0x38];
  int field80;
};
void FUN_006b0560(BugPitLerpVec *out, BugPitLerpVec *arr, f32 t, int n, int c);

static inline void BugPitAdd3(BugPitPoly4 &d, const BugPitPoly4 &a,
                              const BugPitPoly4 &b) {
  d.x = a.x + b.x;
  d.y = a.y + b.y;
  d.z = a.z + b.z;
}

static inline void BugPitScale3(BugPitPoly4 &d, f32 s) {
  f32 k = s;
  d.x *= k;
  d.y *= k;
  d.z *= k;
}

static inline void BugPitSub3(BugPitPoly4 &d, const BugPitPoly4 &a,
                              const BugPitPoly4 &b) {
  d.x = a.x - b.x;
  d.y = a.y - b.y;
  d.z = a.z - b.z;
}

static inline void BugPitScaleTo3(BugPitPoly4 &d, const BugPitPoly4 &a, f32 s) {
  d.x = a.x * s;
  d.y = a.y * s;
  d.z = a.z * s;
}

static inline f32 BugPitSq(f32 t) { return t * t; }

static inline f32 BugPitCube(f32 t) { return t * t * t; }
// Scales d by an inline call s: x by the f32 result, y and z by a f64 copy.
#define BugPitMul3(d, s)                                                       \
  {                                                                            \
    d.x *= s;                                                                  \
    f64 k = s;                                                                 \
    d.y *= k;                                                                  \
    d.z *= k;                                                                  \
  }

// Catmull-Rom point between p[1] and p[2] (vectors are 0x10 apart); with c set
// it is a plain lerp.
// FUNCTION: LEGOBATMAN 0x006b02a0
void FUN_006b02a0(BugPitLerpVec *out, BugPitPoly4 *p, f32 t, int c) {
  __declspec(align(16)) BugPitPoly4 vv[4];
  BugPitPoly4 &v40 = vv[3];
  BugPitPoly4 &v30 = vv[2];
  BugPitPoly4 &v10 = vv[1];
  BugPitPoly4 &v20 = vv[0];
  f32 f;
  if (c) {
    BugPitVecLerp(out, (BugPitLerpVec *)&p[1], (BugPitLerpVec *)&p[2], t);
    return;
  }
  BugPitAdd3(v40, p[1], p[1]);
  BugPitSub3(v30, p[2], p[0]);
  BugPitScale3(v30, t);
  BugPitAdd3(v20, p[0], p[0]);
  BugPitScaleTo3(v10, p[1], 5.0);
  BugPitSub3(v20, v20, v10);
  BugPitScaleTo3(v10, p[2], 4.0);
  BugPitAdd3(v20, v20, v10);
  BugPitSub3(v20, v20, p[3]);
  BugPitMul3(v20, BugPitSq(t));
  BugPitSub3(v10, p[1], p[2]);
  BugPitScale3(v10, 3.0);
  BugPitSub3(v10, v10, p[0]);
  BugPitAdd3(v10, v10, p[3]);
  BugPitMul3(v10, BugPitCube(t));
  f = v30.x + v40.x;
  f += v20.x;
  f += v10.x;
  out->x = f * 0.5;
  f = v30.y + v40.y;
  f += v20.y;
  f += v10.y;
  out->y = f * 0.5;
  f = v30.z + v40.z;
  f += v20.z;
  f += v10.z;
  out->z = f * 0.5;
  ((BugPitPoly4 *)out)->w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x006b0560
void FUN_006b0560(BugPitLerpVec *out, BugPitLerpVec *arr, f32 t, int n, int c) {
  int i = (int)t;
  f32 fi = (f32)i;
  t -= fi;
  if (i <= 0) {
    BugPitPoly4 *pts = (BugPitPoly4 *)arr;
    BugPitVecLerp(out, arr, (BugPitLerpVec *)(pts + 1), t + fi);
    return;
  }
  if (i >= n - 1) {
    BugPitPoly4 *pts = (BugPitPoly4 *)arr;
    BugPitVecLerp(out, (BugPitLerpVec *)&pts[n - 1], (BugPitLerpVec *)&pts[n],
                  (f32)(i - n + 1) + t);
    return;
  }
  FUN_006b02a0(out, (BugPitPoly4 *)arr + i - 1, t, c);
}

extern const f64 g_unk008510a8;
void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

struct BugPitFrame {
  nuvec_s tangent;
  f32 w;
  f32 up[4];
  nuvec_s side;
  f32 pad2c;
  BugPitLerpVec pos;
};

// Local view of one block of the pool object at 0x00ad4388.
struct ChainNodeB {
  ChainNodeB *next;
  u8 pad4[0x2c];
  i32 size;
};

struct UnkPool00591f90 {
  void Free(int n);
};

// FUNCTION: LEGOBATMAN 0x006b0630
void Unk_006b0630(ChainNodeB **node) {
  ((ChainOwnerB *)g_memPool)->Release(*node, (*node)->size, 0);
  *node = 0;
  ((UnkPool00591f90 *)g_memPool)->Free(0);
}

// FUNCTION: LEGOBATMAN 0x006b0660
int BugPitSeqFrame(BugPitSeq *p, f32 t, BugPitFrame *out, int c) {
  if (t < 0.0f) {
    t = 0.0f;
  }
  FUN_006b0560((BugPitLerpVec *)&out->pos, (BugPitLerpVec *)p->field80, t,
               p->count - 1, c);
  __declspec(align(16)) BugPitPoly4 a;
  BugPitPoly4 b;
  FUN_006b0560((BugPitLerpVec *)&a, (BugPitLerpVec *)p->field80,
               (f32)(t - g_unk008510a8), p->count - 1, c);
  FUN_006b0560((BugPitLerpVec *)&b, (BugPitLerpVec *)p->field80,
               (f32)(t + g_unk008510a8), p->count - 1, c);
  a.x = b.x - a.x;
  a.y = b.y - a.y;
  a.z = b.z - a.z;
  NuVecNorm(&out->tangent, (nuvec_s *)&a);
  out->w = 1.0f;
  BugPitPoly4 u;
  u.x = 0.0f;
  u.y = 1.0f;
  u.z = 0.0f;
  u.w = 1.0f;
  *(BugPitPoly4 *)out->up = u;
  NuVecCross(&out->side, &out->tangent, (nuvec_s *)out->up);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b0790
int FUN_006b0790(BugPitSeq *p, AIVec *pos, BugPitFrame *out, int c) {
  return BugPitSeqFrame(p, FUN_006afa10((BioSpline *)p, pos, c), out, c);
}

// FUNCTION: LEGOBATMAN 0x006b07c0
int BugPitSeqEval(BugPitSeq *p, f32 t, int a, int c) {
  if (t < 0.0f) {
    t = 0.0f;
  }
  if (t > (f32)(p->count - 1)) {
    t = (f32)(p->count - 1) - (f64)0.00001f;
  }
  FUN_006b0560((BugPitLerpVec *)a, (BugPitLerpVec *)p->field80, t, p->count - 1,
               c);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b0840
int FUN_006b0840(BugPitSeq *p, AIVec *pos, int out, int c) {
  return BugPitSeqEval(p, FUN_006afa10((BioSpline *)p, pos, c), out, c);
}

static __forceinline void BugPitSetPoint(BugPitVec4 *out, const BugPitVec3 &v,
                                         f32 w) {
  BugPitVec4 t;
  t.v = v;
  t.w = w;
  out->v = t.v;
  out->w = t.w;
}

// FUNCTION: LEGOBATMAN 0x006b0870
void GenSplineGetPoint(BugPitPointList *list, i32 unused, i32 index,
                       BugPitVec4 *out, i32 count) {
  if (index >= 0 && index < count) {
    BugPitSetPoint(out, list->points[index], 0.0f);
  } else {
    out->v.x = 0.0f;
    out->v.y = 0.0f;
    out->v.z = 0.0f;
    out->w = 1.0f;
  }
}

f32 NuPlnDist(BugPitVec4 *p, BugPitVec4 *v);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);

struct Unk6b10f0 {
  BugPitVec4 planes[5];
  i32 Clip(BugPitVec4 *point, nuvec_s *dir, f32 *tmin, f32 *tmax);
};

struct Unk6b08c0Set {
  i16 count;
  char pad2[6];
  nuvec_s *points;
};

// FUNCTION: LEGOBATMAN 0x006b08c0
void Unk_006b08c0(Unk6b08c0Set *set, nuvec_s *min, nuvec_s *max) {
  i32 count = set->count;
  nuvec_s first = set->points[0];
  *min = first;
  *max = first;
  for (i32 i = 1; i < count; i++) {
    nuvec_s point = set->points[i];
    NuVecMin(min, min, &point);
    NuVecMax(max, max, &point);
  }
}

static inline void BioVec4Copy(BioVec4 &d, const BioVec4 &s) {
  d.x = s.x;
  d.y = s.y;
  d.z = s.z;
  d.w = s.w;
}

static inline void BioVec3Add(BioVec4 &d, const BioVec4 &a, const BioVec4 &b) {
  d.x = a.x + b.x;
  d.y = a.y + b.y;
  d.z = a.z + b.z;
}

static inline void BioVec3Scale(BioVec4 &d, f32 s) {
  f32 k = s;
  d.x *= k;
  d.y *= k;
  d.z *= k;
}

// FUNCTION: LEGOBATMAN 0x006b0950
BioSpline *GenerateBioSpline(nugspline_s *spline, int a2, int loop,
                             int points_only, f32 pad_height, int flags) {
  if (!spline) {
    AIDebugUnk006a10b0();
    return 0;
  }
  i32 n = spline->length;
  if (n < 2) {
    AIDebugUnk006a10b0();
    return 0;
  }
  i32 count = n;
  if (loop) {
    count = n + 1;
  }
  i32 size = (count + 10) * 16;
  if (!points_only) {
    size += (count - 1) * 40;
  }
  BioSpline *bio = (BioSpline *)((ChainOwnerB *)g_memPool)
                       ->Alloc(size, 1,
                               (i32) "c:\\tt\\legobatman1_clean\\batman_resub2"
                                     "\\gameapi\\ai\\aisys\\AISupport.cpp",
                               0x165);
  if (!bio) {
    AIDebugUnk006a10a0();
    return 0;
  }
  memset(bio, 0, size);
  bio->size = size;
  bio->flags = flags;
  bio->count = count;
  bio->source_name = spline->name;
  NuStrCpy(bio->name, bio->source_name);
  bio->points = (BioVec4 *)(bio + 1);
  if (!points_only) {
    bio->dirs = bio->points + bio->count;
    bio->normals = bio->dirs + bio->count - 1;
    bio->length = (f32 *)(bio->normals + bio->count - 1);
    bio->length_sq = bio->length + bio->count - 1;
  }
  for (i32 i = 0; i < n; i++) {
    GenSplineGetPoint((BugPitPointList *)spline, a2, i,
                      (BugPitVec4 *)&bio->points[i], n);
  }
  BioVec4Copy(bio->min, bio->points[0]);
  BioVec4Copy(bio->max, bio->points[0]);
  BioVec4Copy(bio->centre, bio->points[0]);
  for (i32 i = 1; i < n; i++) {
    BioVec3Add(bio->centre, bio->centre, bio->points[i]);
    NuVecMin((nuvec_s *)&bio->min, (nuvec_s *)&bio->min,
             (nuvec_s *)&bio->points[i]);
    NuVecMax((nuvec_s *)&bio->max, (nuvec_s *)&bio->max,
             (nuvec_s *)&bio->points[i]);
  }
  if (n) {
    f32 inv = 1.0f / n;
    BioVec3Scale(bio->centre, inv);
  }
  if (pad_height == 0.0f) {
    bio->min.y = -FLT_MAX;
    bio->max.y = FLT_MAX;
  } else {
    bio->min.y -= pad_height;
    bio->max.y += pad_height;
  }
  if (loop) {
    BioVec4Copy(bio->points[n], bio->points[0]);
  }
  bio->loop = loop;
  if (!points_only) {
    i32 segments = bio->count - 1;
    for (i32 i = 0; i < segments; i++) {
      BioVec3Sub(bio->dirs[i], bio->points[i + 1], bio->points[i]);
      bio->length_sq[i] = BioVec3LenSq(bio->dirs[i]);
      bio->length[i] = NuFsqrt(bio->length_sq[i]);
      bio->normals[i].x = -bio->dirs[i].z;
      bio->normals[i].y = 0.0f;
      bio->normals[i].z = bio->dirs[i].x;
      NuVec4NormInline(&bio->normals[i].x, &bio->normals[i].x);
    }
  }
  return bio;
}

// FUNCTION: LEGOBATMAN 0x006b0cc0
void Unk_006b0cc0(void) {}

// FUNCTION: LEGOBATMAN 0x006b0cd0
void Unk_006b0cd0(void) {}

f32 NuPowCached(f32 base, f32 exponent);

// FUNCTION: LEGOBATMAN 0x006b0ce0
f32 FUN_006b0ce0(f32 period, f32 time) {
  time /= period;
  return 1.0f - 1.0f / NuPowCached(2.0f, time);
}

// GLOBAL: LEGOBATMAN 0x00ad4384
extern f32 g_ad4384;
// GLOBAL: LEGOBATMAN 0x00ad434c
extern f32 g_ad434c;
// GLOBAL: LEGOBATMAN 0x00ad43b4
extern f32 g_ad43b4;
// GLOBAL: LEGOBATMAN 0x00ad44ec
extern f32 g_ad44ec;
// GLOBAL: LEGOBATMAN 0x00ad43b8
extern f32 g_ad43b8;
// GLOBAL: LEGOBATMAN 0x00ad4378
extern f32 g_ad4378;
// GLOBAL: LEGOBATMAN 0x00ad438c
extern f32 g_ad438c;
// GLOBAL: LEGOBATMAN 0x00ad4354
extern f32 g_ad4354;
// GLOBAL: LEGOBATMAN 0x00ad43bc
extern f32 g_ad43bc;
// GLOBAL: LEGOBATMAN 0x00ad44e0
extern f32 g_ad44e0;
// GLOBAL: LEGOBATMAN 0x00ad4390
extern f32 g_ad4390;
// GLOBAL: LEGOBATMAN 0x00ad4368
extern f32 g_ad4368;
// GLOBAL: LEGOBATMAN 0x00ad44e4
extern f32 g_ad44e4;
// GLOBAL: LEGOBATMAN 0x00ad44e8
extern f32 g_ad44e8;
// GLOBAL: LEGOBATMAN 0x00ad4348
extern f32 g_ad4348;
// GLOBAL: LEGOBATMAN 0x00ad4358
extern f32 g_ad4358;
// GLOBAL: LEGOBATMAN 0x00ad4350
extern f32 g_ad4350;
// GLOBAL: LEGOBATMAN 0x00ad4374
extern f32 g_ad4374;

// Frame-rate independent blend factors for a set of half-lives, from the
// clamped frame time.
// FUNCTION: LEGOBATMAN 0x006b0d20
void Unk_006b0d20(f32 timeScale, f32 dt, f32 maxDt, f32 minDt) {
  f32 step = dt;
  if (minDt != 0.0f && minDt > step) {
    step = minDt;
  }
  if (timeScale < 1.0f && step > 0.1f) {
    step = 0.1f;
  }
  if (maxDt != 0.0f && step > maxDt) {
    step = maxDt;
  }
  g_ad4384 = 0.0f;
  g_ad434c = FUN_006b0ce0(0.03f, step);
  g_ad43b4 = FUN_006b0ce0(0.05f, step);
  g_ad44ec = FUN_006b0ce0(0.075f, step);
  g_ad43b8 = FUN_006b0ce0(0.1f, step);
  g_ad4378 = FUN_006b0ce0(0.1125f, step);
  g_ad438c = FUN_006b0ce0(0.125f, step);
  g_ad4354 = FUN_006b0ce0(0.2f, step);
  g_ad43bc = FUN_006b0ce0(0.25f, step);
  g_ad44e0 = FUN_006b0ce0(0.3f, step);
  g_ad4390 = FUN_006b0ce0(0.4f, step);
  g_ad4368 = FUN_006b0ce0(0.5f, step);
  g_ad44e4 = FUN_006b0ce0(0.75f, step);
  g_ad44e8 = FUN_006b0ce0(1.0f, step);
  g_ad4348 = FUN_006b0ce0(1.5f, step);
  g_ad4358 = FUN_006b0ce0(2.0f, step);
  g_ad4350 = FUN_006b0ce0(3.0f, step);
  g_ad4374 = FUN_006b0ce0(4.0f, step);
}

// FUNCTION: LEGOBATMAN 0x006b10f0
i32 Unk6b10f0::Clip(BugPitVec4 *point, nuvec_s *dir, f32 *tmin, f32 *tmax) {
  for (i32 i = 0; i < 5; i++) {
    f32 dist = NuPlnDist(&planes[i], point);
    f32 denom = NuVecDot(dir, (nuvec_s *)&planes[i]);
    if (denom != 0.0f) {
      f32 t = -dist / denom;
      if (denom < 0.0f) {
        if (t > *tmin) {
          *tmin = t;
        }
      } else {
        if (t < *tmax) {
          *tmax = t;
        }
      }
    }
  }
  return *tmax >= *tmin;
}

struct Unk6b11a0 {
  u8 pad0[0x14];
  u32 start; // 0x14
  u32 end;   // 0x18
  u8 pad1c[0x4ac - 0x1c];
  u8 used; // 0x4ac

  void InitBuffer(VARIPTR *buffer, VARIPTR unused, i32 size);
};

// FUNCTION: LEGOBATMAN 0x006b11a0
void Unk6b11a0::InitBuffer(VARIPTR *buffer, VARIPTR unused, i32 size) {
  start = buffer->addr;
  end = (buffer->addr + 15) & ~15u;
  buffer->addr = ((buffer->addr + 15) & ~15u) + size;
  end = buffer->addr;
  used = 0;
}

struct Unk6b11e0 {
  f32 x, y, z; // 0x00
  f32 nearest; // 0x0c
  f32 start_x; // 0x10
  f32 start_z; // 0x14
  u8 pad18[2]; // 0x18
  u16 flags;   // 0x1a
  Unk6b11e0(i32 unused, const nuvec_s *v);
};

// FUNCTION: LEGOBATMAN 0x006b11e0
Unk6b11e0::Unk6b11e0(i32 unused, const nuvec_s *v) {
  x = v->x;
  y = v->y;
  z = v->z;
  flags = 0;
  start_x = x;
  start_z = z;
  nearest = FLT_MAX;
}

struct Unk6b15b0 {
  f32 f[12];
  int a;
  int b;
  unsigned int bit0 : 1;
  unsigned int bits1 : 15;
  unsigned int bits2 : 16;
  int c;
  char blob[0x40];
  int d[6];
  Unk6b15b0 &operator=(const Unk6b15b0 &o);
};

// FUNCTION: LEGOBATMAN 0x006b15b0
Unk6b15b0 &Unk6b15b0::operator=(const Unk6b15b0 &o) {
  f[0] = o.f[0];
  f[1] = o.f[1];
  f[2] = o.f[2];
  f[3] = o.f[3];
  f[4] = o.f[4];
  f[5] = o.f[5];
  f[6] = o.f[6];
  f[7] = o.f[7];
  f[8] = o.f[8];
  f[9] = o.f[9];
  f[10] = o.f[10];
  f[11] = o.f[11];
  a = o.a;
  b = o.b;
  bit0 = o.bit0;
  bits1 = o.bits1;
  bits2 = o.bits2;
  c = o.c;
  for (int i = 0; i < 0x40; i++) {
    blob[i] = o.blob[i];
  }
  d[0] = o.d[0];
  d[1] = o.d[1];
  d[2] = o.d[2];
  d[3] = o.d[3];
  d[4] = o.d[4];
  d[5] = o.d[5];
  return *this;
}

struct AIBugPitPropCell {
  unsigned char pad0[0x10];
  float threshold;
  AIBugPitPropCell *target;
  AIBugPitPropCell *n[4];
  int dist;
  unsigned char pad2c[4];
};

struct AIBugPitGridProp : AIBugPitGridBase {
  AIBugPitPropCell *cells;
  void Propagate(float limit);
};

struct __declspec(align(16)) AIBugPitInitCell {
  float x;
  float y;
  float z;
  float w;
  int pad10;
  int f14;
  AIBugPitInitCell *n[4];
};

struct AIBugPitOwnerView {
  char pad0[0xf8];
  float groundY;
};

struct AIBugPitGridInit : AIBugPitGridBase {
  AIBugPitInitCell *cells;
  char pad28[0x40 - 0x28];
  AIBugPitOwnerView *owner;
  void InitCells();
};

struct AIBugPitRangeObj {
  char pad0[0x20];
  float dx, dy, dz;
  char pad2c[4];
  float px, py, pz;
};

struct AIBugPitRangeView {
  char pad0[0xd0];
  float x, y, z;
  char padDC[0xf0 - 0xdc];
  int f0;
  int f4;
  char padF8[0x108 - 0xf8];
  float maxDistSq;
  float minDot;
  float maxDot;
  int active; // 0x114
  void CheckRange(AIBugPitRangeObj *o);
};

struct __declspec(align(16)) AIBugPitRangeVec {
  float x, y, z;
};

// FUNCTION: LEGOBATMAN 0x006b19c0
void AIBugPitRangeView::CheckRange(AIBugPitRangeObj *o) {
  f4 = 1;
  if (o == 0)
    AIDebugUnk006a10a0();
  if (maxDistSq != 0.0f) {
    AIBugPitRangeVec d;
    d.x = x - o->px;
    d.y = y - o->py;
    d.z = z - o->pz;
    float s = d.x * d.x + d.y * d.y + d.z * d.z;
    if (s > maxDistSq)
      f4 = 0;
  }
  if (minDot != -1000.0) {
    AIBugPitRangeVec d;
    d.x = x - o->px;
    d.y = y - o->py;
    d.z = z - o->pz;
    float s = o->dy * d.y + o->dx * d.x + o->dz * d.z;
    if (s < minDot)
      f4 = 0;
  }
  if (maxDot != -1000.0) {
    AIBugPitRangeVec d;
    d.x = x - o->px;
    d.y = y - o->py;
    d.z = z - o->pz;
    float s = o->dy * d.y + o->dx * d.x + o->dz * d.z;
    if (s > maxDot)
      f4 = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x00ad52ce
extern u8 g_bugPitParseSkip;

// FUNCTION: LEGOBATMAN 0x006b1b40
i32 __stdcall Unk_006b1b40(i32 a, AIBugPitRangeView *view,
                           AIBugPitRangeObj *o) {
  if (g_bugPitParseSkip) {
    return 1;
  }
  if (!view->f0) {
    return 1;
  }
  view->CheckRange(o);
  if (view->f4) {
    view->active = 1;
    return 0;
  }
  return 0;
}

struct ChainOwner32 {
  void Unlink(char *arg, i32 unused);
};

// The 0x20-byte bucket of the pool behind g_memPool.
struct BugPitPool32 {
  i32 total;
  u8 pad4[8];
  i32 count; // 0x0c
  u8 pad10[0x258 - 0x10];
  void *head; // 0x258

  __forceinline void Delete(void *p) {
    if (!p) {
      return;
    }
    ((ChainOwner32 *)this)->Unlink((char *)p, 0x20);
    void **list = &head;
    *(void **)p = *list;
    *list = p;
    total++;
    count++;
  }
};

struct Unk006b1b80 {
  void *next;
  void *Destroy(unsigned int flags);
};

// FUNCTION: LEGOBATMAN 0x006b1b80
void *Unk006b1b80::Destroy(unsigned int flags) {
  if (flags & 1) {
    ((BugPitPool32 *)g_memPool)->Delete(this);
  }
  return this;
}

// FUNCTION: LEGOBATMAN 0x006b1bc0
void AIBugPitGridInit::InitCells() {
  AIVec v = *(AIVec *)this;
  v.z = originZ + cellSize * 0.5;
  v.y = owner->groundY;
  int h = height;
  int w = width;
  AIBugPitInitCell *c = cells;
  for (int j = 0; j < h; j++) {
    v.x = originX + cellSize * 0.5;
    for (int i = 0; i < w; i++) {
      c->x = v.x;
      c->y = v.y;
      c->z = v.z;
      c->w = v.w;
      c->f14 = 0;
      for (int k = 0; k < 4; k++)
        c->n[k] = 0;
      if (j > 0)
        c->n[0] = &cells[(j - 1) * w + i];
      if (i < w - 1)
        c->n[1] = &cells[j * w + i + 1];
      if (j < h - 1)
        c->n[2] = &cells[(j + 1) * w + i];
      if (i > 0)
        c->n[3] = &cells[j * w + i - 1];
      v.x += cellSize;
      c++;
    }
    v.z += cellSize;
  }
}

// FUNCTION: LEGOBATMAN 0x006b1d30
void AIBugPitGridProp::Propagate(float limit) {
  AIBugPitPropCell *c = cells;
  for (int z = 0; z < height; z++) {
    for (int x = 0; x < width; x++, c++) {
      if (c->threshold <= limit) {
        c->target = 0;
        c->dist = 0;
      } else {
        c->target = 0;
        c->dist = 10;
        for (int i = 0; i < 4; i++) {
          if (c->n[i] != 0 && c->n[i]->dist < c->dist) {
            c->dist = c->n[i]->dist;
            c->target = c->n[i]->target ? c->n[i]->target : c->n[i];
          }
        }
        c->dist += 1;
      }
    }
  }
}

struct Unk_006b23d0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006b23d0
i32 Unk_006b23d0_s::Get() { return value; }

struct Unk_006b23e0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_006b23e0_s();
};

// FUNCTION: LEGOBATMAN 0x006b23e0
Unk_006b23e0_s::Unk_006b23e0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_006b23f0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006b23f0
i32 Unk_006b23f0_s::Get() { return value; }

struct Unk006b2400Node {
  Unk006b2400Node *next; // 0x0
  Unk006b2400Node *prev; // 0x4
};
struct Unk006b2400List {
  Unk006b2400Node *first; // 0x0
  Unk006b2400Node *last;  // 0x4
  i32 count;              // 0x8
  void InsertAfter(Unk006b2400Node *entry, Unk006b2400Node *position);
};

// FUNCTION: LEGOBATMAN 0x006b2400
void Unk006b2400List::InsertAfter(Unk006b2400Node *entry,
                                  Unk006b2400Node *position) {
  if (position != NULL) {
    entry->prev = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->prev = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->prev = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

struct Unk006b2460Node {
  Unk006b2460Node *prev; // 0x0
  Unk006b2460Node *next; // 0x4
};
struct Unk006b2460List {
  Unk006b2460Node *head; // 0x0
  Unk006b2460Node *tail; // 0x4
  i32 count;             // 0x8
  void Remove(Unk006b2460Node *node);
};

// FUNCTION: LEGOBATMAN 0x006b2460
void Unk006b2460List::Remove(Unk006b2460Node *node) {
  if (node->prev) {
    node->prev->next = node->next;
  } else {
    tail = node->next;
  }
  if (node->next) {
    node->next->prev = node->prev;
  } else {
    head = node->prev;
  }
  node->prev = 0;
  node->next = 0;
  count--;
}

struct Unk006b24a0Grid : AIBugPitGridBase {
  void CellAt(f32 x, f32 z, int *ix, int *iz);
};

// FUNCTION: LEGOBATMAN 0x006b24a0
void Unk006b24a0Grid::CellAt(f32 x, f32 z, int *ix, int *iz) {
  *ix = (int)((x - originX) * invCellSize);
  *iz = (int)((z - originZ) * invCellSize);
}

// FUNCTION: LEGOBATMAN 0x006b24d0
void AIBugPitGridBase::CellOf(int index, int *ix, int *iz) {
  int q = index / width;
  *iz = q;
  *ix = index - q * width;
}

struct __declspec(align(16)) BugPitFrP {
  f32 x, y, z, w;
  void Set(f32 ix, f32 iy, f32 iz) {
    x = ix;
    y = iy;
    z = iz;
    w = 1.0f;
  }
  BugPitFrP &operator=(const BugPitFrP &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};

static inline BugPitFrP operator*(const BugPitFrP &a, f32 s) {
  BugPitFrP r;
  r.x = a.x * s;
  r.y = a.y * s;
  r.z = a.z * s;
  return r;
}

// View frustum: five planes, then the near and far corner points.
struct BugPitFrustum {
  f32 planes[5][4];
  BugPitFrP near_pts[4];
  BugPitFrP far_pts[4];
};

struct BugPitCamData {
  f32 mtx[16];
  f32 fov;
  f32 pad44;
  f32 aspect;
  f32 pad4c;
  f32 far_dist;
};

void NuPlnEqn(nuplane_s *out, nuvec_s *pnt0, nuvec_s *pnt1, nuvec_s *pnt2);

struct BugPitViewCell {
  f32 x, y, z;
  u8 pad[0x0c];
  i32 flag;
  i32 pad1c;
};

struct BugPitCamState {
  u8 pad[0xec];
  f32 f_ec;
  f32 pad_f0;
  f32 pad_f4;
  f32 y;
};

// Grid of 0x20-byte cells (AIBugPitGrid32 layout) that marks which cells the
// camera frustum sees.
struct BugPitView : AIBugPitGrid32 {
  u8 pad2c[0x14];
  BugPitCamState *cam;
  i32 farFlag;

  void BuildFrustum(BugPitCamData *cam, BugPitFrP *lo, BugPitFrP *hi,
                    BugPitFrustum *out, f32 angle);
  void MarkVisible(BugPitFrustum *frustum);
};

// Builds the view frustum for a camera: corner points at 1.5 and at the clipped
// far distance, clamped to the two height limits, then the five planes.
// FUNCTION: LEGOBATMAN 0x006b1e90
void BugPitView::BuildFrustum(BugPitCamData *cam, BugPitFrP *lo, BugPitFrP *hi,
                              BugPitFrustum *out, f32 angle) {
  f32 f = cam->fov * 0.75;
  i32 a = (i32)(f * -10430.3779296875);
  i32 b = (i32)(angle * 182.04444885253906);
  i32 d = b - a;
  f64 s = NuSinApprox(d) * 1.5;
  f32 t = s / NuSinApprox(d + 0x4000);
  f32 x = t / cam->aspect;
  f32 fd = cam->far_dist > 500.0 ? 500.0f : cam->far_dist;
  f32 far_d = fd / 1.5;
  out->near_pts[0].Set(-x, -t, 1.5f);
  out->near_pts[1].Set(-x, t, 1.5f);
  out->near_pts[2].Set(x, t, 1.5f);
  out->near_pts[3].Set(x, -t, 1.5f);
  out->far_pts[0] = out->near_pts[0] * far_d;
  out->far_pts[1] = out->near_pts[1] * far_d;
  BugPitFrP *far_pt = &out->far_pts[2];
  *far_pt = out->near_pts[2] * far_d;
  out->far_pts[3] = out->near_pts[3] * far_d;
  numtx_s m = *(numtx_s *)cam;
  BugPitFrP *pts = out->near_pts;
  for (i32 i = 0; i < 8; i++) {
    NuVecMtxTransform((nuvec_s *)&pts[i], (nuvec_s *)&pts[i], &m);
    BugPitFrP *lim;
    if (i == 1 || i == 2 || i == 5 || i == 6) {
      lim = hi;
      pts[i].y = lim->y > pts[i].y ? lim->y : pts[i].y;
    } else {
      lim = lo;
      pts[i].y = lim->y < pts[i].y ? lim->y : pts[i].y;
    }
  }
  NuPlnEqn((nuplane_s *)&out->planes[0], (nuvec_s *)&out->near_pts[0],
           (nuvec_s *)&out->far_pts[1], (nuvec_s *)&out->near_pts[1]);
  NuPlnEqn((nuplane_s *)&out->planes[1], (nuvec_s *)&out->near_pts[1],
           (nuvec_s *)&out->far_pts[2], (nuvec_s *)&out->near_pts[2]);
  NuPlnEqn((nuplane_s *)&out->planes[2], (nuvec_s *)&out->near_pts[2],
           (nuvec_s *)&out->far_pts[3], (nuvec_s *)&out->near_pts[3]);
  NuPlnEqn((nuplane_s *)&out->planes[3], (nuvec_s *)&out->near_pts[3],
           (nuvec_s *)&out->far_pts[0], (nuvec_s *)&out->near_pts[0]);
  NuPlnEqn((nuplane_s *)&out->planes[4], (nuvec_s *)&out->near_pts[0],
           (nuvec_s *)&out->near_pts[1], (nuvec_s *)&out->near_pts[2]);
}

// FUNCTION: LEGOBATMAN 0x006b21d0
void AIBugPitGrid48::WorldToCell(const AIVec *pos, int *ix, int *iz) {
  AIVec d;
  d.x = pos->x - originX;
  d.z = pos->z - originZ;
  float s = invCellSize;
  d.x *= s;
  d.z *= s;
  *ix = (int)d.x;
  *iz = (int)d.z;
}

struct BugPitGridAt48 : AIBugPitGrid48 {
  AIBugPitCell48 *At(int index);
};

// FUNCTION: LEGOBATMAN 0x006b2230
AIBugPitCell48 *BugPitGridAt48::At(int index) {
  if (index >= 0 && index < cellCount) {
    return cells + index;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006b22d0
void AIBugPitGrid32::WorldToCell(const AIVec *pos, int *ix, int *iz) {
  AIVec d;
  d.x = pos->x - originX;
  d.z = pos->z - originZ;
  float s = invCellSize;
  d.x *= s;
  d.z *= s;
  *ix = (int)d.x;
  *iz = (int)d.z;
}

// `inline`: FUN_006b8ed0 only matches if VC8 does not rely on the registers
// this one leaves alone.
// FUNCTION: LEGOBATMAN 0x006b2250
inline int AIBugPitGrid48::IndexOf(int ix, int iz) {
  if (clamp) {
    int cx;
    int cz;
    if (ix < 0)
      cx = 0;
    else if (ix > width - 1)
      cx = width - 1;
    else
      cx = ix;
    if (iz < 0)
      cz = 0;
    else if (iz > height - 1)
      cz = height - 1;
    else
      cz = iz;
    return width * cz + cx;
  }
  if (ix >= 0 && ix < width && iz >= 0 && iz < height)
    return width * iz + ix;
  return cellCount - 1;
}

struct Unk006b2330Entry {
  u8 data[0x20];
};

struct Unk006b2330 {
  u8 pad0[0x18];
  i32 count;
  u8 pad1c[8];
  Unk006b2330Entry *entries;

  Unk006b2330Entry *Get(i32 index);
};

// FUNCTION: LEGOBATMAN 0x006b2330
Unk006b2330Entry *Unk006b2330::Get(i32 index) {
  if (index >= 0 && index < count) {
    return &entries[index];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006b2350
int AIBugPitGrid32::IndexOf(int ix, int iz) {
  if (clamp) {
    int cx;
    int cz;
    if (ix < 0)
      cx = 0;
    else if (ix > width - 1)
      cx = width - 1;
    else
      cx = ix;
    if (iz < 0)
      cz = 0;
    else if (iz > height - 1)
      cz = height - 1;
    else
      cz = iz;
    return width * cz + cx;
  }
  if (ix >= 0 && ix < width && iz >= 0 && iz < height)
    return width * iz + ix;
  return cellCount - 1;
}

// FUNCTION: LEGOBATMAN 0x006b2500
AIVec AIBugPitGrid48::CellCenter(int ix, int iz) {
  AIVec v;
  v.x = (float)((ix + 0.5) * cellSize + originX);
  v.y = 1.0f;
  v.z = (float)((iz + 0.5) * cellSize + originZ);
  return v;
}

// Constructor of a buffer laid out like AIBugPitBufferA.
struct Unk006b2540 {
  void *data;
  int size;
  unsigned char owned;
  Unk006b2540();
};

// FUNCTION: LEGOBATMAN 0x006b2540
Unk006b2540::Unk006b2540() {
  data = 0;
  owned = 1;
}

struct Unk006b2550Grid : AIBugPitGridBase {
  void CellOf(int index, int *ix, int *iz);
};

// FUNCTION: LEGOBATMAN 0x006b2550
void Unk006b2550Grid::CellOf(int index, int *ix, int *iz) {
  int q = index / width;
  *iz = q;
  *ix = index - q * width;
}

// FUNCTION: LEGOBATMAN 0x006b2580
AIVec AIBugPitGrid32::CellCenter(int ix, int iz) {
  AIVec v;
  v.x = (float)((ix + 0.5) * cellSize + originX);
  v.y = 1.0f;
  v.z = (float)((iz + 0.5) * cellSize + originZ);
  return v;
}

// Constructor of a buffer laid out like AIBugPitBufferB.
struct Unk006b25c0 {
  void *data;
  int size;
  unsigned char owned;
  Unk006b25c0();
};

// FUNCTION: LEGOBATMAN 0x006b25c0
Unk006b25c0::Unk006b25c0() {
  data = 0;
  owned = 1;
}

struct Unk006b25d0 {
  void *data;
  int size;
  void Set(void *d, int count);
};

// FUNCTION: LEGOBATMAN 0x006b25d0
void Unk006b25d0::Set(void *d, int count) {
  data = d;
  size = count * 48;
}

// FUNCTION: LEGOBATMAN 0x006b25f0
void AIBugPitBufferA::Free() {
  g_memPool->Free(data, size, 0);
  data = 0;
}

struct Unk006b2610 {
  void *data;
  int size;
  void Set(void *d, int count);
};

// FUNCTION: LEGOBATMAN 0x006b2610
void Unk006b2610::Set(void *d, int count) {
  data = d;
  size = count * 32;
}

// FUNCTION: LEGOBATMAN 0x006b2630
void AIBugPitBufferB::Free() {
  g_memPool->Free(data, size, 0);
  data = 0;
}

struct AISYS_s;

// GLOBAL: LEGOBATMAN 0x0099e290
extern i32 ai_usepackfile;

i64 NuFileSize(char *filepath);
void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                    i32 alignment);
void AIScriptLoadAllPakFile(void *pak, char *path, VARIPTR *buf,
                            VARIPTR *buf_end, AISYS_s *sys);

i32 NuFParGetWord(struct nufpar_s *parser);
void NuFParSuspend(struct nufpar_s *parser);
void NuFParResume(struct nufpar_s *parser);
struct AISCRIPT_s;
void AIScriptOpenPakFileParse(AISCRIPT_s **script, void *pak, char *name,
                              char *path, VARIPTR *buf, VARIPTR *buf_end);

// GLOBAL: LEGOBATMAN 0x00ad4518
extern char *load_path;
// GLOBAL: LEGOBATMAN 0x00ad451c
extern void *load_pakfile;

struct XCondNode {
  char pad0[8];
  char *name;
  char list[1];
};
struct XCondScript {
  char pad0[8];
  i32 f8;
  char pad0c[0x40];
  char macros[1];
};
i32 NuFParGetLine(struct nufpar_s *parser);
void AIScriptCopyConditions(void *src, void *dst, VARIPTR *buf,
                            VARIPTR *buf_end);
extern i32 g_unk00ad99dcb4;
extern char g_emptystr[];

struct Unk6b2800Rec {
  i32 f0;
  i32 f4;
  f32 value;
  u8 op;
  u8 idx;
  u16 flags;
  char *expr;
  char *tok;
  i32 f18;
  void *cond;
  i32 f20;
  i32 f24;
  i32 f28;
};
struct Unk6b2800Sub {
  char pad0[8];
  i32 f8;
  char pad0c[0x10];
  char *names[1][2];
};
struct Unk6b2800Src {
  char pad0[4];
  char *sub;
  char *tail;
};
i32 NuAToI(const char *s);
f32 AiParseExpression(char *expr);
i32 FUN_006b2650(void *a, void *proc, void *packet, void *node, i32 idx);
extern i32 g_unk00ad4530;

static __forceinline int Unk6b2800Op(const char *s, Unk6b2800Rec *r) {
  if (NuStrICmp(s, "=") == 0 || NuStrICmp(s, "==") == 0) {
    r->op = 0;
    return 1;
  }
  if (NuStrICmp(s, "<") == 0) {
    r->op = 1;
    return 1;
  }
  if (NuStrICmp(s, ">") == 0) {
    r->op = 2;
    return 1;
  }
  if (NuStrICmp(s, "<=") == 0) {
    r->op = 3;
    return 1;
  }
  if (NuStrICmp(s, ">=") == 0) {
    r->op = 4;
    return 1;
  }
  if (NuStrICmp(s, "!=") == 0) {
    r->op = 5;
    return 1;
  }
  return 0;
}

static __forceinline int Unk6b2800FirstOp(const char *s, Unk6b2800Rec *r) {
  if (NuStrICmp(s, "=") == 0) {
    r->op = 0;
    return 1;
  }
  if (NuStrICmp(s, "==") == 0) {
    r->op = 0;
    return 1;
  }
  if (NuStrICmp(s, "<") == 0) {
    r->op = 1;
    return 1;
  }
  if (NuStrICmp(s, ">") == 0) {
    r->op = 2;
    return 1;
  }
  if (NuStrICmp(s, "<=") == 0) {
    r->op = 3;
    return 1;
  }
  if (NuStrICmp(s, ">=") == 0) {
    r->op = 4;
    return 1;
  }
  if (NuStrICmp(s, "!=") == 0) {
    r->op = 5;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006b2800
static i32 ConditionsParseLineRunTime(AISYS_s *sys, AIPACKET_s *packet,
                                      AISCRIPTPROCESS_s *process, char **args,
                                      i32 index) {
  Unk6b2800Src *src = (Unk6b2800Src *)process;
  char *name = args[0];
  void *cond = AIConditionFind(name);
  Unk6b2800Rec rec;
  if (cond != 0) {
    memset(&rec, 0, sizeof(rec));
    rec.cond = cond;
    char *t = args[1];
    int idx = 2;
    if (!Unk6b2800FirstOp(t, &rec)) {
      rec.tok = t;
      t = args[2];
      idx = 3;
      Unk6b2800Op(t, &rec);
    }
    char *e = args[idx];
    if (rec.f28 == 0) {
      char *p = NuStrIStr(e, "param");
      if (p != 0) {
        rec.idx = (u8)NuAToI(p);
        if (rec.idx <= 3) {
          rec.flags |= 4;
        }
      } else {
        int k = 0;
        do {
          char *nm = *(char **)(src->sub + 0x1c + k * 8);
          if (nm == 0) {
            k++;
            continue;
          }
          if (NuStrICmp(nm, e) == 0) {
            rec.idx = (u8)k;
            rec.flags |= 4;
            break;
          }
          k++;
        } while (k < 4);
      }
      if ((rec.flags & 4) == 0) {
        rec.value = AiParseExpression(e);
        if (g_unk00ad4530 != 0) {
          rec.flags |= 8;
          rec.idx = 0;
          rec.expr = e;
        }
      }
    }
  } else {
    if (g_unk00ad4524 == 1) {
      AIDebugUnk006a10c0(name, *(i32 *)(src->sub + 8),
                         *(i32 *)(src->tail + 0x18));
    } else {
      AIDebugUnk006a10a0(name, *(i32 *)(src->sub + 8),
                         *(i32 *)(src->tail + 0x18));
    }
  }
  return FUN_006b2650(sys, process, packet, &rec, index);
}

// FUNCTION: LEGOBATMAN 0x006b2aa0
void xConditions(struct nufpar_s *parser) {
  i32 complex_idx = 0;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0) {
      return;
    }
    if (NuStrICmp(parser->word_buf, "SetPlatform") == 0) {
      NuFParGetWord(parser);
      g_unk00ad99dcb4 = AiSysIsCurrentPlatform(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "EndPlatform") == 0) {
      g_unk00ad99dcb4 = 1;
    } else if (g_unk00ad99dcb4 != 0) {
      if (NuStrICmp(parser->word_buf, "IF") == 0) {
        FUN_006a1d90(parser, &complex_idx);
      } else if (NuStrICmp(parser->word_buf, "OnMacro") == 0) {
        XCondNode *macro;
        NuFParGetWord(parser);
        macro = (XCondNode *)NuListGetHead(
            (NULISTHDR *)((XCondScript *)load_aiscript)->macros);
        while (macro != 0) {
          if (NuStrICmp(macro->name, parser->word_buf) == 0) {
            AIScriptCopyConditions(macro->list, load_conditionshdr, load_buff,
                                   load_endbuff);
            FUN_006a1c90((Unk6a1c90Cond *)NuListGetTail(load_conditionshdr),
                         (Unk6a1c90Parser *)parser);
            break;
          }
          macro = (XCondNode *)NuListGetNext(
              (NULISTHDR *)((XCondScript *)load_aiscript)->macros,
              (NULISTLNK *)macro);
        }
        if (macro == 0) {
          if (g_unk00ad4524 == 1) {
            AIDebugUnk006a10b0(
                parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          } else {
            AIDebugUnk006a10a0(
                parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          }
        }
      } else if (NuStrChr(parser->word_buf, '{') == 0) {
        if (g_unk00ad4524 == 1) {
          AIDebugUnk006a10c0(((XCondScript *)load_aiscript)->f8,
                             g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
        } else {
          AIDebugUnk006a10a0(((XCondScript *)load_aiscript)->f8,
                             g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
        }
      }
    }
  }
}

struct XActMacro {
  char pad0[8];
  char *name;
  char actions[1];
};
struct XActAction {
  char pad0[8];
  char **params;
  i32 param_count;
  void *definition;
};
extern void *load_actionshdr;

// FUNCTION: LEGOBATMAN 0x006b2d00
void xActions(struct nufpar_s *parser) {
  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0) {
      return;
    }
    if (NuStrICmp(parser->word_buf, "SetPlatform") == 0) {
      NuFParGetWord(parser);
      g_unk00ad99dcb4 = AiSysIsCurrentPlatform(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "EndPlatform") == 0) {
      g_unk00ad99dcb4 = 1;
    } else if (g_unk00ad99dcb4 != 0) {
      if (NuStrICmp(parser->word_buf, "DoMacro") == 0) {
        XActMacro *macro;
        NuFParGetWord(parser);
        macro = (XActMacro *)NuListGetHead(
            (NULISTHDR *)((char *)load_aiscript + 0x54));
        while (macro != 0) {
          if (NuStrICmp(macro->name, parser->word_buf) == 0) {
            FUN_006a28d0((NULISTHDR *)macro->actions,
                         (NULISTHDR *)load_actionshdr, load_buff, load_endbuff);
            break;
          }
          macro = (XActMacro *)NuListGetNext(
              (NULISTHDR *)((char *)load_aiscript + 0x54), (NULISTLNK *)macro);
        }
        if (macro == 0) {
          if (g_unk00ad4524 == 1) {
            AIDebugUnk006a10b0(
                parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          } else {
            AIDebugUnk006a10a0(
                parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          }
        }
      } else {
        char params[24][128];
        void *definition = AIActionFind(parser->word_buf);
        if (definition != 0) {
          i32 param_count;
          i32 i;
          XActAction *action = (XActAction *)FUN_006a17f0(
              load_buff, load_endbuff, sizeof(XActAction));
          if (action == 0) {
            continue;
          }
          memset(action, 0, sizeof(XActAction));
          NuListAppend((NULISTHDR *)load_actionshdr, (NULISTLNK *)action);
          action->definition = definition;
          param_count = 0;
          while (NuFParGetWord(parser) != 0) {
            if (NuStrCmp(parser->word_buf, "\\") == 0) {
              NuFParGetLine(parser);
            } else {
              NuStrCpy(params[param_count++], parser->word_buf);
            }
          }
          if (param_count != 0) {
            action->params = (char **)FUN_006a17f0(
                load_buff, load_endbuff, param_count * sizeof(char *));
            if (action->params != 0) {
              action->param_count = param_count;
              for (i = 0; i < param_count; i++) {
                action->params[i] =
                    AIScriptCopyString(params[i], load_buff, load_endbuff);
              }
            }
          }
        } else if (NuStrChr(parser->word_buf, '{') == 0) {
          if (g_unk00ad4524 == 1) {
            AIDebugUnk006a10b0(
                parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          } else {
            AIDebugUnk006a10a0(
                parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          }
        }
      }
    }
  }
}

// keyword "INCLUDE" in table 0x0099dce0
// FUNCTION: LEGOBATMAN 0x006b32f0
void xInclude(struct nufpar_s *parser) {
  VARIPTR *tmp_buf = load_buff;
  VARIPTR *tmp_buf_end = load_endbuff;
  AISCRIPT_s *tmp_script = load_aiscript;
  NuFParGetWord(parser);
  NuFParSuspend(parser);
  AIScriptOpenPakFileParse(&load_aiscript, load_pakfile, parser->word_buf,
                           load_path, load_buff, load_endbuff);
  NuFParResume(parser);
  load_buff = tmp_buf;
  load_endbuff = tmp_buf_end;
  load_aiscript = tmp_script;
}

struct LAPNode {
  char pad0[0xc];
  short f0c;
  char pad0e[0x32];
  u32 flags;
};
struct LAPSys {
  char pad0[0x228];
  char scripts[1];
};
extern "C" {
void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
i32 NuMemFileOpen(void *buf, i32 size, i32 mode);
i32 NuFilePakGetItem(void *pak, char *name);
i32 NuFilePakGetItemInfo(void *pak, i32 item, void **addr, i32 *size);
static char *AIScriptLoadPakFile(void *pak, char *path, void *a1, void *a2,
                                 void *a3);
i32 AIScriptBuildDerivedScript(LAPNode *script, VARIPTR *buffer, VARIPTR *end,
                               LAPSys *sys);
extern i32 ai_onlyusepackfile;

struct XRefScript {
  char pad0[8];
  char *name;
  char pad0c[4];
  char *return_state_name;
  char pad14[4];
  u32 flags;
  char conditions[8];
};

struct XMacro {
  NULISTLNK list_node;
  char *name;
  NULISTHDR nodes; // conditions or actions
};

// keyword "CONDITIONMACRO" in table 0x0099dce0
// FUNCTION: LEGOBATMAN 0x006b3160
void xConditionMacro(struct nufpar_s *parser) {
  XMacro *macro;

  if (NuFParGetWord(parser) == 0)
    return;
  VARIPTR *buf = load_buff;
  VARIPTR *buf_end = load_endbuff;
  macro = (XMacro *)AIScriptBufferAlloc(buf, buf_end, sizeof(XMacro));
  if (macro == 0)
    return;
  memset(macro, 0, sizeof(XMacro));
  macro->name = AIScriptCopyString(parser->word_buf, buf, buf_end);
  NuListAppend((NULISTHDR *)((char *)load_aiscript + 0x4c), &macro->list_node);
  load_conditionshdr = &macro->nodes;
  condition_has_no_goto = 1;
  xConditions(parser);
  load_conditionshdr = 0;
  condition_has_no_goto = 0;
}

// keyword "ACTIONMACRO" in table 0x0099dce0
// FUNCTION: LEGOBATMAN 0x006b3230
void xActionMacro(struct nufpar_s *parser) {
  XMacro *macro;

  if (NuFParGetWord(parser) == 0)
    return;
  VARIPTR *buf = load_buff;
  VARIPTR *buf_end = load_endbuff;
  macro = (XMacro *)AIScriptBufferAlloc(buf, buf_end, sizeof(XMacro));
  if (macro == 0)
    return;
  memset(macro, 0, sizeof(XMacro));
  macro->name = AIScriptCopyString(parser->word_buf, buf, buf_end);
  NuListAppend((NULISTHDR *)((char *)load_aiscript + 0x54), &macro->list_node);
  load_actionshdr = &macro->nodes;
  xActions(parser);
  load_actionshdr = 0;
}

// FUNCTION: LEGOBATMAN 0x006b3370
void xRefScript(struct nufpar_s *parser) {
  XRefScript *reference;
  VARIPTR saved_buffer;
  i32 done;

  if (g_unk00ad4508 == 0) {
    return;
  }
  saved_buffer = *load_buff;
  reference = (XRefScript *)AIScriptBufferAlloc(load_buff, load_endbuff, 0x24);
  if (reference == 0) {
    return;
  }
  memset(reference, 0, 0x24);
  done = 0;
  while (!done && NuFParGetLine(parser) != 0) {
    while (!done && NuFParGetWord(parser) != 0) {
      char *cursor;
      if (NuStrICmp(parser->word_buf, "}") == 0) {
        done = 1;
      } else if ((cursor = NuStrIStr(parser->word_buf, "Script")) != 0) {
        cursor += 7;
        reference->name = AIScriptCopyString(cursor, load_buff, load_endbuff);
      } else if ((cursor = NuStrIStr(parser->word_buf, "ReturnState")) != 0) {
        cursor += 12;
        reference->return_state_name =
            AIScriptCopyString(cursor, load_buff, load_endbuff);
      } else if (NuStrICmp(parser->word_buf, "CONDITIONS") == 0) {
        load_conditionshdr = (NULISTHDR *)reference->conditions;
        condition_has_no_goto = 1;
        xConditions(parser);
        load_conditionshdr = 0;
        condition_has_no_goto = 0;
      } else if (NuStrIStr(parser->word_buf, "Source") != 0) {
        if (NuStrIStr(parser->word_buf, "Global") != 0) {
          reference->flags |= 1;
        } else if (NuStrIStr(parser->word_buf, "Level") != 0) {
          reference->flags |= 2;
        }
      }
    }
  }
  if (reference->name != 0) {
    if ((reference->flags & 3) == 0) {
      reference->flags |= 3;
    }
    NuListAppend(g_unk00ad4508, (NULISTLNK *)reference);
  } else {
    AIDebugUnk006a10b0();
    *load_buff = saved_buffer;
  }
}

void *AIStateFind(char *name, void *script);

struct nufpar_s *NuFParCreate(char *filename);
void NuFParDestroy(struct nufpar_s *parser);
i32 NuFParPushCom(struct nufpar_s *parser, void *commands);
i32 NuFParInterpretWord(struct nufpar_s *parser);
extern char g_unk0099dce0[];
// GLOBAL: LEGOBATMAN 0x00ad4520
extern i32 aiscript_const_curr;

// FUNCTION: LEGOBATMAN 0x006b3020
void AIScriptOpenPakFileParse(AISCRIPT_s **script_ref, void *pak,
                              char *filename, char *path, VARIPTR *buffer,
                              VARIPTR *end) {
  struct nufpar_s *parser =
      (struct nufpar_s *)AIScriptOpenParser(pak, filename, path, buffer, end);
  char script_name[64];
  char *extension;
  AISCRIPT_s *script;
  if (parser != 0) {
    if (*script_ref == 0) {
      script = (AISCRIPT_s *)AIScriptBufferAlloc(buffer, end, 0x5c);
      *script_ref = script;
      if (script != 0) {
        memset(script, 0, 0x5c);
        NuStrCpy(script_name, filename);
        extension = NuStrIStr(script_name, ".scp");
        if (extension != 0) {
          *extension = 0;
        }
        (*script_ref)->name = AIScriptCopyString(script_name, buffer, end);
      }
    }
    AIScriptLoadBody(buffer, (NUFPAR *)parser, end, *script_ref);
    NuFParDestroy(parser);
  } else if (g_unk00ad4524 == 1) {
    AIDebugUnk006a10b0(filename);
  } else {
    AIDebugUnk006a10a0(filename);
  }
}
struct BPInner {
  char pad0[0x20];
  char *name;
  void *state;
};

// FUNCTION: LEGOBATMAN 0x006b3690
static char *AIScriptLoadPakFile(void *pak, char *path, void *a1, void *a2,
                                 void *a3) {
  char *script = 0;
  load_path = path;
  load_pakfile = pak;
  AIScriptOpenPakFileParse((AISCRIPT_s **)&script, pak, (char *)a1, path,
                           (VARIPTR *)a2, (VARIPTR *)a3);
  load_path = 0;
  load_pakfile = 0;
  if (script != 0) {
    NULISTLNK *outer = NuListGetHead((NULISTHDR *)(script + 0x14));
    while (outer != 0) {
      char *o = (char *)outer;
      BPInner *in = (BPInner *)NuListGetHead((NULISTHDR *)(o + 8));
      while (in != 0) {
        in->state = AIStateFind(in->name, script);
        if (in->name != 0 && in->state == 0) {
          if (g_unk00ad4524 == 1) {
            AIDebugUnk006a10b0(in->name, *(void **)(script + 8),
                               *(void **)(o + 0x18));
          } else {
            AIDebugUnk006a10a0(in->name, *(void **)(script + 8),
                               *(void **)(o + 0x18));
          }
        }
        in = (BPInner *)NuListGetNext((NULISTHDR *)(o + 8), (NULISTLNK *)in);
      }
      NULISTLNK *other = NuListGetNext((NULISTHDR *)(script + 0x14), outer);
      while (other != 0) {
        if (NuStrICmp(*(char **)(o + 0x18), *(char **)((char *)other + 0x18)) ==
            0) {
          if (g_unk00ad4524 == 1) {
            AIDebugUnk006a10b0(*(void **)(o + 0x18), *(void **)(script + 8));
          } else {
            AIDebugUnk006a10a0(*(void **)(o + 0x18), *(void **)(script + 8));
          }
        }
        other = NuListGetNext((NULISTHDR *)(script + 0x14), other);
      }
      outer = NuListGetNext((NULISTHDR *)(script + 0x14), outer);
    }
  }
  return script;
}

// FUNCTION: LEGOBATMAN 0x006b37e0
void AIScriptLoadAllPakFile(void *pak, char *path, VARIPTR *buffer,
                            VARIPTR *end_buffer, AISYS_s *sys_) {
  LAPSys *sys = (LAPSys *)sys_;
  char *scripts;
  NUFPAR *parser;
  i32 file;
  void *memfile;
  i32 memfile_size;
  i32 item_index;
  i32 file_count;
  i32 i;
  i32 done;
  char filepath[0x80];
  char script_files[0x80][0x18];
  LAPNode *script;

  file_count = 0;
  scripts = (sys != NULL) ? sys->scripts : (char *)&global_aiscripts;
  file = 0;
  if (pak != NULL) {
    item_index = NuFilePakGetItem(pak, "script.txt");
    if (item_index != 0) {
      NuFilePakGetItemInfo(pak, item_index, &memfile, &memfile_size);
      file = NuMemFileOpen(memfile, memfile_size, 0);
      if (file == 0) {
        AIDebugUnk006a10c0();
      }
    } else if (g_unk00ad4524 == 1) {
      AIDebugUnk006a10c0();
    } else {
      AIDebugUnk006a10a0();
    }
    if (file == 0 && ai_onlyusepackfile == 1) {
      if (g_unk00ad4524 == 1) {
        AIDebugUnk006a10b0();
      } else {
        AIDebugUnk006a10a0();
      }
    }
  }

  if (file == 0) {
    sprintf(filepath, "%s\\script.txt", path);
    file = NuFileOpen(filepath, 0);
  }

  if (file != 0) {
    parser = NuFParOpen(file);
    if (parser != NULL) {
      while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrLen(parser->word_buf) > 15u) {
          AIDebugUnk006a10a0(parser->word_buf);
        }
        NuStrCpy(script_files[file_count], parser->word_buf);
        NuStrCat(script_files[file_count], ".scp");
        file_count++;
      }
      NuFParClose(parser);
    }
    NuFileClose(file);
  }

  for (i = 0; i < file_count; i++) {
    script = (LAPNode *)AIScriptLoadPakFile(pak, path, script_files[i], buffer,
                                            end_buffer);
    if (script != NULL) {
      NuListAppend((NULISTHDR *)scripts, (NULISTLNK *)script);
      script->f0c = 0;
      if (sys != NULL) {
        script->flags |= 1u;
      }
    }
  }

  if (sys != NULL) {
    done = 0;
    while (!done) {
      done = 1;
      script = (LAPNode *)NuListGetHead((Unk6acb00Hdr *)sys->scripts);
      while (script != NULL) {
        if (AIScriptBuildDerivedScript(script, buffer, end_buffer, sys) == 0) {
          done = 0;
        }
        script = (LAPNode *)NuListGetNext((NULISTHDR *)sys->scripts,
                                          (NULISTLNK *)script);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006b3a60
void AIScriptLoadAll(char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys) {
  void *pak;
  VARIPTR pak_start;
  char filepath[0x80];
  i32 pak_size;

  pak = 0;
  pak_start = *buf_end;

  if (ai_usepackfile) {
    sprintf(filepath, "%s\\ai.pak", path);

    pak_size = NuFileSize(filepath);
    if (pak_size > 0) {
      pak_start.addr = buf_end->addr - ((pak_size + 0x10) & ~0xf);
      pak = NuFilePakLoad(filepath, &pak_start, *buf_end, 0x10);
    }
  }

  AIScriptLoadAllPakFile(pak, path, buf, &pak_start, sys);
}

i32 AIScriptSetInterrupt(AISCRIPTPROCESS_s *processor, u8 priority, u8 id,
                         char *state_name, f32 time);

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
i32 NuRand(struct NURAND *rand);

#define RESPAWN_LOCATOR(packet) (*(void **)((u8 *)(packet) + 0x1b4))

struct BugPitScanNode {
  char pad0[8];
  f32 value;
  char pad1[2];
  u8 flags;
  i8 slot;
  char pad2[2];
  char *str;
  char pad3[0xc];
  i32 field_1c;
};

i32 FUN_006b2650(void *a, void *proc, void *packet, void *node, i32 idx);
void FUN_006b3b20(void *list, void *packet, void *proc);

struct AICONDITIONDEF {
  char pad0[4];
  f32 (*eval_fn)(AISYS_s *, AISCRIPTPROCESS_s *, AIPACKET_s *, i32,
                 i32); // 0x04
};

// GLOBAL: LEGOBATMAN 0x00ad4538
extern f32 g_unk00ad4538;
// FUNCTION: LEGOBATMAN 0x006b2650
i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor,
                 AIPACKET_s *packet, AICONDITION *condition, i32 stack_index) {
  f32 comparison_value;
  f32 (*eval_fn)(AISYS_s *, AISCRIPTPROCESS_s *, AIPACKET_s *, i32, i32);
  AICONDITION *pc;

  eval_fn = ((AICONDITIONDEF *)condition->definition)->eval_fn;
  if (eval_fn != NULL) {
    g_unk00ad4538 = eval_fn(system, processor, packet, condition->argument,
                            condition->initialized_argument);
  }
  pc = condition->parameter_condition;
  if (pc != NULL && pc->definition != NULL) {
    eval_fn = ((AICONDITIONDEF *)pc->definition)->eval_fn;
    if (eval_fn != NULL) {
      comparison_value = eval_fn(system, processor, packet, condition->argument,
                                 condition->initialized_argument);
    } else {
      comparison_value = g_unk00ad4538;
    }
  } else if ((condition->flags & 8) != 0) {
    if (processor->param_stack[stack_index].is_first_time_state != 0) {
      processor->param_stack[stack_index]
          .complex_params[condition->param_index] =
          AIParamToFloatEx(packet, processor, condition->complex_expression);
    }
    comparison_value = processor->param_stack[stack_index]
                           .complex_params[condition->param_index];
  } else if ((condition->flags & 4) != 0) {
    comparison_value = processor->params[condition->param_index];
  } else {
    comparison_value = condition->param_value;
  }
  switch (condition->comparison) {
  case 0:
    if (NuFabs(g_unk00ad4538 - comparison_value) <= 1e-05f) {
      return 1;
    }
    break;
  case 1:
    if (g_unk00ad4538 < comparison_value) {
      return 1;
    }
    break;
  case 2:
    if (g_unk00ad4538 > comparison_value) {
      return 1;
    }
    break;
  case 3:
    if (g_unk00ad4538 <= comparison_value + (f64)0.00001f) {
      return 1;
    }
    break;
  case 4:
    if (g_unk00ad4538 >= comparison_value - (f64)0.00001f) {
      return 1;
    }
    break;
  case 5:
    if (NuFabs(g_unk00ad4538 - comparison_value) > 1e-05f) {
      return 1;
    }
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006b3b20
static void FUN_006b3b20(NULISTHDR *conditions, AIPACKET_s *packet,
                         AISCRIPTPROCESS_s *processor, AICONDITION *condition,
                         i32 stack_index) {
  AICONDITION *remaining;

  if (processor->param_stack[stack_index].force_complex_eval != 0) {
    if (processor->param_stack[stack_index].is_first_time_state != 0) {
      remaining =
          (AICONDITION *)NuListGetNext(conditions, (NULISTLNK *)condition);
      while (remaining != NULL) {
        if ((remaining->flags & 8) != 0) {
          processor->param_stack[stack_index]
              .complex_params[remaining->param_index] = AIParamToFloatEx(
              packet, processor, remaining->complex_expression);
        }
        remaining =
            (AICONDITION *)NuListGetNext(conditions, &remaining->list_node);
      }
    }
    processor->param_stack[stack_index].force_complex_eval = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006b3ba0
static AICONDITION *FUN_006b3ba0(i32 stack_index, AISYS_s *system,
                                 NULISTHDR *conditions, AIPACKET_s *packet,
                                 AISCRIPTPROCESS_s *processor) {
  AICONDITION *condition;

  if (processor != NULL && conditions != NULL) {
    for (condition = (AICONDITION *)NuListGetHead(conditions);
         condition != NULL; condition = (AICONDITION *)NuListGetNext(
                                conditions, &condition->list_node)) {
      if (condition->definition != NULL &&
          FUN_006b2650(system, processor, packet, condition, stack_index) !=
              0) {
        if ((condition->flags & 1) == 0) {
          FUN_006b3b20(conditions, packet, processor, condition, stack_index);
          processor->param_stack[stack_index].is_first_time_state = 0;
          return condition;
        }
      } else {
        while (condition != NULL && (condition->flags & 1) != 0) {
          condition =
              (AICONDITION *)NuListGetNext(conditions, &condition->list_node);
          if (condition == NULL) {
            break;
          }
          if (processor->param_stack[stack_index].is_first_time_state != 0 &&
              (condition->flags & 8) != 0) {
            processor->param_stack[stack_index]
                .complex_params[condition->param_index] = AIParamToFloatEx(
                packet, processor, condition->complex_expression);
            condition->param_value =
                processor->param_stack[stack_index]
                    .complex_params[condition->param_index];
          }
        }
        if (condition == NULL) {
          break;
        }
      }
    }
    FUN_006b3b20(conditions, packet, processor, condition, stack_index);
    processor->param_stack[stack_index].is_first_time_state = 0;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006b4170
i32 Action_SetRespawnLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 elapsed) {
  struct AILOCATOR_s *locators[32];
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  if (first_time != 0) {
    RESPAWN_LOCATOR(packet) = processor->locator;
    i32 count = 0;
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "locator");
      if (value != NULL) {
        if (count < 32) {
          locators[count] = AIPathFindLocator(sys, value + 8);
          if (locators[count] != NULL)
            count++;
        }
      } else if (NuStrICmp(params[i], "clear") == 0) {
        RESPAWN_LOCATOR(packet) = NULL;
        return 1;
      }
    }
    if (count != 0)
      RESPAWN_LOCATOR(packet) = locators[NuRand(NULL) % count];
  }
  return 1;
}

// AISYS_s +0x21c
struct AIBLOCKPATHSYS_s {
  u8 path_count; // 0x00
  u8 pad1[8 - 1];
  void *active_path; // 0x08
};

#define BP_PATHSYS(sys) (*(AIBLOCKPATHSYS_s **)((u8 *)(sys) + 0x21c))

void AIPathCnxSetTemporaryBlock(void *path, char *from, char *to, i32 blocked);

struct UnkCnxView {
  u32 traversal_flags[2];
  u8 pad[8];
  u8 node_indices[2];
};
struct UnkNodeView {
  u8 pad[0x28];
  u8 connection_count;
  u8 pad2[0xb];
  UnkCnxView **connections;
  u8 pad3[0x5c - 0x38];
};
struct UnkPathView {
  u8 pad[0x7c];
  UnkNodeView *nodes;
};
UnkNodeView *AIPathFindNode(void *system, void *path, char *name);

// FUNCTION: LEGOBATMAN 0x006b4290
void AIPathCnxSetTemporaryBlock(void *p, char *from_name, char *to_name,
                                i32 blocked) {
  UnkPathView *path = (UnkPathView *)p;
  UnkNodeView *from;
  UnkNodeView *to;
  UnkCnxView *connection;
  i32 to_index;
  i32 index;
  i32 direction;
  if (path == 0 || from_name == 0 || to_name == 0) {
    return;
  }
  from = AIPathFindNode(0, path, from_name);
  to = AIPathFindNode(0, path, to_name);
  if (from == 0 || to == 0) {
    return;
  }
  to_index = to - path->nodes;
  for (index = 0; index < from->connection_count; index++) {
    if (from->connections[index]->node_indices[0] == to_index) {
      direction = 1;
    } else if (from->connections[index]->node_indices[1] == to_index) {
      direction = 0;
    } else {
      continue;
    }
    connection = from->connections[index];
    if (connection != 0) {
      if (blocked != 0) {
        connection->traversal_flags[direction] |= 0x80000000;
      } else {
        connection->traversal_flags[direction] &= ~0x80000000;
      }
    }
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x006b4350
i32 Action_BlockPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                     AIPACKET_s *packet, char **params, i32 param_count,
                     i32 first_time, f32 elapsed) {
  char *from = NULL;
  char *to = NULL;
  i32 blocked = 1;
  i32 both_ways = 0;
  if (sys != NULL && BP_PATHSYS(sys) != NULL &&
      BP_PATHSYS(sys)->path_count != 0 && first_time != 0) {
    for (i32 index = 0; index < param_count; ++index) {
      char *value = NuStrIStr(params[index], "from");
      if (value != NULL) {
        from = value + 5;
        continue;
      }
      value = NuStrIStr(params[index], "to");
      if (value != NULL)
        to = value + 3;
      else if (NuStrICmp(params[index], "bothways") == 0)
        both_ways = 1;
      else if (NuStrICmp(params[index], "FALSE") == 0)
        blocked = 0;
    }
    if (from != NULL && to != NULL) {
      AIPathCnxSetTemporaryBlock(BP_PATHSYS(sys)->active_path, from, to,
                                 blocked);
      if (both_ways)
        AIPathCnxSetTemporaryBlock(BP_PATHSYS(sys)->active_path, to, from,
                                   blocked);
    }
  }
  return 1;
}

struct AIPATHCNXOBS_s {
  u32 traversal_flags; // 0x00
  u8 pad4[0x16 - 4];
  u8 open; // 0x16
};

AIPATHCNXOBS_s *AIPathFindPathCnx(AISYS_s *sys, void *path, char *from,
                                  char *to, i32 *direction);

// active path +0x7c: nodes, radius at +0x10
#define BPPATH_RADIUS0(sys)                                                    \
  (*(f32 *)(*(u8 **)((u8 *)BP_PATHSYS(sys)->active_path + 0x7c) + 0x10))

// AIPATHCNX_s: lengths
struct AIPATHCNXLEN_s {
  u32 traversal_flags[2]; // 0x00
  u8 pad8[0x1c - 8];
  f32 horizontal_distance;     // 0x1c
  f32 max_horizontal_distance; // 0x20
};

// FUNCTION: LEGOBATMAN 0x006b4470
i32 Action_PathConnectionMaxLength(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                   AIPACKET_s *packet, char **params,
                                   i32 param_count, i32 first_time,
                                   f32 elapsed) {
  f32 length = 0.0f;
  char *to = NULL;
  char *from = NULL;
  if (sys != NULL && first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "from");
      if (value != NULL)
        from = value + 5;
      else if ((value = NuStrIStr(params[i], "to")) != NULL)
        to = value + 3;
      else if ((value = NuStrIStr(params[i], "length")) != NULL)
        length = AIParamToFloatEx(packet, processor, value + 7);
    }
    if (from != NULL && to != NULL) {
      i32 direction;
      AIPATHCNXLEN_s *connection = (AIPATHCNXLEN_s *)AIPathFindPathCnx(
          sys, BP_PATHSYS(sys)->active_path, from, to, &direction);
      if (connection != NULL) {
        connection->max_horizontal_distance = length;
        if (length == 0.0f) {
          connection->traversal_flags[0] &= ~0x08000000;
          connection->traversal_flags[1] &= ~0x08000000;
        } else if (connection->horizontal_distance >
                   length + BPPATH_RADIUS0(sys) + BPPATH_RADIUS0(sys)) {
          connection->traversal_flags[0] |= 0x08000000;
          connection->traversal_flags[1] |= 0x08000000;
        } else {
          connection->traversal_flags[0] &= ~0x08000000;
          connection->traversal_flags[1] &= ~0x08000000;
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b45a0
i32 Action_PathConnectionObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                  AIPACKET_s *packet, char **params,
                                  i32 param_count, i32 first_time,
                                  f32 elapsed) {
  char *from = NULL;
  char *to = NULL;
  i32 open = 0;
  if (sys != NULL && first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "from");
      if (value != NULL)
        from = value + 5;
      else if ((value = NuStrIStr(params[i], "to")) != NULL)
        to = value + 3;
      else if (NuStrICmp(params[i], "open") == 0)
        open = 1;
    }
    if (from != NULL && to != NULL) {
      i32 direction;
      AIPATHCNXOBS_s *connection =
          AIPathFindPathCnx(sys, NULL, from, to, &direction);
      if (connection != NULL && (connection->traversal_flags & 0x20000000) != 0)
        connection->open = open;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b4670
i32 Action_SetInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                        AIPACKET_s *packet, char **params, i32 param_count,
                        i32 is_first_time, f32 dt) {
  f32 time = 0.0f;
  u8 priority = 0;
  u8 id = 0;
  char *state_name = 0;
  char *value;
  if (is_first_time && processor != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if ((value = NuStrIStr(params[i], "priority")) != 0) {
        priority = (u8)AIParamToFloatEx(packet, processor, value + 9);
      } else if ((value = NuStrIStr(params[i], "id")) != 0) {
        id = (u8)AIParamToFloatEx(packet, processor, value + 3);
      } else if ((value = NuStrIStr(params[i], "state")) != 0) {
        state_name = value + 6;
      } else if ((value = NuStrIStr(params[i], "time")) != 0) {
        time = AIParamToFloatEx(packet, processor, value + 5);
      }
    }
    if (state_name != 0)
      AIScriptSetInterrupt(processor, priority, id, state_name, time);
  }
  return 1;
}

void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag,
                              void *context, u32 flags);

i32 NuStrCmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x006b47e0
i32 Action_ClearInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 is_first_time, f32 dt) {
  char *state_name = NULL;
  i32 i;
  char *value;

  if (is_first_time) {
    if (processor != NULL) {
      for (i = 0; i < param_count; i++) {
        value = NuStrIStr(params[i], "state");
        if (value != NULL) {
          state_name = value + 6;
        }
      }
      if (state_name != NULL && processor->interrupt_state != NULL &&
          NuStrCmp(state_name, processor->interrupt_state->name) == 0) {
        processor->interrupt_timer = 0.0f;
        processor->interrupt_priority = 0;
        processor->interrupt_id = 0;
        processor->interrupt_state = NULL;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b4f70
void AISysRegisterDefaultPathCnxTypes(void) {
  AISysRegisterPathCnxType("Permanent Block", "PermBlock", 0x40000000, 0, 0);
  AISysRegisterPathCnxType("Temporary Block", "Block", 0x80000000, 0, 0);
  AISysRegisterPathCnxType("Link Obstacle", "Obstacle", 0x20000000, 0, 1);
}

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

i32 NuThreadCreate(unsigned long(__stdcall *func)(void *), void *param,
                   i32 priority);
unsigned long __stdcall FUN_006adda0(void *param);
// GLOBAL: LEGOBATMAN 0x00ad4544
extern i32 g_ad4544;

// GLOBAL: LEGOBATMAN 0x0099e298
extern char *AiLevelPathName;

extern "C" void EdFileSetMedia(i32 media);
extern "C" void EdFileSetPakFile(void *pak);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" i32 EdFileClose(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileMovePointer(i32 length);
void AIPathCalcExtents(AIPATH *path);
int NuSpecialFind(struct nugscn_s *scene, struct nuhspecial_s *dest, char *name,
                  int flags);

// GLOBAL: LEGOBATMAN 0x0099e278
extern i32 Unk_99e278;
// GLOBAL: LEGOBATMAN 0x0099e280
extern f32 Unk_99e280;

// FUNCTION: LEGOBATMAN 0x006b4fc0
void Unk_006b4fc0(void) {
  Unk_99e278 = 2;
  g_ad437c = NuThreadCreate(FUN_006adda0, 0, -1);
  g_ad4364 = NuThreadCreateCriticalSection();
  g_ad4544 = 1;
}
// GLOBAL: LEGOBATMAN 0x0099e284
extern u8 AiLoadActivationDifficulty;
// GLOBAL: LEGOBATMAN 0x00ad52cc
extern i8 AiLoadMinimumRespawnCount;
// GLOBAL: LEGOBATMAN 0x00ad52cd
extern i8 AiLoadMaximumRespawnCount;
// GLOBAL: LEGOBATMAN 0x00ad68d0
extern f32 AiLoadMinimumRespawnTime;
// GLOBAL: LEGOBATMAN 0x00ad68d4
extern f32 AiLoadMaximumRespawnTime;
// GLOBAL: LEGOBATMAN 0x00ad68d8
extern f32 AiLoadStartStagger;
// GLOBAL: LEGOBATMAN 0x00ad68f0
extern u8 (*Unk_ad68f0)(char *name);
// GLOBAL: LEGOBATMAN 0x00ad6900
extern i32 (*g_unk00ad6900)(char *name);
// GLOBAL: LEGOBATMAN 0x00ad6924
extern void (*GameAILoadFn)(AISYS *system, i32 version, nugscn_s *scene,
                            VARIPTR *buffer, VARIPTR *buffer_end);
// GLOBAL: LEGOBATMAN 0x00ad6930
extern f32 (*GetViewRangeFn)(i32 model_id);
// GLOBAL: LEGOBATMAN 0x00ad6934
extern f32 (*GetHearDistanceFn)(i32 model_id);
// GLOBAL: LEGOBATMAN 0x00ad6938
extern f32 (*GetMaxViewHeightFn)(i32 model_id);
// GLOBAL: LEGOBATMAN 0x00ad693c
extern f32 (*GetMinViewHeightFn)(i32 model_id);
// GLOBAL: LEGOBATMAN 0x00ad694c
extern i32 (*g_unk00ad694c)(i32 type, char *name);

// FUNCTION: LEGOBATMAN 0x006b5000
static AISYS *AISysLoadPrivate(void *pak, nugscn_s *scene, char *directory,
                               VARIPTR *buffer, VARIPTR *buffer_end,
                               i32 storage_size, char *name, char *parameter,
                               char *load_directory) {
  char ai2_path[128];
  char script_path[128];
  char special_name[256];
  char variant_name[32];
  char member_path[32];
  char character_name[32];
  char reference_name[16];
  AISYS *system;
  i32 is_open;
  i32 version;
  i32 index;
  i32 search;
  u16 connection_index;
  sprintf(ai2_path, "%sLevels\\%s\\%s\\%s.ai2", AiLevelPathName, load_directory,
          parameter, name);
  system = (AISYS *)AISysBufferAlloc(buffer, buffer_end, sizeof(AISYS));
  if (system != NULL) {
    memset(system, 0, sizeof(*system));
    system->storage_size = storage_size;
    if (storage_size < 0) {
      system->storage_size = -storage_size;
    }
    system->storage =
        AISysBufferAlloc(buffer, buffer_end, system->storage_size);
    system->storage_end = *buffer;
    memset(system->storage, 0, system->storage_size);
    system->storage_cursor.void_ptr = system->storage;
    EdFileSetMedia(1);
    is_open = 0;
    if (pak != NULL) {
      sprintf(member_path, "%s.ai2", name);
      EdFileSetPakFile(pak);
      is_open = EdFileOpen(member_path, 0);
    }
    if (is_open == 0) {
      EdFileSetPakFile(NULL);
      is_open = EdFileOpen(ai2_path, 0);
    }
    if (is_open != 0) {
      version = EdFileReadInt();
      system->scene = scene;
      system->path_sys = (AIPATHSYS *)AISysLoadPaths(
          &system->storage_cursor, version, scene, &system->storage_end);
      if (version >= 4) {
        system->area_count = EdFileReadInt();
        if (system->area_count != 0) {
          system->areas = (AIAREA *)AISysBufferAlloc(
              &system->storage_cursor, &system->storage_end,
              system->area_count * sizeof(AIAREA));
          for (index = 0; index < system->area_count; ++index) {
            AIAREA *area = &system->areas[index];
            EdFileRead(area->name, 16);
            area->position.x = EdFileReadFloat();
            area->position.y = EdFileReadFloat();
            area->position.z = EdFileReadFloat();
            area->half_width = EdFileReadFloat();
            area->height = EdFileReadFloat();
            area->half_depth = EdFileReadFloat();
            area->rotation = EdFileReadShort();
            area->system = system;
            if (version > 19) {
              area->game_flags = (u8)EdFileReadChar();
            } else {
              EdFileReadChar();
            }
            EdFileReadChar();
          }
        }
      }
      if (system->path_sys != NULL) {
        if (version >= 6) {
          system->locator_count = EdFileReadInt();
          if (system->locator_count != 0) {
            system->locators = (AILOCATOR *)AISysBufferAlloc(
                &system->storage_cursor, &system->storage_end,
                system->locator_count * sizeof(AILOCATOR));
            for (index = 0; index < system->locator_count; ++index) {
              AILOCATOR *locator = &system->locators[index];
              EdFileRead(locator->name, 16);
              locator->position.x = EdFileReadFloat();
              locator->position.y = EdFileReadFloat();
              locator->position.z = EdFileReadFloat();
              locator->rotation = EdFileReadShort();
              locator->path_info.path =
                  system->path_sys->paths[(u8)EdFileReadChar()];
              locator->path_info.direction = (u8)EdFileReadChar();
              connection_index = EdFileReadShort();
              locator->path_info.connection =
                  &locator->path_info.path->connections[connection_index];
              locator->path_info.distance = EdFileReadFloat();
              locator->path_info.width = EdFileReadFloat();
              if (version > 14) {
                locator->rotation_offset = EdFileReadInt();
              }
            }
          }
          if (version > 17) {
            system->locator_set_count = EdFileReadInt();
            if (system->locator_set_count != 0) {
              system->locator_sets = (AILOCATORSET *)AISysBufferAlloc(
                  &system->storage_cursor, &system->storage_end,
                  system->locator_set_count * sizeof(AILOCATORSET));
              for (index = 0; index < system->locator_set_count; ++index) {
                AILOCATORSET *set = &system->locator_sets[index];
                EdFileRead(set->name, 16);
                set->locator_count = (i8)EdFileReadInt();
                set->locator_entries = (u8 *)AISysBufferAlloc(
                    &system->storage_cursor, &system->storage_end,
                    set->locator_count * sizeof(AILOCATORSET));
                for (search = 0; search < set->locator_count; ++search) {
                  set->locator_entries[search] = (u8)EdFileReadChar();
                }
                set->assigned = (u8 *)AISysBufferAlloc(&system->storage_cursor,
                                                       &system->storage_end,
                                                       set->locator_count);
                memset(set->assigned, 0, set->locator_count);
              }
            }
          }
        }
        system->creature_count = EdFileReadInt();
        if (system->creature_count != 0) {
          system->creatures = (AICREATURE *)AISysBufferAlloc(
              &system->storage_cursor, &system->storage_end,
              system->creature_count * sizeof(AICREATURE));
          for (index = 0; index < system->creature_count; ++index) {
            AICREATURE *creature = &system->creatures[index];
            EdFileRead(creature->name, 16);
            EdFileRead(creature->script_name, 16);
            if (strlen(creature->script_name) == 0) {
              strcpy(creature->script_name, "default");
            }
            if (version > 13) {
              EdFileRead(character_name, 32);
            } else {
              EdFileRead(character_name, 16);
            }
            if (g_unk00ad6900 != NULL) {
              creature->type = (i16)g_unk00ad6900(character_name);
            }
            if (version > 20) {
              i32 length = EdFileReadChar();
              if (length != 0) {
                EdFileRead(variant_name, length);
                if (g_unk00ad694c != NULL) {
                  creature->variant =
                      (i16)g_unk00ad694c(creature->type, variant_name);
                }
              }
            } else {
              creature->variant = 0;
            }
            creature->position.x = EdFileReadFloat();
            creature->position.y = EdFileReadFloat();
            creature->position.z = EdFileReadFloat();
            creature->y_rotation = EdFileReadShort();
            if (version > 15) {
              creature->set = (u8)EdFileReadChar();
            }
            creature->count = (u8)EdFileReadChar();
            creature->count_across = (u8)EdFileReadChar();
            creature->active_mask = EdFileReadInt();
            creature->x_spacing = EdFileReadFloat();
            creature->z_spacing = EdFileReadFloat();
            creature->flags = EdFileReadInt();
            creature->path_info.path =
                system->path_sys->paths[(u8)EdFileReadChar()];
            creature->path_info.direction = (u8)EdFileReadChar();
            connection_index = EdFileReadShort();
            creature->path_info.connection =
                &creature->path_info.path->connections[connection_index];
            if (version > 2) {
              creature->script_params[0] = EdFileReadFloat();
              creature->script_params[1] = EdFileReadFloat();
              creature->script_params[2] = EdFileReadFloat();
              creature->script_params[3] = EdFileReadFloat();
            }
            if (version >= 4 && EdFileReadInt() != 0) {
              EdFileRead(reference_name, 16);
              for (search = 0; search < system->area_count; ++search) {
                AIAREA *entry = &system->areas[search];
                if (NuStrICmp(reference_name, entry->name) == 0) {
                  creature->area = entry;
                  break;
                }
              }
            }
            if (version >= 6 && EdFileReadInt() != 0) {
              EdFileRead(reference_name, 16);
              for (search = 0; search < system->locator_count; ++search) {
                AILOCATOR *entry = &system->locators[search];
                if (NuStrICmp(reference_name, entry->name) == 0) {
                  creature->locator = entry;
                  break;
                }
              }
            }
            if (version > 16 && EdFileReadInt() != 0) {
              EdFileRead(reference_name, 16);
              for (search = 0; search < system->locator_count; ++search) {
                AILOCATOR *entry = &system->locators[search];
                if (NuStrICmp(reference_name, entry->name) == 0) {
                  creature->respawn_locator = entry;
                  break;
                }
              }
            }
            if (version > 7) {
              creature->activation_difficulty = (u8)EdFileReadChar();
              creature->min_respawn_count = EdFileReadChar();
              creature->max_respawn_count = EdFileReadChar();
              creature->activation_type = (u8)EdFileReadChar();
              creature->min_respawn_time = EdFileReadFloat();
              creature->max_respawn_time = EdFileReadFloat();
            } else {
              creature->activation_difficulty = AiLoadActivationDifficulty;
              creature->min_respawn_count = AiLoadMinimumRespawnCount;
              creature->max_respawn_count = AiLoadMaximumRespawnCount;
              creature->min_respawn_time = AiLoadMinimumRespawnTime;
              creature->max_respawn_time = AiLoadMaximumRespawnTime;
            }
            if (version > 9) {
              creature->start_stagger = EdFileReadFloat();
            } else {
              creature->start_stagger = AiLoadStartStagger;
            }
            switch (creature->activation_type) {
            case 1:
              EdFileRead(reference_name, 16);
              for (search = 0; search < system->area_count; ++search) {
                AIAREA *entry = &system->areas[search];
                if (NuStrICmp(reference_name, entry->name) == 0) {
                  creature->activate_area = entry;
                  break;
                }
              }
              break;
            }
            if (version > 10) {
              creature->view_distance = EdFileReadFloat();
              creature->hear_distance = EdFileReadFloat();
              creature->max_view_height = EdFileReadFloat();
              creature->min_view_height = EdFileReadFloat();
              EdFileReadInt();
              if (GetViewRangeFn != NULL && creature->view_distance == 0.0f) {
                creature->view_distance = GetViewRangeFn(creature->type);
              }
              if (GetHearDistanceFn != NULL &&
                  creature->hear_distance == 0.0f) {
                creature->hear_distance = GetHearDistanceFn(creature->type);
              }
              if (GetMaxViewHeightFn != NULL &&
                  creature->max_view_height == 0.0f) {
                creature->max_view_height = GetMaxViewHeightFn(creature->type);
              }
              if (GetMinViewHeightFn != NULL &&
                  creature->min_view_height == 0.0f) {
                creature->min_view_height = GetMinViewHeightFn(creature->type);
              }
            } else {
              if (GetViewRangeFn != NULL) {
                creature->view_distance = GetViewRangeFn(creature->type);
              } else {
                creature->view_distance = 1.0f;
              }
              if (GetHearDistanceFn != NULL) {
                creature->hear_distance = GetHearDistanceFn(creature->type);
              } else {
                creature->hear_distance = 1.0f;
              }
              if (GetMaxViewHeightFn != NULL) {
                creature->max_view_height = GetMaxViewHeightFn(creature->type);
              } else {
                creature->max_view_height = 1.0f;
              }
              if (GetMinViewHeightFn != NULL) {
                creature->min_view_height = GetMinViewHeightFn(creature->type);
              } else {
                creature->min_view_height = 1.0f;
              }
            }
          }
        }
        if (version > 12) {
          system->antinode_count = EdFileReadInt();
          if (system->antinode_count != 0) {
            system->antinodes = (AIANTINODE *)AISysBufferAlloc(
                &system->storage_cursor, &system->storage_end,
                system->antinode_count * sizeof(AIANTINODE));
            for (index = 0; index < system->antinode_count; ++index) {
              AIANTINODE *antinode = &system->antinodes[index];
              i32 length;
              antinode->enabled = 1;
              antinode->position.x = EdFileReadFloat();
              antinode->position.y = EdFileReadFloat();
              antinode->position.z = EdFileReadFloat();
              antinode->radius = EdFileReadFloat();
              antinode->base_radius = antinode->radius;
              antinode->base_height = antinode->radius;
              antinode->min_y = EdFileReadFloat();
              antinode->max_y = EdFileReadFloat();
              antinode->min_y_offset = antinode->min_y - antinode->position.y;
              antinode->max_y_offset = antinode->max_y - antinode->position.y;
              if (version > 14) {
                antinode->rotation = EdFileReadInt();
                antinode->base_radius = EdFileReadFloat();
                antinode->base_height = EdFileReadFloat();
                antinode->type = (u8)EdFileReadChar();
              } else {
                EdFileReadChar();
              }
              EdFileReadChar();
              EdFileReadChar();
              antinode->game_flags = (u8)EdFileReadChar();
              length = EdFileReadChar();
              if (length != 0) {
                EdFileRead(special_name, length);
                antinode->has_special =
                    (u8)(NuSpecialFind(scene, &antinode->special_handle,
                                       special_name, 1) != 0);
                antinode->special_position.x = EdFileReadFloat();
                antinode->special_position.y = EdFileReadFloat();
                antinode->special_position.z = EdFileReadFloat();
                if (version > 14) {
                  antinode->rotation_offset = EdFileReadInt();
                }
              }
            }
          }
        }
        if (version > 6 && GameAILoadFn != NULL) {
          GameAILoadFn(system, version, scene, buffer, buffer_end);
        }
      }
      EdFileClose();
    }
    if (storage_size < 0) {
      system->storage_end = system->storage_cursor;
      system->storage_size = system->storage_cursor.addr - (u32)system->storage;
      *buffer = system->storage_cursor;
    }
    sprintf(script_path, "%sLevels\\%s\\%s", AiLevelPathName, directory,
            parameter);
    AIScriptLoadAllPakFile(pak, script_path, buffer, buffer_end,
                           (AISYS_s *)system);
    AISysSetLevelPath((Unk6a63a0Obj *)system, NULL);
  }
  return system;
}

// FUNCTION: LEGOBATMAN 0x006b5cb0
void *AISysLoadEx(void *buffer, void *buffer_end, int storage_size, void *scene,
                  char *directory, char *name, char *parameter,
                  char *load_directory) {
  VARIPTR pak_start = *(VARIPTR *)buffer_end;
  void *pak = NULL;
  char path[128];
  if (ai_usepackfile != 0) {
    i32 pak_size;
    sprintf(path, "%sLevels\\%s\\%s\\ai.pak", AiLevelPathName, directory,
            parameter);
    pak_size = NuFileSize(path);
    if (pak_size > 0) {
      pak_start.addr = ((VARIPTR *)buffer_end)->addr - ((pak_size + 16) & ~15u);
      pak = NuFilePakLoad(path, &pak_start, *(VARIPTR *)buffer_end, 16);
    }
  }
  return AISysLoadPrivate(pak, (nugscn_s *)scene, directory, (VARIPTR *)buffer,
                          (VARIPTR *)buffer_end, storage_size, name, parameter,
                          load_directory);
}

// FUNCTION: LEGOBATMAN 0x006b5db0
void *AISysLoad(void *buffer, void *buffer_end, int storage_size, void *scene,
                char *directory, char *name, char *parameter) {
  return AISysLoadEx(buffer, buffer_end, storage_size, scene, directory, name,
                     parameter, directory);
}

void AIMoveToDestination(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                         i32 checks);

// GLOBAL: LEGOBATMAN 0x0099e2b0
extern f32 AIPathConnectionMargin;

void AIPathNodeUpdatePos(void *, AIPATH *, AIPATHNODE *);

// FUNCTION: LEGOBATMAN 0x006b5de0
void Unk_006b5de0(void) {}

// FUNCTION: LEGOBATMAN 0x006b5df0
void Unk_006b5df0(void) {}

// FUNCTION: LEGOBATMAN 0x006b5e00
static u32 CharacterTestPathCnx(AIPACKET *packet, AISYS *system,
                                APIOBJECT *object, AIPATHCNX *connection,
                                i32 direction, f32 *nearest_distance) {
  AIPATH *path;
  u32 flags;
  AIPATHCNX *current;
  AIPATHNODE *shared;
  AIPATHNODE *first;
  AIPATHNODE *second;
  f32 first_radius;
  i32 narrow;
  f32 second_radius;
  NUVEC delta;
  NUVEC local;
  NUVEC radial;
  f32 height_distance;
  f32 distance;
  f32 clearance;
  i32 node_index;
  i32 angle;
  NUVEC wall;
  f32 length;
  f32 denominator;
  f32 numerator;
  f32 fraction;
  f32 height;
  f32 minimum;
  f32 maximum;

  path = packet->path_info.path;
  if (connection->last_search_checksum == path->search_checksum) {
    return 0;
  }
  if (path->nodes == NULL) {
    return 0;
  }
  connection->last_search_checksum = path->search_checksum;
  if (*(void **)((u8 *)object + 0x54) != NULL) {
    if ((connection->traversal_flags[0] | connection->traversal_flags[1]) !=
        0) {
      flags = connection->traversal_flags[0] | connection->traversal_flags[1];
      if (direction == -1) {
        if ((*(u32 *)((u8 *)packet + 0x1fc) & flags) == 0 ||
            (flags & (0x08000000 | 0x10000000 | 0x80000000)) != 0) {
          return 0;
        }
      } else {
        flags = connection->traversal_flags[direction];
        if (flags != 0 &&
            ((*(u32 *)((u8 *)packet + 0x1fc) & flags) == 0 ||
             (flags & (0x08000000 | 0x10000000 | 0x80000000)) != 0)) {
          return 0;
        }
      }
    }
  }
  if (!object->player_controlled && packet->current_route != 0xff &&
      ((u64)connection->route_mask & ((u64)1 << packet->current_route)) == 0) {
    current = packet->path_info.connection;
    if (current == NULL || current == connection) {
      return 0;
    }
    shared = NULL;
    if (current->node_indices[0] == connection->node_indices[0]) {
      shared = &path->nodes[current->node_indices[0]];
    } else if (current->node_indices[0] == connection->node_indices[1]) {
      shared = &path->nodes[current->node_indices[0]];
    } else if (current->node_indices[1] == connection->node_indices[0]) {
      shared = &path->nodes[current->node_indices[1]];
    } else if (current->node_indices[1] == connection->node_indices[1]) {
      shared = &path->nodes[current->node_indices[1]];
    }
    if (shared == NULL || ((u64)shared->route_boundary_mask &
                           ((u64)1 << packet->current_route)) == 0) {
      return 0;
    }
  }
  if (direction == -1) {
    direction = 0;
  }
  first = &path->nodes[connection->node_indices[0]];
  second = &path->nodes[connection->node_indices[1]];
  narrow = 0;
  if (first->radius > AIPathConnectionMargin + object->collision_radius) {
    first_radius = first->radius - object->collision_radius;
  } else {
    first_radius = first->radius;
    narrow = 1;
  }
  if (second->radius > AIPathConnectionMargin + object->collision_radius) {
    second_radius = second->radius - object->collision_radius;
  } else {
    second_radius = second->radius;
    narrow = 1;
  }
  if (first->has_special != 0 &&
      (path->updated_node_bits[connection->node_indices[0] / 8] &
       (1 << (connection->node_indices[0] % 8))) == 0) {
    AIPathNodeUpdatePos(system, path, first);
  }
  if (second->has_special != 0 &&
      (path->updated_node_bits[connection->node_indices[1] / 8] &
       (1 << (connection->node_indices[1] % 8))) == 0) {
    AIPathNodeUpdatePos(system, path, second);
  }

  delta.x = object->position.x - first->position.x;
  delta.z = object->position.z - first->position.z;

  NuVecRotateY(&local, &delta, -connection->rotation);

  if (connection->horizontal_distance <
      AIPathFabs(second_radius - first_radius)) {
    if (second_radius > first_radius) {
      first_radius = second_radius;
      first = second;
    }
    height_distance = AIPathFabs(first->position.y - packet->terrain_origin.y);
    distance = NuVecXZDist(&object->position, &first->position, &radial);

    if (packet->terrain_origin.y < first->min_height ||
        packet->terrain_origin.y > first->max_height) {
      clearance = distance - first_radius;
      clearance = height_distance > clearance ? height_distance : clearance;
    } else if (distance <= first_radius) {
      packet->path_info.narrow_path = narrow;
      packet->path_info.on_path = 1;
      AISysCharacterSetPathCnx(packet, &object->position, connection,
                               direction);
      packet->path_info.distance = local.z / connection->horizontal_distance;
      packet->path_info.width = local.x;
      packet->last_path_position = object->position;
      node_index = first - path->nodes;
      path->inside_node_bits[node_index / 8] |= 1 << (node_index % 8);
      packet->inside_path_node = node_index;
      if (NuVecXZDistSqr(&object->position, &second->position, &radial) <=
          second_radius * second_radius) {
        node_index = second - path->nodes;
        path->inside_node_bits[node_index / 8] |= 1 << (node_index % 8);
        packet->inside_path_node = node_index;
      }
      return 1;
    } else {
      clearance = distance - first_radius;
    }
    if (clearance < *nearest_distance) {
      *nearest_distance = clearance;
      AISysCharacterSetPathCnx(packet, &object->position, connection,
                               direction);
      packet->path_info.distance = local.z / connection->horizontal_distance;
      packet->path_info.width = local.x;
      if (distance <= first_radius) {
        packet->last_path_position.x = object->position.x;
        packet->last_path_position.z = object->position.z;
      } else {
        packet->last_path_position.x = radial.x * first_radius / distance;
        packet->last_path_position.x += first->position.x;
        packet->last_path_position.z = radial.z * first_radius / distance;
        packet->last_path_position.z += first->position.z;
      }
      packet->last_path_position.y = first->position.y;
      packet->inside_path_node = -1;
    }
    return 0;
  }

  angle =
      NuASin((second_radius - first_radius) / connection->horizontal_distance);
  wall = local;
  if (wall.x < 0.0f) {
    wall.x = -wall.x;
  }
  NuVecRotateY(&wall, &wall, -angle);
  length = NuSinApprox(angle + 0x4000) * connection->horizontal_distance;
  if (wall.z < 0.0f) {
    height_distance = AIPathFabs(first->position.y - packet->terrain_origin.y);
    distance = NuVecXZDist(&object->position, &first->position, &radial);

    if (packet->terrain_origin.y < first->min_height ||
        packet->terrain_origin.y > first->max_height) {
      clearance = distance - first_radius;
      clearance = height_distance > clearance ? height_distance : clearance;
    } else if (distance <= first_radius) {
      packet->path_info.narrow_path = narrow;
      packet->path_info.on_path = 1;
      AISysCharacterSetPathCnx(packet, &object->position, connection,
                               direction);
      packet->path_info.distance = local.z / connection->horizontal_distance;
      packet->path_info.width = local.x;
      packet->last_path_position = object->position;
      path->inside_node_bits[connection->node_indices[0] / 8] |=
          1 << (connection->node_indices[0] % 8);
      packet->inside_path_node = connection->node_indices[0];
      return 1;
    } else {
      clearance = distance - first_radius;
    }
    if (clearance < *nearest_distance) {
      *nearest_distance = clearance;
      AISysCharacterSetPathCnx(packet, &object->position, connection,
                               direction);
      packet->path_info.distance = local.z / connection->horizontal_distance;
      packet->path_info.width = local.x;
      if (distance <= first_radius) {
        packet->last_path_position.x = object->position.x;
        packet->last_path_position.z = object->position.z;
      } else {
        packet->last_path_position.x = radial.x * first_radius / distance;
        packet->last_path_position.x += first->position.x;
        packet->last_path_position.z = radial.z * first_radius / distance;
        packet->last_path_position.z += first->position.z;
      }
      packet->last_path_position.y = first->position.y;
      packet->inside_path_node = -1;
    }
    if (!(wall.z > length)) {
      return 0;
    }
  }
  if (wall.z > length) {
    height_distance = AIPathFabs(second->position.y - packet->terrain_origin.y);
    distance = NuVecXZDist(&object->position, &second->position, &radial);

    if (packet->terrain_origin.y < second->min_height ||
        packet->terrain_origin.y > second->max_height) {
      clearance = distance - second_radius;
      clearance = height_distance > clearance ? height_distance : clearance;
    } else if (distance <= second_radius) {
      packet->path_info.narrow_path = narrow;
      packet->path_info.on_path = 1;
      AISysCharacterSetPathCnx(packet, &object->position, connection,
                               direction);
      packet->path_info.distance = local.z / connection->horizontal_distance;
      packet->path_info.width = local.x;
      packet->last_path_position = object->position;
      path->inside_node_bits[connection->node_indices[1] / 8] |=
          1 << (connection->node_indices[1] % 8);
      packet->inside_path_node = connection->node_indices[1];
      return 1;
    } else {
      clearance = distance - second_radius;
    }
    if (clearance < *nearest_distance) {
      *nearest_distance = clearance;
      AISysCharacterSetPathCnx(packet, &object->position, connection,
                               direction);
      packet->path_info.distance = local.z / connection->horizontal_distance;
      packet->path_info.width = local.x;
      if (distance <= second_radius) {
        packet->last_path_position.x = object->position.x;
        packet->last_path_position.z = object->position.z;
      } else {
        packet->last_path_position.x = radial.x * second_radius / distance;
        packet->last_path_position.x += second->position.x;
        packet->last_path_position.z = radial.z * second_radius / distance;
        packet->last_path_position.z += second->position.z;
      }
      packet->last_path_position.y = second->position.y;
      packet->inside_path_node = -1;
    }
    return 0;
  }
  if (first_radius > local.z) {
    height = first->position.y;
    minimum = first->min_height;
    maximum = first->max_height;
    if (local.z > connection->horizontal_distance - second_radius) {
      minimum = second->min_height < minimum ? second->min_height : minimum;
      maximum = second->max_height > maximum ? second->max_height : maximum;
    }
  } else if (local.z > connection->horizontal_distance - second_radius) {
    height = second->position.y;
    minimum = second->min_height;
    maximum = second->max_height;
  } else {
    denominator =
        connection->horizontal_distance - (first_radius + second_radius);
    numerator = local.z - first_radius;
    fraction = AIPathSafeDivide(numerator, denominator);
    height =
        second->position.y * fraction + first->position.y * (1.0f - fraction);
    minimum =
        second->min_height * fraction + first->min_height * (1.0f - fraction);
    maximum =
        second->max_height * fraction + first->max_height * (1.0f - fraction);
  }
  height_distance = AIPathFabs(height - packet->terrain_origin.y);

  if (height_distance > 0.0f && (packet->terrain_origin.y < minimum ||
                                 packet->terrain_origin.y > maximum)) {
    clearance = wall.x - first_radius;
    clearance = height_distance > clearance ? height_distance : clearance;
  } else if (first_radius > wall.x) {
    packet->path_info.narrow_path = narrow;
    packet->path_info.on_path = 1;
    AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
    packet->path_info.distance = local.z / connection->horizontal_distance;
    packet->path_info.width = local.x;
    packet->last_path_position = object->position;
    packet->inside_path_node = -1;
    if (first_radius > local.z) {
      if (NuVecXZDistSqr(&object->position, &first->position, &radial) <=
          first_radius * first_radius) {
        path->inside_node_bits[connection->node_indices[0] / 8] |=
            1 << (connection->node_indices[0] % 8);
        packet->inside_path_node = connection->node_indices[0];
      }
    } else if (local.z > length - second_radius) {
      if (NuVecXZDistSqr(&object->position, &second->position, &radial) <=
          second_radius * second_radius) {
        path->inside_node_bits[connection->node_indices[1] / 8] |=
            1 << (connection->node_indices[1] % 8);
        packet->inside_path_node = connection->node_indices[1];
      }
    }
    return 1;
  } else {
    clearance = wall.x - first_radius;
  }
  if (clearance < *nearest_distance) {
    *nearest_distance = clearance;
    AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
    packet->path_info.distance = local.z / connection->horizontal_distance;
    packet->path_info.width = local.x;
    if (wall.x < first_radius) {
      packet->last_path_position.x = object->position.x;
      packet->last_path_position.z = object->position.z;
    } else {
      wall.x = first_radius;
      NuVecRotateY(&wall, &wall, angle);
      if (local.x < 0.0f) {
        wall.x = -wall.x;
      }
      NuVecRotateY(&wall, &wall, connection->rotation);
      packet->last_path_position.x = wall.x + first->position.x;
      packet->last_path_position.z = first->position.z + wall.z;
    }
    packet->last_path_position.y = first->position.y;
    packet->inside_path_node = -1;
  }
  return 0;
}

void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH *path);
i32 AIPathCheckExtents(AIPATH *, nuvec_s *);

// FUNCTION: LEGOBATMAN 0x006b6c40
void AISysGetCharacterPathPos(AISYS *system, APIOBJECT *object,
                              AIPACKET *packet, i32 checks, i32 ground) {
  f32 nearest_distance_squared;
  u16 previous_flags;
  AIPATH *path;
  AIPATHCNX *current_connection;
  i32 current_direction;
  i32 check_adjacent_connections;
  AIPATHNODE *first_node;
  AIPATHCNX *candidate;
  i32 candidate_direction;
  AIPATHNODE *second_node;
  i32 remaining_checks;
  AIPATHNODE *node;
  AIPATH *original_path;
  AIPATHCNX *original_connection;
  i32 original_direction;
  i32 position_inside_path_bounds;
  i32 connection_index;

  nearest_distance_squared = 3.402823466e+38f;

  previous_flags = packet->path_info.flags_word;
  packet->path_info.flags_word =
      (previous_flags & ~(1 | 2 | 8)) | ((previous_flags & 1) << 1);

  if (system == 0 || system->path_sys == 0 ||
      system->path_sys->path_count == 0) {
    packet->path_info.on_path = 0;
    AISysCharacterSetPath((AIPACKET_s *)packet, 0);
    packet->path_info.connection = 0;
    packet->next_route = 0;
    packet->current_route = 0xff;
    return;
  }

  path = packet->path_info.path;
  if (path == 0) {
    if ((packet->navigation_flags & 2) != 0) {
      AISysCharacterSetPath((AIPACKET_s *)packet, system->path_sys->paths[0]);
    } else {
      AISysCharacterSetPath((AIPACKET_s *)packet,
                            system->path_sys->active_path);
    }
    packet->path_info.connection = 0;
    packet->current_route = 0xff;
    packet->next_route = 0;
    packet->path_info.next_check = 0;
    packet->path_info.path_index = 0;
  }
  path = packet->path_info.path;
  AISysResetPathSearchConnectionChecks(path);

  current_connection = packet->path_info.connection;
  if (current_connection != 0) {
    current_direction = packet->path_info.direction;
    if (CharacterTestPathCnx(packet, system, object, current_connection,
                             current_direction,
                             &nearest_distance_squared) != 0) {
      return;
    }

    check_adjacent_connections = (object->flags_low & 0x80) != 0 ||
                                 (packet->path_target == 0 &&
                                  packet->path_update_flag == 0 && ground != 0);
    if (!check_adjacent_connections) {
      return;
    }

    path = packet->path_info.path;
    first_node =
        &path->nodes[current_connection->node_indices[current_direction]];
    for (connection_index = 0; connection_index < first_node->connection_count;
         ++connection_index) {
      candidate = first_node->connections[connection_index];
      if (candidate != current_connection) {
        candidate_direction =
            candidate->node_indices[0] !=
            current_connection->node_indices[current_direction];
        if (CharacterTestPathCnx(packet, system, object, candidate,
                                 candidate_direction,
                                 &nearest_distance_squared) != 0) {
          return;
        }
      }
    }

    path = packet->path_info.path;
    second_node =
        &path->nodes[current_connection->node_indices[current_direction == 0]];
    for (connection_index = 0; connection_index < second_node->connection_count;
         ++connection_index) {
      candidate = second_node->connections[connection_index];
      if (candidate != current_connection) {
        candidate_direction =
            candidate->node_indices[0] !=
            current_connection->node_indices[current_direction == 0];
        if (CharacterTestPathCnx(packet, system, object, candidate,
                                 candidate_direction,
                                 &nearest_distance_squared) != 0) {
          return;
        }
      }
    }
  }

  if ((packet->navigation_flags & 2) == 0) {
    remaining_checks = checks;
    if (remaining_checks > packet->path_info.path->node_count) {
      remaining_checks = packet->path_info.path->node_count;
    }
    for (; remaining_checks > 0; --remaining_checks) {
      node = &packet->path_info.path->nodes[packet->path_info.next_check];
      for (connection_index = 0; connection_index < node->connection_count;
           ++connection_index) {
        candidate = node->connections[connection_index];
        if (CharacterTestPathCnx(packet, system, object, candidate, -1,
                                 &nearest_distance_squared) != 0) {
          return;
        }
      }
      packet->path_info.next_check = (packet->path_info.next_check + 1) %
                                     packet->path_info.path->node_count;
    }
    return;
  }

  original_path = packet->path_info.path;
  original_connection = packet->path_info.connection;
  original_direction = packet->path_info.direction;

  // MATCH-EXCEPTION: the original tests the u8 index against -1 (never true
  // after promotion) and then 0xff.
  if (packet->path_info.path_index == -1 ||
      packet->path_info.path_index == 0xff) {
    packet->path_info.path_index = original_path->index;
  }
  if (packet->path_info.path_index >= system->path_sys->path_count) {
    packet->path_info.path_index = 0;
  }

  packet->path_info.path =
      system->path_sys->paths[packet->path_info.path_index];
  if (packet->path_info.next_check >= packet->path_info.path->node_count) {
    packet->path_info.next_check = 0;
  }
  AISysResetPathSearchConnectionChecks(packet->path_info.path);

  position_inside_path_bounds = 0;
  for (remaining_checks = checks; remaining_checks > 0; --remaining_checks) {
    if (!position_inside_path_bounds) {
      position_inside_path_bounds =
          AIPathCheckExtents(packet->path_info.path, &packet->owner->position);
    }

    if (position_inside_path_bounds) {
      node = &packet->path_info.path->nodes[packet->path_info.next_check];
      for (connection_index = 0; connection_index < node->connection_count;
           ++connection_index) {
        candidate = node->connections[connection_index];
        if (CharacterTestPathCnx(packet, system, object, candidate, -1,
                                 &nearest_distance_squared) != 0) {
          return;
        }
      }
    }

    ++packet->path_info.next_check;
    if (packet->path_info.next_check < packet->path_info.path->node_count &&
        position_inside_path_bounds) {
      continue;
    }

    ++packet->path_info.path_index;
    packet->path_info.next_check = 0;
    if (packet->path_info.path_index >= system->path_sys->path_count) {
      packet->path_info.path_index = 0;
    }

    packet->path_info.path =
        system->path_sys->paths[packet->path_info.path_index];
    packet->path_info.connection = 0;
    packet->current_route = 0xff;
    packet->next_route = 0;
    AISysResetPathSearchConnectionChecks(packet->path_info.path);
    position_inside_path_bounds = 0;
  }

  packet->path_info.path = original_path;
  packet->path_info.connection = original_connection;
  packet->path_info.direction = original_direction;
}

// FUNCTION: LEGOBATMAN 0x006b8920
void FUN_006b8920(void *a, char *self, int c, int d) {
  int f1b8 = *(int *)(self + 0x1b8);
  int f1bc = *(int *)(self + 0x1bc);
  int f1c0 = *(int *)(self + 0x1c0);
  int *temp3;
  AIMoveToDestination((AISYS *)a, (AIPACKET *)self, (APIOBJECT *)c, d);
  *(int *)(self + 0x1b8) = f1b8;
  temp3 = (int *)(self + 0x1bc);
  *temp3 = f1bc;
  *(int *)(self + 0x1c0) = f1c0;
}

struct Unk6b8c30Self {
  char pad0[0x104];
  i32 i104;
  i32 i108;
  i32 i10c;
  f32 f110;
  char pad114[0x158 - 0x114];
  void *p158;
  void *p15c;
  char pad160[0x1f0 - 0x160];
  u32 flags;
};
struct Unk6b8c30Tgt {
  char pad0[0x5c];
  i32 i5c;
  i32 i60;
  i32 i64;
};
void FUN_006ae860(void *a, Unk6b8c30Self *self, Unk6b8c30Tgt *tgt, int d);
void FUN_006b8b40(void *a, Unk6b8c30Self *self, Unk6b8c30Tgt *tgt, int d);

// FUNCTION: LEGOBATMAN 0x006b8970
void FUN_006b8970(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                  i32 checks) {
  nuvec_s difference;
  f32 distance;
  nuvec_s position;
  nuvec_s path_position;
  AIPathInfoW path_info;

  distance = NuVecXZDist(&object->position, &packet->fallback_destination,
                         &difference);
  if (distance == 0.0f) {
    difference.x = packet->movement_parameter;
    difference.y = 0.0f;
    difference.z = 0.0f;
  } else {
    NuVecScale(&difference, &difference, packet->movement_parameter / distance);
  }
  NuVecAdd(&packet->movement_destination, &packet->fallback_destination,
           &difference);
  packet->movement_stopping_distance = 0.0f;
  distance = NuVecXZDist(&packet->movement_destination, &object->position,
                         &difference);
  if (distance > ai_moveradius) {
    NuVecScale(&difference, &difference, ai_moveradius / distance);
    NuVecAdd(&packet->movement_destination, &object->position, &difference);
  }

  path_info = packet->path_info;
  position = object->position;
  path_position = packet->last_path_position;
  object->position = packet->movement_destination;
  AISysGetCharacterPathPos(system, object, packet, 0, 1);
  packet->movement_destination = packet->last_path_position;
  packet->path_info = path_info;
  object->position = position;
  packet->last_path_position = path_position;
}

// FUNCTION: LEGOBATMAN 0x006b8b40
void FUN_006b8b40(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                  i32 checks) {
  nuvec_s difference;
  f32 distance;

  if (new_retreat != 0) {
    FUN_006b8970(system, packet, object, checks);
    return;
  }
  if ((packet->path_info.flags & 1) != 0) {
    distance = NuVecXZDist(&object->position, &packet->fallback_destination,
                           &difference);
    if (distance == 0.0f) {
      difference.x = packet->movement_parameter;
      difference.y = 0.0f;
      difference.z = 0.0f;
    } else {
      NuVecScale(&difference, &difference,
                 packet->movement_parameter / distance);
    }
    NuVecAdd(&packet->movement_destination, &object->position, &difference);
    packet->movement_stopping_distance = 0.0f;
  } else {
    AIRetreatFromDestinationPath(system, packet, object, checks);
  }
}

// FUNCTION: LEGOBATMAN 0x006b8c30
void FUN_006b8c30(void *a, Unk6b8c30Self *self, Unk6b8c30Tgt *tgt, f32 d) {
  self->flags &= 0xdfffffff;
  if (g_unk00ad6958 &&
      ((int (*)(void *, void *, void *))g_unk00ad6958)(a, self, tgt)) {
    self->flags |= 0x80080000;
    return;
  }
  if (self->p158 && self->p15c) {
    self->i104 = tgt->i5c;
    self->i108 = tgt->i60;
    self->i10c = tgt->i64;
    self->f110 = 0.0f;
    switch (self->flags & 7) {
    case 1:
      AIMoveToDestination((AISYS *)a, (AIPACKET *)self, (APIOBJECT *)tgt,
                          *(i32 *)&d);
      break;
    case 6:
      FUN_006b8920(a, (char *)self, (int)tgt, *(int *)&d);
      break;
    case 2:
      FUN_006b8b40(a, self, tgt, *(int *)&d);
      break;
    case 3:
      ((void (*)(void *, Unk6ae750Self *, Unk6aecb0Tgt *, int))FUN_006ae750)(
          a, (Unk6ae750Self *)self, (Unk6aecb0Tgt *)tgt, *(int *)&d);
      break;
    case 4:
      FUN_006ae860(a, self, tgt, *(int *)&d);
      break;
    case 7:
      ((void (*)(void *, Unk6aecb0Self *, Unk6aecb0Tgt *, int))FUN_006aecb0)(
          a, (Unk6aecb0Self *)self, (Unk6aecb0Tgt *)tgt, *(int *)&d);
      break;
    case 5:
      break;
    }
    self->flags &= 0xfffffff8;
  } else {
    Unk6aed60((Unk6aecb0Self *)self, (Unk6aecb0Tgt *)tgt);
  }
}

// FUNCTION: LEGOBATMAN 0x006b8d90
Unk006aefa0 *FUN_006b8d90(VARIPTR *cursor, VARIPTR *end, i32 count) {
  Unk006aefa0 *sys =
      (Unk006aefa0 *)AISysBufferAlloc(cursor, end, sizeof(Unk006aefa0));
  if (sys != NULL) {
    memset(sys, 0, sizeof(*sys));
    sys->items = (char *)AISysBufferAlloc(cursor, end, count * 0x30);
    if (sys->items != NULL) {
      sys->count = count;
      FUN_006aefa0(sys);
    }
  }
  return sys;
}

// FUNCTION: LEGOBATMAN 0x006b8e20
NULISTLNK *FUN_006b8e20(char *self, const char *name, int unused) {
  NULISTLNK *result = 0;
  if (self != 0) {
    result = (NULISTLNK *)unused;
    if (result == 0) {
      if (name != 0) {
        unsigned int hash = FUN_006af1a0(name);
        NULISTLNK *n = NuListGetHead((NULISTHDR *)(self + 0x10));
        while (n != 0) {
          if (hash == *(unsigned int *)((char *)n + 0x28)) {
            return n;
          }
          n = NuListGetNext((NULISTHDR *)(self + 0x10), n);
        }
      }
      NULISTLNK *node = NuListGetHead((NULISTHDR *)(self + 8));
      if (node != 0) {
        NuListRemove((NULISTHDR *)(self + 8), node);
        NuListAppend((NULISTHDR *)(self + 0x10), node);
        NuStrNCpy((char *)node + 8, name, 0x20);
        *(unsigned int *)((char *)node + 0x28) = FUN_006af1a0(name);
      }
      return node;
    }
  }
  return result;
}

struct BugPitCallee : AIBugPitGrid48 {
  void FUN_006b8ed0(int a, float b, float c);
};

struct Unk_006b8eb0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_006b8eb0_s();
};

// FUNCTION: LEGOBATMAN 0x006b8eb0
Unk_006b8eb0_s::Unk_006b8eb0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_006b8ec0_s {
  Unk_006b8ec0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x006b8ec0
Unk_006b8ec0_s *Unk_006b8ec0_s::Get() { return this; }

static __forceinline float BugPitDistSqr(float x, float y, float z) {
  return x * x + y * y + z * z;
}

// Marks the cells of the splatter grid around a point.
// FUNCTION: LEGOBATMAN 0x006b8ed0
void BugPitCallee::FUN_006b8ed0(int a, float b, float c) {
  float r2 = b * b;
  AIVec ctr = *(AIVec *)a;
  AIVec lo;
  lo.x = ctr.x - b;
  lo.z = ctr.z - b;
  AIVec hi;
  hi.x = ctr.x + b;
  hi.z = ctr.z + b;
  int x0, z0, x1, z1, ix, iz;
  WorldToCell(&lo, &x0, &z0);
  WorldToCell(&hi, &x1, &z1);
  for (ix = x0; ix <= x1; ix++) {
    for (iz = z0; iz <= z1; iz++) {
      int idx = IndexOf(ix, iz);
      AIBugPitCell48 *cell = (idx >= 0 && idx < cellCount) ? cells + idx : 0;
      if (cell) {
        AIVec p;
        p.x = ((float *)cell)[0];
        p.z = ((float *)cell)[2];
        AIVec dd;
        dd.x = ctr.x - p.x;
        dd.z = ctr.z - p.z;
        if (BugPitDistSqr(dd.x, 0.0f, dd.z) < r2) {
          ((float *)cell)[4] = c + 0.1f;
        }
      }
    }
  }
}

struct Unk006b9080 {
  unsigned char pad0[0xb4];
  BugPitCallee *grid;
  void FUN_006b9080(int a, float b, float c);
};

// FUNCTION: LEGOBATMAN 0x006b9080
void Unk006b9080::FUN_006b9080(int a, float b, float c) {
  grid->FUN_006b8ed0(a, b, c);
}

f32 *NuCameraGetAxes(void);

// GLOBAL: LEGOBATMAN 0x0099e370
extern f32 g_bugPitFarDist;

// FUNCTION: LEGOBATMAN 0x006b90b0
void __stdcall Unk_006b90b0(i32 a) {}

// FUNCTION: LEGOBATMAN 0x006b90c0
void __stdcall Unk_006b90c0(i32 a) {}

// Marks every cell as hidden, then clears the flag of the cells each grid row's
// ray (clipped against the frustum) crosses; with farFlag set, cells further
// than g_bugPitFarDist from the camera are re-marked with 0x20.
// FUNCTION: LEGOBATMAN 0x006b90d0
void BugPitView::MarkVisible(BugPitFrustum *frustum) {
  BugPitViewCell *prev = 0;
  BugPitFrP lo;
  BugPitFrP hi;
  f32 *axes = NuCameraGetAxes();
  lo.y = cam->y - 1.0f;
  hi.y = cam->y + 1.0f;
  BuildFrustum((BugPitCamData *)axes, &lo, &hi, frustum, 10.0f);
  BugPitViewCell *c = (BugPitViewCell *)cells;
  i32 v = cam->f_ec != 0.0f ? -1 : -2;
  for (i32 i = 0; i < width * height; i++) {
    c[i].flag = v;
  }
  f32 span = width * cellSize;
  BugPitViewCell *cur = (BugPitViewCell *)cells;
  i32 row = 0;
  BugPitVec4 pt;
  f32 tmin;
  f32 tmax;
  pt.v.y = cam->y;
  for (; row < height + 1; row++, prev = cur, cur += width) {
    BugPitVec4 dir;
    pt.v.x = originX;
    pt.v.z = originZ + row * cellSize;
    tmin = 0.0f;
    tmax = span;
    dir.v.x = 1.0f;
    dir.v.y = 0.0f;
    dir.v.z = 0.0f;
    dir.w = 1.0f;
    if (((Unk6b10f0 *)frustum)->Clip(&pt, (nuvec_s *)&dir, &tmin, &tmax)) {
      f32 t0 = tmin / cellSize;
      i32 i0 = (i32)t0;
      f32 t1 = tmax / cellSize;
      i32 i1 = (i32)t1 + 1;
      if (i1 > width) {
        i1 = width;
      }
      if (prev && i0 < i1) {
        for (i32 i = i0; i < i1; i++) {
          prev[i].flag = 0;
        }
      }
      if (row < height && i0 < i1) {
        for (i32 i = i0; i < i1; i++) {
          cur[i].flag = 0;
        }
      }
    }
  }
  if (farFlag) {
    BugPitFrP mtx[4]; // camera matrix; only the position row is copied
    mtx[3].x = axes[12];
    mtx[3].y = axes[13];
    mtx[3].z = axes[14];
    BugPitFrP &eye = mtx[3];
    BugPitViewCell *q = (BugPitViewCell *)cells;
    for (i32 i = 0; i < width * height; i++, q++) {
      if (q->flag == 0) {
        AIVec to;
        to.x = eye.x - q->x;
        to.y = eye.y - q->y;
        to.z = eye.z - q->z;
        f32 d = NuFsqrt(to.x * to.x + to.y * to.y + to.z * to.z);
        if (d > g_bugPitFarDist) {
          q->flag = 0x20;
        }
      }
    }
  }
}

struct Unk006b93a0Grid : AIBugPitGrid48 {
  int IndexOfPos(const AIVec *pos);
};

// FUNCTION: LEGOBATMAN 0x006b93a0
int Unk006b93a0Grid::IndexOfPos(const AIVec *pos) {
  AIVec d;
  d.x = pos->x - originX;
  d.z = pos->z - originZ;
  float s = invCellSize;
  d.x *= s;
  d.z *= s;
  return IndexOf((int)d.x, (int)d.z);
}

struct Unk006b9400Grid : AIBugPitGrid48 {
  int IndexAt(f32 x, f32 z);
};

// FUNCTION: LEGOBATMAN 0x006b9400
int Unk006b9400Grid::IndexAt(f32 x, f32 z) {
  return IndexOf((int)((x - originX) * invCellSize),
                 (int)((z - originZ) * invCellSize));
}

// FUNCTION: LEGOBATMAN 0x006b9430
AIVec AIBugPitGrid48::CellCenterOf(const AIBugPitCell48 *cell) {
  int index = cell - cells;
  if (index >= 0 && index < cellCount) {
    int ix;
    int iz;
    CellOf(index, &ix, &iz);
    return CellCenter(ix, iz);
  }
  return AIVec(0.0f, 0.0f, 0.0f, 1.0f);
}

struct Unk006b94c0Grid : AIBugPitGrid32 {
  int IndexOfPos(const AIVec *pos);
};

// FUNCTION: LEGOBATMAN 0x006b94c0
int Unk006b94c0Grid::IndexOfPos(const AIVec *pos) {
  AIVec d;
  d.x = pos->x - originX;
  d.z = pos->z - originZ;
  float s = invCellSize;
  d.x *= s;
  d.z *= s;
  return IndexOf((int)d.x, (int)d.z);
}

// FUNCTION: LEGOBATMAN 0x006b9520
AIVec AIBugPitGrid32::CellCenterOf(const AIBugPitCell32 *cell) {
  int index = cell - cells;
  if (index >= 0 && index < cellCount) {
    int ix;
    int iz;
    CellOf(index, &ix, &iz);
    return CellCenter(ix, iz);
  }
  return AIVec(0.0f, 0.0f, 0.0f, 1.0f);
}

int NuStrNICmp(const char *a, const char *b, int n);

static __forceinline f32 BugPitFloor(f32 x) {
  i32 n = (i32)x;
  f32 t = (f32)n;
  if (t > x) {
    t -= 1.0;
  }
  return t;
}

static __forceinline void BugPitCells(nuvec_s *lo, nuvec_s *hi, f32 s, i32 &nz,
                                      i32 &nx) {
  AIVec v;
  AIVec w;
  NuVecScale((nuvec_s *)&v, lo, s);
  v.x = BugPitFloor(v.x);
  v.z = BugPitFloor(v.z);
  NuVecScale((nuvec_s *)&w, hi, s);
  nx = (i32)(w.x + 1.0f - v.x);
  nz = (i32)(w.z + 1.0f - v.z);
}

// FUNCTION: LEGOBATMAN 0x006b16a0
i32 __stdcall BugPitGetMemNeeded(nuvec_s *lo, nuvec_s *hi, i32 argc,
                                 char **argv, i32 a5, i32 a6, i32 a7) {
  i32 density = 25;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrNICmp("Bug=", argv[i], -1) == 0) {
    } else if (NuStrNICmp("Density=", argv[i], -1) == 0) {
      density = NuAToI(argv[i] + 8);
    } else if (NuStrNICmp("Scale=", argv[i], -1) == 0) {
      NuAToF(argv[i] + 6);
    } else if (NuStrNICmp("SpreadScale=", argv[i], -1) == 0) {
      NuAToF(argv[i] + 12);
    } else if (NuStrNICmp("TerrainOffset=", argv[i], -1) == 0) {
      NuAToF(argv[i] + 14);
    } else if (NuStrNICmp("TerrainFlat", argv[i], -1) == 0) {
    } else if (NuStrNICmp("ActiveDist=", argv[i], -1) == 0) {
      NuAToF(argv[i] + 11);
    } else if (NuStrNICmp("ActiveZMin=", argv[i], -1) == 0) {
      NuAToF(argv[i] + 11);
    } else if (NuStrNICmp("ActiveZMax=", argv[i], -1) == 0) {
      NuAToF(argv[i] + 11);
    }
  }
  i32 nx, nz;
  BugPitCells(lo, hi, 1.0f, nz, nx);
  i32 total = (nx * nz + 15) << 5;
  if (a6 > 0) {
    total += ((u32)(nx * nz * density << 5) / (u32)a6) * a7;
  }
  BugPitCells(lo, hi, 2.0f, nz, nx);
  return ((a5 + nx * nz * 3) << 4) + total;
}

// FUNCTION: LEGOBATMAN 0x006b1e40
void AIBugPitGrid32::AdvanceCells() {
  AIBugPitCell32 *cell = cells;
  for (int iz = 0; iz < height; iz++) {
    for (int ix = 0; ix < width; ix++) {
      cell->cur = cell->next;
      cell->next = 0;
      cell++;
    }
  }
}

struct BugPitPoolAlloc {
  void *Alloc(i32 size, i32 clear, const char *file, i32 line);
};

struct BugPitElem48 {
  u8 data[0x30];
};

struct BugPitElem48Buffer {
  BugPitElem48 *data;
  i32 size;

  void Alloc(BugPitElem48 *&out, i32 count);
};

// FUNCTION: LEGOBATMAN 0x006b95a0
void BugPitElem48Buffer::Alloc(BugPitElem48 *&out, i32 count) {
  i32 bytes = count * sizeof(BugPitElem48);
  data = (BugPitElem48 *)((BugPitPoolAlloc *)g_memPool)
             ->Alloc(bytes, 1,
                     "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\ai\\"
                     "aisys\\AIBugPit.h",
                     0x23);
  size = bytes;
  out = data;
}

// FUNCTION: LEGOBATMAN 0x006b95e0
void AIBugPitBufferA::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

struct BugDensityZone {
  u8 data[0x20];
};

// BattleAllocObj<bugThing::BUGDENSITYZONE> in the Mac build.
struct BugDensityZoneBuffer {
  BugDensityZone *data;
  i32 size;

  void Alloc(BugDensityZone *&out, i32 count);
};

// FUNCTION: LEGOBATMAN 0x006b9610
void BugDensityZoneBuffer::Alloc(BugDensityZone *&out, i32 count) {
  i32 bytes = count * sizeof(BugDensityZone);
  data = (BugDensityZone *)((BugPitPoolAlloc *)g_memPool)
             ->Alloc(bytes, 1,
                     "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\ai\\"
                     "aisys\\AIBugPit.h",
                     0x23);
  size = bytes;
  out = data;
}

// FUNCTION: LEGOBATMAN 0x006b9640
void AIBugPitBufferB::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

void FollowAPIObject(Unk_AIPacketObj *api, void *target, u8 flags, f32 param);
// annotated in batman/aiactions_unk.cpp (0x00ad6918)
extern i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

struct FaiRoute {
  u8 pad[0x84];
  u8 **route_matrix;
};
struct FaiCnx {
  u8 pad[0x10];
  u8 node_indices[2];
};
struct FaiAI;
struct FaiPathInfo {
  FaiRoute *path;
  FaiCnx *connection;
  u8 pad8[6];
  u8 flags;
};
struct FaiAI {
  u8 pad0[0x120];
  f32 mover_height;
  u8 pad124[0x14c - 0x124];
  nuvec_s terrain_origin;
  u8 pad158[0];
};
struct FaiObj {
  u8 pad0[4];
  u8 *ai;
};
extern i32 g_aiFollowUnk99e278;
extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination,
                                  f32 stopping_distance, AIPATHINFO *path_info,
                                  i32 mode, f32 movement_parameter);

i32 Action_Else(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time);
i32 Action_EndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time);
i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time);
i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time);
i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char **args, int argc, int flags, f32 time);

struct BugPitScriptOwner {
  u8 pad0[8];
  char *list_owner;
  NULISTLNK *cur;
  u32 f10;
  u8 pad14[0x38 - 0x14];
  u8 f38;
  u8 pad39[0x50 - 0x39];
  u32 flags50;
  u8 pad54[0xb5 - 0x54];
  u8 flagsb5;
  u16 fb6;
};
struct BugPitScriptEntry {
  u8 pad0[4];
  void *fn;
};
struct BugPitScriptLink {
  u8 pad0[0x10];
  BugPitScriptEntry *entry;
};

static __forceinline NULISTLNK *BugPitSkipToElse(BugPitScriptOwner *self,
                                                 NULISTLNK *node) {
  if ((self->flagsb5 & 3) != 0) {
    do {
      void *fn = ((BugPitScriptLink *)node)->entry->fn;
      if (fn == (void *)Action_Else || fn == (void *)Action_ElseIf ||
          fn == (void *)Action_OrIf || fn == (void *)Action_AndIf ||
          fn == (void *)Action_EndIf) {
        return node;
      }
      node = NuListGetNext((NULISTHDR *)(self->list_owner + 0x10), node);
    } while (node != 0);
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x006b9670
static i32 FUN_006b9670(BugPitScriptOwner *self) {
  NULISTLNK *node;
  if (self != 0) {
    if (self->cur != 0) {
      node = NuListGetNext((NULISTHDR *)(self->list_owner + 0x10), self->cur);
    } else {
      node = NuListGetHead((NULISTHDR *)(self->list_owner + 0x10));
    }
    if (node != 0) {
      node = BugPitSkipToElse(self, node);
      if (node != 0) {
        self->flags50 |= 1;
        self->cur = node;
        return 1;
      }
    }
    self->cur = 0;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006b9720
void FUN_006b9720(BugPitScriptOwner *self, char *owner) {
  if (self != 0 && owner != 0) {
    if ((self->flags50 & 4) == 0) {
      self->fb6 = 0;
    }
    self->flagsb5 &= 0xfc;
    self->flags50 &= ~4u;
    self->list_owner = owner;
    self->cur = 0;
    self->f10 = 0;
    self->f38 = 1;
    FUN_006b9670(self);
  }
}

AISTATE *AIStateFind(char *name, AISCRIPT *script);

// FUNCTION: LEGOBATMAN 0x006b9770
i32 AIScriptSetStateByName(AISCRIPTPROCESS_s *processor, char *name) {
  AISTATE *state;

  if (name != NULL && processor != NULL && processor->script != NULL) {
    state = AIStateFind(name, processor->script);
    if (state != NULL) {
      FUN_006b9720((BugPitScriptOwner *)processor, (char *)state);
      return 1;
    }
  }
  return 0;
}

AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default,
                       i32 check_level_scripts, i32 check_global_scripts);
void AIScriptRelinkGlobal(AISCRIPT **ref);

#define BP_PROC_B5(p) (((u8 *)(p))[0xb5])

// FUNCTION: LEGOBATMAN 0x006b97b0
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet,
                           AISCRIPTPROCESS_s *processor, AICREATURE *creature,
                           char *script_name, char *start_state_name,
                           i32 can_use_default, AISCRIPT *script,
                           AISTATE *start_state) {
  i32 i;

  if (processor == NULL) {
    return;
  }
  BP_PROC_B5(processor) &= 0xfc;
  processor->unknown_flag_4 = 0;
  processor->unknown_b2 = 0;
  if (script == NULL) {
    script = AIScriptFind(system, script_name, can_use_default, 1, 1);
  }
  if (script != NULL) {
    processor->script = script;
    processor->next_state = NULL;
    if (processor->base_script == NULL) {
      processor->base_script = script;
    }
    if (creature != NULL) {
      for (i = 0; i < 4; i++) {
        processor->params[i] = creature->script_params[i];
      }
      for (i = 0; i < 4; i++) {
        if ((creature->flags & ((i64)2 << i)) == 0) {
          processor->params[i] = script->params[i].default_val;
        }
      }
    } else {
      for (i = 0; i < 4; i++) {
        processor->params[i] = script->params[i].default_val;
      }
    }
    if (start_state == NULL && start_state_name != NULL) {
      start_state = AIStateFind(start_state_name, script);
    }
    if (start_state != NULL) {
      FUN_006b9720((BugPitScriptOwner *)processor, (char *)start_state);
    } else {
      AIScriptSetStateByName(processor, "Base");
    }
  }
  processor->interrupt_timer = 0.0f;
  processor->interrupt_priority = 0;
  processor->interrupt_id = 0;
  processor->interrupt_state = NULL;
  processor->return_to_state = NULL;
}

// FUNCTION: LEGOBATMAN 0x006b9940
static i32 FUN_006b9940(AISCRIPTPROCESS_s *processor, AISYS_s *system,
                        AIPACKET_s *packet) {
  AIREFSCRIPT *reference;
  AISTATE *state_ref_owner;
  AICONDITION *entry_condition;

  if (system != NULL && processor != NULL && processor->script != NULL &&
      processor->active_ref_count < 4) {
    for (reference =
             (AIREFSCRIPT *)NuListGetHead(&processor->script->ref_scripts);
         reference != NULL;
         reference = (AIREFSCRIPT *)NuListGetNext(
             &processor->script->ref_scripts, &reference->list_node)) {
      processor->param_stack[1].is_first_time_state = 1;
      processor->param_stack[1].force_complex_eval = 1;
      if ((NuListGetHead(&reference->conditions) == NULL ||
           FUN_006b3ba0(1, system, &reference->conditions, packet, processor) !=
               NULL) &&
          reference->script != NULL) {
        processor->param_stack[0].is_first_time_state = 1;
        processor->param_stack[0].force_complex_eval = 1;
        entry_condition =
            FUN_006b3ba0(0, system, &reference->script->base_state->conditions,
                         packet, processor);
        if (entry_condition != NULL &&
            entry_condition->next_state != reference->script->base_state) {
          processor->active_refs[processor->active_ref_count] = reference;
          processor->active_ref_count++;
          AIScriptProcessorInit(system, packet, processor, NULL, NULL, NULL, 0,
                                reference->script, entry_condition->next_state);
          return 1;
        }
      }
    }
    if (processor->state != NULL) {
      state_ref_owner = processor->state;
      for (reference =
               (AIREFSCRIPT *)NuListGetHead(&state_ref_owner->ref_scripts);
           reference != NULL;
           reference = (AIREFSCRIPT *)NuListGetNext(
               &state_ref_owner->ref_scripts, &reference->list_node)) {
        processor->param_stack[1].is_first_time_state = 1;
        processor->param_stack[1].force_complex_eval = 1;
        if ((NuListGetHead(&reference->conditions) == NULL ||
             FUN_006b3ba0(1, system, &reference->conditions, packet,
                          processor) != NULL) &&
            reference->script != NULL) {
          processor->param_stack[0].is_first_time_state = 1;
          processor->param_stack[0].force_complex_eval = 1;
          entry_condition = FUN_006b3ba0(
              0, system, &reference->script->base_state->conditions, packet,
              processor);
          if (entry_condition != NULL &&
              entry_condition->next_state != reference->script->base_state) {
            processor->active_refs[processor->active_ref_count] = reference;
            processor->active_ref_count++;
            AIScriptProcessorInit(system, packet, processor, NULL, NULL, NULL,
                                  0, reference->script,
                                  entry_condition->next_state);
            return 1;
          }
        }
      }
    }
  }
  return 0;
}

struct AIACTIONDEF {
  char pad0[4];
  i32 (*eval_fn)(AISYS_s *, AISCRIPTPROCESS_s *, AIPACKET_s *, char **, i32,
                 i32, f32); // 0x04
};
struct AIACTION {
  NULISTLNK link;          // 0x00
  char **params;           // 0x08
  i32 param_count;         // 0x0c
  AIACTIONDEF *definition; // 0x10
};

// GLOBAL: LEGOBATMAN 0x00ad6914
extern void (*ScriptProcessFirstTimeActionFn)(AISYS_s *, AIPACKET_s *,
                                              AISCRIPTPROCESS_s *);

static inline void BugPitVecClear(NUVEC *v) {
  v->z = 0.0f;
  v->y = 0.0f;
  v->x = 0.0f;
}
// FUNCTION: LEGOBATMAN 0x006b9ae0
void FUN_006b9ae0(AISYS *system_, APIOBJECT *object, AIPACKET *packet_,
                  AISCRIPTPROCESS_s *processor, f32 elapsed) {
  i32 index;
  AIREFSCRIPT *reference;
  AIREFSCRIPT **reference_p;
  AICREATURE *creature;
  AIACTION *action;
  i32 first_time;
  f32 old_interrupt_timer;
  AICONDITION *transition;

  if (processor == NULL || processor->script == NULL) {
    return;
  }
  if (*(u16 *)((u8 *)processor->script + 0xc) == 1) {
    AIScriptRelinkGlobal(&processor->script);
    FUN_006b9720((BugPitScriptOwner *)processor,
                 (char *)NuListGetHead(&processor->script->states));
  }
  processor->script_timer += elapsed;
  for (index = 0; index < processor->active_ref_count; index++) {
    reference = processor->active_refs[index];
    if (NuListGetHead(&reference->conditions) != NULL &&
        FUN_006b3ba0(1, (AISYS_s *)system_, &reference->conditions,
                     (AIPACKET_s *)packet_, processor) == NULL) {
      processor->active_ref_count = index;
      if (index != 0) {
        AIScriptProcessorInit((AISYS_s *)system_, (AIPACKET_s *)packet_,
                              processor, NULL, NULL, NULL, 0,
                              processor->active_refs[index - 1]->script,
                              reference->return_state);
      } else {
        creature = packet_->creature_index == 0xff
                       ? NULL
                       : &system_->creatures[packet_->creature_index];
        AIScriptProcessorInit((AISYS_s *)system_, (AIPACKET_s *)packet_,
                              processor, creature, NULL, NULL, 0,
                              processor->base_script, reference->return_state);
      }
      break;
    }
  }
  if (processor->active_ref_count != 0 && processor->next_state == NULL &&
      processor->script->base_state == processor->state) {
    index = processor->active_ref_count - 1;
    reference = processor->active_refs[index];
    processor->active_ref_count = index;
    if (index != 0) {
      AIScriptProcessorInit((AISYS_s *)system_, (AIPACKET_s *)packet_,
                            processor, NULL, NULL, NULL, 0,
                            processor->active_refs[index - 1]->script,
                            reference->return_state);
    } else {
      creature = packet_->creature_index == 0xff
                     ? NULL
                     : &system_->creatures[packet_->creature_index];
      AIScriptProcessorInit((AISYS_s *)system_, (AIPACKET_s *)packet_,
                            processor, creature, NULL, NULL, 0,
                            processor->base_script, reference->return_state);
    }
  }
  if (processor->next_state != NULL) {
    FUN_006b9720((BugPitScriptOwner *)processor, (char *)processor->next_state);
    processor->next_state = NULL;
  } else if (processor->state == NULL) {
    FUN_006b9720((BugPitScriptOwner *)processor,
                 (char *)NuListGetHead(&processor->script->states));
  }
  if (processor->state != NULL) {
    while (processor->action_node != NULL) {
      action = (AIACTION *)processor->action_node;
      if (action->definition != NULL && action->definition->eval_fn != NULL) {
        first_time = 0;
        if (processor->is_first_time_action) {
          processor->action_data_1 = 0;
          processor->action_data_2 = 0;
          processor->action_data_3 = NULL;
          processor->action_data_6 = 0;
          processor->action_data_4 = 0.0f;
          processor->action_data_5 = 0.0f;
          processor->action_data_7 = 0;
          processor->action_timer = 0.0f;
          BugPitVecClear(&processor->action_pos);
          memset(&processor->path_info, 0, sizeof(processor->path_info));
          if (packet_ != NULL) {
            *((u8 *)packet_ + 0x13f) = 0;
            packet_->goal_path_node = NULL;
            packet_->movement_instruction_parameter = 0.0f;
            packet_->movement_look_target = NULL;
            if (ScriptProcessFirstTimeActionFn != NULL) {
              ScriptProcessFirstTimeActionFn((AISYS_s *)system_,
                                             (AIPACKET_s *)packet_, processor);
            }
          }
          processor->is_first_time_action = 0;
          first_time = 1;
        }
        if (action->definition->eval_fn((AISYS_s *)system_, processor,
                                        (AIPACKET_s *)packet_, action->params,
                                        action->param_count, first_time,
                                        elapsed) == 0) {
          break;
        }
      } else {
        processor->is_first_time_action = 0;
      }
      if (processor->is_first_time_action) {
        continue;
      }
      if (FUN_006b9670((BugPitScriptOwner *)processor) == 0) {
        break;
      }
    }
  }
  if (FUN_006b9940(processor, (AISYS_s *)system_, (AIPACKET_s *)packet_) != 0) {
    return;
  }
  old_interrupt_timer = processor->interrupt_timer;
  if (processor->interrupt_timer > 0.0f) {
    processor->interrupt_timer -= elapsed;
  }
  if (old_interrupt_timer > 0.0f && processor->interrupt_timer <= 0.0f &&
      processor->interrupt_state != NULL) {
    FUN_006b9720((BugPitScriptOwner *)processor,
                 (char *)processor->interrupt_state);
    processor->interrupt_priority = 0;
    processor->interrupt_state = NULL;
    return;
  }
  if (processor->state != NULL) {
    transition =
        FUN_006b3ba0(0, (AISYS_s *)system_, &processor->state->conditions,
                     (AIPACKET_s *)packet_, processor);
    if (transition != NULL) {
      processor->unknown_flag_4 = transition->flags >> 1;
      FUN_006b9720((BugPitScriptOwner *)processor,
                   (char *)transition->next_state);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006b9eb0
void FollowAPIObject(Unk_AIPacketObj *api, void *target_, u8 flags,
                     f32 movement_parameter) {
  FaiObj *object = (FaiObj *)api;
  FaiObj *target = (FaiObj *)target_;
  i32 movement_mode;
  nuvec_s *destination;
  f32 stopping_distance;
#define AIP(o) ((FaiPathInfo *)((o)->ai + 0x158))
  if ((flags & 1) != 0) {
    if (AIP(object)->path != 0 && AIP(object)->path == AIP(target)->path) {
      if ((AIP(target)->flags & 1) == 0 &&
          AIP(object)->connection == AIP(target)->connection) {
        movement_mode = 7;
        destination = (nuvec_s *)(target->ai + 0x14c);
      } else if (AIP(object)->connection != 0 && AIP(target)->connection != 0 &&
                 (*(u32 *)(object->ai + 0x1f0) & 0x100000) == 0 &&
                 (g_aiFollowUnk99e278 > 1 ||
                  (AIP(object)->path->route_matrix
                           [AIP(object)->connection->node_indices[0]]
                           [AIP(target)->connection->node_indices[0]] != 0xff ||
                   AIP(object)->connection->node_indices[0] ==
                       AIP(target)->connection->node_indices[0]))) {
        movement_mode = 1;
        destination = (nuvec_s *)(target->ai + 0x174);
      } else {
        movement_mode = 7;
        destination = (nuvec_s *)(target->ai + 0x14c);
      }
    } else {
      movement_mode = 7;
      destination = (nuvec_s *)(target->ai + 0x14c);
    }
  } else {
    movement_mode = 1;
    destination = (nuvec_s *)(target->ai + 0x174);
  }
  stopping_distance = (flags & 2) != 0 ? 0.0f : *(f32 *)(target->ai + 0x120);
  AIMoveInstruction((AIPACKET_s *)object->ai, destination, stopping_distance,
                    (AIPATHINFO *)AIP(target), movement_mode,
                    movement_parameter);
}

// FUNCTION: LEGOBATMAN 0x006b9fd0
i32 Action_FollowOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 first_time, f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 index = 0; index < param_count; ++index) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[index], "ignore_radius") == 0)
        processor->action_data_1 |= 2;
      else if (NuStrICmp(params[index], "can_go_off_path") == 0)
        processor->action_data_1 |= 1;
      else
        packet->movement_param =
            AIParamToFloatEx(packet, processor, params[index]);
    }
  }
  Unk_AIPacketObj *target = packet->pe4;
  if (target != NULL && target->ai != NULL)
    FollowAPIObject(packet->pd0, target, processor->action_data_1,
                    packet->movement_param);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ba0b0
i32 Action_FollowPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                        AIPACKET_s *packet, char **params, i32 param_count,
                        i32 first_time, f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 index = 0; index < param_count; ++index) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[index], "ignore_radius") == 0)
        processor->action_data_1 |= 2;
      else if (NuStrICmp(params[index], "can_go_off_path") == 0)
        processor->action_data_1 |= 1;
      else
        packet->movement_param =
            AIParamToFloatEx(packet, processor, params[index]);
    }
  }
  // 0x1698: sys->player_1
  Unk_AIPacketObj *player = *(Unk_AIPacketObj **)((u8 *)sys + 0x1698);
  if (player != NULL && player->ai != NULL)
    FollowAPIObject(packet->pd0, player, processor->action_data_1,
                    packet->movement_param);
  return 0;
}

// Inlined into its callers in this file; Batman drops saga's formation case.
static __forceinline void
AIMoveInstructionInline(AIPACKET_s *packet, nuvec_s *destination,
                        f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                        f32 movement_parameter) {
  if (destination != NULL)
    *(nuvec_s *)((u8 *)packet + 0x1b8) = *destination;
  if (path_info != NULL)
    *(AIPATHINFO *)((u8 *)packet + 0x1d0) = *path_info;
  *(f32 *)((u8 *)packet + 0x1c4) = stopping_distance;
  packet->movement_event_flags =
      (packet->movement_event_flags & ~7) | (mode & 7);
  *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}

// FUNCTION: LEGOBATMAN 0x006bad30
i32 Action_RetreatFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                               AIPACKET_s *packet, char **params,
                               i32 param_count, i32 first_time, f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    packet->movement_param = 1.0f;
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn == NULL ||
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) == 0)
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (packet->pe4 != NULL && packet->pe4->ai != NULL) {
    AIMoveInstructionInline(packet, (nuvec_s *)((u8 *)packet->pe4->ai + 0x174),
                            *(f32 *)((u8 *)packet->pe4->ai + 0x120),
                            (AIPATHINFO *)((u8 *)packet->pe4->ai + 0x158), 2,
                            packet->movement_param);
  }
  return 0;
}

f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// 0x1698/0x169c: sys->player_1/player_2
#define PLAYER(sys, n) (((Unk_AIPacketObj **)((u8 *)(sys) + 0x1698))[n])
// A player's `ai` is read as its packet here.
#define PLAYER_AI(sys, n) ((AIPACKET_s *)PLAYER(sys, n)->ai)

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
extern nuvec_s *(*GetAICreatureOriginFn)(AISYS_s *sys, AIPACKET_s *packet);

// FUNCTION: LEGOBATMAN 0x006ba190
i32 Action_Circle(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                  AIPACKET_s *packet, char **params, i32 param_count,
                  i32 first_time, f32 elapsed) {
  nuvec_s difference;
  if (packet == NULL || sys == NULL || PLAYER(sys, 0) == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      char *value;
      if (NuStrICmp(params[i], "ANTICLOCKWISE") == 0)
        packet->circle_clockwise = 0;
      else if (NuStrICmp(params[i], "CLOCKWISE") == 0)
        packet->circle_clockwise = 1;
      else if (NuStrICmp(params[i], "REVERSE") == 0)
        packet->circle_clockwise = !packet->circle_clockwise;
      else if (NuStrICmp(params[i], "facing") == 0)
        processor->action_data_1 |= 1;
      else if (NuStrICmp(params[i], "currentdist") == 0)
        processor->action_data_1 |= 4;
      else if ((value = NuStrIStr(params[i], "locator=")) != NULL) {
        processor->action_data_3 = AIPathFindLocator(sys, value + 8);
        if (processor->action_data_3 != NULL)
          processor->action_data_1 |= 0x10;
      } else if (NuStrIStr(params[i], "current_position") != NULL) {
        processor->action_data_1 |= 8;
        processor->action_pos = *(nuvec_s *)((u8 *)packet + 0x14c);
      } else if (NuStrICmp(params[i], "origin") == 0) {
        if (packet->origin_index != 0xff)
          processor->action_data_1 |= 0x20;
      } else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
    if ((processor->action_data_1 & 0x38) == 0) {
      processor->action_data_1 |= 8;
      processor->action_pos = *(nuvec_s *)((u8 *)packet + 0x14c);
    }
  }
  nuvec_s *position = NULL;
  AIPATHINFO *path = NULL;
  if ((processor->action_data_1 & 8) != 0) {
    path = (AIPATHINFO *)((u8 *)packet + 0x158);
    position = &processor->action_pos;
  } else if ((processor->action_data_1 & 0x10) != 0) {
    u8 *locator = (u8 *)processor->action_data_3;
    path = (AIPATHINFO *)(locator + 0x20);
    position = (nuvec_s *)(locator + 0x10);
  } else if ((processor->action_data_1 & 0x20) != 0) {
    u8 *creature = *(u8 **)((u8 *)sys + 0x224) + packet->origin_index * 0xa8;
    path = (AIPATHINFO *)(creature + 0x30);
    position = GetAICreatureOriginFn != NULL
                   ? GetAICreatureOriginFn(sys, packet)
                   : NULL;
    if (position == NULL)
      position = (nuvec_s *)(creature + 0x20);
  }
  if (path != NULL && position != NULL) {
    if ((processor->action_data_1 & 4) != 0)
      packet->movement_param =
          NuVecXZDist((nuvec_s *)((u8 *)packet + 0x14c), position, &difference);
    AIMoveInstructionInline(packet, position, 0.0f, path, 3,
                            packet->movement_param);
    if ((processor->action_data_1 & 1) != 0)
      packet->look_target = position;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ba4b0
i32 Action_CirclePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                        AIPACKET_s *packet, char **params, i32 param_count,
                        i32 first_time, f32 elapsed) {
  nuvec_s difference;
  if (packet == NULL || sys == NULL || PLAYER(sys, 0) == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[i], "ANTICLOCKWISE") == 0)
        packet->circle_clockwise = 0;
      else if (NuStrICmp(params[i], "CLOCKWISE") == 0)
        packet->circle_clockwise = 1;
      else if (NuStrICmp(params[i], "REVERSE") == 0)
        packet->circle_clockwise = !packet->circle_clockwise;
      else if (NuStrICmp(params[i], "facing") == 0)
        processor->action_data_1 |= 1;
      else if (NuStrICmp(params[i], "can_go_off_path") == 0)
        processor->action_data_1 |= 2;
      else if (NuStrICmp(params[i], "currentdist") == 0)
        processor->action_data_1 |= 4;
      else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (PLAYER(sys, 0) != NULL) {
    if ((processor->action_data_1 & 4) != 0)
      packet->movement_param = NuVecXZDist(
          (nuvec_s *)((u8 *)packet + 0x14c),
          (nuvec_s *)((u8 *)PLAYER(sys, 0)->ai + 0x174), &difference);
    nuvec_s *position = (processor->action_data_1 & 2) != 0
                            ? (nuvec_s *)((u8 *)PLAYER(sys, 0)->ai + 0x14c)
                            : (nuvec_s *)((u8 *)PLAYER(sys, 0)->ai + 0x174);
    AIMoveInstructionInline(packet, position,
                            *(f32 *)((u8 *)PLAYER(sys, 0)->ai + 0x120),
                            (AIPATHINFO *)((u8 *)PLAYER(sys, 0)->ai + 0x158), 3,
                            packet->movement_param);
    if ((processor->action_data_1 & 1) != 0)
      packet->look_target = position;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ba710
i32 Action_CircleOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 first_time, f32 elapsed) {
  nuvec_s difference;
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[i], "ANTICLOCKWISE") == 0)
        packet->circle_clockwise = 0;
      else if (NuStrICmp(params[i], "CLOCKWISE") == 0)
        packet->circle_clockwise = 1;
      else if (NuStrICmp(params[i], "REVERSE") == 0)
        packet->circle_clockwise = !packet->circle_clockwise;
      else if (NuStrICmp(params[i], "RANDOM") == 0) {
        if (NuRandFloat() < 0.5f)
          packet->circle_clockwise = 0;
        else
          packet->circle_clockwise = 1;
      } else if (NuStrICmp(params[i], "facing") == 0)
        processor->action_data_1 |= 1;
      else if (NuStrICmp(params[i], "can_go_off_path") == 0)
        processor->action_data_1 |= 2;
      else if (NuStrICmp(params[i], "currentdist") == 0)
        processor->action_data_1 |= 4;
      else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (packet->pe4 != NULL && packet->pe4->ai != NULL) {
    if ((processor->action_data_1 & 4) != 0)
      packet->movement_param =
          NuVecXZDist((nuvec_s *)((u8 *)packet + 0x14c),
                      (nuvec_s *)((u8 *)packet->pe4->ai + 0x174), &difference);
    nuvec_s *position = (processor->action_data_1 & 2) != 0
                            ? (nuvec_s *)((u8 *)packet->pe4->ai + 0x14c)
                            : (nuvec_s *)((u8 *)packet->pe4->ai + 0x174);
    AIMoveInstructionInline(packet, position,
                            *(f32 *)((u8 *)packet->pe4->ai + 0x120),
                            (AIPATHINFO *)((u8 *)packet->pe4->ai + 0x158), 3,
                            packet->movement_param);
    if ((processor->action_data_1 & 1) != 0)
      packet->look_target = position;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ba970
i32 Action_MoveAwayFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                AIPACKET_s *packet, char **params,
                                i32 param_count, i32 first_time, f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[i], "face") == 0)
        processor->action_data_1 = 1;
      else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  Unk_AIPacketObj *target = packet->pe4;
  if (target != NULL && target->ai != NULL) {
    AIMoveInstructionInline(packet, (nuvec_s *)((u8 *)target->ai + 0x174),
                            *(f32 *)((u8 *)target->ai + 0x120),
                            (AIPATHINFO *)((u8 *)target->ai + 0x158), 2,
                            packet->movement_param);
    if (processor->action_data_1 != 0)
      packet->look_target = &target->pos5c;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006baab0
i32 Action_MoveAwayFromPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                              AIPACKET_s *packet, char **params,
                              i32 param_count, i32 first_time, f32 elapsed) {
  i32 i;

  if (packet == NULL) {
    return 1;
  }
  if (first_time != 0) {
    for (i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0) {
        continue;
      }
      if (NuStrICmp(params[i], "face") == 0) {
        processor->action_data_1 = 1;
      } else {
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
      }
    }
  }
  if (PLAYER(sys, 0) != NULL) {
    AIMoveInstructionInline(packet, &PLAYER_AI(sys, 0)->last_path_position,
                            PLAYER_AI(sys, 0)->mover_height,
                            (AIPATHINFO *)&PLAYER_AI(sys, 0)->path_set, 2,
                            packet->movement_param);
    if (processor->action_data_1 != 0) {
      packet->look_target = &PLAYER(sys, 0)->pos5c;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006babf0
i32 Action_MoveAwayFromPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                               AIPACKET_s *packet, char **params,
                               i32 param_count, i32 first_time, f32 elapsed) {
  i32 i;

  if (packet == NULL) {
    return 1;
  }
  if (first_time != 0) {
    for (i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0) {
        continue;
      }
      if (NuStrICmp(params[i], "face") == 0) {
        processor->action_data_1 = 1;
      } else {
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
      }
    }
  }
  if (PLAYER(sys, 1) != NULL) {
    AIMoveInstructionInline(packet, &PLAYER_AI(sys, 1)->last_path_position,
                            PLAYER_AI(sys, 1)->mover_height,
                            (AIPATHINFO *)&PLAYER_AI(sys, 1)->path_set, 2,
                            packet->movement_param);
    if (processor->action_data_1 != 0) {
      packet->look_target = &PLAYER(sys, 1)->pos5c;
    }
  }
  return 0;
}

// the out-of-line copy (0x006b7110)
extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination,
                                  f32 stopping_distance, AIPATHINFO *path_info,
                                  i32 mode, f32 movement_parameter);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
struct AIPATHNODE_s *AIPathFindNode(AISYS_s *system, struct AIPATH_s *path,
                                    char *name);

struct GTNPATHCNX_s {
  u8 pad0[0x10];
  u8 node_indices[2]; // 0x10
};

struct GTNPATHNODE_s {
  char *name;       // 0x00
  nuvec_s position; // 0x04
  u8 pad10[4];
  f32 radius_squared; // 0x14
  u8 pad18[0x28 - 0x18];
  u8 connection_count; // 0x28
  u8 pad29[0x34 - 0x29];
  GTNPATHCNX_s **connections; // 0x34
  u8 pad38[0x5c - 0x38];
};

struct GTNPATH_s {
  u8 pad0[0x7c];
  GTNPATHNODE_s *nodes; // 0x7c
};

// processor +0x84
struct GTNPATHINFO_s {
  GTNPATH_s *path;          // 0x00
  GTNPATHCNX_s *connection; // 0x04
  u8 direction;             // 0x08
  u8 pad9[0xe - 9];
  u16 flags; // 0x0e
  f32 dist;  // 0x10
  f32 width; // 0x14
};

#define GTN_PATHINFO(p) ((GTNPATHINFO_s *)((u8 *)(p) + 0x84))

// FUNCTION: LEGOBATMAN 0x006baf30
i32 Action_GoToNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                    AIPACKET_s *packet, char **params, i32 param_count,
                    i32 first_time, f32 elapsed) {
  nuvec_s difference;
  i32 index;
  GTNPATHNODE_s *node;
  i32 node_index;
  GTNPATHNODE_s *node_2;
  f32 distance_squared;

  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL) {
    return 1;
  }

  if (first_time != 0) {
    if (param_count != 0) {
      for (index = 1; index < param_count; ++index) {
        if (AIActionParseSpeedFn == NULL ||
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) ==
                0) {
          packet->movement_param =
              AIParamToFloatEx(packet, processor, params[index]);
        }
      }
      processor->action_data_3 =
          AIPathFindNode(sys, (struct AIPATH_s *)packet->path_set, params[0]);
      node = (GTNPATHNODE_s *)processor->action_data_3;
      if (node != NULL && node->connection_count != 0) {
        GTNPATH_s *path = (GTNPATH_s *)packet->path_set;
        node_index = node - path->nodes;
        GTN_PATHINFO(processor)->path = path;
        GTN_PATHINFO(processor)->connection = node->connections[0];
        if (GTN_PATHINFO(processor)->connection->node_indices[0] ==
            node_index) {
          GTN_PATHINFO(processor)->dist = 0.0f;
        } else {
          GTN_PATHINFO(processor)->dist = 1.0f;
        }
        GTN_PATHINFO(processor)->direction = 0;
        GTN_PATHINFO(processor)->flags |= 1;
        GTN_PATHINFO(processor)->width = 0.0f;
        AIMoveInstruction(packet, &node->position, 0.0f,
                          (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                          packet->movement_param);
      } else {
        return 1;
      }
    }
    return 0;
  }

  node_2 = (GTNPATHNODE_s *)processor->action_data_3;
  if (node_2 == NULL) {
    return 1;
  }
  distance_squared = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                    &node_2->position, &difference);
  AIMoveInstruction(packet, &node_2->position, 0.0f,
                    (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                    packet->movement_param);
  if (!(distance_squared < node_2->radius_squared)) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006bae30
i32 Action_RetreatFromNearestOpponent(AISYS_s *sys,
                                      AISCRIPTPROCESS_s *processor,
                                      AIPACKET_s *packet, char **params,
                                      i32 param_count, i32 first_time,
                                      f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    packet->movement_param = 1.0f;
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn == NULL ||
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) == 0)
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (packet->pd4 != NULL) {
    u8 *target = (u8 *)packet->pd4->ai;
    AIMoveInstructionInline(
        packet, (nuvec_s *)(target + 0x174), *(f32 *)(target + 0x120),
        (AIPATHINFO *)(target + 0x158), 2, packet->movement_param);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006bb100
i32 Action_GoToNodeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 first_time, f32 elapsed) {
  nuvec_s difference;
  i32 selected;
  GTNPATHNODE_s *node;
  i32 node_index;
  GTNPATHNODE_s *node_2;
  f32 distance_squared;

  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL) {
    return 1;
  }
  if (first_time != 0) {
    if (param_count != 0) {
      selected = (i32)(NuRandFloat() * param_count);
      if (selected >= param_count) {
        selected = param_count - 1;
      }
      processor->action_data_3 = AIPathFindNode(
          sys, (struct AIPATH_s *)packet->path_set, params[selected]);
      node = (GTNPATHNODE_s *)processor->action_data_3;
      if (node != NULL && node->connection_count != 0) {
        GTNPATH_s *path = (GTNPATH_s *)packet->path_set;
        node_index = node - path->nodes;
        GTN_PATHINFO(processor)->path = path;
        GTN_PATHINFO(processor)->connection = node->connections[0];
        if (GTN_PATHINFO(processor)->connection->node_indices[0] ==
            node_index) {
          GTN_PATHINFO(processor)->dist = 0.0f;
        } else {
          GTN_PATHINFO(processor)->dist = 1.0f;
        }
        GTN_PATHINFO(processor)->direction = 0;
        GTN_PATHINFO(processor)->flags |= 1;
        GTN_PATHINFO(processor)->width = 0.0f;
        AIMoveInstruction(packet, &node->position, 0.0f,
                          (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                          packet->movement_param);
      } else {
        return 1;
      }
    }
    return 0;
  }
  node_2 = (GTNPATHNODE_s *)processor->action_data_3;
  if (node_2 == NULL) {
    return 1;
  }
  distance_squared = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                    &node_2->position, &difference);
  AIMoveInstruction(packet, &node_2->position, 0.0f,
                    (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                    packet->movement_param);
  if (!(distance_squared < node_2->radius_squared)) {
    return 0;
  }
  return 1;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// Batman's path cursor is a dword longer, so the timer sits at +0xa0.
#define GTO_TIMER(p) (*(f32 *)((u8 *)(p) + 0xa0))

// AISYS_s +0x224 entries
struct GTOCREATURE_s {
  u8 pad0[0x20];
  nuvec_s pos;          // 0x20
  i32 y_rot;            // 0x2c
  AIPATHINFO path_info; // 0x30
  u8 pad4c[0xa8 - 0x4c];
};

// FUNCTION: LEGOBATMAN 0x006bb2a0
i32 Action_GoToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 elapsed) {
  nuvec_s difference;
  GTOCREATURE_s *creature;
  nuvec_s *origin;
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  i32 index;
  char *value;
  f32 distance_squared;
  f32 range;

  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL || (packet->pd0->flags1f8 & 0x400) == 0 ||
      packet->origin_index == 0xff) {
    return 1;
  }
  creature = &(*(GTOCREATURE_s **)((u8 *)sys + 0x224))[packet->origin_index];
  origin =
      GetAICreatureOriginFn != NULL ? GetAICreatureOriginFn(sys, packet) : NULL;
  if (origin == NULL)
    origin = &creature->pos;

  if (first_time != 0) {
    packet->movement_param = 0.2f;
    if (param_count != 0) {
      for (index = 0; index < param_count; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) !=
                0) {
          continue;
        }
        value = NuStrIStr(params[index], "waittime");
        if (value != NULL) {
          value += NuStrLen("waittime") + 1;
          GTO_TIMER(processor) = AIParamToFloatEx(packet, processor, value);
        } else if ((value = NuStrIStr(params[index], "mintime")) != NULL) {
          value += NuStrLen("mintime") + 1;
          min_time = AIParamToFloatEx(packet, processor, value);
        } else if ((value = NuStrIStr(params[index], "maxtime")) != NULL) {
          value += NuStrLen("maxtime") + 1;
          max_time = AIParamToFloatEx(packet, processor, value);
        } else if (NuStrICmp(params[index], "xz_rangecheck") == 0) {
          processor->action_data_2 = 1;
        } else if ((value = NuStrIStr(params[index], "goalrange")) != NULL) {
          value += NuStrLen("goalrange") + 1;
          packet->movement_param = AIParamToFloatEx(packet, processor, value);
        } else {
          packet->movement_param =
              AIParamToFloatEx(packet, processor, params[index]);
        }
      }
    }
    if (GTO_TIMER(processor) == 0.0f) {
      if (max_time > min_time) {
        GTO_TIMER(processor) = NuRandFloat() * (max_time - min_time) + min_time;
      } else {
        GTO_TIMER(processor) = 0.01f;
      }
    }
    AIMoveInstruction(packet, origin, 0.0f, &creature->path_info, 1,
                      packet->movement_param);
    processor->action_pos.x = 0.0f;
    processor->action_pos.y = 0.0f;
    processor->action_pos.z = 1.0f;
    NuVecRotateY(&processor->action_pos, &processor->action_pos,
                 creature->y_rot);
    NuVecAdd(&processor->action_pos, &processor->action_pos, origin);
    return 0;
  }

  AIMoveInstruction(packet, origin, 0.0f, &creature->path_info, 1,
                    packet->movement_param);
  distance_squared = processor->action_data_2 != 0
                         ? NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                          origin, &difference)
                         : NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                        origin, &difference);
  range = packet->movement_param + ai_moveradius;
  range = elapsed * *(f32 *)((u8 *)packet->pd0 + 0x22c) + range;
  if (distance_squared < range * range) {
    packet->look_target = &processor->action_pos;
    if (GTO_TIMER(processor) > 0.0f) {
      GTO_TIMER(processor) -= elapsed;
      if (GTO_TIMER(processor) < 0.0f) {
        GTO_TIMER(processor) = 0.0f;
      }
    } else {
      return 1;
    }
  }
  return 0;
}

// AIGROUP_s rows, 0x38 bytes each
struct AIROW_s {
  AIPATHINFO path_info; // 0x00
  nuvec_s pos;          // 0x1c
  i32 y_rot;            // 0x28
  u8 pad2c[0x31 - 0x2c];
  u8 is_alive; // 0x31
  u8 pad32[2];
  u8 : 1;
  u8 is_turning : 1; // 0x34 bit 1
  u8 pad35[3];
};

struct AIGROUP_s {
  Unk_AIPacketObj *leader; // 0x00
  u8 pad4[2];
  u8 row_count; // 0x06
  u8 pad7;
  u8 count_across; // 0x08
  u8 pad9[0x50 - 9];
  u32 : 2;
  u32 is_reversed : 1;     // 0x50 bit 2
  u32 is_in_formation : 1; // 0x50 bit 3
  u32 is_row_turning : 1;  // 0x50 bit 4
  AIROW_s rows[4];         // 0x54
  u8 pad134[4];
  f32 x_spacing; // 0x138
};

typedef i32 (*AIROWMOVEFN)(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous,
                           Unk_AIPacketObj *leader);
i32 RowMoveWander(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous,
                  Unk_AIPacketObj *leader);
i32 RowMoveTowards(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous,
                   Unk_AIPacketObj *leader);
void AIFormationFollow(AIPACKET_s *packet);

// Takes the group in esi: a static whose callers all live in this TU.
// FUNCTION: LEGOBATMAN 0x006ac0d0
static void FormationMove(AIGROUP_s *group, AIROWMOVEFN move) {
  AIROW_s *previous = NULL;
  i32 turning = 0;
  if (move != NULL && group->is_in_formation) {
    if (group->is_reversed) {
      for (i32 i = group->row_count - 1; i >= 0; --i) {
        AIROW_s *row = &group->rows[i];
        if (row->is_alive) {
          if (move(group, row, previous, group->leader) != 0)
            break;
          if (row->is_turning)
            turning = 1;
          previous = row;
        }
      }
    } else {
      for (i32 i = 0; i < group->row_count; ++i) {
        AIROW_s *row = &group->rows[i];
        if (row->is_alive) {
          if (move(group, row, previous, group->leader) != 0)
            break;
          if (row->is_turning)
            turning = 1;
          previous = row;
        }
      }
    }
  }
  group->is_row_turning = turning;
}

// The whole of AIMoveInstruction, formation case included; constant modes
// other than 1/4/5 fold the group test away.
static __forceinline void AIMoveInstructionFull(AIPACKET_s *packet,
                                                nuvec_s *destination,
                                                f32 stopping_distance,
                                                AIPATHINFO *path_info, i32 mode,
                                                f32 movement_parameter) {
  AIGROUP_s *group = packet->group;
  if (group != NULL && group->is_in_formation) {
    switch (mode) {
    case 1:
      if (group->leader == packet->pd0)
        FormationMove(group, RowMoveTowards);
      AIFormationFollow(packet);
      return;
    case 4:
      if (group->leader == packet->pd0)
        FormationMove(group, RowMoveWander);
      AIFormationFollow(packet);
      return;
    case 5:
      mode = 1;
      break;
    }
  }
  if (destination != NULL)
    *(nuvec_s *)((u8 *)packet + 0x1b8) = *destination;
  if (path_info != NULL)
    *(AIPATHINFO *)((u8 *)packet + 0x1d0) = *path_info;
  *(f32 *)((u8 *)packet + 0x1c4) = stopping_distance;
  packet->movement_mode = mode;
  *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}

void AISysGetPathPosEx(AISYS_s *system, NUVEC *position, AIPathInfoW *info,
                       AIPATH *path, i32 checks, i32 search_all_paths,
                       f32 *nearest_distance_squared);

// FUNCTION: LEGOBATMAN 0x006b70e0
void FUN_006b70e0(AISYS_s *system, NUVEC *position, AIPathInfoW *info,
                  AIPATH *path, i32 checks) {
  AISysGetPathPosEx(system, position, info, path, checks, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x006b7110
extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination,
                                  f32 stopping_distance, AIPATHINFO *path_info,
                                  i32 mode, f32 movement_parameter) {
  AIGROUP_s *group = packet->group;
  if (group != NULL && group->is_in_formation) {
    switch (mode) {
    case 1:
      if (group->leader == packet->pd0)
        FormationMove(group, RowMoveTowards);
      AIFormationFollow(packet);
      return;
    case 4:
      if (group->leader == packet->pd0)
        FormationMove(group, RowMoveWander);
      AIFormationFollow(packet);
      return;
    case 5:
      mode = 1;
      break;
    }
  }
  if (destination != NULL)
    *(nuvec_s *)((u8 *)packet + 0x1b8) = *destination;
  if (path_info != NULL)
    *(AIPATHINFO *)((u8 *)packet + 0x1d0) = *path_info;
  *(f32 *)((u8 *)packet + 0x1c4) = stopping_distance;
  packet->movement_mode = mode;
  *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}
// FUNCTION: LEGOBATMAN 0x006b71e0
void AIFormationFollow(AIPACKET_s *packet) {
  AIGROUP_s *group = packet->group;
  if (packet->group_row < group->row_count) {
    AIROW_s *row = &group->rows[packet->group_row];
    u8 column = packet->group_column;
    i32 side = (column + 1) / 2;
    nuvec_s offset;
    if ((*((u8 *)packet + 0x1f3) & 1) != 0) {
      if ((group->count_across & 1) != 0)
        offset.x = 0.0f;
      else
        offset.x = -(0.5f * group->x_spacing);
    } else {
      offset.x = group->x_spacing * side;
      if ((column & 1) != 0)
        offset.x = -offset.x;
    }
    if (group->is_reversed)
      offset.x = -offset.x;
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, row->y_rot);
    nuvec_s destination;
    NuVecAdd(&destination, &offset, &row->pos);
    packet->movement_event_flags |= 8;
    AIMoveInstructionFull(packet, &destination, 0.0f, &row->path_info, 5, 0.0f);
    ((nuvec_s *)((u8 *)packet + 0x78))->x = 0.0f;
    ((nuvec_s *)((u8 *)packet + 0x78))->y = 0.0f;
    ((nuvec_s *)((u8 *)packet + 0x78))->z = 100.0f;
    nuvec_s *look = (nuvec_s *)((u8 *)packet + 0x78);
    NuVecRotateY(look, look, row->y_rot);
    NuVecAdd(look, look, &row->pos);
    packet->look_target = look;
  }
}

// FUNCTION: LEGOBATMAN 0x006b7360
void FUN_006b7360(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                  i32 checks) {
#define AI_MOVE_CALLBACK ((i32 (*)(AIPACKET *, APIOBJECT *, i32))g_unk00ad6954)
  AIPATH *path = packet->path_info.path;
  AIPATHCNX *connection = packet->path_info.connection;
  AIPATHCNX *target;
  nuvec_s delta;
  i32 i;
  i32 direction;
  if (FUN_006ac700((Unk6ac700 *)packet) < 0) {
    packet->movement_destination = packet->owner->position;
    packet->movement_stopping_distance = 0.0f;
    return;
  }
  target = packet->fallback_path_info.connection;
  if (g_unk00ad6954 != 0) {
    if (connection != target) {
      packet->flags |= 0x20000000;
    }
    if (AI_MOVE_CALLBACK(packet, object, checks) != 0) {
      packet->flags |= 0x40080000;
      return;
    }
  }
  if (WithinConnection(system, &packet->terrain_origin, packet->path_info.path,
                       packet->fallback_path_info.connection, checks,
                       packet->path_info.connection, packet->current_route,
                       object->object_id, NULL, object->collision_radius,
                       0) != 0) {
    if (packet->fallback_path_info.connection->node_indices[0] !=
            packet->path_info.connection->node_indices[0] &&
        packet->fallback_path_info.connection->node_indices[0] !=
            packet->path_info.connection->node_indices[1]) {
      direction = 1;
    } else {
      direction = 0;
    }
    AISysCharacterSetPathCnx(packet, &object->position,
                             packet->fallback_path_info.connection, direction);
  } else if (connection == target) {
    AISysGetCharacterPathPos(system, object, packet, 0xff, 1);
  }
  if (packet->reset_route != 0) {
    packet->route_count = 0;
  }
  if (packet->route_count > 0) {
    if (packet->path_info.connection->node_indices[0] !=
            packet->route_nodes[0] &&
        packet->path_info.connection->node_indices[1] !=
            packet->route_nodes[0]) {
      packet->route_count = 0;
      FUN_006b7360(system, packet, object, checks);
      return;
    }
    for (i = packet->route_count - 1; i > -1; i--) {
      if (packet->route_nodes[i] == target->node_indices[0] ||
          packet->route_nodes[i] == target->node_indices[1]) {
        break;
      }
    }
    if (i < 0) {
      packet->route_count = 0;
      FUN_006b7360(system, packet, object, checks);
      return;
    }
    i++;
    if (i != packet->route_count) {
      packet->route_count = i;
    }
    if (NuVecDist(
            &object->position,
            &path->nodes[packet->route_nodes[packet->route_count - 1]].position,
            NULL) <
        path->nodes[packet->route_nodes[packet->route_count - 1]].radius +
            0.5) {
      target->last_search_checksum = 0;
      f32 nearest = FLT_MAX;
      if (CharacterTestPathCnx(packet, system, object, target,
                               packet->path_info.direction, &nearest) != 0) {
        packet->path_info.connection = target;
        packet->route_count = 0;
        if (g_unk00ad6954 != 0) {
          if (connection != target) {
            packet->flags |= 0x20000000;
          }
          if (AI_MOVE_CALLBACK(packet, object, checks) != 0) {
            packet->flags |= 0x40080000;
            return;
          }
        }
        if (packet->path_info.connection != NULL) {
          if (g_ad4544 == 0) {
            FUN_006ad960(system, packet, object, checks);
          } else {
            FUN_006addf0((Unk6addf0Obj *)system, (Unk6addf0Obj *)packet,
                         (nuvec_s *)object, checks);
          }
          return;
        }
        packet->movement_destination = packet->owner->position;
        packet->movement_stopping_distance = packet->fallback_stopping_distance;
        return;
      }
    }
    if (path->nodes[packet->route_nodes[0]].radius + 0.5 >
        NuVecDist(&path->nodes[packet->route_nodes[0]].position,
                  &packet->terrain_origin, &delta)) {
      if (packet->route_links[0] >=
          path->nodes[packet->route_nodes[0]].connection_count) {
        FUN_006ad960(system, packet, object, checks);
        return;
      }
      f32 nearest = FLT_MAX;
      path->nodes[packet->route_nodes[0]]
          .connections[packet->route_links[0]]
          ->last_search_checksum = 0;
      if (CharacterTestPathCnx(packet, system, object,
                               path->nodes[packet->route_nodes[0]]
                                   .connections[packet->route_links[0]],
                               packet->path_info.direction, &nearest) != 0) {
        packet->path_info.connection = path->nodes[packet->route_nodes[0]]
                                           .connections[packet->route_links[0]];
        packet->route_count--;
        for (i = 0; i < packet->route_count; i++) {
          packet->route_nodes[i] = packet->route_nodes[i + 1];
          packet->route_links[i] = packet->route_links[i + 1];
        }
        FUN_006ad700(packet, object, -1, 1);
        packet->movement_stopping_distance = 0.0f;
        if (g_unk00ad6954 != 0) {
          if (connection != target) {
            packet->flags |= 0x20000000;
          }
          if (AI_MOVE_CALLBACK(packet, object, checks) != 0) {
            packet->flags |= 0x40080000;
            return;
          }
        }
        return;
      }
    }
    FUN_006ad700(packet, object, -1, 0);
    packet->movement_stopping_distance = 0.0f;
    return;
  }
  if (g_ad4544 == 0) {
    FUN_006ad960(system, packet, object, checks);
  } else {
    FUN_006addf0((Unk6addf0Obj *)system, (Unk6addf0Obj *)packet,
                 (nuvec_s *)object, checks);
  }
#undef AI_MOVE_CALLBACK
}

struct AIRoutePacketView;
void AISysFindRoute(AIRoutePacketView *packet);
// GLOBAL: LEGOBATMAN 0x0099e2b4
extern f32 AIMovementInstructionPositiveThreshold;
// GLOBAL: LEGOBATMAN 0x0099e2b8
extern f32 AIMovementInstructionNegativeThreshold;

// FUNCTION: LEGOBATMAN 0x006b7880
void AIMoveToDestination(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                         i32 checks) {
  if (Unk_99e278 > 1) {
    FUN_006b7360(system, packet, object, checks);
  } else {
    AIPATHCNX *previous;
    i32 direction;
    nuvec_s saved_destination;
    f32 saved_stopping_distance;
    f32 saved_parameter;
    AIPathInfoW saved_path_info;
    AIPATH *path;
    i32 diverted;
    AIPATHCNX *connection;
    AIPATHCNX *destination_connection;
    nuvec_s difference;
    f32 distance_squared;
    AIPATHCNX *target;
    AIPATHCNX *current;
    i32 goal_index;
    f32 endpoint_distances[2];
    f32 best_distance;
    u32 attempted_routes;
    f32 destination_a;
    f32 destination_b;
    AIPATHNODE *node;
    f32 candidate;
    AIPATHCNX *next;
    i32 flags;
    u32 next_flags;
    AIPATHNODE *shared;
    nuvec_s target_2;
    nuvec_s delta;
    i32 use_left;
    i32 angle;
    i32 angle_2;
    nuvec_s *position;

    direction = 0;
    attempted_routes = 0;
    saved_destination = packet->fallback_destination;
    saved_stopping_distance = packet->fallback_stopping_distance;
    saved_parameter = packet->movement_parameter;
    saved_path_info = packet->fallback_path_info;
    path = packet->path_info.path;
    diverted = FUN_006ac700((Unk6ac700 *)packet);
    if (diverted < 0) {
      position = &packet->owner->position;
      packet->movement_destination = *position;
      packet->movement_stopping_distance = 0.0f;
      return;
    }
    path = packet->path_info.path;
    connection = packet->path_info.connection;
    destination_connection = packet->fallback_path_info.connection;

    distance_squared = NuVecDistSqr(&packet->fallback_destination,
                                    &object->position, &difference);
    if ((object->supporting_platform_id == -1 ||
         (path->nodes[connection->node_indices[0]].has_special != 0 &&
          path->nodes[connection->node_indices[1]].has_special != 0)) &&
        packet->movement_parameter != 0.0f &&
        difference.y < AIMovementInstructionPositiveThreshold &&
        difference.y > AIMovementInstructionNegativeThreshold &&
        distance_squared <
            packet->movement_parameter * packet->movement_parameter) {
      if (diverted == 0) {
        position = &object->position;
        packet->movement_destination = *position;
        packet->movement_stopping_distance = 0.0f;
        return;
      }
      if ((packet->navigation_flags & 4) != 0) {
        packet->fallback_destination = saved_destination;
        packet->fallback_stopping_distance = saved_stopping_distance;
        packet->movement_parameter = saved_parameter;
        packet->fallback_path_info = saved_path_info;
        AIMoveChooseExitNodePath((BugRouteCtx6ac580 *)system,
                                 (BugRouteObj6ac580 *)packet);
        FUN_006ac700((Unk6ac700 *)packet);
        path = packet->path_info.path;
        connection = packet->path_info.connection;
        destination_connection = packet->fallback_path_info.connection;
      }
    }
    if (path == NULL || connection == NULL || destination_connection == NULL) {
      position = &packet->owner->position;
      packet->movement_destination = *position;
      packet->movement_stopping_distance = 0.0f;
      return;
    }
    if (packet->path_info.connection != packet->fallback_path_info.connection) {
      if (WithinConnection(
              system, &packet->terrain_origin, packet->path_info.path,
              packet->fallback_path_info.connection, checks,
              packet->path_info.connection, packet->current_route,
              object->object_id, NULL, object->collision_radius, 0) != 0) {
        target = packet->fallback_path_info.connection;
        current = packet->path_info.connection;
        direction = target->node_indices[0] != current->node_indices[0] &&
                    target->node_indices[0] != current->node_indices[1];
        AISysCharacterSetPathCnx(packet, &object->position, target, direction);
      }
      if (packet->path_info.connection !=
          packet->fallback_path_info.connection) {
        best_distance = FLT_MAX;
        direction = packet->path_info.direction;
        goal_index = destination_connection->node_indices[0];
        candidate = packet->path_info.distance;
        if (candidate > 1.0f) {
          candidate = 1.0f;
        } else if (candidate < 0.0f) {
          candidate = 0.0f;
        }
        endpoint_distances[0] = AIPathFabs(candidate * connection->distance);
        endpoint_distances[1] =
            AIPathFabs((1.0f - candidate) * connection->distance);
        destination_a = AIPathFabs(packet->fallback_path_info.distance *
                                   destination_connection->distance);
        destination_b =
            AIPathFabs((1.0f - packet->fallback_path_info.distance) *
                       destination_connection->distance);
        if (packet->current_route != 0xff) {
          packet->flags |= 0x100000;
        }
        for (;;) {
          if (packet->current_route != 0xff &&
              (((u64)1 << packet->current_route) &
               (destination_connection->route_mask)) == 0) {
            node = &path->nodes[destination_connection->node_indices[0]];
            if ((((u64)1 << packet->current_route) &
                 (node->route_membership_mask & ~node->route_boundary_mask)) !=
                0) {
              destination_a = FLT_MAX;
            }
            node = &path->nodes[destination_connection->node_indices[1]];
            if ((((u64)1 << packet->current_route) &
                 (node->route_membership_mask & ~node->route_boundary_mask)) !=
                0) {
              destination_b = FLT_MAX;
            }
          }
          if ((connection->traversal_flags[packet->path_info.direction] &
               0x40000000) == 0) {
            if (destination_a != FLT_MAX &&
                endpoint_distances[packet->path_info.direction == 0] !=
                    FLT_MAX) {
              candidate = AIPathNodeDistanceToPathNode(
                  packet->path_info.path,
                  connection->node_indices[packet->path_info.direction == 0],
                  destination_connection->node_indices[0],
                  packet->current_route, 0);
              if (candidate != FLT_MAX) {
                candidate +=
                    endpoint_distances[packet->path_info.direction == 0] +
                    destination_a;
              }
            } else {
              candidate = FLT_MAX;
            }
            if (candidate < best_distance) {
              best_distance = candidate;
              goal_index = destination_connection->node_indices[0];
              direction = packet->path_info.direction;
              packet->flags &= ~0x100000;
            }
            if (destination_b != FLT_MAX &&
                endpoint_distances[packet->path_info.direction == 0] !=
                    FLT_MAX) {
              candidate = AIPathNodeDistanceToPathNode(
                  packet->path_info.path,
                  connection->node_indices[packet->path_info.direction == 0],
                  destination_connection->node_indices[1],
                  packet->current_route, 0);
              if (candidate != FLT_MAX) {
                candidate +=
                    endpoint_distances[packet->path_info.direction == 0] +
                    destination_b;
              }
            } else {
              candidate = FLT_MAX;
            }
            if (candidate < best_distance) {
              best_distance = candidate;
              goal_index = destination_connection->node_indices[1];
              direction = packet->path_info.direction;
              packet->flags &= ~0x100000;
            }
          }
          if ((connection->traversal_flags[0 == packet->path_info.direction] &
               0x40000000) == 0) {
            if (destination_a != FLT_MAX &&
                endpoint_distances[packet->path_info.direction] != FLT_MAX) {
              candidate = AIPathNodeDistanceToPathNode(
                  packet->path_info.path,
                  connection->node_indices[packet->path_info.direction],
                  destination_connection->node_indices[0],
                  packet->current_route, 0);
              if (candidate != FLT_MAX) {
                candidate += destination_a +
                             endpoint_distances[packet->path_info.direction];
              }
            } else {
              candidate = FLT_MAX;
            }
            if (candidate < best_distance) {
              best_distance = candidate;
              goal_index = destination_connection->node_indices[0];
              direction = packet->path_info.direction == 0;
              packet->flags &= ~0x100000;
            }
            if (destination_b != FLT_MAX &&
                endpoint_distances[packet->path_info.direction] != FLT_MAX) {
              candidate = AIPathNodeDistanceToPathNode(
                  packet->path_info.path,
                  connection->node_indices[packet->path_info.direction],
                  destination_connection->node_indices[1],
                  packet->current_route, 0);
              if (candidate != FLT_MAX) {
                candidate = candidate +
                            (destination_b +
                             endpoint_distances[packet->path_info.direction]);
              }
            } else {
              candidate = FLT_MAX;
            }
            if (candidate < best_distance) {
              best_distance = candidate;
              goal_index = destination_connection->node_indices[1];
              direction = packet->path_info.direction == 0;
              packet->flags &= ~0x100000;
            }
          }
          if ((packet->flags & 0x100000) == 0) {
            break;
          }
          if (packet->current_route != 0xff) {
            attempted_routes |= 1u << packet->current_route;
          }
          AISysFindRoute((AIRoutePacketView *)packet);
          if ((attempted_routes & (1u << packet->current_route)) != 0) {
            return;
          }
          destination_a = AIPathFabs(packet->fallback_path_info.distance *
                                     destination_connection->distance);
          destination_b =
              AIPathFabs((1.0f - packet->fallback_path_info.distance) *
                         destination_connection->distance);
        }
        packet->goal_path_node = &path->nodes[goal_index];
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 direction);
        previous = NULL;
        next = GetNextConnection(packet, &direction);
        if (next != NULL) {
          do {
            if (next == previous ||
                WithinConnection(system, &packet->terrain_origin,
                                 packet->path_info.path, next, checks,
                                 packet->path_info.connection,
                                 packet->current_route, object->object_id, NULL,
                                 object->collision_radius, 0) == 0 ||
                connection == destination_connection) {
              break;
            }
            connection = next;
            previous = next;
            AISysCharacterSetPathCnx(packet, &object->position, next,
                                     direction);
            if (packet->path_info.connection != next ||
                packet->path_info.direction != direction) {
              break;
            }
            next = GetNextConnection(packet, &direction);
          } while (next != NULL);
        } else {
          // The signed flags are widened to 64 bits (cdq) for this test.
          flags = (destination_connection->traversal_flags[0] |
                   destination_connection->traversal_flags[1]) &
                  ~0x20000000;
          if (((u64)flags & 0xd8000000) == 0 &&
              (flags == 0 || (packet->capabilities & flags) != 0) &&
              WithinConnection(system, &packet->terrain_origin,
                               packet->path_info.path, destination_connection,
                               checks, packet->path_info.connection,
                               packet->current_route, object->object_id, NULL,
                               object->collision_radius, 0) != 0) {
            AISysCharacterSetPathCnx(packet, &object->position,
                                     destination_connection, 0);
          }
        }
      }
    }
    if (g_unk00ad6954 != 0) {
      if (connection != destination_connection) {
        packet->flags |= 0x20000000;
      }
      if (((i32 (*)(AIPACKET *, APIOBJECT *, i32))g_unk00ad6954)(packet, object,
                                                                 checks) != 0) {
        packet->flags |= 0x80000;
        packet->flags |= 0x40000000;
        return;
      }
    }
    connection = packet->path_info.connection;
    flags = connection->traversal_flags[packet->path_info.direction];
    if ((flags & 0xd8000000) != 0) {
      packet->movement_destination =
          path->nodes[connection->node_indices[packet->path_info.direction]]
              .position;
      packet->flags |= 0x400000;
      packet->movement_stopping_distance = 0.0f;
      packet->frame_state =
          connection->traversal_flags[packet->path_info.direction];
      return;
    }
    if (connection == destination_connection &&
        (packet->current_route == 0xff ||
         (((u64)1 << packet->current_route) &
          (destination_connection->route_mask)) != 0)) {
      if (!packet->path_info.on_path || packet->movement_parameter == 0.0f) {
        packet->movement_stopping_distance = packet->fallback_stopping_distance;
        packet->movement_destination = packet->fallback_destination;
        return;
      }
      if (distance_squared <
          packet->movement_parameter * packet->movement_parameter) {
        if (diverted == 0) {
          position = &object->position;
          packet->movement_destination = *position;
          packet->movement_stopping_distance = 0.0f;
          return;
        }
        if ((packet->navigation_flags & 4) != 0) {
          packet->fallback_destination = saved_destination;
          packet->fallback_stopping_distance = saved_stopping_distance;
          packet->movement_parameter = saved_parameter;
          packet->fallback_path_info = saved_path_info;
          AIMoveChooseExitNodePath((BugRouteCtx6ac580 *)system,
                                   (BugRouteObj6ac580 *)packet);
          FUN_006ac700((Unk6ac700 *)packet);
        }
      }
      distance_squared = NuFsqrt(distance_squared);
      NuVecScale(&difference, &difference,
                 packet->movement_parameter / distance_squared);
      packet->movement_destination.x =
          packet->fallback_destination.x - difference.x;
      packet->movement_destination.y = packet->fallback_destination.y;
      packet->movement_destination.z =
          packet->fallback_destination.z - difference.z;
      if (packet->movement_parameter > packet->fallback_stopping_distance) {
        packet->movement_stopping_distance = 0.0f;
      } else {
        packet->movement_stopping_distance = packet->fallback_stopping_distance;
      }
      return;
    }
    shared = NULL;
    if (connection->node_indices[0] ==
        destination_connection->node_indices[0]) {
      shared = &path->nodes[connection->node_indices[0]];
      direction = 0;
    } else if (connection->node_indices[0] ==
               destination_connection->node_indices[1]) {
      shared = &path->nodes[connection->node_indices[0]];
      direction = 1;
    } else if (connection->node_indices[1] ==
               destination_connection->node_indices[0]) {
      shared = &path->nodes[connection->node_indices[1]];
      direction = 0;
    } else if (connection->node_indices[1] ==
               destination_connection->node_indices[1]) {
      shared = &path->nodes[connection->node_indices[1]];
      direction = 1;
    }

    if (shared != NULL && (packet->current_route == 0xff ||
                           (((u64)1 << packet->current_route) &
                            (destination_connection->route_mask)) != 0 ||
                           (((u64)1 << packet->current_route) &
                            (shared->route_boundary_mask)) != 0)) {
      next = destination_connection;
    } else {
      next = GetNextConnection(packet, &direction);
    }
    if (next != NULL) {
      next_flags = next->traversal_flags[direction];
      if ((next_flags & ~(u64)0x20000000) != 0) {
        if ((next_flags & 0xd8000000) != 0) {
          packet->movement_destination = object->position;
          packet->flags |= 0x400000;
          packet->movement_stopping_distance = 0.0f;
          packet->frame_state = next->traversal_flags[direction];
          return;
        }
        if ((packet->capabilities & next_flags) == 0) {
          packet->flags |= 0x00600000u;
          packet->frame_state = next->traversal_flags[direction];
          next = NULL;
        } else {
          packet->navigation_flags |= 1;
        }
      }
      if (next != NULL) {
        if (next == destination_connection) {
          target_2 = packet->fallback_destination;
        } else {
          target_2 = path->nodes[next->node_indices[direction]].position;
          packet->flags |= 0x80000;
        }
        if (WithinConnection(system, &target_2, packet->path_info.path,
                             connection, checks, packet->path_info.connection,
                             packet->current_route, object->object_id, NULL,
                             object->collision_radius, 0) != 0) {
          packet->movement_destination = target_2;
          packet->movement_stopping_distance = 0.0f;
          return;
        }
        if (CalculateIntersection(system, packet, object, connection, next) !=
            0) {
          use_left = 0;

          if ((packet->flags & 0x40) != 0) {
            NuVecSub(&delta, &packet->left_diversion, &object->position);
            angle = NuAtan2D(delta.x, delta.z);
            NuVecSub(&delta, &target_2, &object->position);
            angle_2 = NuAtan2D(delta.x, delta.z);
            if (NuAngSub(angle_2, angle) < 0) {
              target_2 = packet->left_diversion;
              packet->flags |= 0x80000;
              use_left = 1;
            }
          }
          if (!use_left && (packet->flags & 0x20) != 0) {
            NuVecSub(&delta, &packet->right_diversion, &object->position);
            angle = NuAtan2D(delta.x, delta.z);
            NuVecSub(&delta, &target_2, &object->position);
            angle_2 = NuAtan2D(delta.x, delta.z);
            if (NuAngSub(angle_2, angle) > 0) {
              target_2 = packet->right_diversion;
              packet->flags |= 0x80000;
            }
          }
        } else {
          target_2 = path->nodes[next->node_indices[direction]].position;
        }
        packet->movement_stopping_distance = 0.0f;
        packet->movement_destination = target_2;
        return;
      }
    }
    packet->movement_destination =
        path->nodes[packet->path_info.connection
                        ->node_indices[packet->path_info.direction == 0]]
            .position;
    packet->movement_stopping_distance = 0.0f;

    if (NuVecDistSqr(&packet->movement_destination, &object->position, &delta) <
        1.0f) {
      packet->movement_destination = object->position;
    }
    packet->flags |= 0x400000;
  }
}

// GLOBAL: LEGOBATMAN 0x00ad6920
extern i32 (*AIBigJumpToDestinationFn)(APIOBJECT *, nuvec_s *);

struct GTLCharacterData_s {
  u8 pad0[0xc];
  char *name; // 0x0c
};

// Action_GoToLocator's view of the object behind packet->pd0 / pe4.
struct GTLOwner_s {
  void *objptr; // 0x00
  u8 pad4[0x54 - 4];
  GTLCharacterData_s *character_data; // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  u8 pad68[0x22c - 0x68];
  f32 horizontal_velocity_magnitude; // 0x22c
  u8 pad230[0x24c - 0x230];
  i8 locator_name_index; // 0x24c
  u8 grounded;           // 0x24d
};

#define GTL_OWNER(p) ((GTLOwner_s *)(p)->pd0)
#define GTL_OPPONENT(p) ((GTLOwner_s *)(p)->pe4)

// FUNCTION: LEGOBATMAN 0x006bb680
i32 Action_GoToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                       AIPACKET_s *packet, char **params, i32 param_count,
                       i32 is_first_time, f32 elapsed) {
  AILOCATOR *locator;
  nuvec_s distance_vector;
  f32 distance_squared;
  f32 reach_distance;
  i32 use_personal_name = 0;
  i32 use_indexed_name = 0;
  i32 random_locator_count = 0;
  f32 minimum_time = 0.0f;
  f32 maximum_time = 0.0f;
  char locator_name[64];
  i32 index;
  char *value;

  if (packet == NULL || GTL_OWNER(packet) == NULL ||
      GTL_OWNER(packet)->objptr == NULL || packet->path_set == NULL ||
      packet->path_node == NULL) {
    return 1;
  }

  if (is_first_time != 0) {
    processor->action_data_1 = 0;
    processor->action_data_3 = processor->locator;

    if (param_count != 0) {
      for (index = 0; index < param_count; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) !=
                0) {
          continue;
        }

        if (NuStrIStr(params[index], "name") != NULL ||
            NuStrIStr(params[index], "teleport") != NULL) {
          ++index;
          if (index < param_count) {
            if (use_indexed_name != 0 &&
                GTL_OWNER(packet)->locator_name_index != -1) {
              sprintf(locator_name, "%s_%d", params[index],
                      GTL_OWNER(packet)->locator_name_index);
            } else if (use_personal_name != 0 &&
                       GTL_OWNER(packet)->character_data != NULL) {
              sprintf(locator_name, "%s_%s", params[index],
                      GTL_OWNER(packet)->character_data->name);
            } else if (random_locator_count != 0) {
              sprintf(locator_name, "%s_%d", params[index],
                      NuRand(NULL) % random_locator_count);
            } else {
              sprintf(locator_name, params[index]);
            }

            processor->action_data_3 =
                (AILOCATOR *)AIPathFindLocator(sys, locator_name);
          }
          if (NuStrIStr(params[index - 1], "teleport") != NULL) {
            locator = (AILOCATOR *)processor->action_data_3;
            if (locator != NULL) {
              GTL_OWNER(packet)->position = locator->position;
            }
            return 1;
          }
          continue;
        }

        if (NuStrIStr(params[index], "personal") != NULL) {
          use_personal_name = 1;
          continue;
        }
        if (NuStrIStr(params[index], "indexed") != NULL) {
          use_indexed_name = 1;
          continue;
        }

        value = NuStrIStr(params[index], "random");
        if (value != NULL) {
          value += NuStrLen("random") + 1;
          random_locator_count = AIParamToFloatEx(packet, processor, value);
          continue;
        }
        value = NuStrIStr(params[index], "waittime");
        if (value != NULL) {
          value += NuStrLen("waittime") + 1;
          GTO_TIMER(processor) = AIParamToFloatEx(packet, processor, value);
          continue;
        }
        value = NuStrIStr(params[index], "mintime");
        if (value != NULL) {
          value += NuStrLen("mintime") + 1;
          minimum_time = AIParamToFloatEx(packet, processor, value);
          continue;
        }
        value = NuStrIStr(params[index], "maxtime");
        if (value != NULL) {
          value += NuStrLen("maxtime") + 1;
          maximum_time = AIParamToFloatEx(packet, processor, value);
          continue;
        }
        value = NuStrIStr(params[index], "goalrange");
        if (value != NULL) {
          value += NuStrLen("goalrange") + 1;
          packet->movement_param = AIParamToFloatEx(packet, processor, value);
          continue;
        }

        if (NuStrICmp(params[index], "on_ground") == 0) {
          processor->action_data_1 |= 1;
        } else if (NuStrICmp(params[index], "xz_rangecheck") == 0) {
          processor->action_data_1 |= 2;
        } else if (NuStrICmp(params[index], "face_opponent") == 0) {
          processor->action_data_1 |= 4;
        } else if (NuStrICmp(params[index], "ignore_path") == 0) {
          processor->action_data_1 |= 8;
        } else if (NuStrICmp(params[index], "must_reach_destination") == 0) {
          processor->action_data_1 |= 0x10;
        } else {
          packet->movement_param =
              AIParamToFloatEx(packet, processor, params[index]);
        }
      }
    }

    if (GTO_TIMER(processor) == 0.0f) {
      if (maximum_time > minimum_time) {
        GTO_TIMER(processor) =
            NuRandFloat() * (maximum_time - minimum_time) + minimum_time;
      } else {
        GTO_TIMER(processor) = 0.01f;
      }
    }

    locator = (AILOCATOR *)processor->action_data_3;
    if (locator == NULL) {
      return 1;
    }

    if ((processor->action_data_1 & 8) != 0) {
      AIMoveInstruction(packet, &locator->position, 0.0f,
                        (AIPATHINFO *)&locator->path_info, 7,
                        packet->movement_param);
    } else {
      AIMoveInstruction(packet, &locator->position, 0.0f,
                        (AIPATHINFO *)&locator->path_info, 1,
                        packet->movement_param);
    }

    processor->action_pos.x = 0.0f;
    processor->action_pos.y = 0.0f;
    processor->action_pos.z = 1.0f;
    NuVecRotateY(&processor->action_pos, &processor->action_pos,
                 locator->rotation);
    NuVecAdd(&processor->action_pos, &processor->action_pos,
             &locator->position);
  } else {
    locator = (AILOCATOR *)processor->action_data_3;
    if (locator == NULL) {
      return 1;
    }

    if ((processor->action_data_1 & 8) != 0) {
      AIMoveInstruction(packet, &locator->position, 0.0f,
                        (AIPATHINFO *)&locator->path_info, 7,
                        packet->movement_param);
    } else {
      AIMoveInstruction(packet, &locator->position, 0.0f,
                        (AIPATHINFO *)&locator->path_info, 1,
                        packet->movement_param);
    }

    if ((processor->action_data_1 & 4) != 0 && packet->pe4 != NULL) {
      packet->look_target = &GTL_OPPONENT(packet)->position;
    }
    if ((processor->action_data_1 & 1) == 0 ||
        GTL_OWNER(packet)->grounded != 0) {
      distance_squared =
          (processor->action_data_1 & 2) != 0
              ? NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                               &locator->position, &distance_vector)
              : NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                             &locator->position, &distance_vector);
      reach_distance = packet->movement_param + ai_moveradius;
      reach_distance =
          elapsed * GTL_OWNER(packet)->horizontal_velocity_magnitude +
          reach_distance;
      if (distance_squared < reach_distance * reach_distance) {
        if ((processor->action_data_1 & 4) == 0 || packet->pe4 == NULL) {
          packet->look_target = &processor->action_pos;
        }
        if (GTO_TIMER(processor) > 0.0f) {
          GTO_TIMER(processor) -= elapsed;
          if (GTO_TIMER(processor) < 0.0f) {
            GTO_TIMER(processor) = 0.0f;
          }
        } else {
          return 1;
        }
      } else if ((*(u32 *)((u8 *)packet + 0x1f0) & 0x400000) != 0 &&
                 (processor->action_data_1 & 0x10) != 0 &&
                 AIBigJumpToDestinationFn != NULL &&
                 AIBigJumpToDestinationFn((APIOBJECT *)GTL_OWNER(packet),
                                          &locator->position) != 0) {
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006bbe00
i32 Action_FollowPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 elapsed) {
  f32 completion_time = 0.0f;
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  i32 index;
  char *value;
  f64 first_term;
  f32 random;

  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
    return 1;
  }
  if (packet->path_set == NULL || packet->path_node == NULL) {
    return 0;
  }
  if (first_time != 0) {
    *(void **)((u8 *)packet + 0x18c) = NULL;
    for (index = 0; index < param_count; ++index) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
        continue;
      }
      value = NuStrIStr(params[index], "mintime");
      if (value != NULL) {
        min_time = AIParamToFloatEx(packet, processor, value + 8);
        continue;
      }
      value = NuStrIStr(params[index], "maxtime");
      if (value != NULL) {
        max_time = AIParamToFloatEx(packet, processor, value + 8);
        continue;
      }
      GTO_TIMER(processor) = AIParamToFloatEx(packet, processor, params[index]);
    }
    if (max_time > min_time) {
      first_term = (1.0 - NuRandFloat()) * min_time;
      random = NuRandFloat();
      GTO_TIMER(processor) = (f32)(random * max_time + first_term);
    }
  }
  AIMoveInstructionFull(packet, NULL, 0.0f, NULL, 4, packet->movement_param);
  if (GTO_TIMER(processor) > completion_time) {
    GTO_TIMER(processor) -= elapsed;
    return GTO_TIMER(processor) <= completion_time;
  }
  return 0;
}

void AISysCharacterSetPath(AIPACKET_s *packet, struct AIPATHSET_s *path);

// FUNCTION: LEGOBATMAN 0x006bc000
i32 Action_MoveAwayFromNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 elapsed) {
  nuvec_s difference;
  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL)
    return 1;
  if (first_time != 0) {
    if (param_count == 0)
      return 0;
    for (i32 index = 1; index < param_count; ++index) {
      if (AIActionParseSpeedFn == NULL ||
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) == 0)
        packet->movement_param =
            AIParamToFloatEx(packet, processor, params[index]);
    }
    GTNPATHNODE_s *node = (GTNPATHNODE_s *)AIPathFindNode(
        sys, (struct AIPATH_s *)packet->path_set, params[0]);
    processor->action_data_3 = node;
    if (node == NULL || node->connection_count == 0)
      return 1;
    i32 node_index = node - ((GTNPATH_s *)packet->path_set)->nodes;
    AISysCharacterSetPath(packet, packet->path_set);
    GTN_PATHINFO(processor)->connection = node->connections[0];
    if (GTN_PATHINFO(processor)->connection->node_indices[0] == node_index)
      GTN_PATHINFO(processor)->dist = 0.0f;
    else
      GTN_PATHINFO(processor)->dist = 1.0f;
    GTN_PATHINFO(processor)->flags |= 1;
    GTN_PATHINFO(processor)->width = 0.0f;
    GTN_PATHINFO(processor)->direction = 0;
    AIMoveInstructionInline(packet, &node->position, 0.0f,
                            (AIPATHINFO *)GTN_PATHINFO(processor), 2,
                            packet->movement_param);
    return 0;
  }
  GTNPATHNODE_s *node = (GTNPATHNODE_s *)processor->action_data_3;
  if (node != NULL) {
    f32 distance = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                  &node->position, &difference);
    if (!(distance < node->radius_squared)) {
      AIMoveInstructionInline(packet, &node->position, 0.0f,
                              (AIPATHINFO *)GTN_PATHINFO(processor), 2,
                              packet->movement_param);
      return 0;
    }
  }
  return 1;
}

struct BugPitGridX : AIBugPitGrid32 {
  unsigned char pad2c[0x40 - 0x2c];
  void *owner;
  int arg;
};
struct BugPitInitObj {
  unsigned char pad0[0xb0];
  BugPitGridX *grid;
  unsigned char padb4[0xf8 - 0xb4];
  float level;
  void FUN_006bd840(int arg);
};

struct BugPitGrid48X : AIBugPitGrid48 {
  unsigned char pad2c[0x40 - 0x2c];
  void *owner;
  void FUN_006b1bc0();
};
struct BugPitInitObj48 {
  unsigned char pad0[0xb4];
  BugPitGrid48X *grid;
  unsigned char pad1[0xf8 - 0xb8];
  float level;
  void FUN_006bd6c0(float h);
};
struct BugPitV3 {
  float x, y, z;
};
extern "C" int NewRayCast(BugPitV3 *position, BugPitV3 *movement, float radius,
                          int scan_flags);
void NuVecAdd(BugPitV3 *out, BugPitV3 *a, BugPitV3 *b);

// FUNCTION: LEGOBATMAN 0x006bc240
void FUN_006bc240(AISYS *system, APIOBJECT *object, AIPACKET *packet,
                  i32 ground, f32 elapsed) {
  i32 should_find_path =
      (packet->flags & 0x2000000) == 0 &&
      (((object->flags_low & 4) == 0 || (packet->path_info.flags & 1) == 0) ||
       object->supporting_platform_id != -1);

  if (should_find_path) {
    if (packet->path_info.path != 0) {
      if (object->flags_low & 0x80000) {
        AISysGetCharacterPathPos(system, object, packet, 0, ground);
      } else {
        AISysGetCharacterPathPos(system, object, packet, AIPathDefaultChecks,
                                 ground);
      }
    } else {
      packet->last_path_position = object->position;
    }
    packet->flags &= ~0x2000000;
    if ((packet->path_info.flags & 1) == 0) {
      packet->time_off_path += elapsed;
    } else {
      packet->time_off_path = 0.0f;
    }
  } else {
    if (packet->path_info.path != 0 && packet->path_info.connection != 0) {
      AIPATH *path = packet->path_info.path;
      AIPATHNODE *first =
          &path->nodes[packet->path_info.connection->node_indices[0]];
      AIPATHNODE *second =
          &path->nodes[packet->path_info.connection->node_indices[1]];
      if (first->has_special != 0 &&
          (path->updated_node_bits
               [packet->path_info.connection->node_indices[0] / 8] &
           (1 << (packet->path_info.connection->node_indices[0] % 8))) == 0) {
        FUN_006a9f40(system, path, first);
      }
      if (second->has_special != 0 &&
          (packet->path_info.path->updated_node_bits
               [packet->path_info.connection->node_indices[1] / 8] &
           (1 << (packet->path_info.connection->node_indices[1] % 8))) == 0) {
        FUN_006a9f40(system, packet->path_info.path, second);
      }
    }
    if (packet->inside_path_node != -1 && packet->path_info.path != 0) {
      packet->path_info.path->inside_node_bits[packet->inside_path_node / 8] |=
          1 << (packet->inside_path_node % 8);
    }
    packet->flags &= ~0x2000000;
    packet->time_off_path = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006bc410
void AISysProcessCharacter(AISYS *system, APIOBJECT *object, AIPACKET *packet,
                           i32 ground, f32 elapsed, i32 use_three_dimensions,
                           i32 process_ai) {
  AIPACKET *primary = packet;
  AIPACKET *processor = packet->alternate_processor;
  f32 clearance;
  nuvec_s delta;
  f32 distance;
  f32 stopping_clearance;
  f32 scale;
  if (processor == NULL) {
    processor = primary;
  }
  if ((((u8 *)&packet->flags)[2] & 1) == 0) {
    void *saved_state = primary->state;
    void *initial_state = primary->script == NULL
                              ? NULL
                              : AIStateFind("Initialise", primary->script);
    if (initial_state != NULL) {
      FUN_006b9720((BugPitScriptOwner *)primary, (char *)initial_state);
      FUN_006b9ae0(system, object, packet, (AISCRIPTPROCESS_s *)primary, 0.0f);
      FUN_006b9720((BugPitScriptOwner *)primary, (char *)saved_state);
    }
    packet->flags |= 0x00010000u;
  }
  if (process_ai != 0) {
    FUN_006bc240(system, object, packet, ground, elapsed);
    packet->flags &= 0xfff7fbf7u;
    packet->movement_look_target = NULL;
    if ((object->flags_low & 0x80u) != 0 && (object->flags_low & 0x100u) == 0) {
      packet->path_update_flag = 0;
      packet->path_target = NULL;
      packet->movement_destination = object->position;
      packet->flags &= 0x3f0fffffu;
      packet->navigation_flags &= ~1u;
    } else {
      u32 source;
      if (AIRespawnOnPathFn != NULL && AIRespawnOnPathFn(object) != 0) {
        return;
      }
      NuSpecialClear(&object->collision_special);
      object->flags_low &= ~0x00040000u;
      if (system != NULL && processor->script != NULL) {
        FUN_006b9ae0(system, object, packet, (AISCRIPTPROCESS_s *)processor,
                     elapsed);
      }
      packet->flags &= 0x3f0fffffu;
      packet->navigation_flags &= ~1u;
      packet->frame_state = 0;
      if ((packet->flags & 0x10000000u) != 0) {
        switch ((packet->flags >> 26) & 3) {
        case 1:
          if (packet->creature_index != 0xff) {
            AICREATURE *creature = &system->creatures[packet->creature_index];
            AIMoveInstruction((AIPACKET_s *)packet, &creature->position, 0.0f,
                              (AIPATHINFO *)&creature->path_info, 1, 0.0f);
          }
          break;
        case 2:
          if (packet->locator != NULL) {
            AIMoveInstruction((AIPACKET_s *)packet, &packet->locator->position,
                              0.0f, (AIPATHINFO *)&packet->locator->path_info,
                              1, 0.0f);
          }
          break;
        default:
          packet->flags &= ~0x10000000u;
          break;
        }
      }
      AISysCharacterMovement(system, packet, object, ground);
      source = (packet->flags >> 26) & 3;
      if (source != 0 && packet->path_target == NULL &&
          packet->movement_target_radius > 0.0f &&
          (object->motion_flags & 0x400u) != 0) {
        nuvec_s *source_position = NULL;
        switch (source) {
        case 1:
          if (packet->creature_index != 0xff) {
            source_position =
                &system->creatures[packet->creature_index].position;
          }
          break;
        case 2:
          if (packet->locator != NULL) {
            source_position = &packet->locator->position;
          }
          break;
        }
        if (source_position != NULL) {
          f32 distance_squared =
              NuVecXZDistSqr(source_position, &object->position, &delta);
          if ((packet->flags & 0x10000000u) != 0) {
            if (distance_squared < packet->movement_target_radius *
                                       packet->movement_target_radius) {
              packet->flags &= ~0x10000000u;
            }
          } else if (distance_squared > packet->movement_target_radius *
                                            packet->movement_target_radius) {
            if (distance_squared > (packet->movement_target_radius + 0.5) *
                                       (packet->movement_target_radius + 0.5)) {
              packet->flags |= 0x10000000u;
            } else {
              nuvec_s movement_delta;
              f32 object_x = object->position.x;
              movement_delta.x = packet->movement_destination.x - object_x;
              movement_delta.y = 0.0f;
              movement_delta.z =
                  packet->movement_destination.z - object->position.z;
              if (NuVecDot(&movement_delta, &delta) < 0.0f) {
                packet->movement_destination = object->position;
                packet->movement_stopping_distance = 0.0f;
              }
            }
          }
        }
      }
    }
  }
  clearance =
      packet->movement_stopping_distance != 0.0f ? packet->mover_height : 0.0f;
  if (use_three_dimensions != 0) {
    distance =
        NuVecDist(&packet->movement_destination, &object->position, &delta);
    if (distance >
        clearance + packet->mover_height + packet->movement_stopping_distance) {
      scale = AIPathSafeDivide(packet->mover_height, distance);
      NuVecScale(&delta, &delta, scale);
      NuVecAdd(&packet->movement_position, &object->position, &delta);
    } else {
      stopping_clearance = clearance + packet->movement_stopping_distance;
      scale = AIPathSafeDivide(stopping_clearance, distance);
      NuVecScale(&delta, &delta, scale);
      NuVecSub(&packet->movement_position, &packet->movement_destination,
               &delta);
    }
  } else {
    distance =
        NuVecXZDist(&packet->movement_destination, &object->position, &delta);
    if (distance >
        clearance + packet->mover_height + packet->movement_stopping_distance) {
      scale = AIPathSafeDivide(packet->mover_height, distance);
      NuVecScale(&delta, &delta, scale);
      NuVecAdd(&packet->movement_position, &object->position, &delta);
    } else {
      stopping_clearance = clearance + packet->movement_stopping_distance;
      scale = AIPathSafeDivide(stopping_clearance, distance);
      NuVecScale(&delta, &delta, scale);
      NuVecSub(&packet->movement_position, &packet->movement_destination,
               &delta);
    }
  }
}

__declspec(align(16)) struct BugPitDrawMtx {
  float m[16];
};
struct BugPitDrawPos {
  float x, y, z;
  char pad[0xc];
  short rot;
  void DrawAt(void *sp, struct BugPitDrawOwner *owner);
};
struct BugPitDrawOwner {
  char pad[0xb0];
  Unk006b94c0Grid *grid;
};
void NuMtxSetRotationY(BugPitDrawMtx *m, int a);
int NuSpecialDrawAt(void *sp, BugPitDrawMtx *mtx);

struct Unk6bd510Blk {
  i32 f0;
  i32 f1;
  i32 idx;
  i32 next;
  i32 a;
  i32 b;
  i32 c;
  i32 d;
};
i32 SetRndrBlock(Unk6bd510Blk *blk, i32 value);

struct BugPitFlowNode {
  char pad0[0x1c];
  BugPitFlowNode *next;
  void FUN_006bd510(void *owner, float x, void *sp, float g, float a4);
};

static __forceinline AIBugPitCell32 *BugPitCellAt(Unk006b94c0Grid *g, int i) {
  if (i >= 0 && i < g->cellCount) {
    return g->cells + i;
  }
  return 0;
}

static __forceinline AIBugPitCell32 *BugPitCellUnder(Unk006b94c0Grid *g,
                                                     const AIVec *pos) {
  return BugPitCellAt(g, g->IndexOfPos(pos));
}

static __forceinline i32 BugPitCellFlags(AIBugPitCell32 *cell) {
  if (cell != 0) {
    return *(i32 *)((char *)cell + 0x18);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006bd510
void BugPitFlowNode::FUN_006bd510(void *owner, float x, void *sp, float p5,
                                  float scale) {
  BugPitDrawPos *pos = (BugPitDrawPos *)this;
  AIBugPitCell32 *cell =
      BugPitCellUnder(((BugPitDrawOwner *)owner)->grid, (const AIVec *)pos);
  if (BugPitCellFlags(cell) == -2) {
    return;
  }
  if (scale > 0.0f) {
    Unk6bd510Blk blk;
    memset(&blk, 0, sizeof(blk));
    blk.idx = (i32)p5;
    i32 next = blk.idx + 1;
    *(f32 *)&blk.f0 = 1.0f - (p5 - p5);
    if (next >= 8) {
      next = 0;
    }
    blk.next = next;
    blk.d = 0x20;
    blk.c = 0;
    blk.b = 0;
    blk.a = 0;
    SetRndrBlock(&blk, 1);
  }
  BugPitDrawMtx mtx;
  NuMtxSetRotationY(&mtx, pos->rot + 0x8000);
  f32 k = (f32)0.75;
  mtx.m[0] = mtx.m[0] * k;
  mtx.m[1] = mtx.m[1] * k;
  mtx.m[2] = mtx.m[2] * k;
  mtx.m[4] = mtx.m[4] * k;
  mtx.m[5] = mtx.m[5] * k;
  mtx.m[6] = mtx.m[6] * k;
  mtx.m[8] = mtx.m[8] * k;
  mtx.m[9] = mtx.m[9] * k;
  mtx.m[10] = k * mtx.m[10];
  mtx.m[12] = pos->x;
  mtx.m[13] = pos->y;
  mtx.m[14] = pos->z;
  mtx.m[3] = 0.0f;
  mtx.m[7] = 0.0f;
  mtx.m[11] = 0.0f;
  mtx.m[15] = 1.0f;
  if (cell == 0) {
    NuSpecialDrawAt(sp, &mtx);
  } else if ((*(u32 *)((char *)cell + 0x18) & (u32)pos) == 0) {
    NuSpecialDrawAt(sp, &mtx);
  }
}

// FUNCTION: LEGOBATMAN 0x006bd6c0
void BugPitInitObj48::FUN_006bd6c0(float h) {
  grid->owner = this;
  grid->FUN_006b1bc0();
  int n = grid->height * grid->width;
  for (int i = 0; i < n; i++) {
    BugPitGrid48X *g = grid;
    AIBugPitCell48 *cell;
    if (i >= 0 && i < g->cellCount) {
      cell = g->cells + i;
    } else {
      cell = 0;
    }
    if (cell == 0) {
      continue;
    }
    AIVec *c = &g->CellCenterOf(cell);
    float *d = (float *)cell;
    d[0] = c->x;
    d[1] = c->y;
    d[2] = c->z;
    d[3] = c->w;
    ((int *)cell)[5] = 0;
    ((int *)cell)[10] = 0;
    float lv = level;
    d[1] = lv;
    if (h != -1000.0) {
      AIVec origin;
      origin.x = d[0] + 0.0f;
      origin.y = d[1] + 1.0;
      origin.z = 0.0f + d[2];
      AIVec dir;
      dir.x = 0.0f;
      dir.y = -1.0f;
      dir.z = 0.0f;
      BugPitV3 d2 = *(BugPitV3 *)&dir;
      BugPitV3 o2 = *(BugPitV3 *)&origin;
      BugPitV3 r;
      if (NewRayCast(&o2, &d2, 4.0f, 0)) {
        NuVecAdd(&r, &o2, &d2);
        d[1] = r.y + h;
      }
    }
  }
}

struct BugPitProcNode {
  float x;
  float y;
  float z;
  float best;
  float tx;
  float tz;
  short yaw;
  short flag;
  BugPitProcNode *next;
  float *FUN_006bd010(void *owner);
  void FUN_006bca40(void *owner);
  void FUN_006bd2c0(void *owner, float f, void *sp);
};

struct BugPitProcCell {
  char pad0[0x14];
  float *pos;
  char pad18[0x18];
};
struct BugPitProcOwner {
  char pad0[0x10];
  BugPitPoly4 lo;
  BugPitPoly4 hi;
  char pad30[0x14];
  i32 f44;
  char pad48[0x48];
  BugPitPoly4 *f90;
  char pad94[0x20];
  Unk006b93a0Grid *grid;
};
extern const f64 g_unk00851018;

// GLOBAL: LEGOBATMAN 0x00851130
extern const f64 g_unk00851130;
// GLOBAL: LEGOBATMAN 0x0099e2c4
extern i32 g_unk0099e2c4;
// GLOBAL: LEGOBATMAN 0x00867ec8
extern const f64 g_unk00867ec8;
f32 FUN_006afa10(BioSpline *s, AIVec *p, i32 a);

// FUN_006af920 inlined.
static __forceinline f32 BugPitRandRange(f32 lo, f32 hi) {
  f32 v = NuRandFloat() * (f32)(hi - lo + g_unk_008510a8) + lo;
  v = v < lo ? lo : v;
  v = v > hi ? hi : v;
  return v;
}

struct Unk4f6a50 {
  Unk4f6a50 *FUN_004f6a50();
};

// The Unk4f6a50 object at +0x1c, built by FUN_004f6a50.
struct Unk006bca10Member {
  u8 data[0x4ac - 0x1c];
  Unk006bca10Member() { ((Unk4f6a50 *)this)->FUN_004f6a50(); }
};

struct Unk006bca10Pair {
  i32 a;
  i32 b;
  Unk006bca10Pair() : a(0), b(0) {}
};

struct Unk006bca10 {
  Unk006bca10Pair p0;
  Unk006bca10Pair p1;
  i32 f10;
  u8 pad14[8];
  Unk006bca10Member member;
  u8 f4ac;

  Unk006bca10();
};

// FUNCTION: LEGOBATMAN 0x006bc9b0
void FUN_006bc9b0(char *self, const char *name, f32 value, int item) {
  NULISTLNK *n = FUN_006b8e20(self, name, item);
  if (n != 0) {
    *(f32 *)((char *)n + 0x2c) = value;
  }
}

// FUNCTION: LEGOBATMAN 0x006bc9e0
f32 FUN_006bc9e0(char *self, const char *name, int item) {
  NULISTLNK *n = FUN_006b8e20(self, name, item);
  if (n != 0) {
    return *(f32 *)((char *)n + 0x2c);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006bca10
Unk006bca10::Unk006bca10() : f10(100000000) { f4ac = 0; }

// STUB: LEGOBATMAN 0x006bca40
void BugPitProcNode::FUN_006bca40(void *owner) {
  BugPitProcOwner *o = (BugPitProcOwner *)owner;
  Unk006b94c0Grid *g = *(Unk006b94c0Grid **)((char *)owner + 0xb0);
  AIVec d;
  d.x = x - g->originX;
  d.z = z - g->originZ;
  f32 s = g->invCellSize;
  d.x *= s;
  d.z *= s;
  i32 ix = (i32)d.x;
  i32 iz = (i32)d.z;
  AIBugPitCell32 *cells[9];
  i32 counts[9];
  i32 n = 0;
  i32 sum = 0;
  i32 mx = 0;
  i32 k = 0;
  for (i32 jx = ix - 1; jx <= ix + 1; jx++) {
    for (i32 jz = iz - 1; jz <= iz + 1; jz++) {
      cells[k] = 0;
      counts[k] = 0;
      if (jx >= 0 && jx < g->width && jz >= 0 && jz < g->height) {
        i32 idx = g->IndexOf(jx, jz);
        AIBugPitCell32 *c = 0;
        if (idx >= 0 && idx < g->cellCount) {
          c = g->cells + idx;
        }
        cells[k] = c;
        if (c != 0) {
          i32 v = c->cur;
          n++;
          sum += v;
          counts[k] = v;
          if (v > mx) {
            mx = v;
          }
        }
      }
      k++;
    }
  }
  i32 tries = 3;
  i32 bad;
  AIVec p;
  do {
    i32 base = g_unk0099e2c4 + mx;
    i32 tot = base * n - sum;
    i32 t = (i32)(NuRandFloat() * (tot + 1));
    if (t < 0) {
      t = 0;
    }
    if (t > tot) {
      t = tot;
    }
    i32 pick = -1;
    for (k = 0; k < 9; k++) {
      if (cells[k] != 0) {
        t += counts[k] - base;
        if (t <= 0) {
          pick = k;
          break;
        }
      }
    }
    Unk006b94c0Grid *g2 = *(Unk006b94c0Grid **)((char *)owner + 0xb0);
    f32 half = g2->cellSize * g_unk00851018;
    f32 rz = BugPitRandRange(-half, half);
    f32 rx = BugPitRandRange(-half, half);
    if (pick == -1 && n != 0) {
      for (k = 0; k < 9; k++) {
        if (cells[k] != 0) {
          pick = k;
          break;
        }
      }
    }
    if (pick == -1) {
      AIVec tmp;
      tmp.x = x + rx;
      tmp.y = y + g_unk00851130;
      tmp.z = z + rz;
      p.x = tmp.x;
      p.y = tmp.y;
      p.z = tmp.z;
      p.w = tmp.w;
    } else {
      f32 *c = (f32 *)cells[pick];
      AIVec tmp;
      tmp.x = c[0] + rx;
      tmp.y = c[1] + g_unk00851130;
      tmp.z = c[2] + rz;
      p.x = tmp.x;
      p.y = tmp.y;
      p.z = tmp.z;
      p.w = tmp.w;
    }
    BioSpline *box = (BioSpline *)&o->lo;
    if (box == 0) {
      bad = 0;
    } else {
      bad = !(box->min.x < p.x && p.x < box->max.x && box->min.y < p.y &&
              p.y < box->max.y && box->min.z < p.z && p.z < box->max.z &&
              FUN_006b00e0((BugPitPoly4 *)box->points, box->count,
                           (BugPitLerpVec *)&p) != 0);
    }
    if (bad && tries <= 1) {
      AIVec out;
      f32 tt = FUN_006afa10(box, &p, 1);
      if (tt < 0.0f) {
        tt = 0.0f;
      }
      f32 f = (f32)(box->count - 1);
      if (tt > f) {
        tt = f - g_unk00867ec8;
      }
      FUN_006b0560((BugPitLerpVec *)&out, (BugPitLerpVec *)box->points, tt,
                   box->count - 1, 1);
      p.y = out.y;
      p.z = out.z;
      p.w = out.w;
    }
    Unk006b93a0Grid *g3 = *(Unk006b93a0Grid **)((char *)owner + 0xb4);
    i32 gi = g3->IndexOfPos(&p);
    if (gi >= 0 && gi < g3->cellCount) {
      BugPitProcCell *pc = (BugPitProcCell *)((char *)g3->cells + gi * 0x30);
      if (pc != 0 && pc->pos != 0) {
        bad = 1;
      }
    }
    tries--;
  } while (tries > 0 && bad);
  tx = p.x;
  tz = p.z;
  flag = 0;
  best = FLT_MAX;
}

static __forceinline void BugPitCopyVec(AIVec &d, const AIVec &s) {
  d.x = s.x;
  d.y = s.y;
  d.z = s.z;
  d.w = s.w;
}

static __forceinline void BugPitAddVec(AIVec &d, const AIVec &a,
                                       const AIVec &b) {
  d.x = a.x + b.x;
  d.y = a.y + b.y;
  d.z = a.z + b.z;
}

static __forceinline i32 BugPitGetProcCell(Unk006b93a0Grid *g, int i,
                                           BugPitProcCell **out) {
  if (i < 0 || i >= g->cellCount) {
    return 0;
  }
  *out = &((BugPitProcCell *)g->cells)[i];
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006bd010
float *BugPitProcNode::FUN_006bd010(void *owner) {
  BugPitProcOwner *o = (BugPitProcOwner *)owner;
  Unk006b93a0Grid *g = o->grid;
  int i = g->IndexOfPos((const AIVec *)this);
  BugPitProcCell *cell;
  if (!BugPitGetProcCell(g, i, &cell)) {
    return 0;
  }
  if (cell == 0 || cell->pos == 0) {
    return (float *)cell;
  }
  i32 pick = flag == 0;
  if (!pick) {
    Unk006b93a0Grid *g1 = o->grid;
    int iz = g1->IndexOf((int)((tx - g1->originX) * g1->invCellSize),
                         (int)((tz - g1->originZ) * g1->invCellSize));
    pick = 1;
    if (iz >= 0 && iz < g1->cellCount) {
      BugPitProcCell *c2 = &((BugPitProcCell *)g1->cells)[iz];
      if (c2 != 0 && c2->pos == 0) {
        pick = 0;
      }
    }
  }
  if (!pick) {
    return (float *)cell;
  }
  int tries = 3;
  f32 r = g->cellSize + g->cellSize;
  BugPitProcBox *box = (BugPitProcBox *)&o->lo;
  int bad;
  AIVec p;
  do {
    f32 hi = r;
    r = (f32)(r * g_unk00851018);
    AIVec rnd;
    rnd.x = FUN_006af920(-hi, hi);
    rnd.y = 0.0f;
    rnd.z = FUN_006af920(-hi, hi);
    AIVec t;
    BugPitAddVec(t, *(const AIVec *)cell->pos, rnd);
    BugPitCopyVec(p, t);
    p.y = y;
    bad = box != 0 &&
          (!NuVecInBoxInline(&p.x, &box->lo.x, &box->hi.x) ||
           FUN_006b00e0(box->points, box->count, (BugPitLerpVec *)&p) == 0);
    if (bad) {
      if (tries <= 1) {
        AIVec out;
        if (BugPitSeqEval((BugPitSeq *)box,
                          FUN_006afa10((BioSpline *)box, &p, 1), (int)&out,
                          1)) {
          BugPitCopyVec(p, out);
        }
      }
    }
    Unk006b93a0Grid *g2 = o->grid;
    AIVec d;
    d.x = p.x - g2->originX;
    d.z = p.z - g2->originZ;
    f32 s = g2->invCellSize;
    d.x *= s;
    d.z *= s;
    int k = g2->IndexOf((int)d.x, (int)d.z);
    if (k >= 0 && k < g2->cellCount) {
      BugPitProcCell *c3 = &((BugPitProcCell *)g2->cells)[k];
      if (c3 != 0 && c3->pos != 0) {
        bad = 1;
      }
    }
    tries--;
  } while (tries > 0 && bad);
  tx = p.x;
  flag = 1;
  tz = p.z;
  best = FLT_MAX;
  return (float *)cell;
}

// GLOBAL: LEGOBATMAN 0x00ad43b8
extern f32 g_ad43b8;

struct BugPitFloat {
  float f;
  BugPitFloat(float a) : f(a) {}
};

static __forceinline void BugPitSetRow(float *row, const AIVec &v) {
  *(BugPitFloat *)&row[0] = BugPitFloat(v.x);
  *(BugPitFloat *)&row[1] = BugPitFloat(v.y);
  *(BugPitFloat *)&row[2] = BugPitFloat(v.z);
  *(BugPitFloat *)&row[3] = BugPitFloat(v.w);
}

static __forceinline void BugPitSeek(float &v, float target) {
  float d = target - v;
  v = d * g_ad43b8 + v;
}

// FUNCTION: LEGOBATMAN 0x006bd2c0
void BugPitProcNode::FUN_006bd2c0(void *owner, float f, void *sp) {
  Unk006b94c0Grid *g = ((BugPitDrawOwner *)owner)->grid;
  int i = g->IndexOfPos((const AIVec *)this);
  AIBugPitCell32 *c = BugPitCellAt(g, i);
  if (c != 0) {
    c->next++;
  }
  float *h = FUN_006bd010(owner);
  AIVec d;
  d.x = tx - x;
  d.y = 0.0f;
  d.z = tz - z;
  float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
  if (d2 >= best) {
    FUN_006bca40(owner);
    d.x = tx - x;
    d.z = tz - z;
  } else {
    best = d2;
  }
  u16 ang = NuAtan2D(d.x, d.z);
  short diff = (u16)(ang - yaw);
  float k;
  if (diff > 0x1555) {
    k = 65536.0f;
  } else if (diff < -0x1555) {
    k = -65536.0f;
  } else if (diff < 0) {
    k = -16384.0f;
  } else {
    k = 16384.0f;
  }
  yaw += (short)(k * f);
  BugPitDrawMtx mtx;
  NuMtxSetRotationY(&mtx, yaw + 0x8000);
  AIVec v;
  if (flag != 0) {
    d.x = f * mtx.m[8];
    d.y = mtx.m[9] * f;
    d.z = f * mtx.m[10];
    v.x = d.x * 3.0;
    v.y = d.y * 3.0;
    v.z = d.z * 3.0;
  } else {
    v.x = f * mtx.m[8];
    v.y = mtx.m[9] * f;
    v.z = f * mtx.m[10];
  }
  AIVec n;
  n.x = x - v.x;
  n.y = y - v.y;
  n.z = z - v.z;
  BugPitSetRow(&mtx.m[12], n);
  if (h != 0) {
    BugPitSeek(mtx.m[13], h[1]);
  }
  mtx.m[3] = 0.0f;
  mtx.m[7] = 0.0f;
  mtx.m[11] = 0.0f;
  mtx.m[15] = 1.0f;
  float w = best;
  BugPitCopyVec(*(AIVec *)this, *(AIVec *)&mtx.m[12]);
  best = w;
  if (h != 0) {
    BugPitSeek(y, h[1]);
  }
}

// FUNCTION: LEGOBATMAN 0x006bd840
void BugPitInitObj::FUN_006bd840(int arg) {
  grid->arg = arg;
  grid->owner = this;
  int n = grid->height * grid->width;
  for (int i = 0; i < n; i++) {
    BugPitGridX *g = grid;
    AIBugPitCell32 *cell;
    if (i >= 0 && i < g->cellCount) {
      cell = g->cells + i;
    } else {
      cell = 0;
    }
    AIVec *c = &g->CellCenterOf(cell);
    AIVec *d = (AIVec *)cell;
    d->x = c->x;
    d->y = c->y;
    d->z = c->z;
    d->w = c->w;
    ((float *)cell)[1] = level;
    cell->cur = 0;
    cell->next = 0;
  }
}

struct BugPitNode {
  BugPitNode *next;
  char pad[0xb0];
  BugPitCallee *obj;
};
struct BugPitList {
  BugPitNode *head;
  void FUN_006bd8f0(int a, float b, float c);
};

// FUNCTION: LEGOBATMAN 0x006bd8f0
void BugPitList::FUN_006bd8f0(int a, float b, float c) {
  for (BugPitNode *n = head; n; n = n->next) {
    n->obj->FUN_006b8ed0(a, b, c);
  }
}

// FUNCTION: LEGOBATMAN 0x006bd930
void BugPitDrawPos::DrawAt(void *sp, BugPitDrawOwner *owner) {
  Unk006b94c0Grid *g = owner->grid;
  int i = g->IndexOfPos((const AIVec *)this);
  AIBugPitCell32 *cell = (i >= 0 && i < g->cellCount) ? g->cells + i : 0;
  if (!cell || !(*(unsigned *)((char *)cell + 0x18) & (unsigned)this)) {
    BugPitDrawMtx mtx;
    NuMtxSetRotationY(&mtx, rot + 0x8000);
    mtx.m[12] = x;
    mtx.m[13] = y;
    mtx.m[14] = z;
    mtx.m[3] = 0.0f;
    mtx.m[7] = 0.0f;
    mtx.m[11] = 0.0f;
    mtx.m[15] = 1.0f;
    NuSpecialDrawAt(sp, &mtx);
  }
}

struct BugPitG0 : AIBugPitGrid32 {
  void FUN_006b90d0(int a);
};
struct BugPitUpdater {
  char pad0[0xb0];
  BugPitG0 *g0;
  AIBugPitGridProp *g1;
  BugPitProcNode **lists;
  char padbc[0xc8 - 0xbc];
  int count;
  char *specials;
  char padd0[0xec - 0xd0];
  float timer;
  int f0;
  int f4;
  char padf8[0x114 - 0xf8];
  int active;
  void FUN_006bd9c0(int a0, BugPitUpdater **pp, int a2, float a3, float a4);
  void FUN_006be420(BugPitDrawOwner **owner);
};
int NuSpecialExistsFn(void *sp);

// FUNCTION: LEGOBATMAN 0x006bd9c0
void BugPitUpdater::FUN_006bd9c0(int a0, BugPitUpdater **pp, int a2, float a3,
                                 float a4) {
  *pp = this;
  if (active) {
    float t = timer - a4;
    timer = t;
    if (t < 0.0f) {
      timer = 0.0f;
    }
    g1->Propagate(a3);
    g0->AdvanceCells();
    g0->FUN_006b90d0(a2);
  }
  for (int i = 0; i < count; i++) {
    if (!NuSpecialExistsFn(specials + i * 12)) {
      return;
    }
    if (active) {
      for (BugPitProcNode *n = lists[i]; n; n = n->next) {
        n->FUN_006bd2c0(*pp, a4, specials + i * 12);
      }
    }
  }
  *pp = 0;
}

struct BugPitFlowOwner {
  char pad0[0xb8];
  BugPitFlowNode **lists;
  float g[3];
  int count;
  char *specials;
  char padd0[0xf0 - 0xd0];
  int f0;
  int f4;
  char padf8[0x114 - 0xf8];
  int active;
  void FUN_006bdac0(int a0, BugPitFlowOwner **pp, float a2, float a3, float a4);
};

// FUNCTION: LEGOBATMAN 0x006bdac0
void BugPitFlowOwner::FUN_006bdac0(int a0, BugPitFlowOwner **pp, float a2,
                                   float a3, float a4) {
  *pp = this;
  float x = a3 * 3.0;
  for (int i = 0; i < count; i++) {
    int k = 0;
    for (BugPitFlowNode *n = lists[i]; n; n = n->next) {
      n->FUN_006bd510(*pp, x, specials + i * 12, g[k], a4);
      k++;
      if (k > 2)
        k = 0;
    }
  }
  g[0] = g[0] + x * a4;
  if (g[0] >= 8.0f)
    g[0] = 0.0f;
  g[1] = g[1] + x * a4;
  if (g[1] >= 8.0f)
    g[1] = 0.0f;
  g[2] = g[2] + x * a4;
  if (g[2] >= 8.0f)
    g[2] = 0.0f;
}

// 1/v, 0 for 0.
static __forceinline f32 BugPitInverse(f32 v) {
  if (v != 0.0f) {
    return 1.0f / v;
  }
  return 0.0f;
}

static __forceinline AIVec BugPitScaleXZ(const AIVec *a, f32 s) {
  AIVec r;
  r.x = a->x * s;
  r.z = a->z * s;
  return r;
}

// The grid's owned cell buffer; the destructor gives the constructors their
// unwind frame.
struct BugPitGridBuffer : AIBugPitBufferA {
  BugPitGridBuffer() {
    data = 0;
    owned = 1;
  }
  ~BugPitGridBuffer() { Free(); }
  void *Allocate(i32 bytes) {
    data = ((BugPitPoolAlloc *)g_memPool)
               ->Alloc(bytes, 1,
                       "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\ai\\"
                       "aisys\\AIBugPit.h",
                       0x23);
    size = bytes;
    return data;
  }
};

struct BugPitGrid48Init : AIBugPitGrid48 {
  BugPitGrid48Init(f32 cell, char clampFlag) {
    cellSize = cell;
    invCellSize = BugPitInverse(cell);
    clamp = clampFlag;
  }
};

struct BugPitGrid48Full : BugPitGrid48Init {
  BugPitGridBuffer buf;
  BugPitGrid48Full(f32 cell, const AIVec *a, const AIVec *b, char clampFlag);
  ~BugPitGrid48Full();
  u8 pad38[0x50 - 0x38];
  static void *operator new(unsigned int size) {
    return ((BugPitPoolAlloc *)g_memPool)
        ->Alloc(size, 1, "BugPitSplatterGrid", 0);
  }
  static void operator delete(void *) {}
};

// FUNCTION: LEGOBATMAN 0x006bdbf0
void __stdcall Unk_006bdbf0(i32 a, i32 b) {}

struct Unk006bdc00 {
  u8 pad0[0x4b0];
  int f4b0;
  void Update(int a0, BugPitUpdater *u, float a3, float a4);
};

// FUNCTION: LEGOBATMAN 0x006bdc00
void Unk006bdc00::Update(int a0, BugPitUpdater *u, float a3, float a4) {
  if (u->f4 && u->f0 && a0) {
    u->FUN_006bd9c0(a0, (BugPitUpdater **)this, (int)&f4b0, a3, a4);
  }
  u->active = 0;
}

struct Unk006bdc50 {
  void Update(int a0, BugPitFlowOwner *u, float a2, float a3, float a4);
};

// FUNCTION: LEGOBATMAN 0x006bdc50
void Unk006bdc50::Update(int a0, BugPitFlowOwner *u, float a2, float a3,
                         float a4) {
  if (u->f4 && u->f0 && a0) {
    u->FUN_006bdac0(a0, (BugPitFlowOwner **)this, a2, a3, a4);
  }
  u->active = 0;
}

// FUNCTION: LEGOBATMAN 0x006bdca0
BugPitGrid48Full::BugPitGrid48Full(f32 cell, const AIVec *a, const AIVec *b,
                                   char clampFlag)
    : BugPitGrid48Init(cell, clampFlag) {
  AIVec t = BugPitScaleXZ(a, invCellSize);
  f32 fx = BugPitFloor(t.x);
  f32 fz = BugPitFloor(t.z);
  f32 s = cellSize;
  originX = s * fx;
  originZ = s * fz;
  originY = 1.0f;
  t = BugPitScaleXZ(b, invCellSize);
  width = (int)(t.x + 1.0f - fx);
  height = (int)(t.z + 1.0f - fz);
  cellCount = height * width + (clamp == 0);
  cells = (AIBugPitCell48 *)buf.Allocate(cellCount * 0x30);
  memset(cells, 0, cellCount * 0x30);
}

// FUNCTION: LEGOBATMAN 0x006bde60
void AIBugPitOwnerA::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

struct BugPitGrid32Init : AIBugPitGrid32 {
  BugPitGrid32Init(f32 cell, char clampFlag) {
    cellSize = cell;
    invCellSize = BugPitInverse(cell);
    clamp = clampFlag;
  }
};

struct BugPitGrid32Full : BugPitGrid32Init {
  BugPitGridBuffer buf;
  BugPitGrid32Full(f32 cell, const AIVec *a, const AIVec *b, char clampFlag);
  ~BugPitGrid32Full();
  u8 pad38[0x50 - 0x38];
  static void *operator new(unsigned int size) {
    return ((BugPitPoolAlloc *)g_memPool)
        ->Alloc(size, 1, "BugPitDensityGrid", 0);
  }
  static void operator delete(void *) {}
};

// FUNCTION: LEGOBATMAN 0x006bde90
BugPitGrid32Full::BugPitGrid32Full(f32 cell, const AIVec *a, const AIVec *b,
                                   char clampFlag)
    : BugPitGrid32Init(cell, clampFlag) {
  AIVec t = BugPitScaleXZ(a, invCellSize);
  f32 fx = BugPitFloor(t.x);
  f32 fz = BugPitFloor(t.z);
  f32 s = cellSize;
  originX = s * fx;
  originZ = s * fz;
  originY = 1.0f;
  t = BugPitScaleXZ(b, invCellSize);
  width = (int)(t.x + 1.0f - fx);
  height = (int)(t.z + 1.0f - fz);
  cellCount = height * width + (clamp == 0);
  cells = (AIBugPitCell32 *)buf.Allocate(cellCount << 5);
  memset(cells, 0, cellCount << 5);
}

// FUNCTION: LEGOBATMAN 0x006be050
void AIBugPitOwnerB::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

// Script condition inits (saga aisys.cpp), reached through the condition
// keyword table.

AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name);

struct AIPathSysInit_s {
  u8 path_count; // 0x00
  u8 pad1[8 - 1];
  void *active_path; // 0x08
};

// FUNCTION: LEGOBATMAN 0x006b3ca0
void *Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3cc0
void *Condition_CurrentLocatorIsInit(AISYS_s *sys, char *arg,
                                     AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3ce0
void *Condition_InTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3d00
void *Condition_InLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  // 0x21c: the path system.
  AIPathSysInit_s *path_sys;
  if (sys != NULL &&
      (path_sys = *(AIPathSysInit_s **)((u8 *)sys + 0x21c)) != NULL &&
      path_sys->path_count != 0)
    return AIPathFindNode(sys, path_sys->active_path, arg);
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3d40
void *Condition_PlayerInLevelNodeInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script) {
  // 0x21c: the path system.
  AIPathSysInit_s *path_sys;
  if (sys != NULL &&
      (path_sys = *(AIPathSysInit_s **)((u8 *)sys + 0x21c)) != NULL &&
      path_sys->path_count != 0)
    return AIPathFindNode(sys, path_sys->active_path, arg);
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3d80
void *Condition_LevelNodeRangeInit(AISYS_s *sys, char *arg,
                                   AISCRIPT_s *script) {
  // 0x21c: the path system.
  AIPathSysInit_s *path_sys;
  if (sys != NULL &&
      (path_sys = *(AIPathSysInit_s **)((u8 *)sys + 0x21c)) != NULL &&
      path_sys->path_count != 0)
    return AIPathFindNode(sys, path_sys->active_path, arg);
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3dc0
void *Condition_PlayerInTriggerAreaInit(AISYS_s *sys, char *arg,
                                        AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3de0
void *Condition_BaddyInTriggerAreaInit(AISYS_s *sys, char *arg,
                                       AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3e00
void *Condition_GoodyInTriggerAreaInit(AISYS_s *sys, char *arg,
                                       AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3e20
void *Condition_OpponentInTriggerAreaInit(AISYS_s *sys, char *arg,
                                          AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3e40
void *Condition_OpponentToLocatorInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3e60
void *Condition_PlayerToLocatorInit(AISYS_s *sys, char *arg,
                                    AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3e80
i32 Action_FaceLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                       AIPACKET_s *packet, char **params, i32 param_count,
                       i32 first_time, f32 elapsed) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      packet->path_set != NULL && packet->path_node != NULL) {
    if (first_time != 0) {
      processor->action_data_3 = processor->locator;
      i32 index;
      for (index = 0; index < param_count; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) !=
                0) {
          continue;
        }
        char *value = NuStrIStr(params[index], "name");
        if (value != NULL) {
          ++index;
          char *name = value + NuStrLen("name") + 1;
          processor->action_data_3 = AIPathFindLocator(sys, name);
        }
      }
    }
    AILOCATOR_s *locator = (AILOCATOR_s *)processor->action_data_3;
    if (locator != NULL) {
      packet->look_target = &locator->position;
      return 1;
    }
    return 0;
  }
  return 1;
}

static void AiSysSetStateDebugee(AISCRIPTPROCESS_s *process) {
  g_unk00ad68e0 = process;
}

// FUNCTION: LEGOBATMAN 0x006b3f70
i32 Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 elapsed) {
  char *value;
  char buffer[64];
  i32 personal = 0;
  i32 indexed = 0;
  i32 random_count = 0;
  char *name = NULL;
  i32 index;

  if (packet == NULL || GTL_OWNER(packet) == NULL ||
      GTL_OWNER(packet)->objptr == NULL || packet->path_set == NULL ||
      packet->path_node == NULL || first_time == 0) {
    return 1;
  }

  processor->locator = NULL;
  for (index = 0; index < param_count; index++) {
    value = NuStrIStr(params[index], "name");
    if (value != NULL) {
      name = value + 5;
    } else if (NuStrIStr(params[index], "personal") != NULL) {
      personal = 1;
    } else if (NuStrIStr(params[index], "indexed") != NULL) {
      indexed = 1;
    } else {
      value = NuStrIStr(params[index], "random");
      if (value != NULL) {
        random_count = (i32)AIParamToFloatEx(
            packet, (AISCRIPTPROCESS_s *)packet, value + 7);
      }
    }
  }

  if (name != NULL) {
    if (indexed != 0 && GTL_OWNER(packet)->locator_name_index != -1) {
      sprintf(buffer, "%s_%d", name, GTL_OWNER(packet)->locator_name_index);
    } else if (personal != 0 && GTL_OWNER(packet)->character_data != NULL) {
      sprintf(buffer, "%s_%s", name, GTL_OWNER(packet)->character_data->name);
    } else if (random_count != 0) {
      sprintf(buffer, "%s_%d", name, NuRand(NULL) % random_count);
    } else {
      sprintf(buffer, name);
    }
    processor->locator = AIPathFindLocator(sys, buffer);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b48a0
i32 Action_NotifyStateChange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  i32 enabled = 1;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      enabled = 0;
  }
  if (enabled)
    AiSysSetStateDebugee(process);
  else
    AiSysSetStateDebugee(NULL);
  return 1;
}

// 0xb5 bits 0-1: if/else state of the process.
struct AIIfStateB_s {
  u8 state : 2;
};

#define IF_STATE(process) (((AIIfStateB_s *)((u8 *)(process) + 0xb5))->state)

// FUNCTION: LEGOBATMAN 0x006b4910
i32 Action_If(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
              char **args, int argc, int flags, f32 time) {
  if (ConditionsParseLineRunTime(sys, packet, process, args, 0) != 0)
    IF_STATE(process) = 0;
  else
    IF_STATE(process) = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b4960
i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time) {
  if (IF_STATE(process) == 1) {
    if (ConditionsParseLineRunTime(sys, packet, process, args, 0) != 0) {
      IF_STATE(process) = 0;
      return 1;
    }
    IF_STATE(process) = 1;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b49c0
i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time) {
  if (IF_STATE(process) == 0) {
    if (ConditionsParseLineRunTime(sys, packet, process, args, 0) != 0)
      IF_STATE(process) = 0;
    else
      IF_STATE(process) = 1;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b4a20
i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char **args, int argc, int flags, f32 time) {
  if (IF_STATE(process) != 0 && IF_STATE(process) != 2)
    return Action_If(sys, process, packet, args, argc, flags, time);
  IF_STATE(process) = 2;
  return 1;
}

i32 FUN_006a5c40(AISYS_s *sys, char *name);

struct Unk6b4d00Sys {
  char pad0[0x10];
  VARIPTR buffer;
  VARIPTR end;
  VARIPTR start;
  char *script_names[0x83];
  NULISTHDR scripts;
};

// FUNCTION: LEGOBATMAN 0x006b4a80
void Unk_006b4a80(Unk6b4d00Sys *sys, i32 index, char *path) {
  char names[128][24];
  char filepath[0x80];
  struct {
    char head[0x10]; // purpose unknown; FUN_006a5e30 has the same 16 bytes
    char text[0x98];
  } message;
  i32 count = 0;
  i32 i;
  i32 file;
  char *dir = path;

  while (sys->script_names[count] != 0) {
    NuStrCpy(names[count], sys->script_names[count]);
    count++;
  }
  sys->buffer = sys->start;

  sprintf(filepath, "%s\\new_scripts.txt", dir);
  file = NuFileOpen(filepath, 0);
  if (file != 0) {
    i32 base_count = count;
    i32 line = count;
    NUFPAR *parser = NuFParOpen(file);
    if (parser != 0) {
      while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrLen(parser->word_buf) > 15u) {
          AIDebugUnk006a10a0(message.text);
        }
        for (i = 0; i < base_count; i++) {
          if (NuStrCmp(parser->word_buf, names[i]) == 0) {
            goto next_line;
          }
        }
        if (line == index - 1) {
          NuStrCpy(names[count], parser->word_buf);
          count++;
        }
        line++;
      next_line:;
      }
      NuFParClose(parser);
    }
    NuFileClose(file);

    for (i32 j = 0; j < count; j++) {
      NuStrCat(names[j], ".scp");
      void *list = FUN_006a5c40((AISYS_s *)sys, names[j]) == 1
                       ? (void *)&sys->scripts
                       : (void *)&global_aiscripts;
      char *script =
          AIScriptLoadPakFile(0, dir, names[j], &sys->buffer, &sys->end);
      *(i16 *)(script + 0xc) = 0;
      NuListAppend((NULISTHDR *)list, (NULISTLNK *)script);
      sys->script_names[j] = *(char **)(script + 8);
    }

    i32 done;
    do {
      done = 1;
      for (NULISTLNK *script = (NULISTLNK *)NuListGetHead(&sys->scripts);
           script != 0; script = NuListGetNext(&sys->scripts, script)) {
        if (AIScriptBuildDerivedScript((LAPNode *)script, &sys->buffer,
                                       &sys->end, (LAPSys *)sys) == 0) {
          done = 0;
        }
      }
    } while (done == 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006b4d00
void Unk_006b4d00(Unk6b4d00Sys *sys, char *path) {
  char names[128][24];
  char filepath[0x80];
  struct {
    char head[0x10]; // purpose unknown, as in Unk_006b4a80
    char text[0x98];
  } message;
  i32 count = 0;
  i32 i;
  i32 file;

  while (sys->script_names[count] != 0) {
    NuStrCpy(names[count], sys->script_names[count]);
    count++;
  }
  sys->buffer = sys->start;

  sprintf(filepath, "%s\\new_scripts.txt", path);
  file = NuFileOpen(filepath, 0);
  if (file != 0) {
    i32 base_count = count;
    NUFPAR *parser = NuFParOpen(file);
    if (parser != 0) {
      while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrLen(parser->word_buf) > 15u) {
          AIDebugUnk006a10a0(message.text);
        }
        for (i = 0; i < base_count; i++) {
          if (NuStrCmp(parser->word_buf, names[i]) == 0) {
            goto next_line;
          }
        }
        NuStrCpy(names[count], parser->word_buf);
        count++;
      next_line:;
      }
      NuFParClose(parser);
    }
    NuFileClose(file);

    for (i32 j = 0; j < count; j++) {
      NuStrCat(names[j], ".scp");
      void *list = FUN_006a5c40((AISYS_s *)sys, names[j]) == 1
                       ? (void *)&sys->scripts
                       : (void *)&global_aiscripts;
      char *script =
          AIScriptLoadPakFile(0, path, names[j], &sys->buffer, &sys->end);
      *(i16 *)(script + 0xc) = 0;
      NuListAppend((NULISTHDR *)list, (NULISTLNK *)script);
      sys->script_names[j] = *(char **)(script + 8);
    }

    i32 done;
    do {
      done = 1;
      for (NULISTLNK *script = (NULISTLNK *)NuListGetHead(&sys->scripts);
           script != 0; script = NuListGetNext(&sys->scripts, script)) {
        if (AIScriptBuildDerivedScript((LAPNode *)script, &sys->buffer,
                                       &sys->end, (LAPSys *)sys) == 0) {
          done = 0;
        }
      }
    } while (done == 0);
  }
}

struct Unk006be150 {
  char pad0[4];
  struct Inner {
    void FUN_006bd8f0(i32 a, f32 b, f32 c);
  } inner;
  void FUN_006be150(i32 a, f32 b, f32 c);
};

// FUNCTION: LEGOBATMAN 0x006be150
void Unk006be150::FUN_006be150(i32 a, f32 b, f32 c) {
  inner.FUN_006bd8f0(a, b, c);
}

// GLOBAL: LEGOBATMAN 0x00854398
// GLOBAL: LEGOBATMAN 0x008543a4
struct BugPitData {
  BugPitData *next;
  BugPitData *prev;
  u8 pad8[0x10 - 8];
  Unk6b15b0 spline;
  u8 pad_a0[0xb0 - 0x10 - sizeof(Unk6b15b0)];
  BugPitGrid32Full *density;
  BugPitGrid48Full *splatter;
  void **cells;
  f32 f_bc;
  f32 f_c0;
  f32 f_c4;
  i32 cellCount;
  void *aux;
  f32 v[4];
  i32 failed;
  i32 placed;
  i32 rejected;
  f32 tolerance;
  i32 ready;
  u8 padf4[0xf8 - 0xf4];
  f32 level;
  i32 f_fc;
  f32 f_100;
  f32 f_104;
  f32 f_108;
  f32 f_10c;
  f32 f_110;
  i32 f_114;

  void Init(struct biospline_s *spline, f32 densityCell, f32 splatterCell,
            char *names, i32 a18, f32 a1c, f32 a20, f32 level, f32 a28, f32 a2c,
            f32 a30, i32 noLevel, struct nugscn_s **scenes, i32 a3c, i32 a40);
  void InitCreepyCrawlies(struct biospline_s *spline, char *names,
                          struct nugscn_s **scenes, i32 count);
};

struct BugPitDensityGrid : BugPitGrid32Full {
  BugPitDensityGrid(f32 cell, const AIVec *a, const AIVec *b, char clampFlag);
};
struct BugPitSplatterGrid : BugPitGrid48Full {
  BugPitSplatterGrid(f32 cell, const AIVec *a, const AIVec *b, char clampFlag);
};

// FUNCTION: LEGOBATMAN 0x006be080
BugPitSplatterGrid::BugPitSplatterGrid(f32 cell, const AIVec *a, const AIVec *b,
                                       char clampFlag)
    : BugPitGrid48Full(cell, a, b, clampFlag) {}

// FUNCTION: LEGOBATMAN 0x006be0b0
BugPitDensityGrid::BugPitDensityGrid(f32 cell, const AIVec *a, const AIVec *b,
                                     char clampFlag)
    : BugPitGrid32Full(cell, a, b, clampFlag) {}

// FUNCTION: LEGOBATMAN 0x006be180
void BugPitData::Init(struct biospline_s *sp, f32 densityCell, f32 splatterCell,
                      char *names, i32 a18, f32 a1c, f32 a20, f32 lvl, f32 a28,
                      f32 a2c, f32 a30, i32 noLevel, struct nugscn_s **scenes,
                      i32 a3c, i32 a40) {
  ready = 0;
  if (sp == 0) {
    return;
  }
  f32 *s = (f32 *)sp;
  level = s[9];
  if (lvl != -1000.0) {
    AIVec origin;
    origin.x = s[8] + 0.0f;
    origin.y = s[9] + 1.0;
    origin.z = 0.0f + s[10];
    AIVec dir;
    dir.x = 0.0f;
    dir.y = -1.0f;
    dir.z = 0.0f;
    BugPitV3 d2 = *(BugPitV3 *)&dir;
    BugPitV3 o2 = *(BugPitV3 *)&origin;
    BugPitV3 r;
    if (NewRayCast(&o2, &d2, 4.0f, 0)) {
      NuVecAdd(&r, &o2, &d2);
      level = r.y + lvl;
    }
  }
  v[0] = s[8];
  v[1] = s[9];
  v[2] = s[10];
  v[3] = s[11];
  v[1] = level;
  tolerance = 2.0f;
  spline = *(Unk6b15b0 *)sp;
  f_108 = a28 * a28;
  f_fc = a18;
  f_10c = a2c;
  f_110 = a30;
  f_100 = a1c;
  f_104 = a20;
  density =
      new BugPitDensityGrid(densityCell, (AIVec *)sp, (AIVec *)(s + 4), 1);
  if (density == 0) {
    return;
  }
  ((BugPitInitObj *)this)->FUN_006bd840(a40);
  splatter =
      new BugPitSplatterGrid(splatterCell, (AIVec *)sp, (AIVec *)(s + 4), 1);
  if (splatter == 0) {
    return;
  }
  f32 h;
  if (noLevel) {
    h = -1000.0f;
  } else {
    h = lvl;
  }
  ((BugPitInitObj48 *)this)->FUN_006bd6c0(h);
  InitCreepyCrawlies(sp, names, scenes, a3c);
  f_114 = 0;
  ready = 1;
}

struct BugPitCrawly {
  f32 x;
  f32 y;
  f32 z;
  f32 range;
  f32 px;
  f32 pz;
  u8 pad18[2];
  u16 w1a;
  BugPitCrawly *next;
};

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

static __forceinline i32 BugPitBoxHas(Unk6b15b0 *box, AIVec *p) {
  if (p->x > box->f[0] && p->x < box->f[4] && p->y > box->f[1] &&
      p->y < box->f[5] && p->z > box->f[2] && p->z < box->f[6]) {
    return FUN_006b00e0((BugPitPoly4 *)box->d[0], box->b, (BugPitLerpVec *)p);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006b1220
void BugPitData::InitCreepyCrawlies(struct biospline_s *sp, char *name,
                                    struct nugscn_s **scenes, i32 count) {
  cellCount = count;
  aux = ((BugPitPoolAlloc *)g_memPool)
            ->Alloc(count * 12, 1,
                    "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\ai\\"
                    "aisys\\AIBugPit.cpp",
                    0x1da);
  for (i32 i = 0; i < cellCount; i++) {
    NuSpecialFind(scenes[i], (struct nuhspecial_s *)((char *)aux + i * 12),
                  name, 0);
  }
  i32 idx = 0;
  failed = 0;
  placed = 0;
  rejected = 0;
  cells = 0;
  Unk6b15b0 *box = &spline;
  if (box) {
    cells = (void **)((BugPitPoolAlloc *)g_memPool)
                ->Alloc(cellCount * 4, 1,
                        "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\"
                        "ai\\aisys\\AIBugPit.cpp",
                        0x1f2);
    for (i32 j = 0; j < density->height; j++) {
      AIVec mn;
      AIVec mx;
      mn.z = j * density->cellSize + density->originZ;
      mx.z = (j + 1) * density->cellSize + density->originZ;
      for (i32 k = 0; k < density->width; k++) {
        mn.x = k * density->cellSize + density->originX;
        mx.x = (k + 1) * density->cellSize + density->originX;
        for (i32 m = 0; m < f_fc; m++) {
          f32 pz = NuRandFloat() * (f32)((mx.z - mn.z) + (f64)0.1f) + mn.z;
          if (pz < mn.z) {
            pz = mn.z;
          }
          if (pz > mx.z) {
            pz = mx.z;
          }
          f32 px = NuRandFloat() * (f32)((mx.x - mn.x) + (f64)0.1f) + mn.x;
          if (px < mn.x) {
            px = mn.x;
          }
          if (px > mx.x) {
            px = mx.x;
          }
          AIVec p;
          p.w = 1.0f;
          p.x = px;
          p.y = level;
          p.z = pz;
          if (BugPitBoxHas(box, &p)) {
            BugPitCrawly *c = (BugPitCrawly *)((BugPitPoolAlloc *)g_memPool)
                                  ->Alloc(0x20, 1, "CreepyCrawly", 0);
            if (c) {
              c->w1a = 0;
              c->x = px;
              idx++;
              c->y = p.y;
              c->z = pz;
              c->px = px;
              c->pz = pz;
              c->range = 3.4028234e38f;
              c->next = (BugPitCrawly *)cells[idx - 1];
              cells[idx - 1] = c;
              placed++;
              if (idx >= cellCount) {
                idx = 0;
              }
            } else {
              failed++;
            }
          } else {
            rejected++;
          }
        }
      }
    }
    if (failed != 0) {
      AIDebugUnk006a10b0();
    }
  }
}

int NuStrNICmp(const char *a, const char *b, int n);

// GLOBAL: LEGOBATMAN 0x00ad52ce
extern u8 g_bugPitParseSkip;

// List of BugPitData nodes (head/tail/count at 4/8/0xc) with the node pool
// embedded at 0x1c.
struct BugPitDataList {
  u8 pad0[4];
  BugPitData *head;
  BugPitData *tail;
  i32 count;
  u8 pad10[0x1c - 0x10];

  void SpecialParse(struct biospline_s *spline, void *unused, i32 argc,
                    char **argv, void *&out, void *mtx,
                    struct nugscn_s **scenes, i32 a8);
  void DestroyNode(struct BugPitRawBlock *&blk, BugPitData *&node);
  void SpecialParseOne(struct biospline_s *spline, void *unused, i32 argc,
                       char **argv, void *&out, void *mtx,
                       struct nugscn_s *scene);
};

// FUNCTION: LEGOBATMAN 0x006be420
void BugPitUpdater::FUN_006be420(BugPitDrawOwner **owner) {
  for (int i = 0; i < count; i++) {
    if (NuSpecialExistsFn(specials + i * 12)) {
      for (BugPitProcNode *n = lists[i]; n; n = n->next) {
        ((BugPitDrawPos *)n)->DrawAt(specials + i * 12, *owner);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006be490
void BugPitDataList::SpecialParse(struct biospline_s *spline, void *unused,
                                  i32 argc, char **argv, void *&out, void *mtx,
                                  struct nugscn_s **scenes, i32 a8) {
  BugPitData *node = (BugPitData *)((BugPitPoolAlloc *)((char *)this + 0x1c))
                         ->Alloc(0x120, 1,
                                 "c:\\tt\\legobatman1_clean\\batman_resub2\\"
                                 "gameapi\\ai\\aisys\\AIBugPit.cpp",
                                 0x38a);
  out = node;
  node->f_bc = 0.0f;
  node->f_c0 = 1.0f;
  node->next = 0;
  node->f_c4 = 2.0f;
  node->prev = tail;
  if (tail) {
    tail->next = node;
  }
  BugPitData *oldHead = head;
  tail = node;
  if (oldHead == 0) {
    head = node;
  }
  count++;
  node->ready = 0;
  if (g_bugPitParseSkip) {
    return;
  }
  f32 spread = 0.1f;
  f32 scale = 0.75f;
  i32 density = 25;
  char *name = "Roach";
  f32 terrainOffset = -1000.0f;
  i32 flat = 0;
  i32 clip = 0;
  f32 activeDist = 0.0f;
  f32 zMin = -1000.0f;
  f32 zMax = -1000.0f;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrNICmp("Bug=", argv[i], -1) == 0) {
      name = argv[i] + 4;
    } else if (NuStrNICmp("Density=", argv[i], -1) == 0) {
      density = NuAToI(argv[i] + 8);
    } else if (NuStrNICmp("Scale=", argv[i], -1) == 0) {
      scale = NuAToF(argv[i] + 6);
    } else if (NuStrNICmp("SpreadScale=", argv[i], -1) == 0) {
      spread = NuAToF(argv[i] + 12);
    } else if (NuStrNICmp("TerrainOffset=", argv[i], -1) == 0) {
      terrainOffset = NuAToF(argv[i] + 14);
    } else if (NuStrNICmp("TerrainFlat", argv[i], -1) == 0) {
      flat = 1;
    } else if (NuStrNICmp("DistanceClipping", argv[i], -1) == 0) {
      clip = 1;
    } else if (NuStrNICmp("ActiveDist=", argv[i], -1) == 0) {
      activeDist = NuAToF(argv[i] + 11);
    } else if (NuStrNICmp("ActiveZMin=", argv[i], -1) == 0) {
      zMin = NuAToF(argv[i] + 11);
    } else if (NuStrNICmp("ActiveZMax=", argv[i], -1) == 0) {
      zMax = NuAToF(argv[i] + 11);
    }
  }
  node->Init(spline, 1.0f, 0.5f, name, density, scale, spread, terrainOffset,
             activeDist, zMin, zMax, flat, scenes, a8, clip);
}

struct Unk006be0e0Proc {
  void *base_script;
  void *script;
  char pad8[0x64 - 8];
  i32 active_ref_count;
};
AISTATE *AIStateFind(char *name, AISCRIPT *script);
void AIScriptProcessorInit(void *, void *, void *, void *, void *, void *, i32,
                           void *, void *);
void FUN_006b9720(Unk006be0e0Proc *self, void *state);

// FUNCTION: LEGOBATMAN 0x006be0e0
i32 AIScriptSetBaseScriptStateByName(Unk006be0e0Proc *processor, char *name) {
  void *state;
  if (name == NULL || processor == NULL || processor->script == NULL) {
    return 0;
  }
  state = AIStateFind(name, processor->base_script);
  if (state == NULL) {
    return 0;
  }
  if (processor->script == processor->base_script) {
    FUN_006b9720(processor, state);
    return 1;
  }
  AIScriptProcessorInit(NULL, NULL, processor, NULL, NULL, NULL, 0,
                        processor->base_script, state);
  processor->active_ref_count = 0;
  return 1;
}

struct AIBugPitOwnerC {
  unsigned char pad[0x2c];
  void *data;
  int size;
  unsigned char owned;
  void Release();
};

// FUNCTION: LEGOBATMAN 0x006be780
void AIBugPitOwnerC::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

struct AIBugPitOwnerD {
  unsigned char pad[0x2c];
  void *data;
  int size;
  unsigned char owned;
  void Release();
};

// FUNCTION: LEGOBATMAN 0x006be7b0
void AIBugPitOwnerD::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006be7e0
void BugPitDataList::SpecialParseOne(struct biospline_s *spline, void *unused,
                                     i32 argc, char **argv, void *&out,
                                     void *mtx, struct nugscn_s *scene) {
  struct nugscn_s *scenes[1] = {scene};
  SpecialParse(spline, unused, argc, argv, out, mtx, scenes, 1);
}

// Size-bucketed free-list pool (0x20-byte buckets) behind g_memPool.
struct BugPitFreePool {
  i32 total;
  i32 maxSize;
  u8 pad8[4];
  i32 counts[0x93];
  void *lists[0x8b];

  i32 Overflow(void *p, i32 size);
  void Reset(i32 a);

  // Free() of one 0x120-byte BugPitData: bucket 8.
  __forceinline void DeleteData(void *p) {
    if (!p) {
      return;
    }
    ((ChainOwner *)this)->Unlink((char *)p, 0x120);
    void **head = &lists[8];
    *(void **)p = *head;
    *head = p;
    total++;
    counts[8]++;
  }

  __forceinline void Free(void *p, i32 n) {
    if (!p) {
      return;
    }
    i32 rounded = ((((n - 1) > 0 ? n - 1 : 0) / 32) + 1) * 32;
    i32 bucket = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
    ((ChainOwner *)this)->Unlink((char *)p, rounded);
    if (bucket < 0x8b) {
      *(void **)p = lists[bucket];
      lists[bucket] = p;
      total++;
      counts[bucket]++;
    } else {
      i32 r = Overflow(p, rounded);
      if (r > maxSize) {
        maxSize = r;
      }
    }
  }

  // Free() of one 0x60-byte node: bucket 2.
  __forceinline void DeleteNode(void *p) {
    if (!p) {
      return;
    }
    ((ChainOwner *)this)->Unlink((char *)p, 0x60);
    void **head = &lists[2];
    *(void **)p = *head;
    *head = p;
    total++;
    counts[2]++;
  }
};

struct Unk006be820Buf {
  void *data;
  int size;
  unsigned char owned;
  __forceinline void Release() {
    if (owned) {
      g_memPool->Free(data, size, 0);
      data = 0;
    }
  }
};

struct Unk006be820 {
  void *next;
  char pad4[0x28];
  Unk006be820Buf buf;
  __declspec(noinline) void *Destroy(unsigned int flags);
};

// FUNCTION: LEGOBATMAN 0x006be820
void *Unk006be820::Destroy(unsigned int flags) {
  buf.Release();
  if (flags & 1) {
    ((BugPitFreePool *)g_memPool)->DeleteNode(this);
  }
  return this;
}

struct Unk006be880 {
  void *next;
  char pad4[0x28];
  Unk006be820Buf buf;
  __declspec(noinline) void *Destroy(unsigned int flags);
};

struct BugPitRawBlock {
  u8 pad0[0x30];
  i32 size;
};

// FUNCTION: LEGOBATMAN 0x006be8e0
void BugPitDataList::DestroyNode(BugPitRawBlock *&blk, BugPitData *&node) {
  GMemPool *saved = g_memPool;
  BugPitFreePool *pool = (BugPitFreePool *)((char *)this + 0x1c);
  g_memPool = (GMemPool *)pool;
  BugPitData *n = node;
  if (node) {
    if (n->next) {
      n->next->prev = n->prev;
    } else {
      tail = n->prev;
    }
    if (n->prev) {
      n->prev->next = n->next;
    } else {
      head = n->next;
    }
    n->next = 0;
    n->prev = 0;
    count--;
    if (n->splatter) {
      ((Unk006be820 *)n->splatter)->Destroy(1);
    }
    if (n->density) {
      ((Unk006be880 *)n->density)->Destroy(1);
    }
    for (i32 i = 0; i < n->cellCount; i++) {
      char *c = (char *)n->cells[i];
      if (c) {
        do {
          char *nxt = *(char **)(c + 0x1c);
          ((BugPitFreePool *)g_memPool)->Free(c, 0x20);
          c = nxt;
        } while (c);
      }
      n->cells[i] = 0;
    }
    i32 cnt = n->cellCount;
    pool->Free(n->cells, cnt * 4);
    pool->Free(n->aux, cnt * 12);
    pool->DeleteData(node);
    node = 0;
  }
  if (blk) {
    pool->Free(blk, blk->size);
    blk = 0;
    pool->Reset(0);
  }
  g_memPool = saved;
}

// FUNCTION: LEGOBATMAN 0x006be880
void *Unk006be880::Destroy(unsigned int flags) {
  buf.Release();
  if (flags & 1) {
    ((BugPitFreePool *)g_memPool)->DeleteNode(this);
  }
  return this;
}

// FUNCTION: LEGOBATMAN 0x006bec10
void Unk_006bec10(void) {}

// FUNCTION: LEGOBATMAN 0x006bec20
void Unk_006bec20(void) {}
