// batman/unk_00431950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"

// FUNCTION: LEGOBATMAN 0x00431950
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00431a10
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00431a30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00431950(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Get4_00431a60 {
  int pad0;
  int v;
  int Get();
};

// FUNCTION: LEGOBATMAN 0x00431a60
int Get4_00431a60::Get() { return v; }

struct EpisodeCheckGame {
  char pad0[0x7bd4];
  u16 v;
  u8 gold_bricks; // 0x7bd6
  char pad1[0x7be1 - 0x7bd7];
  u8 flag;
};
extern EpisodeCheckGame *g_unk009c59cc;

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern i32 GAMEDEMO;
struct Unk431ac0Ctr {
  i32 i;
  f32 f;
  f32 g;
};

// GLOBAL: LEGOBATMAN 0x00acad30
extern u8 g_unk00acad30[];

// FUNCTION: LEGOBATMAN 0x00431a70
u8 *Unk_00431a70(void) { return g_unk00acad30; }

extern "C" void *memset(void *dst, int c, unsigned int n);
struct ADAPTIVEDIFFICULTY {
  i32 level;
  f32 accumulator;
  f32 time_elapsed;
};
// GLOBAL: LEGOBATMAN 0x009c59d4
extern ADAPTIVEDIFFICULTY adaptivedifficulty;

// FUNCTION: LEGOBATMAN 0x00431a80
void AdaptiveDifficultyReset(void) {
  memset(&adaptivedifficulty, 0, sizeof(adaptivedifficulty));
  adaptivedifficulty.level = 0;
  adaptivedifficulty.accumulator = 0.5f;
  adaptivedifficulty.time_elapsed = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00431ac0
f32 FUN_00431ac0(Unk431ac0Ctr *c, f32 delta) {
  if (c) {
    if (Cheat_IsOn(&g_unk00937260) && BonusArea == 0 && GAMEDEMO == 0) {
      f32 v = delta + c->f;
      c->f = v;
      if (v >= 1.0f) {
        if (c->i < 4) {
          c->i++;
          c->f = 0.5f;
          c->g = 0.0f;
        }
      } else if (v <= 0.0f) {
        if (c->i > -4) {
          c->i--;
          c->f = 0.5f;
          c->g = 0.0f;
        }
      }
    }
    return c->f;
  }
  return 0.0f;
}

extern f32 g_unk0093a4a8;
extern f32 g_unk0093a4a4;
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00431b90
f32 FUN_00431b90(Unk431ac0Ctr *c) {
  if (c != 0) {
    if (Cheat_IsOn(&g_unk00937260) && BonusArea == 0 && GAMEDEMO == 0) {
      i32 inc;
      if (c->f < 1.0f && c->f > 1.0f - g_unk0093a4a8) {
        inc = 1;
      } else {
        inc = 0;
        if (!(c->f > 0.0f && c->f < g_unk0093a4a8 + 0.0)) {
          return c->f;
        }
      }
      c->g += FRAMETIME;
      if (c->g >= g_unk0093a4a4) {
        c->f = 0.5f;
        if (inc) {
          c->i += 1;
        } else {
          c->i += -1;
        }
        c->g = 0.0f;
      }
    }
    return c->f;
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00431cb0
void *FUN_00431cb0(char **p) {
  char *a = (char *)(((u32)*p + 0xf) & ~0xf);
  *p = a + 0x7e18;
  return a;
}

extern u8 *g_unk009c59e0;
extern u8 *g_unk009c59d0;

// FUNCTION: LEGOBATMAN 0x00431cd0
void Unk_00431cd0(char **p) {
  char *a = (char *)(((u32)*p + 0xf) & ~0xf);
  *p = a + 0x7e18;
  g_unk009c59cc = (EpisodeCheckGame *)a;
  a = (char *)(((u32)*p + 0xf) & ~0xf);
  *p = a + 0x7e18;
  g_unk009c59e0 = (u8 *)a;
  g_unk009c59d0 = (u8 *)g_unk009c59cc + 0x7be8;
}

struct Unk431d20Options {
  u8 rumble_player1;
  u8 rumble_player2;
  u8 dolby_surround : 1;
  u8 flag2_1 : 1;
  u8 flag2_rest : 6;
  u8 pad3;
  u8 sound_volume;
  u8 music_volume;
  u8 master_volume;
  u8 music_enabled;
  u8 option_0008;
  u8 option_0009;
  u8 pada[2];
  u8 widescreen;
  u8 brightness;
};

i32 NuVideoGetAspect(void);

// FUNCTION: LEGOBATMAN 0x00431d20
static void InitOptionsSaveDefaults_00431d20(Unk431d20Options *options) {
  i32 aspect = NuVideoGetAspect();

  options->rumble_player1 = 0;
  options->rumble_player2 = 0;
  options->dolby_surround = 0;
  options->flag2_1 = 0;
  options->music_volume = 10;
  options->sound_volume = 10;
  options->option_0008 = 0;
  options->option_0009 = 0;
  options->master_volume = 10;
  options->music_enabled = 1;
  if (aspect == 0 || aspect == 3) {
    options->widescreen = 0;
  } else {
    options->widescreen = 1;
  }
  options->brightness = 10;
}

// Keeps InitOptionsSaveDefaults_00431d20 alive and static until its caller is
// in this file.
void Unk_InlineUser_00431d20(Unk431d20Options *a, Unk431d20Options *b) {
  InitOptionsSaveDefaults_00431d20(a);
  InitOptionsSaveDefaults_00431d20(b);
}

// FUNCTION: LEGOBATMAN 0x00431d70
i32 GetGameU16_00431d70() { return g_unk009c59cc->v; }

struct AnimSfxObj {
  char pad0[0x50];
  void *model;
  char pad1[0x80 - 0x54];
  char position[0x9d0 - 0x80];
  i16 anim;
};
u32 AnimFlags(void *model, i32 animation);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

struct CHEAT_s;
struct Unk432380Obj {
  char pad0[0x24c];
  u8 b24c;
};
// GLOBAL: LEGOBATMAN 0x009370c0
extern CHEAT_s g_unk009370c0;
// GLOBAL: LEGOBATMAN 0x00941774
extern i16 g_unk00941774;
// GLOBAL: LEGOBATMAN 0x00941784
extern i16 g_unk00941784;
// GLOBAL: LEGOBATMAN 0x009417a4
extern i16 g_unk009417a4;
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_00426f80(Unk432380Obj *obj);

extern i32 g_unk00a96070;
extern f32 g_unk00a95fe0, g_unk00a95fe4;
// GLOBAL: LEGOBATMAN 0x00a958a0
extern u32 g_unk00a958a0; // permanent buffer cursor
// GLOBAL: LEGOBATMAN 0x009c59e0
extern u8 *g_unk009c59e0;
extern u8 *g_unk009c59d0;
extern f32 DEFAULTFPS;
// GLOBAL: LEGOBATMAN 0x00a9601c
extern f32 g_unk00a9601c;
extern u8 *g_unk00ab0578;
extern u8 *g_unk00aca8fc;
extern u8 *Game_AreaSave;
// GLOBAL: LEGOBATMAN 0x00ad11c8
extern u8 *g_unk00ad11c8;
extern u8 *Game_CharacterSave;
extern u8 *Game_CompletionSave;
// GLOBAL: LEGOBATMAN 0x00acd7fc
extern u8 *g_unk00acd7fc;
// GLOBAL: LEGOBATMAN 0x00ab08b0
extern u8 *g_unk00ab08b0;
// GLOBAL: LEGOBATMAN 0x00ab3994
extern u8 *g_unk00ab3994;
// GLOBAL: LEGOBATMAN 0x00ad0c10
extern u8 *g_unk00ad0c10;
extern u8 *g_unk00abe2c0;
// GLOBAL: LEGOBATMAN 0x00ad115c
extern u8 *g_unk00ad115c;
// GLOBAL: LEGOBATMAN 0x00ab09b0
extern u8 *g_unk00ab09b0;
// GLOBAL: LEGOBATMAN 0x00ad1160
extern u8 *g_unk00ad1160;
// GLOBAL: LEGOBATMAN 0x00ad1164
extern u8 *g_unk00ad1164;
// GLOBAL: LEGOBATMAN 0x00ab0934
extern i32 g_unk00ab0934;
struct TIMER;
extern f32 g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x00a96050
extern f32 g_unk00a96050;
extern i32 Text_Language;
extern void (*Text_GameSetLanguageFn)(i32 language);
// GLOBAL: LEGOBATMAN 0x00a95820
extern void *g_unk00a95820;
extern i16 g_unk009cd6f8;
struct WORLDINFO_s;
extern WORLDINFO_s WorldInfo[];
// GLOBAL: LEGOBATMAN 0x00ab8db0
extern u8 g_unk00ab8db0[];
extern u32 ZeroRTL;
extern void *GameCam;
// GLOBAL: LEGOBATMAN 0x0093ab10
extern char *g_unk0093ab10[];
extern i32 g_unk009c5a00;
extern i32 g_unk00936e34;
extern i32 g_unk00961b30;
extern u8 g_unk00941058[];
extern u8 g_unk009cae40[];

extern "C" void SaveSystemInitialiseEx(i32 slots, i32 (*make_save_hash)(void),
                                       void *save, i32 save_size, i32 arg5,
                                       i32 arg6);
extern "C" void *memset(void *dst, int c, unsigned int n);
void FUN_004dbe60(void);
void ResetSeeds(void);
void ResetTimer(TIMER *timer, f32 reset_time);
void SetAnimBlendMode(i32 mode);
void SetAPIObjPlaySfxByIdFn(void (*play_sfx)(i32, nuvec_s *));
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void SetUnk009a6ea4(i32 v);
i32 NuVideoGetAspect(void);
struct OPTIONSSAVE_s;
f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void Text_SetLanguage_Game(i32 language);
i32 NuLanguageGet(void);
void Text_SetLanguage(i32 language, i32 unused);
void SetGizActionDefsDefault(void);
i32 FUN_005c9620(void *world, int index);
extern "C" void UnlockCheat(i32 cheat);
void InitPartTable(char **names);
void GameAudio_Reset();
unsigned char NuAnimSetUseQuatsFlag(unsigned char enabled);
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r,
                    u8 entry_g, u8 entry_b, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10,
                    u8 a11, u8 a12, u8 a13, u8 a14, u8 a15, u8 a16, u8 a17);

#define SAVE_AT(off) ((u8 *)g_unk009c59cc + (off))

// FUNCTION: LEGOBATMAN 0x00431d80
void InitGameBeforeConfig(void) {
  if (g_unk00a96070 != 0) {
    NuStrCpy(g_unk009cabdc, "BESLES-55135");
    g_unk00a95fe4 = 0.02f;
  } else {
    NuStrCpy(g_unk009cabdc, "BASLUS-21785");
    g_unk00a95fe4 = 1.0f / 60.0f;
  }
  g_unk00a95fe0 = g_unk00a95fe4;
  DEFAULTFPS = 1.0f / g_unk00a95fe4;
  g_unk00a95fe4 = 1.0f / 60.0f;
  g_unk00a9601c = 0.1f;
  g_unk00a958a0 = (g_unk00a958a0 + 15) & ~15;
  g_unk009c59cc = (EpisodeCheckGame *)g_unk00a958a0;
  g_unk00a958a0 += 0x7e18;
  g_unk00a958a0 = (g_unk00a958a0 + 15) & ~15;
  u8 *second = (u8 *)g_unk00a958a0;
  g_unk00a958a0 += 0x7e18;
  g_unk009c59e0 = second;
  g_unk009c59d0 = SAVE_AT(0x7be8);
  SaveSystemInitialiseEx(6, GetGameU16_00431d70, g_unk009c59cc, 0x7e18, 1,
                         (i32)FUN_004dbe60);
  g_unk00ab0578 = SAVE_AT(4);
  g_unk00aca8fc = SAVE_AT(0x14);
  Game_AreaSave = SAVE_AT(0x77d8);
  g_unk00ad11c8 = SAVE_AT(0x7b38);
  Game_CharacterSave = SAVE_AT(0x7cc4);
  Game_CompletionSave = SAVE_AT(0x7bd4);
  g_unk00acd7fc = SAVE_AT(0x7c60);
  g_unk00ab08b0 = SAVE_AT(0x7bd0);
  g_unk00ab3994 = SAVE_AT(0x7e0c);
  g_unk00ad0c10 = SAVE_AT(0x7bb4);
  g_unk00abe2c0 = SAVE_AT(0x7bb8);
  g_unk00ad115c = SAVE_AT(0x7bda);
  g_unk00ab09b0 = SAVE_AT(0x7e10);
  g_unk00ad1160 = SAVE_AT(0x7be0);
  g_unk00ab0934 = 1;
  g_unk00ad1164 = SAVE_AT(0x7bdc);
  ResetSeeds();
  ResetTimer((TIMER *)&g_unk00a95ff0, 0.0f);
  ResetTimer((TIMER *)&g_unk00a96050, 0.0f);
  SetAnimBlendMode(2);
  SetAPIObjPlaySfxByIdFn(PlaySfxById);
  SetUnk009a6ea4(0);
  u8 *options = SAVE_AT(4);
  i32 aspect = NuVideoGetAspect();
  options[2] &= 0xfc;
  options[0] = 0;
  options[1] = 0;
  options[5] = 10;
  options[4] = 10;
  options[8] = 0;
  options[9] = 0;
  options[6] = 10;
  options[7] = 1;
  if (aspect != 0 && aspect != 3) {
    options[0xc] = 1;
  } else {
    options[0xc] = 0;
  }
  options[0xd] = 10;
  SetSfxVolumeFromOptions0059f430((OPTIONSSAVE_s *)SAVE_AT(4));
  SetMusicVolumeFromOptions0059f3c0((OPTIONSSAVE_s *)SAVE_AT(4));
  i32 language = Text_Language;
  Text_GameSetLanguageFn = Text_SetLanguage_Game;
  if (language != 0 && language != 1 && g_unk00a96070 != 0) {
    Text_SetLanguage(NuLanguageGet(), 0);
  }
  g_unk00a95820 = &g_unk009cd6f8;
  SetGizActionDefsDefault();
  FUN_005c9620(WorldInfo, -1);
  FUN_005c9620(g_unk00ab8db0, -1);
  UnlockCheat(0x35);
  memset(&ZeroRTL, 0, 0x2ec);
  memset(GameCam, 0, 0x240);
  InitPartTable(g_unk0093ab10);
  GameAudio_Reset();
  if (g_unk009c5a00 != 0 || g_unk00936e34 != 0) {
    NuAnimSetUseQuatsFlag(1);
    g_unk00961b30 = 0;
  }
  MenuSetColours(0, 0xff, 0, 0xff, 0xbf, 0, 0, 0x7f, 0xff, 0xff, 0, 0x1f, 0xff,
                 0xff, 0xff, 0xaf, 0xaf, 0xaf);
  g_unk00941058[0] = 0;
  g_unk00941058[1] = 0xff;
  g_unk00941058[2] = 0xff;
  g_unk009cae40[0] = 0;
  g_unk00941058[3] = 0;
  g_unk00941058[4] = 0x80;
  g_unk00941058[5] = 0xff;
  g_unk009cae40[1] = 0;
  g_unk00941058[6] = 0;
  g_unk00941058[7] = 0x50;
  g_unk009cae40[2] = 0;
}

// GLOBAL: LEGOBATMAN 0x009cb090
extern f32 g_unk009cb090;
f32 FUN_004b9f70(void);

// FUNCTION: LEGOBATMAN 0x004321c0
void Unk_004321c0(void) { g_unk009cb090 = FUN_004b9f70(); }

struct Unk4321d0Obj {
  char pad0[0x94];
  u32 flags94;
  char pad98[0xc5 - 0x98];
  u8 type;
};

// FUNCTION: LEGOBATMAN 0x004321d0
void Unk_004321d0(Unk4321d0Obj *obj, i32 n) {
  if (n < 0x14 && obj->type == 7) {
    obj->flags94 |= 4;
  }
}

struct Unk432200Data {
  char pad0[0x14];
  u32 flags14;
};
struct Unk432200Obj {
  char pad0[0x1144];
  Unk432200Data *data1144;
};

// FUNCTION: LEGOBATMAN 0x00432200
i32 Unk_00432200(Unk432200Obj *obj) {
  if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x40) != 0) {
    return 1;
  }
  return 0;
}

struct Unk432230Data {
  char pad0[0x13c];
  u32 flags;
};
struct Unk432230Char {
  char pad0[0x24];
  Unk432230Data *data;
};
struct Unk432230Obj {
  char pad0[0x54];
  Unk432230Char *chr;
};

// FUNCTION: LEGOBATMAN 0x00432230
i32 Unk_00432230(Unk432230Obj *obj, Unk4321d0Obj *other) {
  if (g_unk009c5a00 != 0) {
    return 3;
  }
  if (other->flags94 & 4) {
    return (obj->chr->data->flags & 0x800000) ? 3 : 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00432280
i32 Unk_00432280(void) { return 0; }

struct Unk432290Data {
  char pad0[0x13c];
  u32 flags;
};
struct Unk432290Char {
  char pad0[0x24];
  Unk432290Data *data;
};
struct Unk432290Obj {
  char pad0[0x54];
  Unk432290Char *chr;
};

extern i32 g_unk009c5a00;
extern i32 g_unk009c5a04;

// FUNCTION: LEGOBATMAN 0x00432290
u32 FUN_00432290(Unk432290Obj *obj) {
  if (g_unk009c5a00 != 0) {
    return 1;
  }
  if (g_unk009c5a04 != 0) {
    return 1;
  }
  return (obj->chr->data->flags & 0x800000) != 0;
}

struct Unk4322d0Data {
  char pad0[0x144];
  u32 flags144;
};
struct Unk4322d0Char {
  char pad0[0x24];
  Unk4322d0Data *data;
};
struct Unk4322d0Ride {
  char pad0[0x14];
  u8 flags14;
};
struct Unk4322d0Obj {
  char pad0[0x54];
  Unk4322d0Char *chr;
  char pad58[0x1144 - 0x58];
  Unk4322d0Ride *p1144;
};

// FUNCTION: LEGOBATMAN 0x004322d0
i32 Unk_004322d0(Unk4322d0Obj *obj) {
  if (obj->p1144 != 0 && (obj->p1144->flags14 & 2)) {
    return 1;
  }
  return (obj->chr->data->flags144 >> 18) & 1;
}

extern char g_unk00942cb8[];

// FUNCTION: LEGOBATMAN 0x00432310
i32 FUN_00432310(i32 a, char **name) {
  if (name != 0) {
    *name = g_unk00942cb8;
  }
  return 0;
}

struct Unk40f840Obj;
i32 Unk_0040f840(Unk40f840Obj *obj);
extern i32 g_unk00936e34;

// FUNCTION: LEGOBATMAN 0x00432330
i32 FUN_00432330(Unk432290Obj *obj) {
  if (g_unk00936e34 != 0) {
    return 1;
  }
  if ((obj->chr->data->flags & 0x20000000) != 0 &&
      Unk_0040f840((Unk40f840Obj *)obj)) {
    return 0;
  }
  return 2;
}

// FUNCTION: LEGOBATMAN 0x00432380
i32 Unk_GetDefaultSfx(Unk432380Obj *obj, i32 sfx) {
  if (obj->b24c != 0xff) {
    if (Cheat_IsOn(&g_unk009370c0))
      return g_unk00941774;
    if (obj->b24c != 0xff && FUN_00426f80(obj))
      return g_unk009417a4;
  }
  if (sfx == -1)
    return g_unk00941784;
  return sfx;
}

// FUNCTION: LEGOBATMAN 0x004323f0
i32 Unk_004323f0(Unk432200Obj *obj) {
  if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x100) != 0) {
    return 1;
  }
  return 0;
}

struct GameObject_s;
void ReleaseTakeOver(GameObject_s *obj, i32 a);
void FUN_004b63a0(GameObject_s *obj);
void TightRope_Release(GameObject_s *obj);
void Obj00490af0ClearFlag(GameObject_s *obj);
void FUN_004fff00(GameObject_s *obj);
void FUN_00505aa0(GameObject_s *obj);
void FUN_004c6fa0(GameObject_s *obj, i32 arg);

// FUNCTION: LEGOBATMAN 0x00432420
void GameObject_Release_00432420(GameObject_s *obj, i32 flag) {
  FUN_004c6fa0(obj, 0);
  FUN_004b63a0(obj);
  TightRope_Release(obj);
  Obj00490af0ClearFlag(obj);
  FUN_004fff00(obj);
  if (flag != 0) {
    FUN_00505aa0(obj);
    ReleaseTakeOver(obj, 1);
  }
}

struct AISYS_s;
struct AISCRIPT;
struct Unk432480Char {
  char pad0[4];
  u32 flags4;
  char pad8[4];
  char *scriptName;
};
struct Unk432480Obj {
  char pad0[0x54];
  Unk432480Char *chr;
  char pad58[0x1fc - 0x58];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  char pad24d[0x290 - 0x24d];
  u32 f290;
  char pad294[0x2f4 - 0x294];
  u32 f2f4;
  char pad2f8[0x1418 - 0x2f8];
  u32 f1418;
};
struct Unk432480World {
  char pad0[0x12c];
  char *level;
  void *area;
  char pad134[0x2bf8 - 0x134];
  AISYS_s *aiSys;
};

int sprintf(char *buf, const char *fmt, ...);
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a,
                       i32 b);
struct MISSIONDATA *Mission_Active(struct MISSIONSYS *ms);
void AIScriptProcessorInit(AISYS_s *sys, void *ai, void *process, void *a,
                           char *name, void *c, i32 d, void *script,
                           void *state);

// GLOBAL: LEGOBATMAN 0x00960894
extern Unk432480World *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x00432480
void InitPartyCharacterScript(Unk432480Obj *obj, i32 flag) {
  char buf[32];
  u32 f;
  obj->f1418 &= 0xffff7fff;
  if (obj->b24c == 0xff)
    return;
  if (flag != 0 && (obj->f1fc & 0x80) != 0 &&
      AIScriptFind(g_unk00960894->aiSys, "PlayerControl", 0, 1, 0) != 0) {
    sprintf(buf, "PlayerControl");
    obj->f1418 |= 0x8000;
    goto init;
  }
  if (FreePlay != 0) {
    if (AIScriptFind(g_unk00960894->aiSys, "Freeplay", 0, 1, 0) != 0) {
      sprintf(buf, "Freeplay");
    } else {
      if (AIScriptFind(g_unk00960894->aiSys, "party", 0, 1, 0) != 0)
        sprintf(buf, "party");
      else
        sprintf(buf, "GeneralParty");
    }
  } else if (Mission_Active(0) != 0) {
    if (AIScriptFind(g_unk00960894->aiSys, "Mission", 0, 1, 0) != 0) {
      sprintf(buf, "Mission");
    } else {
      if (AIScriptFind(g_unk00960894->aiSys, "party", 0, 1, 0) != 0)
        sprintf(buf, "party");
      else
        sprintf(buf, "GeneralParty");
    }
  } else {
    if (AIScriptFind(g_unk00960894->aiSys, obj->chr->scriptName, 0, 1, 0) !=
        0) {
      sprintf(buf, obj->chr->scriptName);
    } else {
      f = obj->chr->flags4;
      if ((f & 8) != 0)
        sprintf(buf, "Jedi");
      else if ((f & 0x80) != 0)
        sprintf(buf, "Blaster");
      else
        sprintf(buf, "NoWeapon");
      if (AIScriptFind(g_unk00960894->aiSys, buf, 0, 1, 0) == 0) {
        if (AIScriptFind(g_unk00960894->aiSys, "party", 0, 1, 0) != 0)
          sprintf(buf, "party");
        else
          sprintf(buf, "GeneralParty");
      }
    }
  }
init:
  obj->f290 = 0;
  obj->f2f4 = 0;
  if (obj->f1fc & 0x1000)
    AIScriptProcessorInit(g_unk00960894->aiSys, &obj->f290, &obj->f290, 0, buf,
                          0, 1, 0, 0);
  else
    AIScriptProcessorInit(g_unk00960894->aiSys, &obj->f290, &obj->f290, 0, buf,
                          (void *)"InActive", 1, 0, 0);
}

extern i32 VehicleArea;
extern i32 g_unk00aca57c;
extern f32 g_unk009652c8;
extern f32 g_unk00ab0848;
extern f32 AreaPickupScale;
extern char *WORLD;
i32 FUN_006338d0(char *world);
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);

struct Unk00432860Obj {
  char pad0[0x7c];
  f32 pos[3];
  char pad88[0x94 - 0x88];
  f32 f94;
  f32 f98;
  f32 f9c;
  char pada0[0xdc - 0xa0];
  u32 cdc;
  char pade0[0xfd - 0xe0];
  u8 bfd;
  char padfe[0x102 - 0xfe];
  u8 b102;
};

struct ATTRACTO_s {
  char pad0[0x5c];
  u16 angle;
};
struct GameObject_s;
struct nuvec_s;
ATTRACTO_s *Attracto_FindNearest(WORLDINFO_s *world, nuvec_s *position,
                                 GameObject_s *object, f32 *distance);
void Attracto_GetPos_Top(ATTRACTO_s *attracto, nuvec_s *position);
struct Unk432eb0World {
  char pad0[0x12c];
  void *level;
};
Unk432eb0World *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x00432780
void FUN_00432780(Unk432480Obj *obj) { InitPartyCharacterScript(obj, 1); }

// FUNCTION: LEGOBATMAN 0x004327a0
i32 GizBuildit_AutoBuildPos_Game(void *context, nuvec_s *position,
                                 nuvec_s *result, u16 *angle) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  ATTRACTO_s *attracto;
  if (world == 0) {
    world = (WORLDINFO_s *)WorldInfo_CurrentlyActive();
  }
  attracto = Attracto_FindNearest(world, position, 0, 0);
  if (attracto != 0) {
    Attracto_GetPos_Top(attracto, result);
    if (angle != 0) {
      *angle = attracto->angle;
    }
    return 1;
  }
  return 0;
}

struct Unk40c550Obj {
  char pad0[0x72];
  u8 f72;
  char pad73[0x76 - 0x73];
  u8 f76;
};
void FUN_0040c550(Unk40c550Obj *obj);

// FUNCTION: LEGOBATMAN 0x00432810
i32 Unk_00432810(void *context, Unk40c550Obj *obj, i32 a) {
  if ((obj->f76 & 0x40) != 0 && obj->f72 != 0) {
    ((void (*)(Unk40c550Obj *, i32))FUN_0040c550)(obj, a);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00432840
i32 Unk_00432840(char *obj) { return *(i16 *)(obj + 0x1634); }

// FUNCTION: LEGOBATMAN 0x00432850
i32 Unk_00432850(char *obj) { return *(i16 *)(obj + 0x1636); }

// FUNCTION: LEGOBATMAN 0x00432860
void FUN_00432860(Unk00432860Obj *obj) {
  if (obj->cdc > 0) {
    i32 area = VehicleArea;
    if (area != 0) {
      if (FUN_006338d0(WORLD) == 0) {
        g_unk00ab0848 = g_unk009652c8 + 1.0;
        return;
      }
      area = VehicleArea;
    }
    if (obj->b102 != 1) {
      if (area == 0)
        return;
    } else if (area == 0) {
      AddGameDebris(*(void **)(WORLD + 0x138), 0x16, (nuvec_s *)obj->pos);
      if (VehicleArea == 0 && g_unk00aca57c == 0)
        return;
    }
    obj->f94 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f98 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f9c += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->bfd = 0;
  }
}

struct Unk432c60Blk {
  u32 w[7];
};
struct Unk434120Item {
  char pad0[0x18];
  u8 b18;
  char pad19[0x48 - 0x19];
  i16 w48;
  i16 w4a;
  char pad4c[0x50 - 0x4c];
};
struct Unk434120List {
  Unk434120Item *items;
  i32 count;
};

struct Unk432c60Obj {
  char pad0[0x3cc];
  u8 b3cc;
  char b3cd;
  char pad3ce[0x3e8 - 0x3ce];
  Unk432c60Blk blk;
  char pad404[0x490 - 0x404];
  u32 c490;
  char pad494[0x1144 - 0x494];
  char *item;
  char pad1148[0x1410 - 0x1148];
  u32 fpad : 25;
  u32 fbit : 1;
  char pad1414[0x1428 - 0x1414];
  u32 c1428;
  char pad142c[0x143c - 0x142c];
  u32 c143c;
  char pad1440[0x15b0 - 0x1440];
  i16 id;
};
char *Unk_FindItemByIds(i32 id);
char *Unk_FindItemByIdReverse(i32 id, i32 useMask);
void FUN_00427150(Unk432c60Obj *obj);

struct Unk4329d0Big {
  u32 w[0x27];
};
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused);
i32 Unk_FindItemIndex(char *item);
void InitPlayerAI(char *object);
// GLOBAL: LEGOBATMAN 0x00965a14
extern Unk434120List *g_965a14;
extern u32 g_unk00aca450;

// FUNCTION: LEGOBATMAN 0x004329d0
i32 FUN_004329d0(Unk432c60Obj *obj, i32 reverse, i32 playSfx) {
  char *old = obj->item;
  if (old != 0) {
    Unk4329d0Big big;
    i32 i = Unk_FindItemIndex(old);
    i32 index = i;
    i32 flag = *((u8 *)obj + 0x9db) == 0x46;
    if (flag) {
      big = *(Unk4329d0Big *)((char *)obj + 0x94c);
    }
    do {
      if (reverse) {
        i--;
      } else {
        i++;
      }
      if (i < 0 || i == 10) {
        return 0;
      }
      Unk434120Item *item = &g_965a14->items[i];
      if (item->w48 != obj->id && item->w4a != obj->id) {
        return 0;
      }
      if (i == index) {
        return 0;
      }
    } while (!(g_unk00aca450 & (1 << i)));
    if (i != -1) {
      NewPlayerCharacter((char *)obj, obj->id, -1, 1);
      if (playSfx) {
        if (reverse) {
          GameAudio_PlaySfx(0x34, (nuvec_s *)((char *)obj + 0x80), 0, 0);
        } else {
          GameAudio_PlaySfx(0x35, (nuvec_s *)((char *)obj + 0x80), 0, 0);
        }
      }
      obj->item = (char *)&g_965a14->items[i];
      u32 c = obj->c143c;
      u8 a = obj->b3cc;
      u32 bit = obj->fbit;
      char b = obj->b3cd;
      Unk432c60Blk blk = obj->blk;
      u32 d = obj->c1428;
      u32 e = obj->c490;
      InitPlayerAI((char *)obj);
      obj->c143c = c;
      obj->fbit = bit;
      obj->b3cc = a;
      obj->b3cd = b;
      obj->blk = blk;
      obj->c1428 = d;
      obj->c490 = e;
      if (flag) {
        *(Unk4329d0Big *)((char *)obj + 0x94c) = big;
      }
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00432c60
void FUN_00432c60(Unk432c60Obj *obj, i32 flag) {
  char *old = obj->item;
  if (old) {
    if (flag) {
      obj->item = Unk_FindItemByIdReverse(obj->id, 1);
      if (obj->item == 0) {
        obj->item = Unk_FindItemByIds(obj->id);
      }
    } else {
      obj->item = Unk_FindItemByIds(obj->id);
    }
  } else {
    obj->item = 0;
  }
  if (old != obj->item) {
    u32 c = obj->c143c;
    u8 a = obj->b3cc;
    u32 bit = obj->fbit;
    char b = obj->b3cd;
    Unk432c60Blk blk = obj->blk;
    u32 d = obj->c1428;
    u32 e = obj->c490;
    FUN_00427150(obj);
    obj->c143c = c;
    obj->fbit = bit;
    obj->b3cc = a;
    obj->b3cd = b;
    obj->blk = blk;
    obj->c1428 = d;
    obj->c490 = e;
  }
}

// FUNCTION: LEGOBATMAN 0x00432df0
void AnimSfxPlay_00432df0(AnimSfxObj *obj, void *position) {
  if (AnimFlags(obj->model, obj->anim) & 0x1000000) {
    if (position != 0) {
      GameAudio_PlaySfx(0x70, position, 0, 0);
    } else {
      GameAudio_PlaySfx(0x71, obj->position, 0, 0);
    }
  }
}

extern i32 g_unk009ca8d8;
extern f32 g_unk0094eaa8;
extern f32 g_unk0094eaac;

// FUNCTION: LEGOBATMAN 0x00432e50
i32 Unk_00432e50(void) {
  if ((i32)g_unk00960894->area == g_unk009ca8d8) {
    g_unk0094eaac = 400.0f;
    g_unk0094eaa8 = 500.0f;
    return 1;
  }
  return 0;
}

extern void *g_unk009ca7a4;
extern void *g_unk009ca874;
extern void *g_unk009ca8a0;
extern void *g_unk009ca838;
i32 WayneVillainE_DiscoOn(void);
i32 NastySewersA_DiscoOn();
i32 FUN_0050c0f0();
extern "C" i32 Players_AveragePos(f32 *position, void *socket_position);

// FUNCTION: LEGOBATMAN 0x00432eb0
i32 NearbyPlayerCheck_00432eb0() {
  Unk432eb0World *w = WorldInfo_CurrentlyActive();
  struct {
    i32 a[14];
  } sock;
  struct {
    f32 x, y, z;
  } pos;
  if (Players_AveragePos((f32 *)&pos, &sock)) {
    if (w->level == g_unk009ca7a4 && pos.z < -20.0f) {
      return 1;
    }
    if (w->level == g_unk009ca874 && FUN_0050c0f0() == 1) {
      return 1;
    }
    if (w->level == g_unk009ca8a0 && WayneVillainE_DiscoOn() == 1) {
      return 1;
    }
    if (w->level == g_unk009ca838 && NastySewersA_DiscoOn() == 1) {
      return 1;
    }
  }
  return 0;
}

struct Unk432f70BuildIt {
  char pad0[0x70];
  u8 anim_object_count;
};

// GLOBAL: LEGOBATMAN 0x009c9fc0
extern void *g_9c9fc0; // HubBuildIt

i32 Hub_HasAreaKey(i32 key);

// FUNCTION: LEGOBATMAN 0x00432f70
i32 FUN_00432f70(Unk432f70BuildIt *input) {
  if (g_unk00960894->area != 0 &&
      (((u8 *)g_unk00960894->area)[0x7c] & 0x40) != 0) {
    if (input == g_9c9fc0) {
      if (g_unk009c59cc->gold_bricks < 2 * input->anim_object_count) {
        return 0;
      }
    } else if (g_unk009c59cc->gold_bricks < input->anim_object_count &&
               Hub_HasAreaKey((i32)input) != 0) {
      return 0;
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009cadec
extern f32 g_unk009cadec;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern i32 g_unk00aca8c0;
// GLOBAL: LEGOBATMAN 0x00ad1a6c
extern i32 g_unk00ad1a6c;
// GLOBAL: LEGOBATMAN 0x00ad1a70
extern f32 g_unk00ad1a70;
// GLOBAL: LEGOBATMAN 0x00ad1968
extern u8 g_unk00ad1968;

struct Unk432ff0Stage {
  char pad0[0xc];
  i32 type;
  char pad10[0x24 - 0x10];
  f32 step_time;
};

// GLOBAL: LEGOBATMAN 0x00ad19e0
extern Unk432ff0Stage *g_unk00ad19e0;
// GLOBAL: LEGOBATMAN 0x00ad1964
extern u32 g_unk00ad1964;
// GLOBAL: LEGOBATMAN 0x009c90ac
extern i32 g_unk009c90ac;
// GLOBAL: LEGOBATMAN 0x009c9184
extern f32 g_unk009c9184;

struct LevelData004afd60;
extern LevelData004afd60 *g_unk00aca8a8;
i32 GetMenuID();

// FUNCTION: LEGOBATMAN 0x00432ff0
void FUN_00432ff0(f32 *alpha) {
  if (g_unk00960894 != 0) {
    if (g_unk00960894->level == (char *)g_unk00aca8a8) {
      *alpha *= g_unk009cadec;
      return;
    }
    if (g_unk00960894->level == (char *)g_unk00aca8c0 && g_unk00ad1a6c == 3) {
      *alpha *= g_unk00ad1a70;
      return;
    }
    if ((*(u32 *)(g_unk00960894->level + 0x64) & 0x400) != 0 &&
        g_unk00ad1968 != 0 && g_unk00ad19e0->type == 0xc &&
        (g_unk00ad1964 & 0x1000) == 0) {
      if (g_unk00ad19e0->step_time < 0.5f) {
        *alpha = 1.0f - g_unk00ad19e0->step_time * 2.0f;
      } else {
        *alpha = 0.0f;
      }
      return;
    }
  }
  if (GetMenuID() == 0x11 && g_unk009c90ac == 4) {
    if (g_unk009c9184 < 0.5f) {
      *alpha = 1.0f - g_unk009c9184 * 2.0f;
    } else {
      *alpha = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00433110
u8 Unk_00433110(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00433120
void Unk_00433120(void) {}

// FUNCTION: LEGOBATMAN 0x00433130
i32 Unk_00433130(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00433140
int ReturnZero_00433140() { return 0; }

extern const f32 g_unk00851344;
extern i32 g_unk00ad1178;
extern i32 g_unk009cca68;
extern i32 g_unk_00ab39c4;
extern void *g_unk009ca7f0;
extern void *g_unk009ca7f4;
// GLOBAL: LEGOBATMAN 0x009c5a14
extern f32 g_unk009c5a14;
extern GameObject_s *Player[8];
i32 Cheat_PowerUpActive(i32 index);
GameObject_s *FindNearestBoss(nuvec_s *position, f32 range,
                              GameObject_s *exclude);

// STUB: LEGOBATMAN 0x00433150
i32 FUN_00433150(void) {
  Unk432eb0World *w = WorldInfo_CurrentlyActive();
  if (g_unk009c5a14 > 0.0f) {
    g_unk009c5a14 -= FRAMETIME;
    if (g_unk009c5a14 < 0.0f) {
      g_unk009c5a14 = 0.0f;
    }
  }
  if (g_unk00ad1178 != 0 || g_unk009cca68 != 0 || Cheat_PowerUpActive(-1)) {
    return 1;
  }
  if (w->level != g_unk009ca7f0 && w->level != g_unk009ca7f4) {
    if (FindNearestBoss((nuvec_s *)((char *)GameCam + 0x11c), g_unk00851344,
                        0) != 0) {
      return 1;
    }
  } else if (g_unk_00ab39c4 != 0) {
    return 1;
  }
  if (g_unk009c5a14 > 0.0f) {
    return 1;
  }
  for (i32 i = 0; i < 2; i++) {
    i32 *p;
    char *obj = (char *)Player[i];
    if (obj != 0 && (*(u8 *)(obj + 0x1fc) & 0x80)) {
      p = *(i32 **)(obj + 0x374);
      if ((p != 0 && *p != 0) ||
          ((p = *(i32 **)(obj + 0x364)) != 0 && *((u8 *)p + 0x257) == 0 &&
           g_unk00851400 > *(f32 *)(obj + 0x368) && *p != 0)) {
        g_unk009c5a14 = 1.0f;
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004332c0
i32 Unk_004332c0(void) {
  GetMenuID();
  return 0;
}

struct EpisodeCheckEntry {
  char pad0[4];
  u16 id;
};

struct EpisodeCheckObj {
  char pad0[0xc9];
  u8 active;
  char pad1[0x128 - 0xca];
  u16 id;
};

extern EpisodeCheckEntry *EDataList;

struct CharDataView {
  char pad0[4];
  u32 flags;
};

struct CharDataBlock {
  char pad0[0x13c];
  u32 f13c;
  u32 out;
  u32 f144;
  u32 f148;
  char pad1[0x150 - 0x14c];
  u8 f150;
  char pad2[0x235 - 0x151];
  i8 f235;
  char pad3;
  i8 f237;
  char pad4[0x240 - 0x238];
};

extern "C" i32 SecurityDoor_FindTypeIX(char *name);
extern "C" i32 FUN_00641230(i32 a, i32 b);
extern CharDataView *CDataList;
extern CharDataBlock *GCDataList;
extern u32 g_unk00acb834;
extern i8 g_unk009ce749;
extern i8 g_unk009ce74a;
extern i16 g_unk00936438;

// FUNCTION: LEGOBATMAN 0x004332d0
i32 Unk_004332d0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004332e0
i32 Unk_004332e0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x004332f0
i32 Unk_004332f0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00433300
i32 Unk_00433300(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x009ca8a4
extern char *g_unk009ca8a4;
// GLOBAL: LEGOBATMAN 0x009ca840
extern char *g_unk009ca840;
extern i32 g_unk009ca23c[8];
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk433310Obj {
  char pad0[0x5c];
  NUVEC pos;
  char pad68[0x1548 - 0x68];
  f32 f1548;
  char pad154c[0x15c3 - 0x154c];
  u8 b15c3;
};

// FUNCTION: LEGOBATMAN 0x00433310
void FUN_00433310(Unk433310Obj *obj) {
  if (g_unk00960894->level == g_unk009ca8a4) {
    if (obj->pos.x > -56.0 && obj->pos.x < -50.0 && obj->pos.z > -5.4f &&
        obj->pos.z < -4.0f) {
      obj->b15c3 = 3;
      obj->f1548 = -4.128f;
    }
  } else if (g_unk00960894->level == g_unk009ca840) {
    char *target = (char *)g_unk009ca23c[0];
    if (target != 0) {
      u32 flags = *(u32 *)(target + 0xa0);
      if ((flags & 0x4000) && !(flags & 1) &&
          NuVecDistSqr(&obj->pos, (NUVEC *)(target + 0x58), 0) < 9.0f) {
        obj->f1548 = *(f32 *)((char *)g_unk009ca23c[0] + 0x60);
        obj->b15c3 = 3;
      }
    }
  }
}

extern f32 minikittime;
extern i32 ChallengeMode;
extern f32 g_unk00aca890;

// FUNCTION: LEGOBATMAN 0x00433420
f32 Unk_00433420(void) {
  if ((minikittime > 0.0f && ChallengeMode == 0) || g_unk00aca890 > 0.0f) {
    return 0.0f;
  }
  return 1.0f;
}

// GLOBAL: LEGOBATMAN 0x009ca7f8
extern char *g_unk009ca7f8;
// GLOBAL: LEGOBATMAN 0x009ca81c
extern char *g_unk009ca81c;
extern i32 g_unk00aca574;

// FUNCTION: LEGOBATMAN 0x00433460
i32 Unk_00433460(void *context, f32 *out) {
  if (g_unk00aca574 != 0) {
    char *level = g_unk00960894->level;
    if (level != g_unk009ca7f8 && level != g_unk009ca81c) {
      *out = 1.0f;
      return 1;
    }
    *out = 1.0f;
    return 0;
  }
  *out = 1.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004334c0
i32 Unk_004334c0(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x009c9124
extern i32 g_unk009c9124;
// GLOBAL: LEGOBATMAN 0x009c911c
extern i32 g_unk009c911c[2];
// GLOBAL: LEGOBATMAN 0x00aca814
extern i16 HubFreePlayModel[2];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 HubMissionActive0;
// GLOBAL: LEGOBATMAN 0x00aca819
extern u8 HubMissionActive1;

// FUNCTION: LEGOBATMAN 0x004334d0
void FUN_004334d0(i16 *ids) {
  i32 count;
  if (g_unk00960894->area == 0 ||
      (((u8 *)g_unk00960894->area)[0x7c] & 0x40) == 0 || GetMenuID() != 0x13 ||
      !(g_unk009c9124 == 0 || g_unk009c9124 == 1 || g_unk009c9124 == 2 ||
        g_unk009c9124 == 3)) {
    return;
  }
  count = 0;
  if (HubMissionActive0 != 0 && g_unk009c911c[0] <= 2) {
    ids[0] = HubFreePlayModel[0];
    count = 1;
  }
  if (HubMissionActive1 != 0 && g_unk009c911c[1] <= 2) {
    ids[count] = HubFreePlayModel[1];
  }
}

// FUNCTION: LEGOBATMAN 0x00433570
i32 Unk_00433570(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00433580
void FUN_00433580(i32 a, void *position) {
  GameAudio_PlaySfx(0x46, position, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x004335a0
char *Unk_004335a0(char *obj) {
  if (*(i16 *)(obj + 0xe6) == 0xb2) {
    return *(char **)((char *)g_unk00960894 + 0x2b04) + 0xb30;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004335d0
void Unk_004335d0(void) {}

// FUNCTION: LEGOBATMAN 0x004335e0
void Unk_004335e0(void) {}

// FUNCTION: LEGOBATMAN 0x00433600
void CharFlagsUpdate_00433600() {
  CharDataBlock *g = GCDataList;
  CharDataView *c = CDataList;
  i32 noDoor = SecurityDoor_FindTypeIX("NoDoor");
  i32 loveHearts = SecurityDoor_FindTypeIX("LoveHearts");
  i32 i;

  g_unk00acb834 |= 0x3ffff;
  for (i = 0; i < CHARCOUNT; i++, c = (CharDataView *)((char *)c + 0x48), g++) {
    u32 f;
    u32 h;
    if (c->flags & 0x2000) {
      continue;
    }
    if (FUN_00641230(i, 2))
      g->out |= 1;
    if (FUN_00641230(i, 4))
      g->out |= 2;
    if (FUN_00641230(i, 8))
      g->out |= 4;
    if (FUN_00641230(i, 1))
      g->out |= 8;
    if (FUN_00641230(i, 0x80))
      g->out |= 0x10;
    if (FUN_00641230(i, 0x40))
      g->out |= 0x20;
    if (FUN_00641230(i, 0x20))
      g->out |= 0x40;
    if (FUN_00641230(i, 0x10))
      g->out |= 0x80;
    f = g->f13c;
    if (f & 0x400000)
      g->out |= 0x100;
    if (f & 0x4000000)
      g->out |= 0x200;
    if (f & 0x800000)
      g->out |= 0x400;
    h = g->f148;
    if (h & 0x4000000)
      g->out |= 0x800;
    if (f & 0x1000000) {
      u8 v = g->f237;
      if (v == g_unk009ce749)
        g->out |= 0x1000;
      if (v == g_unk009ce74a)
        g->out |= 0x2000;
    }
    if (g->f150 & 1)
      g->out |= 0x4000;
    if (h & 0x40000000)
      g->out |= 0x80;
    if (g->f144 & 0x40000)
      g->out |= 1;
    if (g->f235 == noDoor)
      g->out |= 0x20000;
    if (g->f235 == loveHearts)
      g->out |= 0x10000;
    if (i == g_unk00936438)
      g->out |= 0x8000;
  }
}

// FUNCTION: LEGOBATMAN 0x00433850
i32 Unk_00433850(void) { return -1; }

// FUNCTION: LEGOBATMAN 0x00433860
i32 Unk_00433860(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x00937bdc
extern i32 g_unk00937bdc;

// FUNCTION: LEGOBATMAN 0x00433870
i32 Unk_00433870(void) { return g_unk00937bdc; }

// FUNCTION: LEGOBATMAN 0x00433880
i32 Unk_00433880(void *context, f32 *v) {
  v[2] = v[0] = 0.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004338a0
i32 EpisodeObjMatchesFirst(EpisodeCheckObj *obj) {
  if (g_unk009c5a00 != 0 && g_unk009c59cc->flag == 0 && obj->active != 0 &&
      EPISODECOUNT > 0 && obj->id == EDataList->id) {
    return 1;
  }
  return 0;
}

extern "C" void CollectAllCharacters(i32 only_story);

// FUNCTION: LEGOBATMAN 0x00433900
void Unk_00433900(void) { CollectAllCharacters(0); }

struct Unk433910Data {
  char pad0[0x228];
  i8 set_bit;   // 0x228
  i8 clear_bit; // 0x229
};
struct Unk433910Obj {
  char pad0[0x24];
  Unk433910Data *data;
};

// FUNCTION: LEGOBATMAN 0x00433910
u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags) {
  Unk433910Data *data = obj->data;
  i32 bit = data->set_bit;
  u32 set = bit != -1 ? 1 << bit : 0;
  bit = data->clear_bit;
  return (flags & ~(bit != -1 ? 1 << bit : 0)) | set;
}

struct Unk433b50Obj {
  char pad0[0x16c];
  u16 flags;
  char pad16e[0x180 - 0x16e];
  NUVEC position;
  char pad18c[0x1bc - 0x18c];
  f32 f1bc;
};

struct Unk433970Msg {
  char *text;
  NUVEC *position;
  void *target;
  f32 scale;
  f32 target_scale;
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  u32 flags;
  u32 pad1c[(0x34 - 0x1c) / 4];
  f32 f34;
  u32 pad38[(0x4c - 0x38) / 4];
  i8 player;
  u8 b4d;
  u8 b4e;
  u8 b4f;
};
extern Unk433970Msg AddGameMsg_Default;
void *AddGameMsg(Unk433970Msg *message);
extern f32 g_unk00a96078;
// GLOBAL: LEGOBATMAN 0x0085231c
extern char g_unk0085231c[];

// FUNCTION: LEGOBATMAN 0x00433970
void FUN_00433970(Unk433b50Obj *obj, NUVEC *position) {
  if (obj != 0 && !(obj->f1bc <= 0.0f)) {
    NUVEC v = *position;
    v.y += 0.5;
    NUVEC w;
    w.y = v.y;
    if (obj->flags & 0x8000) {
      f32 x = v.x;
      f32 z = v.z;
      w.x = obj->position.x + 0.0f;
      w.z = obj->position.z + 0.0f;
      if (obj->position.y > v.y) {
        w.y = obj->position.y;
      }
      v.x = (w.x + x) * 0.5;
      v.z = (w.z + z) * 0.5;
      v.y = (v.y + (w.y + (f64)0.05f)) * 0.5;
    }
    v.y -= (f64)0.085f;
    Unk433970Msg msg = AddGameMsg_Default;
    msg.position = &v;
    msg.b4e = 2;
    msg.red = 0xc8;
    msg.green = 0;
    msg.blue = 0xdc;
    msg.alpha =
        (u8)((g_unk00a96078 * (f64)0.2f + (f64)0.8f) * 128.0f * obj->f1bc);
    msg.b4f = 4;
    msg.text = g_unk0085231c;
    msg.f34 = 0.0f;
    msg.flags = 0x1087;
    msg.scale = g_unk00851120;
    AddGameMsg(&msg);
  }
}

extern char **TTab;
extern char *g_unk00acb7f0;
extern i16 g_unk009cd6f8;

struct Vec433c40 {
  f32 x, y, z;
};
void NuVecRotateY(Vec433c40 *v, Vec433c40 *v0, i32 a);
i32 AddGameDebris(void *system, i32 type, Vec433c40 *position);

// GLOBAL: LEGOBATMAN 0x0093a4ac
extern i32 g_unk0093a4ac;
// GLOBAL: LEGOBATMAN 0x0093a4b0
extern f32 g_unk0093a4b0;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

// FUNCTION: LEGOBATMAN 0x00433b50
void FUN_00433b50(Unk433b50Obj *obj, NUVEC *position) {
  if (obj != 0 && (obj->flags & 0x100) && !(obj->f1bc <= 0.0f) &&
      position != 0) {
    NUVEC v;
    if (obj->flags & 0x8000) {
      v = obj->position;
    } else {
      v = *position;
      v.y += g_unk0093a4b0;
    }
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(char **)(*(char **)((char *)g_unk00960894 + 0x138) + 8) +
                 0xa3c),
        &v, g_unk0093a4ac, FRAMETIME, 0, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x00433c40
void FUN_00433c40(char *obj) {
  if ((*(u8 *)(obj + 0x1fc) & 0x80) && VehicleArea == 0) {
    char *p54 = *(char **)(obj + 0x54);
    u32 flags = *(u32 *)(*(char **)(p54 + 0x24) + 0x13c);
    if ((flags & 0x4000000) && (*(u8 *)(obj + 0x1310) & 0x20) &&
        *(u8 *)(obj + 0x9db) == 0xff && !(*(u32 *)(p54 + 4) & 0x40002000) &&
        !(flags & 0x101000)) {
      f32 best = -100.0f;
      Vec433c40 pos;
      pos.x = *(f32 *)(obj + 0x5c);
      pos.y = *(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8) +
              *(f32 *)(obj + 0x60) + 0.05f;
      pos.z = *(f32 *)(obj + 0x64);
      i32 i = 0;
      f32 *p = (f32 *)(obj + 0xbd0);
      for (; i < 20; i++, p += 16) {
        if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x174) &
            (1 << i)) {
          Vec433c40 tmp;
          tmp.x = p[-2] - *(f32 *)(obj + 0x5c);
          tmp.z = p[0] - *(f32 *)(obj + 0x64);
          NuVecRotateY(&tmp, &tmp, -(i32) * (u16 *)(obj + 0x246));
          if (tmp.z > best) {
            best = tmp.z;
            pos.x = p[-2];
            pos.z = p[0];
          }
        }
      }
      AddGameDebris(*(void **)(WORLD + 0x138), 0x85, &pos);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00433de0
i32 Unk_00433de0(void) { return -1; }

// FUNCTION: LEGOBATMAN 0x00433df0
i32 Unk_00433df0(void) { return 0; }

extern i32 g_unk00ab0938;
extern f32 g_unk00a97d70;
extern i32 (*g_unk00ace078)(void *obj);
void FUN_00638900(char *obj, u8 alpha);

// STUB: LEGOBATMAN 0x00433e00
void FUN_00433e00(char *obj) {
  if (g_unk00aca574 != 0 && g_unk00ab0938 != 0) {
    return;
  }
  if (g_unk00a97d70 == 0.0f && (*(u8 *)(obj + 0x1fc) & 0x80)) {
    if (*(f32 *)(obj + 0x120c) > 0.0f) {
      if (*(f32 *)(obj + 0x120c) >= 2.0f ||
          NuFmod(*(f32 *)(obj + 0x120c), 0.4f) >= (f64)0.2f) {
        FUN_00638900(obj, 0x80);
        return;
      }
    }
    if (*(f32 *)(obj + 0x1400) > 0.0f &&
        !(*(u32 *)(g_unk00960894->level + 0x64) & 0x800000) &&
        (g_unk00ace078 == 0 || !g_unk00ace078(obj))) {
      FUN_00638900(obj, (u8)(i32)((g_unk00a96078 * (f64)0.2f + (f64)0.8f) *
                                  128.0 * *(f32 *)(obj + 0x1400)));
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009ca7a8
extern void *g_unk009ca7a8;
// GLOBAL: LEGOBATMAN 0x009ca7ac
extern void *g_unk009ca7ac;
// GLOBAL: LEGOBATMAN 0x009ca7b4
extern char *g_unk009ca7b4;
// GLOBAL: LEGOBATMAN 0x009ca7b8
extern void *g_unk009ca7b8;

struct Unk433f50Area {
  char pad0[0x7c];
  u32 flags;
  char pad80[0x8f - 0x80];
  u8 b8f;
  char pad90[0xbc - 0x90];
};
extern Unk433f50Area *g_unk00aca554_ad;

struct Unk433f50Obj {
  char pad0[0x64];
  u32 flags;
  char pad68[0xab - 0x68];
  i8 area;
};

// STUB: LEGOBATMAN 0x00433f50
void *FUN_00433f50(Unk433f50Obj *obj) {
  if (obj != 0 && obj->area != -1) {
    void *result = 0;
    Unk433f50Area *area = &g_unk00aca554_ad[obj->area];
    if (area->flags & 0x4000) {
      if (area->flags & 0x100) {
        result = g_unk009ca7a8;
      } else if (FreePlay == 0 && (obj->flags & 0x400) && area->b8f == 4) {
        result = g_unk009ca7a4;
      } else {
        result = g_unk009ca7b4;
      }
    } else if (area->flags & 0x8000) {
      result = (area->flags & 0x100) ? g_unk009ca7ac : g_unk009ca7b8;
    }
    if (result != 0) {
      return result;
    }
  }
  return g_unk009ca7a4;
}

extern i32 g_unk009cae58;
struct LevelData004afd60;
extern LevelData004afd60 *g_unk00aca8a8;
struct Unk434000Obj {
  char pad0[0x12c];
  LevelData004afd60 *level;
};

// FUNCTION: LEGOBATMAN 0x00434000
i32 FUN_00434000(Unk434000Obj *obj) {
  if (obj != 0) {
    if (obj->level == g_unk00aca8a8 && g_unk009cae58 != 0) {
      return 1;
    }
  }
  return 0;
}

struct Unk434040Obj {
  char pad0[0x9d9];
  u8 b9d9;
  u8 pad9da;
  u8 id;
};

// FUNCTION: LEGOBATMAN 0x00434040
i32 Unk_00434040(Unk434040Obj *obj) {
  if ((obj->id == 0x4d && obj->b9d9 == 0) || obj->id == 0x6b ||
      obj->id == 0x6c || obj->id == 0x6e || obj->id == 0x6f) {
    return 2;
  }
  return (obj->id == 0x52) + 1;
}

// FUNCTION: LEGOBATMAN 0x00434090
void FUN_00434090(char *dst) {
  char *s = g_unk00acb7f0;
  if (s == 0)
    s = TTab[g_unk009cd6f8];
  NuStrCpy(dst, s);
}

struct Save4_00434120 {
  i32 a, b, c, d;
};
// GLOBAL: LEGOBATMAN 0x009c59f0
extern Save4_00434120 g_9c59f0;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern char *g_ad11c0;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 g_ad11c4;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_936e34;
// GLOBAL: LEGOBATMAN 0x00937260
extern char g_937260[];
// GLOBAL: LEGOBATMAN 0x00ac6f40
extern void (*g_ac6f40)();
// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 g_aca560;
// GLOBAL: LEGOBATMAN 0x00aca554
extern char *g_aca554;
// GLOBAL: LEGOBATMAN 0x009363b0
extern i16 g_9363b0;
// GLOBAL: LEGOBATMAN 0x009363b2
extern i16 g_9363b2;
// GLOBAL: LEGOBATMAN 0x009363b4
extern i16 g_9363b4;
// GLOBAL: LEGOBATMAN 0x009363b8
extern i16 g_9363b8;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern char *g_acb81c;
// GLOBAL: LEGOBATMAN 0x00937dc0
extern u32 g_937dc0;
// GLOBAL: LEGOBATMAN 0x00937dc4
extern u32 g_937dc4;
// GLOBAL: LEGOBATMAN 0x00ab096c
extern char *g_ab096c;
// GLOBAL: LEGOBATMAN 0x00ab09b4
extern i32 g_ab09b4;
void Cheats_TurnOff(i32 cheat);
void UnlockCheat(i32 cheat);
i32 Cheat_SetOn(void *cheat, i32 on, i32 unused);
void Unk_005d4ee0();
void FUN_004090c0();
void FUN_006145d0();
char *FUN_0060ff90(i32 a, i32 b);
void FUN_004ecdb0();
extern "C" void *memset(void *dst, int c, unsigned int n);

extern char *g_unk009ca880;

// FUNCTION: LEGOBATMAN 0x004340d0
i32 Unk_004340d0(Unk432480Obj *obj) {
  if ((obj->f1fc & 0x80) && g_unk00960894->level == g_unk009ca880 &&
      (((Unk432230Obj *)obj)->chr->data->flags & 0x400000)) {
    return 1;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00434120
// Original is a plain cdecl function; the diff is in how the compiler orders
// the global reloads between the many stores through g_unk009c59cc.
void FUN_00434120() {
  char *g;
  u8 prev = 0;
  i32 i;
  g_9c59f0 = *(Save4_00434120 *)((char *)g_unk009c59cc + 4);
  memset(g_unk009c59cc, 0, 0x7e18);
  *(Save4_00434120 *)((char *)g_unk009c59cc + 4) = g_9c59f0;
  AdaptiveDifficultyReset();
  ((char *)g_unk009c59cc)[1] = 5;
  if (g_ad11c0 == 0) {
    ((char *)g_unk009c59cc)[0x77da] = 1;
  } else if (g_936e34 == 0) {
    ((char *)g_unk009c59cc)[*(i16 *)(g_ad11c0 + 4) * 12 + 0x77da] = 1;
  } else {
    for (i = 0; i < g_ad11c4; i++) {
      if (g_ad11c0[i * 0x20 + 0x1b] & 1) {
        ((char *)
             g_unk009c59cc)[*(i16 *)(g_ad11c0 + i * 0x20 + 4) * 12 + 0x77da] =
            1;
      }
    }
  }
  Cheats_TurnOff(0);
  i32 c = Cheat_SetOn(g_937260, 1, 1);
  if (c != -1) {
    UnlockCheat(c);
  }
  Unk_005d4ee0();
  if (g_ac6f40 != 0) {
    g_ac6f40();
  }
  FUN_004090c0();
  for (i = 0; i < g_aca560; i++) {
    *(f32 *)((char *)g_unk009c59cc + i * 12 + 0x77d4) =
        (f32) * (u16 *)(g_aca554 + i * 0xbc + 0x8c);
  }
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b38) = 3600.0f;
  *(i32 *)(g + 0x7b3c) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b44) = 3600.0f;
  *(i32 *)(g + 0x7b48) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b50) = 3600.0f;
  *(i32 *)(g + 0x7b54) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b5c) = 3600.0f;
  *(i32 *)(g + 0x7b60) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b68) = 3600.0f;
  *(i32 *)(g + 0x7b6c) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b74) = 3600.0f;
  *(i32 *)(g + 0x7b78) = 100000;
  FUN_006145d0();
  if (g_9363b0 != -1) {
    ((char *)g_unk009c59cc)[g_9363b0 + 0x7cc4] |= 2;
    ((char *)g_unk009c59cc)[g_9363b0 + 0x7cc4] |= 1;
  }
  if (g_9363b2 != -1) {
    ((char *)g_unk009c59cc)[g_9363b2 + 0x7cc4] |= 2;
    ((char *)g_unk009c59cc)[g_9363b2 + 0x7cc4] |= 1;
  }
  if (g_9363b4 != -1) {
    ((char *)g_unk009c59cc)[g_9363b4 + 0x7cc4] |= 2;
    ((char *)g_unk009c59cc)[g_9363b4 + 0x7cc4] |= 1;
    if (g_acb81c != 0) {
      *(u32 *)(g_acb81c + g_9363b4 * 0x48) = g_937dc0;
    }
  }
  if (g_9363b8 != -1) {
    ((char *)g_unk009c59cc)[g_9363b8 + 0x7cc4] |= 2;
    ((char *)g_unk009c59cc)[g_9363b8 + 0x7cc4] |= 1;
    if (g_acb81c != 0) {
      *(u32 *)(g_acb81c + g_9363b8 * 0x48) = g_937dc4;
    }
  }
  FUN_0060ff90(0, 0)[0x38] = 1;
  FUN_0060ff90(1, 0)[0x38] = 1;
  for (i = 0; i < g_965a14->count; i++) {
    u8 v = g_965a14->items[i].b18;
    if (v != prev) {
      prev = v;
      *(u32 *)((char *)g_unk009c59cc + 0x7bb4) |= 1 << i;
    }
  }
  FUN_004ecdb0();
  if (g_ab096c != 0) {
    for (i = 0; i < g_ab09b4; i++) {
      *(u16 *)(g_ab096c + i * 0x51c + 0x516) = 0;
    }
  }
}

struct CheatSysView434e90 {
  char **entries;
  i32 count;
};
extern CheatSysView434e90 *CheatSystem;

struct AreaSave00434630 {
  u8 trueHero[2];
  u8 open;
  u8 complete;
  u8 pad4[2];
  u8 minikit;
  u8 flags; // 1: red brick, 2: challenge
  f32 time;
};
struct EpisodeSave00434630 {
  u8 superStory;
  u8 pad1[0xc - 1];
};
struct Game00434630 {
  char pad0[0x77d8];
  AreaSave00434630 areas[(0x7b40 - 0x77d8) / 0xc];
  char pad7b34[(0x7b40 - 0x77d8) % 0xc];
  EpisodeSave00434630 episodes[5];
  char pad7b7c[4];
  u32 hintBits[9];
  u32 goldBrickBits[(0x7bd4 - 0x7ba4) / 4];
  u16 completionPoints;
  u8 goldBricks;
  char pad7bd7[0x7bdc - 0x7bd7];
  u8 trueHeroCount[2];
  char pad7bde[0x7cb0 - 0x7bde];
  u8 missions[1];
};
#define GAME_00434630 ((Game00434630 *)g_unk009c59cc)

struct AreaData00434630 {
  char pad0[0x7c];
  u32 flags;
  char pad80[0x8c - 0x80];
  u16 trialTime;
  char pad8e[0xbc - 0x8e];
};
struct CollectId00434630 {
  i16 id;
  char pad2[6];
  u8 flags;
  char pad9[0x1c - 9];
};
struct Collection00434630 {
  CollectId00434630 *list;
  u16 pad4;
  u16 count;
};
struct MissionSys00434630 {
  char pad0[0x1c];
  u8 count;
};
struct Hint00434630 {
  u16 id;
  u8 type;
  char pad3[5];
  u32 price;
};
struct CheatDef00434630 {
  char pad0[8];
  u64 flags;
};
struct Cheat00434630 {
  CheatDef00434630 *def;
  char pad4[0xf - 4];
  i8 area; // -1: none
  char pad10[0x1c - 0x10];
};
// Points per kind: 0 super story, 1 area, 2 character, 3 mission, 4 cheat,
// 5 hint, 6 gold brick.
struct PointInfo00434630 {
  i32 total[7];
  i32 got[7];
};
// GLOBAL: LEGOBATMAN 0x009c5a1c
extern PointInfo00434630 g_unk009c5a1c;
// GLOBAL: LEGOBATMAN 0x00ad0bd8
extern Collection00434630 g_unk00ad0bd8;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MissionSys00434630 *g_unk00acd7f8;
// GLOBAL: LEGOBATMAN 0x009ccca0
extern i32 g_unk009ccca0;
// GLOBAL: LEGOBATMAN 0x009ccd18
extern Hint00434630 *g_unk009ccd18;
// GLOBAL: LEGOBATMAN 0x00ab08d0
extern i32 g_unk00ab08d0; // points per character
// GLOBAL: LEGOBATMAN 0x00ab08d4
extern i32 g_unk00ab08d4; // points per super story
// GLOBAL: LEGOBATMAN 0x00ab08d8
extern i32 g_unk00ab08d8; // points per super bonus
// GLOBAL: LEGOBATMAN 0x00ab08dc
extern i32 g_unk00ab08dc; // points per time trial
// GLOBAL: LEGOBATMAN 0x00ab08e0
extern i32 g_unk00ab08e0; // points per story
// GLOBAL: LEGOBATMAN 0x00ab08e4
extern i32 g_unk00ab08e4; // points per challenge
// GLOBAL: LEGOBATMAN 0x00ab08e8
extern i32 g_unk00ab08e8; // points per minikit
// GLOBAL: LEGOBATMAN 0x00ab08ec
extern i32 g_unk00ab08ec; // points per true hero
// GLOBAL: LEGOBATMAN 0x00ab08f0
extern i32 g_unk00ab08f0; // points per red brick
// GLOBAL: LEGOBATMAN 0x00ab08f4
extern i32 g_unk00ab08f4; // points per mission
// GLOBAL: LEGOBATMAN 0x00ab08f8
extern i32 g_unk00ab08f8; // points per cheat
// GLOBAL: LEGOBATMAN 0x00ab08fc
extern i32 g_unk00ab08fc; // points per hint
// GLOBAL: LEGOBATMAN 0x00ab0900
extern i32 g_unk00ab0900; // points per gold brick
// GLOBAL: LEGOBATMAN 0x00ab0908
extern i32 g_unk00ab0908; // gold bricks in the shop
// GLOBAL: LEGOBATMAN 0x00ab090c
extern i32 g_unk00ab090c; // both true hero bricks count
// GLOBAL: LEGOBATMAN 0x00ab0910
extern i32 g_unk00ab0910; // gold brick for story
// GLOBAL: LEGOBATMAN 0x00ab0914
extern i32 g_unk00ab0914; // gold brick for minikit
// GLOBAL: LEGOBATMAN 0x00ab0918
extern i32 g_unk00ab0918; // gold brick for true hero
// GLOBAL: LEGOBATMAN 0x00ab091c
extern i32 EpisodeGoldBrickForSuperBonus;
// GLOBAL: LEGOBATMAN 0x00ab0920
extern i32 EpisodeGoldBrickForSuperStory;
// GLOBAL: LEGOBATMAN 0x00ab0924
extern i32 g_unk00ab0924; // gold brick for challenge
// GLOBAL: LEGOBATMAN 0x00ab0928
extern i32 g_unk00ab0928; // gold brick for time trial
// GLOBAL: LEGOBATMAN 0x00ab092c
extern i32 g_unk00ab092c; // gold brick for mission
void AddToCompletionPoints(u32 points);
void AddToGoldBricks();
i32 CheatUnlocked(i32 cheat);
i32 Collection_Got(i32 id);
i32 FUN_006409e0(i32 id);
int AllMiniKitsDone(char *p, u32 mask);

// Recalculates the completion points and gold bricks of the whole save.
// FUNCTION: LEGOBATMAN 0x00434630
void FUN_00434630() {
  i32 i;
  AreaData00434630 *area;
  GAME_00434630->completionPoints = 0;
  GAME_00434630->goldBricks = 0;
  for (i = 0; i < 2; i++) {
    GAME_00434630->trueHeroCount[i] = 0;
  }
  memset(g_unk009c5a1c.total, 0, sizeof(g_unk009c5a1c.total));
  memset(g_unk009c5a1c.got, 0, sizeof(g_unk009c5a1c.got));
  if (AllMiniKitsDone((char *)GAME_00434630->areas, 0) != 0) {
    FUN_006409e0(-1);
  }
  for (i = 0; i < g_unk00ad0bd8.count; i++) {
    if (g_unk00ad0bd8.list[i].flags & 4) {
      g_unk009c5a1c.total[2] += g_unk00ab08d0;
      if (Collection_Got(g_unk00ad0bd8.list[i].id) != 0) {
        AddToCompletionPoints(g_unk00ab08d0);
        g_unk009c5a1c.got[2] += g_unk00ab08d0;
      }
    }
  }
  area = (AreaData00434630 *)g_aca554;
  for (i = 0; i < g_aca560; i++, area++) {
    if ((area->flags & 0x62) || (area->flags & 0x2000)) {
      continue;
    }
    if (area->flags & 0x100) {
      g_unk009c5a1c.total[1] += g_unk00ab08d8;
      if (GAME_00434630->areas[i].complete != 0) {
        AddToCompletionPoints(g_unk00ab08d8);
        g_unk009c5a1c.got[1] += g_unk00ab08d8;
        if (EpisodeGoldBrickForSuperBonus != 0) {
          AddToGoldBricks();
        }
      }
    } else if (area->flags & 4) {
      g_unk009c5a1c.total[1] += g_unk00ab08dc;
      if (GAME_00434630->areas[i].time < (f32)area->trialTime) {
        AddToCompletionPoints(g_unk00ab08dc);
        g_unk009c5a1c.got[1] += g_unk00ab08dc;
        if (g_unk00ab0928 != 0) {
          AddToGoldBricks();
        }
      }
    } else {
      g_unk009c5a1c.total[1] += g_unk00ab08e0;
      if (GAME_00434630->areas[i].complete != 0) {
        AddToCompletionPoints(g_unk00ab08e0);
        g_unk009c5a1c.got[1] += g_unk00ab08e0;
        if (g_unk00ab0910 != 0 && !(area->flags & 0x800)) {
          AddToGoldBricks();
        }
      }
      if (area->flags & 0x10) {
        g_unk009c5a1c.total[1] += g_unk00ab08e8;
        if (GAME_00434630->areas[i].minikit != 0) {
          AddToCompletionPoints(g_unk00ab08e8);
          g_unk009c5a1c.got[1] += g_unk00ab08e8;
          if (g_unk00ab0914 != 0) {
            AddToGoldBricks();
          }
        }
        if (g_unk00ab090c != 0) {
          g_unk009c5a1c.total[1] += g_unk00ab08ec;
          if (GAME_00434630->areas[i].trueHero[0] != 0) {
            AddToCompletionPoints(g_unk00ab08ec);
            g_unk009c5a1c.got[1] += g_unk00ab08ec;
            if (g_unk00ab0918 != 0) {
              AddToGoldBricks();
            }
          }
          g_unk009c5a1c.total[1] += g_unk00ab08ec;
          if (GAME_00434630->areas[i].trueHero[1] != 0) {
            g_unk009c5a1c.got[1] += g_unk00ab08ec;
            AddToCompletionPoints(g_unk00ab08ec);
            if (g_unk00ab0918 != 0) {
              AddToGoldBricks();
            }
          }
        } else {
          g_unk009c5a1c.total[1] += g_unk00ab08ec;
          if (GAME_00434630->areas[i].trueHero[0] != 0 ||
              GAME_00434630->areas[i].trueHero[1] != 0) {
            if (area->flags & 0x4000) {
              GAME_00434630->trueHeroCount[0]++;
            } else if (area->flags & 0x8000) {
              GAME_00434630->trueHeroCount[1]++;
            }
            g_unk009c5a1c.got[1] += g_unk00ab08ec;
            AddToCompletionPoints(g_unk00ab08ec);
            if (g_unk00ab0918 != 0) {
              AddToGoldBricks();
            }
          }
        }
        g_unk009c5a1c.total[1] += g_unk00ab08f0;
        if (GAME_00434630->areas[i].flags & 1) {
          g_unk009c5a1c.got[1] += g_unk00ab08f0;
          AddToCompletionPoints(g_unk00ab08f0);
        }
        g_unk009c5a1c.total[1] += g_unk00ab08e4;
        if (GAME_00434630->areas[i].flags & 2) {
          g_unk009c5a1c.got[1] += g_unk00ab08e4;
          AddToCompletionPoints(g_unk00ab08e4);
          if (g_unk00ab0924 != 0) {
            AddToGoldBricks();
          }
        }
      }
    }
  }
  if (g_unk00acd7f8 != 0) {
    for (i = 0; i < g_unk00acd7f8->count; i++) {
      g_unk009c5a1c.total[3] += g_unk00ab08f4;
      if (GAME_00434630->missions[i] != 0) {
        g_unk009c5a1c.got[3] += g_unk00ab08f4;
        AddToCompletionPoints(g_unk00ab08f4);
        if (g_unk00ab092c != 0) {
          AddToGoldBricks();
        }
      }
    }
  }
  for (i = 0; i < g_ad11c4; i++) {
    g_unk009c5a1c.total[0] += g_unk00ab08d4;
    if (GAME_00434630->episodes[i].superStory != 0) {
      g_unk009c5a1c.got[0] += g_unk00ab08d4;
      AddToCompletionPoints(g_unk00ab08d4);
      if (EpisodeGoldBrickForSuperStory != 0) {
        AddToGoldBricks();
      }
    }
  }
  for (i = 0; i < CheatSystem->count; i++) {
    if (!(((Cheat00434630 *)CheatSystem->entries)[i].def->flags & 0x1000000)) {
      g_unk009c5a1c.total[4] += g_unk00ab08f8;
      if (CheatUnlocked(i) != 0) {
        g_unk009c5a1c.got[4] += g_unk00ab08f8;
        AddToCompletionPoints(g_unk00ab08f8);
      }
    }
  }
  for (i = 0; i < g_unk009ccca0; i++) {
    if (g_unk009ccd18[i].price > 0 && g_unk009ccd18[i].type != 3 &&
        g_unk009ccd18[i].type != 4) {
      g_unk009c5a1c.total[5] += g_unk00ab08fc;
      if (GAME_00434630->hintBits[i / 32] & (1ULL << (i % 32))) {
        g_unk009c5a1c.got[5] += g_unk00ab08fc;
        AddToCompletionPoints(g_unk00ab08fc);
      }
    }
  }
  for (i = 0; i < g_unk00ab0908; i++) {
    g_unk009c5a1c.total[6] += g_unk00ab0900;
    if (GAME_00434630->goldBrickBits[i / 32] & (1ULL << (i % 32))) {
      // The original counts these with the hints, not in got[6].
      g_unk009c5a1c.got[5] += g_unk00ab0900;
      AddToCompletionPoints(g_unk00ab0900);
      AddToGoldBricks();
    }
  }
}

void FUN_004eced0(i32 n);

void FUN_004ecea0(i32 n);

// FUNCTION: LEGOBATMAN 0x00434da0
void FUN_00434da0() {
  i32 n = 0;
  for (i32 i = 0; i < CheatSystem->count; i++) {
    CheatDef00434630 *c = ((Cheat00434630 *)CheatSystem->entries)[i].def;
    if (c && !(c->flags & 0x1000000)) {
      UnlockCheat(i);
      FUN_004ecea0(n);
      if (((Cheat00434630 *)CheatSystem->entries)[i].area != -1) {
        if (!(GAME_00434630
                  ->areas[((Cheat00434630 *)CheatSystem->entries)[i].area]
                  .flags &
              1)) {
          GAME_00434630->areas[((Cheat00434630 *)CheatSystem->entries)[i].area]
              .flags |= 1;
        }
      }
      n++;
    }
  }
  for (i32 k = 6; k < 9; k++) {
    GAME_00434630->hintBits[k] = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x00434e90
void Cheats_UnlockFlagged_00434e90() {
  i32 n = 0;
  for (i32 i = 0; i < CheatSystem->count; i++) {
    char *c = *(char **)((char *)CheatSystem->entries + i * 0x1c);
    if (c && ((*(u64 *)(c + 8)) & 0x2000000)) {
      UnlockCheat(i);
      FUN_004eced0(n);
      c = *(char **)((char *)CheatSystem->entries + i * 0x1c);
      if ((*(u64 *)(c + 8)) & 0x2000000) {
        Cheat_SetOn(c, 1, 1);
      }
      n++;
    }
  }
  *(i32 *)((char *)g_unk009c59cc + 0x7ba8) = -1;
  *(i32 *)((char *)g_unk009c59cc + 0x7bac) = -1;
  *(i32 *)((char *)g_unk009c59cc + 0x7bb0) = -1;
}

struct CoinPacket00434f60 {
  char pad0[8];
  i16 lastCoin;
};
struct Player00434f60 {
  char pad0[0xb88];
  CoinPacket00434f60 *coinPacket;
  char padb8c[0x1410 - 0xb8c];
  u32 flags1410;
};
struct CoinType00434f60 {
  char pad0[0xd];
  u8 randomCount;
  char pade[0x10 - 0xe];
  i16 firstModel;
  char pad12[0x3c - 0x12];
};
struct Object00434f60 {
  char pad0[0x1fc];
  u32 flags1fc;
  char pad200[0x1410 - 0x200];
  u32 flags1410;
  char pad1414[0x1648 - 0x1414];
};

extern GameObject_s *Player[8];
extern Object00434f60 *g_unk00ab364c;
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x0093e348
extern CoinType00434f60 g_unk0093e348[];
extern i32 g_unk009c5a10;
extern i32 g_unk00aca424, g_unk00aca42c, g_unk00aca434;
// GLOBAL: LEGOBATMAN 0x00aca438
extern i32 g_unk00aca438;
extern i32 g_unk00aca89c;

void MenuReset(void);
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface);
f32 FUN_004b9f70(void);
void Jump_AvgPlayerValue();
void SetPlayer();
i32 GetRandomCoinType();
void GameFog_Reset(void);
struct UnkShadowObj;
void ConfigureComplexShadow(UnkShadowObj *object);

// FUNCTION: LEGOBATMAN 0x00434f60
void FUN_00434f60() {
  i32 i;
  Player00434f60 **players = (Player00434f60 **)Player;
  if (g_unk00960894->level[0x64] & 2) {
    MenuReset();
  }
  for (i = 0; i < 8; ++i) {
    if (players[i] != 0 && (players[i]->flags1410 & 0x10000000) == 0) {
      ResetPlayer((char *)players[i], 1, 0, 1);
    }
  }
  f32 speed = FUN_004b9f70();
  if (speed > g_unk009cb090) {
    g_unk009cb090 = speed;
  }
  Jump_AvgPlayerValue();
  SetPlayer();
  g_unk00aca42c = g_unk00960894->area != 0 ? g_unk00aca424 : 0;
  g_unk00aca438 = g_unk00aca434;
  g_unk00aca89c = 0;
  g_unk009c5a10 = 0;
  for (i = 0; i < 2; ++i) {
    if (players[i] != 0 && players[i]->coinPacket != 0) {
      CoinType00434f60 *type = &g_unk0093e348[GetRandomCoinType()];
      players[i]->coinPacket->lastCoin = type->firstModel;
      if (type->randomCount > 0) {
        players[i]->coinPacket->lastCoin +=
            (i16)(qrand() / (0xffff / type->randomCount + 1));
      }
    }
  }
  Object00434f60 *object = g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) != 0 && (object->flags1fc & 0x1000) != 0) {
      object->flags1410 |= 0x800;
    }
  }
  GameFog_Reset();
  ConfigureComplexShadow(0);
}

struct RS_SCN;
struct RS_PROG;
struct WORLDINFO_s;
struct CutWorld;
struct CamResetView;
struct Unk63fd30Owner;
struct List00656910 {
  void Reset();
};
struct RippleResetView;
struct GRVWorld;
struct Unk00655990Obj;
struct level_sfx_pulse_prefix_s;
struct GAMEANIMSYS_s;
struct GIZMOSYS_s;
struct Unk5edc20World;
struct PlatWorld;
struct Unk639100Sys;
struct Obj00636110;
struct GIZFLOW;
struct FLOWPROGRESS;
struct SUPERCOUNTER;
struct List006323a0;
struct List00430f30;
struct cutsys_s;
struct OPTIONSSAVE_s;
struct Unk006be0e0Proc;
struct GIZMOBLOWUPTYPE_s;
struct RIPPLE_SET;
#include "../nu2api/nu3d/nuhspecial.h"

struct Level00435140 {
  char pad0[0x64];
  u32 flags64;
  char pad68[0x70 - 0x68];
  void (*reset)(WORLDINFO_s *world);
  char pad74[0xd8 - 0x74];
  i8 index;
};
struct Area00435140 {
  char pad0[0x7c];
  u32 flags;
};
struct Progress00435140 {
  char pad0[0x2800];
  u32 flags;
  char pad2804[0x2c28 - 0x2804];
  char flow[1];
};
struct nugspline_s;
struct ObjectSys00435140 {
  char pad0[0x210];
  u32 flags;
};
struct World00435140 {
  char pad0[0x11c];
  i32 resetFlags;
  char pad120[0x12c - 0x120];
  Level00435140 *level;
  Area00435140 *area;
  Progress00435140 *progress;
  char pad138[0x140 - 0x138];
  RS_SCN *scene;
  char pad144[0x2968 - 0x144];
  GAMEANIMSYS_s *gameAnimSys;
  char pad296c[0x29d0 - 0x296c];
  ObjectSys00435140 *objectSys;
  char pad29d4[0x2af0 - 0x29d4];
  cutsys_s *cutSys;
  char pad2af4[0x2b08 - 0x2af4];
  nugspline_s **splines;
  GIZMOSYS_s *gizmoSys;
  GIZFLOW *gizFlow;
  char pad2b14[0x2bec - 0x2b14];
  Unk639100Sys *platforms;
  char pad2bf0[0x2bf8 - 0x2bf0];
  AISYS_s *aiSys;
  char pad2bfc[0x4788 - 0x2bfc];
  char *p4788;
  char pad478c[0x51c4 - 0x478c];
  level_sfx_pulse_prefix_s *pulses;
  char pad51c8[0x5234 - 0x51c8];
  i32 blowupTargets;
  char pad5238[0x528c - 0x5238];
  List006323a0 *list528c;
  char pad5290[0x52f0 - 0x5290];
  char *traffic;
  u8 *backdrop;
  char pad52f8[0x5300 - 0x52f8];
  List00430f30 *list5300;
  i32 beltActive;
  char pad5308[0x53b4 - 0x5308];
  List00656910 *list53b4;
};
struct Object00435140 {
  char pad0[0x1fc];
  u32 flags1fc;
  char pad200[0x1158 - 0x200];
  void *rider;
  char pad115c[0x1322 - 0x115c];
  u8 hitPoints;
  char pad1323[0x1534 - 0x1323];
  f32 spawnTimer;
};

#define WORLD00435140 ((World00435140 *)g_unk00960894)
#define WORLDINFO00435140 ((WORLDINFO_s *)g_unk00960894)
#define PLAYERS00435140 ((Object00435140 **)Player)

extern i32 g_unk00aca8f8;
extern u32 ResetBits;
extern f32 g_unk00acb07c;
extern i32 texanimbits;
extern i32 g_unk00a28b4c;
extern f32 g_unk00a96020, g_unk00a95fa4;
struct TIMER_s;
extern TIMER PauseTimer;
extern TIMER_s g_unk00a9600c;
// GLOBAL: LEGOBATMAN 0x009c59e4
extern nuvec_s g_unk009c59e4;
// GLOBAL: LEGOBATMAN 0x00ad10bc
extern i32 g_unk00ad10bc;
extern f32 DEFAULT_MOVE_RANGE;
extern f32 g_unk009c5ffc;
extern u32 g_unk009623b4;
// GLOBAL: LEGOBATMAN 0x009c5ff8
extern i32 g_unk009c5ff8;
extern f32 drop_back_in_timer;
extern i32 g_unk009c6000;
// GLOBAL: LEGOBATMAN 0x009c6004
extern f32 g_unk009c6004;
extern u32 g_unk00aca1f0;
// GLOBAL: LEGOBATMAN 0x00aca1f4
extern u32 g_unk00aca1f4;
extern u8 g_unk00aca1f8;
extern RIPPLE_SET *g_unk009c5b24;
extern f32 chattersfxwait;
// GLOBAL: LEGOBATMAN 0x009c5b30
extern f32 g_unk009c5b30;
// GLOBAL: LEGOBATMAN 0x009c5b34
extern f32 g_unk009c5b34;
extern i32 last_chatter_sfx;
// GLOBAL: LEGOBATMAN 0x0093a4c8
extern i32 g_unk0093a4c8;
extern f32 g_unk00aca890;
// GLOBAL: LEGOBATMAN 0x0093a4c4
extern i32 g_unk0093a4c4;
// GLOBAL: LEGOBATMAN 0x00aca908
extern i32 g_unk00aca908;
extern i32 g_unk00aca8c8;
extern i32 g_unk00aca458;
extern f32 g_unk00aca83c;
// GLOBAL: LEGOBATMAN 0x00ad08c8
extern u8 g_unk00ad08c8[0x2ec];
extern i32 g_unk009c5a58;
extern i32 party_under_cover;
extern i32 nbaddies_can_see_players;
// GLOBAL: LEGOBATMAN 0x009c5b54
extern i32 g_unk009c5b54;
// GLOBAL: LEGOBATMAN 0x009c5b4c
extern i32 g_unk009c5b4c;
extern f32 g_unk_00aca844, g_unk_00aca840;
extern GIZMOBLOWUPTYPE_s *g_unk00ac739c;
extern GIZMOBLOWUPTYPE_s *g_unk00ac73a0;
// GLOBAL: LEGOBATMAN 0x009c5a54
extern i32 g_unk009c5a54;
// GLOBAL: LEGOBATMAN 0x009ca1b0
extern u32 g_unk009ca1b0[2];
extern nuhspecial_s g_unk009ca300[];
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x009c59f4
extern u8 g_unk009c59f4;
// GLOBAL: LEGOBATMAN 0x009c59f5
extern u8 g_unk009c59f5;
// GLOBAL: LEGOBATMAN 0x009c59f6
extern u8 g_unk009c59f6;
extern i32 g_unk009c5a60;
extern i32 g_unk00acb070;
extern i32 g_unk00acafd0;
extern void *g_unk00acb7a8;
// GLOBAL: LEGOBATMAN 0x009c5a5c
extern i32 g_unk009c5a5c;
extern f32 g_unk00936944;
extern const f32 g_unk008514cc;
extern i32 LookAtBoth;
extern SUPERCOUNTER *g_unk00ab096c;
extern i32 g_unk00aca574;
extern i32 WeaponInOut_NoAIJediSfx;
extern i32 g_unk009c90a4;

void FUN_004a77e0(i32 index, char *src);
void ResetScene(RS_SCN *scene, RS_PROG *progress);
void GizmoBlowupVisibilityOverrides(WORLDINFO_s *world);
void SetTexAnimSignals(void);
void CutScenes_Reset(CutWorld *world);
void FUN_005360e0();
void Rail_Reset(List006323a0 *list);
void FUN_00612090();
void FUN_005f8b30();
void FUN_005d83f0(void);
extern "C" void Bolts_Reset();
void Unk_0040e990(void);
void Detonators_Reset();
void PartsClear(void);
void ResetExplosions(void);
void ResetShoveSystem(void);
void FUN_006374f0(i32 a, i32 b);
void Panel_Clear();
void GameCam_Reset(CamResetView *cam);
void ClearUnk5d31f0Slots(void);
void Tag_ResetTransfers(void);
void Hint_Reset(void);
void Hint_CancelCurrent(void);
void FUN_00659480(char *sys);
void Backdrop_initLists(u8 *obj);
void Pulses_Reset(level_sfx_pulse_prefix_s *system);
void Unk_00535b70(void);
void Unk_ClearShort_004e27e0(void);
void FUN_0063fd30(Unk63fd30Owner *owner);
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed);
void ResetRepeatSfx(void);
void SurfaceMaskOn(u32 *surface_mask);
void FUN_005f8b20(int *p);
void RippleReset(RippleResetView *v);
void Grabber_Reset(GRVWorld *world);
void HideAllFaderSpecials(Unk00655990Obj *obj);
void GizmoSysClearLevelProgress(void *world, i32 progress_index);
void GameAnimSys_ReStoreProgress(GAMEANIMSYS_s *system, i32 index);
void GizmoSysReset(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index);
void List00430f30ClearFlag(List00430f30 *l);
GIZMOBLOWUPTYPE_s *GizmoBlowup_FindType(char *name, WORLDINFO_s *world);
void Unk_SetPair_004dfe10(i32 a, i32 b);
void ClearForceBack();
void FUN_0041e3e0();
void GameAISysReset(AISYS_s *system);
void FUN_00637e50(i32 restore_progress);
void AIScriptInitConditions(AISYS_s *sys);
void InitPlayerAI(char *object);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop,
                             unsigned __int64 mask);
void FUN_005f52c0(GameObject_s *obj, i32 current);
i32 AIScriptSetBaseScriptStateByName(Unk006be0e0Proc *processor, char *name);
void FUN_005f4b50(Unk5edc20World *world);
void FUN_00445230(i32 check_hostility);
void ResetRadios(void);
void FUN_00636520(PlatWorld *world);
void SuperCounters_FixUpGizmos(u8 *wp);
void FUN_00409230(char *p);
void FUN_0040a6b0(char *a, char *objs);
int NuSpecialExistsFn(nuhspecial_s *sp);
void FUN_004f2bc0(char *world);
void FUN_00639100(Unk639100Sys *sys);
void SetDefaultAudioOptions005a0700(i32 a, OPTIONSSAVE_s *options);
void FUN_006170b0(i32 a0, f32 a1, f32 a2, f32 a3, f32 a4, i32 a5, i32 a6);
void *NewCutScene(void *info, cutsys_s *system, char *name);
void Cheats_Reset(void);
void Cheats_TurnOff(i32 cheat);
void SetBonusCoinTarget(Obj00636110 *w);
void Unk_0061b560(void);
void oneAtOnce_SetNumAttackers(i32 attackers);
void ResetGizFlow(GIZFLOW *system, FLOWPROGRESS *progress);
void CreditsClearDebris(char *obj);
void Credits_FillFlags(char *p);
void SuperCounters_TurnOffChars(char *base, u16 *mask, i32 count);
void Tag_SetMode(i32 mode, f32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00435140
void CheckResetBits() {
  i32 i;
  g_unk009c5a14 = 0.0f;
  g_unk00aca8f8 = 0;
  if ((ResetBits & 0x20) != 0 && WORLD00435140->level->index != -1) {
    FUN_004a77e0(WORLD00435140->level->index, (char *)g_unk00960894);
  }
  Cheats_Reset();
  g_unk00acb07c = 0.0f;
  if (WORLD00435140->progress != 0) {
    ResetScene(WORLD00435140->scene, (RS_PROG *)WORLD00435140->progress);
    WORLD00435140->progress->flags |= 1;
  }
  GizmoBlowupVisibilityOverrides(WORLDINFO00435140);
  texanimbits = 0;
  SetTexAnimSignals();
  SetTexAnimSignals();
  CutScenes_Reset((CutWorld *)g_unk00960894);
  if (g_unk00a28b4c == 0) {
    FUN_005360e0();
  }
  if ((ResetBits & 0x40) == 0) {
    FUN_00434f60();
  }
  if (g_unk00a28b4c == 0) {
    FUN_005360e0();
  }
  Rail_Reset(WORLD00435140->list528c);
  FUN_00612090();
  FUN_005f8b30();
  FUN_005d83f0();
  Bolts_Reset();
  Unk_0040e990();
  if ((ResetBits & 1) != 0) {
    Detonators_Reset();
  }
  PartsClear();
  ResetExplosions();
  ResetShoveSystem();
  FUN_006374f0(-1, -1);
  Panel_Clear();
  GameCam_Reset((CamResetView *)GameCam);
  ClearUnk5d31f0Slots();
  Tag_ResetTransfers();
  Hint_Reset();
  Hint_CancelCurrent();
  FUN_00659480(WORLD00435140->traffic);
  Backdrop_initLists(WORLD00435140->backdrop);
  Pulses_Reset(WORLD00435140->pulses);
  Unk_00535b70();
  ResetTimer((TIMER *)&g_unk00a96020, 0.0f);
  ResetTimer((TIMER *)&g_unk00a95fa4, 0.0f);
  ResetTimer(&PauseTimer, 0.0f);
  ResetTimer((TIMER *)&g_unk00a9600c, 0.0f);
  Unk_ClearShort_004e27e0();
  memset(&g_unk009c59e4, 0, sizeof(g_unk009c59e4));
  if (WORLD00435140->list53b4 != 0) {
    WORLD00435140->list53b4->Reset();
  }
  FUN_0063fd30((Unk63fd30Owner *)g_unk00960894);
  g_unk00ad10bc = 0;
  if ((ResetBits & 0x20) != 0 && g_unk00acd7f8 != 0) {
    ResetTimer((TIMER *)((char *)g_unk00acd7f8 + 8), 0.0f);
  }
  Hint_SetHintFromId(-1, 0, 0);
  ResetRepeatSfx();
  DEFAULT_MOVE_RANGE = 0.0f;
  g_unk009c5ffc = 0.0f;
  g_unk009c5ff8 = 0;
  drop_back_in_timer = 0.0f;
  g_unk009c6000 = 0;
  g_unk009c6004 = 0.0f;
  SurfaceMaskOn(&g_unk009623b4);
  FUN_005f8b20((int *)&g_unk00aca1f0);
  FUN_005f8b20((int *)&g_unk00aca1f4);
  FUN_005f8b20((int *)&g_unk00aca1f8);
  RippleReset((RippleResetView *)g_unk009c5b24);
  Grabber_Reset((GRVWorld *)g_unk00960894);
  HideAllFaderSpecials((Unk00655990Obj *)g_unk00960894);
  chattersfxwait = 3.0f;
  g_unk009c5b30 = 1.0f;
  g_unk009c5b34 = 1.0f;
  last_chatter_sfx = -1;
  g_unk0093a4c8 = -1;
  g_unk0093a4c4 = -1;
  g_unk00aca890 = 0.0f;
  g_unk00aca83c =
      g_unk00aca908 != 0 && (WORLD00435140->level->flags64 & 0x1000000) != 0
          ? 3.0f
      : g_unk00aca8c8 != 0 && (g_unk00aca458 & 1) == 0 ? 3.0f
                                                       : 0.0f;
  memset(g_unk00ad08c8, 0, sizeof(g_unk00ad08c8));
  party_under_cover = 0;
  nbaddies_can_see_players = 0;
  g_unk009c5b54 = 0;
  g_unk009c5b4c = 0;
  if (g_unk009c5a58 != 0) {
    g_unk_00aca844 = 0.0f;
    g_unk_00aca840 = 0.0f;
  }
  if (WORLD00435140->objectSys != 0) {
    WORLD00435140->objectSys->flags &= ~1;
  }
  if ((ResetBits & 0x20) != 0) {
    GizmoSysClearLevelProgress(g_unk00960894, WORLD00435140->level->index);
  }
  GameAnimSys_ReStoreProgress(WORLD00435140->gameAnimSys,
                              WORLD00435140->level->index);
  GizmoSysReset(WORLD00435140->gizmoSys, g_unk00960894,
                WORLD00435140->level->index);
  List00430f30ClearFlag(WORLD00435140->list5300);
  g_unk00ac739c = GizmoBlowup_FindType("red_brick", WORLDINFO00435140);
  g_unk00ac73a0 = GizmoBlowup_FindType("Mushroom", WORLDINFO00435140);
  if ((ResetBits & 1) != 0) {
    Unk_SetPair_004dfe10(0, 0);
    ClearForceBack();
    FUN_0041e3e0();
    GameAISysReset(WORLD00435140->aiSys);
    FUN_00637e50(1);
    AIScriptInitConditions(WORLD00435140->aiSys);
    for (i = 0; i < 8; ++i) {
      if (PLAYERS00435140[i] == 0) {
        continue;
      }
      InitPlayerAI((char *)Player[i]);
      PlayerItems_RemoveItems(Player[i], 1, 1, 0, 0);
      FUN_005f52c0(Player[i], 1);
      InitPartyCharacterScript((Unk432480Obj *)Player[i], 0);
      if (FreePlay == 0 && Mission_Active(0) == 0 &&
          PLAYERS00435140[i]->rider == 0 &&
          AIScriptSetBaseScriptStateByName(
              (Unk006be0e0Proc *)((char *)Player[i] + 0x290), "InActive") !=
              0) {
        PLAYERS00435140[i]->flags1fc &= ~0x1000;
      } else {
        InitPartyCharacterScript((Unk432480Obj *)Player[i], 1);
      }
    }
  } else {
    FUN_00637e50(0);
  }
  FUN_005f4b50((Unk5edc20World *)g_unk00960894);
  if (g_unk009c5a54 != 0) {
    FUN_00445230(0);
  }
  if ((ResetBits & 2) != 0) {
    for (i = 0; i < 8; ++i) {
      if (PLAYERS00435140[i] != 0) {
        PLAYERS00435140[i]->hitPoints = 4;
      }
    }
  }
  if ((ResetBits & 4) != 0) {
    for (i = 0; i < 8; ++i) {
      if (PLAYERS00435140[i] != 0) {
        if ((PLAYERS00435140[i]->flags1fc & 0x80) != 0) {
          PLAYERS00435140[i]->spawnTimer = 2.5f;
        } else {
          PLAYERS00435140[i]->spawnTimer = 0.0f;
        }
      }
    }
  }
  ResetRadios();
  FUN_00636520((PlatWorld *)g_unk00960894);
  SuperCounters_FixUpGizmos((u8 *)g_unk00960894);
  FUN_00409230(WORLD00435140->p4788);
  FUN_0040a6b0((char *)g_unk00960894, WORLD00435140->p4788);
  if ((ResetBits & 0x10) != 0) {
    for (i = 0; i < 8; ++i) {
      if (PLAYERS00435140[i] != 0) {
        ResetPlayer((char *)Player[i], 1, 0, 0);
      }
    }
    g_unk009cb090 = FUN_004b9f70();
  }
  memset(g_unk009ca1b0, 0, sizeof(g_unk009ca1b0));
  for (i = 0; i < 88; ++i) {
    if (NuSpecialExistsFn(&g_unk009ca300[i]) != 0) {
      g_unk009ca1b0[(u32)i >> 5] |= (unsigned __int64)1 << (i & 31);
    }
  }
  WORLD00435140->blowupTargets = 0;
  if (WORLD00435140->level->reset != 0) {
    WORLD00435140->level->reset(WORLDINFO00435140);
  }
  if (g_unk00936e34 != 0) {
    FUN_004f2bc0((char *)g_unk00960894);
  }
  FUN_00639100(WORLD00435140->platforms);
  SetDefaultAudioOptions005a0700((i32)g_unk00960894,
                                 (OPTIONSSAVE_s *)((char *)g_unk009c59cc + 4));
  g_unk009c59f4 = ((u8 *)g_unk009c59cc)[8];
  g_unk009c59f5 = ((u8 *)g_unk009c59cc)[9];
  g_unk009c59f6 = ((u8 *)g_unk009c59cc)[10];
  if (WORLD00435140->progress != 0 &&
      (WORLD00435140->progress->flags & 2) == 0 &&
      WORLD00435140->splines[1] != 0 && g_unk00acb070 == 0 &&
      g_unk00acafd0 == 0 && g_unk009c5a60 == 0) {
    // The spline is passed as a pointer: an (i32) cast lets VC8 keep the
    // tested value instead of loading it again.
    ((void (*)(nugspline_s *, f32, f32, f32, f32, i32, i32))FUN_006170b0)(
        WORLD00435140->splines[1], 0.0f, 2.0f, 0.0f, 1.0f, 0, 1);
  }
  g_unk00acb070 = 0;
  g_unk009c5a60 = 0;
  if (g_unk00acb7a8 != 0) {
    ((void (*)(void *, cutsys_s *, char *, i32))NewCutScene)(
        g_unk00acb7a8, WORLD00435140->cutSys, 0, 0);
    g_unk00acb7a8 = 0;
  }
  if (BonusArea != 0) {
    Cheats_TurnOff(1);
  }
  SetBonusCoinTarget((Obj00636110 *)g_unk00960894);
  ResetBits = 0;
  g_unk009c5a58 = 0;
  g_unk009c5a5c = 0;
  Unk_0061b560();
  if (g_unk00a28b4c == 0) {
    FUN_005360e0();
  }
  g_unk00936944 = g_unk008514cc;
  WORLD00435140->resetFlags = 1;
  LookAtBoth = 0;
  oneAtOnce_SetNumAttackers(1);
  if (WORLD00435140->progress != 0 &&
      (WORLD00435140->progress->flags & 2) != 0) {
    WORLD00435140->beltActive = (WORLD00435140->progress->flags >> 2) & 1;
  }
  if (WORLD00435140->progress != 0) {
    ResetGizFlow(WORLD00435140->gizFlow,
                 (FLOWPROGRESS *)WORLD00435140->progress->flow);
  } else {
    ResetGizFlow(WORLD00435140->gizFlow, 0);
  }
  CreditsClearDebris((char *)WORLD00435140->progress);
  Credits_FillFlags((char *)WORLD00435140->progress);
  SuperCounters_TurnOffChars((char *)g_unk00ab096c,
                             (u16 *)((char *)g_unk009c59cc + 0x7e10), 1);
  if (WORLD00435140->area != 0 && (WORLD00435140->area->flags & 0x40) != 0) {
    Tag_SetMode(3, 1.0f, 0x1e);
  } else if (g_unk00aca574 != 0) {
    Tag_SetMode(2, 0.0f, 0xc);
  } else {
    Tag_SetMode(2, 7.5f, 0xe);
  }
  WeaponInOut_NoAIJediSfx = 0;
  g_unk009c90a4 = 0;
  if (WORLD00435140->area != 0 && (WORLD00435140->area->flags & 0x10) != 0 &&
      g_unk00aca42c < g_unk00aca424) {
    g_unk00aca42c = g_unk00aca424;
    if (g_unk00aca424 > 10) {
      g_unk00aca42c = 10;
    }
  }
}

struct nuhspecial_s;
struct GAMECAMERA_s;
struct PART_s;

struct Owner00435ea0 {
  char pad0[0x68];
  nuvec_s velocity;
  char pad74[0x80 - 0x74];
  nuvec_s position;
  char pad8c[0x24c - 0x8c];
  i8 playerIndex;
};

struct PART_s {
  union {
    NUMTX transform;
    struct {
      char pad0[0x30];
      nuvec_s position; // 0x30
    };
  };
  char pad40[0x80 - 0x40];
  nuvec_s velocity; // 0x80
  char pad8c[0xd4 - 0x8c];
  Owner00435ea0 *owner;
  char padd8[0xe4 - 0xd8];
  f32 radius;
  char pade8[0xfc - 0xe8];
  f32 scaleTime; // 0xfc
  char pad100[0x10c - 0x100];
  u32 flags;
  i32 pickupData; // 0x110
  i32 pickupFlags;
  char pad118[0x13e - 0x118];
  u16 rotationY; // 0x13e
  char pad140[0x142 - 0x140];
  i16 type;
  char pad144[0x148 - 0x144];
  u8 state; // 0x148
  char pad149[0x14c - 0x149];
  nuhspecial_s *special;
  char pad150[0x1b8 - 0x150];
  void (*deflectFn)(PART_s *part);
  char pad1bc[0x214 - 0x1bc];
  u16 damage;    // 0x214
  i8 playerMask; // 0x216
  i8 hostility;  // 0x217
  char pad218[0x21a - 0x218];
  u8 state21a; // 0x21a
  char pad21b[0x228 - 0x21b];
  i32 forceFlags;
  char pad22c[0x250 - 0x22c];
};

struct ADDPART_s {
  NUMTX *matrix; // 0x00
  u32 pad4;
  nuvec_s *velocity;   // 0x08
  GameObject_s *owner; // 0x0c
  u32 pad10;
  f32 startRadius; // 0x14
  f32 pad18;
  f32 gravity; // 0x1c
  u32 pad20;
  nuhspecial_s *special; // 0x24
  i32 partId;            // 0x28
  u32 flags;             // 0x2c
  u32 pad30[4];
  void (*collisionFn)(PART_s *part); // 0x40
  u32 pad44[(0x9c - 0x44) / 4];
  f32 timeStep; // 0x9c
  u32 pada0[(0xd8 - 0xa0) / 4];
};

struct Deflector00435ea0 {
  char pad0[0x5a];
  u16 facingAngle;
  char pad5c[0x1fc - 0x5c];
  u8 flags1fc;
  char pad1fd[0x9db - 0x1fd];
  i8 context;
  char pad9dc[0x112c - 0x9dc];
  void **pad;
};

extern ADDPART_s Default_ADDPART;

void KillPart(PART_s *part, i32 reason);
PART_s *AddPart(ADDPART_s *parameters);
void PartCollide_3D(PART_s *part);
void Jump_CalcLaunchVel(f32 *out, f32 *p, f32 *q, f32 *r, f32 spd, f32 grav);
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
i32 ObjHitObj_Flags(GameObject_s *object);
struct Unk63a200Obj;
i32 NewBlockAction(Unk63a200Obj *obj);
void NewRumble(void *pad, f32 strength, i32 a);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void FUN_004c3920(char *p);
struct Unk004fc450Obj;
i32 Unk_004fc450(Unk004fc450Obj *obj);

// FUNCTION: LEGOBATMAN 0x00435ea0
void DeflectPart(PART_s *part, Deflector00435ea0 *object, f32 speed,
                 f32 gravity, i32 deflect, i32 debris) {
  NUMTX matrix = part->transform;
  u32 flags = part->flags;
  i32 type = part->type;
  Owner00435ea0 *owner = part->owner;
  nuhspecial_s *special = part->special;
  f32 radius = part->radius;
  nuvec_s velocity;
  ADDPART_s params;
  KillPart(part, 0);
  if (deflect != 0 && owner != 0) {
    if ((object->flags1fc & 0x80) != 0 && owner->playerIndex == -1) {
      Jump_CalcLaunchVel((f32 *)&velocity, (f32 *)&matrix.m30,
                         (f32 *)&owner->position, (f32 *)&owner->velocity,
                         speed, gravity);
    } else {
      velocity.x = velocity.y = 0.0f;
      velocity.z = 2.0f;
      NuVecRotateX(&velocity, &velocity,
                   (i32)(qrand() * (1.0f / 65535.0f) * -5461.0f));
      NuVecRotateY((Vec433c40 *)&velocity, (Vec433c40 *)&velocity,
                   (i32)(qrand() * (1.0f / 65535.0f) * 10922.0f +
                         (object->facingAngle - 0x1555)));
    }
    params = Default_ADDPART;
    params.matrix = &matrix;
    params.velocity = &velocity;
    params.startRadius = radius;
    params.gravity = gravity;
    params.partId = type;
    params.special = special;
    params.flags = flags;
    params.owner = (GameObject_s *)object;
    params.collisionFn = PartCollide_3D;
    params.timeStep = FRAMETIME;
    PART_s *deflected = AddPart(&params);
    if (deflected != 0) {
      deflected->forceFlags = ObjHitObj_Flags((GameObject_s *)object);
      if (part->deflectFn != 0) {
        part->deflectFn(deflected);
      }
    }
  }
  if (object != 0) {
    if (object->context == 0x18) {
      NewBlockAction((Unk63a200Obj *)object);
    }
    NewRumble(*object->pad, 0.75f, 0);
    GameCam_Judder((GAMECAMERA_s *)GameCam, -0.2f, 0, 0);
    if (debris != -1) {
      FUN_004c3920((char *)object);
    }
  }
}

extern char *g_unk00ab3960;
extern char *g_unk00ab3964;
extern const f32 g_unk00851af4;
void NewBuzz(void *pad, f32 duration, i32 a);
void NewRumble(struct nupad_s *pad, f32 strength, i32 a);

struct GameCharacter00436170 {
  char pad0[0xb0];
  f32 runSpeed; // 0xb0
  char padb4[0x13c - 0xb4];
  u32 flags; // 0x13c
};

struct CharData00436170 {
  u32 pad0;
  u32 modelFlags; // 0x04
  char pad8[0x24 - 0x08];
  GameCharacter00436170 *game; // 0x24
};

struct Torpedo00436170 {
  u8 count;
  char pad1[2];
  u8 state; // 0x03
  char pad4[4];
  f32 timer; // 0x08
  char padc[0x14 - 0x0c];
  i32 data[5];          // 0x14
  i32 flags[5];         // 0x28
  nuvec_s positions[5]; // 0x3c
};

struct Object00436170 {
  char pad0[0x54];
  CharData00436170 *data; // 0x54
  char pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  nuvec_s velocity; // 0x68
  char pad74[0x80 - 0x74];
  nuvec_s origin; // 0x80
  char pad8c[0xa4 - 0x8c];
  f32 scaledRadius; // 0xa4
  char pada8[0xac - 0xa8];
  f32 collisionRadius; // 0xac
  char padb0[0x178 - 0xb0];
  nuvec_s collisionMin; // 0x178
  nuvec_s collisionMax; // 0x184
  char pad190[0x1e0 - 0x190];
  f32 height; // 0x1e0
  char pad1e4[0x1f8 - 0x1e4];
  u32 flags1f8;
  u32 flags1fc;
  f32 moveX; // 0x200
  char pad204[0x208 - 0x204];
  f32 moveZ; // 0x208
  char pad20c[0x24c - 0x20c];
  i8 playerIndex; // 0x24c
  char pad24d[0x257 - 0x24d];
  u8 dead; // 0x257
  u8 pad258;
  u8 objectId; // 0x259
  char pad25a[0x9db - 0x25a];
  i8 context; // 0x9db
  char pad9dc[0x112c - 0x9dc];
  void **pad; // 0x112c
  char pad1130[0x114c - 0x1130];
  Torpedo00436170 *torpedo; // 0x114c
  char pad1150[0x11cc - 0x1150];
  f32 shieldScale; // 0x11cc
  char pad11d0[0x130c - 0x11d0];
  u8 flags130c; // 0x130c
  char pad130d[0x1321 - 0x130d];
  u8 shieldHitpoints; // 0x1321
  char pad1322[0x1334 - 0x1322];
  i8 blade; // 0x1334
  char pad1335[0x15c6 - 0x1335];
  u8 maxHitpoints; // 0x15c6
  i8 hitpoints;    // 0x15c7
  char pad15c8[0x1648 - 0x15c8];
};

struct Pickup00436170 {
  char pad0[0x16];
  u8 variant; // 0x16
  char pad17[0x25 - 0x17];
  u8 type; // 0x25
  char pad26[0x2c - 0x26];
};

// GLOBAL: LEGOBATMAN 0x00a361b0
extern PART_s *Part;
// GLOBAL: LEGOBATMAN 0x0094172c
extern f32 ForceThrowSpeed;
extern f32 ForceThrowGravity;
extern CHARCONTEXTINFO *CInfo;
extern GameObject_s *Obj;

struct FlagView;
struct Unk5f04d0Obj;
struct Unk659fb0Obj;
struct Obj005dfb50;
struct PowerObjView;
struct Unk0048dd90Obj;
struct BOLT_s;
u32 Jump_CheckFlags(FlagView *o);
i32 FUN_005f04d0(Unk5f04d0Obj *p, i32 v);
void FUN_0065bac0(char *p);
void FUN_00659fb0(Unk659fb0Obj *obj);
i32 CannotKill(Obj005dfb50 *obj);
void ReleaseBuildIt(GameObject_s *player, i32 blend);
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage,
                  BOLT_s *bolt);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              u16 flags, i32 probe, i32 context);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float y_radius_a, nuvec_s *position_b,
                              float radius_b, float y_radius_b);
float NuVecNorm(nuvec_s *out, nuvec_s *v);
i32 NuAtan2D(f32 dx, f32 dy);
void FUN_0048db00(PowerObjView *obj, nuvec_s *pos);
void FUN_0048ba20(char *object, nuvec_s *position, u16 rotation);
void FUN_0048dd90(i32 id, Unk0048dd90Obj *o);
void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position,
                             i32 type_index, i32 model_variant,
                             GameObject_s *object, i32 ignored);

// FUNCTION: LEGOBATMAN 0x00436170
void PartCollide(PART_s *part, i32 threeDimensional) {
  i32 i;
  i32 slot;
  i32 count;
  nuvec_s minimum;
  nuvec_s maximum;
  nuvec_s direction;
  Pickup00436170 pickup;
  Object00436170 *object;
  Object00436170 *api;
  Torpedo00436170 *torpedo;
  i8 context;
  i32 effect;
  f32 speed;
  u16 angle;

  minimum.x = part->position.x - part->radius;
  maximum.x = part->radius + part->position.x;
  minimum.y = part->position.y - part->radius;
  maximum.y = part->radius + part->position.y;
  minimum.z = part->position.z - part->radius;
  maximum.z = part->radius + part->position.z;
  object = (Object00436170 *)Obj;
  api = (Object00436170 *)Obj;
  slot = (i32)(((u8 *)part - (u8 *)Part) / sizeof(PART_s));
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object, ++api) {
    if ((api->flags1fc & 1) == 0 || (api->flags1fc & 0x1000) == 0 ||
        api->dead != 0) {
      continue;
    }
    context = object->context;
    if ((CInfo[context].flags & 0x8000) != 0 ||
        (object->flags130c & 0x20) != 0) {
      continue;
    }
    if (part->playerMask == 0 || (part->state21a & 4) != 0) {
      if (object == (Object00436170 *)part->owner) {
        if (part->scaleTime < 0.5f) {
          continue;
        }
      } else if (api->playerIndex != -1 && part->scaleTime < 0.25f) {
        continue;
      }
    } else if ((part->flags & 0x8000) == 0 &&
               (Object00436170 *)part->owner == object) {
      continue;
    }
    if (context == 0x3b || context == 0x39 || context == 0x3c) {
      continue;
    }
    if ((part->flags & 0x4000) != 0 && part->hostility == api->objectId) {
      continue;
    }
    if ((part->flags & 4) != 0 && (api->flags1fc & 0x80) == 0) {
      continue;
    }
    if (minimum.x > api->collisionMax.x || maximum.x < api->collisionMin.x ||
        minimum.z > api->collisionMax.z || maximum.z < api->collisionMin.z) {
      continue;
    }
    if (threeDimensional != 0) {
      if ((api->data->modelFlags & 0x2000) == 0 || (part->flags & 0x40) == 0) {
        if (minimum.y > api->collisionMax.y ||
            maximum.y < api->collisionMin.y) {
          continue;
        }
      }
    }
    if ((part->state21a & 4) != 0) {
      FUN_005f04d0((Unk5f04d0Obj *)part, (i32)object);
      continue;
    }
    if ((part->state21a & 0x20) != 0) {
      ((void (*)(PART_s *, Object00436170 *))FUN_0065bac0)(part, object);
      continue;
    }
    if ((part->flags & 0x40) == 0) {
      if ((api->data->game->flags & 0x8000) != 0) {
        continue;
      }
      if (!SphereSphereOverlapScaleY(&part->position, part->radius,
                                     part->radius, &api->origin,
                                     api->collisionRadius, api->height)) {
        continue;
      }
      if (!((part->state & 2) != 0 && (part->flags & 0x1000008) == 0x1000008)) {
        KillPart(part, 1);
      }
      if ((part->flags & 8) != 0 &&
          !((part->flags & 0x1000000) != 0 && (part->state & 2) != 0) &&
          ((api->flags1fc & 0x80) != 0 || (part->flags & 0x800000) == 0)) {
        if (Jump_CheckFlags((FlagView *)object)) {
          effect =
              object->blade != -1 ? (&g_unk00941774)[object->blade * 8] : -1;
          DeflectPart(part, (Deflector00435ea0 *)object, ForceThrowSpeed,
                      ForceThrowGravity, 0, effect);
        } else {
          GameCam_Judder((GAMECAMERA_s *)GameCam, g_unk00851af4, 0, 0);
          ReleaseBuildIt((GameObject_s *)object, 0);
          FUN_00659fb0((Unk659fb0Obj *)object);
          if (object->shieldScale >= 1.0f) {
            ObjHitShield((GameObject_s *)part->owner, (GameObject_s *)object,
                         object->shieldHitpoints, 0);
          } else if (CannotKill((Obj005dfb50 *)object)) {
            NewRumble(*((Object00436170 *)part->owner)->pad, 0.5f, 0);
            NewRumble(*object->pad, 0.5f, 0);
          } else {
            ((i32 (*)(GameObject_s *, GameObject_s *, i32, i32, i32,
                      i32))ObjHitObj)(
                (part->flags & 0x10000) != 0 ? 0 : (GameObject_s *)part->owner,
                (GameObject_s *)object, part->damage, part->forceFlags, 0, 1);
          }
        }
      }
      if (api->dead != 0 || (api->flags1fc & 2) != 0) {
        continue;
      }
      if ((part->state & 1) == 0) {
        speed = api->data->game->runSpeed;
        if (api->scaledRadius > 1.0f) {
          speed /= api->scaledRadius;
        }
        NuVecNorm(&direction, &part->velocity);
        api->velocity.x += direction.x * speed;
        api->velocity.z += direction.z * speed;
      }
      if ((part->flags & 0x2000000) != 0 &&
          ((part->flags & 0x4000000) == 0 || (part->state & 2) != 0)) {
        angle = NuAtan2D(api->position.x - part->position.x,
                         api->position.z - part->position.z);
        api->moveX = NuSinApprox(angle) * api->data->game->runSpeed;
        api->moveZ = NuCosApprox(angle) * api->data->game->runSpeed;
      }
    } else {
      if ((part->state & 2) == 0) {
        if (part->type != 0xaa || !(part->scaleTime >= 0.5f) ||
            (VehicleArea == 0 && (object->hitpoints <= 0 ||
                                  object->hitpoints >= object->maxHitpoints))) {
          if (part->type == 0xaa) {
            continue;
          }
          if (!(part->scaleTime >= (f64)(slot % 11) * (f64)0.05f + 0.75)) {
            continue;
          }
        }
      }
      if ((api->flags1f8 & 0x40000) != 0) {
        KillPart(part, 2);
        continue;
      }
      if (part->type == 0xaa) {
        ((void (*)(Object00436170 *, nuvec_s *, i32))FUN_0048db00)(
            object, &part->position, 1);
        KillPart(part, 2);
      } else if (part->type == 0xb2) {
        ((void (*)(Object00436170 *, nuvec_s *, u16, i32))FUN_0048ba20)(
            object, &part->position, part->rotationY, 1);
        KillPart(part, 2);
      } else if (part->playerMask == 3) {
        if ((api->data->modelFlags & 0x2000) == 0) {
          continue;
        }
        if (object->torpedo == 0) {
          continue;
        }
        count = object->torpedo->count;
        torpedo = object->torpedo;
        if (count < Unk_004fc450((Unk004fc450Obj *)object)) {
          torpedo->positions[count] = part->position;
          object->torpedo->data[object->torpedo->count] = part->pickupData;
          object->torpedo->flags[object->torpedo->count] = part->pickupFlags;
          ++object->torpedo->count;
          object->torpedo->timer = 0.0f;
          object->torpedo->state = 0;
          KillPart(part, 2);
        }
      } else {
        FUN_0048dd90(part->type, (Unk0048dd90Obj *)&pickup);
        GizmoPickup_CollectCoin((WORLDINFO_s *)WORLD, &part->position,
                                pickup.type, pickup.variant,
                                (GameObject_s *)object, 1);
        KillPart(part, 2);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00436ad0
void Game_KillPart(char *obj, i32 mode) {
  if (mode == 1) {
    u8 flags = obj[0x216];
    if (flags != 0xff) {
      if (flags & 1) {
        if (g_unk00ab3960 != 0) {
          NewBuzz(**(void ***)(g_unk00ab3960 + 0x112c), g_unk00851af4, 0);
          NewRumble(**(void ***)(g_unk00ab3960 + 0x112c), g_unk00850fa4, 0);
        }
      }
      if (obj[0x216] & 2) {
        if (g_unk00ab3964 != 0) {
          NewBuzz(**(void ***)(g_unk00ab3964 + 0x112c), g_unk00851af4, 0);
          NewRumble(**(void ***)(g_unk00ab3964 + 0x112c), g_unk00850fa4, 0);
        }
      }
    }
  }
}

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

// GLOBAL: LEGOBATMAN 0x008510b8
extern f32 g_unk008510b8;
// GLOBAL: LEGOBATMAN 0x008510bc
extern f32 g_unk008510bc;
// GLOBAL: LEGOBATMAN 0x008539cc
extern f32 g_unk008539cc;
// GLOBAL: LEGOBATMAN 0x00851108
extern f32 g_unk00851108;

// FUNCTION: LEGOBATMAN 0x00436bc0
void PartKill_ForceThrow(PART_s *part, i32 reason) {
  WorldInfo_CurrentlyActive();
  NewRumbleAllPlayers(g_unk008510b8, 0.0f, 0, 0);
  f32 amount = qrand() < 0x8000 ? g_unk008510bc : g_unk008539cc;
  GameCam_Judder((GAMECAMERA_s *)GameCam, amount, 2, 0);
  GameCam_NewShake((GAMECAMERA_s *)GameCam, g_unk00851108, g_unk00851108, 1.0f);
  GameAudio_PlaySfx(0x83, &part->position, 0, 0);
}

extern "C" char *ADataList;
extern "C" i32 AREACOUNT;
extern "C" void FUN_00496420(char *world);

// FUNCTION: LEGOBATMAN 0x00436c80
void Areas_OpenAll(i32 flag) {
  i32 i;
  for (i = 0; i < AREACOUNT; i++) {
    if (flag == 0 || *(u16 *)(ADataList + i * 0xbc + 0x8c) != 0) {
      ((char *)g_unk009c59cc)[i * 12 + 0x77da] = 1;
      ((char *)g_unk009c59cc)[i * 12 + 0x77db] = 1;
      u16 n = *(u16 *)(ADataList + i * 0xbc + 0x8c);
      if (n > 0) {
        *(f32 *)((char *)g_unk009c59cc + i * 12 + 0x77e0) = (f32)((f64)n - 0.5);
      }
      if (flag != 0) {
        ((char *)g_unk009c59cc)[i * 12 + 0x77df] |= 2;
      }
    }
  }
  ((char *)g_unk009c59cc)[3] = 1;
  if (WORLD != 0 && *(i32 *)(WORLD + 0x12c) != 0 &&
      (*(u32 *)(*(char **)(WORLD + 0x12c) + 0x64) & 0x1000000) != 0) {
    FUN_00496420(WORLD);
  }
  FUN_00434630();
}
