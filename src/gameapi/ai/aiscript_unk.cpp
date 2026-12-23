// gameapi/ai/aiscript_unk.cpp: placed by tools/new.py; file name unproven.
// from saga gameapi/ai/aisys/aiscript.cpp

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/nustring.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "../../nu2api/nufile/nufpar.h"
#include "../../nu2api/numath/nufloat.h"
#include "../../nu2api/numath/nurand.h"
#include "../../nu2api/numath/nutrig.h"
#include "ai_types.h"
#include "aisys_unk.h"

struct AICHARMODEL_s {
  i16 model_id;
};

// Per-creature defaults (0xa8 bytes), indexed by AIPACKET_s::origin_index.

struct AISYS_s {
  u8 pad0[0x224];
  AICREATURE_s *creatures; // 0x224
  NULISTHDR scripts;       // 0x228
};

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
  NULISTLNK list_node; // 0x00
  u32 pad8[3];
  char *arg; // 0x14
  u32 pad18[2];
  char *next_state_name; // 0x20
  u32 pad24[2];
} AICONDITION;

extern "C" void NuListAppendUnk006d40f0(NULISTHDR *list, NULISTLNK *node);
void NuMemCpy(unsigned char *dst, unsigned char *src, int n);

// Lone `ret`s in the shipped build (debug reports compiled out). Static and
// empty: calls vanish until one passes a pointer (xConst), then stay.
static void AIDebugUnk006a10a0(...) {}
static void AIDebugUnk006a10b0(...) {}
static void AIDebugUnk006a10c0(...) {}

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
extern VARIPTR *load_buff;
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

struct AIConditionEntryView {
  char *name;
  u8 pad4[8];
};
// GLOBAL: LEGOBATMAN 0x00ad4500
extern AIConditionEntryView *ai_script_conditions;
// GLOBAL: LEGOBATMAN 0x0099dd28
extern AIConditionEntryView ai_builtin_conditions[];

// Stand-in for 0x006a1830 (lives in aistate_unk.cpp): gives FUN_006a1d90 its
// register convention.
static AIConditionEntryView *AIConditionFind(char *name) {
  AIConditionEntryView *c;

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

struct AIParseCondition {
  NULISTLNK list_node;
  f32 value;                        // 0x08
  u8 comparison;                    // 0x0c
  i8 param_index;                   // 0x0d
  u16 flags;                        // 0x0e
  char *expression;                 // 0x10
  char *argument;                   // 0x14
  i32 initialized_argument;         // 0x18
  AIConditionEntryView *definition; // 0x1c
  u8 pad20[8];
  void *parameter_condition; // 0x28
};

// FUNCTION: LEGOBATMAN 0x006a1d90
static void FUN_006a1d90(NUFPAR *parser_, i32 *complex_idx) {
  Unk6a1c90Parser *parser = (Unk6a1c90Parser *)parser_;
  AIConditionEntryView *definition;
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

// Keeps FUN_006a1d90 alive and static until its caller (0x006b2aa0) is in this
// file.
void Unk_InlineUser_006a1d90(NUFPAR **parsers, i32 *complex_idx) {
  FUN_006a1d90(parsers[0], complex_idx);
  FUN_006a1d90(parsers[1], complex_idx);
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

// Keeps AIScriptOpenParser alive and static until its caller (0x006b3020) is in
// this file.
NUFPAR *Unk_InlineUser_006a21a0(void *pak, char *filename, char *path,
                                VARIPTR *buffer, VARIPTR *end) {
  return AIScriptOpenParser(pak, filename, path, buffer, end);
}

i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParInterpretWord(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);
void NuListInsert(NULISTHDR *list, NULISTLNK *node);
void NuListAppend(NULISTHDR *list, NULISTLNK *node);
// GLOBAL: LEGOBATMAN 0x0099dcb8
extern char g_unk0099dcb8[];
// GLOBAL: LEGOBATMAN 0x00ad4508
extern char *g_unk00ad4508;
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
  g_unk00ad4508 = (char *)&state->ref_scripts;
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
static void AIScriptLoadBody(VARIPTR *buff, VARIPTR *endbuff, NUFPAR *parser,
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
      g_unk00ad4508 = cur;
      NuFParInterpretWord(parser);
    } while (NuFParGetLine(parser) != 0);
  }
  load_buff = NULL;
  load_endbuff = NULL;
  load_aiscript = NULL;
  g_unk00ad4508 = NULL;
}

// Keeps AIScriptLoadBody alive and static until its caller (0x006b3020) is in
// this file.
void Unk_InlineUser_006a2540(VARIPTR *buff, VARIPTR **endbuff, NUFPAR **parsers,
                             AISCRIPT **scripts) {
  AIScriptLoadBody(buff, *endbuff, parsers[0], scripts[0]);
  AIScriptLoadBody(buff, *endbuff, parsers[1], scripts[1]);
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

#include <stdlib.h>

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
